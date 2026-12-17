#ifndef HPS_BINARY_H
#define HPS_BINARY_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Unsigned wire integers of 1..8 bytes, including unaligned fields.
 * Writes reject truncation. No host endian or floating representation assumed. */
typedef enum hps_byte_order_e {
    HPS_BIG_ENDIAN,
    HPS_LITTLE_ENDIAN
} hps_byte_order_t;

hps_status_t hps_binary_read(const uint8_t *data, size_t length, size_t offset,
                             size_t width, hps_byte_order_t order, uint64_t *out);
hps_status_t hps_binary_write(uint8_t *data, size_t length, size_t offset,
                              size_t width, hps_byte_order_t order, uint64_t value);

#ifdef __cplusplus
}
#endif
#endif
