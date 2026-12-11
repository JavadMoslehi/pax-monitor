#include "hps_region_internal.h"

/* Supported ABIs have linear byte addresses representable in uintptr_t. */
size_t hps_region_alignment_padding(const void *p, size_t alignment)
{
    return ((size_t)0 - (size_t)(uintptr_t)p) & (alignment - 1u);
}

hps_status hps_region_check(const void *handle, size_t handle_size,
                               const void *buffer, size_t capacity)
{
    uintptr_t base;
    uintptr_t control;

    if (!handle || !buffer) return HPS_ERR_NULL_ARG;
    base = (uintptr_t)buffer;
    control = (uintptr_t)handle;
    if (capacity == 0u || capacity - 1u > (uintptr_t)-1 - base)
        return HPS_ERR_OUT_OF_RANGE;
    if (control >= base ? control - base < capacity : base - control < handle_size)
        return HPS_ERR_INVALID_ARG;
    return HPS_OK;
}
