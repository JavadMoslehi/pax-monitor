/* SPDX-License-Identifier: AGPL-3.0-or-later */
#include "cache_internal.h"
#include <stdlib.h>
#include "hps/cache/cache.h"

hps_cache_t *hps_cache_create(void) {
    return hps_cache_create_with_capacity(0);
}

hps_cache_t *hps_cache_create_with_capacity(size_t expected_entries) {
    hps_cache_t *cache = (hps_cache_t *)calloc(1, sizeof(*cache));
    if (!cache) {
        return NULL;
    }

    cache->store = hps_hash_map_create_with_capacity(expected_entries);
    if (!cache->store) {
        free(cache);
        return NULL;
    }

    if (hps_mutex_init(&cache->lock) != HPS_OK) {
        hps_hash_map_destroy(cache->store);
        free(cache);
        return NULL;
    }
    return cache;
}

void hps_cache_destroy(hps_cache_t *cache) {
    if (!cache) {
        return;
    }
    hps_mutex_destroy(&cache->lock);
    hps_hash_map_destroy(cache->store);
    free(cache);
}
