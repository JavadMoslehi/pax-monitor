#ifndef ISO8583_MTI_H
#define ISO8583_MTI_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/base/hps_standard.h"
#include "hps/iso8583/iso8583_format.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "hps/iso8583/iso8583_mti_type.h"

/* Digits are character codes, e.g. '0', '2', '0', '0'. */
#if HPS_C_IS_C99
#define ISO8583_MTI_INIT(d1_, d2_, d3_, d4_, format_) \
    { .digits = { (d1_), (d2_), (d3_), (d4_) }, .format = (format_) }
#else
#define ISO8583_MTI_INIT(d1_, d2_, d3_, d4_, format_) \
    { { (d1_), (d2_), (d3_), (d4_) }, (format_) }
#endif

#include "hps/iso8583/iso_mti_encoding.h"

#define ISO8583_MTI_ENCODING_INIT ISO_MTI_ASCII

/* Initialize caller storage and return self, or NULL for a null destination. */
iso8583_mti_t *iso8583_mti_init(
    iso8583_mti_t *self, uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4,
    iso8583_format_t format);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
iso8583_mti_t *(iso8583_mti_default)(iso8583_mti_t *self);
iso8583_mti_t *(iso8583_mti_copy)(iso8583_mti_t *self, const iso8583_mti_t *other);
iso8583_mti_t *(iso8583_mti_move)(iso8583_mti_t *self, iso8583_mti_t *other);
void (iso8583_mti_clear)(iso8583_mti_t *self);
void (iso8583_mti_swap)(iso8583_mti_t *a, iso8583_mti_t *b);
bool (iso8583_mti_is_valid)(const iso8583_mti_t *self);
bool (iso8583_mti_equals)(const iso8583_mti_t *a, const iso8583_mti_t *b);
bool (iso8583_mti_is_default)(const iso8583_mti_t *self);
uint8_t *(iso8583_mti_to_string)(const iso8583_mti_t *self, uint8_t *buffer, size_t capacity);

iso8583_mti_t (iso8583_mti_value)(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4,
                               iso8583_format_t format);
iso8583_mti_t (iso8583_mti_make)(uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4,
                               iso8583_format_t format);

#if HPS_C_IS_C99
#define iso8583_mti_make(d1_, d2_, d3_, d4_, format_) \
    HPS_LVALUE(iso8583_mti_t, .digits = { (d1_), (d2_), (d3_), (d4_) }, .format = (format_))
#else
#define iso8583_mti_make iso8583_mti_value
#endif

/* Zero-based indices. A digit is an ASCII character, not its numeric value. */
bool iso8583_mti_set_digit(iso8583_mti_t *self, size_t index, uint8_t digit);
uint8_t iso8583_mti_get_digit(const iso8583_mti_t *self, size_t index);
void iso8583_mti_set_format(iso8583_mti_t *self, iso8583_format_t format);
iso8583_format_t iso8583_mti_get_format(const iso8583_mti_t *self);

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_MTI_H */
