#ifndef ISO8583_LEN_TYPE_H
#define ISO8583_LEN_TYPE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ISO_LEN_FIXED  = 0, /* No prefix. */
    ISO_LEN_LVAR   = 1,
    ISO_LEN_LLVAR  = 2,
    ISO_LEN_LLLVAR = 3
} iso8583_len_type_t;

#define ISO8583_LEN_TYPE_ITEMS(item_) \
    item_(ISO_LEN_FIXED, "ISO_LEN_FIXED") \
    item_(ISO_LEN_LVAR, "ISO_LEN_LVAR") \
    item_(ISO_LEN_LLVAR, "ISO_LEN_LLVAR") \
    item_(ISO_LEN_LLLVAR, "ISO_LEN_LLLVAR")

HPS_ENUM_DECLARE(iso8583_len_type_t, iso8583_len_type, ISO8583_LEN_TYPE_ITEMS);

#define ISO8583_LEN_TYPE_INIT ISO_LEN_FIXED

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_LEN_TYPE_H */
