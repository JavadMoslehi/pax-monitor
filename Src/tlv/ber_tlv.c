#include "tlv/ber_tlv.h"
#include "app/debug.h"
#include "hps/hps_mempool.h"

HPS_MEMPOOL_DEFINE(ber_tlv_node_pool, ber_tlv_t, 32u)
HPS_BUFFER_POOL_DEFINE(ber_tlv_array_pool, 100u * sizeof(ber_tlv_t), 4u)

/* ============================================================================
 * 1. Core ISO/IEC 8825-1 BER-TLV Wire Primitives (1..8 Byte Tags, Multi-byte Len)
 * ============================================================================ */
uint16_t ber_tlv_encoded_tag_len(uint64_t tag) {
    uint16_t n = 1u;
    uint64_t tmp = tag;
    while ((tmp >> 8) != 0u && n < BER_TLV_MAX_TAG_BYTES) {
        n++;
        tmp >>= 8;
    }
    return n;
}

uint16_t ber_tlv_encoded_len_len(uint32_t length) {
    if (length < 0x80u)      return 1u;
    if (length <= 0xFFu)     return 2u;
    if (length <= 0xFFFFu)   return 3u;
    if (length <= 0xFFFFFFu) return 4u;
    return 5u;
}

uint16_t ber_tlv_decode_tag(const uint8_t *buf, size_t max_len, uint64_t *out_tag) {
    uint64_t tag = 0u;
    uint16_t idx = 0u;
    if (!buf || max_len == 0u) {
        if (out_tag) *out_tag = 0u;
        return 0u;
    }
    tag = (uint64_t)buf[idx++];
    if ((tag & 0x1Fu) == 0x1Fu) {
        while (idx < max_len && idx < BER_TLV_MAX_TAG_BYTES) {
            uint8_t b = buf[idx++];
            tag = (tag << 8) | (uint64_t)b;
            if ((b & 0x80u) == 0u) {
                break;
            }
        }
    }
    if (out_tag) *out_tag = tag;
    return idx;
}

uint16_t ber_tlv_decode_len(const uint8_t *buf, size_t max_len, uint32_t *out_len) {
    uint8_t first;
    uint8_t num_octets;
    uint32_t len = 0u;
    uint16_t i;
    if (!buf || max_len == 0u) {
        if (out_len) *out_len = 0u;
        return 0u;
    }
    first = buf[0];
    if ((first & 0x80u) == 0u) {
        if (out_len) *out_len = (uint32_t)first;
        return 1u;
    }
    num_octets = (uint8_t)(first & 0x7Fu);
    if (num_octets == 0u || num_octets > 4u || (size_t)(1u + num_octets) > max_len) {
        if (out_len) *out_len = 0u;
        return 0u;
    }
    for (i = 0u; i < (uint16_t)num_octets; ++i) {
        len = (len << 8) | (uint32_t)buf[1u + i];
    }
    if (out_len) *out_len = len;
    return (uint16_t)(1u + num_octets);
}

uint16_t ber_tlv_encode_tag(uint64_t tag, uint8_t *out_buf, size_t out_cap) {
    uint16_t n = ber_tlv_encoded_tag_len(tag);
    uint16_t i;
    if (!out_buf || out_cap < (size_t)n) return 0u;
    for (i = 0u; i < n; ++i) {
        uint16_t shift = (uint16_t)((n - 1u - i) * 8u);
        out_buf[i] = (uint8_t)((tag >> shift) & 0xFFu);
    }
    return n;
}

uint16_t ber_tlv_encode_len(uint32_t length, uint8_t *out_buf, size_t out_cap) {
    uint16_t n = ber_tlv_encoded_len_len(length);
    if (!out_buf || out_cap < (size_t)n) return 0u;
    if (n == 1u) {
        out_buf[0] = (uint8_t)length;
    } else {
        uint16_t num_octets = (uint16_t)(n - 1u);
        uint16_t i;
        out_buf[0] = (uint8_t)(0x80u | num_octets);
        for (i = 0u; i < num_octets; ++i) {
            uint16_t shift = (uint16_t)((num_octets - 1u - i) * 8u);
            out_buf[1u + i] = (uint8_t)((length >> shift) & 0xFFu);
        }
    }
    return n;
}

