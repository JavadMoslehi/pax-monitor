#ifndef HPS_SYNC_HPS_LOCK_H
#define HPS_SYNC_HPS_LOCK_H

#include "hps/sync/hps_lock_ops.h"
#include "hps/sync/hps_lock_mode.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_lock_s {
    const hps_lock_ops_t *ops;
    void                 *ctx;
    hps_lock_mode_t       mode;
} hps_lock_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_SYNC_HPS_LOCK_H */
