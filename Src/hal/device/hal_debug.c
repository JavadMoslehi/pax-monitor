#include "hal/device/hal_debug.h"
#include "pal/device/pal_serial.h"
#include "pal/device/pal_timer.h"

void hal_debug_open(void)
{
    pal_debug_open();
}

void hal_debug_write(const char *data, size_t length)
{
    if (data != NULL && length > 0u && length <= 65535u) {
        pal_debug_write((const uint8_t *)data, (uint16_t)length);
    }
}

unsigned long hal_debug_time_ms(void)
{
    return (unsigned long)pal_timer_get_count();
}
