#ifndef ISO8583_FIELD_CODEC_H
#define ISO8583_FIELD_CODEC_H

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

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_FIELD_CODEC_H */
