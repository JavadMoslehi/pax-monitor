#include "hps/string/hps_fixed_str.h"
#include "hps/encoding/hps_hex.h"

static int hex_digit_value(char digit)
{
    if (digit >= '0' && digit <= '9')
        return digit - '0';
    if (digit >= 'A' && digit <= 'F')
        return digit - 'A' + 10;
    if (digit >= 'a' && digit <= 'f')
        return digit - 'a' + 10;
    return -1;
}

hps_status_t hps_hex_encode(const uint8_t *input, size_t length, char *output, size_t capacity)
{
    hps_cstr_define_from_ex(static const, digits, 16, "0123456789ABCDEF");
    size_t i;

    if (output == NULL || (input == NULL && length != 0u))
        return HPS_ERR_NULL_ARG;
    if (capacity == 0u || length > (capacity - 1u) / 2u)
        return HPS_ERR_OVERFLOW;

    for (i = 0u; i < length; ++i) {
        output[2u * i] = digits[input[i] >> 4];
        output[2u * i + 1u] = digits[input[i] & 0x0Fu];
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
        if (hex_digit_value(input[i]) < 0)
            return HPS_ERR_INVALID_ARG;
    }
    for (i = 0u; i < length; i += 2u) {
        const int hi = hex_digit_value(input[i]);
        const int lo = hex_digit_value(input[i + 1u]);
        output[i / 2u] = (uint8_t)((hi << 4) | lo);
    }
    return HPS_OK;
}
