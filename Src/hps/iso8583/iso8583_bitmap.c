#include "iso8583_internal.h"
#include "hps/container/hps_bitmap.h"
#include "hps/encoding/hps_hex.h"
#include "hps/memory/hps_memory.h"

bool iso8583_data_field_number(uint16_t field) {
    return field >= 2u && field <= ISO8583_MAX_FIELD_NUM && field != 65u;
}

static bool bitmap_has_data(const uint8_t bytes[8], uint8_t first_mask) {
    size_t i;
    if ((bytes[0] & first_mask) != 0u) return true;
    for (i = 1u; i < 8u; ++i) {
        if (bytes[i] != 0u) return true;
    }
    return false;
}

void iso8583_bitmap_set(iso8583_bitmap_t *bm, uint16_t field, bool val) {
    uint8_t *target = field <= 64u ? bm->primary : field <= 128u ? bm->secondary : bm->tertiary;
    bool tertiary;
    bool secondary;

    (void)hps_bitmap_write(target, 8u, (size_t)(field - 1u) % 64u + 1u, val);
    tertiary = bitmap_has_data(bm->tertiary, 0xFFu);
    secondary = tertiary || bitmap_has_data(bm->secondary, 0x7Fu);
    (void)hps_bitmap_write(bm->secondary, 8u, 1u, tertiary);
    (void)hps_bitmap_write(bm->primary, 8u, 1u, secondary);
    bm->count = tertiary ? 3u : secondary ? 2u : 1u;
}

bool iso8583_bitmap_test(const iso8583_bitmap_t *bm, uint16_t field) {
    const uint8_t *target;

    if (!iso8583_data_field_number(field)) return false;
    target = field <= 64u ? bm->primary : field <= 128u ? bm->secondary : bm->tertiary;
    return hps_bitmap_test(target, 8u, (size_t)(field - 1u) % 64u + 1u);
}

bool iso8583_bitmap_pack(const iso8583_bitmap_t *bitmap, iso8583_format_t encoding,
                         uint8_t *out_buf, size_t out_cap, size_t *written) {
    size_t pos = 0u;
    const size_t bm_bytes = (size_t)bitmap->count * 8u;
    uint8_t bitmap_bytes[24];
    if (bm_bytes != 8u && bm_bytes != 16u && bm_bytes != 24u) return false;
    hps_memcpy(bitmap_bytes, bitmap->primary, sizeof(bitmap->primary));
    if (bm_bytes >= 16u)
        hps_memcpy(bitmap_bytes + 8u, bitmap->secondary, sizeof(bitmap->secondary));
    if (bm_bytes == 24u)
        hps_memcpy(bitmap_bytes + 16u, bitmap->tertiary, sizeof(bitmap->tertiary));
    switch (encoding) {
    case ISO_FMT_BINARY:
        if (pos + bm_bytes > out_cap) return false;
        hps_memcpy(&out_buf[pos], bitmap_bytes, bm_bytes);
        pos += bm_bytes;
        break;
    default: {
        char hex_tmp[49];
        const size_t hlen = bm_bytes * 2u;
        if (pos + hlen > out_cap ||
            hps_hex_encode(bitmap_bytes, bm_bytes, hex_tmp, sizeof(hex_tmp)) != HPS_OK) return false;
        hps_memcpy(&out_buf[pos], hex_tmp, hlen);
        pos += hlen;
        break;
    }
    }
    *written = pos;
    return true;
}

bool iso8583_bitmap_unpack(iso8583_bitmap_t *bitmap, iso8583_format_t encoding,
                           const uint8_t *in_buf, size_t in_len, size_t *consumed) {
    size_t pos = 0u;
    size_t i;
    uint8_t *segments[3];
    const size_t bitmap_width = encoding == ISO_FMT_BINARY ? 8u : 16u;

    segments[0] = bitmap->primary;
    segments[1] = bitmap->secondary;
    segments[2] = bitmap->tertiary;
    for (i = 0u; i < 3u; ++i) {
        uint8_t *segment = segments[i];
        if (bitmap_width > in_len - pos) return false;
        if (encoding == ISO_FMT_BINARY) {
            hps_memcpy(segment, in_buf + pos, 8u);
        } else if (hps_hex_decode((const char *)in_buf + pos, bitmap_width, segment, 8u) != HPS_OK) {
            return false;
        }
        pos += bitmap_width;
        bitmap->count = (uint8_t)(i + 1u);
        if ((segment[0] & 0x80u) == 0u) break;
    }
    *consumed = pos;
    return true;
}
