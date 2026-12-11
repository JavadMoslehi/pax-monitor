#ifndef ISO8583_FORMAT_H
#define ISO8583_FORMAT_H

#include "hps/enum/traits.h"

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ISO8583_MAX_FIELD_NUM   192
#define ISO8583_MAX_ACTIVE_DE   48
#define ISO8583_STORAGE_MAX     2048

typedef enum {
    ISO_FMT_ASCII  = 0,
    ISO_FMT_BCD    = 1,
    ISO_FMT_BINARY = 2,
    ISO_FMT_BCD_TRACK2 = 3 /* BCD with D as the track separator. */
} iso8583_format_t;

#define ISO8583_FORMAT_ITEMS(item_) \
    item_(ISO_FMT_ASCII, "ISO_FMT_ASCII") \
    item_(ISO_FMT_BCD, "ISO_FMT_BCD") \
    item_(ISO_FMT_BINARY, "ISO_FMT_BINARY") \
    item_(ISO_FMT_BCD_TRACK2, "ISO_FMT_BCD_TRACK2")

HPS_ENUM_DECLARE(iso8583_format_t, iso8583_format, ISO8583_FORMAT_ITEMS);

#define ISO8583_FORMAT_INIT ISO_FMT_ASCII

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_FORMAT_H */
