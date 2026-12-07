#include "pal/pal_system.h"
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

void pal_system_beep(void) {
    Beep();
}

void pal_system_beep_freq(uint8_t mode, uint16_t duration_ms) {
    BeepF((uchar)mode, (ushort)duration_ms);
}
