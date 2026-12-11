#ifndef PAL_SYSTEM_H
#define PAL_SYSTEM_H

/*
 * pal_system.h -- Portable PAL contract for System, Power, Device Info & Buzzer.
 *                 Link-time backend selection (zero runtime dispatch overhead).
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

uint8_t pal_system_init(void);
void    pal_system_reboot(void);
void    pal_system_power_off(void);
void    pal_system_idle(void);
int32_t pal_system_sleep(const uint8_t *down_ctrl);
uint8_t pal_system_battery_level(void);

void    pal_system_read_sn(uint8_t *serial_out);
/* Read a NUL-terminated serial string. Capacity includes the terminator.
 * On failure, a writable destination is left as an empty string. */
hps_status_t pal_system_read_serial_number(char *serial, size_t capacity);
int32_t pal_system_get_term_info(uint8_t *info_out);
uint8_t pal_system_read_ver_info(uint8_t *ver_out);

uint32_t pal_system_random_u32(void);

void    pal_system_beep(void);
void    pal_system_beep_freq(uint8_t mode, uint16_t duration_ms);

#ifdef __cplusplus
}
#endif

#endif /* PAL_SYSTEM_H */
