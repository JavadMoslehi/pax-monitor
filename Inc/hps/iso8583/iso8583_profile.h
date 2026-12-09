#ifndef ISO8583_PROFILE_H
#define ISO8583_PROFILE_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_standard.h"
#include "hps/iso8583/iso8583_field_def.h"
#include "hps/iso8583/iso8583_format.h"
#include "hps/iso8583/iso8583_mti.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const iso8583_field_def_t *fields;
    size_t                    field_count;
    iso_mti_encoding_t        mti_encoding;
    iso8583_format_t          bitmap_encoding; /* ISO_FMT_BINARY or ISO_FMT_ASCII (hex text). */
} iso8583_profile_t;

#if HPS_C_IS_C99
#define ISO8583_PROFILE_INIT(fields_, count_, mti_encoding_, bitmap_encoding_) \
    { .fields = (fields_), .field_count = (count_), \
      .mti_encoding = (mti_encoding_), .bitmap_encoding = (bitmap_encoding_) }
#else
#define ISO8583_PROFILE_INIT(fields_, count_, mti_encoding_, bitmap_encoding_) \
    { (fields_), (count_), (mti_encoding_), (bitmap_encoding_) }
#endif

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_PROFILE_H */
