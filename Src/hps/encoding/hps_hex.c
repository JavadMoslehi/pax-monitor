#include "hps/encoding/hps_hex.h"

static int hex_digit_value(uint8_t digit)
{
    if (digit >= '0' && digit <= '9')
        return digit - '0';
    if (digit >= 'A' && digit <= 'F')
        return digit - 'A' + 10;
    if (digit >= 'a' && digit <= 'f')
        return digit - 'a' + 10;
    return -1;
}

bool hps_ascii_is_hex(uint8_t digit)
{
    return hex_digit_value(digit) >= 0;
}

hps_status_t hps_hex_to_nibble(uint8_t digit, uint8_t *out)
{
    int value;
    if (out == NULL) {
        return HPS_ERR_NULL_ARG;
    }
    value = hex_digit_value(digit);
    if (value < 0) {
        return HPS_ERR_INVALID_ARG;
    }
    *out = (uint8_t)value;
    return HPS_OK;
}

static char hex_character(uint8_t value, bool uppercase)
{
    return (char)((value < 10u) ? ('0' + value) : ((uppercase ? 'A' : 'a') + value - 10));
}

hps_status_t hps_nibble_to_hex(uint8_t value, bool uppercase, char *out)
{
    if (out == NULL) {
        return HPS_ERR_NULL_ARG;
    }
    if (value > 15u) {
        return HPS_ERR_OUT_OF_RANGE;
    }
    *out = hex_character(value, uppercase);
    return HPS_OK;
}

hps_status_t hps_hex_encode(const uint8_t *input, size_t length, char *output, size_t capacity)
{
    size_t i;

    if (output == NULL || (input == NULL && length != 0u))
        return HPS_ERR_NULL_ARG;
    if (capacity == 0u || length > (capacity - 1u) / 2u)
        return HPS_ERR_OVERFLOW;

    for (i = 0u; i < length; ++i) {
        output[2u * i] = hex_character((uint8_t)(input[i] >> 4u), true);
        output[2u * i + 1u] = hex_character((uint8_t)(input[i] & 15u), true);
    }
    output[2u * length] = '\0';
    return HPS_OK;
}

hps_status_t hps_hex_decode(const char *input, size_t length, uint8_t *output, size_t capacity)
{
    size_t i;

    if (length == 0u)
        return HPS_OK;
    if (input == NULL || output == NULL)
        return HPS_ERR_NULL_ARG;
    if (length % 2u != 0u)
        return HPS_ERR_EXACT_LEN;
    if (length / 2u > capacity)
        return HPS_ERR_OVERFLOW;

    for (i = 0u; i < length; ++i) {
        if (hex_digit_value((uint8_t)input[i]) < 0)
            return HPS_ERR_INVALID_ARG;
    }
    for (i = 0u; i < length; i += 2u) {
        const int hi = hex_digit_value((uint8_t)input[i]);
        const int lo = hex_digit_value((uint8_t)input[i + 1u]);
        output[i / 2u] = (uint8_t)((hi << 4) | lo);
    }
    return HPS_OK;
}
