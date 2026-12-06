#if !(defined(_S80_POS) || (defined(__arm__) && !defined(__linux__) && !defined(__unix__)))
#  include <stdio.h>
#endif
#include <string.h>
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

HPS_STATIC_INLINE int hps_strict_c89_vsnprintf(char *buf, size_t size, const char *fmt, va_list args) {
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

/* ==========================================================================
 * Legacy string & byte-buffer helpers
 * ========================================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hps/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(legacy_cstr_buf_pool, 512u, 8u)
static char g_szTempBuffer[256] = { 0 };
static bool legacy_char_is_decimal(char c) { return (c >= '0' && c <= '9'); }

int string_length(unsigned char* thisString) {
	int lengthOfthisString = 0;
	if (thisString == NULL) {
		return 0;
	}
	//while (*thisString!= '\0'/*0*/) {
	//	thisString++;
	//	lengthOfthisString++;
	//}
	while (*(thisString++)) {
		lengthOfthisString++;
	}
	return lengthOfthisString;
}
bool string_isEmpty(const char* const thisString) {
	if (thisString == NULL) {  //(thisString == NULL) checks if the pointer is a null pointer (for ensuring it’s a valid pointer to continue).
		return true;           // string is null, in other word string is not valid pointer and it should not continue because program has unknown behavior, potentially crash
	}
	if (*thisString == '\0') {  //(*thisString == '\0') checks if the first character is the null-terminator (an empty string would start with a '\0').
		return true;            // The string has content
	}
	// If you’re checking for a non-empty string, it’s important to check for NULL first because dereferencing a NULL pointer (which would happen in the *p check) would lead to undefined behavior, potentially crashing your program.
	return false;  // The string is not empty or not NULL
}
bool string_hasContent(const char* const thisString) {
	return (!string_isEmpty(thisString));
}
bool string_isDecimal(const char* const thisString) {
	char* p = (char*)thisString;
	if (!thisString || strlen(thisString) == 0) {
		return false;
	}
	while (*p) {
		switch (legacy_char_is_decimal(*p)) {
		case true:
			break;
		case false:
			return false;
		}
		p++;
	}
	return true;
}
int string_getEmptySpace(unsigned char* thisString, int thisStringTotalLength) {
	return ((thisStringTotalLength - 1) - string_length(thisString));
}
unsigned char* string_copy(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString) {
	if (thisString == NULL) {
		return NULL;
	}
	if (thisStringTotalLength == 0 || thisStringTotalLength < 0) {
		return NULL;
	}
	//=============================================================================================================================
	int inputStringLength = string_length(inputString);
	//=============================================================================================================================
	int lengthMustBeCopied = 0;
	if (inputStringLength > thisStringTotalLength - 1) {
		lengthMustBeCopied = thisStringTotalLength - 1;
	}
	else {
		lengthMustBeCopied = inputStringLength;
	}
	int i = 0;
	for (i = 0; i < lengthMustBeCopied; i++) {
		*(thisString + i) = *(inputString + i);
	}
	thisString[i] = '\0';
	//=============================================================================================================================
	int thisStringRemainSpace = (thisStringTotalLength - inputStringLength);
	memset(&thisString[i], 0, thisStringRemainSpace);
	//=============================================================================================================================
	return thisString;
}
char* string_concatenate(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString) {
	//=============================================================================================================================
	if (thisString == NULL || (thisStringTotalLength == 0)) {
		return NULL;//there is null string and no string
	}
	//=============================================================================================================================
	int inputStringLength = string_length(inputString);
	if ((inputString == NULL) || (inputStringLength == 0)) {
		return thisString;//there is no string for concatenating
	}
	//=============================================================================================================================
	int thisStringEmptySpace = string_getEmptySpace(thisString, thisStringTotalLength);
	if (thisStringEmptySpace == 0) {
		return thisString;//there is no space for concatenating
	}
	//=============================================================================================================================
	int lengthCanBeConcatenated = 0;
	if (string_length(inputString) >= thisStringEmptySpace) {
		lengthCanBeConcatenated = thisStringEmptySpace;
	}
	else {
		lengthCanBeConcatenated = inputStringLength;
	}
	//=============================================================================================================================
	int currentIndexOfThisString = string_length(thisString);
	int currentIndexOfInputString = 0;
	while (currentIndexOfInputString < lengthCanBeConcatenated) {
		thisString[currentIndexOfThisString] = inputString[currentIndexOfInputString];
		currentIndexOfThisString++;
		currentIndexOfInputString++;
	}
	//=============================================================================================================================
	thisString[currentIndexOfThisString] = '\0';
	//=============================================================================================================================
	int thisStringRemainSpace = thisStringTotalLength - currentIndexOfThisString;//thisStringTotalLength - string_length(thisString)
	memset(&thisString[currentIndexOfThisString], 0, thisStringRemainSpace);
	//=============================================================================================================================
	return thisString;
	//=============================================================================================================================
}
char* string_subStringFromIndex(char* outputString, const char* inputString, int startIndex) {
	return string_substringFromIndexToLength(outputString, inputString, startIndex, strlen(inputString) - startIndex);
}
char* string_substringFromIndexToLength(char* outputString, const char* inputString, int startIndex, int length) {
	int currentIndex = 0;
	while (currentIndex < length) {
		*(outputString + currentIndex) = *(inputString + startIndex + currentIndex);
		currentIndex++;
	}
	outputString[currentIndex] = '\0';
	return outputString;
}
unsigned long long string_convertStringAsDecimalBaseToUnsignedLongLong( char* thisString) {
	char* pointerToString;
	return strtoull(thisString, &pointerToString, 10);
}
void string_convertAsciiStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, char* inputAsciiString) {
	int loop = 0;
	int i = 0;
	while (inputAsciiString[loop] != '\0') {
		outputArray[i++] = inputAsciiString[loop++];
	}
	*outputArrayLength = i;
}
int string_convertHexStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, unsigned char* inputHexString) {
	char s[500] = "";
	int lengthOfOutputArray = 0;
	int i = 0;
	char temporary[2 + 1] = { 0 };
	//==============================================================================================
	switch (strlen(inputHexString) % 2) {
	case 0:


		lengthOfOutputArray = (strlen(inputHexString) / 2);
		for (i = 0; i < lengthOfOutputArray; i++) {
			memset(temporary, 0, sizeof(temporary));
			memcpy(temporary, inputHexString + (i * 2), 2);
			sscanf(temporary, "%02hhX", &outputArray[i]);
		}
		break;
	case 1:

		lengthOfOutputArray = (strlen(inputHexString) / 2) + 1;

		for (i = 0; i < lengthOfOutputArray; i++) {
			memset(temporary, 0, sizeof(temporary));
			memcpy(temporary, inputHexString + (i * 2) + 1, 2);
			sscanf(temporary, "%02hhX", &outputArray[i + 1]);
		}
		{
			strcpy(&temporary[0], "0");
			strncpy(&temporary[1], &inputHexString[0], 1);
			sscanf(temporary, "%02hhX", &outputArray[0]);
		}
		break;
	}
	//==============================================================================================
	*outputArrayLength = lengthOfOutputArray;
	return lengthOfOutputArray;
}
int unsignedCharArray_convertToCharacterString(unsigned char* outputCharString, unsigned char inputArray[], int inputArrayLength) {
	int i;
	for (i = 0; i < inputArrayLength; i++) {
		if (inputArray[i] == 0) {
			sprintf(outputCharString + (i), "%c", '0');
		}
		else {
			sprintf(outputCharString + (i), "%c", (unsigned char)inputArray[i]);
		}
	}
	outputCharString[i] = '\0';
	return i;
}
int string_convertHexStringToAsciiString(char* outputAsciiString, int outputAsciiStringTotalLength, char* inputHexString) {
	if (inputHexString != NULL && outputAsciiString != NULL) {
		//=============================================================================================================================
		int inputHexStringLength = string_length(inputHexString);
		if (outputAsciiStringTotalLength < (inputHexStringLength / 2) + 1) {
			memset(outputAsciiString, 0, outputAsciiStringTotalLength);
			return 0;
		}
		//=============================================================================================================================
		unsigned char* outputArray = (unsigned char*)legacy_cstr_buf_pool_malloc((inputHexStringLength / 2) * sizeof(unsigned char));
		int outputArrayLength = 0;
		if (outputArray == NULL) {
			memset(outputAsciiString, 0, outputAsciiStringTotalLength);
			return -1;
		}
		//=============================================================================================================================
		string_convertHexStringToUnsignedCharArray(outputArray, &outputArrayLength, inputHexString);

		//=============================================================================================================================
		int outputAsciiStringLength = unsignedCharArray_convertToCharacterString(outputAsciiString, outputArray, outputArrayLength);
		//=============================================================================================================================
		legacy_cstr_buf_pool_free_ptr(outputArray);
		//=============================================================================================================================
		return outputAsciiStringLength;
	}
	else {
		return 0;
	}
}
int unsignedCharArray_convertToHexString(unsigned char* outputHexString, unsigned char inputArray[], int inputArrayLength) {
	int i;
	for (i = 0; i < inputArrayLength; i++) {

		sprintf(outputHexString + (i * 2), "%02hhX", inputArray[i]);

	}
	outputHexString[i * 2] = '\0';
	return (i * 2);
}
void unsignedCharArray_delete(unsigned char* thisArray) {
	
	legacy_cstr_buf_pool_free_ptr(thisArray);
}
unsigned char* unsignedCharArray_new(int length) {
	unsigned char* unsignedCharArray = (unsigned char*)legacy_cstr_buf_pool_malloc(length * sizeof(unsigned char));
	if (unsignedCharArray == NULL) {
		return NULL;
	}
	memset(unsignedCharArray, 0, length * sizeof(unsigned char));
	return unsignedCharArray;
}
void unsignedCharArray_reset(unsigned char thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 24;
		(*(thisArray + index + 1)) = input >> 16;
		(*(thisArray + index + 2)) = input >> 8;
		(*(thisArray + index + 3)) = input >> 0;
	}
	return;
}
void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned long long input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 56;
		(*(thisArray + index + 1)) = input >> 48;
		(*(thisArray + index + 2)) = input >> 40;
		(*(thisArray + index + 3)) = input >> 32;
		(*(thisArray + index + 4)) = input >> 24;
		(*(thisArray + index + 5)) = input >> 16;
		(*(thisArray + index + 6)) = input >> 8;
		(*(thisArray + index + 7)) = input >> 0;

	}
	return;
}
void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 8;
		(*(thisArray + index + 1)) = input >> 0;
	}
	return;
}
char unsignedChar_convertToHexString(unsigned char* outputHexString, unsigned char inputCharacter) {
	if (0 > inputCharacter || inputCharacter > 255/*0xFF*/) {
		return -1;
	}
	sprintf(outputHexString, "%02hhX", inputCharacter);
	outputHexString[1 * 2] = '\0';
	return 0;
}
char unsignedInt_convertToHexString(unsigned char* outputHexString, unsigned int inputInteger) {
	if (0 > inputInteger || inputInteger > 4294967295/*0xFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputInteger)) {
		case 2:
			sprintf(outputHexString, "%04X", inputInteger);
			break;
		case 4:
			sprintf(outputHexString, "%08X", inputInteger);
			break;
	}
	return 0;
}
int unsignedLongLong_getNumberOfByteOfValue(unsigned long long input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
char unsignedShort_convertToHexString(unsigned char* outputHexString, unsigned short inputShort) {
	if (0 > inputShort || inputShort > 65535/*0xFFFF*/) {
		return -1;
	}
	switch (sizeof(inputShort)) {
		case 2:
			sprintf(outputHexString, "%04hX", inputShort);
			break;
		case 4:
			sprintf(outputHexString, "%08hX", inputShort);
			break;
	}
	return 0;
}
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}

