#ifndef HPS_TIME_HPS_TIMER_SNAPSHOT_H
#define HPS_TIME_HPS_TIMER_SNAPSHOT_H

#include "hps/time/hps_timer_state.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_timer_snapshot_s {
    uint64_t          duration_ms;
    uint64_t          elapsed_ms;
    uint64_t          remaining_ms;
    hps_timer_state_t state;
    bool              expired;
} hps_timer_snapshot_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_TIMER_SNAPSHOT_H */
