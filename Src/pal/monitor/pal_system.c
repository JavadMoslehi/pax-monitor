#include "hps/container/hps_fixed_vec.h"
#include "hal/device/hal_hw_spec.h"
#include "pal/ui/pal_screen_io.h"
#include "pal/monitor/pal_system.h"
#include "hps/memory/hps_memory.h"
#include "pal/monitor/pal_keyboard.h"
#include <posapi.h>

uint8_t pal_system_init(void) {
    uint8_t result = (uint8_t)SystemInit();
#ifndef RELEASE
    pal_keyboard_set_mute(0u);
#endif
    return result;
}

/* Only controls the application until the firmware takes over. */
static void pal_system_prepare_reboot(void) {
#ifndef RELEASE
    pal_keyboard_set_mute(0u);
    BeepF(0, 0);
#endif
}

void pal_system_reboot(void) {
    pal_system_prepare_reboot();
    Reboot();
}

void pal_system_power_off(void) {
    PowerOff();
}

void pal_system_idle(void) {
    SysIdle();
}

int32_t pal_system_sleep(const uint8_t *down_ctrl) {
    return (int32_t)SysSleep((uchar *)down_ctrl);
}

uint8_t pal_system_battery_level(void) {
    return (uint8_t)BatteryCheck();
}

void pal_system_read_sn(uint8_t *serial_out) {
    if (!serial_out) {
        return;
    }
    ReadSN((uchar *)serial_out);
}

hps_status_t pal_system_read_serial_number(char *serial, size_t capacity) {
    hps_vec_storage(raw, uint8_t, 32) = { 0 };
    size_t length = 0u;

    if (serial == NULL) return HPS_ERR_NULL_ARG;
    if (capacity == 0u) return HPS_ERR_OVERFLOW;
    serial[0] = '\0';

    pal_system_read_sn(raw);
    while (length < sizeof(raw) && raw[length] != 0u)
        ++length;
    if (length == sizeof(raw) || length >= capacity)
        return HPS_ERR_OVERFLOW;

    hps_memcpy(serial, raw, length + 1u);
    return HPS_OK;
}

static unsigned char monitor_device_model(const uint8_t terminal_info[32]) {
    hps_vec_storage(version_info, uint8_t, 32) = { 0 };
    bool color;

    switch (terminal_info[0]) {
    case TERMINAL_MODEL_D210:
        return DEVICE_MODEL_D210_COLOR;
    case TERMINAL_MODEL_S80:
    case TERMINAL_MODEL_S90:
    case TERMINAL_MODEL_S910:
    case TERMINAL_MODEL_S58:
        break;
    default:
        return DEVICE_MODEL_UNKNOWN;
    }

    (void)ReadVerInfo(version_info);
    if (version_info[1] != 3u) {
        return DEVICE_MODEL_UNKNOWN;
    }
    {
        unsigned int width = 0u;
        unsigned int height = 0u;
        (void)pal_screen_dimensions(&width, &height);
        color = height > 65u;
    }
    switch (terminal_info[0]) {
    case TERMINAL_MODEL_S80:
        if (terminal_info[9] != 0u) {
            return color ? DEVICE_MODEL_S80_COLOR_GPRS : DEVICE_MODEL_S80_MONO_GPRS;
        }
        return color ? DEVICE_MODEL_S80_COLOR : DEVICE_MODEL_S80_MONO;
    case TERMINAL_MODEL_S90:
        return color ? DEVICE_MODEL_S90_COLOR : DEVICE_MODEL_S90_MONO;
    case TERMINAL_MODEL_S910:
        return color ? DEVICE_MODEL_S910_COLOR : DEVICE_MODEL_S910_MONO;
    case TERMINAL_MODEL_S58:
        return color ? DEVICE_MODEL_S58_COLOR : DEVICE_MODEL_S58_MONO;
    default:
        return DEVICE_MODEL_UNKNOWN;
    }
}

unsigned char pal_system_get_model(void)
{
    hps_vec_storage(info, uint8_t, 32) = { 0 };

    (void)GetTermInfo(info);
    return monitor_device_model(info);
}

pal_terminal_capabilities_t pal_system_get_capabilities(pal_terminal_capabilities_t* out) {
    hps_vec_storage(info, uint8_t, 32) = { 0 };
    (void)GetTermInfo(info);
    pal_terminal_capabilities_t result = HPS_ZERO_INIT_;
    result.has_modem = info[2] != 0u;
    result.has_ethernet = info[8] != 0u;
    result.has_cellular = info[9] != 0u;
    result.has_wifi = info[11] != 0u;
    result.has_contactless = info[12] != 0u;
    result.has_contact = info[15] != 0u;
    if (out) {
        *out = result;
    }
    return result;
}


uint32_t pal_system_random_u32(void) {
    hps_vec_storage(random_bytes, uint8_t, 8) = { 0 };

    PciGetRandom(random_bytes);
    return ((uint32_t)random_bytes[0] << 24) |
           ((uint32_t)random_bytes[1] << 16) |
           ((uint32_t)random_bytes[2] << 8) |
           (uint32_t)random_bytes[3];
}

void pal_system_beep(void) {
#ifdef RELEASE
    Beep();
#endif
}

void pal_system_beep_freq(uint8_t mode, uint16_t duration_ms) {
    /* Explicit feedback tones are independent of debug logging and key clicks. */
    BeepF((uchar)mode, (ushort)duration_ms);
}
