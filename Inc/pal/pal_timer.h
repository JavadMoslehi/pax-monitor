#ifndef PAL_TIMER_H
#define PAL_TIMER_H

/*
 * pal_timer.h -- Portable PAL contract for hardware delay, monotonic ticks,
 *                and legacy numbered hardware timer slots.
 *
 * Platform note (PAX Monitor Sxx):
 *   - Hardware numbered timer slots are 0..4 (5 slots, 100ms tick resolution,
 *     out-of-range IDs alias via `timer_id % 5`).
 *   - New code should prefer `hps_timer_t` / `hps_timeout_t` with `pal_monotonic_t`.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

void     pal_timer_set(uint8_t timer_id, uint16_t ticks);
uint16_t pal_timer_remaining_ticks(uint8_t timer_id);
void     pal_timer_delay_ms(uint16_t milliseconds);
uint32_t pal_timer_get_count(void);

#ifdef __cplusplus
}
#endif

#endif /* PAL_TIMER_H */
