#ifndef ISO8583_LENGTH_H
#define ISO8583_LENGTH_H

#include "hps/base/hps_expression.h"

#include "hps/base/hps_common.h"
#include "hps/base/hps_standard.h"
#include "hps/iso8583/iso8583_len_type.h"
#include "hps/iso8583/iso8583_length_encoding.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A fixed-width value can carry a prefix. A variable-width value needs one.
 * Absent prefixes use ISO_LEN_FIXED. Prefix values count logical units. */
typedef struct {
    bool                      has_prefix;
    bool                      fixed_width;
    iso8583_len_type_t        type;
    iso8583_length_encoding_t encoding;
} iso8583_length_t;

#if HPS_C_IS_C99
#define ISO8583_LENGTH_INIT(has_prefix_, fixed_width_, type_, encoding_) \
    { .has_prefix = (has_prefix_), .fixed_width = (fixed_width_), \
      .type = (type_), .encoding = (encoding_) }
#else
#define ISO8583_LENGTH_INIT(has_prefix_, fixed_width_, type_, encoding_) \
    { (has_prefix_), (fixed_width_), (type_), (encoding_) }
#endif

/* Initialize caller storage and return self, or NULL for a null destination. */
iso8583_length_t *iso8583_length_init(
    iso8583_length_t *self, bool has_prefix, bool fixed_width, iso8583_len_type_t type,
    iso8583_length_encoding_t encoding);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
iso8583_length_t *(iso8583_length_default)(iso8583_length_t *self);
iso8583_length_t *(iso8583_length_copy)(iso8583_length_t *self, const iso8583_length_t *other);
iso8583_length_t *(iso8583_length_move)(iso8583_length_t *self, iso8583_length_t *other);
void (iso8583_length_clear)(iso8583_length_t *self);
void (iso8583_length_swap)(iso8583_length_t *a, iso8583_length_t *b);
bool (iso8583_length_is_valid)(const iso8583_length_t *self);
bool (iso8583_length_equals)(const iso8583_length_t *a, const iso8583_length_t *b);
bool (iso8583_length_is_default)(const iso8583_length_t *self);
uint8_t *(iso8583_length_to_string)(const iso8583_length_t *self, uint8_t *buffer, size_t capacity);

iso8583_length_t (iso8583_length_value)(
    bool has_prefix_, bool fixed_width_, iso8583_len_type_t type_,
    iso8583_length_encoding_t encoding_);
iso8583_length_t (iso8583_length_make)(
    bool has_prefix_, bool fixed_width_, iso8583_len_type_t type_,
    iso8583_length_encoding_t encoding_);

#if HPS_C_IS_C99
#define iso8583_length_make(has_prefix_, fixed_width_, type_, encoding_) \
    HPS_LVALUE(iso8583_length_t, \
    .has_prefix = (has_prefix_), .fixed_width = (fixed_width_), .type = (type_), \
    .encoding = (encoding_))
#else
#define iso8583_length_make iso8583_length_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void iso8583_length_set_has_prefix(iso8583_length_t *const self, bool value);
bool iso8583_length_get_has_prefix(const iso8583_length_t *const self);
void iso8583_length_set_fixed_width(iso8583_length_t *const self, bool value);
bool iso8583_length_get_fixed_width(const iso8583_length_t *const self);
void iso8583_length_set_type(iso8583_length_t *const self, iso8583_len_type_t value);
iso8583_len_type_t iso8583_length_get_type(const iso8583_length_t *const self);
void iso8583_length_set_encoding(iso8583_length_t *const self, iso8583_length_encoding_t value);
iso8583_length_encoding_t iso8583_length_get_encoding(const iso8583_length_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_LENGTH_H */
