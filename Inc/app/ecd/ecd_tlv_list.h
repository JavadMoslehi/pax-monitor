#ifndef APP_ECD_ECD_TLV_LIST_H
#define APP_ECD_ECD_TLV_LIST_H

#include "hps/base/hps_stddef.h"
#include "app/ecd/ecd_tlv_item.h"
#include "app/ecd/ecd_tlv_limits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    ecd_tlv_item_t items[ECD_TLV_MAX_ITEMS];
    size_t         count;
} ecd_tlv_list_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_TLV_LIST_H */
