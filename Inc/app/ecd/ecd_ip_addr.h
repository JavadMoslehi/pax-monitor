#ifndef APP_ECD_ECD_IP_ADDR_H
#define APP_ECD_ECD_IP_ADDR_H

#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_txn_dto_limits_e.h"

#ifdef __cplusplus
extern "C" {
#endif

HPS_STR_FIXED_DEFINE(ecd_ip_addr,         ECD_IP_ADDR_LEN,        hps_char_ipv4)

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_IP_ADDR_H */
