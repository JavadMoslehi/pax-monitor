#ifndef HPS_TIME_HPS_TIMER_TYPE_H
#define HPS_TIME_HPS_TIMER_TYPE_H

#include "hps/time/hps_monotonic.h"
#include "hps/sync/hps_sync.h"
#include "hps/time/hps_timer_state.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_timer_s {
    hps_monotonic_t   clock;
    hps_lock_t        lock;
    uint64_t          started_ms;
    uint64_t          duration_ms;
    uint64_t          elapsed_ms;
    hps_timer_state_t state;
    bool              initialized;
    bool              faulted;
} hps_timer_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_TIMER_TYPE_H */
