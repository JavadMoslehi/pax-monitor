#include "hps/container/hps_fixed_vec.h"
#include "hps/iso8583/iso8583_wire.h"
#include "hps/iso8583/iso8583_engine.h"
#include "iso8583_internal.h"
#include "hps/memory/hps_memory.h"

bool iso8583_wire_pack(iso8583_dto_t *HPS_RESTRICT msg,
                       const iso8583_field_def_t defs[], size_t def_count,
                       bool include_2byte_len,
                       const uint8_t *tpdu5,
                       iso_mac_fn_t mac_fn, void *mac_ctx,
                       uint8_t *HPS_RESTRICT out_buf, size_t out_cap, size_t *HPS_RESTRICT out_len) {
    size_t iso_start = include_2byte_len ? 2u : 0u;
    uint16_t mac_field = 0u;
    size_t iso_len = 0u;
    size_t payload_len;

    if (!msg || !defs || !out_buf || !out_len) return false;

    if (iso_start > out_cap) return false;
    if (tpdu5) {
        if (iso_start + 5u > out_cap) return false;
        hps_memcpy(&out_buf[iso_start], tpdu5, 5u);
        iso_start += 5u;
    }

    if (mac_fn) {
        const hps_vec_storage(zero8, uint8_t, 8) = { 0 };
        const iso8583_field_def_t *def;
        mac_field = (uint16_t)(msg->bitmap.count * 64u);
        def = iso8583_find_field_def(defs, def_count, mac_field);
        if (!def || !def->length.fixed_width || def->codec.encoding != ISO_FMT_BINARY ||
            def->max_len != sizeof(zero8)) return false;
        if (!iso8583_put_bytes(msg, mac_field, zero8, sizeof(zero8))) return false;
    }

    if (!iso8583_pack(msg, defs, def_count, &out_buf[iso_start], out_cap - iso_start, &iso_len)) {
        return false;
    }

    if (mac_fn && iso_len >= 8u) {
        hps_vec_storage(mac, uint8_t, 8) = { 0 };
        if (!mac_fn(&out_buf[iso_start], iso_len - 8u, mac, mac_ctx)) return false;
        hps_memcpy(&out_buf[iso_start + iso_len - 8u], mac, 8u);
        iso8583_put_bytes(msg, mac_field, mac, 8);
    }

    payload_len = (tpdu5 ? 5u : 0u) + iso_len;
    if (include_2byte_len) {
        if (payload_len > 0xFFFFu) return false;
        out_buf[0] = (uint8_t)((payload_len >> 8) & 0xFFu);
        out_buf[1] = (uint8_t)(payload_len & 0xFFu);
        *out_len = payload_len + 2u;
    } else {
        *out_len = payload_len;
    }
    return true;
}

bool iso8583_wire_unpack(iso8583_dto_t *HPS_RESTRICT msg,
                         const iso8583_field_def_t defs[], size_t def_count,
                         bool has_2byte_len,
                         bool has_5byte_tpdu,
                         uint8_t out_tpdu5[5],
                         const uint8_t *HPS_RESTRICT in_buf, size_t in_len) {
    size_t pos = 0u;
    size_t end_len = in_len;

    if (!msg || !defs || !in_buf) return false;
    if (has_2byte_len) {
        uint16_t declared;
        if (in_len < 2u) return false;
        declared = (uint16_t)(((uint16_t)in_buf[0] << 8) | in_buf[1]);
        if ((size_t)declared + 2u > in_len) return false;
        pos = 2u;
        end_len = (size_t)declared + 2u;
    }

    if (has_5byte_tpdu) {
        if (pos + 5u > end_len) return false;
        if (out_tpdu5) hps_memcpy(out_tpdu5, &in_buf[pos], 5u);
        pos += 5u;
    }

    return iso8583_unpack(msg, defs, def_count, &in_buf[pos], end_len - pos);
}
