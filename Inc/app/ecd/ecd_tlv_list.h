#ifndef APP_ECD_ECD_TLV_LIST_H
#define APP_ECD_ECD_TLV_LIST_H

#include "hps/container/hps_fixed_vec.h"
#include "app/ecd/ecd_tlv_item.h"
#include "app/ecd/ecd_tlv_limits.h"

#ifdef __cplusplus
extern "C" {
#endif

hps_vec_declare(ecd_tlv_list, ecd_tlv_item_t, ECD_TLV_MAX_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_TLV_LIST_H */
