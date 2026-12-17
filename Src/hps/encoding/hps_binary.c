#include "hps/encoding/hps_binary.h"

static hps_status_t check_field(size_t length, size_t offset, size_t width, hps_byte_order_t order)
{
    if ((width == 0u) || (width > 8u) ||
        ((order != HPS_BIG_ENDIAN) && (order != HPS_LITTLE_ENDIAN))) {
        return HPS_ERR_INVALID_ARG;
    }
    if ((offset > length) || (width > (length - offset))) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    return HPS_OK;
}

hps_status_t hps_binary_read(const uint8_t *data, size_t length, size_t offset,
                             size_t width, hps_byte_order_t order, uint64_t *out)
{
    size_t i;
    size_t index;
    uint64_t value = 0u;
    hps_status_t status;
    if ((data == NULL) || (out == NULL)) {
        return HPS_ERR_NULL_ARG;
    }
    status = check_field(length, offset, width, order);
    if (status != HPS_OK) {
        return status;
    }
    for (i = 0u; i < width; ++i) {
        index = (order == HPS_BIG_ENDIAN) ? i : (width - 1u - i);
        value = (value << 8u) | data[offset + index];
    }
    *out = value;
    return HPS_OK;
}

hps_status_t hps_binary_write(uint8_t *data, size_t length, size_t offset,
                              size_t width, hps_byte_order_t order, uint64_t value)
{
    size_t i;
    size_t index;
    hps_status_t status;
    if (data == NULL) {
        return HPS_ERR_NULL_ARG;
    }
    status = check_field(length, offset, width, order);
    if (status != HPS_OK) {
        return status;
    }
    if ((width < 8u) && ((value >> (width * 8u)) != 0u)) {
        return HPS_ERR_OVERFLOW;
    }
    for (i = 0u; i < width; ++i) {
        index = (order == HPS_LITTLE_ENDIAN) ? i : (width - 1u - i);
        data[offset + index] = (uint8_t)(value & 255u);
        value >>= 8u;
    }
    return HPS_OK;
}
