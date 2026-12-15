#include "hps/container/hps_fixed_vec.h"
#include "hps/iso8583/iso8583_engine.h"
#include "iso8583_internal.h"
#include "hps/memory/hps_memory.h"
#include "hps/encoding/hps_hex.h"

size_t iso_bin_to_hex(const uint8_t *HPS_RESTRICT bin, size_t bin_len,
                      char *HPS_RESTRICT hex_out, size_t hex_cap) {
    if (!bin || hps_hex_encode(bin, bin_len, hex_out, hex_cap) != HPS_OK) return 0u;
    return bin_len * 2u;
}

size_t iso_hex_to_bin(const char *HPS_RESTRICT hex, size_t hex_len,
                      uint8_t *HPS_RESTRICT bin_out, size_t bin_cap) {
    if (hps_hex_decode(hex, hex_len, bin_out, bin_cap) != HPS_OK) return 0u;
    return hex_len / 2u;
}

static bool pack_message(const iso8583_dto_t *HPS_RESTRICT msg,
                         const iso8583_field_def_t defs[], size_t def_count,
                         iso_mti_encoding_t mti_encoding, iso8583_format_t bitmap_encoding,
                         uint8_t *HPS_RESTRICT out_buf, size_t out_cap,
                         size_t *HPS_RESTRICT out_len) {
    size_t pos = 0u;
    hps_vec_storage(digits, unsigned int, 4);
    size_t i;
    size_t bitmap_written;
    uint16_t fnum;

    if (!msg || (!defs && def_count != 0u) || !out_buf || !out_len) return false;
    for (i = 0u; i < 4u; ++i) {
        if (msg->mti.digits[i] < '0' || msg->mti.digits[i] > '9') return false;
        digits[i] = (unsigned int)(msg->mti.digits[i] - '0');
    }

    switch (mti_encoding) {
    case ISO_MTI_ASCII:
        if (out_cap < 4u) return false;
        hps_memcpy(out_buf, msg->mti.digits, 4u);
        pos = 4u;
        break;
    case ISO_MTI_BCD:
        if (out_cap < 2u) return false;
        out_buf[pos++] = (uint8_t)((digits[0] << 4) | digits[1]);
        out_buf[pos++] = (uint8_t)((digits[2] << 4) | digits[3]);
        break;
    case ISO_MTI_UINT16_BE: {
        const unsigned int value = 1000u * digits[0] + 100u * digits[1] + 10u * digits[2] + digits[3];
        if (out_cap < 2u) return false;
        out_buf[pos++] = (uint8_t)(value >> 8);
        out_buf[pos++] = (uint8_t)value;
        break;
    }
    default:
        return false;
    }

    if (!iso8583_bitmap_pack(&msg->bitmap, bitmap_encoding, out_buf + pos, out_cap - pos, &bitmap_written))
        return false;
    pos += bitmap_written;

    for (fnum = 2u; fnum <= ISO8583_MAX_FIELD_NUM; ++fnum) {
        const iso8583_field_t *fld;
        const iso8583_field_def_t *def;

        if (!iso8583_bitmap_test(&msg->bitmap, fnum)) continue;
        fld = iso8583_dto_find(msg, fnum);
        if (!fld) return false;

        def = iso8583_find_field_def(defs, def_count, fnum);
        if (!def) return false;

        if (!iso8583_pack_field(def, fld, out_buf, out_cap, &pos)) return false;
    }

    for (i = 0u; i < def_count; ++i) {
        if (defs[i].required && !iso8583_bitmap_test(&msg->bitmap, defs[i].number)) return false;
    }
    *out_len = pos;
    return true;
}

