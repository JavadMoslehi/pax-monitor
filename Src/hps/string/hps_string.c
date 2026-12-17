#include "hps/string/hps_string.h"
#include "hps/string/ascii.h"
#include "hps/memory/hps_sequence.h"
#include "hps/memory/hps_memory_bytes.h"
#include "hps/encoding/hps_number_text.h"
#include "hps/encoding/hps_hex.h"

bool hps_ascii_is_binary(uint8_t c)
{
    return (c == '0') || (c == '1');
}

bool hps_ascii_is_octal(uint8_t c)
{
    return (c >= '0') && (c <= '7');
}

bool hps_ascii_is_printable(uint8_t c)
{
    return (c >= 32u) && (c <= 126u);
}

bool hps_ascii_is_control(uint8_t c)
{
    return (c < 32u) || (c == 127u);
}

hps_status_t hps_string_case(char *text, size_t length, bool uppercase)
{
    size_t i;
    uint8_t c;
    if ((text == NULL) && (length != 0u)) {
        return HPS_ERR_NULL_ARG;
    }
    for (i = 0u; i < length; ++i) {
        c = (uint8_t)text[i];
        if (c < 128u) {
            text[i] = (char)(uppercase ? hps_ascii_toupper(c) : hps_ascii_tolower(c));
        }
    }
    return HPS_OK;
}

hps_status_t hps_string_trim(const char *text, size_t length, size_t *start, size_t *count)
{
    size_t first = 0u;
    if (((text == NULL) && (length != 0u)) || (start == NULL) || (count == NULL)) {
        return HPS_ERR_NULL_ARG;
    }
    if (start == count) {
        return HPS_ERR_INVALID_ARG;
    }
    while ((first < length) && hps_ascii_is_space((uint8_t)text[first])) {
        ++first;
    }
    while ((length > first) && hps_ascii_is_space((uint8_t)text[length - 1u])) {
        --length;
    }
    *start = first;
    *count = length - first;
    return HPS_OK;
}

hps_status_t hps_string_to_cstr(const void *text, size_t length, char *out, size_t capacity)
{
    if (((text == NULL) && (length != 0u)) || (out == NULL)) {
        return HPS_ERR_NULL_ARG;
    }
    if (capacity <= length) {
        return HPS_ERR_OVERFLOW;
    }
    if (hps_bytes_find(text, length, "", 1u, 0u) != length) {
        return HPS_ERR_INVALID_ARG;
    }
    if (length != 0u) {
        (void)hps_memmove(out, text, length);
    }
    out[length] = '\0';
    return HPS_OK;
}

hps_status_t hps_string_append_uint32(hps_byte_buffer_t *buffer, uint32_t value)
{
    char digits[11];
    size_t length = 0u;
    hps_status_t status = hps_uint32_format_decimal(value, digits, sizeof(digits), 0u);
    if (status == HPS_OK) {
        while (digits[length] != '\0') {
            ++length;
        }
        status = hps_byte_buffer_append(buffer, (const uint8_t *)digits, length);
    }
    return status;
}

hps_status_t hps_string_append_json(hps_byte_buffer_t *buffer, const char *text, size_t length)
{
    size_t i;
    size_t pos;
    size_t remaining;
    size_t needed;
    uint8_t c;
    char digit = '0';
    uint8_t *data;
    if ((buffer == NULL) || ((text == NULL) && (length != 0u))) {
        return HPS_ERR_NULL_ARG;
    }
    if ((buffer->length > buffer->capacity) || ((buffer->capacity != 0u) && (buffer->data == NULL))) {
        return HPS_ERR_CORRUPT_STATE;
    }
    remaining = buffer->capacity - buffer->length;
    if (remaining < 2u) {
        return HPS_ERR_OVERFLOW;
    }
    remaining -= 2u;
    for (i = 0u; i < length; ++i) {
        c = (uint8_t)text[i];
        needed = (c < 32u) ? 6u : (((c == '"') || (c == '\\')) ? 2u : 1u);
        if (needed > remaining) {
            return HPS_ERR_OVERFLOW;
        }
        remaining -= needed;
    }
    data = buffer->data;
    pos = buffer->length;
    data[pos++] = '"';
    for (i = 0u; i < length; ++i) {
        c = (uint8_t)text[i];
        if (c < 32u) {
            data[pos++] = '\\';
            data[pos++] = 'u';
            data[pos++] = '0';
            data[pos++] = '0';
            data[pos++] = (uint8_t)('0' + (c >> 4u));
            (void)hps_nibble_to_hex((uint8_t)(c & 15u), true, &digit);
            data[pos++] = (uint8_t)digit;
        } else {
            if ((c == '"') || (c == '\\')) {
                data[pos++] = '\\';
            }
            data[pos++] = c;
        }
    }
    data[pos++] = '"';
    buffer->length = pos;
    return HPS_OK;
}
