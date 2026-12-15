#include "hps/string/hps_fixed_str.h"
#include "hps/base/hps_common.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hps/string/ascii.h"

/* Native two's-complement int and long limits on HPS targets. Compute them
 * at their own widths to support both ILP32 and LP64 without SDK limits.h. */
#define HPS_CSTR_INT_MAX  ((int)(~0U >> 1))
#define HPS_CSTR_INT_MIN  (-HPS_CSTR_INT_MAX - 1)
#define HPS_CSTR_LONG_MAX ((long)(~0UL >> 1))
#define HPS_CSTR_LONG_MIN (-HPS_CSTR_LONG_MAX - 1L)

/* =========================== Internal helpers ============================ */

static size_t hps__strlen(const char *s) {
    size_t len = 0U;
    if (s == NULL) {
        return 0U;
    }
    while (s[len] != '\0') {
        ++len;
    }
    return len;
}

static char *hps__copy_bounded(char *self, size_t capacity, const char *input, size_t max_to_copy) {
    size_t to_copy = 0U;

    if ((self == NULL) || (capacity == 0U)) {
        return self;
    }
    if ((input == NULL) || (max_to_copy == 0U)) {
        self[0] = '\0';
        return self;
    }

    {
        const size_t limit = capacity - 1U;
        const size_t budget = (max_to_copy < limit) ? max_to_copy : limit;
        while ((to_copy < budget) && (input[to_copy] != '\0')) {
            ++to_copy;
        }
    }

    if (to_copy > 0U) {
        hps_memcpy(self, input, to_copy);
    }
    self[to_copy] = '\0';
    return self;
}

static char *hps__append_bounded(char *self, const size_t capacity, const char *input, size_t max_to_append) {
    size_t cur_len = 0U;
    size_t to_copy = 0U;

    if ((self == NULL) || (capacity == 0U) || (input == NULL) || (max_to_append == 0U)) {
        return self;
    }

    while ((cur_len < capacity) && (self[cur_len] != '\0')) {
        ++cur_len;
    }

    if (cur_len >= (capacity - 1U)) {
        self[capacity - 1U] = '\0';
        return self;
    }

    {
        const size_t space = (capacity - 1U) - cur_len;
        const size_t budget = (max_to_append < space) ? max_to_append : space;
        while ((to_copy < budget) && (input[to_copy] != '\0')) {
            ++to_copy;
        }
    }

    if (to_copy > 0U) {
        hps_memcpy(self + cur_len, input, to_copy);
        self[cur_len + to_copy] = '\0';
    }

    return self;
}

static bool hps__equals_n(const char *left, const char *right, size_t length) {
    size_t i;

    if (left == right) { return true; }
    if ((left == NULL) || (right == NULL)) { return false; }
    if (length == 0U) { return true; }

    for (i = 0U; i < length; ++i) {
        const unsigned char a = (unsigned char)left[i];
        const unsigned char b = (unsigned char)right[i];
        if (a != b) { return false; }
        if (a == (unsigned char)'\0') { return true; }
    }
    return true;
}

static bool hps__equals_case_n(const char *left, const char *right, size_t length) {
    size_t i;

    if (left == right) { return true; }
    if ((left == NULL) || (right == NULL)) { return false; }
    if (length == 0U) { return true; }

    for (i = 0U; i < length; ++i) {
        const uint8_t a = (uint8_t)left[i];
        const uint8_t b = (uint8_t)right[i];
        if (hps_ascii_tolower(a) != hps_ascii_tolower(b)) { return false; }
        if (a == (uint8_t)'\0') { return true; }
    }
    return true;
}

static size_t hps__unbounded(void) {
    return (size_t)(~(size_t)0U);
}

/* ============================== Basics ==================================== */

bool hps_cstr_is_empty(const char *self) {
    return (self == NULL) || (self[0] == '\0');
}

bool hps_cstr_has_content(const char *self) {
    return !hps_cstr_is_empty(self);
}

size_t hps_cstr_length(const char *self) {
    return hps__strlen(self);
}


hps_status_t hps_cstr_pad(char *text, size_t capacity, size_t width, char fill, bool pad_left)
{
    size_t length = 0u;
    size_t padding;

    if (text == NULL)
        return HPS_ERR_NULL_ARG;
    if (width >= capacity)
        return HPS_ERR_OVERFLOW;
    if (fill == '\0')
        return HPS_ERR_INVALID_ARG;
    while (length < capacity && text[length] != '\0')
        ++length;
    if (length == capacity)
        return HPS_ERR_EXACT_LEN;
    if (length >= width)
        return HPS_OK;

    padding = width - length;
    if (pad_left) {
        hps_memmove(text + padding, text, length);
        hps_memset(text, fill, padding);
    } else {
        hps_memset(text + length, fill, padding);
    }
    text[width] = '\0';
    return HPS_OK;
}

