/* SPDX-License-Identifier: AGPL-3.0-or-later */
#include "cache_internal.h"
#include "hps/memory/hps_mempool.h"
#include "hps/cache/cache.h"

HPS_MEMPOOL_DEFINE(hps_cache_obj_pool, struct hps_cache_s, 16u)

hps_cache_t *hps_cache_create(hps_lock_t lock) {
    return hps_cache_create_with_capacity(0, lock);
}

hps_cache_t *hps_cache_create_with_capacity(size_t expected_entries, hps_lock_t lock) {
    hps_cache_t *cache;
    if (hps_lock_validate(&lock) != HPS_OK) {
        return NULL;
    }

    cache = (hps_cache_t *)hps_cache_obj_pool_calloc(1u, sizeof(*cache));
    if (!cache) {
        return NULL;
    }

    cache->store = hps_hash_map_create_with_capacity(expected_entries);
    if (!cache->store) {
        (void)hps_cache_obj_pool_free(cache);
        return NULL;
    }

    cache->lock    = lock;
    cache->faulted = false;
    return cache;
}

void hps_cache_destroy(hps_cache_t *cache) {
    if (!cache) {
        return;
    }
    hps_hash_map_destroy(cache->store);
    (void)hps_cache_obj_pool_free(cache);
}
