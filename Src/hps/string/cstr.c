#include "hps/base/hps_common.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hps/string/ascii.h"

#include "hps/string/cstr.h"
#include "hps/string/ascii.h"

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

static hps_inline int hps_strict_c89_vsnprintf(char *buf, size_t size, const char *fmt, va_list args) {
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

written = hps_strict_c89_vsnprintf(self + cur_len, remaining, format, args);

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
int string_length(unsigned char* thisString) { int len = 0; if (!thisString) return 0; while (thisString[len] != '\0') len++; return len; }
bool string_isEmpty(const char* const thisString) { return (!thisString || thisString[0] == '\0'); }
bool string_hasContent(const char* const thisString) { return !string_isEmpty(thisString); }
bool string_isDecimal(const char* const thisString) { const char* p = thisString; if (!thisString || thisString[0] == '\0') return false; while (*p) { if (!legacy_char_is_decimal(*p)) return false; p++; } return true; }
int string_getEmptySpace(unsigned char* thisString, int thisStringTotalLength) { return ((thisStringTotalLength - 1) - string_length(thisString)); }
unsigned char* string_copy(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString) {
    int inputLen, copyLen, i, remain;
    if (!thisString || thisStringTotalLength <= 0) return NULL;
    inputLen = string_length(inputString);
    copyLen = (inputLen > thisStringTotalLength - 1) ? (thisStringTotalLength - 1) : inputLen;
    for (i = 0; i < copyLen; i++) thisString[i] = inputString[i];
    thisString[i] = '\0';
    remain = thisStringTotalLength - i;
    if (remain > 0) hps_memset(&thisString[i], 0, (size_t)remain);
    return thisString;
}
char* string_concatenate(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString) {
    int inputLen, emptySpace, canConcat, curIdx, srcIdx, remain;
    if (!thisString || thisStringTotalLength == 0) return NULL;
    inputLen = string_length(inputString);
    if (!inputString || inputLen == 0) return (char*)thisString;
    emptySpace = string_getEmptySpace(thisString, thisStringTotalLength);
    if (emptySpace <= 0) return (char*)thisString;
    canConcat = (inputLen >= emptySpace) ? emptySpace : inputLen;
    curIdx = string_length(thisString); srcIdx = 0;
    while (srcIdx < canConcat) thisString[curIdx++] = inputString[srcIdx++];
    thisString[curIdx] = '\0';
    remain = thisStringTotalLength - curIdx;
    if (remain > 0) hps_memset(&thisString[curIdx], 0, (size_t)remain);
    return (char*)thisString;
}
char* string_subStringFromIndex(char* outputString, const char* inputString, int startIndex) {
    return string_substringFromIndexToLength(outputString, inputString, startIndex, (int)hps_cstr_length(inputString) - startIndex);
}
char* string_substringFromIndexToLength(char* outputString, const char* inputString, int startIndex, int length) {
    int idx = 0;
    if (!outputString || !inputString) return outputString;
    while (idx < length && inputString[startIndex + idx] != '\0') { outputString[idx] = inputString[startIndex + idx]; idx++; }
    outputString[idx] = '\0';
    return outputString;
}
hps_cstr_ull_t string_convertStringAsDecimalBaseToUnsignedLongLong(char* thisString) {
    hps_cstr_ull_t val = 0u; const char* p = thisString;
    if (!p) return 0u;
    while (*p == ' ' || *p == '\t') p++;
    while (*p >= '0' && *p <= '9') { val = (val * 10u) + (hps_cstr_ull_t)(*p - '0'); p++; }
    return val;
}
void string_convertAsciiStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, char* inputAsciiString) {
    int i = 0;
    if (!outputArray || !inputAsciiString) { if (outputArrayLength) *outputArrayLength = 0; return; }
    while (inputAsciiString[i] != '\0') { outputArray[i] = (unsigned char)inputAsciiString[i]; i++; }
    if (outputArrayLength) *outputArrayLength = i;
}
int string_convertHexStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, unsigned char* inputHexString) {
    int hexLen = string_length(inputHexString), outLen = 0, i;
    if (!outputArray || !inputHexString || hexLen == 0) { if (outputArrayLength) *outputArrayLength = 0; return 0; }
    if ((hexLen % 2) == 0) {
        outLen = hexLen / 2;
        for (i = 0; i < outLen; i++) outputArray[i] = (unsigned char)((legacy_hex_nibble((char)inputHexString[i * 2]) << 4) | legacy_hex_nibble((char)inputHexString[i * 2 + 1]));
    } else {
        outLen = (hexLen / 2) + 1;
        outputArray[0] = (unsigned char)legacy_hex_nibble((char)inputHexString[0]);
        for (i = 0; i < (hexLen / 2); i++) outputArray[i + 1] = (unsigned char)((legacy_hex_nibble((char)inputHexString[i * 2 + 1]) << 4) | legacy_hex_nibble((char)inputHexString[i * 2 + 2]));
    }
    if (outputArrayLength) *outputArrayLength = outLen;
    return outLen;
}
int unsignedCharArray_convertToCharacterString(unsigned char* outputCharString, unsigned char inputArray[], int inputArrayLength) {
    int i;
    if (!outputCharString || !inputArray) return 0;
    for (i = 0; i < inputArrayLength; i++) outputCharString[i] = (inputArray[i] == 0u) ? (unsigned char)'0' : inputArray[i];
    outputCharString[i] = '\0';
    return i;
}
int string_convertHexStringToAsciiString(char* outputAsciiString, int outputAsciiStringTotalLength, char* inputHexString) {
    int hexLen, outAsciiLen = 0; unsigned char* outArr;
    if (!inputHexString || !outputAsciiString) return 0;
    hexLen = string_length((unsigned char*)inputHexString);
    if (outputAsciiStringTotalLength < (hexLen / 2) + 1) { hps_memset(outputAsciiString, 0, (size_t)outputAsciiStringTotalLength); return 0; }
    outArr = (unsigned char*)legacy_cstr_buf_pool_malloc((size_t)(hexLen / 2 + 1));
    if (!outArr) { hps_memset(outputAsciiString, 0, (size_t)outputAsciiStringTotalLength); return -1; }
    { int arrLen = 0; string_convertHexStringToUnsignedCharArray(outArr, &arrLen, (unsigned char*)inputHexString); outAsciiLen = unsignedCharArray_convertToCharacterString((unsigned char*)outputAsciiString, outArr, arrLen); }
    (void)legacy_cstr_buf_pool_free_ptr(outArr);
    return outAsciiLen;
}
int unsignedCharArray_convertToHexString(unsigned char* outputHexString, unsigned char inputArray[], int inputArrayLength) {
    int i;
    if (!outputHexString || !inputArray) return 0;
    for (i = 0; i < inputArrayLength; i++) { outputHexString[i * 2] = (unsigned char)legacy_nibble_hex((unsigned char)(inputArray[i] >> 4)); outputHexString[i * 2 + 1] = (unsigned char)legacy_nibble_hex((unsigned char)(inputArray[i] & 0x0Fu)); }
    outputHexString[i * 2] = '\0';
    return (i * 2);
}
void unsignedCharArray_delete(unsigned char* thisArray) { (void)legacy_cstr_buf_pool_free_ptr(thisArray); }
unsigned char* unsignedCharArray_new(int length) { unsigned char* arr; if (length <= 0) return NULL; arr = (unsigned char*)legacy_cstr_buf_pool_malloc((size_t)length); if (arr) hps_memset(arr, 0, (size_t)length); return arr; }
void unsignedCharArray_reset(unsigned char thisArray[], int thisArrayLength) { if (thisArray && thisArrayLength > 0) hps_memset(thisArray, 0, (size_t)thisArrayLength * sizeof(thisArray[0])); }
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input) {
    if (!thisArray || thisArrayLength == 0) return;
    if (0 <= index && (size_t)index + sizeof(input) <= (size_t)thisArrayLength) {
        thisArray[index + 0] = (unsigned char)(input >> 24); thisArray[index + 1] = (unsigned char)(input >> 16);
        thisArray[index + 2] = (unsigned char)(input >> 8);  thisArray[index + 3] = (unsigned char)(input >> 0);
    }
}
void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, hps_cstr_ull_t input) {
    if (!thisArray || thisArrayLength == 0) return;
    if (0 <= index && (size_t)index + sizeof(input) <= (size_t)thisArrayLength) {
        thisArray[index + 0] = (unsigned char)(input >> 56); thisArray[index + 1] = (unsigned char)(input >> 48);
        thisArray[index + 2] = (unsigned char)(input >> 40); thisArray[index + 3] = (unsigned char)(input >> 32);
        thisArray[index + 4] = (unsigned char)(input >> 24); thisArray[index + 5] = (unsigned char)(input >> 16);
        thisArray[index + 6] = (unsigned char)(input >> 8);  thisArray[index + 7] = (unsigned char)(input >> 0);
    }
}
void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input) {
    if (!thisArray || thisArrayLength == 0) return;
    if (0 <= index && (size_t)index + sizeof(input) <= (size_t)thisArrayLength) {
        thisArray[index + 0] = (unsigned char)(input >> 8); thisArray[index + 1] = (unsigned char)(input >> 0);
    }
}
char unsignedChar_convertToHexString(unsigned char* outputHexString, unsigned char inputCharacter) {
    if (!outputHexString) return -1;
    outputHexString[0] = (unsigned char)legacy_nibble_hex((unsigned char)(inputCharacter >> 4));
    outputHexString[1] = (unsigned char)legacy_nibble_hex((unsigned char)(inputCharacter & 0x0Fu));
    outputHexString[2] = '\0';
    return 0;
}
char unsignedInt_convertToHexString(unsigned char* outputHexString, unsigned int inputInteger) {
    int digits = (int)(sizeof(inputInteger) * 2u), i;
    if (!outputHexString) return -1;
    for (i = 0; i < digits; i++) outputHexString[i] = (unsigned char)legacy_nibble_hex((unsigned char)((inputInteger >> ((digits - 1 - i) * 4)) & 0x0Fu));
    outputHexString[digits] = '\0';
    return 0;
}
int unsignedLongLong_getNumberOfByteOfValue(hps_cstr_ull_t input) { int bytes = 1; while ((input >> 8) != 0u) { bytes++; input >>= 8; } return bytes; }
char unsignedShort_convertToHexString(unsigned char* outputHexString, unsigned short inputShort) {
    int digits = (int)(sizeof(inputShort) * 2u), i;
    if (!outputHexString) return -1;
    for (i = 0; i < digits; i++) outputHexString[i] = (unsigned char)legacy_nibble_hex((unsigned char)((inputShort >> ((digits - 1 - i) * 4)) & 0x0Fu));
    outputHexString[digits] = '\0';
    return 0;
}
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input) { unsigned int d = 0u; do { input /= 10u; ++d; } while (input != 0u); return d; }
static void strTrimRight(char* io_lpszText, unsigned char i_byChar) {
    int wLen, idx; if (!io_lpszText) return; wLen = (int)hps_cstr_length(io_lpszText); if (wLen <= 0) return; idx = wLen - 1;
    while (idx >= 0 && (unsigned char)io_lpszText[idx] == i_byChar) { io_lpszText[idx] = '\0'; idx--; }
}
static unsigned short strTrimLeft(char* io_lpszText, unsigned char i_byChar) {
    unsigned short idx = 0u, wLen; if (!io_lpszText) return 0u; wLen = (unsigned short)hps_cstr_length(io_lpszText); if (wLen == 0u) return 0u;
    while (idx < wLen && (unsigned char)io_lpszText[idx] == i_byChar) idx++;
    if (idx > 0u) { unsigned short rem = (unsigned short)(wLen - idx); hps_memmove(io_lpszText, io_lpszText + idx, (size_t)rem + 1u); }
    return idx;
}
char* common_SubString(char *destinationString, const char *sourceString, int begginingIndex, int length) { return string_substringFromIndexToLength(destinationString, sourceString, begginingIndex, length); }
void common_PadLeft(char* szData, int nLength, char cPad) {
    int nDataLength; if (!szData) return; nDataLength = (int)hps_cstr_length(szData);
    if (nDataLength < nLength) { int padCount = nLength - nDataLength; hps_memmove(szData + padCount, szData, (size_t)nDataLength + 1u); hps_memset(szData, (unsigned char)cPad, (size_t)padCount); }
}
void common_trimLeft(char* szText, char trimchar) { if (szText) (void)strTrimLeft(szText, (unsigned char)trimchar); }
long int common_atol(char* sz) { long int ret = 0; if (!sz) return 0; while (*sz) { if (*sz > '9' || *sz < '0') break; ret = (ret * 10) + (*sz - '0'); sz++; } return ret; }
void _StrRev(char *_InStr, char *_OutStr) { size_t len, i; if (!_InStr || !_OutStr) return; len = hps_cstr_length(_InStr); for (i = 0u; i < len; i++) _OutStr[i] = _InStr[len - i - 1u]; _OutStr[len] = '\0'; }
void strTrimSpace(char* io_lpszText) { (void)strTrimLeft(io_lpszText, (unsigned char)' '); strTrimRight(io_lpszText, (unsigned char)' '); }
static bool legacy_is_delim(char ch, const char *delims) { size_t i = 0u; if (!delims) return false; while (delims[i] != '\0') { if (delims[i] == ch) return true; i++; } return false; }
int utility_parseStringByCharacter(char* string, char* splitString, char* output[]) {
    int count = 0; char *p = string; if (!string || !splitString || !output) return 0;
    while (*p != '\0') {
        while (*p != '\0' && legacy_is_delim(*p, splitString)) *p++ = '\0';
        if (*p == '\0') break;
        output[count++] = p;
        while (*p != '\0' && !legacy_is_delim(*p, splitString)) p++;
    }
    return count;
}