bool ber_tlv_tag_is_constructed(uint64_t tag) {
    uint16_t n = ber_tlv_encoded_tag_len(tag);
    uint8_t first_byte = (uint8_t)((tag >> ((n - 1u) * 8u)) & 0xFFu);
    return ((first_byte & 0x20u) != 0u);
}

/* ============================================================================
 * 2. Wire Buffer Inspection & Construction (snake_case, 1..8 Byte Tag Support)
 * ============================================================================ */
uint16_t ber_tlv_wire_tag_len(const uint8_t *wire) {
    if (!wire) return 0u;
    return ber_tlv_decode_tag(wire, BER_TLV_MAX_TAG_BYTES, NULL);
}

uint64_t ber_tlv_wire_tag_value(const uint8_t *wire) {
    uint64_t tag = 0u;
    if (!wire) return 0u;
    ber_tlv_decode_tag(wire, BER_TLV_MAX_TAG_BYTES, &tag);
    return tag;
}

uint16_t ber_tlv_wire_len_len(const uint8_t *wire) {
    uint16_t tlen;
    if (!wire) return 0u;
    tlen = ber_tlv_wire_tag_len(wire);
    return ber_tlv_decode_len(wire + tlen, 5u, NULL);
}

uint32_t ber_tlv_wire_len_value(const uint8_t *wire) {
    uint16_t tlen;
    uint32_t vlen = 0u;
    if (!wire) return 0u;
    tlen = ber_tlv_wire_tag_len(wire);
    if (ber_tlv_decode_len(wire + tlen, 5u, &vlen) == 0u) return 0xFFFFFFFFu;
    return vlen;
}

uint32_t ber_tlv_wire_total_len(const uint8_t *wire) {
    if (!wire) return 0u;
    return (uint32_t)ber_tlv_wire_tag_len(wire)
         + (uint32_t)ber_tlv_wire_len_len(wire)
         + ber_tlv_wire_len_value(wire);
}

uint32_t ber_tlv_wire_read_value(uint8_t *out_val, uint16_t *out_val_len, const uint8_t *wire) {
    uint32_t vlen = ber_tlv_wire_len_value(wire);
    uint16_t hdr_len = (uint16_t)(ber_tlv_wire_tag_len(wire) + ber_tlv_wire_len_len(wire));
    if (out_val_len) *out_val_len = (uint16_t)vlen;
    if (out_val && wire && vlen > 0u) {
        memmove(out_val, wire + hdr_len, (size_t)vlen);
    }
    return vlen;
}

int32_t ber_tlv_wire_count(const uint8_t *wire, int64_t wire_len) {
    int64_t offset = 0;
    int32_t count = 0;
    if (!wire || wire_len <= 0) return 0;
    while (offset < wire_len) {
        uint32_t item_len = ber_tlv_wire_total_len(wire + offset);
        if (item_len == 0u || (offset + (int64_t)item_len) > wire_len) break;
        offset += (int64_t)item_len;
        count++;
    }
    return count;
}

int64_t ber_tlv_wire_get_at(uint8_t *out_tlv, uint16_t *out_tlv_len, const uint8_t *wire, int64_t wire_len, int64_t index) {
    int32_t total = ber_tlv_wire_count(wire, wire_len);
    int64_t offset = 0;
    if (0 <= index && index < total) {
        int32_t i;
        uint32_t cur_len = 0u;
        for (i = 0; i < (int32_t)index; i++) {
            cur_len = ber_tlv_wire_total_len(wire + offset);
            offset += (int64_t)cur_len;
        }
        cur_len = ber_tlv_wire_total_len(wire + offset);
        if (out_tlv && cur_len > 0u) memmove(out_tlv, wire + offset, (size_t)cur_len);
        if (out_tlv_len) *out_tlv_len = (uint16_t)cur_len;
        return index;
    }
    if (out_tlv_len) *out_tlv_len = 0u;
    return -1;
}

