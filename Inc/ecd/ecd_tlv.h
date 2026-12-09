#ifndef ECD_TLV_H
#define ECD_TLV_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ECD_TLV_MAX_ITEMS     40
#define ECD_TLV_MAX_VAL_LEN   256

typedef struct {
    uint8_t  tag;
    uint16_t length;
    char      value[ECD_TLV_MAX_VAL_LEN];
} ecd_tlv_item_t;

typedef struct {
    ecd_tlv_item_t items[ECD_TLV_MAX_ITEMS];
    size_t         count;
} ecd_tlv_list_t;

void   ecd_tlv_init(ecd_tlv_list_t *list);
bool   ecd_tlv_add_str(ecd_tlv_list_t *list, uint8_t tag, const char *val);
size_t ecd_tlv_serialize(const ecd_tlv_list_t *HPS_RESTRICT list, char *HPS_RESTRICT out_str, size_t out_cap);
bool   ecd_tlv_parse(const char *HPS_RESTRICT tlv_str, size_t tlv_len, ecd_tlv_list_t *HPS_RESTRICT out_list);
const ecd_tlv_item_t *ecd_tlv_find(const ecd_tlv_list_t *list, uint8_t tag);
bool   ecd_tlv_extract_key_kcv(const char *HPS_RESTRICT tag_val, char out_key_hex[33], char out_kcv_hex[17]);

#ifdef __cplusplus
}
#endif

#endif /* ECD_TLV_H */
