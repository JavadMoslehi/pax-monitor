#ifndef APP_ECD_ECD_TRACK2_H
#define APP_ECD_ECD_TRACK2_H

#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

bool ecd_char_track2(char ch);

HPS_STR_FIXED_DEFINE(ecd_track2,          ECD_TRACK2_LEN,         ecd_char_track2)

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_TRACK2_H */