void ber_tlv_wire_get_next(uint8_t *out_tlv, uint16_t *out_tlv_len, const uint8_t *wire, int32_t wire_len) {
    uint32_t cur_len, next_len;
    if (!wire || wire_len <= 0) {
        if (out_tlv_len) *out_tlv_len = 0u;
        return;
    }
    cur_len = ber_tlv_wire_total_len(wire);
    if ((int32_t)cur_len >= wire_len) {
        if (out_tlv_len) *out_tlv_len = 0u;
        return;
    }
    next_len = ber_tlv_wire_total_len(wire + cur_len);
    if (next_len > 0u && (int32_t)(cur_len + next_len) <= wire_len) {
        if (out_tlv) memmove(out_tlv, wire + cur_len, (size_t)next_len);
        if (out_tlv_len) *out_tlv_len = (uint16_t)next_len;
    } else {
        if (out_tlv_len) *out_tlv_len = 0u;
    }
}

bool ber_tlv_wire_find_tag(uint8_t *out_tlv, uint16_t *out_tlv_len, const uint8_t *wire, int32_t wire_len, uint64_t target_tag) {
    int32_t total = ber_tlv_wire_count(wire, wire_len);
    int32_t i;
    for (i = 0; i < total; i++) {
        uint8_t item_buf[BER_TLV_MAX_VALUE_LEN + 16u];
        uint16_t item_len = 0u;
        uint64_t cur_tag;
        ber_tlv_wire_get_at(item_buf, &item_len, wire, wire_len, i);
        cur_tag = ber_tlv_wire_tag_value(item_buf);
        if (target_tag == cur_tag) {
            if (out_tlv) memmove(out_tlv, item_buf, item_len);
            if (out_tlv_len) *out_tlv_len = item_len;
            return true;
        }
        if (ber_tlv_tag_is_constructed(cur_tag)) {
            uint16_t hdr_len = (uint16_t)(ber_tlv_wire_tag_len(item_buf) + ber_tlv_wire_len_len(item_buf));
            if (item_len > hdr_len &&
                ber_tlv_wire_find_tag(out_tlv, out_tlv_len, item_buf + hdr_len, (int32_t)(item_len - hdr_len), target_tag)) {
                return true;
            }
        }
    }
    if (out_tlv_len) *out_tlv_len = 0u;
    return false;
}

uint16_t ber_tlv_wire_pack(uint8_t *out_wire, uint16_t *out_wire_len, uint64_t tag, const uint8_t *val, uint16_t val_len) {
    uint16_t pos = 0u;
    if (!out_wire) return 0u;
    pos = (uint16_t)(pos + ber_tlv_encode_tag(tag, out_wire + pos, 16u));
    pos = (uint16_t)(pos + ber_tlv_encode_len((uint32_t)val_len, out_wire + pos, 16u));
    if (val && val_len > 0u) {
        memmove(out_wire + pos, val, val_len);
        pos = (uint16_t)(pos + val_len);
    }
    if (out_wire_len) *out_wire_len = pos;
    return pos;
}

void ber_tlv_wire_unpack(uint64_t *out_tag, uint8_t *out_val, uint16_t *out_val_len, const uint8_t *wire, uint16_t wire_len) {
    (void)wire_len;
    if (out_tag) *out_tag = ber_tlv_wire_tag_value(wire);
    ber_tlv_wire_read_value(out_val, out_val_len, wire);
}

const uint8_t *ber_tlv_wire_seek_flat(uint8_t *out_tlv, int32_t *out_tlv_len, const uint8_t *wire, uint16_t wire_len, uint64_t target_tag) {
    const uint8_t *ptr = wire;
    if (!wire) return NULL;
    while (ptr < wire + wire_len) {
        uint32_t total_len = ber_tlv_wire_total_len(ptr);
        if (total_len == 0u || (ptr + total_len) > (wire + wire_len)) break;
        if (ber_tlv_wire_tag_value(ptr) == target_tag) {
            if (out_tlv) memmove(out_tlv, ptr, total_len);
            if (out_tlv_len) *out_tlv_len = (int32_t)total_len;
            return ptr;
        }
        ptr += total_len;
    }
    return NULL;
}

/* ============================================================================
 * 3. Zero-Heap BER-TLV Node & Tree Operations (snake_case)
 * ============================================================================ */