bool hps_cstr_next_token(const char **cursor, char delimiter, const char **token, size_t *length)
{
    const char *start;
    const char *end;

    if (cursor == NULL || *cursor == NULL || token == NULL || length == NULL ||
        delimiter == '\0' || **cursor == '\0')
        return false;

    start = *cursor;
    end = start;
    while (*end != '\0' && *end != delimiter)
        ++end;
    *token = start;
    *length = (size_t)(end - start);
    *cursor = *end == delimiter ? end + 1 : end;
    return true;
}

/* ================================ Copy ==================================== */

char *hps_cstr_copy_n(char *self, const size_t self_capacity, const char *input, const size_t length) {
    return hps__copy_bounded(self, self_capacity, input, length);
}

char *hps_cstr_copy_range(char *self, const size_t self_capacity, const char *input,
                           const size_t from_index, const size_t to_index) {
    size_t in_len;
    size_t range_len;

    if ((self == NULL) || (self_capacity == 0U)) {
        return self;
    }
    if ((input == NULL) || (from_index >= to_index)) {
        self[0] = '\0';
        return self;
    }

    in_len = hps__strlen(input);
    if (from_index >= in_len) {
        self[0] = '\0';
        return self;
    }

    range_len = to_index - from_index;
    return hps__copy_bounded(self, self_capacity, input + from_index, range_len);
}

char *hps_cstr_copy(char *self, const size_t self_capacity, const char *input) {
    return hps__copy_bounded(self, self_capacity, input, hps__unbounded());
}

/* =============================== Append =================================== */

char *hps_cstr_append_n(char *self, const size_t self_capacity, const char *input, const size_t length) {
    return hps__append_bounded(self, self_capacity, input, length);
}

char *hps_cstr_append_range(char *self, const size_t self_capacity, const char *input,
                             const size_t from_index, const size_t to_index) {
    size_t in_len;
    size_t range_len;

    if ((self == NULL) || (self_capacity == 0U)) {
        return self;
    }
    if ((input == NULL) || (from_index >= to_index)) {
        return self;
    }

    in_len = hps__strlen(input);
    if (from_index >= in_len) {
        return self;
    }

    range_len = to_index - from_index;
    return hps__append_bounded(self, self_capacity, input + from_index, range_len);
}

char *hps_cstr_append(char *self, const size_t self_capacity, const char *input) {
    return hps__append_bounded(self, self_capacity, input, hps__unbounded());
}

/* ============================== Comparisons =============================== */

bool hps_cstr_equals_n_case(const char *left, const char *right, const size_t length, const bool ignore_case) {
    if (ignore_case) {
        return hps__equals_case_n(left, right, length);
    }
    return hps__equals_n(left, right, length);
}

bool hps_cstr_equals_n(const char *left, const char *right, const size_t length) {
    return hps__equals_n(left, right, length);
}

bool hps_cstr_equals_case(const char *left, const char *right) {
    return hps__equals_case_n(left, right, hps__unbounded());
}

bool hps_cstr_equals(const char *left, const char *right) {
    return hps__equals_n(left, right, hps__unbounded());
}

/* ============================ Case conversions ============================ */

char *hps_cstr_tolower(char *self, const size_t self_capacity, const char *input) {
    size_t i = 0U;

    if ((self == NULL) || (input == NULL) || (self_capacity == 0U)) {
        return NULL;
    }

    while (((i + 1U) < self_capacity) && (input[i] != '\0')) {
        self[i] = (char)hps_ascii_tolower((uint8_t)input[i]);
        ++i;
    }

    self[i] = '\0';
    return self;
}

char *hps_cstr_toupper(char *self, const size_t self_capacity, const char *input) {
    size_t i = 0U;

    if ((self == NULL) || (input == NULL) || (self_capacity == 0U)) {
        return NULL;
    }

    while (((i + 1U) < self_capacity) && (input[i] != '\0')) {
        self[i] = (char)hps_ascii_toupper((uint8_t)input[i]);
        ++i;
    }

    self[i] = '\0';
    return self;
}

char *hps_cstr_tolower_n(char *self, const size_t self_capacity, const char *input, const size_t length) {
    size_t i = 0U;

    if ((self == NULL) || (self_capacity == 0U)) {
        return self;
    }
    if ((input == NULL) || (length == 0U)) {
        self[0] = '\0';
        return self;
    }

    while ((i < length) && ((i + 1U) < self_capacity) && (input[i] != '\0')) {
        self[i] = (char)hps_ascii_tolower((uint8_t)input[i]);
        ++i;
    }

    self[i] = '\0';
    return self;
}

char *hps_cstr_tolower_range(char *self, const size_t self_capacity, const char *input,
                              const size_t from_index, const size_t to_index) {
    size_t in_len;

    if ((self == NULL) || (self_capacity == 0U)) {
        return self;
    }
    if ((input == NULL) || (from_index >= to_index)) {
        self[0] = '\0';
        return self;
    }

    in_len = hps__strlen(input);
    if (from_index >= in_len) {
        self[0] = '\0';
        return self;
    }

    return hps_cstr_tolower_n(self, self_capacity, input + from_index, to_index - from_index);
}

