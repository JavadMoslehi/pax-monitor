#ifndef PAL_KEYBOARD_H
#define PAL_KEYBOARD_H

/*
 * pal_keyboard.h -- Portable PAL contract for Keypad input & buzzer mute.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

uint8_t pal_keyboard_hit(void);
void    pal_keyboard_flush(void);
uint8_t pal_keyboard_get_key(void);
void    pal_keyboard_set_mute(uint8_t flag);

#ifdef __cplusplus
}
#endif

#endif /* PAL_KEYBOARD_H */
