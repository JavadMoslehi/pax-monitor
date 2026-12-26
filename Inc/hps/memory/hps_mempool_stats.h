#ifndef HPS_MEMORY_HPS_MEMPOOL_STATS_H
#define HPS_MEMORY_HPS_MEMPOOL_STATS_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/sync/hps_sync.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_mempool_stats_s {
    size_t capacity;
    size_t used;
    size_t peak_used;
    size_t free_count;
} hps_mempool_stats;
typedef hps_mempool_stats hps_mempool_stats_t;

#define HPS_MEMPOOL_STATS_INIT(capacity_, used_, peak_used_, free_count_) \
    { (capacity_), (used_), (peak_used_), (free_count_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
hps_mempool_stats *hps_mempool_stats_init(
    hps_mempool_stats *self, size_t capacity, size_t used, size_t peak_used,
    size_t free_count);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_mempool_stats *(hps_mempool_stats_default)(hps_mempool_stats *self);
hps_mempool_stats *(hps_mempool_stats_copy)(hps_mempool_stats *self, const hps_mempool_stats *other);
hps_mempool_stats *(hps_mempool_stats_move)(hps_mempool_stats *self, hps_mempool_stats *other);
void (hps_mempool_stats_clear)(hps_mempool_stats *self);
void (hps_mempool_stats_swap)(hps_mempool_stats *a, hps_mempool_stats *b);
bool (hps_mempool_stats_is_valid)(const hps_mempool_stats *self);
bool (hps_mempool_stats_equals)(const hps_mempool_stats *a, const hps_mempool_stats *b);
bool (hps_mempool_stats_is_default)(const hps_mempool_stats *self);
uint8_t *(hps_mempool_stats_to_string)(const hps_mempool_stats *self, uint8_t *buffer, size_t capacity);

hps_mempool_stats (hps_mempool_stats_value)(
    size_t capacity_, size_t used_, size_t peak_used_, size_t free_count_);
hps_mempool_stats (hps_mempool_stats_make)(
    size_t capacity_, size_t used_, size_t peak_used_, size_t free_count_);

#if HPS_C_IS_C99
#define hps_mempool_stats_make(capacity_, used_, peak_used_, free_count_) \
    HPS_LVALUE(hps_mempool_stats, \
    .capacity = (capacity_), .used = (used_), .peak_used = (peak_used_), \
    .free_count = (free_count_))
#else
#define hps_mempool_stats_make hps_mempool_stats_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void hps_mempool_stats_set_capacity(hps_mempool_stats *const self, size_t value);
size_t hps_mempool_stats_get_capacity(const hps_mempool_stats *const self);
void hps_mempool_stats_set_used(hps_mempool_stats *const self, size_t value);
size_t hps_mempool_stats_get_used(const hps_mempool_stats *const self);
void hps_mempool_stats_set_peak_used(hps_mempool_stats *const self, size_t value);
size_t hps_mempool_stats_get_peak_used(const hps_mempool_stats *const self);
void hps_mempool_stats_set_free_count(hps_mempool_stats *const self, size_t value);
size_t hps_mempool_stats_get_free_count(const hps_mempool_stats *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_MEMPOOL_STATS_H */
