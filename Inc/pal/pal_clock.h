#ifndef PAL_CLOCK_H
#define PAL_CLOCK_H

/*
 * pal_clock.h -- Portable PAL contract for Calendar Real-Time Clock (RTC).
 *
 * Packed BCD format:
 *   Write (6 bytes): YY MM DD hh mm ss
 *   Read  (7 bytes): YY MM DD hh mm ss weekday
 *   Return value of write: 0 = OK, 1..6 = invalid field, 0xFF = hardware/I/O error.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PAL_CLOCK_BCD_WRITE_SIZE  6u
#define PAL_CLOCK_BCD_READ_SIZE   7u

void    pal_clock_read_bcd(uint8_t out[PAL_CLOCK_BCD_READ_SIZE]);
uint8_t pal_clock_write_bcd(const uint8_t in[PAL_CLOCK_BCD_WRITE_SIZE]);

#ifdef __cplusplus
}
#endif

#endif /* PAL_CLOCK_H */
