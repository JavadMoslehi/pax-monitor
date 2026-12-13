
#ifndef __KEYBOARD_H__
#define __KEYBOARD_H__

#include "app/base/primitive_types.h"
#include "hal/device/hal_timer.h"

#define KBD_KEY0        48
#define KBD_KEY1        49
#define KBD_KEY2        50
#define KBD_KEY3        51
#define KBD_KEY4        52
#define KBD_KEY5        53
#define KBD_KEY6        54
#define KBD_KEY7        55
#define KBD_KEY8        56
#define KBD_KEY9        57
#define KBD_KEY00       0
#define KBD_ENTER       13
#define KBD_CANCEL      27
#define KBD_CLEAR       8
#define KBD_DOWN        6
#define KBD_UP          5
#define KBD_MENU        20
#define KBD_FUNC        21
#define KBD_ALPHA       7
#define KBD_BACKWARD    KBD_UP
#define KBD_FORWARD     KBD_DOWN

#define KBD_SOFT_F1     0x3B
#define KBD_SOFT_F2     0x3C
#define KBD_SOFT_F3     0x3D
#define KBD_SOFT_F4     0x3E

#define KEY_ENTER				KBD_ENTER
#define KEY_CLEAR				KBD_CANCEL
#define KEY_BCKSP				KBD_CLEAR
#define KEY_F1					KBD_SOFT_F1
#define KEY_F2					KBD_SOFT_F2
#define KEY_F3					KBD_SOFT_F3
#define KEY_F4					KBD_SOFT_F4
#define KEY_00_PT				KBD_ALPHA
#define KEY_ALPHA				KBD_ALPHA

#define NONE_KEY				250
#define GLOBAL_KEY				220
char keyboard_wait_for_pressing_key();
int keyboard_is_pressed_cancle_key();
char keyboard_get_key();
void keyboard_clear_buffer();
/* Wait using an already running timer. NULL timer means no timeout.
 * With no timer and a zero interval, use the device's blocking read.
 * NULL keys accepts any nonzero key. Returns '\0' on timeout. */
extern const char keyboard_confirm_cancel_keys[];
char keyboard_wait_for_key(Timer *timer, const char *keys, unsigned short poll_ms);
/* For input prompts that check queued input before the deadline. */
char keyboard_wait_for_pending_key(Timer *timer);
char keyboard_get_key_with_timer(Timer *timer);
bool keyboard_get_confirm_with_timer(Timer *timer);
void keyboard_set_key_beep_status(unsigned char key_beep_status);


#endif