void ber_tlv_children_reset(ber_tlv_t *node) {
    if (node) {
        int32_t i;
        bool must_free = (node->numberOfChild > 0);
        int32_t count = must_free ? node->numberOfChild : (int32_t)BER_TLV_MAX_CHILDREN;
        if (count > (int32_t)BER_TLV_MAX_CHILDREN) count = (int32_t)BER_TLV_MAX_CHILDREN;
        for (i = 0; i < count; i++) {
            if (must_free && node->child[i]) {
                ber_tlv_children_reset(node->child[i]);
                (void)ber_tlv_node_pool_free(node->child[i]);
            }
            node->child[i] = NULL;
        }
        node->numberOfChild = 0;
    }
}

void ber_tlv_reset(ber_tlv_t *node) {
    if (!node) return;
    node->tag = 0u;
    node->length = 0u;
    memset(node->value, 0, sizeof(node->value));
    ber_tlv_children_reset(node);
}

ber_tlv_t *ber_tlv_alloc(void) {
    ber_tlv_t *node = (ber_tlv_t *)ber_tlv_node_pool_malloc(sizeof(ber_tlv_t));
    if (!node) return NULL;
    node->numberOfChild = 0;
    ber_tlv_reset(node);
    return node;
}

void ber_tlv_free(ber_tlv_t *node) {
    if (node) {
        ber_tlv_reset(node);
        (void)ber_tlv_node_pool_free(node);
    }
}

uint8_t ber_tlv_has_children(const ber_tlv_t *node) {
    return (node && ber_tlv_tag_is_constructed(node->tag)) ? 1u : 0u;
}

void     ber_tlv_set_tag(ber_tlv_t *node, uint64_t tag) { if (node) node->tag = tag; }
uint64_t ber_tlv_get_tag(const ber_tlv_t *node)           { return node ? node->tag : 0u; }
uint16_t ber_tlv_get_length(const ber_tlv_t *node)        { return node ? (uint16_t)node->length : 0u; }
void     ber_tlv_set_length(ber_tlv_t *node, uint32_t len){ if (node) node->length = len; }

void ber_tlv_set_value(ber_tlv_t *node, const uint8_t *val, uint16_t val_len) {
    if (node) {
        uint16_t copy_len = (val_len <= BER_TLV_MAX_VALUE_LEN) ? val_len : (uint16_t)BER_TLV_MAX_VALUE_LEN;
        memset(node->value, 0, sizeof(node->value));
        if (val && copy_len > 0u) memmove(node->value, val, copy_len);
        ber_tlv_set_length(node, copy_len);
    }
}

uint16_t ber_tlv_get_value(const ber_tlv_t *node, uint8_t *out_val, uint16_t *out_val_len) {
    if (node) {
        uint16_t len = ber_tlv_get_length(node);
        if (out_val && len > 0u) memmove(out_val, node->value, len);
        if (out_val_len) *out_val_len = len;
        return len;
    }
    if (out_val_len) *out_val_len = 0u;
    return 0u;
}

void ber_tlv_set(ber_tlv_t *node, uint64_t tag, const uint8_t *val, uint16_t val_len) {
    if (node) {
        ber_tlv_set_tag(node, tag);
        ber_tlv_set_value(node, val, val_len);
        ber_tlv_children_reset(node);
    }
}

int32_t ber_tlv_child_count(const ber_tlv_t *node) {
    return node ? node->numberOfChild : 0;
}

void ber_tlv_child_add(ber_tlv_t *node, uint64_t tag, const uint8_t *val, uint16_t val_len) {
    if (node && node->numberOfChild < (int32_t)BER_TLV_MAX_CHILDREN) {
        ber_tlv_t *child = ber_tlv_alloc();
        if (child != NULL) {
            ber_tlv_set(child, tag, val, val_len);
            node->child[node->numberOfChild++] = child;
        }
    }
}

void ber_tlv_children_free(ber_tlv_t *node) {
    ber_tlv_children_reset(node);
}

ber_tlv_t *ber_tlv_array_alloc(int32_t count) {
    ber_tlv_t *arr;
    if (count <= 0) return NULL;
    arr = (ber_tlv_t *)ber_tlv_array_pool_malloc((size_t)count * sizeof(ber_tlv_t));
    if (!arr) return NULL;
    memset(arr, 0, (size_t)count * sizeof(ber_tlv_t));
    return arr;
}

