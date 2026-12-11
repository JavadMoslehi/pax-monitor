#include "pal/monitor/pal_clock.h"
#include <posapi.h>

void pal_clock_read_bcd(uint8_t out[PAL_CLOCK_BCD_READ_SIZE]) {
    if (!out) {
        return;
    }
    GetTime(out);
}

uint8_t pal_clock_write_bcd(const uint8_t in[PAL_CLOCK_BCD_WRITE_SIZE]) {
    if (!in) {
        return UINT8_C(0xff);
    }
    return (uint8_t)SetTime((uint8_t*)in);
}