char *hps_cstr_toupper_n(char *self, const size_t self_capacity, const char *input, const size_t length) {
    size_t i = 0U;

    if ((self == NULL) || (self_capacity == 0U)) {
        return self;
    }
    if ((input == NULL) || (length == 0U)) {
        self[0] = '\0';
        return self;
    }

    while ((i < length) && ((i + 1U) < self_capacity) && (input[i] != '\0')) {
        self[i] = (char)hps_ascii_toupper((uint8_t)input[i]);
        ++i;
    }

    self[i] = '\0';
    return self;
}

char *hps_cstr_toupper_range(char *self, const size_t self_capacity, const char *input,
                              const size_t from_index, const size_t to_index) {
    size_t in_len;

    if ((self == NULL) || (self_capacity == 0U)) {
        return self;
    }
    if ((input == NULL) || (from_index >= to_index)) {
        self[0] = '\0';
        return self;
    }

    in_len = hps__strlen(input);
    if (from_index >= in_len) {
        self[0] = '\0';
        return self;
    }

    return hps_cstr_toupper_n(self, self_capacity, input + from_index, to_index - from_index);
}

/* ============================== Predicates ================================ */

bool hps_cstr_is_number_n(const char *self, const size_t length) {
    size_t i;

    if ((self == NULL) || (length == 0U) || (self[0] == '\0')) {
        return false;
    }

    for (i = 0U; i < length && self[i] != '\0'; ++i) {
        if (!hps_ascii_is_digit((uint8_t)self[i])) {
            return false;
        }
    }

    return (i > 0U);
}

bool hps_cstr_is_alpha_n(const char *self, const size_t length) {
    size_t i;

    if ((self == NULL) || (length == 0U) || (self[0] == '\0')) {
        return false;
    }

    for (i = 0U; i < length && self[i] != '\0'; ++i) {
        if (!hps_ascii_is_alpha((uint8_t)self[i])) {
            return false;
        }
    }

    return (i > 0U);
}

bool hps_cstr_is_alphanumeric_n(const char *self, const size_t length) {
    size_t i;

    if ((self == NULL) || (length == 0U) || (self[0] == '\0')) {
        return false;
    }

    for (i = 0U; i < length && self[i] != '\0'; ++i) {
        if (!hps_ascii_is_alnum((uint8_t)self[i])) {
            return false;
        }
    }

    return (i > 0U);
}

bool hps_cstr_is_number(const char *self) {
    size_t i = 0U;

    if ((self == NULL) || (self[0] == '\0')) {
        return false;
    }
    while (self[i] != '\0') {
        if (!hps_ascii_is_digit((uint8_t)self[i])) {
            return false;
        }
        ++i;
    }
    return true;
}

bool hps_cstr_is_alpha(const char *self) {
    size_t i = 0U;

    if ((self == NULL) || (self[0] == '\0')) {
        return false;
    }
    while (self[i] != '\0') {
        if (!hps_ascii_is_alpha((uint8_t)self[i])) {
            return false;
        }
        ++i;
    }
    return true;
}

bool hps_cstr_is_alphanumeric(const char *self) {
    size_t i = 0U;

    if ((self == NULL) || (self[0] == '\0')) {
        return false;
    }
    while (self[i] != '\0') {
        if (!hps_ascii_is_alnum((uint8_t)self[i])) {
            return false;
        }
        ++i;
    }
    return true;
}

bool hps_buffer_is_alpha(const char *buf, const size_t len) {
    size_t i;
    if ((buf == NULL) || (len == 0U)) { return false; }
    for (i = 0U; i < len; ++i) {
        if (!hps_ascii_is_alpha((uint8_t)buf[i])) { return false; }
    }
    return true;
}

bool hps_buffer_is_number(const char *buf, const size_t len) {
    size_t i;
    if ((buf == NULL) || (len == 0U)) { return false; }
    for (i = 0U; i < len; ++i) {
        if (!hps_ascii_is_digit((uint8_t)buf[i])) { return false; }
    }
    return true;
}

char *hps_cstr_copy_unbounded(char *dst, const char *src) {
    hps_memmove(dst, src, hps__strlen(src) + 1U);
    return dst;
}

char *hps_cstr_copy_padded(char *dst, const char *src, size_t count) {
    size_t length = 0U;

    while (length < count && src[length] != '\0') {
        ++length;
    }
    if (length != 0U) {
        hps_memmove(dst, src, length);
    }
    if (length < count) {
        hps_memset(dst + length, 0, count - length);
    }
    return dst;
}

char *hps_cstr_append_unbounded(char *dst, const char *src) {
    hps_cstr_copy_unbounded(dst + hps__strlen(dst), src);
    return dst;
}

char *hps_cstr_append_prefix(char *dst, const char *src, size_t count) {
    return hps__append_bounded(dst, hps__unbounded(), src, count);
}

int hps_cstr_compare_n(const char *left, const char *right, size_t count) {
    while (count != 0U) {
        const unsigned char a = (unsigned char)*left;
        const unsigned char b = (unsigned char)*right;
        if (a != b || a == 0U) {
            return (int)a - (int)b;
        }
        ++left;
        ++right;
        --count;
    }
    return 0;
}

