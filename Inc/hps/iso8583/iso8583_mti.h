#ifndef ISO8583_MTI_H
#define ISO8583_MTI_H

#include "hps/base/hps_standard.h"
#include "hps/iso8583/iso8583_format.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t  digits[4];
    iso8583_format_t format;
} iso8583_mti_t;

/* Digits are character codes, e.g. '0', '2', '0', '0'. */
#if HPS_C_IS_C99
#define ISO8583_MTI_INIT(d1_, d2_, d3_, d4_, format_) \
    { .digits = { (d1_), (d2_), (d3_), (d4_) }, .format = (format_) }
#else
#define ISO8583_MTI_INIT(d1_, d2_, d3_, d4_, format_) \
    { { (d1_), (d2_), (d3_), (d4_) }, (format_) }
#endif

typedef enum {
    ISO_MTI_ASCII,
    ISO_MTI_BCD,
    ISO_MTI_UINT16_BE /* Numeric value of the four decimal digits. */
} iso_mti_encoding_t;

#define ISO8583_MTI_ENCODING_INIT ISO_MTI_ASCII

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_MTI_H */
