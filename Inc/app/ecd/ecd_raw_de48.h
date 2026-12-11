#ifndef APP_ECD_ECD_RAW_DE48_H
#define APP_ECD_ECD_RAW_DE48_H

#include "hps/container/hps_fixed_vec.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

HPS_VEC_FIXED_DEFINE(ecd_raw_de48,        char, ECD_DE48_RAW_CAP, NULL)

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_RAW_DE48_H */
