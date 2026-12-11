#ifndef HPS_LOG_HPS_LOG_LOCK_FN_H
#define HPS_LOG_HPS_LOG_LOCK_FN_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*hps_log_lock_fn)(bool lock, void* ctx);

#ifdef __cplusplus
}
#endif

#endif /* HPS_LOG_HPS_LOG_LOCK_FN_H */
