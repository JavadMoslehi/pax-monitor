#ifndef APP_ECD_ECD_RESPONSE_CODE_H
#define APP_ECD_ECD_RESPONSE_CODE_H

#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

HPS_STR_FIXED_DEFINE(ecd_response_code,   ECD_RESPONSE_CODE_LEN,  hps_char_alnum)

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_RESPONSE_CODE_H */
