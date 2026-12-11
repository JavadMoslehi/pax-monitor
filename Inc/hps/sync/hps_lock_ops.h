#ifndef HPS_SYNC_HPS_LOCK_OPS_H
#define HPS_SYNC_HPS_LOCK_OPS_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_lock_ops_s {
    hps_status (*lock)(void *ctx);
    hps_status (*try_lock)(void *ctx); /* optional: may be NULL (returns HPS_ERR_UNSUPPORTED) */
    hps_status (*unlock)(void *ctx);
} hps_lock_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_SYNC_HPS_LOCK_OPS_H */
