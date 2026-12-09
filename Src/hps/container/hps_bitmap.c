#include "hps/container/hps_bitmap.h"

bool hps_bitmap_test(const uint8_t *bitmap, size_t byte_count, size_t bit)
{
    size_t index;

    if (bitmap == NULL || bit == 0u)
        return false;
    index = bit - 1u;
    if (index / 8u >= byte_count)
        return false;

    return (bitmap[index / 8u] & (0x80u >> (index % 8u))) != 0u;
}

hps_status_t hps_bitmap_write(uint8_t *bitmap, size_t byte_count, size_t bit, bool enabled)
{
    size_t index;
    uint8_t mask;

    if (bitmap == NULL)
        return HPS_ERR_NULL_ARG;
    if (bit == 0u || (bit - 1u) / 8u >= byte_count)
        return HPS_ERR_OUT_OF_RANGE;

    index = bit - 1u;
    mask = (uint8_t)(0x80u >> (index % 8u));
    if (enabled)
        bitmap[index / 8u] |= mask;
    else
        bitmap[index / 8u] &= (uint8_t)~mask;
    return HPS_OK;
}
