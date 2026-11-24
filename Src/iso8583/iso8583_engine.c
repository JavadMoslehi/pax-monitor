#include "iso8583/iso8583_engine.h"
#include <string.h>

static iso_u8_t *alloc_internal(iso8583_t *msg, iso_u16_t size) {
    iso_u8_t *ptr;
    if (!msg || size == 0) return NULL;
    if ((iso_u32_t)msg->storage_used + (iso_u32_t)size > ISO8583_STORAGE_MAX) {
        return NULL;
    }
    ptr = &msg->storage[msg->storage_used];
    msg->storage_used = (iso_u16_t)(msg->storage_used + size);
    return ptr;
}

static int hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

size_t iso_bin_to_hex(const iso_u8_t *bin, size_t bin_len, char *hex_out, size_t hex_cap) {
    static const char lut[] = "0123456789ABCDEF";
    size_t i;
    if (!bin || !hex_out || hex_cap < (bin_len * 2 + 1)) return 0;
    for (i = 0; i < bin_len; ++i) {
        hex_out[i * 2]     = lut[(bin[i] >> 4) & 0x0F];
        hex_out[i * 2 + 1] = lut[bin[i] & 0x0F];
    }
    hex_out[bin_len * 2] = '\0';
    return bin_len * 2;
}

size_t iso_hex_to_bin(const char *hex, size_t hex_len, iso_u8_t *bin_out, size_t bin_cap) {
    size_t i, out_idx = 0;
    if (!hex || !bin_out || (hex_len % 2) != 0 || bin_cap < (hex_len / 2)) return 0;
    for (i = 0; i < hex_len; i += 2) {
        int hi = hex_nibble(hex[i]);
        int lo = hex_nibble(hex[i + 1]);
        if (hi < 0 || lo < 0) return 0;
        bin_out[out_idx++] = (iso_u8_t)((hi << 4) | lo);
    }
    return out_idx;
}

static const iso_field_def_t *find_def(const iso_field_def_t defs[], size_t count, iso_u16_t field) {
    size_t i;
    for (i = 0; i < count; ++i) {
        if (defs[i].number == field) return &defs[i];
    }
    return NULL;
}
static void bm_set_bit(iso_bitmap_t *bm, iso_u16_t field, bool val) {
    iso_u8_t *target;
    iso_u16_t bit_idx;
    iso_u8_t byte_i, mask;
    bool sec_used = false;
    int i;

    if (!bm || field < 1 || field > 128) return;
    bit_idx = (iso_u16_t)(field - 1);
    target = (field <= 64) ? bm->primary : bm->secondary;
    byte_i = (iso_u8_t)((bit_idx % 64) / 8);
    mask   = (iso_u8_t)(0x80U >> ((bit_idx % 64) % 8));

    if (val) target[byte_i] |= mask;
    else     target[byte_i] &= (iso_u8_t)~mask;

    for (i = 0; i < 8; ++i) {
        iso_u8_t b = bm->secondary[i];
        if (i == 0) b &= 0x7FU;
        if (b != 0) { sec_used = true; break; }
    }
    if (sec_used) {
        bm->primary[0] |= 0x80U;
        bm->count = 2;
    } else {
        bm->primary[0] &= 0x7FU;
        bm->count = 1;
    }
}

static bool bm_test_bit(const iso_bitmap_t *bm, iso_u16_t field) {
    const iso_u8_t *target;
    iso_u16_t bit_idx;
    iso_u8_t byte_i, mask;
    if (!bm || field < 1 || field > 128) return false;
    bit_idx = (iso_u16_t)(field - 1);
    target = (field <= 64) ? bm->primary : bm->secondary;
    byte_i = (iso_u8_t)((bit_idx % 64) / 8);
    mask   = (iso_u8_t)(0x80U >> ((bit_idx % 64) % 8));
    return (target[byte_i] & mask) != 0;
}

void iso8583_init(iso8583_t *msg) {
    if (!msg) return;
    memset(msg, 0, sizeof(*msg));
    msg->mti.format    = ISO_FMT_BCD;
    msg->bitmap.format = ISO_FMT_BINARY;
    msg->bitmap.count  = 1;
}

