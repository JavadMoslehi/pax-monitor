/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CACHE_CACHE_H
#define HPS_CACHE_CACHE_H

#include "hps/base/hps_stddef.h"
#include "hps/cache/cache_result.h"
#include "hps/sync/hps_sync.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_cache_s hps_cache_t;





/* Each create call returns an independent cache instance. */
hps_cache_t *hps_cache_create(hps_lock_t lock);

/* As above, with a pre-sized hash map for the expected entry count. */
hps_cache_t *hps_cache_create_with_capacity(size_t expected_entries, hps_lock_t lock);

/* Put is an atomic insert/replace. The cache owns a copy of key and value. */
hps_cache_result_t hps_cache_put(
    hps_cache_t *cache,
    const void *key, size_t key_size,
    const void *value, size_t value_size);

/*
 * Copies a value while holding the cache's read lock.
 * On OK or BUFFER_TOO_SMALL, *value_size is the required value size.
 * A NULL value buffer is permitted to query the required size.
 * A size query followed by a second read is NOT atomic with concurrent writes.
 */
hps_cache_result_t hps_cache_get_copy(
    hps_cache_t *cache,
    const void *key, size_t key_size,
    void *value, size_t value_capacity,
    size_t *value_size);

hps_cache_result_t hps_cache_remove(
    hps_cache_t *cache,
    const void *key, size_t key_size);

hps_cache_result_t hps_cache_count(
    hps_cache_t *cache, size_t *count);

/* Caller must ensure no concurrent operations remain before destroy. */
void hps_cache_destroy(hps_cache_t *cache);

#ifdef __cplusplus
}
#endif

#endif /* HPS_CACHE_CACHE_H */
