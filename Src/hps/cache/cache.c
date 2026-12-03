/* SPDX-License-Identifier: AGPL-3.0-or-later */
#include "cache_internal.h"
#include <stdlib.h>
#include "hps/cache/cache.h"

hps_cache_t *hps_cache_create(hps_lock_t lock) {
    return hps_cache_create_with_capacity(0, lock);
}
hps_cache_t *hps_cache_create_with_capacity(size_t expected_entries, hps_lock_t lock) {
    hps_cache_t *cache;
    if (hps_lock_validate(&lock) != HPS_OK) {
        return 0;
    }

    cache = (hps_cache_t *)calloc(1, sizeof(*cache));
    if (!cache) {
        return 0;
    }

    cache->store = hps_hash_map_create_with_capacity(expected_entries);
    if (!cache->store) {
        free(cache);
        return 0;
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
    free(cache);
}
