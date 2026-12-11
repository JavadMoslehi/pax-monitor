#include "pal/pal_system.h"
#include "hps/memory/hps_memory.h"
#include <posapi.h>

uint8_t pal_system_init(void) {
    return (uint8_t)SystemInit();
}

void pal_system_reboot(void) {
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
    uint8_t raw[32] = { 0 };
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

int32_t pal_system_get_term_info(uint8_t *info_out) {
    if (!info_out) {
        return -1;
    }
    return (int32_t)GetTermInfo((uchar *)info_out);
}

uint8_t pal_system_read_ver_info(uint8_t *ver_out) {
    if (!ver_out) {
        return 0xFFu;
    }
    return (uint8_t)ReadVerInfo((uchar *)ver_out);
}

uint32_t pal_system_random_u32(void) {
    uint8_t random_bytes[8] = { 0 };

    PciGetRandom(random_bytes);
    return ((uint32_t)random_bytes[0] << 24) |
           ((uint32_t)random_bytes[1] << 16) |
           ((uint32_t)random_bytes[2] << 8) |
           (uint32_t)random_bytes[3];
}

void pal_system_beep(void) {
    Beep();
}

void pal_system_beep_freq(uint8_t mode, uint16_t duration_ms) {
    BeepF((uchar)mode, (ushort)duration_ms);
}