void ber_tlv_array_free(ber_tlv_t *arr, int32_t count) {
    if (!arr) return;
    ber_tlv_array_reset(arr, count);
    (void)ber_tlv_array_pool_free_ptr((void *)arr);
}

void ber_tlv_array_reset(ber_tlv_t *arr, int32_t count) {
    if (arr && count > 0) {
        int32_t i;
        for (i = 0; i < count; i++) {
            ber_tlv_reset(&arr[i]);
        }
    }
}

void ber_tlv_parse_primitive(ber_tlv_t *out_node, const uint8_t *wire, uint16_t wire_len) {
    uint16_t hdr_len;
    (void)wire_len;
    if (!out_node || !wire) return;
    ber_tlv_reset(out_node);
    ber_tlv_set_tag(out_node, ber_tlv_wire_tag_value(wire));
    hdr_len = (uint16_t)(ber_tlv_wire_tag_len(wire) + ber_tlv_wire_len_len(wire));
    ber_tlv_set_value(out_node, wire + hdr_len, (uint16_t)ber_tlv_wire_len_value(wire));
}

int32_t ber_tlv_parse_wire(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len) {
    int32_t total = ber_tlv_wire_count(wire, wire_len);
    int32_t i;
    for (i = 0; i < total; i++) {
        uint8_t item_buf[BER_TLV_MAX_VALUE_LEN + 16u] = { 0 };
        uint16_t item_len = 0u;
        uint64_t tag = 0u;
        uint8_t val[BER_TLV_MAX_VALUE_LEN] = { 0 };
        uint16_t val_len = 0u;
        ber_tlv_wire_get_at(item_buf, &item_len, wire, wire_len, i);
        ber_tlv_wire_unpack(&tag, val, &val_len, item_buf, item_len);
        ber_tlv_set(&out_nodes[i], tag, val, val_len);
        if (ber_tlv_has_children(&out_nodes[i])) {
            ber_tlv_parse_children(&out_nodes[i]);
        }
    }
    if (out_count) *out_count = total;
    return total;
}

void ber_tlv_parse_children(ber_tlv_t *node) {
    int32_t child_cnt;
    int32_t j;
    if (!node) return;
    child_cnt = ber_tlv_wire_count(node->value, (int64_t)node->length);
    for (j = 0; j < child_cnt; j++) {
        uint8_t child_buf[BER_TLV_MAX_VALUE_LEN + 16u] = { 0 };
        uint16_t child_len = 0u;
        uint64_t tag = 0u;
        uint8_t val[BER_TLV_MAX_VALUE_LEN] = { 0 };
        uint16_t val_len = 0u;
        ber_tlv_wire_get_at(child_buf, &child_len, node->value, (int64_t)node->length, j);
        ber_tlv_wire_unpack(&tag, val, &val_len, child_buf, child_len);
        ber_tlv_child_add(node, tag, val, val_len);
        if (node->numberOfChild > 0 && ber_tlv_has_children(node->child[node->numberOfChild - 1])) {
            ber_tlv_parse_children(node->child[node->numberOfChild - 1]);
        }
    }
}

bool ber_tlv_find_in_tree(const ber_tlv_t *root, ber_tlv_t *out_node, uint64_t target_tag) {
    if (root && out_node) {
        ber_tlv_reset(out_node);
        if (root->tag == target_tag) {
            ber_tlv_set_tag(out_node, root->tag);
            ber_tlv_set_value(out_node, root->value, (uint16_t)root->length);
            return true;
        }
        if (ber_tlv_has_children(root)) {
            int32_t j = 0;
            while (j < root->numberOfChild && root->child[j] != NULL) {
                if (ber_tlv_find_in_tree(root->child[j], out_node, target_tag)) {
                    return true;
                }
                j++;
            }
        }
    }
    return false;
}

