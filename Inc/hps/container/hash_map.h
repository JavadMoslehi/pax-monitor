/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CONTAINER_HASH_MAP_H
#define HPS_CONTAINER_HASH_MAP_H

#include "hps/base/hps_stddef.h"

#include "hps/container/hash_map_result.h"
#include "hps/container/span.h"
#include "hps/container/map.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Byte spans borrow their memory; no allocation/copy on construction. */

HPS_SPAN_DEFINE(void, hps_bytes);

/* Input pair: a successful put copies both key and value bytes. */

HPS_MAP_PAIR_DEFINE(hps_bytes_t, hps_bytes_t, hps_hash_map_pair);

typedef struct hps_hash_map_s hps_hash_map_t;

/* General-purpose binary hash map. NOT internally thread-safe.
 * Synchronize externally if shared between concurrent threads.
 */
hps_hash_map_t *hps_hash_map_create(void);

/* Pre-size buckets for this many expected entries (75% max load).
 * Returns NULL if the requested capacity cannot be represented/allocated.
 */
hps_hash_map_t *hps_hash_map_create_with_capacity(size_t expected_entries);

/* Caller must stop all access before destroy. */
void hps_hash_map_destroy(hps_hash_map_t *map);

/* Insert or replace. On allocation failure, the old value is preserved. */
hps_hash_map_result_t hps_hash_map_put(hps_hash_map_t *map, const hps_hash_map_pair_t *pair);

/* Copy the current value into caller memory.
 * On OK/BUFFER_TOO_SMALL, *required is the stored size.
 * On NOT_FOUND, *required is zero.
 * A NULL output with zero capacity queries the required size.
 */
hps_hash_map_result_t hps_hash_map_get_copy(const hps_hash_map_t *map,
    const hps_bytes_t *key,
    void *output, size_t capacity, size_t *required);

hps_hash_map_result_t hps_hash_map_remove(hps_hash_map_t *map, const hps_bytes_t *key);

hps_hash_map_result_t hps_hash_map_count(const hps_hash_map_t *map, size_t *count);


/* STL-inspired utility operations. Like all map functions, NOT thread-safe.
 * reserve grows only the bucket array (never shrinks); existing key/value
 * storage remains owned by the map. OOM leaves the map unchanged. */
hps_hash_map_result_t hps_hash_map_reserve(hps_hash_map_t *map,
    size_t expected_entries);

/* Remove all entries, retaining the current bucket allocation. */
hps_hash_map_result_t hps_hash_map_clear(hps_hash_map_t *map);

/* contains reports whether key exists without copying its value. */
hps_hash_map_result_t hps_hash_map_contains(const hps_hash_map_t *map,
    const hps_bytes_t *key, int *found);

/* Debug/metrics helpers. bucket_count is the number of slots, not entries.
 * load_factor is count / bucket_count (between 0 and ~0.75 normally). */
hps_hash_map_result_t hps_hash_map_bucket_count(const hps_hash_map_t *map,
    size_t *buckets);
hps_hash_map_result_t hps_hash_map_load_factor(const hps_hash_map_t *map,
    double *factor);

/* Read-only visiting callback; return nonzero to continue, zero to stop.
 * Views are borrowed only until callback returns. Do NOT mutate/destroy the map
 * or retain either view inside the callback; iteration order is unspecified.
 * An external cache lock must be held for the whole iteration if shared.
 * `visited` receives number of callbacks made (even if stopped early). */
typedef int (*hps_hash_map_visit_fn)(const hps_bytes_t *key,
    const hps_bytes_t *value, void *context);
hps_hash_map_result_t hps_hash_map_foreach(const hps_hash_map_t *map,
    hps_hash_map_visit_fn visit, void *context, size_t *visited);

#ifdef __cplusplus
}
#endif

#endif /* HPS_CONTAINER_HASH_MAP_H */
