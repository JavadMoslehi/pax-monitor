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


#ifdef __cplusplus
}
#endif

#endif //HPS_STRING_CSTR_H
