#ifndef HPS_LOG_HPS_LOG_HOOKS_H
#define HPS_LOG_HPS_LOG_HOOKS_H

#include "hps/log/hps_log_time_ms_fn.h"
#include "hps/log/hps_log_lock_fn.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_log_hooks_s {
        hps_log_time_ms_fn time_ms;  /* optional: monotonic ms since boot */
        hps_log_lock_fn    lock;     /* optional: mutex lock/unlock for RTOS/Linux */
        void* ctx;
    } hps_log_hooks;

#ifdef __cplusplus
}
#endif

#endif /* HPS_LOG_HPS_LOG_HOOKS_H */
