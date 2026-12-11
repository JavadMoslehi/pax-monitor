#include "pal/monitor/pal_magcard.h"
#include <posapi.h>

void pal_magcard_open(void) {
    MagOpen();
}

void pal_magcard_close(void) {
    MagClose();
}

void pal_magcard_reset(void) {
    MagReset();
}

uint8_t pal_magcard_swiped(void) {
    return (uint8_t)MagSwiped();
}

uint8_t pal_magcard_read(uint8_t *track1, uint8_t *track2, uint8_t *track3) {
    return (uint8_t)MagRead((uchar *)track1, (uchar *)track2, (uchar *)track3);
}
