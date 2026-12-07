#ifndef HPS_STRING_CSTR_H
#define HPS_STRING_CSTR_H
#include "hps/base/hps_bool.h"
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif





/* Basics */
bool hps_cstr_is_empty(const char *self);
bool hps_cstr_has_content(const char *self);
size_t hps_cstr_length(const char *self);

/* Copy */
char *hps_cstr_copy(char *self, const size_t self_capacity, const char *input);
char *hps_cstr_copy_n(char *self, const size_t self_capacity, const char *input, const size_t length);
char *hps_cstr_copy_range(char *self, const size_t self_capacity, const char *input,
                           const size_t from_index, const size_t to_index);

/* Append */
char *hps_cstr_append(char *self, const size_t self_capacity, const char *input);
char *hps_cstr_append_n(char *self, const size_t self_capacity, const char *input, const size_t length);
char *hps_cstr_append_range(char *self, const size_t self_capacity, const char *input,
                             const size_t from_index, const size_t to_index);

/* Comparisons */
bool hps_cstr_equals(const char *left, const char *right);
bool hps_cstr_equals_case(const char *left, const char *right);
bool hps_cstr_equals_n(const char *left, const char *right, const size_t length);
bool hps_cstr_equals_n_case(const char *left, const char *right, const size_t length, const bool ignore_case);

/* Case conversions */
char *hps_cstr_tolower(char *self, const size_t self_capacity, const char *input);
char *hps_cstr_toupper(char *self, const size_t self_capacity, const char *input);
char *hps_cstr_tolower_n(char *self, const size_t self_capacity, const char *input, const size_t length);
char *hps_cstr_toupper_n(char *self, const size_t self_capacity, const char *input, const size_t length);
char *hps_cstr_tolower_range(char *self, const size_t self_capacity, const char *input,
                              const size_t from_index, const size_t to_index);
char *hps_cstr_toupper_range(char *self, const size_t self_capacity, const char *input,
                              const size_t from_index, const size_t to_index);

/* Predicates */
bool hps_cstr_is_number(const char *self);
bool hps_cstr_is_alpha(const char *self);
bool hps_cstr_is_alphanumeric(const char *self);
bool hps_cstr_is_number_n(const char *self, const size_t length);
bool hps_cstr_is_alpha_n(const char *self, const size_t length);
bool hps_cstr_is_alphanumeric_n(const char *self, const size_t length);
bool hps_buf_is_number(const char *buf, const size_t len);
bool hps_buf_is_alpha(const char *buf, const size_t len);

/* Formatted append */
bool hps_cstr_append_vformat(char *self, const size_t capacity, const char *format, va_list args);
bool hps_cstr_append_format(char *self, const size_t capacity, const char *format, ...);


bool hps_buffer_is_alpha(const char *buf, const size_t len) ;

bool hps_buffer_is_number(const char *buf, const size_t len) ;



/* Legacy string & byte-buffer utilities */
int string_length(unsigned char* thisString);
bool string_isEmpty(const char* const thisString);
bool string_hasContent(const char* const thisString);
bool string_isDecimal(const char* const thisString);
int string_getEmptySpace(unsigned char* thisString, int thisStringTotalLength);
unsigned char* string_copy(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString);
char* string_concatenate(unsigned char* thisString, int thisStringTotalLength, unsigned char* inputString);
char* string_subStringFromIndex(char* outputString, const char* inputString, int startIndex);
char* string_substringFromIndexToLength(char* outputString, const char* inputString, int startIndex, int length);
/* Preserve the legacy unsigned-long-long ABI in compilers that supply it. */
#if (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L) || \
    (defined(__cplusplus) && __cplusplus >= 201103L)
typedef unsigned long long hps_cstr_ull_t;
#elif defined(__GNUC__) || defined(__clang__)
# if defined(__cplusplus) && (defined(__clang__) || __GNUC__ * 100 + __GNUC_MINOR__ >= 406)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wlong-long"
# endif
__extension__ typedef unsigned long long hps_cstr_ull_t;
# if defined(__cplusplus) && (defined(__clang__) || __GNUC__ * 100 + __GNUC_MINOR__ >= 406)
#  pragma GCC diagnostic pop
# endif
#elif defined(_MSC_VER)
typedef unsigned __int64 hps_cstr_ull_t;
#else
typedef uint64_t hps_cstr_ull_t;
#endif

hps_cstr_ull_t string_convertStringAsDecimalBaseToUnsignedLongLong(char* thisString);
void string_convertAsciiStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, char* inputAsciiString);
int string_convertHexStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, unsigned char* inputHexString);
int unsignedCharArray_convertToCharacterString(unsigned char* outputCharString, unsigned char inputArray[], int inputArrayLength);
int string_convertHexStringToAsciiString(char* outputAsciiString, int outputAsciiStringTotalLength, char* inputHexString);
int unsignedCharArray_convertToHexString(unsigned char* outputHexString, unsigned char inputArray[], int inputArrayLength);
void unsignedCharArray_delete(unsigned char* thisArray);
unsigned char* unsignedCharArray_new(int length);
void unsignedCharArray_reset(unsigned char thisArray[], int thisArrayLength);
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input);
void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, hps_cstr_ull_t input);
void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input);
char unsignedChar_convertToHexString(unsigned char* outputHexString, unsigned char inputCharacter);
char unsignedInt_convertToHexString(unsigned char* outputHexString, unsigned int inputInteger);
int unsignedLongLong_getNumberOfByteOfValue(hps_cstr_ull_t input);
char unsignedShort_convertToHexString(unsigned char* outputHexString, unsigned short inputShort);
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input);


/* Additional string utilities */
char* common_SubString(char *destinationString, const char *sourceString, int begginingIndex, int length);
void common_PadLeft(char* szData, int nLength, char cPad);
void common_trimLeft(char* szText, char trimchar);
long int common_atol(char* sz);
void _StrRev(char *_InStr, char *_OutStr);
void strTrimSpace(char* io_lpszText);
int utility_parseStringByCharacter(char* string, char* splitString, char* output[]);

#ifdef __cplusplus
}
#endif

#endif /* HPS_STRING_CSTR_H */
