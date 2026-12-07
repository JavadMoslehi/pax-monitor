#include "hps/encoding/hps_bcd.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Hosted arithmetic oracle, independent of the production base-2^16 encoder. */
static void check_value(uint64_t value)
{
    uint64_t rest = value, expected = 0u, got = 0u;
    uint8_t digits[8], out[10], bytes[10];
    size_t i, n, take;
    hps_status status;

    for (i = 0u; i < 8u; ++i) {
        unsigned int ones = (unsigned int)(rest % 10u);
        rest /= 10u;
        digits[7u-i] = (uint8_t)(((unsigned int)(rest % 10u) << 4) | ones);
        rest /= 10u;
    }
    for (i = 0u; i < 8u; ++i) expected = (expected << 8) | digits[i];
    assert(hps_uint64_to_bcd(value) == expected);
    status = hps_uint64_to_bcd_checked(value, &got);
    assert(status == (rest ? HPS_ERR_OVERFLOW : HPS_OK));
    if (!rest) assert(got == expected);

    for (n = 1u; n <= sizeof(out); ++n) {
        memset(out, 0x52, sizeof(out));
        memset(bytes, 0x52, sizeof(bytes));
        if (rest) {
            status = HPS_ERR_OVERFLOW;
        } else {
            memset(bytes, 0, n);
            take = n < sizeof(digits) ? n : sizeof(digits);
            memcpy(bytes + n-take, digits + sizeof(digits)-take, take);
            status = HPS_OK;
            for (i = 0u; i < sizeof(digits)-take; ++i)
                if (digits[i]) status = HPS_ERR_OVERFLOW;
        }
        assert(hps_uint64_to_bcd_bytes(value, out, n) == status);
        assert(memcmp(out, bytes, sizeof(out)) == 0);
    }
}

int main(void)
{
    uint64_t power = 1u;
    uint32_t r = 2026u, high;
    size_t i;
    check_value(0u);
    check_value(UINT64_MAX);
    for (i = 0u; i < 20u; ++i) {
        check_value(power-1u);
        check_value(power);
        check_value(power+1u);
        if (i < 19u) power *= 10u;
    }
    for (i = 0u; i < 8192u; ++i) {
        r = r * UINT32_C(1664525) + UINT32_C(1013904223);
        high = r;
        r = r * UINT32_C(1664525) + UINT32_C(1013904223);
        check_value(((uint64_t)high << 32) | r);
        check_value(((uint64_t)(high & 0x1fffffu) << 32) | r);
    }
    puts("PASS: packed BCD values, lengths, error codes and output bytes");
    return 0;
}
