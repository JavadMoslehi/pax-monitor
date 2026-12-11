#ifndef ISO8583_LENGTH_ENCODING_H
#define ISO8583_LENGTH_ENCODING_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ISO_LENGTH_ASCII = 0,
    ISO_LENGTH_BCD,
    ISO_LENGTH_UINT8,
    ISO_LENGTH_UINT16_BE
} iso8583_length_encoding_t;

#define ISO8583_LENGTH_ENCODING_ITEMS(item_) \
    item_(ISO_LENGTH_ASCII, "ISO_LENGTH_ASCII") \
    item_(ISO_LENGTH_BCD, "ISO_LENGTH_BCD") \
    item_(ISO_LENGTH_UINT8, "ISO_LENGTH_UINT8") \
    item_(ISO_LENGTH_UINT16_BE, "ISO_LENGTH_UINT16_BE")

HPS_ENUM_DECLARE(iso8583_length_encoding_t, iso8583_length_encoding, ISO8583_LENGTH_ENCODING_ITEMS);

#define ISO8583_LENGTH_ENCODING_INIT ISO_LENGTH_ASCII

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_LENGTH_ENCODING_H */
