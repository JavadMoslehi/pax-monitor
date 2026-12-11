#include "pal/monitor/pal_timer.h"
#include <posapi.h>

void pal_timer_set(uint8_t timer_id, uint16_t ticks) {
    TimerSet((uchar)timer_id, (ushort)ticks);
}

uint16_t pal_timer_remaining_ticks(uint8_t timer_id) {
    return (uint16_t)TimerCheck((uchar)timer_id);
}

void pal_timer_delay_ms(uint16_t milliseconds) {
    DelayMs((ushort)milliseconds);
}

uint32_t pal_timer_get_count(void) {
    return (uint32_t)GetTimerCount();
}