void ber_tlv_filter_tags(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len, const uint64_t *tags, int32_t tag_count) {
    int32_t count = 0;
    ber_tlv_t *parsed;
    int32_t parsed_len = 0;
    int32_t i, j;
    if (!wire || wire_len <= 0 || !tags || tag_count <= 0 || !out_nodes) {
        if (out_count) *out_count = 0;
        return;
    }
#define BER_TLV_FILTER_POOL_CAP 100
    parsed = ber_tlv_array_alloc(BER_TLV_FILTER_POOL_CAP);
    if (!parsed) {
        if (out_count) *out_count = 0;
        return;
    }
    ber_tlv_parse_wire(parsed, &parsed_len, wire, wire_len);
    for (i = 0; i < parsed_len; i++) {
        for (j = 0; j < tag_count; j++) {
            ber_tlv_t found;
            memset(&found, 0, sizeof(found));
            if (ber_tlv_find_in_tree(&parsed[i], &found, tags[j])) {
                out_nodes[count++] = found;
            }
        }
    }
    ber_tlv_array_free(parsed, BER_TLV_FILTER_POOL_CAP);
    if (out_count) *out_count = count;
}

void ber_tlv_filter_tags_u16(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *wire, int32_t wire_len, const uint16_t *tags, int32_t tag_count) {
    uint64_t tags64[64];
    int32_t n = (tag_count < 64) ? tag_count : 64;
    int32_t i;
    if (!tags || n <= 0) {
        if (out_count) *out_count = 0;
        return;
    }
    for (i = 0; i < n; i++) {
        tags64[i] = (uint64_t)tags[i];
    }
    ber_tlv_filter_tags(out_nodes, out_count, wire, wire_len, tags64, n);
}

int8_t *ber_tlv_to_hex_string(const ber_tlv_t *node, int8_t *out_hex) {
    uint8_t hdr[16];
    uint16_t tlen, llen;
    size_t cur;
    if (!node || !out_hex) return NULL;
    tlen = ber_tlv_encode_tag(node->tag, hdr, sizeof(hdr));
    llen = ber_tlv_encode_len(node->length, hdr + tlen, sizeof(hdr) - tlen);
    cur = strlen((const char *)out_hex);
    unsignedCharArray_convertToHexString((unsigned char *)(out_hex + cur), hdr, (int)(tlen + llen));
    cur = strlen((const char *)out_hex);
    unsignedCharArray_convertToHexString((unsigned char *)(out_hex + cur), (unsigned char *)node->value, (int)node->length);
    return out_hex;
}

bool ber_tlv_find_tag_hex(int8_t *out_hex, const uint8_t *wire, int32_t wire_len, uint64_t target_tag) {
    ber_tlv_t nodes[20];
    int32_t count = 0;
    int32_t i;
    memset(nodes, 0, sizeof(nodes));
    ber_tlv_parse_wire(nodes, &count, wire, wire_len);
    for (i = 0; i < count; i++) {
        ber_tlv_t found;
        memset(&found, 0, sizeof(found));
        if (ber_tlv_find_in_tree(&nodes[i], &found, target_tag)) {
            ber_tlv_to_hex_string(&found, out_hex);
            ber_tlv_array_reset(nodes, count);
            return true;
        }
    }
    ber_tlv_array_reset(nodes, count);
    return false;
}

int32_t ber_tlv_array_find_first(ber_tlv_t *out_node, const ber_tlv_t *arr, int32_t count, uint64_t target_tag) {
    int32_t i;
    if (!out_node || !arr) return -1;
    for (i = 0; i < count; i++) {
        if (ber_tlv_get_tag(&arr[i]) == target_tag) {
            memmove(out_node, &arr[i], sizeof(ber_tlv_t));
            return i;
        }
    }
    return -1;
}

int32_t ber_tlv_array_find_last(ber_tlv_t *out_node, const ber_tlv_t *arr, int32_t count, uint64_t target_tag) {
    int32_t i;
    if (!out_node || !arr || count <= 0) return -1;
    for (i = count - 1; i >= 0; i--) {
        if (ber_tlv_get_tag(&arr[i]) == target_tag) {
            memmove(out_node, &arr[i], sizeof(ber_tlv_t));
            return i;
        }
    }
    return -1;
}

bool ber_tlv_equals(const ber_tlv_t *a, const ber_tlv_t *b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    if (a == b) return true;
    return (memcmp(a, b, sizeof(*a)) == 0);
}

int32_t ber_tlv_tl_count(const uint8_t *tl_wire, int32_t tl_len) {
    int32_t i = 0;
    int32_t count = 0;
    if (!tl_wire || tl_len <= 0) return 0;
    while (i < tl_len) {
        uint16_t tl = ber_tlv_tl_item_len(tl_wire + i);
        if (tl == 0u || (i + (int32_t)tl) > tl_len) break;
        i += (int32_t)tl;
        count++;
    }
    return count;
}

