#include <limits.h>

#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"

int main(void)
{
    char output[64];
    char small[5];
    char padded[4];
    const char *name = "receipt";
    const char *empty = "";
    const char text[] = "event: event";

    if (hps_cstr_format(output, sizeof(output), "%2.2d/%4.4d %05d %02X", 9, 1405, -12, 0xabU) != 16 ||
        !hps_cstr_equals(output, "09/1405 -0012 AB"))
        return 1;

    if (hps_cstr_format(output, sizeof(output), "[%*s][%.*s][%.0d]", 3, empty, 3, name, 0) != 12 ||
        !hps_cstr_equals(output, "[   ][rec][]"))
        return 2;

    if (hps_cstr_format(small, sizeof(small), "%012d", 42) != 12 ||
        !hps_cstr_equals(small, "0000") ||
        hps_cstr_format(NULL, 0U, "%02u", 3U) != 2)
        return 3;

    if (hps_cstr_format(output, sizeof(output), "%ld", LONG_MIN) < 0 ||
        hps_cstr_to_long(output) != LONG_MIN ||
        hps_cstr_to_int(" \t-42x") != -42 ||
        hps_cstr_to_int("999999999999999999999999999999999999") != INT_MAX)
        return 4;

    hps_cstr_copy_padded(padded, "X", sizeof(padded));
    if (hps_memcmp(padded, "X\0\0", sizeof(padded)) != 0 ||
        hps_cstr_find_last_char(text, 'e') != text + 9 ||
        hps_cstr_find_char(text, 0) != text + 12 ||
        hps_cstr_find(text, name) != NULL ||
        hps_cstr_compare_n("0901", "0902", 4U) >= 0)
        return 5;

    if (hps_cstr_format(output, sizeof(output), "%s", name) != 7 ||
        !hps_cstr_append_format(output, sizeof(output), " #%03d", 9) ||
        !hps_cstr_equals(output, "receipt #009"))
        return 6;

    if (hps_cstr_format(output, sizeof(output), "%ld", LONG_MAX) < 0 ||
        hps_cstr_to_long(output) != LONG_MAX ||
        hps_cstr_to_long("999999999999999999999999999999999999") != LONG_MAX ||
        hps_cstr_to_long("-999999999999999999999999999999999999") != LONG_MIN ||
        hps_cstr_to_int("-999999999999999999999999999999999999") != INT_MIN)
        return 7;

    if (hps_cstr_format(output, sizeof(output), "%*s", INT_MIN, empty) != -1)
        return 8;

    if (!hps_cstr_is_decimal("012") || hps_cstr_is_decimal(NULL) ||
        hps_cstr_is_decimal("") || hps_cstr_is_decimal("12a"))
        return 9;

    hps_memset(small, 'X', sizeof(small));
    if (hps_cstr_copy(small, 0u, "abc") != small || small[0] != 'X' ||
        hps_cstr_copy(NULL, 1u, "abc") != NULL ||
        hps_cstr_copy(small, 1u, "abc") != small || small[0] != '\0' || small[1] != 'X')
        return 10;
    if (hps_cstr_copy(small, 4u, "1234") != small ||
        !hps_cstr_equals(small, "123") || small[4] != 'X')
        return 11;
    if (hps_cstr_copy(small + 1, 4u, small) != small + 1 || !hps_cstr_equals(small, "1123"))
        return 12;
    if (hps_cstr_copy_padded(small, "a", sizeof(small)) != small ||
        hps_memcmp(small, "a\0\0\0", sizeof(small)) != 0)
        return 13;
    if (string_convert_hex_string_to_ascii_string(small, 2, "123") != 0 ||
        small[0] != '\0' || string_convert_hex_string_to_ascii_string(small, -1, "123") != 0)
        return 14;
    return 0;
}
