#include "hps/iso8583/iso8583_engine.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"

static iso_u8_t *alloc_internal(iso8583_t *msg, iso_u16_t size) {
    if (!msg || size == 0) return NULL;
    if ((iso_u32_t)msg->storage_used + (iso_u32_t)size > ISO8583_STORAGE_MAX) {
        return NULL;
    }
    iso_u8_t *ptr = &msg->storage[msg->storage_used];
    msg->storage_used = (iso_u16_t)(msg->storage_used + size);
    return ptr;
}

static int hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

size_t iso_bin_to_hex(const iso_u8_t *HPS_RESTRICT bin, size_t bin_len,
                      char *HPS_RESTRICT hex_out, size_t hex_cap) {
    static const char lut[] = "0123456789ABCDEF";
    if (!bin || !hex_out || hex_cap < (bin_len * 2u + 1u)) return 0u;
    for (size_t i = 0u; i < bin_len; ++i) {
        hex_out[i * 2u]      = lut[(bin[i] >> 4) & 0x0Fu];
        hex_out[i * 2u + 1u] = lut[bin[i] & 0x0Fu];
    }
    hex_out[bin_len * 2u] = '\0';
    return bin_len * 2u;
}

size_t iso_hex_to_bin(const char *HPS_RESTRICT hex, size_t hex_len,
                      iso_u8_t *HPS_RESTRICT bin_out, size_t bin_cap) {
    if (!hex || !bin_out || (hex_len % 2u) != 0u || bin_cap < (hex_len / 2u)) return 0u;
    size_t out_idx = 0u;
    for (size_t i = 0u; i < hex_len; i += 2u) {
        const int hi = hex_nibble(hex[i]);
        const int lo = hex_nibble(hex[i + 1u]);
        if (hi < 0 || lo < 0) return 0u;
        bin_out[out_idx++] = (iso_u8_t)((hi << 4) | lo);
    }
    return out_idx;
}

static const iso_field_def_t *find_def(const iso_field_def_t defs[], size_t count, iso_u16_t field) {
    for (size_t i = 0u; i < count; ++i) {
        if (defs[i].number == field) return &defs[i];
    }
    return NULL;
}

static void bm_set_bit(iso_bitmap_t *bm, iso_u16_t field, bool val) {
    if (!bm || field < 1 || field > 128) return;
    const iso_u16_t bit_idx = (iso_u16_t)(field - 1);
    iso_u8_t *target = (field <= 64) ? bm->primary : bm->secondary;
    const iso_u8_t byte_i = (iso_u8_t)((bit_idx % 64) / 8);
    const iso_u8_t mask   = (iso_u8_t)(0x80u >> ((bit_idx % 64) % 8));

    if (val) target[byte_i] |= mask;
    else     target[byte_i] &= (iso_u8_t)~mask;

    bool sec_used = false;
    for (int i = 0; i < 8; ++i) {
        iso_u8_t b = bm->secondary[i];
        if (i == 0) b &= 0x7Fu;
        if (b != 0) {
            sec_used = true;
            break;
        }
    }
    if (sec_used) {
        bm->primary[0] |= 0x80u;
        bm->count = 2;
    } else {
        bm->primary[0] &= 0x7Fu;
        bm->count = 1;
    }
}

static bool bm_test_bit(const iso_bitmap_t *bm, iso_u16_t field) {
    if (!bm || field < 1 || field > 128) return false;
    const iso_u16_t bit_idx = (iso_u16_t)(field - 1);
    const iso_u8_t *target = (field <= 64) ? bm->primary : bm->secondary;
    const iso_u8_t byte_i = (iso_u8_t)((bit_idx % 64) / 8);
    const iso_u8_t mask   = (iso_u8_t)(0x80u >> ((bit_idx % 64) % 8));
    return (target[byte_i] & mask) != 0;
}

void iso8583_init(iso8583_t *msg) {
    if (!msg) return;
    hps_memset(msg, 0, sizeof(*msg));
    msg->mti.format    = ISO_FMT_BCD;
    msg->bitmap.format = ISO_FMT_BINARY;
    msg->bitmap.count  = 1;
}

void iso8583_clear(iso8583_t *msg) {
    if (!msg) return;
    const iso_fmt_t mfmt = msg->mti.format;
    const iso_fmt_t bfmt = msg->bitmap.format;
    iso8583_init(msg);
    msg->mti.format    = mfmt;
    msg->bitmap.format = bfmt;
}

