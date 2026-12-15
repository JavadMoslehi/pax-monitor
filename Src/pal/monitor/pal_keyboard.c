#include "pal/monitor/pal_keyboard.h"
#include <posapi.h>

uint8_t pal_keyboard_hit(void) {
    return (uint8_t)kbhit();
}

void pal_keyboard_flush(void) {
    kbflush();
}

uint8_t pal_keyboard_get_key(void) {
    return (uint8_t)getkey();
}

void pal_keyboard_set_mute(uint8_t flag) {
#ifndef RELEASE
    (void)flag;
    kbmute(0);
#else
    kbmute((uchar)flag);
#endif
}
