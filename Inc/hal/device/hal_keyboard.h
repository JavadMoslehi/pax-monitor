
#ifndef __KEYBOARD_H__
#define __KEYBOARD_H__

#include "app/primitive_types.h"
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

#define KEY_ENTER				KEYENTER
#define KEY_CLEAR				KEYCANCEL
#define KEY_BCKSP				KEYCLEAR
#define KEY_F1					KEYATM1
#define KEY_F2					KEYATM2
#define KEY_F3					KEYATM3
#define KEY_F4					KEYATM4
#define KEY_00_PT				KEYALPHA
#define KEY_ALPHA				KEYALPHA

#define NONE_KEY				250
#define GLOBAL_KEY				220
char keyboard_waitForPressingKey();
int keyboard_isPressedCancleKey();
char keyboard_getKey();
void keyboard_clearBuffer();
char keyboard_getKeyWithTimer(Timer *timer);
bool keyboard_getConfirmWithTimer(Timer *timer);
void keyboard_setKeyBeepStatus(unsigned char keyBeepStatus);


#endif



