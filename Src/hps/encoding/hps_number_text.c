#include "hps/string/hps_fixed_str.h"
#include "hps/encoding/hps_number_text.h"

static hps_status_t format_uint32(uint32_t value, char *output, size_t capacity,
                                 size_t width, uint32_t base)
{
    hps_cstr_define_from_ex(static const, digits, 16, "0123456789ABCDEF");
    uint32_t remaining = value;
    size_t length = 1u;
    size_t i;

    if (output == NULL)
        return HPS_ERR_NULL_ARG;
    while (remaining >= base) {
        remaining /= base;
        ++length;
    }

    if (width == 0u)
        width = length;
    if (width < length || width >= capacity)
        return HPS_ERR_OVERFLOW;

    output[width] = '\0';
    for (i = width; i > 0u; --i) {
        output[i - 1u] = digits[value % base];
        value /= base;
    }
    return HPS_OK;
}

hps_status_t hps_uint32_format_decimal(uint32_t value, char *output, size_t capacity, size_t width)
{
    return format_uint32(value, output, capacity, width, 10u);
}

hps_status_t hps_uint32_format_hex(uint32_t value, char *output, size_t capacity, size_t width)
{
    return format_uint32(value, output, capacity, width, 16u);
}

hps_status_t hps_uint32_parse_decimal(const char *input, size_t length, uint32_t *value, size_t *consumed)
{
    size_t i = 0u;
    size_t first_digit;
    uint32_t result = 0u;

    if (input == NULL || value == NULL || consumed == NULL)
        return HPS_ERR_NULL_ARG;
    while (i < length && (input[i] == ' ' || input[i] == '\t'))
        ++i;

    first_digit = i;
    while (i < length && input[i] >= '0' && input[i] <= '9') {
        const uint32_t digit = (uint32_t)(input[i] - '0');
        if (result > (UINT32_MAX - digit) / 10u)
            return HPS_ERR_OVERFLOW;
        result = result * 10u + digit;
        ++i;
    }

    if (i == first_digit)
        return HPS_ERR_INVALID_ARG;
    *value = result;
    *consumed = i;
    return HPS_OK;
}
