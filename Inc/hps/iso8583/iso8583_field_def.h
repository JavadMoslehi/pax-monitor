#ifndef ISO8583_FIELD_DEF_H
#define ISO8583_FIELD_DEF_H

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

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_FIELD_DEF_H */