int hps_cstr_compare(const char *left, const char *right) {
    return hps_cstr_compare_n(left, right, hps__unbounded());
}

char *hps_cstr_find_char(const char *text, int ch) {
    const unsigned char needle = (unsigned char)ch;

    for (;;) {
        if ((unsigned char)*text == needle) {
            return (char *)text;
        }
        if (*text++ == '\0') {
            return NULL;
        }
    }
}

char *hps_cstr_find_last_char(const char *text, int ch) {
    const unsigned char needle = (unsigned char)ch;
    const char *last = NULL;

    do {
        if ((unsigned char)*text == needle) {
            last = text;
        }
    } while (*text++ != '\0');
    return (char *)last;
}

char *hps_cstr_find(const char *text, const char *needle) {
    const size_t count = hps__strlen(needle);

    do {
        if (hps_cstr_compare_n(text, needle, count) == 0) {
            return (char *)text;
        }
    } while (*text++ != '\0');
    return NULL;
}

long hps_cstr_to_long(const char *text) {
    bool negative;
    unsigned long limit;
    unsigned long value = 0UL;

    while (hps_ascii_is_space((uint8_t)*text)) {
        ++text;
    }
    negative = *text == '-';
    if (negative || *text == '+') {
        ++text;
    }
    limit = negative ? 0UL - (unsigned long)HPS_CSTR_LONG_MIN : (unsigned long)HPS_CSTR_LONG_MAX;
    while (hps_ascii_is_digit((uint8_t)*text)) {
        const unsigned long digit = (unsigned long)(*text++ - '0');
        if (value > (limit - digit) / 10UL) {
            return negative ? HPS_CSTR_LONG_MIN : HPS_CSTR_LONG_MAX;
        }
        value = value * 10UL + digit;
    }
    if (negative && value == limit) {
        return HPS_CSTR_LONG_MIN;
    }
    return negative ? -(long)value : (long)value;
}

int hps_cstr_to_int(const char *text) {
    const long value = hps_cstr_to_long(text);
    if (value < HPS_CSTR_INT_MIN) {
        return HPS_CSTR_INT_MIN;
    }
    if (value > HPS_CSTR_INT_MAX) {
        return HPS_CSTR_INT_MAX;
    }
    return (int)value;
}

/* ============================ Formatted append ============================ */
enum {
    HPS_INTERNAL_INT_BUF_SIZE = 32U
};
static size_t hps_internal_utoa(unsigned long value, const unsigned int base, const bool uppercase,
                                 char out[HPS_INTERNAL_INT_BUF_SIZE]) {
    const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    hps_cstr_field(tmp, (HPS_INTERNAL_INT_BUF_SIZE) - 1u);
    size_t pos = 0U;
    size_t len;
    size_t i;

    if ((out == NULL) || (base < 2U) || (base > 16U)) {
        return 0U;
    }

    if (value == 0UL) {
        out[0] = '0';
        out[1] = '\0';
        return 1U;
    }

    while (value > 0UL) {
        tmp[pos] = digits[value % base];
        ++pos;
        value /= base;
    }

    len = pos;
    for (i = 0U; i < len; ++i) {
        out[i] = tmp[pos - 1U - i];
    }
    out[len] = '\0';
    return len;
}

typedef struct {
    char *data;
    size_t capacity;
    size_t length;
    bool overflow;
} hps_format_buffer;

static void hps_format_write(hps_format_buffer *out, const char *data, char fill, size_t count) {
    size_t available = 0U;

    if (out->overflow || count > (size_t)HPS_CSTR_INT_MAX - out->length) {
        out->overflow = true;
        return;
    }
    if (out->capacity != 0U && out->length < out->capacity - 1U) {
        available = out->capacity - 1U - out->length;
        if (available > count) {
            available = count;
        }
        if (data != NULL) {
            hps_memcpy(out->data + out->length, data, available);
        } else {
            hps_memset(out->data + out->length, fill, available);
        }
    }
    out->length += count;
}

static int hps_format_decimal(const char **cursor) {
    int value = 0;
    while (hps_ascii_is_digit((uint8_t)**cursor)) {
        const int digit = **cursor - '0';
        if (value > (HPS_CSTR_INT_MAX - digit) / 10) {
            return -1;
        }
        value = value * 10 + digit;
        ++*cursor;
    }
    return value;
}

