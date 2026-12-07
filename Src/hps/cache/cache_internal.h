/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CACHE_INTERNAL_H
#define HPS_CACHE_INTERNAL_H

#include "hps/sync/hps_sync.h"
#include "hps/container/hash_map.h"

struct hps_cache_s {
    hps_lock_t      lock;
    hps_hash_map_t *store;
    bool            faulted;
};

#endif /* HPS_CACHE_INTERNAL_H */