bool iso8583_set_mti(iso8583_t *msg, iso_fmt_t fmt, const char mti_str[4]) {
    if (!msg || !mti_str) return false;
    for (int i = 0; i < 4; ++i) {
        if (mti_str[i] < '0' || mti_str[i] > '9') return false;
        msg->mti.digits[i] = (iso_u8_t)mti_str[i];
    }
    msg->mti.format = fmt;
    return true;
}

bool iso8583_get_mti(const iso8583_t *msg, char out_mti[5]) {
    if (!msg || !out_mti) return false;
    hps_memcpy(out_mti, msg->mti.digits, 4);
    out_mti[4] = '\0';
    return true;
}

void iso8583_set_bitmap_format(iso8583_t *msg, iso_fmt_t fmt) {
    if (msg) msg->bitmap.format = fmt;
}

bool iso8583_put_bytes(iso8583_t *msg, iso_u16_t field, const iso_u8_t *data, iso_u16_t len) {
    if (!msg || field < 2 || field > ISO8583_MAX_FIELD_NUM) return false;
    if (len > 0 && !data) return false;

    iso_u8_t *copy = NULL;
    if (len > 0) {
        copy = alloc_internal(msg, (iso_u16_t)(len + 1));
        if (!copy) return false;
        hps_memcpy(copy, data, len);
        copy[len] = '\0';
    }

    iso_field_t *slot = NULL;
    for (iso_u16_t i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) {
            slot = &msg->fields[i];
            break;
        }
    }
    if (!slot) {
        if (msg->count >= ISO8583_MAX_ACTIVE_DE) return false;
        slot = &msg->fields[msg->count++];
        slot->number = field;
    }

    slot->data   = copy;
    slot->length = len;
    slot->owned  = (len > 0);
    bm_set_bit(&msg->bitmap, field, true);
    return true;
}

bool iso8583_put_str(iso8583_t *msg, iso_u16_t field, const char *str) {
    if (!str) return false;
    const size_t slen = hps_cstr_length(str);
    if (slen > 0xFFFFu) return false;
    return iso8583_put_bytes(msg, field, (const iso_u8_t *)str, (iso_u16_t)slen);
}

bool iso8583_put_empty(iso8583_t *msg, iso_u16_t field) {
    return iso8583_put_bytes(msg, field, NULL, 0);
}

bool iso8583_remove_field(iso8583_t *msg, iso_u16_t field) {
    if (!msg || field < 2 || field > ISO8583_MAX_FIELD_NUM) return false;
    bm_set_bit(&msg->bitmap, field, false);
    for (iso_u16_t i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) {
            if (i + 1 < msg->count) {
                hps_memmove(&msg->fields[i], &msg->fields[i + 1],
                        (size_t)(msg->count - i - 1) * sizeof(iso_field_t));
            }
            msg->count--;
            return true;
        }
    }
    return true;
}

bool iso8583_has_field(const iso8583_t *msg, iso_u16_t field) {
    if (!msg) return false;
    for (iso_u16_t i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) return true;
    }
    return false;
}

iso_u16_t iso8583_get_bytes(const iso8583_t *HPS_RESTRICT msg, iso_u16_t field,
                            iso_u8_t *HPS_RESTRICT out_buf, size_t out_cap) {
    if (!msg || !out_buf || out_cap == 0) return 0;
    for (iso_u16_t i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) {
            iso_u16_t n = msg->fields[i].length;
            if (n > out_cap) n = (iso_u16_t)out_cap;
            if (n > 0 && msg->fields[i].data) {
                hps_memcpy(out_buf, msg->fields[i].data, n);
            }
            return n;
        }
    }
    return 0;
}

iso_u16_t iso8583_get_str(const iso8583_t *HPS_RESTRICT msg, iso_u16_t field,
                          char *HPS_RESTRICT out_str, size_t out_cap) {
    if (!msg || !out_str || out_cap == 0) return 0;
    out_str[0] = '\0';
    for (iso_u16_t i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) {
            iso_u16_t n = msg->fields[i].length;
            if (n >= out_cap) n = (iso_u16_t)(out_cap - 1);
            if (n > 0 && msg->fields[i].data) {
                hps_memcpy(out_str, msg->fields[i].data, n);
            }
            out_str[n] = '\0';
            return n;
        }
    }
    return 0;
}

