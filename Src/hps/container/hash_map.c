/* SPDX-License-Identifier: AGPL-3.0-or-later */
#include "hps/container/hash_map.h"
#include "hps/memory/hps_memory.h"

#include "hps/base/hps_common.h"
#include "hps/memory/hps_mempool.h"

HPS_BUFFER_POOL_DEFINE(hm_node_small_pool,  128u,   64u)
HPS_BUFFER_POOL_DEFINE(hm_node_med_pool,    512u,   16u)
HPS_BUFFER_POOL_DEFINE(hm_bucket_pool,     2048u,    4u)

static hps_slab_pool_t s_hm_slab;
static bool            s_hm_slab_ready = false;

static hps_slab_pool_t *hm_slab_get(void) {
    if (!s_hm_slab_ready) {
        hps_mempool *classes[3];
        classes[0] = hm_node_small_pool_raw();
        classes[1] = hm_node_med_pool_raw();
        classes[2] = hm_bucket_pool_raw();
        if (hps_slab_pool_init(&s_hm_slab, classes, 3u) == HPS_OK) {
            s_hm_slab_ready = true;
        }
    }
    return &s_hm_slab;
}

static void *hm_malloc(size_t sz)             { return hps_slab_pool_malloc(hm_slab_get(), sz); }
static void *hm_calloc(size_t n, size_t sz)   { return hps_slab_pool_calloc(hm_slab_get(), n, sz); }
static void  hm_free(void *p)                 { (void)hps_slab_pool_free(hm_slab_get(), p); }

#define HPS_HASH_MAP_INITIAL_BUCKETS 64U

typedef struct hps_hash_map_node_s {
    struct hps_hash_map_node_s *next;
    uint64_t hash;
    size_t key_size;
    size_t value_size;
} hps_hash_map_node_t;

struct hps_hash_map_s {
    hps_hash_map_node_t **buckets;
    size_t bucket_count; /* Always a power of two. */
    size_t count;
};

/* FNV-1a is NOT collision-attack resistant; use for trusted keys only. */
static uint64_t hash_bytes(const hps_bytes_t *key) {
    const unsigned char *data = key->data;
    uint64_t hash = (((uint64_t)0xcbf29ce4u << 32) | 0x84222325u);
    size_t i = 0;

    for (i = 0; i < key->len; ++i) {
        hash ^= data[i];
        hash *= (((uint64_t)1u << 40) | 0x1b3u);
    }
    return hash;
}

static int keys_equal(const hps_hash_map_node_t *node,
                      uint64_t hash, const hps_bytes_t *key) {
    return node->hash == hash
    && (node->key_size == key->len)
    && (hps_memcmp(((const unsigned char *)(node + 1)), key->data, key->len) == 0);
}

static hps_hash_map_node_t *node_new(
    uint64_t hash, const hps_hash_map_pair_t *pair) {
    hps_hash_map_node_t *node = NULL;
    size_t overhead = sizeof(*node);
    unsigned char *payload;

    if (pair->key.len > SIZE_MAX - overhead ||
        pair->value.len > SIZE_MAX - overhead - pair->key.len)
        return NULL;

    node = hm_malloc(overhead + pair->key.len + pair->value.len);
    if (!node)
        return NULL;

    node->next = NULL;
    node->hash = hash;
    node->key_size = pair->key.len;
    node->value_size = pair->value.len;
    payload = (unsigned char *)(node + 1);
    hps_memcpy(payload, pair->key.data, pair->key.len);
    if (pair->value.len)
        hps_memcpy(payload + pair->key.len,
               pair->value.data,
               pair->value.len);
    return node;
}

/* Rehash existing nodes without reallocating their key/value payloads. */
static int rehash_to(hps_hash_map_t *map, size_t next_count) {
    size_t i = 0;
    hps_hash_map_node_t **buckets = NULL;

    if (next_count < map->bucket_count ||
        next_count > SIZE_MAX / sizeof(*buckets)) return -1;
    if (next_count == map->bucket_count) return 0;
    buckets = (hps_hash_map_node_t **)hm_calloc(next_count, sizeof(*buckets));
    if (!buckets)
        return -1;

    for (i = 0; i < map->bucket_count; ++i) {
        hps_hash_map_node_t *node = map->buckets[i];
        while (node) {
            hps_hash_map_node_t *next = node->next;
            size_t index = (size_t)(node->hash & (next_count - 1));
            node->next = buckets[index];
            buckets[index] = node;
            node = next;
        }
    }
    hm_free(map->buckets);
    map->buckets = buckets;
    map->bucket_count = next_count;
    return 0;
}

