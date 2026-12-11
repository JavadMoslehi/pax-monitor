#ifndef HPS_STRING_CSTR_H
#define HPS_STRING_CSTR_H
#include "hps/base/hps_bool.h"
#include "hps/base/hps_status.h"
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Basics */
bool hps_cstr_is_empty(const char *self);
bool hps_cstr_has_content(const char *self);
size_t hps_cstr_length(const char *self);


/* Pad a terminated string up to width. Existing longer strings are kept.
 * Capacity includes NUL. The fill character must be nonzero. */
hps_status_t hps_cstr_pad(char *text, size_t capacity, size_t width, char fill, bool pad_left);

/* Read a token as a borrowed span and advance past the delimiter, or leave
 * cursor at the final NUL. Empty interior tokens have length zero. */
bool hps_cstr_next_token(const char **cursor, char delimiter, const char **token, size_t *length);

/* Legacy buffer contracts. The caller supplies enough writable space.
 * Padded copy writes exactly count bytes, including zero padding. */
char *hps_cstr_copy_unbounded(char *dst, const char *src);
char *hps_cstr_copy_padded(char *dst, const char *src, size_t count);
char *hps_cstr_append_unbounded(char *dst, const char *src);
char *hps_cstr_append_prefix(char *dst, const char *src, size_t count);

int hps_cstr_compare(const char *left, const char *right);
int hps_cstr_compare_n(const char *left, const char *right, size_t count);
char *hps_cstr_find_char(const char *text, int ch);
char *hps_cstr_find_last_char(const char *text, int ch);
char *hps_cstr_find(const char *text, const char *needle);
int hps_cstr_to_int(const char *text);
long hps_cstr_to_long(const char *text);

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

/* Integer and string formatting. Bounded calls return the required length
 * excluding the terminator, or -1 for an unsupported format or length overflow.
 * Use the unbounded variant only when the caller provides sufficient storage. */
int hps_cstr_vformat(char *dst, size_t capacity, const char *format, va_list args);
int hps_cstr_format(char *dst, size_t capacity, const char *format, ...);
int hps_cstr_format_unbounded(char *dst, const char *format, ...);

/* Formatted append */
bool hps_cstr_append_vformat(char *self, const size_t capacity, const char *format, va_list args);
bool hps_cstr_append_format(char *self, const size_t capacity, const char *format, ...);

bool hps_buffer_is_alpha(const char *buf, const size_t len);
bool hps_buffer_is_number(const char *buf, const size_t len);

/* Legacy string & byte-buffer utilities */
int string_length(const char *thisString);
bool string_is_empty(const char * const thisString);
bool string_has_content(const char * const thisString);
bool string_is_decimal(const char * const thisString);
int string_get_empty_space(const char *thisString, int this_string_total_length);
char *string_copy(char *thisString, int this_string_total_length, const char *input_string);
char *string_concatenate(char *thisString, int this_string_total_length, const char *input_string);
char *string_sub_string_from_index(char *output_string, const char *input_string, int start_index);
char *string_substring_from_index_to_length(char *output_string, const char *input_string, int start_index, int length);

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

hps_cstr_ull_t string_convert_string_as_decimal_base_to_unsigned_long_long(const char *thisString);
void string_convert_ascii_string_to_unsigned_char_array(unsigned char output_array[], int *output_array_length, const char *inputAsciiString);
int string_convert_hex_string_to_unsigned_char_array(unsigned char output_array[], int *output_array_length, const char *inputHexString);
int unsigned_char_array_convert_to_character_string(char *outputCharString, const unsigned char input_array[], int input_array_length);
int string_convert_hex_string_to_ascii_string(char *outputAsciiString, int output_ascii_string_total_length, const char *inputHexString);
int unsigned_char_array_convert_to_hex_string(char *outputHexString, const unsigned char input_array[], int input_array_length);
void unsigned_char_array_delete(unsigned char *this_array);
unsigned char *unsigned_char_array_new(int length);
void unsigned_char_array_reset(unsigned char this_array[], int this_array_length);
void unsigned_char_array_set_unsigned_int_at_index(unsigned char this_array[], int this_array_length, int index, unsigned int input);
void unsigned_char_array_set_unsigned_long_long_at_index(unsigned char this_array[], int this_array_length, int index, hps_cstr_ull_t input);
void unsigned_char_array_set_unsigned_short_at_index(unsigned char this_array[], int this_array_length, int index, unsigned short input);
int unsigned_char_convert_to_hex_string(char *outputHexString, unsigned char input_character);
int unsigned_int_convert_to_hex_string(char *outputHexString, unsigned int input_integer);
int unsigned_long_long_get_number_of_byte_of_value(hps_cstr_ull_t input);
int unsigned_short_convert_to_hex_string(char *outputHexString, unsigned short input_short);
unsigned int unsigned_short_get_number_of_digits_of_value(unsigned short input);

/* Additional string utilities */
char *common_sub_string(char *destination_string, const char *source_string, int beggining_index, int length);
void common_pad_left(char *sz_data, int n_length, char c_pad);
void common_trim_left(char *sz_text, char trimchar);
long int common_atol(const char *sz);
void _str_rev(const char *_in_str, char *_out_str);
void str_trim_space(char *io_lpszText);
int utility_parse_string_by_character(char *string, const char *splitString, char *output[]);

#ifdef __cplusplus
}
#endif

#endif /* HPS_STRING_CSTR_H */
