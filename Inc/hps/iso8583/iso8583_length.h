#ifndef ISO8583_LENGTH_H
#define ISO8583_LENGTH_H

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

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_LENGTH_H */
