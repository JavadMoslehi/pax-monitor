#ifndef TLV_BER_TLV_H
#define TLV_BER_TLV_H

/*
 * ber_tlv.h -- ISO/IEC 8825-1 Standard Zero-Heap BER-TLV Codec & Tree Engine
 *
 * Standards : ISO/IEC 8825-1 & ISO/IEC 7816-4 BER-TLV (1..8 byte tags, multi-byte lengths).
 * Memory    : Strictly Zero-Heap (backed by static HPS fixed-block memory pools).
 * Naming    : Canonical `snake_case` (`ber_tlv_*`) with macro aliases for all legacy `tlv_*` callers.
 */

#include "hps/string/cstr.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BER_TLV_MAX_TAG_BYTES        8u
#define BER_TLV_MAX_VALUE_LEN        512u
#define BER_TLV_MAX_CHILDREN         50u

#define TLV_MAXIMUM_LENGTH_OF_VALUE  BER_TLV_MAX_VALUE_LEN
#define TLV_MAXIMUM_LENGTH_OF_CHILD  BER_TLV_MAX_CHILDREN

typedef struct ber_tlv_s {
    uint64_t          tag;
    uint32_t          length;
    uint8_t           value[BER_TLV_MAX_VALUE_LEN];
    struct ber_tlv_s *child[BER_TLV_MAX_CHILDREN];
    int32_t           numberOfChild;
} ber_tlv_t;

typedef ber_tlv_t Tlv;

/* ============================================================================
 * 1. Core ISO/IEC 8825-1 BER-TLV Wire Primitives (1..8 Byte Tags, Multi-byte Len)
 * ============================================================================ */
uint16_t ber_tlv_encoded_tag_len(uint64_t tag);
uint16_t ber_tlv_encoded_len_len(uint32_t length);
uint16_t ber_tlv_decode_tag(const uint8_t *buf, size_t max_len, uint64_t *out_tag);
uint16_t ber_tlv_decode_len(const uint8_t *buf, size_t max_len, uint32_t *out_len);
uint16_t ber_tlv_encode_tag(uint64_t tag, uint8_t *out_buf, size_t out_cap);
uint16_t ber_tlv_encode_len(uint32_t length, uint8_t *out_buf, size_t out_cap);
bool     ber_tlv_tag_is_constructed(uint64_t tag);

/* ============================================================================
 * 2. Wire Buffer Inspection & Construction (snake_case, 1..8 Byte Tag Support)
 * ============================================================================ */
uint32_t ber_tlv_wire_total_len(const uint8_t *wire);
uint16_t ber_tlv_wire_tag_len(const uint8_t *wire);
uint64_t ber_tlv_wire_tag_value(const uint8_t *wire);
uint16_t ber_tlv_wire_len_len(const uint8_t *wire);
uint32_t ber_tlv_wire_len_value(const uint8_t *wire);
uint32_t ber_tlv_wire_read_value(uint8_t *out_val, uint16_t *out_val_len, const uint8_t *wire);

int32_t  ber_tlv_wire_count(const uint8_t *wire, int64_t wire_len);
int64_t  ber_tlv_wire_get_at(uint8_t *out_tlv, uint16_t *out_tlv_len, const uint8_t *wire, int64_t wire_len, int64_t index);
void     ber_tlv_wire_get_next(uint8_t *out_tlv, uint16_t *out_tlv_len, const uint8_t *wire, int32_t wire_len);

bool     ber_tlv_wire_find_tag(uint8_t *out_tlv, uint16_t *out_tlv_len, const uint8_t *wire, int32_t wire_len, uint64_t target_tag);
uint16_t ber_tlv_wire_pack(uint8_t *out_wire, uint16_t *out_wire_len, uint64_t tag, const uint8_t *val, uint16_t val_len);
void     ber_tlv_wire_unpack(uint64_t *out_tag, uint8_t *out_val, uint16_t *out_val_len, const uint8_t *wire, uint16_t wire_len);
const uint8_t *ber_tlv_wire_seek_flat(uint8_t *out_tlv, int32_t *out_tlv_len, const uint8_t *wire, uint16_t wire_len, uint64_t target_tag);

