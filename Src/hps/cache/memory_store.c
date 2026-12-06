/* SPDX-License-Identifier: AGPL-3.0-or-later */
#include "cache_internal.h"
#include "hps/container/hash_map.h"
#include "hps/cache/cache.h"

static hps_cache_result_t to_cache_result(hps_hash_map_result_t result) {
    switch (result) {
    case HPS_HASH_MAP_RESULT_OK:               return HPS_CACHE_OK;
    case HPS_HASH_MAP_RESULT_NOT_FOUND:        return HPS_CACHE_NOT_FOUND;
    case HPS_HASH_MAP_RESULT_BUFFER_TOO_SMALL: return HPS_CACHE_BUFFER_TOO_SMALL;
    case HPS_HASH_MAP_RESULT_INVALID_ARGUMENT: return HPS_CACHE_INVALID_ARGUMENT;
    case HPS_HASH_MAP_RESULT_NO_MEMORY:        return HPS_CACHE_NO_MEMORY;
    default:                                   return HPS_CACHE_INTERNAL_ERROR;
    }
}

static bool cache_lock_enter(hps_cache_t *cache) {
    if (hps_lock_acquire(&cache->lock) != HPS_OK) {
        return false;
    }
    if (cache->faulted) {
        (void)hps_lock_release(&cache->lock);
        return false;
    }
    return true;
}

static hps_cache_result_t cache_lock_leave(hps_cache_t *cache, hps_cache_result_t res) {
    if (hps_lock_release(&cache->lock) != HPS_OK) {
        cache->faulted = true;
        return HPS_CACHE_INTERNAL_ERROR;
    }
    return res;
}

hps_cache_result_t hps_cache_put(hps_cache_t *cache,
    const void *key, size_t key_size,
    const void *value, size_t value_size) {
    hps_hash_map_pair_t pair;
    hps_hash_map_result_t result;

    if (!cache || !key || !key_size || (value_size && !value)) {
        return HPS_CACHE_INVALID_ARGUMENT;
    }
    pair.key.data   = key;
    pair.key.len    = key_size;
    pair.value.data = value;
    pair.value.len  = value_size;

    if (!cache_lock_enter(cache)) {
        return HPS_CACHE_INTERNAL_ERROR;
    }
    result = hps_hash_map_put(cache->store, &pair);
    return cache_lock_leave(cache, to_cache_result(result));
}

hps_cache_result_t hps_cache_get_copy(hps_cache_t *cache,
    const void *key, size_t key_size,
    void *value, size_t value_capacity, size_t *value_size) {
    hps_bytes_t map_key;
    hps_hash_map_result_t result;

    if (!cache || !key || !key_size || !value_size || (!value && value_capacity)) {
        return HPS_CACHE_INVALID_ARGUMENT;
    }
    map_key = hps_bytes_make(key, key_size);
    *value_size = 0u;

    if (!cache_lock_enter(cache)) {
        return HPS_CACHE_INTERNAL_ERROR;
    }
    result = hps_hash_map_get_copy(cache->store, &map_key, value, value_capacity, value_size);
    return cache_lock_leave(cache, to_cache_result(result));
}

hps_cache_result_t hps_cache_remove(hps_cache_t *cache,
    const void *key, size_t key_size) {
    hps_bytes_t map_key;
    hps_hash_map_result_t result;

    if (!cache || !key || !key_size) {
        return HPS_CACHE_INVALID_ARGUMENT;
    }
    map_key = hps_bytes_make(key, key_size);

    if (!cache_lock_enter(cache)) {
        return HPS_CACHE_INTERNAL_ERROR;
    }
    result = hps_hash_map_remove(cache->store, &map_key);
    return cache_lock_leave(cache, to_cache_result(result));
}

hps_cache_result_t hps_cache_count(hps_cache_t *cache, size_t *count) {
    hps_hash_map_result_t result;
    if (!cache || !count) {
        return HPS_CACHE_INVALID_ARGUMENT;
    }
    if (!cache_lock_enter(cache)) {
        return HPS_CACHE_INTERNAL_ERROR;
    }
    result = hps_hash_map_count(cache->store, count);
    return cache_lock_leave(cache, to_cache_result(result));
}
