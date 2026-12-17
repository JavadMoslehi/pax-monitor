#include "hps/memory/hps_sequence.h"
#include "hps/memory/hps_memory_bytes.h"

static bool valid_region(const void *data, size_t length)
{
    return (data != NULL) || (length == 0u);
}

size_t hps_bytes_find(const void *data, size_t length, const void *pattern,
                      size_t width, size_t start)
{
    const unsigned char *bytes = data;
    size_t i;
    if ((data == NULL) || (pattern == NULL) || (width == 0u) || (width > length)) {
        return length;
    }
    for (i = start; i <= (length - width); ++i) {
        if (hps_memcmp(&bytes[i], pattern, width) == 0) {
            return i;
        }
    }
    return length;
}

size_t hps_bytes_rfind(const void *data, size_t length, const void *pattern, size_t width)
{
    const unsigned char *bytes = data;
    size_t i;
    if ((data == NULL) || (pattern == NULL) || (width == 0u) || (width > length)) {
        return length;
    }
    i = length - width;
    while (hps_memcmp(&bytes[i], pattern, width) != 0) {
        if (i == 0u) {
            return length;
        }
        --i;
    }
    return i;
}

size_t hps_bytes_count(const void *data, size_t length, const void *pattern, size_t width)
{
    size_t index = 0u;
    size_t count = 0u;
    while (index < length) {
        index = hps_bytes_find(data, length, pattern, width, index);
        if (index < length) {
            ++count;
            index += width;
        }
    }
    return count;
}

bool hps_bytes_starts_with(const void *data, size_t length, const void *pattern, size_t width)
{
    return valid_region(data, length) && valid_region(pattern, width) &&
           (width <= length) && ((width == 0u) || (hps_memcmp(data, pattern, width) == 0));
}

bool hps_bytes_ends_with(const void *data, size_t length, const void *pattern, size_t width)
{
    const unsigned char *bytes = data;
    return valid_region(data, length) && valid_region(pattern, width) &&
           (width <= length) && ((width == 0u) || (hps_memcmp(&bytes[length - width], pattern, width) == 0));
}

hps_status_t hps_bytes_reverse(void *data, size_t length)
{
    unsigned char *bytes = data;
    size_t i;
    unsigned char temp;
    if (!valid_region(data, length)) {
        return HPS_ERR_NULL_ARG;
    }
    for (i = 0u; i < (length / 2u); ++i) {
        temp = bytes[i];
        bytes[i] = bytes[length - 1u - i];
        bytes[length - 1u - i] = temp;
    }
    return HPS_OK;
}

hps_status_t hps_bytes_replace(hps_byte_buffer_t *buffer, size_t offset, size_t removed,
                               const void *source, size_t count)
{
    size_t tail;
    if ((buffer == NULL) || !valid_region(source, count)) {
        return HPS_ERR_NULL_ARG;
    }
    if ((buffer->length > buffer->capacity) || !valid_region(buffer->data, buffer->capacity)) {
        return HPS_ERR_CORRUPT_STATE;
    }
    if ((offset > buffer->length) || (removed > (buffer->length - offset))) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    if (count > (buffer->capacity - (buffer->length - removed))) {
        return HPS_ERR_OVERFLOW;
    }
    tail = buffer->length - offset - removed;
    if ((tail != 0u) && (removed != count)) {
        (void)hps_memmove(&buffer->data[offset + count], &buffer->data[offset + removed], tail);
    }
    if (count != 0u) {
        (void)hps_memcpy(&buffer->data[offset], source, count);
    }
    buffer->length = (buffer->length - removed) + count;
    return HPS_OK;
}