static iso_u8_t char_to_nibble(iso_u8_t c) {
    if (c >= '0' && c <= '9') return (iso_u8_t)(c - '0');
    if (c >= 'A' && c <= 'F') return (iso_u8_t)(c - 'A' + 10);
    if (c >= 'a' && c <= 'f') return (iso_u8_t)(c - 'a' + 10);
    if (c == '=') return 0x0Du;
    return 0xFFu;
}

static char nibble_to_char(iso_u8_t nib, bool track2_mode) {
    nib &= 0x0Fu;
    if (nib <= 9) return (char)('0' + nib);
    if (track2_mode && nib == 0x0Du) return '=';
    return (char)('A' + (nib - 10));
}

static bool pack_len_hdr(iso_u16_t len, iso_len_type_t lt, iso_fmt_t fmt,
                         iso_u8_t *HPS_RESTRICT out, size_t cap, size_t *HPS_RESTRICT pos) {
    if (lt == ISO_LEN_FIXED) return true;

    if (fmt == ISO_FMT_ASCII) {
        if (lt == ISO_LEN_LLVAR) {
            if (*pos + 2 > cap || len > 99) return false;
            out[(*pos)++] = (iso_u8_t)('0' + (len / 10));
            out[(*pos)++] = (iso_u8_t)('0' + (len % 10));
            return true;
        }
        if (lt == ISO_LEN_LLLVAR) {
            if (*pos + 3 > cap || len > 999) return false;
            out[(*pos)++] = (iso_u8_t)('0' + (len / 100));
            out[(*pos)++] = (iso_u8_t)('0' + ((len / 10) % 10));
            out[(*pos)++] = (iso_u8_t)('0' + (len % 10));
            return true;
        }
    } else if (fmt == ISO_FMT_BCD) {
        if (lt == ISO_LEN_LLVAR) {
            if (*pos + 1 > cap || len > 99) return false;
            out[(*pos)++] = (iso_u8_t)(((len / 10) << 4) | (len % 10));
            return true;
        }
        if (lt == ISO_LEN_LLLVAR) {
            if (*pos + 2 > cap || len > 999) return false;
            out[(*pos)++] = (iso_u8_t)(len / 100);
            out[(*pos)++] = (iso_u8_t)((((len / 10) % 10) << 4) | (len % 10));
            return true;
        }
    } else {
        if (*pos + 2 > cap) return false;
        out[(*pos)++] = (iso_u8_t)((len >> 8) & 0xFFu);
        out[(*pos)++] = (iso_u8_t)(len & 0xFFu);
        return true;
    }
    return false;
}

static bool pack_single_field(const iso_field_def_t *HPS_RESTRICT def, const iso_field_t *HPS_RESTRICT fld,
                              iso_u8_t *HPS_RESTRICT out, size_t cap, size_t *HPS_RESTRICT pos) {
    const iso_u16_t raw_len = fld->length;
    iso_u16_t wire_len = raw_len;

    if (def->len_type == ISO_LEN_FIXED) {
        wire_len = def->max_len;
        if (raw_len > wire_len) return false;
    } else if (raw_len > def->max_len) {
        return false;
    }

    if (!pack_len_hdr(wire_len, def->len_type, def->len_fmt, out, cap, pos)) {
        return false;
    }

    if (wire_len == 0) return true;

    if (def->val_fmt == ISO_FMT_BCD) {
        const iso_u16_t nibbles = wire_len;
        const iso_u16_t bytes = (iso_u16_t)((nibbles + 1) / 2);
        iso_u16_t pad_left = 0;
        iso_u8_t pad_nib = 0x00u;

        if (*pos + bytes > cap) return false;

        if (def->len_type == ISO_LEN_FIXED && raw_len < nibbles) {
            pad_left = (iso_u16_t)(nibbles - raw_len);
            if ((nibbles % 2) != 0 && def->pad_mode == ISO_PAD_LEFT_ZERO) {
                pad_left++;
            }
        } else if ((nibbles % 2) != 0) {
            switch (def->pad_mode) {
            case ISO_PAD_LEFT_ZERO: pad_left = 1;      break;
            case ISO_PAD_RIGHT_F:   pad_nib  = 0x0Fu;  break;
            default:                pad_nib  = 0x00u;  break;
            }
        }

        hps_memset(&out[*pos], 0, bytes);
        for (iso_u16_t ni = 0; ni < (iso_u16_t)(bytes * 2); ++ni) {
            iso_u8_t nib;
            if (ni < pad_left) {
                nib = 0x00u;
            } else if ((ni - pad_left) < raw_len) {
                nib = char_to_nibble(fld->data[ni - pad_left]);
                if (nib == 0xFFu) return false;
            } else {
                nib = pad_nib;
            }

            if ((ni % 2) == 0) {
                out[*pos + (ni / 2)] |= (iso_u8_t)(nib << 4);
            } else {
                out[*pos + (ni / 2)] |= nib;
            }
        }
        *pos += bytes;
        return true;
    }

    if (*pos + wire_len > cap) return false;
    if (raw_len > 0 && fld->data) {
        hps_memcpy(&out[*pos], fld->data, raw_len);
    }
    if (raw_len < wire_len) {
        const iso_u8_t pad_byte = (def->pad_mode == ISO_PAD_RIGHT_SPACE) ? (iso_u8_t)' ' : 0x00u;
        hps_memset(&out[*pos + raw_len], pad_byte, wire_len - raw_len);
    }
    *pos += wire_len;
    return true;
}

