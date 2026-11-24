
#ifndef __KEYBOARD_H__
#define __KEYBOARD_H__

#include <stdbool.h>
#include "../Inc/Timer.h"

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



