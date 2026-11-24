#include "../Inc/ecd_tlv.h"
#include "../Inc/ecd_iso8583_engine.h"
#include <string.h>

void ecd_tlv_init(ecd_tlv_list_t *list) {
    if (list) memset(list, 0, sizeof(*list));
}

bool ecd_tlv_add_str(ecd_tlv_list_t *list, ecd_u8_t tag, const char *val) {
    size_t vlen;
    ecd_tlv_item_t *it;
    if (!list || !val) return false;
    vlen = strlen(val);
    if (vlen > 255 || vlen >= ECD_TLV_MAX_VAL_LEN) return false;
    if (list->count >= ECD_TLV_MAX_ITEMS) return false;

    it = &list->items[list->count++];
    it->tag    = tag;
    it->length = (ecd_u16_t)vlen;
    memcpy(it->value, val, vlen);
    it->value[vlen] = '\0';
    return true;
}

size_t ecd_tlv_serialize(const ecd_tlv_list_t *list, char *out_str, size_t out_cap) {
    size_t i, pos = 0;
    if (!list || !out_str || out_cap == 0) return 0;
    out_str[0] = '\0';

    for (i = 0; i < list->count; ++i) {
        const ecd_tlv_item_t *it = &list->items[i];
        ecd_u8_t hdr_bytes[2];
        char hdr_hex[5];

        if (pos + 4 + it->length + 1 > out_cap) return 0;
        hdr_bytes[0] = it->tag;
        hdr_bytes[1] = (ecd_u8_t)(it->length & 0xFFU);
        if (iso_bin_to_hex(hdr_bytes, 2, hdr_hex, sizeof(hdr_hex)) != 4) return 0;

        memcpy(&out_str[pos], hdr_hex, 4);
        pos += 4;
        if (it->length > 0) {
            memcpy(&out_str[pos], it->value, it->length);
            pos += it->length;
        }
    }
    out_str[pos] = '\0';
    return pos;
}

bool ecd_tlv_parse(const char *tlv_str, size_t tlv_len, ecd_tlv_list_t *out_list) {
    size_t pos = 0;
    if (!tlv_str || !out_list) return false;
    ecd_tlv_init(out_list);

    while (pos + 4 <= tlv_len) {
        ecd_u8_t hdr[2];
        ecd_u8_t tag;
        ecd_u16_t vlen;
        ecd_tlv_item_t *it;

        if (iso_hex_to_bin(&tlv_str[pos], 4, hdr, sizeof(hdr)) != 2) {
            return false;
        }
        tag  = hdr[0];
        vlen = hdr[1];
        pos += 4;

        if (pos + vlen > tlv_len) return false;
        if (out_list->count >= ECD_TLV_MAX_ITEMS) return false;

        it = &out_list->items[out_list->count++];
        it->tag    = tag;
        it->length = vlen;
        if (vlen > 0) {
            size_t copy_n = (vlen < ECD_TLV_MAX_VAL_LEN - 1) ? vlen : (ECD_TLV_MAX_VAL_LEN - 1);
            memcpy(it->value, &tlv_str[pos], copy_n);
            it->value[copy_n] = '\0';
        } else {
            it->value[0] = '\0';
        }
        pos += vlen;
    }
    return (pos == tlv_len);
}

const ecd_tlv_item_t *ecd_tlv_find(const ecd_tlv_list_t *list, ecd_u8_t tag) {
    size_t i;
    if (!list) return NULL;
    for (i = 0; i < list->count; ++i) {
        if (list->items[i].tag == tag) return &list->items[i];
    }
    return NULL;
}

bool ecd_tlv_extract_key_kcv(const char *tag_val, char out_key_hex[33], char out_kcv_hex[17]) {
    const char *kcv_ptr;
    size_t key_len = 0;
    if (!tag_val || !out_key_hex) return false;

    kcv_ptr = strstr(tag_val, ",KCV:");
    if (kcv_ptr) {
        key_len = (size_t)(kcv_ptr - tag_val);
    } else {
        key_len = strlen(tag_val);
    }
    if (key_len < 16 || key_len > 32) return false;

    memcpy(out_key_hex, tag_val, key_len);
    out_key_hex[key_len] = '\0';

    if (out_kcv_hex) {
        out_kcv_hex[0] = '\0';
        if (kcv_ptr) {
            const char *p = kcv_ptr + 5;
            size_t klen;
            while (*p == ' ') p++;
            klen = strlen(p);
            if (klen > 16) klen = 16;
            memcpy(out_kcv_hex, p, klen);
            out_kcv_hex[klen] = '\0';
        }
    }
    return true;
}