int hps_cstr_vformat(char *dst, size_t capacity, const char *format, va_list args) {
    hps_format_buffer out;

    if (format == NULL || (dst == NULL && capacity != 0U)) {
        return -1;
    }
    out.data = dst;
    out.capacity = capacity;
    out.length = 0U;
    out.overflow = false;

    while (*format != '\0' && !out.overflow) {
        bool left = false;
        bool zero = false;
        bool sign_plus = false;
        bool sign_space = false;
        bool is_long = false;
        bool is_size = false;
        bool numeric = false;
        char sign = '\0';
        hps_cstr_field(local, (HPS_INTERNAL_INT_BUF_SIZE) - 1u);
        const char *text = local;
        int width;
        int precision = -1;
        size_t length = 0U;
        size_t zeros = 0U;
        size_t spaces = 0U;
        unsigned long value = 0UL;

        if (*format != '%') {
            hps_format_write(&out, format++, 0, 1U);
            continue;
        }
        ++format;
        if (*format == '%') {
            hps_format_write(&out, format++, 0, 1U);
            continue;
        }

        for (;;) {
            if (*format == '-') left = true;
            else if (*format == '0') zero = true;
            else if (*format == '+') sign_plus = true;
            else if (*format == ' ') sign_space = true;
            else break;
            ++format;
        }

        if (*format == '*') {
            ++format;
            width = va_arg(args, int);
            if (width == HPS_CSTR_INT_MIN) { out.overflow = true; break; }
            if (width < 0) { left = true; width = -width; }
        } else {
            width = hps_format_decimal(&format);
            if (width < 0) { out.overflow = true; break; }
        }
        if (*format == '.') {
            ++format;
            if (*format == '*') {
                ++format;
                precision = va_arg(args, int);
            } else {
                precision = hps_format_decimal(&format);
                if (precision < 0) { out.overflow = true; break; }
            }
        }
        if (*format == 'l') { is_long = true; ++format; }
        else if (*format == 'z') { is_size = true; ++format; }

        switch (*format) {
        case 'd':
        case 'i': {
            long signed_value;
            if (is_size) { out.overflow = true; break; }
            signed_value = is_long ? va_arg(args, long) : (long)va_arg(args, int);
            sign = signed_value < 0 ? '-' : sign_plus ? '+' : sign_space ? ' ' : '\0';
            value = (unsigned long)signed_value;
            if (signed_value < 0) value = 0UL - value;
            length = hps_internal_utoa(value, 10U, false, local);
            numeric = true;
            break;
        }
        case 'u':
        case 'x':
        case 'X':
            value = is_long ? va_arg(args, unsigned long)
                  : is_size ? (unsigned long)va_arg(args, size_t)
                  : (unsigned long)va_arg(args, unsigned int);
            length = hps_internal_utoa(value, *format == 'u' ? 10U : 16U, *format == 'X', local);
            numeric = true;
            break;
        case 'p':
            if (is_long || is_size) { out.overflow = true; break; }
            value = (unsigned long)(uintptr_t)va_arg(args, void *);
            if (value == 0UL) { text = "(nil)"; length = 5U; break; }
            local[0] = '0';
            local[1] = 'x';
            {
                hps_cstr_field(digits, (HPS_INTERNAL_INT_BUF_SIZE) - 1u);
                length = hps_internal_utoa(value, 16U, false, digits);
                hps_memcpy(local + 2, digits, length);
                length += 2U;
            }
            break;
        case 's':
            if (is_long || is_size) { out.overflow = true; break; }
            text = va_arg(args, const char *);
            if (text == NULL) text = "(null)";
            length = 0U;
            while ((precision < 0 || length < (size_t)precision) && text[length] != '\0') {
                ++length;
            }
            break;
        case 'c':
            if (is_long || is_size) { out.overflow = true; break; }
            local[0] = (char)va_arg(args, int);
            length = 1U;
            break;
        default:
            out.overflow = true;
            break;
        }

        if (out.overflow) break;
        ++format;
        if (numeric && precision >= 0) {
            if (precision == 0 && value == 0UL) length = 0U;
            if ((size_t)precision > length) zeros = (size_t)precision - length;
        }
        if ((size_t)width > length + zeros + (sign != '\0' ? 1U : 0U)) {
            spaces = (size_t)width - length - zeros - (sign != '\0' ? 1U : 0U);
            if (numeric && zero && !left && precision < 0) {
                zeros = spaces;
                spaces = 0U;
            }
        }
        if (!left) hps_format_write(&out, NULL, ' ', spaces);
        if (sign != '\0') hps_format_write(&out, &sign, 0, 1U);
        hps_format_write(&out, NULL, '0', zeros);
        hps_format_write(&out, text, 0, length);
        if (left) hps_format_write(&out, NULL, ' ', spaces);
    }

    if (capacity != 0U) {
        dst[out.length < capacity ? out.length : capacity - 1U] = '\0';
    }
    return out.overflow ? -1 : (int)out.length;
}

int hps_cstr_format(char *dst, size_t capacity, const char *format, ...) {
    int result;
    va_list args;
    va_start(args, format);
    result = hps_cstr_vformat(dst, capacity, format, args);
    va_end(args);
    return result;
}

int hps_cstr_format_unbounded(char *dst, const char *format, ...) {
    int result;
    va_list args;
    va_start(args, format);
    result = hps_cstr_vformat(dst, hps__unbounded(), format, args);
    va_end(args);
    return result;
}


