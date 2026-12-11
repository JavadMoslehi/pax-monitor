#ifndef APP_ECD_ECD_PIN_BLOCK_H
#define APP_ECD_ECD_PIN_BLOCK_H

#include "hps/container/hps_fixed_vec.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

HPS_ARRAY_FIXED_DEFINE(ecd_pin_block,     uint8_t, ECD_PIN_BLOCK_BYTES, NULL)

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_PIN_BLOCK_H */
