#ifndef PAL_MAGCARD_H
#define PAL_MAGCARD_H

/*
 * pal_magcard.h -- Portable PAL contract for Magnetic Stripe Card Reader.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

void    pal_magcard_open(void);
void    pal_magcard_close(void);
void    pal_magcard_reset(void);
uint8_t pal_magcard_swiped(void);
uint8_t pal_magcard_read(uint8_t *track1, uint8_t *track2, uint8_t *track3);

#ifdef __cplusplus
}
#endif

#endif /* PAL_MAGCARD_H */
