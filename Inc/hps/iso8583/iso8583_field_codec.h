#ifndef ISO8583_FIELD_CODEC_H
#define ISO8583_FIELD_CODEC_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/base/hps_standard.h"
#include "hps/iso8583/iso8583_format.h"
#include "hps/iso8583/iso8583_field_content.h"
#include "hps/iso8583/iso8583_pad.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    iso8583_format_t        encoding;
    iso8583_field_content_t content;
    iso8583_pad_t           padding;
} iso8583_field_codec_t;

#if HPS_C_IS_C99
#define ISO8583_FIELD_CODEC_INIT(encoding_, content_, padding_) \
    { .encoding = (encoding_), .content = (content_), .padding = (padding_) }
#else
#define ISO8583_FIELD_CODEC_INIT(encoding_, content_, padding_) \
    { (encoding_), (content_), (padding_) }
#endif

/* Initialize caller storage and return self, or NULL for a null destination. */
iso8583_field_codec_t *iso8583_field_codec_init(
    iso8583_field_codec_t *self, iso8583_format_t encoding, iso8583_field_content_t content,
    iso8583_pad_t padding);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
iso8583_field_codec_t *(iso8583_field_codec_default)(iso8583_field_codec_t *self);
iso8583_field_codec_t *(iso8583_field_codec_copy)(
    iso8583_field_codec_t *self,
    const iso8583_field_codec_t *other);
iso8583_field_codec_t *(iso8583_field_codec_move)(
    iso8583_field_codec_t *self,
    iso8583_field_codec_t *other);
void (iso8583_field_codec_clear)(iso8583_field_codec_t *self);
void (iso8583_field_codec_swap)(iso8583_field_codec_t *a, iso8583_field_codec_t *b);
bool (iso8583_field_codec_is_valid)(const iso8583_field_codec_t *self);
bool (iso8583_field_codec_equals)(const iso8583_field_codec_t *a, const iso8583_field_codec_t *b);
bool (iso8583_field_codec_is_default)(const iso8583_field_codec_t *self);
uint8_t *(iso8583_field_codec_to_string)(
    const iso8583_field_codec_t *self,
    uint8_t *buffer,
    size_t capacity);

iso8583_field_codec_t (iso8583_field_codec_value)(
    iso8583_format_t encoding_, iso8583_field_content_t content_, iso8583_pad_t padding_);
iso8583_field_codec_t (iso8583_field_codec_make)(
    iso8583_format_t encoding_, iso8583_field_content_t content_, iso8583_pad_t padding_);

#if HPS_C_IS_C99
#define iso8583_field_codec_make(encoding_, content_, padding_) \
    HPS_LVALUE(iso8583_field_codec_t, \
    .encoding = (encoding_), .content = (content_), .padding = (padding_))
#else
#define iso8583_field_codec_make iso8583_field_codec_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void iso8583_field_codec_set_encoding(iso8583_field_codec_t *const self, iso8583_format_t value);
iso8583_format_t iso8583_field_codec_get_encoding(const iso8583_field_codec_t *const self);
void iso8583_field_codec_set_content(iso8583_field_codec_t *const self, iso8583_field_content_t value);
iso8583_field_content_t iso8583_field_codec_get_content(const iso8583_field_codec_t *const self);
void iso8583_field_codec_set_padding(iso8583_field_codec_t *const self, iso8583_pad_t value);
iso8583_pad_t iso8583_field_codec_get_padding(const iso8583_field_codec_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_FIELD_CODEC_H */