bool iso8583_pack(const iso8583_t *HPS_RESTRICT msg,
                  const iso_field_def_t defs[], size_t def_count,
                  iso_u8_t *HPS_RESTRICT out_buf, size_t out_cap, size_t *HPS_RESTRICT out_len) {
    if (!msg || !defs || !out_buf || !out_len) return false;

    size_t pos = 0u;
    switch (msg->mti.format) {
    case ISO_FMT_ASCII:
        if (pos + 4u > out_cap) return false;
        hps_memcpy(&out_buf[pos], msg->mti.digits, 4u);
        pos += 4u;
        break;
    default:
        if (pos + 2u > out_cap) return false;
        out_buf[pos++] = (iso_u8_t)(((msg->mti.digits[0] - '0') << 4) | (msg->mti.digits[1] - '0'));
        out_buf[pos++] = (iso_u8_t)(((msg->mti.digits[2] - '0') << 4) | (msg->mti.digits[3] - '0'));
        break;
    }

    const size_t bm_bytes = (size_t)msg->bitmap.count * 8u;
    switch (msg->bitmap.format) {
    case ISO_FMT_BINARY:
        if (pos + bm_bytes > out_cap) return false;
        hps_memcpy(&out_buf[pos], msg->bitmap.primary, bm_bytes);
        pos += bm_bytes;
        break;
    default: {
        char hex_tmp[33] = { 0 };
        const size_t hlen = iso_bin_to_hex(msg->bitmap.primary, bm_bytes, hex_tmp, sizeof(hex_tmp));
        if (hlen == 0u || pos + hlen > out_cap) return false;
        hps_memcpy(&out_buf[pos], hex_tmp, hlen);
        pos += hlen;
        break;
    }
    }

    for (iso_u16_t fnum = 2; fnum <= ISO8583_MAX_FIELD_NUM; ++fnum) {
        if (!bm_test_bit(&msg->bitmap, fnum)) continue;

        const iso_field_t *fld = NULL;
        for (iso_u16_t i = 0; i < msg->count; ++i) {
            if (msg->fields[i].number == fnum) {
                fld = &msg->fields[i];
                break;
            }
        }
        if (!fld) return false;

        const iso_field_def_t *def = find_def(defs, def_count, fnum);
        if (!def) return false;

        if (!pack_single_field(def, fld, out_buf, out_cap, &pos)) return false;
    }

    *out_len = pos;
    return true;
}

