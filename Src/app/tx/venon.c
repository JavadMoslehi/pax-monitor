#include "app/tx/venon.h"
#include "hps/memory/hps_memory.h"

static bool exact_digits(const char *s, size_t width)
{
    size_t i;
    if (!s) return false;
    for (i = 0u; i < width; ++i) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return s[width] == 0;
}

bool venon_mobile_valid(const char *mobile)
{
    return exact_digits(mobile, 11u) && mobile[0] == '0' && mobile[1] == '9';
}

bool venon_national_code_valid(const char *code)
{
    unsigned i;
    unsigned sum = 0u;
    if (!exact_digits(code, 10u)) return false;
    /* Uniform strings pass the checksum, including the switch placeholder. */
    for (i = 1u; i < 10u && code[i] == code[0]; ++i) {
        /* Find the first different digit. */
    }
    if (i == 10u) return false;
    for (i = 0u; i < 9u; ++i) sum += (unsigned)(code[i] - '0') * (10u - i);
    sum %= 11u;
    return (unsigned)(code[9] - '0') == (sum < 2u ? sum : 11u - sum);
}

/* Do not convert a 12-digit amount to a 32-bit long on Monitor. */
static size_t digit_count(const char *s)
{
    size_t i;
    if (!s) return 0u;
    for (i = 0u; i <= MAXIMUM_NUMBER_OF_AMOUNT; ++i) {
        if (!s[i]) return i;
        if (s[i] < '0' || s[i] > '9') return 0u;
    }
    return 0u;
}

bool venon_total_valid(const char *total)
{
    size_t n = digit_count(total);
    while (n > 0u) {
        if (total[--n] != '0') return true;
    }
    return false;
}

bool venon_paid_amount(const venon_t *offer, const char *total,
                       char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1])
{
    size_t a, b, i;
    int borrow = 0;
    char result[MAXIMUM_NUMBER_OF_AMOUNT + 1];
    if (!offer || !paid || !venon_total_valid(total)) return false;
    a = digit_count(total);
    b = digit_count(offer->credit);
    if (offer->market == '1') {
        if (offer->credit[0]) return false;
    } else if (offer->market != '2' || b == 0u) {
        return false;
    }
    result[MAXIMUM_NUMBER_OF_AMOUNT] = '\0';
    for (i = MAXIMUM_NUMBER_OF_AMOUNT; i > 0u; --i) {
        int digit = (a ? total[--a] - '0' : 0) - borrow;
        if (b) digit -= offer->credit[--b] - '0';
        borrow = digit < 0 ? 1 : 0;
        result[i - 1u] = (char)('0' + digit + 10 * borrow);
    }
    if (borrow) return false;
    hps_memcpy(paid, result, sizeof(result));
    return true;
}

bool venon_select_credit(venon_t *offer, const char *total, bool use_credit)
{
    char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1];
    if (!venon_paid_amount(offer, total, paid)) return false;
    if (use_credit) return offer->market == '2' && venon_total_valid(offer->credit);
    if (offer->market == '2') {
        hps_zero_obj(offer->credit);
        offer->credit[0] = '0';
    }
    return true;
}
