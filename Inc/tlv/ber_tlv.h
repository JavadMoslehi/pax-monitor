#ifndef TLV_BER_TLV_H
#define TLV_BER_TLV_H

#include "hps/tlv/ber_tlv.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef ber_tlv_t Tlv;
#define TLV_MAXIMUM_LENGTH_OF_VALUE BER_TLV_MAX_VALUE_LEN
#define TLV_MAXIMUM_LENGTH_OF_CHILD BER_TLV_MAX_CHILDREN

void       ber_tlv_debug_node(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *node);
void       ber_tlv_debug_array(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *arr, int32_t count);

#define tlv_tag_isConstructed                             ber_tlv_tag_is_constructed
#define tlv_setTagLengthValueInUnsignedCharArrayAsTlv     ber_tlv_wire_pack
#define tlv_getTagLengthValueFromUnsignedCharArrayAsTlv   ber_tlv_wire_unpack

#define tlv_reset                                         ber_tlv_reset
#define tlv_new                                           ber_tlv_alloc
#define tlv_delete                                        ber_tlv_free
#define tlv_setTag                                        ber_tlv_set_tag
#define tlv_getTag                                        ber_tlv_get_tag
#define tlv_getLength                                     ber_tlv_get_length
#define tlv_setValue                                      ber_tlv_set_value
#define tlv_getValue                                      ber_tlv_get_value

#define tlvArray_new                                      ber_tlv_array_alloc
#define tlvArray_delete                                   ber_tlv_array_free
#define tlvArray_reset                                    ber_tlv_array_reset

#define tlv_parseUnsingedCharArrayAsTlvs                  ber_tlv_parse_wire
#define tlv_parseUnsingedCharArrayAsTls                   ber_tlv_parse_tl_wire
#define tlv_findTagsListFromThisUnsignedCharArrayAsTlv    ber_tlv_filter_tags_u16
#define tlvArray_findFirstElementByTag                    ber_tlv_array_find_first
#define tlvArray_getValueFromUnsignedCharArrayAsTlv       ber_tlv_array_fill_from_wire
#define tlv_convertToHexString                            ber_tlv_to_hex_string

#define tlv_debug                                         ber_tlv_debug_node
#define tlvArray_debug                                    ber_tlv_debug_array

#ifdef __cplusplus
}
#endif

#endif /* TLV_BER_TLV_H */
