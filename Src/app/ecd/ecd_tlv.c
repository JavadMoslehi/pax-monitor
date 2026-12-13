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
    if (list->count >= ECD_TLV_MAX_ITEMS) return false;

    ecd_tlv_item_t *it = &list->items[list->count++];
    it->tag    = tag;
    it->length = (uint16_t)vlen;
    hps_memcpy(it->value, val, vlen);
    it->value[vlen] = '\0';
    return true;
}

size_t ecd_tlv_serialize(const ecd_tlv_list_t *HPS_RESTRICT list, char *HPS_RESTRICT out_str, size_t out_cap) {
    if (!list || !out_str || out_cap == 0u) return 0u;
    out_str[0] = '\0';

    size_t pos = 0u;
    for (size_t i = 0u; i < list->count; ++i) {
        const ecd_tlv_item_t *it = &list->items[i];
        if (pos + 4u + it->length + 1u > out_cap) return 0u;

        const uint8_t hdr_bytes[2] = { it->tag, (uint8_t)(it->length & 0xFFu) };
        char hdr_hex[5];
        if (iso_bin_to_hex(hdr_bytes, 2u, hdr_hex, sizeof(hdr_hex)) != 4u) return 0u;

        hps_memcpy(&out_str[pos], hdr_hex, 4u);
        pos += 4u;
        if (it->length > 0) {
            hps_memcpy(&out_str[pos], it->value, it->length);
            pos += it->length;
        }
    }
    out_str[pos] = '\0';
    return pos;
}

bool ecd_tlv_parse(const char *HPS_RESTRICT tlv_str, size_t tlv_len, ecd_tlv_list_t *HPS_RESTRICT out_list) {
    if (!tlv_str || !out_list) return false;
    ecd_tlv_init(out_list);

    size_t pos = 0u;
    while (pos + 4u <= tlv_len) {
        uint8_t hdr[2];
        if (iso_hex_to_bin(&tlv_str[pos], 4u, hdr, sizeof(hdr)) != 2u) {
            return false;
        }
        const uint8_t  tag  = hdr[0];
        const uint16_t vlen = hdr[1];
        pos += 4u;

        if (pos + vlen > tlv_len) return false;
        if (out_list->count >= ECD_TLV_MAX_ITEMS) return false;

        ecd_tlv_item_t *it = &out_list->items[out_list->count++];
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
    for (size_t i = 0u; i < list->count; ++i) {
        if (list->items[i].tag == tag) return &list->items[i];
    }
    return NULL;
}

bool ecd_tlv_extract_key_kcv(const char *HPS_RESTRICT tag_val, char out_key_hex[33], char out_kcv_hex[17]) {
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
            if (klen == 32u && hps_memcmp(p, p + 16, 16u) == 0) {
                /* ROJEH repeats the same 8-byte KCV as two hex blocks. */
                klen = 16u;
            }
            if (klen != 6u && klen != 16u) return false;
            hps_memcpy(out_kcv_hex, p, klen);
            out_kcv_hex[klen] = '\0';
        }
    }
    return true;
}