static bool unpack_len_hdr(iso_u16_t *HPS_RESTRICT out_len, iso_len_type_t lt, iso_fmt_t fmt,
                           const iso_u8_t *HPS_RESTRICT in, size_t avail, size_t *HPS_RESTRICT used) {
    *used = 0u;
    if (lt == ISO_LEN_FIXED) return true;

    if (fmt == ISO_FMT_ASCII) {
        if (lt == ISO_LEN_LLVAR) {
            if (avail < 2u) return false;
            if (in[0] < '0' || in[0] > '9' || in[1] < '0' || in[1] > '9') return false;
            *out_len = (iso_u16_t)((in[0] - '0') * 10 + (in[1] - '0'));
            *used = 2u;
            return true;
        }
        if (lt == ISO_LEN_LLLVAR) {
            if (avail < 3u) return false;
            if (in[0] < '0' || in[0] > '9' || in[1] < '0' || in[1] > '9' || in[2] < '0' || in[2] > '9') return false;
            *out_len = (iso_u16_t)((in[0] - '0') * 100 + (in[1] - '0') * 10 + (in[2] - '0'));
            *used = 3u;
            return true;
        }
    } else if (fmt == ISO_FMT_BCD) {
        if (lt == ISO_LEN_LLVAR) {
            if (avail < 1u) return false;
            const iso_u8_t hi = (iso_u8_t)((in[0] >> 4) & 0x0Fu);
            const iso_u8_t lo = (iso_u8_t)(in[0] & 0x0Fu);
            if (hi > 9 || lo > 9) return false;
            *out_len = (iso_u16_t)(hi * 10 + lo);
            *used = 1u;
            return true;
        }
        if (lt == ISO_LEN_LLLVAR) {
            if (avail < 2u) return false;
            const iso_u8_t b0 = (iso_u8_t)(in[0] & 0x0Fu);
            const iso_u8_t h1 = (iso_u8_t)((in[1] >> 4) & 0x0Fu);
            const iso_u8_t l1 = (iso_u8_t)(in[1] & 0x0Fu);
            if (b0 > 9 || h1 > 9 || l1 > 9) return false;
            *out_len = (iso_u16_t)(b0 * 100 + h1 * 10 + l1);
            *used = 2u;
            return true;
        }
    } else {
        if (avail < 2u) return false;
        *out_len = (iso_u16_t)(((iso_u16_t)in[0] << 8) | in[1]);
        *used = 2u;
        return true;
    }
    return false;
}

static bool unpack_single_field(iso8583_t *HPS_RESTRICT msg, const iso_field_def_t *HPS_RESTRICT def,
                                const iso_u8_t *HPS_RESTRICT in, size_t avail, size_t *HPS_RESTRICT consumed) {
    iso_u16_t flen = def->max_len;
    size_t lused = 0u;

    if (!unpack_len_hdr(&flen, def->len_type, def->len_fmt, in, avail, &lused)) return false;
    if (flen > def->max_len) return false;

    if (flen == 0) {
        *consumed = lused;
        return iso8583_put_empty(msg, def->number);
    }

    if (def->val_fmt == ISO_FMT_BCD) {
        const iso_u16_t bytes = (iso_u16_t)((flen + 1) / 2);
        if (lused + bytes > avail) return false;

        const iso_u16_t skip_nib = ((flen % 2) != 0 && def->pad_mode == ISO_PAD_LEFT_ZERO) ? 1 : 0;
        const bool is_track2 = (def->number == 35);

        iso_u8_t *digits = alloc_internal(msg, (iso_u16_t)(flen + 1));
        if (!digits) return false;

        for (iso_u16_t di = 0; di < flen; ++di) {
            const iso_u16_t ni = (iso_u16_t)(di + skip_nib);
            const iso_u8_t b = in[lused + (ni / 2)];
            const iso_u8_t nib = ((ni % 2) == 0) ? ((b >> 4) & 0x0Fu) : (b & 0x0Fu);
            digits[di] = (iso_u8_t)nibble_to_char(nib, is_track2);
        }
        digits[flen] = '\0';

        *consumed = lused + bytes;
        return iso8583_put_bytes(msg, def->number, digits, flen);
    }

    if (lused + flen > avail) return false;
    *consumed = lused + flen;
    return iso8583_put_bytes(msg, def->number, in + lused, flen);
}

