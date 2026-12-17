#ifndef HPS_BITS_H
#define HPS_BITS_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Bit offsets start at zero. Length is in bytes. Ranges are half-open.
 * The nibble operations accept numeric values 0..15 only.
 * On failure outputs and backing storage retain their original values. */
typedef enum hps_bit_order_e {
    HPS_LSB0,
    HPS_MSB0
} hps_bit_order_t;

bool hps_byte_is_nibble(uint8_t value);
uint8_t hps_byte_high(uint8_t value);
uint8_t hps_byte_low(uint8_t value);
hps_status_t hps_byte_make(uint8_t high, uint8_t low, uint8_t *out);
hps_status_t hps_byte_set_high(uint8_t *value, uint8_t high);
hps_status_t hps_byte_set_low(uint8_t *value, uint8_t low);
uint8_t hps_byte_reverse_bits(uint8_t value);
hps_status_t hps_byte_swap(uint8_t *a, uint8_t *b);
hps_status_t hps_bits_get(const uint8_t *data, size_t length, size_t bit,
                          hps_bit_order_t order, bool *out);
hps_status_t hps_bits_fill(uint8_t *data, size_t length, size_t first,
                           size_t count, hps_bit_order_t order, bool value);
hps_status_t hps_bits_set(uint8_t *data, size_t length, size_t bit,
                          hps_bit_order_t order, bool value);
hps_status_t hps_bits_toggle(uint8_t *data, size_t length, size_t bit, hps_bit_order_t order);

/* Count set bits. Find starts at start inclusive and returns OUT_OF_RANGE on miss. */
hps_status_t hps_bits_count(const uint8_t *data, size_t length, size_t *out);
hps_status_t hps_bits_find(const uint8_t *data, size_t length, size_t start,
                           hps_bit_order_t order, bool value, size_t *out);

#ifdef __cplusplus
}
#endif
#endif
