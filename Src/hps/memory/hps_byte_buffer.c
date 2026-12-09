#include "hps/memory/hps_byte_buffer.h"
#include "hps/memory/hps_memory.h"

static hps_status_t hps_byte_buffer_validate(const hps_byte_buffer_t *buffer)
{
    if (buffer == NULL)
        return HPS_ERR_NULL_ARG;
    if (buffer->length > buffer->capacity ||
        (buffer->capacity != 0u && buffer->data == NULL))
        return HPS_ERR_CORRUPT_STATE;
    return HPS_OK;
}

hps_status_t hps_byte_buffer_init(hps_byte_buffer_t *buffer, uint8_t *data, size_t capacity)
{
    if (buffer == NULL || (capacity != 0u && data == NULL))
        return HPS_ERR_NULL_ARG;

    buffer->data = data;
    buffer->capacity = capacity;
    buffer->length = 0u;
    hps_memset(data, 0, capacity);
    return HPS_OK;
}

hps_status_t hps_byte_buffer_reset(hps_byte_buffer_t *buffer)
{
    hps_status_t status = hps_byte_buffer_validate(buffer);
    if (status != HPS_OK)
        return status;

    hps_memset(buffer->data, 0, buffer->capacity);
    buffer->length = 0u;
    return HPS_OK;
}

const uint8_t *hps_byte_buffer_data(const hps_byte_buffer_t *buffer)
{
    return buffer != NULL ? buffer->data : NULL;
}

size_t hps_byte_buffer_capacity(const hps_byte_buffer_t *buffer)
{
    return buffer != NULL ? buffer->capacity : 0u;
}

size_t hps_byte_buffer_length(const hps_byte_buffer_t *buffer)
{
    return buffer != NULL ? buffer->length : 0u;
}

hps_status_t hps_byte_buffer_append_fill(hps_byte_buffer_t *buffer, uint8_t value, size_t count)
{
    hps_status_t status = hps_byte_buffer_validate(buffer);
    if (status != HPS_OK)
        return status;
    if (count > buffer->capacity - buffer->length)
        return HPS_ERR_OVERFLOW;

    if (count != 0u) {
        hps_memset(buffer->data + buffer->length, value, count);
        buffer->length += count;
    }
    return HPS_OK;
}

hps_status_t hps_byte_buffer_append(hps_byte_buffer_t *buffer, const uint8_t *data, size_t count)
{
    return hps_byte_buffer_insert(buffer, hps_byte_buffer_length(buffer), data, count);
}

hps_status_t hps_byte_buffer_append_buffer(hps_byte_buffer_t *buffer, const hps_byte_buffer_t *source)
{
    hps_status_t status = hps_byte_buffer_validate(source);
    if (status != HPS_OK)
        return status;
    return hps_byte_buffer_append(buffer, source->data, source->length);
}

hps_status_t hps_byte_buffer_insert(hps_byte_buffer_t *buffer, size_t offset, const uint8_t *data, size_t count)
{
    hps_status_t status = hps_byte_buffer_validate(buffer);
    if (status != HPS_OK)
        return status;
    if (offset > buffer->length)
        return HPS_ERR_OUT_OF_RANGE;
    if (count > buffer->capacity - buffer->length)
        return HPS_ERR_OVERFLOW;
    if (count == 0u)
        return HPS_OK;
    if (data == NULL)
        return HPS_ERR_NULL_ARG;

    if (offset < buffer->length)
        hps_memmove(buffer->data + offset + count, buffer->data + offset, buffer->length - offset);
    hps_memmove(buffer->data + offset, data, count);
    buffer->length += count;
    return HPS_OK;
}

hps_status_t hps_byte_buffer_overwrite(hps_byte_buffer_t *buffer, size_t offset, const uint8_t *data, size_t count)
{
    size_t end;
    hps_status_t status = hps_byte_buffer_validate(buffer);
    if (status != HPS_OK)
        return status;
    if (offset > buffer->length)
        return HPS_ERR_OUT_OF_RANGE;
    if (count > buffer->capacity - offset)
        return HPS_ERR_OVERFLOW;
    if (count == 0u)
        return HPS_OK;
    if (data == NULL)
        return HPS_ERR_NULL_ARG;

    hps_memmove(buffer->data + offset, data, count);
    end = offset + count;
    if (end > buffer->length)
        buffer->length = end;
    return HPS_OK;
}

hps_status_t hps_byte_buffer_erase(hps_byte_buffer_t *buffer, size_t offset, size_t count)
{
    size_t tail;
    hps_status_t status = hps_byte_buffer_validate(buffer);
    if (status != HPS_OK)
        return status;
    if (offset > buffer->length || count > buffer->length - offset)
        return HPS_ERR_OUT_OF_RANGE;

    tail = buffer->length - offset - count;
    if (count != 0u && tail != 0u)
        hps_memmove(buffer->data + offset, buffer->data + offset + count, tail);
    buffer->length -= count;
    return HPS_OK;
}

hps_status_t hps_byte_buffer_truncate(hps_byte_buffer_t *buffer, size_t length)
{
    hps_status_t status = hps_byte_buffer_validate(buffer);
    if (status != HPS_OK)
        return status;
    if (length > buffer->length)
        return HPS_ERR_OUT_OF_RANGE;

    buffer->length = length;
    return HPS_OK;
}

hps_status_t hps_byte_buffer_assign(hps_byte_buffer_t *buffer, const uint8_t *data, size_t count)
{
    hps_status_t status = hps_byte_buffer_overwrite(buffer, 0u, data, count);
    if (status == HPS_OK)
        buffer->length = count;
    return status;
}

hps_status_t hps_byte_buffer_copy_to(const hps_byte_buffer_t *buffer, uint8_t *destination, size_t capacity)
{
    hps_status_t status = hps_byte_buffer_validate(buffer);
    if (status != HPS_OK)
        return status;
    if (buffer->length > capacity)
        return HPS_ERR_OVERFLOW;
    if (buffer->length == 0u)
        return HPS_OK;
    if (destination == NULL)
        return HPS_ERR_NULL_ARG;

    hps_memmove(destination, buffer->data, buffer->length);
    return HPS_OK;
}
