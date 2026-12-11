#ifndef HPS_MEMORY_HPS_MEMPOOL_STATS_H
#define HPS_MEMORY_HPS_MEMPOOL_STATS_H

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

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_MEMPOOL_STATS_H */