bool iso8583_unpack(iso8583_t *HPS_RESTRICT msg,
                    const iso_field_def_t defs[], size_t def_count,
                    const iso_u8_t *HPS_RESTRICT in_buf, size_t in_len) {
    if (!msg || !defs || !in_buf) return false;
    iso8583_clear(msg);

    size_t pos = 0u;
    switch (msg->mti.format) {
    case ISO_FMT_ASCII:
        if (in_len < 4u) return false;
        hps_memcpy(msg->mti.digits, in_buf, 4u);
        pos = 4u;
        break;
    default:
        if (in_len < 2u) return false;
        msg->mti.digits[0] = (iso_u8_t)('0' + ((in_buf[0] >> 4) & 0x0Fu));
        msg->mti.digits[1] = (iso_u8_t)('0' + (in_buf[0] & 0x0Fu));
        msg->mti.digits[2] = (iso_u8_t)('0' + ((in_buf[1] >> 4) & 0x0Fu));
        msg->mti.digits[3] = (iso_u8_t)('0' + (in_buf[1] & 0x0Fu));
        pos = 2u;
        break;
    }

    switch (msg->bitmap.format) {
    case ISO_FMT_BINARY:
        if (pos + 8u > in_len) return false;
        hps_memcpy(msg->bitmap.primary, &in_buf[pos], 8u);
        pos += 8u;
        msg->bitmap.count = 1;
        if (msg->bitmap.primary[0] & 0x80u) {
            if (pos + 8u > in_len) return false;
            hps_memcpy(msg->bitmap.secondary, &in_buf[pos], 8u);
            pos += 8u;
            msg->bitmap.count = 2;
        }
        break;
    default:
        if (pos + 16u > in_len) return false;
        if (iso_hex_to_bin((const char *)&in_buf[pos], 16u, msg->bitmap.primary, 8u) != 8u) return false;
        pos += 16u;
        msg->bitmap.count = 1;
        if (msg->bitmap.primary[0] & 0x80u) {
            if (pos + 16u > in_len) return false;
            if (iso_hex_to_bin((const char *)&in_buf[pos], 16u, msg->bitmap.secondary, 8u) != 8u) return false;
            pos += 16u;
            msg->bitmap.count = 2;
        }
        break;
    }

    for (iso_u16_t fnum = 2; fnum <= ISO8583_MAX_FIELD_NUM; ++fnum) {
        if (!bm_test_bit(&msg->bitmap, fnum)) continue;

        const iso_field_def_t *def = find_def(defs, def_count, fnum);
        if (!def) return false;

        size_t used = 0u;
        if (!unpack_single_field(msg, def, &in_buf[pos], in_len - pos, &used)) return false;
        pos += used;
    }

    return true;
}

bool iso8583_wire_pack(iso8583_t *HPS_RESTRICT msg,
                       const iso_field_def_t defs[], size_t def_count,
                       bool include_2byte_len,
                       const iso_u8_t *tpdu5,
                       iso_mac_fn_t mac_fn, void *mac_ctx,
                       iso_u8_t *HPS_RESTRICT out_buf, size_t out_cap, size_t *HPS_RESTRICT out_len) {
    if (!msg || !defs || !out_buf || !out_len) return false;

    size_t iso_start = include_2byte_len ? 2u : 0u;
    if (tpdu5) {
        if (iso_start + 5u > out_cap) return false;
        hps_memcpy(&out_buf[iso_start], tpdu5, 5u);
        iso_start += 5u;
    }

    iso_u16_t mac_field = 0;
    if (mac_fn) {
        const iso_u8_t zero8[8] = { 0 };
        mac_field = (msg->bitmap.count > 1) ? 128 : 64;
        if (!iso8583_put_bytes(msg, mac_field, zero8, 8)) return false;
        if (msg->bitmap.count > 1 && mac_field == 64) {
            iso8583_remove_field(msg, 64);
            mac_field = 128;
            if (!iso8583_put_bytes(msg, mac_field, zero8, 8)) return false;
        }
    }

    size_t iso_len = 0u;
    if (!iso8583_pack(msg, defs, def_count, &out_buf[iso_start], out_cap - iso_start, &iso_len)) {
        return false;
    }

    if (mac_fn && iso_len >= 8u) {
        iso_u8_t mac[8] = { 0 };
        if (!mac_fn(&out_buf[iso_start], iso_len - 8u, mac, mac_ctx)) return false;
        hps_memcpy(&out_buf[iso_start + iso_len - 8u], mac, 8u);
        iso8583_put_bytes(msg, mac_field, mac, 8);
    }

    const size_t payload_len = (tpdu5 ? 5u : 0u) + iso_len;
    if (include_2byte_len) {
        out_buf[0] = (iso_u8_t)((payload_len >> 8) & 0xFFu);
        out_buf[1] = (iso_u8_t)(payload_len & 0xFFu);
        *out_len = payload_len + 2u;
    } else {
        *out_len = payload_len;
    }
    return true;
}

bool iso8583_wire_unpack(iso8583_t *HPS_RESTRICT msg,
                         const iso_field_def_t defs[], size_t def_count,
                         bool has_2byte_len,
                         bool has_5byte_tpdu,
                         iso_u8_t out_tpdu5[5],
                         const iso_u8_t *HPS_RESTRICT in_buf, size_t in_len) {
    if (!msg || !defs || !in_buf) return false;

    size_t pos = 0u;
    size_t end_len = in_len;

    if (has_2byte_len) {
        if (in_len < 2u) return false;
        const iso_u16_t declared = (iso_u16_t)(((iso_u16_t)in_buf[0] << 8) | in_buf[1]);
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
