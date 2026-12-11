#ifndef APP_ECD_ECD_KEY_HEX_H
#define APP_ECD_ECD_KEY_HEX_H

#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

HPS_STR_FIXED_DEFINE(ecd_key_hex,         ECD_KEY_HEX_LEN,        hps_char_hex)

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_KEY_HEX_H */