bool hps_cstr_append_vformat(char *self, const size_t capacity, const char *format, va_list args) {
    size_t cur_len = 0U;
    int written = 0;

    if ((self == NULL) || (format == NULL) || (capacity == 0U)) {
        return false;
    }

    while ((cur_len < capacity) && (self[cur_len] != '\0')) {
        ++cur_len;
    }

    if (cur_len >= capacity) {
        self[capacity - 1U] = '\0';
        return false;
    }

    {
        const size_t remaining = capacity - cur_len;

        written = hps_cstr_vformat(self + cur_len, remaining, format, args);

        if (written < 0) {
            return false;
        }

        if ((size_t)written >= remaining) {
            return false;
        }
    }

    return true;
}

bool hps_cstr_append_format(char *self, const size_t capacity, const char *format, ...) {
    bool ok;
    va_list args;
    va_start(args, format);
    ok = hps_cstr_append_vformat(self, capacity, format, args);
    va_end(args);
    return ok;
}


#include "hps/memory/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(legacy_cstr_buf_pool, 512u, 8u)
static bool legacy_char_is_decimal(char c) { return (c >= '0' && c <= '9'); }
static int legacy_hex_nibble(char c) {
    if (c >= '0' && c <= '9') return (int)(c - '0');
    if (c >= 'A' && c <= 'F') return (int)(c - 'A') + 10;
    if (c >= 'a' && c <= 'f') return (int)(c - 'a') + 10;
    return 0;
}
static char legacy_nibble_hex(unsigned char n) { return (n < 10u) ? (char)('0' + n) : (char)('A' + (n - 10u)); }
int string_length(const char *thisString) { int len = 0; if (!thisString) return 0; while (thisString[len] != '\0') len++; return len; }
bool string_is_empty(const char* const thisString) { return (!thisString || thisString[0] == '\0'); }
bool string_has_content(const char* const thisString) { return !string_is_empty(thisString); }
bool string_is_decimal(const char* const thisString) { const char* p = thisString; if (!thisString || thisString[0] == '\0') return false; while (*p) { if (!legacy_char_is_decimal(*p)) return false; p++; } return true; }
int string_get_empty_space(const char *thisString, int this_string_total_length) { return ((this_string_total_length - 1) - string_length(thisString)); }
char *string_copy(char *thisString, int this_string_total_length, const char *input_string) {
    int input_len, copyLen, i, remain;
    if (!thisString || this_string_total_length <= 0) return NULL;
    input_len = string_length(input_string);
    copyLen = (input_len > this_string_total_length - 1) ? (this_string_total_length - 1) : input_len;
    for (i = 0; i < copyLen; i++) thisString[i] = input_string[i];
    thisString[i] = '\0';
    remain = this_string_total_length - i;
    if (remain > 0) hps_memset(&thisString[i], 0, (size_t)remain);
    return thisString;
}
char *string_concatenate(char *thisString, int this_string_total_length, const char *input_string) {
    int input_len, emptySpace, canConcat, curIdx, srcIdx, remain;
    if (!thisString || this_string_total_length == 0) return NULL;
    input_len = string_length(input_string);
    if (!input_string || input_len == 0) return thisString;
    emptySpace = string_get_empty_space(thisString, this_string_total_length);
    if (emptySpace <= 0) return thisString;
    canConcat = (input_len >= emptySpace) ? emptySpace : input_len;
    curIdx = string_length(thisString); srcIdx = 0;
    while (srcIdx < canConcat) thisString[curIdx++] = input_string[srcIdx++];
    thisString[curIdx] = '\0';
    remain = this_string_total_length - curIdx;
    if (remain > 0) hps_memset(&thisString[curIdx], 0, (size_t)remain);
    return thisString;
}
char* string_sub_string_from_index(char* output_string, const char* input_string, int start_index) {
    return string_substring_from_index_to_length(output_string, input_string, start_index, (int)hps_cstr_length(input_string) - start_index);
}
char* string_substring_from_index_to_length(char* output_string, const char* input_string, int start_index, int length) {
    int idx = 0;
    if (!output_string || !input_string) return output_string;
    while (idx < length && input_string[start_index + idx] != '\0') { output_string[idx] = input_string[start_index + idx]; idx++; }
    output_string[idx] = '\0';
    return output_string;
}
hps_cstr_ull_t string_convert_string_as_decimal_base_to_unsigned_long_long(const char *thisString) {
    hps_cstr_ull_t val = 0u; const char* p = thisString;
    if (!p) return 0u;
    while (*p == ' ' || *p == '\t') p++;
    while (*p >= '0' && *p <= '9') { val = (val * 10u) + (hps_cstr_ull_t)(*p - '0'); p++; }
    return val;
}
void string_convert_ascii_string_to_unsigned_char_array(unsigned char output_array[], int *output_array_length, const char *inputAsciiString) {
    int i = 0;
    if (!output_array || !inputAsciiString) { if (output_array_length) *output_array_length = 0; return; }
    while (inputAsciiString[i] != '\0') { output_array[i] = (unsigned char)inputAsciiString[i]; i++; }
    if (output_array_length) *output_array_length = i;
}
int string_convert_hex_string_to_unsigned_char_array(unsigned char output_array[], int *output_array_length, const char *inputHexString) {
    int hexLen = string_length(inputHexString), outLen = 0, i;
    if (!output_array || !inputHexString || hexLen == 0) { if (output_array_length) *output_array_length = 0; return 0; }
    if ((hexLen % 2) == 0) {
        outLen = hexLen / 2;
        for (i = 0; i < outLen; i++) output_array[i] = (unsigned char)((legacy_hex_nibble((char)inputHexString[i * 2]) << 4) | legacy_hex_nibble((char)inputHexString[i * 2 + 1]));
    } else {
        outLen = (hexLen / 2) + 1;
        output_array[0] = (unsigned char)legacy_hex_nibble((char)inputHexString[0]);
        for (i = 0; i < (hexLen / 2); i++) output_array[i + 1] = (unsigned char)((legacy_hex_nibble((char)inputHexString[i * 2 + 1]) << 4) | legacy_hex_nibble((char)inputHexString[i * 2 + 2]));
    }
    if (output_array_length) *output_array_length = outLen;
    return outLen;
}
int unsigned_char_array_convert_to_character_string(char *outputCharString, const unsigned char input_array[], int input_array_length) {
    int i;
    if (!outputCharString || !input_array) return 0;
    for (i = 0; i < input_array_length; i++) outputCharString[i] = (input_array[i] == 0u) ? '0' : (char)input_array[i];
    outputCharString[i] = '\0';
    return i;
}
int string_convert_hex_string_to_ascii_string(char *outputAsciiString, int output_ascii_string_total_length, const char *inputHexString) {
    int hexLen, outAsciiLen = 0; unsigned char* outArr;
    if (!inputHexString || !outputAsciiString) return 0;
    hexLen = string_length(inputHexString);
    if (output_ascii_string_total_length < (hexLen / 2) + 1) { hps_memset(outputAsciiString, 0, (size_t)output_ascii_string_total_length); return 0; }
    outArr = (unsigned char*)legacy_cstr_buf_pool_malloc((size_t)(hexLen / 2 + 1));
    if (!outArr) { hps_memset(outputAsciiString, 0, (size_t)output_ascii_string_total_length); return -1; }
    { int arr_len = 0; string_convert_hex_string_to_unsigned_char_array(outArr, &arr_len, inputHexString); outAsciiLen = unsigned_char_array_convert_to_character_string(outputAsciiString, outArr, arr_len); }
    (void)legacy_cstr_buf_pool_free_ptr(outArr);
    return outAsciiLen;
}
int unsigned_char_array_convert_to_hex_string(char *outputHexString, const unsigned char input_array[], int input_array_length) {
    int i;
    if (!outputHexString || !input_array) return 0;
    for (i = 0; i < input_array_length; i++) { outputHexString[i * 2] = legacy_nibble_hex((unsigned char)(input_array[i] >> 4)); outputHexString[i * 2 + 1] = legacy_nibble_hex((unsigned char)(input_array[i] & 0x0Fu)); }
    outputHexString[i * 2] = '\0';
    return (i * 2);
}
void unsigned_char_array_delete(unsigned char* this_array) { (void)legacy_cstr_buf_pool_free_ptr(this_array); }
unsigned char* unsigned_char_array_new(int length) { unsigned char* arr; if (length <= 0) return NULL; arr = (unsigned char*)legacy_cstr_buf_pool_malloc((size_t)length); if (arr) hps_memset(arr, 0, (size_t)length); return arr; }
void unsigned_char_array_reset(unsigned char this_array[], int this_array_length) { if (this_array && this_array_length > 0) hps_memset(this_array, 0, (size_t)this_array_length * sizeof(this_array[0])); }
void unsigned_char_array_set_unsigned_int_at_index(unsigned char this_array[], int this_array_length, int index, unsigned int input) {
    if (!this_array || this_array_length == 0) return;
    if (0 <= index && (size_t)index + sizeof(input) <= (size_t)this_array_length) {
        this_array[index + 0] = (unsigned char)(input >> 24); this_array[index + 1] = (unsigned char)(input >> 16);
        this_array[index + 2] = (unsigned char)(input >> 8);  this_array[index + 3] = (unsigned char)(input >> 0);
    }
}
void unsigned_char_array_set_unsigned_long_long_at_index(unsigned char this_array[], int this_array_length, int index, hps_cstr_ull_t input) {
    if (!this_array || this_array_length == 0) return;
    if (0 <= index && (size_t)index + sizeof(input) <= (size_t)this_array_length) {
        this_array[index + 0] = (unsigned char)(input >> 56); this_array[index + 1] = (unsigned char)(input >> 48);
        this_array[index + 2] = (unsigned char)(input >> 40); this_array[index + 3] = (unsigned char)(input >> 32);
        this_array[index + 4] = (unsigned char)(input >> 24); this_array[index + 5] = (unsigned char)(input >> 16);
        this_array[index + 6] = (unsigned char)(input >> 8);  this_array[index + 7] = (unsigned char)(input >> 0);
    }
}
void unsigned_char_array_set_unsigned_short_at_index(unsigned char this_array[], int this_array_length, int index, unsigned short input) {
    if (!this_array || this_array_length == 0) return;
    if (0 <= index && (size_t)index + sizeof(input) <= (size_t)this_array_length) {
        this_array[index + 0] = (unsigned char)(input >> 8); this_array[index + 1] = (unsigned char)(input >> 0);
    }
}
int unsigned_char_convert_to_hex_string(char *outputHexString, unsigned char input_character) {
    if (!outputHexString) return -1;
    outputHexString[0] = legacy_nibble_hex((unsigned char)(input_character >> 4));
    outputHexString[1] = legacy_nibble_hex((unsigned char)(input_character & 0x0Fu));
    outputHexString[2] = '\0';
    return 0;
}
int unsigned_int_convert_to_hex_string(char *outputHexString, unsigned int input_integer) {
    int digits = (int)(sizeof(input_integer) * 2u), i;
    if (!outputHexString) return -1;
    for (i = 0; i < digits; i++) outputHexString[i] = legacy_nibble_hex((unsigned char)((input_integer >> ((digits - 1 - i) * 4)) & 0x0Fu));
    outputHexString[digits] = '\0';
    return 0;
}
int unsigned_long_long_get_number_of_byte_of_value(hps_cstr_ull_t input) { int bytes = 1; while ((input >> 8) != 0u) { bytes++; input >>= 8; } return bytes; }
int unsigned_short_convert_to_hex_string(char *outputHexString, unsigned short input_short) {
    int digits = (int)(sizeof(input_short) * 2u), i;
    if (!outputHexString) return -1;
    for (i = 0; i < digits; i++) outputHexString[i] = legacy_nibble_hex((unsigned char)((input_short >> ((digits - 1 - i) * 4)) & 0x0Fu));
    outputHexString[digits] = '\0';
    return 0;
}
unsigned int unsigned_short_get_number_of_digits_of_value(unsigned short input) { unsigned int d = 0u; do { input /= 10u; ++d; } while (input != 0u); return d; }
static void str_trim_right(char* io_lpszText, unsigned char i_by_char) {
    int w_len, idx; if (!io_lpszText) return; w_len = (int)hps_cstr_length(io_lpszText); if (w_len <= 0) return; idx = w_len - 1;
    while (idx >= 0 && (unsigned char)io_lpszText[idx] == i_by_char) { io_lpszText[idx] = '\0'; idx--; }
}
static unsigned short str_trim_left(char* io_lpszText, unsigned char i_by_char) {
    unsigned short idx = 0u, w_len; if (!io_lpszText) return 0u; w_len = (unsigned short)hps_cstr_length(io_lpszText); if (w_len == 0u) return 0u;
    while (idx < w_len && (unsigned char)io_lpszText[idx] == i_by_char) idx++;
    if (idx > 0u) { unsigned short rem = (unsigned short)(w_len - idx); hps_memmove(io_lpszText, io_lpszText + idx, (size_t)rem + 1u); }
    return idx;
}
char* common_sub_string(char *destination_string, const char *source_string, int beggining_index, int length) { return string_substring_from_index_to_length(destination_string, source_string, beggining_index, length); }
void common_pad_left(char* sz_data, int n_length, char c_pad) {
    int n_data_length; if (!sz_data) return; n_data_length = (int)hps_cstr_length(sz_data);
    if (n_data_length < n_length) { int pad_count = n_length - n_data_length; hps_memmove(sz_data + pad_count, sz_data, (size_t)n_data_length + 1u); hps_memset(sz_data, (unsigned char)c_pad, (size_t)pad_count); }
}
void common_trim_left(char* sz_text, char trimchar) { if (sz_text) (void)str_trim_left(sz_text, (unsigned char)trimchar); }
long int common_atol(const char *sz) { long int ret = 0; if (!sz) return 0; while (*sz) { if (*sz > '9' || *sz < '0') break; ret = (ret * 10) + (*sz - '0'); sz++; } return ret; }
void _str_rev(const char *_in_str, char *_out_str) { size_t len, i; if (!_in_str || !_out_str) return; len = hps_cstr_length(_in_str); for (i = 0u; i < len; i++) _out_str[i] = _in_str[len - i - 1u]; _out_str[len] = '\0'; }
void str_trim_space(char* io_lpszText) { (void)str_trim_left(io_lpszText, (unsigned char)' '); str_trim_right(io_lpszText, (unsigned char)' '); }
static bool legacy_is_delim(char ch, const char *delims) { size_t i = 0u; if (!delims) return false; while (delims[i] != '\0') { if (delims[i] == ch) return true; i++; } return false; }
int utility_parse_string_by_character(char *string, const char *splitString, char *output[]) {
    int count = 0; char *p = string; if (!string || !splitString || !output) return 0;
    while (*p != '\0') {
        while (*p != '\0' && legacy_is_delim(*p, splitString)) *p++ = '\0';
        if (*p == '\0') break;
        output[count++] = p;
        while (*p != '\0' && !legacy_is_delim(*p, splitString)) p++;
    }
    return count;
}
