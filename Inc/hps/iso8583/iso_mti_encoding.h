#ifndef HPS_ISO8583_ISO_MTI_ENCODING_H
#define HPS_ISO8583_ISO_MTI_ENCODING_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ISO_MTI_ASCII,
    ISO_MTI_BCD,
    ISO_MTI_UINT16_BE /* Numeric value of the four decimal digits. */
} iso_mti_encoding_t;

#define ISO_MTI_ENCODING_ITEMS(item_) \
    item_(ISO_MTI_ASCII, "ISO_MTI_ASCII") \
    item_(ISO_MTI_BCD, "ISO_MTI_BCD") \
    item_(ISO_MTI_UINT16_BE, "ISO_MTI_UINT16_BE")

HPS_ENUM_DECLARE(iso_mti_encoding_t, iso_mti_encoding, ISO_MTI_ENCODING_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_ISO8583_ISO_MTI_ENCODING_H */
