/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CACHE_INTERNAL_H
#define HPS_CACHE_INTERNAL_H

#include "hps/hps_sync.h"
#include "hps/container/hash_map.h"

/* Cache owns portable synchronization via hps_mutex_t; hash_map owns data. */
struct hps_cache_s {
    hps_mutex_t     lock;
    hps_hash_map_t *store;
};

#endif /* HPS_CACHE_INTERNAL_H */
