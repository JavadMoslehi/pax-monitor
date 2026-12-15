#ifndef HPS_BER_TLV_H
#define HPS_BER_TLV_H
#include "hps/container/hps_fixed_vec.h"

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BER_TLV_MAX_TAG_BYTES        8u
#define BER_TLV_MAX_VALUE_LEN        512u
#define BER_TLV_MAX_CHILDREN         50u


typedef struct ber_tlv_s {
    uint64_t          tag;
    uint32_t          length;
    hps_vec_storage(value, uint8_t, BER_TLV_MAX_VALUE_LEN);
    struct ber_tlv_s *child[BER_TLV_MAX_CHILDREN];
    int32_t           number_of_child;
} ber_tlv_t;


uint16_t ber_tlv_encoded_tag_len(uint64_t tag);
uint16_t ber_tlv_encoded_len_len(uint32_t length);
uint16_t ber_tlv_decode_tag(const uint8_t *buf, size_t max_len, uint64_t *out_tag);
uint16_t ber_tlv_decode_len(const uint8_t *buf, size_t max_len, uint32_t *out_len);
uint16_t ber_tlv_encode_tag(uint64_t tag, uint8_t *out_buf, size_t out_cap);
uint16_t ber_tlv_encode_len(uint32_t length, uint8_t *out_buf, size_t out_cap);
bool     ber_tlv_tag_is_constructed(uint64_t tag);
uint16_t ber_tlv_wire_pack(uint8_t *out_wire, uint16_t *out_wire_len, uint64_t tag, const uint8_t *val, uint16_t val_len);
void     ber_tlv_wire_unpack(uint64_t *out_tag, uint8_t *out_val, uint16_t *out_val_len, const uint8_t *wire, uint16_t wire_len);

void       ber_tlv_reset(ber_tlv_t *node);
ber_tlv_t *ber_tlv_alloc(void);
void       ber_tlv_free(ber_tlv_t *node);
void       ber_tlv_set_tag(ber_tlv_t *node, uint64_t tag);
uint64_t   ber_tlv_get_tag(const ber_tlv_t *node);
uint16_t   ber_tlv_get_length(const ber_tlv_t *node);
void       ber_tlv_set_value(ber_tlv_t *node, const uint8_t *val, uint16_t val_len);
uint16_t   ber_tlv_get_value(const ber_tlv_t *node, uint8_t *out_val, uint16_t *out_val_len);

ber_tlv_t *ber_tlv_array_alloc(int32_t count);
void       ber_tlv_array_free(ber_tlv_t *arr, int32_t count);
void       ber_tlv_array_reset(ber_tlv_t *arr, int32_t count);

int32_t    ber_tlv_parse_wire(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len);
void       ber_tlv_parse_tl_wire(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *tl_wire, int32_t tl_len);
void       ber_tlv_filter_tags(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len, const uint64_t *tags, int32_t tag_count);
void       ber_tlv_filter_tags_u16(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len, const uint16_t *tags, int32_t tag_count);
int32_t    ber_tlv_array_find_first(ber_tlv_t *out_node, const ber_tlv_t *arr, int32_t count, uint64_t target_tag);
int32_t    ber_tlv_array_fill_from_wire(ber_tlv_t *arr, int32_t count, const uint8_t *wire, uint16_t wire_len);
int8_t    *ber_tlv_to_hex_string(const ber_tlv_t *node, int8_t *out_hex);

#ifdef __cplusplus
}
#endif

#endif /* HPS_BER_TLV_H */
