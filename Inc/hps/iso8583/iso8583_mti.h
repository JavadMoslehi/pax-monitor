#ifndef ISO8583_MTI_H
#define ISO8583_MTI_H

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

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_MTI_H */
