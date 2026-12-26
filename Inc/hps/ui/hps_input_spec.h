#ifndef HPS_UI_HPS_INPUT_SPEC_H
#define HPS_UI_HPS_INPUT_SPEC_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/base/hps_policy.h"
#include "hps/ui/hps_input_mode.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_input_spec_s {
    hps_input_mode_t   mode;
    size_t             min_len;          /* e.g. 0 (optional), 7 (min ID), 11 (mobile) */
    size_t             max_len;          /* maximum characters accepted */
    int32_t            line;             /* display row index */
    uint32_t           timeout_ms;       /* idle timeout in milliseconds (e.g. 20000) */
    bool               allow_leading_zero;
    bool               group_thousands;  /* format "1000000" -> "1,000,000" on screen */
    bool               auto_dot_3;       /* auto-insert '.' every 3 digits (legacy IP mode) */
    bool               uppercase;        /* start T9 alpha in uppercase */
    char               mask_char;        /* 0 = plain text, '*' = masked PIN/password */
    hps_char_policy_fn char_policy;      /* optional extra policy from hps_policy.h */
} hps_input_spec_t;

#define HPS_INPUT_SPEC_INIT(mode_, min_len_, max_len_, line_, timeout_ms_, allow_leading_zero_, \
    group_thousands_, auto_dot_3_, uppercase_, mask_char_, char_policy_) \
    { (mode_), (min_len_), (max_len_), (line_), (timeout_ms_), (allow_leading_zero_), \
    (group_thousands_), (auto_dot_3_), (uppercase_), (mask_char_), (char_policy_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
hps_input_spec_t *hps_input_spec_init(
    hps_input_spec_t *self, hps_input_mode_t mode, size_t min_len, size_t max_len,
    int32_t line, uint32_t timeout_ms, bool allow_leading_zero, bool group_thousands,
    bool auto_dot_3, bool uppercase, char mask_char, hps_char_policy_fn char_policy);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_input_spec_t *(hps_input_spec_default)(hps_input_spec_t *self);
hps_input_spec_t *(hps_input_spec_copy)(hps_input_spec_t *self, const hps_input_spec_t *other);
hps_input_spec_t *(hps_input_spec_move)(hps_input_spec_t *self, hps_input_spec_t *other);
void (hps_input_spec_clear)(hps_input_spec_t *self);
void (hps_input_spec_swap)(hps_input_spec_t *a, hps_input_spec_t *b);
bool (hps_input_spec_is_valid)(const hps_input_spec_t *self);
bool (hps_input_spec_equals)(const hps_input_spec_t *a, const hps_input_spec_t *b);
bool (hps_input_spec_is_default)(const hps_input_spec_t *self);
uint8_t *(hps_input_spec_to_string)(const hps_input_spec_t *self, uint8_t *buffer, size_t capacity);

hps_input_spec_t (hps_input_spec_value)(
    hps_input_mode_t mode_, size_t min_len_, size_t max_len_, int32_t line_,
    uint32_t timeout_ms_, bool allow_leading_zero_, bool group_thousands_, bool auto_dot_3_,
    bool uppercase_, char mask_char_, hps_char_policy_fn char_policy_);
hps_input_spec_t (hps_input_spec_make)(
    hps_input_mode_t mode_, size_t min_len_, size_t max_len_, int32_t line_,
    uint32_t timeout_ms_, bool allow_leading_zero_, bool group_thousands_, bool auto_dot_3_,
    bool uppercase_, char mask_char_, hps_char_policy_fn char_policy_);

#if HPS_C_IS_C99
#define hps_input_spec_make(mode_, min_len_, max_len_, line_, timeout_ms_, allow_leading_zero_, \
    group_thousands_, auto_dot_3_, uppercase_, mask_char_, char_policy_) \
    HPS_LVALUE(hps_input_spec_t, \
    .mode = (mode_), .min_len = (min_len_), .max_len = (max_len_), .line = (line_), \
    .timeout_ms = (timeout_ms_), .allow_leading_zero = (allow_leading_zero_), \
    .group_thousands = (group_thousands_), .auto_dot_3 = (auto_dot_3_), \
    .uppercase = (uppercase_), .mask_char = (mask_char_), .char_policy = (char_policy_))
#else
#define hps_input_spec_make hps_input_spec_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void hps_input_spec_set_mode(hps_input_spec_t *const self, hps_input_mode_t value);
hps_input_mode_t hps_input_spec_get_mode(const hps_input_spec_t *const self);
void hps_input_spec_set_min_len(hps_input_spec_t *const self, size_t value);
size_t hps_input_spec_get_min_len(const hps_input_spec_t *const self);
void hps_input_spec_set_max_len(hps_input_spec_t *const self, size_t value);
size_t hps_input_spec_get_max_len(const hps_input_spec_t *const self);
void hps_input_spec_set_line(hps_input_spec_t *const self, int32_t value);
int32_t hps_input_spec_get_line(const hps_input_spec_t *const self);
void hps_input_spec_set_timeout_ms(hps_input_spec_t *const self, uint32_t value);
uint32_t hps_input_spec_get_timeout_ms(const hps_input_spec_t *const self);
void hps_input_spec_set_allow_leading_zero(hps_input_spec_t *const self, bool value);
bool hps_input_spec_get_allow_leading_zero(const hps_input_spec_t *const self);
void hps_input_spec_set_group_thousands(hps_input_spec_t *const self, bool value);
bool hps_input_spec_get_group_thousands(const hps_input_spec_t *const self);
void hps_input_spec_set_auto_dot_3(hps_input_spec_t *const self, bool value);
bool hps_input_spec_get_auto_dot_3(const hps_input_spec_t *const self);
void hps_input_spec_set_uppercase(hps_input_spec_t *const self, bool value);
bool hps_input_spec_get_uppercase(const hps_input_spec_t *const self);
void hps_input_spec_set_mask_char(hps_input_spec_t *const self, char value);
char hps_input_spec_get_mask_char(const hps_input_spec_t *const self);
void hps_input_spec_set_char_policy(hps_input_spec_t *const self, hps_char_policy_fn value);
hps_char_policy_fn hps_input_spec_get_char_policy(const hps_input_spec_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_INPUT_SPEC_H */
