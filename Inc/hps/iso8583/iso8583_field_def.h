#ifndef ISO8583_FIELD_DEF_H
#define ISO8583_FIELD_DEF_H

#include "hps/base/hps_expression.h"

#include "hps/base/hps_common.h"
#include "hps/base/hps_standard.h"
#include "hps/iso8583/iso8583_length.h"
#include "hps/iso8583/iso8583_field_codec.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16_t              number;
    uint16_t              min_len;
    uint16_t              max_len;
    iso8583_length_t      length;
    iso8583_field_codec_t codec;
    bool                  allow_empty; /* A present value of length zero is legal. */
    bool                  required;    /* Its bitmap bit must be present. */
} iso8583_field_def_t;

#if HPS_C_IS_C99
#define ISO8583_FIELD_DEF_INIT(number_, min_, max_, length_, codec_, allow_empty_, required_) \
    { .number = (number_), .min_len = (min_), .max_len = (max_), \
      .length = length_, .codec = codec_, \
      .allow_empty = (allow_empty_), .required = (required_) }
#else
#define ISO8583_FIELD_DEF_INIT(number_, min_, max_, length_, codec_, allow_empty_, required_) \
    { (number_), (min_), (max_), length_, codec_, (allow_empty_), (required_) }
#endif

/* Default switch field initializer. Use ISO8583_FIELD_DEF_INIT for custom flags and lengths. */
#define ISO8583_FIELD_DEF(num, maxl, ltype, lfmt, vfmt, pad, cls) \
    ISO8583_FIELD_DEF_INIT((num), ((ltype) == ISO_LEN_FIXED ? 1u : 0u), (maxl), \
        ISO8583_LENGTH_INIT((ltype) != ISO_LEN_FIXED, (ltype) == ISO_LEN_FIXED, (ltype), (lfmt)), \
        ISO8583_FIELD_CODEC_INIT((vfmt), (cls), (pad)), (ltype) != ISO_LEN_FIXED, false)

/* Initialize caller storage and return self, or NULL for a null destination. */
iso8583_field_def_t *iso8583_field_def_init(
    iso8583_field_def_t *self, uint16_t number, uint16_t min_len, uint16_t max_len,
    iso8583_length_t length, iso8583_field_codec_t codec, bool allow_empty, bool required);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
iso8583_field_def_t *(iso8583_field_def_default)(iso8583_field_def_t *self);
iso8583_field_def_t *(iso8583_field_def_copy)(
    iso8583_field_def_t *self,
    const iso8583_field_def_t *other);
iso8583_field_def_t *(iso8583_field_def_move)(iso8583_field_def_t *self, iso8583_field_def_t *other);
void (iso8583_field_def_clear)(iso8583_field_def_t *self);
void (iso8583_field_def_swap)(iso8583_field_def_t *a, iso8583_field_def_t *b);
bool (iso8583_field_def_is_valid)(const iso8583_field_def_t *self);
bool (iso8583_field_def_equals)(const iso8583_field_def_t *a, const iso8583_field_def_t *b);
bool (iso8583_field_def_is_default)(const iso8583_field_def_t *self);
uint8_t *(iso8583_field_def_to_string)(const iso8583_field_def_t *self, uint8_t *buffer, size_t capacity);

iso8583_field_def_t (iso8583_field_def_value)(
    uint16_t number_, uint16_t min_len_, uint16_t max_len_, iso8583_length_t length_,
    iso8583_field_codec_t codec_, bool allow_empty_, bool required_);
iso8583_field_def_t (iso8583_field_def_make)(
    uint16_t number_, uint16_t min_len_, uint16_t max_len_, iso8583_length_t length_,
    iso8583_field_codec_t codec_, bool allow_empty_, bool required_);

#if HPS_C_IS_C99
#define iso8583_field_def_make(number_, min_len_, max_len_, length_, codec_, allow_empty_, required_) \
    HPS_LVALUE(iso8583_field_def_t, \
    .number = (number_), .min_len = (min_len_), .max_len = (max_len_), .length = (length_), \
    .codec = (codec_), .allow_empty = (allow_empty_), .required = (required_))
#else
#define iso8583_field_def_make iso8583_field_def_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void iso8583_field_def_set_number(iso8583_field_def_t *const self, uint16_t value);
uint16_t iso8583_field_def_get_number(const iso8583_field_def_t *const self);
void iso8583_field_def_set_min_len(iso8583_field_def_t *const self, uint16_t value);
uint16_t iso8583_field_def_get_min_len(const iso8583_field_def_t *const self);
void iso8583_field_def_set_max_len(iso8583_field_def_t *const self, uint16_t value);
uint16_t iso8583_field_def_get_max_len(const iso8583_field_def_t *const self);
void iso8583_field_def_set_length(iso8583_field_def_t *const self, iso8583_length_t value);
iso8583_length_t iso8583_field_def_get_length(const iso8583_field_def_t *const self);
void iso8583_field_def_set_codec(iso8583_field_def_t *const self, iso8583_field_codec_t value);
iso8583_field_codec_t iso8583_field_def_get_codec(const iso8583_field_def_t *const self);
void iso8583_field_def_set_allow_empty(iso8583_field_def_t *const self, bool value);
bool iso8583_field_def_get_allow_empty(const iso8583_field_def_t *const self);
void iso8583_field_def_set_required(iso8583_field_def_t *const self, bool value);
bool iso8583_field_def_get_required(const iso8583_field_def_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_FIELD_DEF_H */