static int grow(hps_hash_map_t *map)
{
    if (map->bucket_count > SIZE_MAX / 2) return -1;
    return rehash_to(map, map->bucket_count * 2);
}

/* Choose a power-of-two bucket count for a maximum 75% load. */
static size_t buckets_for_entries(size_t expected_entries)
{
    size_t bucket_count = HPS_HASH_MAP_INITIAL_BUCKETS;
    const size_t max_bucket_count = SIZE_MAX / sizeof(hps_hash_map_node_t *);

    while (expected_entries > bucket_count - bucket_count / 4) {
        if (bucket_count > SIZE_MAX / 2 ||
            bucket_count > max_bucket_count / 2)
            return 0;
        bucket_count *= 2;
    }
    return bucket_count;
}

hps_hash_map_t *hps_hash_map_create(void)
{
    return hps_hash_map_create_with_capacity(0);
}

hps_hash_map_t *hps_hash_map_create_with_capacity(size_t expected_entries)
{
    const size_t bucket_count = buckets_for_entries(expected_entries);
    hps_hash_map_t *map = NULL;

    if (bucket_count == 0)
        return NULL;

    map = hm_calloc(1, sizeof(*map));
    if (!map)
        return NULL;

    map->bucket_count = bucket_count;
    map->buckets = (hps_hash_map_node_t **)hm_calloc(map->bucket_count, sizeof(*map->buckets));
    if (!map->buckets) {
        hm_free(map);
        return NULL;
    }
    return map;
}

void hps_hash_map_destroy(hps_hash_map_t *map) {
    size_t i = 0;
    if (!map)
        return;

    for (i = 0; i < map->bucket_count; ++i) {
        hps_hash_map_node_t *node = map->buckets[i];
        while (node) {
            hps_hash_map_node_t *next = node->next;
            hm_free(node);
            node = next;
        }
    }
    hm_free(map->buckets);
    hm_free(map);
}

hps_hash_map_result_t hps_hash_map_put(
    hps_hash_map_t *map, const hps_hash_map_pair_t *pair) {
    uint64_t hash = 0;
    size_t index = 0;
    hps_hash_map_node_t *candidate = NULL;
    hps_hash_map_node_t **slot = NULL;

    if (!map || !pair || !pair->key.data || !pair->key.len ||
        (pair->value.len && !pair->value.data))
        return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;

    hash = hash_bytes(&pair->key);
    candidate = node_new(hash, pair);
    if (!candidate)
        return HPS_HASH_MAP_RESULT_NO_MEMORY;

    index = (size_t)(hash & (map->bucket_count - 1));
    slot = &map->buckets[index];
    while (*slot && !keys_equal(*slot, hash, &pair->key))
        slot = &(*slot)->next;

    if (*slot) {
        hps_hash_map_node_t *old = *slot;
        candidate->next = old->next;
        *slot = candidate;
        hm_free(old);
        return HPS_HASH_MAP_RESULT_OK;
    }

    if (map->count >= (map->bucket_count * 3) / 4) {
        if (grow(map) != 0) {
            hm_free(candidate);
            return HPS_HASH_MAP_RESULT_NO_MEMORY;
        }
        index = (size_t)(hash & (map->bucket_count - 1));
    }

    candidate->next = map->buckets[index];
    map->buckets[index] = candidate;
    ++map->count;
    return HPS_HASH_MAP_RESULT_OK;
}

hps_hash_map_result_t hps_hash_map_get_copy(
    const hps_hash_map_t *map, const hps_bytes_t *key,
    void *output, size_t capacity, size_t *required) {
    uint64_t hash = 0;
    size_t index = 0;
    hps_hash_map_node_t *node = NULL;

    if (!map || !key || !key->data || !key->len || !required ||
        (!output && capacity))
        return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;

    *required = 0;
    hash = hash_bytes(key);
    index = (size_t)(hash & (map->bucket_count - 1));
    for (node = map->buckets[index]; node; node = node->next) {
        if (!keys_equal(node, hash, key))
            continue;

        *required = node->value_size;
        if ((!output && node->value_size) || capacity < node->value_size)
            return HPS_HASH_MAP_RESULT_BUFFER_TOO_SMALL;
        if (node->value_size)
            hps_memcpy(output, ((const unsigned char *)(node + 1)) + node->key_size, node->value_size);
        return HPS_HASH_MAP_RESULT_OK;
    }
    return HPS_HASH_MAP_RESULT_NOT_FOUND;
}

