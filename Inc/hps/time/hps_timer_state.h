#ifndef HPS_TIME_HPS_TIMER_STATE_H
#define HPS_TIME_HPS_TIMER_STATE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_timer_state_e {
    HPS_TIMER_IDLE = 0,
    HPS_TIMER_RUNNING,
    HPS_TIMER_PAUSED,
    HPS_TIMER_STOPPED
} hps_timer_state_t;

#define HPS_TIMER_STATE_ITEMS(item_) \
    item_(HPS_TIMER_IDLE, "HPS_TIMER_IDLE") \
    item_(HPS_TIMER_RUNNING, "HPS_TIMER_RUNNING") \
    item_(HPS_TIMER_PAUSED, "HPS_TIMER_PAUSED") \
    item_(HPS_TIMER_STOPPED, "HPS_TIMER_STOPPED")

HPS_ENUM_DECLARE(hps_timer_state_t, hps_timer_state, HPS_TIMER_STATE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_TIMER_STATE_H */
