#include "hps/memory/hps_bits.h"

static uint8_t bit_mask(size_t bit, hps_bit_order_t order)
{
    size_t shift = bit % 8u;
    return (uint8_t)(1u << ((order == HPS_MSB0) ? (7u - shift) : shift));
}

bool hps_byte_is_nibble(uint8_t value)
{
    return value <= 15u;
}

uint8_t hps_byte_high(uint8_t value)
{
    return (uint8_t)(value >> 4u);
}

uint8_t hps_byte_low(uint8_t value)
{
    return (uint8_t)(value & 15u);
}

hps_status_t hps_byte_make(uint8_t high, uint8_t low, uint8_t *out)
{
    if (out == NULL) {
        return HPS_ERR_NULL_ARG;
    }
    if (!hps_byte_is_nibble(high) || !hps_byte_is_nibble(low)) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    *out = (uint8_t)(((unsigned int)high << 4u) | low);
    return HPS_OK;
}

hps_status_t hps_byte_set_high(uint8_t *value, uint8_t high)
{
    return (value == NULL) ? HPS_ERR_NULL_ARG : hps_byte_make(high, hps_byte_low(*value), value);
}

hps_status_t hps_byte_set_low(uint8_t *value, uint8_t low)
{
    return (value == NULL) ? HPS_ERR_NULL_ARG : hps_byte_make(hps_byte_high(*value), low, value);
}

uint8_t hps_byte_reverse_bits(uint8_t value)
{
    unsigned int i;
    unsigned int result = 0u;
    for (i = 0u; i < 8u; ++i) {
        result = (result << 1u) | (value & 1u);
        value = (uint8_t)(value >> 1u);
    }
    return (uint8_t)result;
}

hps_status_t hps_byte_swap(uint8_t *a, uint8_t *b)
{
    uint8_t temp;
    if ((a == NULL) || (b == NULL)) {
        return HPS_ERR_NULL_ARG;
    }
    temp = *a;
    *a = *b;
    *b = temp;
    return HPS_OK;
}

hps_status_t hps_bits_get(const uint8_t *data, size_t length, size_t bit,
                          hps_bit_order_t order, bool *out)
{
    if ((data == NULL) || (out == NULL)) {
        return HPS_ERR_NULL_ARG;
    }
    if ((order != HPS_MSB0) && (order != HPS_LSB0)) {
        return HPS_ERR_INVALID_ARG;
    }
    if ((bit / 8u) >= length) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    *out = (data[bit / 8u] & bit_mask(bit, order)) != 0u;
    return HPS_OK;
}

hps_status_t hps_bits_fill(uint8_t *data, size_t length, size_t first,
                           size_t count, hps_bit_order_t order, bool value)
{
    size_t i;
    uint8_t mask;
    uint8_t *target;
    if (data == NULL) {
        return HPS_ERR_NULL_ARG;
    }
    if ((order != HPS_MSB0) && (order != HPS_LSB0)) {
        return HPS_ERR_INVALID_ARG;
    }
    if (count == 0u) {
        return ((first == 0u) || (((first - 1u) / 8u) < length)) ? HPS_OK : HPS_ERR_OUT_OF_RANGE;
    }
    if (((count - 1u) > ((size_t)-1 - first)) ||
        (((first + (count - 1u)) / 8u) >= length)) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    for (i = 0u; i < count; ++i) {
        mask = bit_mask(first + i, order);
        target = &data[(first + i) / 8u];
        *target = value ? (uint8_t)(*target | mask) : (uint8_t)(*target & (uint8_t)~mask);
    }
    return HPS_OK;
}

hps_status_t hps_bits_set(uint8_t *data, size_t length, size_t bit,
                          hps_bit_order_t order, bool value)
{
    return hps_bits_fill(data, length, bit, 1u, order, value);
}

hps_status_t hps_bits_toggle(uint8_t *data, size_t length, size_t bit, hps_bit_order_t order)
{
    bool value;
    hps_status_t status = hps_bits_get(data, length, bit, order, &value);
    if (status == HPS_OK) {
        status = hps_bits_set(data, length, bit, order, !value);
    }
    return status;
}

hps_status_t hps_bits_count(const uint8_t *data, size_t length, size_t *out)
{
    size_t i;
    size_t count = 0u;
    unsigned int bits;
    if ((out == NULL) || ((data == NULL) && (length != 0u))) {
        return HPS_ERR_NULL_ARG;
    }
    for (i = 0u; i < length; ++i) {
        bits = data[i];
        while (bits != 0u) {
            if (count == (size_t)-1) {
                return HPS_ERR_OVERFLOW;
            }
            bits &= bits - 1u;
            ++count;
        }
    }
    *out = count;
    return HPS_OK;
}

hps_status_t hps_bits_find(const uint8_t *data, size_t length, size_t start,
                           hps_bit_order_t order, bool value, size_t *out)
{
    size_t i;
    size_t j = start % 8u;
    if ((out == NULL) || ((data == NULL) && (length != 0u))) {
        return HPS_ERR_NULL_ARG;
    }
    if ((order != HPS_MSB0) && (order != HPS_LSB0)) {
        return HPS_ERR_INVALID_ARG;
    }
    for (i = start / 8u; i < length; ++i) {
        for (; j < 8u; ++j) {
            if (((data[i] & bit_mask(j, order)) != 0u) == (value != 0)) {
                if (i > (((size_t)-1 - j) / 8u)) {
                    return HPS_ERR_OVERFLOW;
                }
                *out = (i * 8u) + j;
                return HPS_OK;
            }
        }
        j = 0u;
    }
    return HPS_ERR_OUT_OF_RANGE;
}
