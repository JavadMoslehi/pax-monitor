#ifndef ISO8583_FIELD_CONTENT_H
#define ISO8583_FIELD_CONTENT_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ISO_CONTENT_ANY = 0, /* Opaque/profile-defined bytes or packed symbols. */
    ISO_CONTENT_A,
    ISO_CONTENT_N,
    ISO_CONTENT_XN,
    ISO_CONTENT_S,
    ISO_CONTENT_AN,
    ISO_CONTENT_AS,
    ISO_CONTENT_NS,
    ISO_CONTENT_ANS,
    ISO_CONTENT_ANP,
    ISO_CONTENT_B,
    ISO_CONTENT_P,
    ISO_CONTENT_Z
} iso8583_field_content_t;

#define ISO8583_FIELD_CONTENT_ITEMS(item_) \
    item_(ISO_CONTENT_ANY, "ISO_CONTENT_ANY") \
    item_(ISO_CONTENT_A, "ISO_CONTENT_A") \
    item_(ISO_CONTENT_N, "ISO_CONTENT_N") \
    item_(ISO_CONTENT_XN, "ISO_CONTENT_XN") \
    item_(ISO_CONTENT_S, "ISO_CONTENT_S") \
    item_(ISO_CONTENT_AN, "ISO_CONTENT_AN") \
    item_(ISO_CONTENT_AS, "ISO_CONTENT_AS") \
    item_(ISO_CONTENT_NS, "ISO_CONTENT_NS") \
    item_(ISO_CONTENT_ANS, "ISO_CONTENT_ANS") \
    item_(ISO_CONTENT_ANP, "ISO_CONTENT_ANP") \
    item_(ISO_CONTENT_B, "ISO_CONTENT_B") \
    item_(ISO_CONTENT_P, "ISO_CONTENT_P") \
    item_(ISO_CONTENT_Z, "ISO_CONTENT_Z")

HPS_ENUM_DECLARE(iso8583_field_content_t, iso8583_field_content, ISO8583_FIELD_CONTENT_ITEMS);

#define ISO8583_FIELD_CONTENT_INIT ISO_CONTENT_ANY

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_FIELD_CONTENT_H */
