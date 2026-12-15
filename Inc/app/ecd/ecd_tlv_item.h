#ifndef APP_ECD_ECD_TLV_ITEM_H
#define APP_ECD_ECD_TLV_ITEM_H
#include "hps/string/hps_fixed_str.h"

#include "hps/base/hps_stdint.h"
#include "app/ecd/ecd_tlv_limits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t  tag;
    uint16_t length;
    hps_cstr_field(value, (ECD_TLV_MAX_VAL_LEN) - 1u);
} ecd_tlv_item_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_ECD_ECD_TLV_ITEM_H */