void iso8583_clear(iso8583_t *msg) {
    iso_fmt_t mfmt, bfmt;
    if (!msg) return;
    mfmt = msg->mti.format;
    bfmt = msg->bitmap.format;
    iso8583_init(msg);
    msg->mti.format    = mfmt;
    msg->bitmap.format = bfmt;
}

bool iso8583_set_mti(iso8583_t *msg, iso_fmt_t fmt, const char mti_str[4]) {
    int i;
    if (!msg || !mti_str) return false;
    for (i = 0; i < 4; ++i) {
        if (mti_str[i] < '0' || mti_str[i] > '9') return false;
        msg->mti.digits[i] = (iso_u8_t)mti_str[i];
    }
    msg->mti.format = fmt;
    return true;
}

bool iso8583_get_mti(const iso8583_t *msg, char out_mti[5]) {
    if (!msg || !out_mti) return false;
    memcpy(out_mti, msg->mti.digits, 4);
    out_mti[4] = '\0';
    return true;
}

void iso8583_set_bitmap_format(iso8583_t *msg, iso_fmt_t fmt) {
    if (msg) msg->bitmap.format = fmt;
}

bool iso8583_put_bytes(iso8583_t *msg, iso_u16_t field, const iso_u8_t *data, iso_u16_t len) {
    iso_u8_t *copy = NULL;
    iso_field_t* slot = NULL;

    if (!msg || field < 2 || field > ISO8583_MAX_FIELD_NUM) return false;
    if (len > 0 && !data) return false;

    if (len > 0) {
        copy = alloc_internal(msg, (iso_u16_t)(len + 1));
        if (!copy) return false;
        memcpy(copy, data, len);
        copy[len] = '\0';
    }
    {
        iso_u16_t i;
        for (i = 0; i < msg->count; ++i) {
            if (msg->fields[i].number == field) {
                slot = &msg->fields[i];
                break;
            }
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
    size_t slen;
    if (!str) return false;
    slen = strlen(str);
    if (slen > 0xFFFFU) return false;
    return iso8583_put_bytes(msg, field, (const iso_u8_t *)str, (iso_u16_t)slen);
}

bool iso8583_put_empty(iso8583_t *msg, iso_u16_t field) {
    return iso8583_put_bytes(msg, field, NULL, 0);
}

bool iso8583_remove_field(iso8583_t *msg, iso_u16_t field) {
    if (!msg || field < 2 || field > ISO8583_MAX_FIELD_NUM) return false;
    bm_set_bit(&msg->bitmap, field, false);
    {
        iso_u16_t i;
        for (i = 0; i < msg->count; ++i) {
            if (msg->fields[i].number == field) {
                if (i + 1 < msg->count) {
                    memmove(&msg->fields[i], &msg->fields[i + 1],
                        (msg->count - i - 1) * sizeof(iso_field_t));
                }
                msg->count--;
                return true;
            }
        }
    }
    return true;
}

bool iso8583_has_field(const iso8583_t *msg, iso_u16_t field) {
    if (!msg) return false;
    {
        iso_u16_t i;
        for (i = 0; i < msg->count; ++i) {
            if (msg->fields[i].number == field) return true;
        }
    }
    return false;
}

iso_u16_t iso8583_get_bytes(const iso8583_t *msg, iso_u16_t field, iso_u8_t *out_buf, size_t out_cap) {
    if (!msg || !out_buf || out_cap == 0) return 0;
    {
        iso_u16_t i;
        for (i = 0; i < msg->count; ++i) {
            if (msg->fields[i].number == field) {
                iso_u16_t n = msg->fields[i].length;
                if (n > out_cap) n = (iso_u16_t)out_cap;
                if (n > 0 && msg->fields[i].data) {
                    memcpy(out_buf, msg->fields[i].data, n);
                }
                return n;
            }
        }
    }
    return 0;
}

iso_u16_t iso8583_get_str(const iso8583_t *msg, iso_u16_t field, char *out_str, size_t out_cap) {
    if (!msg || !out_str || out_cap == 0) return 0;
    out_str[0] = '\0';
    {
        iso_u16_t i;
        for (i = 0; i < msg->count; ++i) {
            if (msg->fields[i].number == field) {
                iso_u16_t n = msg->fields[i].length;
                if (n >= out_cap) n = (iso_u16_t)(out_cap - 1);
                if (n > 0 && msg->fields[i].data) {
                    memcpy(out_str, msg->fields[i].data, n);
                }
                out_str[n] = '\0';
                return n;
            }
        }
    }
    return 0;
}

static iso_u8_t char_to_nibble(iso_u8_t c) {
    if (c >= '0' && c <= '9') return (iso_u8_t)(c - '0');
    if (c >= 'A' && c <= 'F') return (iso_u8_t)(c - 'A' + 10);
    if (c >= 'a' && c <= 'f') return (iso_u8_t)(c - 'a' + 10);
    if (c == '=') return 0x0DU;
    return 0xFFU;
}

static char nibble_to_char(iso_u8_t nib, bool track2_mode) {
    nib &= 0x0FU;
    if (nib <= 9) return (char)('0' + nib);
    if (track2_mode && nib == 0x0DU) return '=';
    return (char)('A' + (nib - 10));
}

static bool pack_len_hdr(iso_u16_t len, iso_len_type_t lt, iso_fmt_t fmt,
                         iso_u8_t *out, size_t cap, size_t *pos) {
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
        out[(*pos)++] = (iso_u8_t)((len >> 8) & 0xFFU);
        out[(*pos)++] = (iso_u8_t)(len & 0xFFU);
        return true;
    }
    return false;
}

static bool pack_single_field(const iso_field_def_t *def, const iso_field_t *fld,
                              iso_u8_t *out, size_t cap, size_t *pos) {
    iso_u16_t raw_len = fld->length;
    iso_u16_t wire_len = raw_len;

    if (def->len_type == ISO_LEN_FIXED) {
        wire_len = def->max_len;
        if (raw_len > wire_len) {
            return false;
        }
    } else {
        if (raw_len > def->max_len) {
            return false;
        }
    }

    if (!pack_len_hdr(wire_len, def->len_type, def->len_fmt, out, cap, pos)) {
        return false;
    }

    if (wire_len == 0) return true;

    if (def->val_fmt == ISO_FMT_BCD) {
        iso_u16_t nibbles = wire_len;
        iso_u16_t bytes = (iso_u16_t)((nibbles + 1) / 2);
        iso_u16_t pad_left = 0;
        iso_u8_t pad_nib = 0x00U;
        iso_u16_t ni;

        if (*pos + bytes > cap) return false;

        if (def->len_type == ISO_LEN_FIXED && raw_len < nibbles) {
            pad_left = (iso_u16_t)(nibbles - raw_len);
            if ((nibbles % 2) != 0 && def->pad_mode == ISO_PAD_LEFT_ZERO) {
                pad_left++;
            }
        }
        else if ((nibbles % 2) != 0) {
            switch (def->pad_mode) {
            case ISO_PAD_LEFT_ZERO:
                pad_left = 1;
                break;
            case ISO_PAD_RIGHT_F:
                pad_nib = 0x0FU;
                break;
            default:
                pad_nib = 0x00U;
                break;
            }
        }

        memset(&out[*pos], 0, bytes);
        for (ni = 0; ni < (iso_u16_t)(bytes * 2); ++ni) {
            iso_u8_t nib;
            if (ni < pad_left) {
                nib = 0x00U;
            } else if ((ni - pad_left) < raw_len) {
                nib = char_to_nibble(fld->data[ni - pad_left]);
                if (nib == 0xFFU) {
                    return false;
                }
            } else {
                nib = pad_nib;
            }

            if ((ni % 2) == 0) {
                out[*pos + (ni / 2)] |= (iso_u8_t)(nib << 4);
            }
            else {
                out[*pos + (ni / 2)] |= nib;
            }
        }
        *pos += bytes;
        return true;
    }

    if (*pos + wire_len > cap) {
        return false;
    }
    if (raw_len > 0 && fld->data) {
        memcpy(&out[*pos], fld->data, raw_len);
    }
    if (raw_len < wire_len) {
        iso_u8_t pad_byte = (def->pad_mode == ISO_PAD_RIGHT_SPACE) ? (iso_u8_t)' ' : 0x00U;
        memset(&out[*pos + raw_len], pad_byte, wire_len - raw_len);
    }
    *pos += wire_len;
    return true;
}

bool iso8583_pack(const iso8583_t* msg,
    const iso_field_def_t defs[], 
    size_t def_count,
    iso_u8_t* out_buf,
    size_t out_cap, 
    size_t* out_len) {
    size_t pos = 0;
    if (!msg || !defs || !out_buf || !out_len) {
        return false;
    }

    switch (msg->mti.format) {
    case ISO_FMT_ASCII:
        if (pos + 4 > out_cap) {
            return false;
        }
        memcpy(&out_buf[pos], msg->mti.digits, 4);
        pos += 4;
        break;
    default:
        if (pos + 2 > out_cap) {
            return false;
        }
        out_buf[pos++] = (iso_u8_t)(((msg->mti.digits[0] - '0') << 4) 
            | (msg->mti.digits[1] - '0' << 0));
        out_buf[pos++] = (iso_u8_t)(((msg->mti.digits[2] - '0') << 4)
            | (msg->mti.digits[3] - '0' << 0));
        break;
    }

    {
        size_t bm_bytes = (size_t)msg->bitmap.count * 8;
        switch (msg->bitmap.format) {
        case ISO_FMT_BINARY: {
            if (pos + bm_bytes > out_cap) {
                return false;
            }
            memcpy(&out_buf[pos], msg->bitmap.primary, bm_bytes);
            pos += bm_bytes;
        } break;
        default: {
            char hex_tmp[33] = { 0 };
            size_t hlen = iso_bin_to_hex(msg->bitmap.primary, bm_bytes, hex_tmp, sizeof(hex_tmp));
            if (hlen == 0 || pos + hlen > out_cap) {
                return false;
            }
            memcpy(&out_buf[pos], hex_tmp, hlen);
            pos += hlen;
        } break;
        }
    }
    
    {
        iso_u16_t fnum = 0;
        for (fnum = 2; fnum <= ISO8583_MAX_FIELD_NUM; ++fnum) {
            const iso_field_t* fld = NULL;
            if (!bm_test_bit(&msg->bitmap, fnum)) {
                continue;
            }
            {
                iso_u16_t i = 0;
                for (i = 0; i < msg->count; ++i) {
                    if (msg->fields[i].number == fnum) {
                        fld = &msg->fields[i];
                        break;
                    }
                }
            }
            if (!fld) {
                return false;
            }
            {
                const iso_field_def_t* def = find_def(defs, def_count, fnum);
                if (!def) {
                    return false;
                }
                if (!pack_single_field(def, fld, out_buf, out_cap, &pos)) {
                    return false;
                }
            }
        }
    }

    *out_len = pos;
    return true;
}

static bool unpack_len_hdr(iso_u16_t *out_len, iso_len_type_t lt, iso_fmt_t fmt,
                           const iso_u8_t *in, size_t avail, size_t *used) {
    *used = 0;
    if (lt == ISO_LEN_FIXED) return true;

    if (fmt == ISO_FMT_ASCII) {
        if (lt == ISO_LEN_LLVAR) {
            if (avail < 2) return false;
            if (in[0] < '0' || in[0] > '9' || in[1] < '0' || in[1] > '9') return false;
            *out_len = (iso_u16_t)((in[0] - '0') * 10 + (in[1] - '0'));
            *used = 2;
            return true;
        }
        if (lt == ISO_LEN_LLLVAR) {
            if (avail < 3) return false;
            if (in[0] < '0' || in[0] > '9' || in[1] < '0' || in[1] > '9' || in[2] < '0' || in[2] > '9') return false;
            *out_len = (iso_u16_t)((in[0] - '0') * 100 + (in[1] - '0') * 10 + (in[2] - '0'));
            *used = 3;
            return true;
        }
    } else if (fmt == ISO_FMT_BCD) {
        if (lt == ISO_LEN_LLVAR) {
            iso_u8_t hi, lo;
            if (avail < 1) return false;
            hi = (iso_u8_t)((in[0] >> 4) & 0x0FU);
            lo = (iso_u8_t)(in[0] & 0x0FU);
            if (hi > 9 || lo > 9) return false;
            *out_len = (iso_u16_t)(hi * 10 + lo);
            *used = 1;
            return true;
        }
        if (lt == ISO_LEN_LLLVAR) {
            iso_u8_t b0, h1, l1;
            if (avail < 2) return false;
            b0 = (iso_u8_t)(in[0] & 0x0FU);
            h1 = (iso_u8_t)((in[1] >> 4) & 0x0FU);
            l1 = (iso_u8_t)(in[1] & 0x0FU);
            if (b0 > 9 || h1 > 9 || l1 > 9) return false;
            *out_len = (iso_u16_t)(b0 * 100 + h1 * 10 + l1);
            *used = 2;
            return true;
        }
    } else {
        if (avail < 2) return false;
        *out_len = (iso_u16_t)(((iso_u16_t)in[0] << 8) | in[1]);
        *used = 2;
        return true;
    }
    return false;
}

static bool unpack_single_field(iso8583_t *msg, const iso_field_def_t *def,
                                const iso_u8_t *in, size_t avail, size_t *consumed) {
    iso_u16_t flen = def->max_len;
    size_t lused = 0;

    if (!unpack_len_hdr(&flen, def->len_type, def->len_fmt, in, avail, &lused)) {
        return false;
    }
    if (flen > def->max_len) return false;

    if (flen == 0) {
        *consumed = lused;
        return iso8583_put_empty(msg, def->number);
    }

    if (def->val_fmt == ISO_FMT_BCD) {
        iso_u16_t nibbles = flen;
        iso_u16_t bytes = (iso_u16_t)((nibbles + 1) / 2);
        iso_u16_t skip_nib = 0;
        iso_u8_t *digits;
        iso_u16_t di;
        bool is_track2 = (def->number == 35);

        if (lused + bytes > avail) return false;

        if ((nibbles % 2) != 0 && def->pad_mode == ISO_PAD_LEFT_ZERO) {
            skip_nib = 1;
        }

        digits = alloc_internal(msg, (iso_u16_t)(flen + 1));
        if (!digits) return false;

        for (di = 0; di < flen; ++di) {
            iso_u16_t ni = (iso_u16_t)(di + skip_nib);
            iso_u8_t b = in[lused + (ni / 2)];
            iso_u8_t nib = ((ni % 2) == 0) ? ((b >> 4) & 0x0FU) : (b & 0x0FU);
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

bool iso8583_unpack(iso8583_t* msg,
    const iso_field_def_t defs[], size_t def_count,
    const iso_u8_t* in_buf, size_t in_len) {
    size_t pos = 0;

    if (!msg || !defs || !in_buf) return false;
    iso8583_clear(msg);

    switch (msg->mti.format) {
    case ISO_FMT_ASCII:
        if (in_len < 4) return false;
        memcpy(msg->mti.digits, in_buf, 4);
        pos = 4;
        break;
    default:
        if (in_len < 2) return false;
        msg->mti.digits[0] = (iso_u8_t)('0' + ((in_buf[0] >> 4) & 0x0FU));
        msg->mti.digits[1] = (iso_u8_t)('0' + ((in_buf[0] >> 0) & 0x0FU));
        msg->mti.digits[2] = (iso_u8_t)('0' + ((in_buf[1] >> 4) & 0x0FU));
        msg->mti.digits[3] = (iso_u8_t)('0' + ((in_buf[1] >> 0) & 0x0FU));
        pos = 2;
        break;
    }


    switch (msg->bitmap.format) {
    case ISO_FMT_BINARY:
        if (pos + 8 > in_len) return false;
        memcpy(msg->bitmap.primary, &in_buf[pos], 8);
        pos += 8;
        msg->bitmap.count = 1;
        if (msg->bitmap.primary[0] & 0x80U) {
            if (pos + 8 > in_len) return false;
            memcpy(msg->bitmap.secondary, &in_buf[pos], 8);
            pos += 8;
            msg->bitmap.count = 2;
        }
        break;
    default:
        if (pos + 16 > in_len) return false;
        if (iso_hex_to_bin((const char*)&in_buf[pos], 16, msg->bitmap.primary, 8) != 8) return false;
        pos += 16;
        msg->bitmap.count = 1;
        if (msg->bitmap.primary[0] & 0x80U) {
            if (pos + 16 > in_len) return false;
            if (iso_hex_to_bin((const char*)&in_buf[pos], 16, msg->bitmap.secondary, 8) != 8) return false;
            pos += 16;
            msg->bitmap.count = 2;
        }
        break;
    }
    {
        iso_u16_t fnum = 0;
        for (fnum = 2; fnum <= ISO8583_MAX_FIELD_NUM; ++fnum) {
            const iso_field_def_t* def;
            size_t used = 0;

            if (!bm_test_bit(&msg->bitmap, fnum)) continue;

            def = find_def(defs, def_count, fnum);
            if (!def) return false;

            if (!unpack_single_field(msg, def, &in_buf[pos], in_len - pos, &used)) {
                return false;
            }
            pos += used;
        }

    }
    return true;
}

bool iso8583_wire_pack(iso8583_t *msg,
                       const iso_field_def_t defs[], size_t def_count,
                       bool include_2byte_len,
                       const iso_u8_t *tpdu5,
                       iso_mac_fn_t mac_fn, void *mac_ctx,
                       iso_u8_t *out_buf, size_t out_cap, size_t *out_len) {
    size_t iso_start = 0;
    iso_u16_t mac_field = 0;

    if (!msg || !defs || !out_buf || !out_len) return false;
    {
        size_t hdr_offset = 0;
        if (include_2byte_len) hdr_offset += 2;
        if (tpdu5) {
            if (hdr_offset + 5 > out_cap) return false;
            memcpy(&out_buf[hdr_offset], tpdu5, 5);
            hdr_offset += 5;
        }
        iso_start = hdr_offset;
    }

    if (mac_fn) {
        iso_u8_t zero8[8] = { 0 };
        mac_field = (msg->bitmap.count > 1) ? 128 : 64;
        if (!iso8583_put_bytes(msg, mac_field, zero8, 8)) return false;
        if (msg->bitmap.count > 1 && mac_field == 64) {
            iso8583_remove_field(msg, 64);
            mac_field = 128;
            if (!iso8583_put_bytes(msg, mac_field, zero8, 8)) return false;
        }
    }
    {
        size_t iso_len = 0;
        if (!iso8583_pack(msg, defs, def_count, &out_buf[iso_start], out_cap - iso_start, &iso_len)) {
            return false;
        }
        if (mac_fn && iso_len >= 8) {
            iso_u8_t mac[8] = { 0 };
            if (!mac_fn(&out_buf[iso_start], iso_len - 8, mac, mac_ctx)) return false;
            memcpy(&out_buf[iso_start + iso_len - 8], mac, 8);
            iso8583_put_bytes(msg, mac_field, mac, 8);
        }

        {
            size_t payload_len = (tpdu5 ? 5 : 0) + iso_len;
            if (include_2byte_len) {
                out_buf[0] = (iso_u8_t)((payload_len >> 8) & 0xFFU);
                out_buf[1] = (iso_u8_t)(payload_len & 0xFFU);
                *out_len = payload_len + 2;
            }
            else {
                *out_len = payload_len;
            }
        }
    }
    return true;
}

bool iso8583_wire_unpack(iso8583_t *msg,
                         const iso_field_def_t defs[], size_t def_count,
                         bool has_2byte_len,
                         bool has_5byte_tpdu,
                         iso_u8_t out_tpdu5[5],
                         const iso_u8_t *in_buf, size_t in_len) {
    size_t pos = 0;
    size_t end_len = in_len;

    if (!msg || !defs || !in_buf) return false;

    if (has_2byte_len) {
        iso_u16_t declared;
        if (in_len < 2) return false;
        declared = (iso_u16_t)(((iso_u16_t)in_buf[0] << 8) | in_buf[1]);
        if ((size_t)declared + 2 > in_len) return false;
        pos = 2;
        end_len = (size_t)declared + 2;
    }

    if (has_5byte_tpdu) {
        if (pos + 5 > end_len) return false;
        if (out_tpdu5) memcpy(out_tpdu5, &in_buf[pos], 5);
        pos += 5;
    }

    return iso8583_unpack(msg, defs, def_count, &in_buf[pos], end_len - pos);
}
