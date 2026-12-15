#ifndef APP_ECD_ECD_MERCHANT_NAME_H
#define APP_ECD_ECD_MERCHANT_NAME_H

#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

HPS_STR_FIXED_DEFINE(ecd_merchant_name,   ECD_MERCHANT_NAME_LEN,  hps_char_any)

/* Decode a localized ECD merchant title in raw or hex-wrapped UTF-8 or Iran System.
 * UTF-8 takes precedence. Ambiguous numeric names stay literal. On false, the caller uses its
 * existing display path for the original value. */
bool ecd_merchant_name_to_utf8(const char *value, char *out, size_t capacity);

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_MERCHANT_NAME_H */
