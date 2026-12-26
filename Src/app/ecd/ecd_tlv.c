#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "app/ecd/ecd_tlv.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hps/iso8583/iso8583_engine.h"

void ecd_tlv_init(ecd_tlv_list_t *list) {
    if (list) hps_zero_obj(*list);
}

bool ecd_tlv_add_str(ecd_tlv_list_t *list, uint8_t tag, const char *val) {
    if (!list || !val) return false;
    const size_t vlen = hps_cstr_length(val);
    if (vlen > 255u || vlen >= ECD_TLV_MAX_VAL_LEN) return false;
    if (list->length >= ECD_TLV_MAX_ITEMS) return false;

    ecd_tlv_item_t *it = &list->data[list->length++];
    it->tag    = tag;
    it->length = (uint16_t)vlen;
    hps_memcpy(it->value, val, vlen);
    it->value[vlen] = '\0';
    return true;
}

size_t ecd_tlv_serialize_item(uint8_t tag, const char *value, size_t length,
                              char *out, size_t capacity)
{
    uint8_t header[2];
    if (!value || !out || length > 255u || length >= ECD_TLV_MAX_VAL_LEN ||
        capacity < 4u + length + 1u) return 0u;
    header[0] = tag;
    header[1] = (uint8_t)length;
    if (iso_bin_to_hex(header, sizeof(header), out, capacity) != 4u) return 0u;
    if (length) hps_memcpy(out + 4u, value, length);
    out[4u + length] = '\0';
    return 4u + length;
}

size_t ecd_tlv_serialize(const ecd_tlv_list_t *HPS_RESTRICT list, char *HPS_RESTRICT out_str, size_t out_cap) {
    size_t i, pos = 0u;
    if (!list || !out_str || out_cap == 0u || list->length > ECD_TLV_MAX_ITEMS) return 0u;
    out_str[0] = '\0';
    for (i = 0u; i < list->length; ++i) {
        const ecd_tlv_item_t *it = &list->data[i];
        const size_t n = ecd_tlv_serialize_item(it->tag, it->value, it->length,
                                                 out_str + pos, out_cap - pos);
        if (!n) {
            out_str[0] = '\0';
            return 0u;
        }
        pos += n;
    }
    return pos;
}

bool ecd_tlv_parse(const char *HPS_RESTRICT tlv_str, size_t tlv_len, ecd_tlv_list_t *HPS_RESTRICT out_list) {
    if (!tlv_str || !out_list) return false;
    ecd_tlv_init(out_list);

    size_t pos = 0u;
    while (pos + 4u <= tlv_len) {
        hps_vec_storage(hdr, uint8_t, 2);
        if (iso_hex_to_bin(&tlv_str[pos], 4u, hdr, sizeof(hdr)) != 2u) {
            return false;
        }
        const uint8_t  tag  = hdr[0];
        const uint16_t vlen = hdr[1];
        pos += 4u;

        if (pos + vlen > tlv_len) return false;
        if (out_list->length >= ECD_TLV_MAX_ITEMS) return false;

        ecd_tlv_item_t *it = &out_list->data[out_list->length++];
        it->tag    = tag;
        it->length = vlen;
        if (vlen > 0) {
            const size_t copy_n = (vlen < ECD_TLV_MAX_VAL_LEN - 1u) ? (size_t)vlen : (ECD_TLV_MAX_VAL_LEN - 1u);
            hps_memcpy(it->value, &tlv_str[pos], copy_n);
            it->value[copy_n] = '\0';
        } else {
            it->value[0] = '\0';
        }
        pos += vlen;
    }
    return (pos == tlv_len);
}

const ecd_tlv_item_t *ecd_tlv_find(const ecd_tlv_list_t *list, uint8_t tag) {
    if (!list) return NULL;
    for (size_t i = 0u; i < list->length; ++i) {
        if (list->data[i].tag == tag) return &list->data[i];
    }
    return NULL;
}

bool ecd_tlv_extract_key_kcv(const char *HPS_RESTRICT tag_val, char out_key_hex[33], char out_kcv_hex[ECD_KCV_HEX_LEN + 1]) {
    if (!tag_val || !out_key_hex) return false;

    const char *kcv_ptr = hps_cstr_find(tag_val, ",KCV:");
    const size_t key_len = kcv_ptr ? (size_t)(kcv_ptr - tag_val) : hps_cstr_length(tag_val);
    if (key_len < 16u || key_len > 32u) return false;

    hps_memcpy(out_key_hex, tag_val, key_len);
    out_key_hex[key_len] = '\0';

    if (out_kcv_hex) {
        out_kcv_hex[0] = '\0';
        if (kcv_ptr) {
            const char *p = kcv_ptr + 5;
            while (*p == ' ') p++;
            size_t klen = hps_cstr_length(p);
            if (klen != 6u && klen != 16u && klen != ECD_KCV_HEX_LEN) return false;
            hps_memcpy(out_kcv_hex, p, klen);
            out_kcv_hex[klen] = '\0';
        }
    }
    return true;
}