hps_hash_map_result_t hps_hash_map_remove(
    hps_hash_map_t *map, const hps_bytes_t *key) {
    uint64_t hash = 0;
    size_t index = 0;
    hps_hash_map_node_t **slot = NULL;
    hps_hash_map_node_t *old = NULL;

    if (!map || !key || !key->data || !key->len)
        return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;

    hash = hash_bytes(key);
    index = (size_t)(hash & (map->bucket_count - 1));
    slot = &map->buckets[index];
    while (*slot && !keys_equal(*slot, hash, key))
        slot = &(*slot)->next;

    if (!*slot)
        return HPS_HASH_MAP_RESULT_NOT_FOUND;

    old = *slot;
    *slot = old->next;
    --map->count;
    hm_free(old);
    return HPS_HASH_MAP_RESULT_OK;
}

hps_hash_map_result_t hps_hash_map_count(
    const hps_hash_map_t *map, size_t *count) {
    if (!map || !count)
        return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;
    *count = map->count;
    return HPS_HASH_MAP_RESULT_OK;
}


hps_hash_map_result_t hps_hash_map_reserve(hps_hash_map_t *map,
    size_t expected_entries)
{
    size_t target;
    if (!map) return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;
    target = buckets_for_entries(expected_entries);
    if (!target) return HPS_HASH_MAP_RESULT_NO_MEMORY;
    if (target <= map->bucket_count) return HPS_HASH_MAP_RESULT_OK;
    if (rehash_to(map, target) != 0) return HPS_HASH_MAP_RESULT_NO_MEMORY;
    return HPS_HASH_MAP_RESULT_OK;
}

hps_hash_map_result_t hps_hash_map_clear(hps_hash_map_t *map)
{
    size_t i;
    if (!map) return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;
    for (i = 0; i < map->bucket_count; ++i) {
        hps_hash_map_node_t *node = map->buckets[i];
        while (node) {
            hps_hash_map_node_t *next = node->next;
            hm_free(node);
            node = next;
        }
        map->buckets[i] = NULL;
    }
    map->count = 0;
    return HPS_HASH_MAP_RESULT_OK;
}

hps_hash_map_result_t hps_hash_map_contains(const hps_hash_map_t *map,
    const hps_bytes_t *key, int *found)
{
    uint64_t hash;
    size_t index;
    const hps_hash_map_node_t *node;
    if (!map || !key || !key->data || !key->len || !found)
        return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;
    *found = 0;
    hash = hash_bytes(key);
    index = (size_t)(hash & (map->bucket_count - 1));
    for (node = map->buckets[index]; node; node = node->next) {
        if (keys_equal(node, hash, key)) {
            *found = 1;
            break;
        }
    }
    return HPS_HASH_MAP_RESULT_OK;
}

hps_hash_map_result_t hps_hash_map_bucket_count(const hps_hash_map_t *map,
    size_t *buckets)
{
    if (!map || !buckets) return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;
    *buckets = map->bucket_count;
    return HPS_HASH_MAP_RESULT_OK;
}

hps_hash_map_result_t hps_hash_map_load_factor(const hps_hash_map_t *map,
    double *factor)
{
    if (!map || !factor) return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;
    *factor = (double)map->count / (double)map->bucket_count;
    return HPS_HASH_MAP_RESULT_OK;
}

hps_hash_map_result_t hps_hash_map_foreach(const hps_hash_map_t *map,
    hps_hash_map_visit_fn visit, void *context, size_t *visited)
{
    size_t i;
    if (!map || !visit || !visited) return HPS_HASH_MAP_RESULT_INVALID_ARGUMENT;
    *visited = 0;
    for (i = 0; i < map->bucket_count; ++i) {
        const hps_hash_map_node_t *node = map->buckets[i];
        while (node) {
            const hps_bytes_t key = hps_bytes_make(((const unsigned char *)(node + 1)), node->key_size);
            const hps_bytes_t value = hps_bytes_make(
                ((const unsigned char *)(node + 1)) + node->key_size, node->value_size);
            ++*visited;
            if (!visit(&key, &value, context)) return HPS_HASH_MAP_RESULT_OK;
            node = node->next;
        }
    }
    return HPS_HASH_MAP_RESULT_OK;
}
