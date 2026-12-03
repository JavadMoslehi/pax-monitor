#if !(defined(_S80_POS) || (defined(__arm__) && !defined(__linux__) && !defined(__unix__)))
#  include <stdio.h>
#endif
#include <string.h>
#include "hps/string/cstr.h"
#include "hps/string/ascii.h"

/* =========================== Internal helpers ============================ */

static size_t hps__bounded_strlen(const char *s, size_t max_count) {
    size_t i = 0U;
    if ((s == NULL) || (max_count == 0U)) {
        return 0U;
    }
    while ((i < max_count) && (s[i] != '\0')) {
        ++i;
    }
    return i;
}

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
        memcpy(self, input, to_copy);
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
        memcpy(self + cur_len, input, to_copy);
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

/* ============================ Formatted append ============================ */
enum {
    HPS_INTERNAL_INT_BUF_SIZE = 32U
};
static size_t hps_internal_utoa(unsigned long value, const unsigned int base, const bool uppercase,
                                 char out[HPS_INTERNAL_INT_BUF_SIZE]) {
    const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    char tmp[HPS_INTERNAL_INT_BUF_SIZE];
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

static int hps_strict_c89_vsnprintf(char *buf, size_t size, const char *fmt, va_list args) {
    size_t written = 0U;
    const char *p;


    if (fmt == NULL) {
        return -1;
    }

    for (p = fmt; *p != '\0'; ++p) {
        if (*p != '%') {
            if (buf != NULL && written + 1U < size) {
                buf[written] = *p;
            }
            written++;
            continue;
        }

        ++p;

        switch (*p) {
            case 's': {
                const char *str = va_arg(args, const char *);
                if (str == NULL) {
                    str = "(null)";
                }
                while (*str != '\0') {
                    if (buf != NULL && written + 1U < size) {
                        buf[written] = *str;
                    }
                    written++;
                    ++str;
                }
                break;
            }

            case 'c': {
                char c = (char)va_arg(args, int);
                if (buf != NULL && written + 1U < size) {
                    buf[written] = c;
                }
                written++;
                break;
            }

            case 'd':
            case 'i': {
                long val = (long)va_arg(args, int);
                char num_buf[HPS_INTERNAL_INT_BUF_SIZE];
                size_t num_len;
                size_t i;

                if (val < 0) {
                    if (buf != NULL && written + 1U < size) {
                        buf[written] = '-';
                    }
                    written++;
                    val = -val;
                }

                num_len = hps_internal_utoa((unsigned long)val, 10U, 0, num_buf);
                for (i = 0U; i < num_len; ++i) {
                    if (buf != NULL && written + 1U < size) {
                        buf[written] = num_buf[i];
                    }
                    written++;
                }
                break;
            }

            case 'u': {
                unsigned long val = (unsigned long)va_arg(args, unsigned int);
                char num_buf[HPS_INTERNAL_INT_BUF_SIZE];
                size_t num_len = hps_internal_utoa(val, 10U, 0, num_buf);
                size_t i;

                for (i = 0U; i < num_len; ++i) {
                    if (buf != NULL && written + 1U < size) {
                        buf[written] = num_buf[i];
                    }
                    written++;
                }
                break;
            }

            case 'x':
            case 'X': {
                unsigned long val = (unsigned long)va_arg(args, unsigned int);
                char num_buf[HPS_INTERNAL_INT_BUF_SIZE];
                size_t num_len = hps_internal_utoa(val, 16U, (*p == 'X'), num_buf);
                size_t i;

                for (i = 0U; i < num_len; ++i) {
                    if (buf != NULL && written + 1U < size) {
                        buf[written] = num_buf[i];
                    }
                    written++;
                }
                break;
            }

            case 'p': {
                void *ptr = va_arg(args, void *);
                if (ptr == NULL) {
                    const char *nil = "(nil)";
                    while (*nil != '\0') {
                        if (buf != NULL && written + 1U < size) {
                            buf[written] = *nil;
                        }
                        written++;
                        ++nil;
                    }
                } else {
                    char num_buf[HPS_INTERNAL_INT_BUF_SIZE];
                    size_t num_len;
                    size_t i;

                    if (buf != NULL && written + 1U < size) { buf[written] = '0'; }
                    written++;
                    if (buf != NULL && written + 1U < size) { buf[written] = 'x'; }
                    written++;

                    num_len = hps_internal_utoa((unsigned long)(uintptr_t)ptr, 16U, 0, num_buf);
                    for (i = 0U; i < num_len; ++i) {
                        if (buf != NULL && written + 1U < size) {
                            buf[written] = num_buf[i];
                        }
                        written++;
                    }
                }
                break;
            }

            case '%': {
                if (buf != NULL && written + 1U < size) {
                    buf[written] = '%';
                }
                written++;
                break;
            }

            default:
                if (buf != NULL && written + 1U < size) {
                    buf[written] = *p;
                }
                written++;
                break;
        }
    }

    if (buf != NULL && size > 0U) {
        if (written < size) {
            buf[written] = '\0';
        } else {
            buf[size - 1U] = '\0';
        }
    }

    return (int)written;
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

#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L) && !(defined(_S80_POS) || (defined(__arm__) && !defined(__linux__) && !defined(__unix__)))
        written = vsnprintf(self + cur_len, remaining, format, args);
#elif defined(_MSC_VER)
        written = _vsnprintf(self + cur_len, remaining, format, args);
#else
        written = hps_strict_c89_vsnprintf(self + cur_len, remaining, format, args);
#endif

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
