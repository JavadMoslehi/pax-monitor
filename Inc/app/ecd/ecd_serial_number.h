#ifndef APP_ECD_ECD_SERIAL_NUMBER_H
#define APP_ECD_ECD_SERIAL_NUMBER_H

#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

HPS_STR_FIXED_DEFINE(ecd_serial_number,   ECD_SERIAL_NUMBER_LEN,  hps_char_identifier)

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_SERIAL_NUMBER_H */