static bool unpack_message(iso8583_dto_t *HPS_RESTRICT msg,
                           const iso8583_field_def_t defs[], size_t def_count,
                           iso_mti_encoding_t mti_encoding, iso8583_format_t bitmap_encoding,
                           const uint8_t *HPS_RESTRICT in_buf, size_t in_len, bool exact) {
    size_t pos = 0u;
    size_t i;
    size_t bitmap_used;
    uint16_t fnum;

    if (!msg || (!defs && def_count != 0u) || !in_buf) return false;
    iso8583_clear(msg);

    switch (mti_encoding) {
    case ISO_MTI_ASCII:
        if (in_len < 4u) return false;
        for (i = 0u; i < 4u; ++i) {
            if (in_buf[i] < '0' || in_buf[i] > '9') return false;
            msg->mti.digits[i] = in_buf[i];
        }
        pos = 4u;
        break;
    case ISO_MTI_BCD:
        if (in_len < 2u) return false;
        for (i = 0u; i < 4u; ++i) {
            const unsigned int shift = i % 2u == 0u ? 4u : 0u;
            const uint8_t digit = (uint8_t)((in_buf[i / 2u] >> shift) & 0x0Fu);
            if (digit > 9u) return false;
            msg->mti.digits[i] = (uint8_t)('0' + digit);
        }
        pos = 2u;
        break;
    case ISO_MTI_UINT16_BE: {
        unsigned int value;
        if (in_len < 2u) return false;
        value = ((unsigned int)in_buf[0] << 8) | in_buf[1];
        if (value > 9999u) return false;
        for (i = 4u; i > 0u; --i) {
            msg->mti.digits[i - 1u] = (uint8_t)('0' + value % 10u);
            value /= 10u;
        }
        pos = 2u;
        break;
    }
    default:
        return false;
    }

    if (!iso8583_bitmap_unpack(&msg->bitmap, bitmap_encoding, in_buf + pos, in_len - pos, &bitmap_used))
        return false;
    pos += bitmap_used;

    for (fnum = 2u; fnum <= ISO8583_MAX_FIELD_NUM; ++fnum) {
        const iso8583_field_def_t *def;
        size_t used = 0u;

        if (!iso8583_bitmap_test(&msg->bitmap, fnum)) continue;
        def = iso8583_find_field_def(defs, def_count, fnum);
        if (!def) return false;
        if (!iso8583_unpack_field(msg, def, &in_buf[pos], in_len - pos, &used, !exact)) return false;
        pos += used;
    }

    for (i = 0u; i < def_count; ++i) {
        if (defs[i].required && !iso8583_bitmap_test(&msg->bitmap, defs[i].number)) return false;
    }
    return !exact || pos == in_len;
}

bool iso8583_pack(const iso8583_dto_t *HPS_RESTRICT msg,
                  const iso8583_field_def_t defs[], size_t def_count,
                  uint8_t *HPS_RESTRICT out_buf, size_t out_cap, size_t *HPS_RESTRICT out_len) {
    iso8583_profile_t profile;

    if (!msg) return false;
    profile.fields = defs;
    profile.field_count = def_count;
    profile.mti_encoding = msg->mti.format == ISO_FMT_ASCII ? ISO_MTI_ASCII : ISO_MTI_BCD;
    profile.bitmap_encoding = msg->bitmap.format;
    if (!iso8583_profile_valid(&profile)) return false;
    return pack_message(msg, defs, def_count, msg->mti.format == ISO_FMT_ASCII ? ISO_MTI_ASCII : ISO_MTI_BCD,
                        msg->bitmap.format, out_buf, out_cap, out_len);
}

bool iso8583_unpack(iso8583_dto_t *HPS_RESTRICT msg,
                    const iso8583_field_def_t defs[], size_t def_count,
                    const uint8_t *HPS_RESTRICT in_buf, size_t in_len) {
    iso8583_profile_t profile;

    if (!msg) return false;
    profile.fields = defs;
    profile.field_count = def_count;
    profile.mti_encoding = msg->mti.format == ISO_FMT_ASCII ? ISO_MTI_ASCII : ISO_MTI_BCD;
    profile.bitmap_encoding = msg->bitmap.format;
    if (!iso8583_profile_valid(&profile)) return false;
    return unpack_message(msg, defs, def_count, msg->mti.format == ISO_FMT_ASCII ? ISO_MTI_ASCII : ISO_MTI_BCD,
                          msg->bitmap.format, in_buf, in_len, false);
}

hps_status_t iso8583_message_pack(hps_byte_buffer_t *output, const iso8583_dto_t *input,
                                  const iso8583_profile_t *profile) {
    size_t written = 0u;

    if (!output || !input || !profile) return HPS_ERR_NULL_ARG;
    if (!iso8583_profile_valid(profile)) return HPS_ERR_INVALID_ARG;
    if (output->length > output->capacity || (!output->data && output->capacity != 0u) ||
        input->count > ISO8583_MAX_ACTIVE_DE) return HPS_ERR_CORRUPT_STATE;
    if (output->length == output->capacity) return HPS_ERR_OVERFLOW;

    if (!pack_message(input, profile->fields, profile->field_count, profile->mti_encoding,
                      profile->bitmap_encoding, output->data + output->length,
                      output->capacity - output->length, &written))
        return HPS_ERR_INVALID_STATE;
    output->length += written;
    return HPS_OK;
}

hps_status_t iso8583_message_unpack(iso8583_dto_t *output, hps_bytes_view input,
                                    const iso8583_profile_t *profile) {
    if (!output || !profile || (!input.data && input.length != 0u)) return HPS_ERR_NULL_ARG;
    if (!iso8583_profile_valid(profile)) return HPS_ERR_INVALID_ARG;

    iso8583_init(output);
    if (!unpack_message(output, profile->fields, profile->field_count, profile->mti_encoding,
                        profile->bitmap_encoding, input.data, input.length, true)) {
        iso8583_init(output);
        return HPS_ERR_INVALID_ARG;
    }
    return HPS_OK;
}
