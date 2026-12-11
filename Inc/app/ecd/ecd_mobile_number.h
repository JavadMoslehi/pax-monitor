#ifndef APP_ECD_ECD_MOBILE_NUMBER_H
#define APP_ECD_ECD_MOBILE_NUMBER_H

#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

HPS_STR_FIXED_DEFINE(ecd_mobile_number,   ECD_MOBILE_NUMBER_LEN,  hps_char_digit)

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_MOBILE_NUMBER_H */