/* ============================================================================
 * 3. Zero-Heap BER-TLV Node & Tree Operations (snake_case)
 * ============================================================================ */
void       ber_tlv_reset(ber_tlv_t *node);
void       ber_tlv_children_reset(ber_tlv_t *node);
ber_tlv_t *ber_tlv_alloc(void);
void       ber_tlv_free(ber_tlv_t *node);
uint8_t    ber_tlv_has_children(const ber_tlv_t *node);
void       ber_tlv_set_tag(ber_tlv_t *node, uint64_t tag);
uint64_t   ber_tlv_get_tag(const ber_tlv_t *node);
uint16_t   ber_tlv_get_length(const ber_tlv_t *node);
void       ber_tlv_set_length(ber_tlv_t *node, uint32_t length);
void       ber_tlv_set_value(ber_tlv_t *node, const uint8_t *val, uint16_t val_len);
uint16_t   ber_tlv_get_value(const ber_tlv_t *node, uint8_t *out_val, uint16_t *out_val_len);
void       ber_tlv_set(ber_tlv_t *node, uint64_t tag, const uint8_t *val, uint16_t val_len);
int32_t    ber_tlv_child_count(const ber_tlv_t *node);
void       ber_tlv_child_add(ber_tlv_t *node, uint64_t tag, const uint8_t *val, uint16_t val_len);
void       ber_tlv_children_free(ber_tlv_t *node);

ber_tlv_t *ber_tlv_array_alloc(int32_t count);
void       ber_tlv_array_free(ber_tlv_t *arr, int32_t count);
void       ber_tlv_array_reset(ber_tlv_t *arr, int32_t count);

int32_t    ber_tlv_parse_wire(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len);
void       ber_tlv_parse_primitive(ber_tlv_t *out_node, const uint8_t *wire, uint16_t wire_len);
void       ber_tlv_parse_children(ber_tlv_t *node);

bool       ber_tlv_find_in_tree(const ber_tlv_t *root, ber_tlv_t *out_node, uint64_t target_tag);
void       ber_tlv_filter_tags(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len, const uint64_t *tags, int32_t tag_count);
void       ber_tlv_filter_tags_u16(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len, const uint16_t *tags, int32_t tag_count);

int8_t    *ber_tlv_to_hex_string(const ber_tlv_t *node, int8_t *out_hex);
bool       ber_tlv_find_tag_hex(int8_t *out_hex, const uint8_t *wire, int32_t wire_len, uint64_t target_tag);

int32_t    ber_tlv_array_find_first(ber_tlv_t *out_node, const ber_tlv_t *arr, int32_t count, uint64_t target_tag);
int32_t    ber_tlv_array_find_last(ber_tlv_t *out_node, const ber_tlv_t *arr, int32_t count, uint64_t target_tag);
bool       ber_tlv_equals(const ber_tlv_t *a, const ber_tlv_t *b);

int32_t    ber_tlv_tl_count(const uint8_t *tl_wire, int32_t tl_len);
uint16_t   ber_tlv_tl_item_len(const uint8_t *tl_wire);
int64_t    ber_tlv_tl_get_at(uint8_t *out_tl, uint16_t *out_tl_len, const uint8_t *tl_wire, int32_t tl_len, int64_t index);
void       ber_tlv_parse_tl_wire(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *tl_wire, int32_t tl_len);
int32_t    ber_tlv_array_fill_from_wire(ber_tlv_t *arr, int32_t count, const uint8_t *wire, uint16_t wire_len);

void       ber_tlv_debug_node(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *node);
void       ber_tlv_debug_array(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *arr, int32_t count);