/* Additional string utilities */

static void strTrimRight(char* io_lpszText, unsigned char i_byChar) {
	signed char Index = 0, wLen;

	memset(g_szTempBuffer, 0, sizeof(g_szTempBuffer));
	wLen = (signed char) strlen((char *)io_lpszText);
	if (!wLen)
		return;
	Index = wLen - 1;
	while (io_lpszText[Index] == i_byChar) {
		Index--;
		if (Index <= 0)
			return;
	}
	Index++;
	strncpy(g_szTempBuffer, io_lpszText, Index);
	g_szTempBuffer[Index] = 0;
	memset(io_lpszText, 0, wLen);
	strcpy(io_lpszText, g_szTempBuffer);
}
static unsigned short strTrimLeft(char* io_lpszText, unsigned char i_byChar) {
	unsigned short Index = 0;
	unsigned short wLen;

	memset(g_szTempBuffer, 0, sizeof(g_szTempBuffer));
	wLen = (unsigned short)strlen((char *)io_lpszText);
	if (!wLen)
		return 0;
	while (io_lpszText[Index] == i_byChar) {
		Index++;
		if (Index > wLen)
			return 0;
	}
	if (Index == wLen) {
		io_lpszText[0] = '\0';
		return Index;
	}
	strcpy(g_szTempBuffer, io_lpszText + Index);
	memset(io_lpszText, 0, wLen);
	memcpy(io_lpszText, g_szTempBuffer, wLen - Index);
	io_lpszText[wLen - Index] = 0;

	return Index;
}
char* common_SubString(char *destinationString, const char *sourceString, int begginingIndex, int length) {
	// copy n characters from source string starting from
	// beg index into destination
	strncpy(destinationString, (sourceString + begginingIndex), length);
	// return the destination string
	return destinationString;
}
void common_PadLeft(char* szData, int nLength, char cPad) {
    int nDataLength = strlen(szData);
    if (nDataLength < nLength) {
        char* szTemp = (char*)legacy_cstr_buf_pool_malloc((size_t)(nLength + 1));
        memset(szTemp, cPad, nLength - nDataLength);
        strcpy(szTemp + (nLength - nDataLength), szData);
        strcpy(szData, szTemp);
        (void)legacy_cstr_buf_pool_free_ptr(szTemp);
    }
}
void common_trimLeft(char* szText, char trimchar) {
	char* szOrig = szText;
	while ((*szText) == trimchar) {
		szText++;
	}
	strcpy(szOrig, szText);
}
long int common_atol(char* sz) {
    long int ret = 0;
    while(*sz) {
		if (*sz > '9' || *sz < '0') {
            break;
        }
        ret *= 10;
        ret += (*sz - '0');
        sz++;
    }
    return ret;
}
void _StrRev(char *_InStr, char *_OutStr) {
	char _Str[32] = { 0 };
	unsigned int i;
	for (i = 0; i < strlen(_InStr); i++) {
		_Str[i] = _InStr[strlen(_InStr) - i - 1];
	}
	_Str[strlen(_InStr)] = '\0';
	strcpy(_OutStr, _Str);
}
void strTrimSpace(char* io_lpszText){
	strTrimLeft(io_lpszText, ' ');
	strTrimRight(io_lpszText, ' ');
}
int utility_parseStringByCharacter(char* string, char* splitString, char* output[]) {
	char* token = strtok(string, splitString);
	int numberOfTokens = 0;
	// loop through the string to extract all other tokens
	while (token != NULL) {
		//printf("%s\n", token); //printing each token
		output[numberOfTokens] = token;
		token = strtok(NULL, splitString);
		numberOfTokens++;
	}
	return numberOfTokens;
}