uint16_t ber_tlv_tl_item_len(const uint8_t *tl_wire) {
    if (!tl_wire) return 0u;
    return (uint16_t)(ber_tlv_wire_tag_len(tl_wire) + ber_tlv_wire_len_len(tl_wire));
}

int64_t ber_tlv_tl_get_at(uint8_t *out_tl, uint16_t *out_tl_len, const uint8_t *tl_wire, int32_t tl_len, int64_t index) {
    int32_t total = ber_tlv_tl_count(tl_wire, tl_len);
    int32_t offset = 0;
    if (0 <= index && index < total) {
        int32_t i;
        uint16_t cur_len = 0u;
        for (i = 0; i < (int32_t)index; i++) {
            cur_len = ber_tlv_tl_item_len(tl_wire + offset);
            offset += (int32_t)cur_len;
        }
        cur_len = ber_tlv_tl_item_len(tl_wire + offset);
        if (out_tl && cur_len > 0u) memmove(out_tl, tl_wire + offset, cur_len);
        if (out_tl_len) *out_tl_len = cur_len;
        return index;
    }
    if (out_tl_len) *out_tl_len = 0u;
    return -1;
}

void ber_tlv_parse_tl_wire(ber_tlv_t *out_nodes, int32_t *out_count, const uint8_t *tl_wire, int32_t tl_len) {
    int32_t idx = 0;
    uint8_t buf[32] = { 0 };
    uint16_t buf_len = 0u;
    while (ber_tlv_tl_get_at(buf, &buf_len, tl_wire, tl_len, idx) != -1) {
        ber_tlv_reset(&out_nodes[idx]);
        ber_tlv_set_tag(&out_nodes[idx], ber_tlv_wire_tag_value(buf));
        ber_tlv_set_length(&out_nodes[idx], ber_tlv_wire_len_value(buf));
        idx++;
    }
    if (out_count) *out_count = idx;
}

int32_t ber_tlv_array_fill_from_wire(ber_tlv_t *arr, int32_t count, const uint8_t *wire, uint16_t wire_len) {
    int32_t i;
    if (!arr || !wire) return 0;
    for (i = 0; i < count; i++) {
        if (ber_tlv_get_length(&arr[i]) == 0u) {
            uint8_t tmp[BER_TLV_MAX_VALUE_LEN + 16u] = { 0 };
            uint16_t tmp_len = 0u;
            if (ber_tlv_wire_find_tag(tmp, &tmp_len, wire, (int32_t)wire_len, ber_tlv_get_tag(&arr[i]))) {
                ber_tlv_parse_primitive(&arr[i], tmp, tmp_len);
            }
        }
    }
    return 1;
}

void ber_tlv_debug_node(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *node) {
    int32_t i;
    if (!node) return;
    debug_sendToPort(enabled, file, func, line, "------------------------------------------------", NULL);
    debug_sendToPort(enabled, file, func, line, NULL, "{tag: %llX}", (unsigned long long)node->tag);
    debug_sendToPort(enabled, file, func, line, NULL, "{length: %04X}", (unsigned int)node->length);
    if (enabled) debug_log_hex(LOG_LVL_DBG, LOG_MOD_TLV, file, func, line, "value", node->value, (size_t)node->length);
    debug_sendToPort(enabled, file, func, line, NULL, "{numberOfChild: %04X}", node->numberOfChild);
    for (i = 0; i < node->numberOfChild; i++) {
        debug_sendToPort(enabled, file, func, line, "[", NULL);
        ber_tlv_debug_node(enabled, file, func, line, node->child[i]);
        debug_sendToPort(enabled, file, func, line, "]", NULL);
    }
    debug_sendToPort(enabled, file, func, line, "------------------------------------------------", NULL);
}

void ber_tlv_debug_array(bool enabled, const char *file, const char *func, long line, const ber_tlv_t *arr, int32_t count) {
    if (arr && count > 0) {
        int32_t i;
        for (i = 0; i < count; i++) {
            ber_tlv_debug_node(enabled, file, func, line, &arr[i]);
        }
    }
}