/* ============================================================================
 * 4. Legacy Compatibility Macros (Zero-overhead mapping for existing callers)
 * ============================================================================ */
#define tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv   ber_tlv_wire_total_len
#define tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv        ber_tlv_wire_tag_len
#define tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv         ber_tlv_wire_tag_value
#define tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv     ber_tlv_wire_len_len
#define tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv      ber_tlv_wire_len_value
#define tlv_getLengthOfValueFromThisUnsignedCharArrayAsTlv      ber_tlv_wire_len_value
#define tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv       ber_tlv_wire_read_value

#define tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv          ber_tlv_wire_count
#define tlv_getIndexOfTlvInUnsignedCharArrayAsTlv               ber_tlv_wire_get_at
#define tlv_getNextTlvInUnsignedCharArrayAsTlv                  ber_tlv_wire_get_next

#define tlv_findTagFromThisUnsignedCharArrayAsTlv               ber_tlv_wire_find_tag
#define tlv_tag_isConstructed                                   ber_tlv_tag_is_constructed
#define tlv_setTagLengthValueInUnsignedCharArrayAsTlv           ber_tlv_wire_pack
#define tlv_getTagLengthValueFromUnsignedCharArrayAsTlv         ber_tlv_wire_unpack
#define tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild     ber_tlv_wire_seek_flat

#define tlv_reset                                               ber_tlv_reset
#define tlv_child_reset                                         ber_tlv_children_reset
#define tlv_new                                                 ber_tlv_alloc
#define tlv_delete                                              ber_tlv_free
#define tlv_hasChild                                            ber_tlv_has_children
#define tlv_setTag                                              ber_tlv_set_tag
#define tlv_getTag                                              ber_tlv_get_tag
#define tlv_getLength                                           ber_tlv_get_length
#define tlv_setLength                                           ber_tlv_set_length
#define tlv_setValue                                            ber_tlv_set_value
#define tlv_getValue                                            ber_tlv_get_value
#define tlv_setTlv                                              ber_tlv_set
#define tlv_getNumberOfChild                                    ber_tlv_child_count
#define tlv_child_setTlv                                        ber_tlv_child_add
#define tlv_child_delete                                        ber_tlv_children_free

#define tlvArray_new                                            ber_tlv_array_alloc
#define tlvArray_delete                                         ber_tlv_array_free
#define tlvArray_reset                                          ber_tlv_array_reset

#define tlv_parseUnsingedCharArrayAsTlvs                        ber_tlv_parse_wire
#define tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv         ber_tlv_parse_primitive
#define tlv_child_parse                                         ber_tlv_parse_children

#define tlv_findTag                                             ber_tlv_find_in_tree
#define tlv_findTagsListFromThisUnsignedCharArrayAsTlv          ber_tlv_filter_tags_u16
#define tlv_convertToHexString                                  ber_tlv_to_hex_string
#define tlv_getHexStringOfTagInThisUnsignedCharArrayAsTlv       ber_tlv_find_tag_hex

#define tlvArray_findFirstElementByTag                          ber_tlv_array_find_first
#define tlvArray_findLastElementByTag                           ber_tlv_array_find_last
#define tlv_equals                                              ber_tlv_equals

#define tlv_howManyTlsIsExistInUnsignedCharArrayAsTl            ber_tlv_tl_count
#define tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl           ber_tlv_tl_item_len
#define tlv_getIndexOfTlInUnsignedCharArrayAsTl                 ber_tlv_tl_get_at
#define tlv_parseUnsingedCharArrayAsTls                         ber_tlv_parse_tl_wire
#define tlvArray_getValueFromUnsignedCharArrayAsTlv             ber_tlv_array_fill_from_wire

#define tlv_debug                                               ber_tlv_debug_node
#define tlvArray_debug                                          ber_tlv_debug_array

#ifdef __cplusplus
}
#endif

#endif /* TLV_BER_TLV_H */
