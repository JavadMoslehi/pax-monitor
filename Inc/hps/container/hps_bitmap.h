#ifndef HPS_CONTAINER_HPS_BITMAP_H
#define HPS_CONTAINER_HPS_BITMAP_H

#include "hps/base/hps_bool.h"
#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Bits are 1-based and MSB-first. Bit 1 is 0x80 in the first byte.
 * A test of an invalid bit returns false. An invalid write reports an error. */
bool hps_bitmap_test(const uint8_t *bitmap, size_t byte_count, size_t bit);
hps_status_t hps_bitmap_write(uint8_t *bitmap, size_t byte_count, size_t bit, bool enabled);

#ifdef __cplusplus
}
#endif

#endif
