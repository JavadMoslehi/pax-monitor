#include "hps/base/hps_object_text.h"
#include "hps/iso8583/iso8583_field_codec.h"
#include "hps/container/hps_fixed_vec.h"
#include "iso8583_internal.h"
#include "hps/container/hps_bitmap.h"
#include "hps/memory/hps_memory.h"

const iso8583_field_def_t *iso8583_find_field_def(const iso8583_field_def_t defs[], size_t count, uint16_t field) {
    size_t i;

    for (i = 0u; i < count; ++i) {
        if (defs[i].number == field) return &defs[i];
    }
    return NULL;
}

static uint8_t char_to_nibble(uint8_t c) {
    if (c >= '0' && c <= '9') return (uint8_t)(c - '0');
    if (c >= 'A' && c <= 'F') return (uint8_t)(c - 'A' + 10);
    if (c >= 'a' && c <= 'f') return (uint8_t)(c - 'a' + 10);
    if (c == '=') return 0x0Du;
    return 0xFFu;
}

static char nibble_to_char(uint8_t nib, bool track2_mode) {
    nib &= 0x0Fu;
    if (nib <= 9) return (char)('0' + nib);
    if (track2_mode && nib == 0x0Du) return '=';
    return (char)('A' + (nib - 10));
}

static bool packed_encoding(iso8583_format_t encoding) {
    return encoding == ISO_FMT_BCD || encoding == ISO_FMT_BCD_TRACK2;
}

static bool left_padding(iso8583_pad_t padding) {
    return padding == ISO_PAD_LEFT_ZERO || padding == ISO_PAD_LEFT_SPACE || padding == ISO_PAD_LEFT_F;
}

static uint8_t pad_symbol(const iso8583_field_codec_t *codec) {
    switch (codec->padding) {
    case ISO_PAD_LEFT_SPACE:
    case ISO_PAD_RIGHT_SPACE:
        return ' ';
    case ISO_PAD_LEFT_F:
    case ISO_PAD_RIGHT_F:
        return 'F';
    default:
        return codec->encoding == ISO_FMT_BINARY ? 0u : (uint8_t)'0';
    }
}

static bool content_valid(const iso8583_field_codec_t *codec, const uint8_t *data, size_t length) {
    static const char track_special[] = ":;<=>?";
    size_t i;
    if (length == 0u || codec->content == ISO_CONTENT_ANY || codec->content == ISO_CONTENT_B)
        return true;
    if (codec->content == ISO_CONTENT_XN &&
        (length < 2u || (data[0] != 'C' && data[0] != 'D')))
        return false;

    for (i = codec->content == ISO_CONTENT_XN ? 1u : 0u; i < length; ++i) {
        const uint8_t c = data[i];
        const bool alpha = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        const bool digit = c >= '0' && c <= '9';
        const bool space = c == ' ';
        const bool special = c > ' ' && c <= '~' && !alpha && !digit;
        switch (codec->content) {
        case ISO_CONTENT_A:   if (!alpha && !space) return false; break;
        case ISO_CONTENT_N:
        case ISO_CONTENT_XN:  if (!digit) return false; break;
        case ISO_CONTENT_S:   if (!special) return false; break;
        case ISO_CONTENT_AN:  if (!alpha && !digit) return false; break;
        case ISO_CONTENT_AS:  if (!alpha && !special && !space) return false; break;
        case ISO_CONTENT_NS:  if (!digit && !special) return false; break;
        case ISO_CONTENT_ANS: if (!alpha && !digit && !special && !space) return false; break;
        case ISO_CONTENT_ANP: if (!alpha && !digit && !space) return false; break;
        case ISO_CONTENT_P:   if (!space) return false; break;
        case ISO_CONTENT_Z: {
            size_t j = 0u;
            while (track_special[j] && c != (uint8_t)track_special[j]) ++j;
            if (!digit && !track_special[j]) return false;
            break;
        }
        default: return false;
        }
    }
    return true;
}

static uint8_t field_nibble(const iso8583_field_codec_t *codec, uint8_t c) {
    if (codec->content == ISO_CONTENT_Z && c >= ':' && c <= '?')
        return (uint8_t)(10u + c - ':');
    return char_to_nibble(c);
}

static uint8_t field_symbol(const iso8583_field_codec_t *codec, uint8_t nibble, bool legacy_track2) {
    if (codec->content == ISO_CONTENT_Z && nibble >= 10u)
        return (uint8_t)(':' + nibble - 10u);
    return (uint8_t)nibble_to_char(nibble, codec->encoding == ISO_FMT_BCD_TRACK2 || legacy_track2);
}

static uint16_t prefix_max(const iso8583_length_t *length) {
    if (length->encoding == ISO_LENGTH_UINT8) return UINT8_MAX;
    if (length->encoding == ISO_LENGTH_UINT16_BE) return UINT16_MAX;
    if (length->type == ISO_LEN_LVAR) return 9u;
    if (length->type == ISO_LEN_LLVAR) return 99u;
    return 999u;
}

static size_t prefix_width(const iso8583_length_t *length) {
    if (!length->has_prefix) return 0u;
    if (length->encoding == ISO_LENGTH_UINT8) return 1u;
    if (length->encoding == ISO_LENGTH_UINT16_BE) return 2u;
    if (length->encoding == ISO_LENGTH_BCD) return ((size_t)length->type + 1u) / 2u;
    return (size_t)length->type;
}

static bool pack_len_hdr(uint16_t value, const iso8583_length_t *length,
                         uint8_t *out, size_t cap, size_t *written) {
    const size_t width = prefix_width(length);
    size_t i;
    *written = width;
    if (!width) return true;
    if (width > cap || value > prefix_max(length)) return false;

    for (i = width; i > 0u; --i) {
        switch (length->encoding) {
        case ISO_LENGTH_ASCII:
            out[i - 1u] = (uint8_t)('0' + value % 10u);
            value = (uint16_t)(value / 10u);
            break;
        case ISO_LENGTH_BCD:
            out[i - 1u] = (uint8_t)((((value / 10u) % 10u) << 4) | (value % 10u));
            value = (uint16_t)(value / 100u);
            break;
        default:
            out[i - 1u] = (uint8_t)value;
            value = (uint16_t)(value >> 8);
            break;
        }
    }
    return true;
}

static bool unpack_len_hdr(uint16_t *value, const iso8583_length_t *length,
                           const uint8_t *in, size_t avail, size_t *used) {
    const size_t width = prefix_width(length);
    uint16_t result = 0u;
    size_t i;
    *used = width;
    if (!width) return true;
    if (width > avail) return false;

    for (i = 0u; i < width; ++i) {
        const uint8_t byte = in[i];
        switch (length->encoding) {
        case ISO_LENGTH_ASCII:
            if (byte < '0' || byte > '9') return false;
            result = (uint16_t)(result * 10u + byte - '0');
            break;
        case ISO_LENGTH_BCD: {
            const unsigned int hi = byte >> 4;
            const unsigned int lo = byte & 15u;
            if (hi > 9u || lo > 9u) return false;
            result = (uint16_t)(result * 100u + hi * 10u + lo);
            break;
        }
        default:
            result = (uint16_t)((result << 8) | byte);
            break;
        }
    }
    if (result > prefix_max(length)) return false;
    *value = result;
    return true;
}

static bool field_content_valid(const iso8583_field_def_t *def, const uint8_t *data, size_t length) {
    const iso8583_field_codec_t *codec = &def->codec;
    uint8_t fill;

    /* Fixed-width padding remains in the DTO. Ignore it only for class validation. */
    if (content_valid(codec, data, length)) return true;
    if (!def->length.fixed_width || codec->padding == ISO_PAD_NONE ||
        codec->content == ISO_CONTENT_XN) return false;

    fill = pad_symbol(codec);
    while (length != 0u) {
        if (left_padding(codec->padding)) {
            if (*data != fill) break;
            ++data;
        } else if (data[length - 1u] != fill) {
            break;
        }
        --length;
    }
    return length != 0u && content_valid(codec, data, length);
}

bool iso8583_pack_field(const iso8583_field_def_t *def, const iso8583_field_t *fld,
                              uint8_t *out, size_t cap, size_t *pos) {
    const iso8583_field_codec_t *codec = &def->codec;
    const size_t raw_len = fld->length;
    const bool packed = packed_encoding(codec->encoding);
    const bool pad_left = left_padding(codec->padding);
    size_t wire_len = raw_len;
    size_t prefix;
    size_t wire_bytes;
    size_t padding;
    size_t offset;
    size_t i;
    uint8_t fill;
    size_t packed_start;
    uint8_t fill_nibble;

    if (raw_len == 0u) {
        if (!def->allow_empty) return false;
    } else {
        if (raw_len < def->min_len || raw_len > def->max_len ||
            !fld->data ||
            !(raw_len == def->max_len ? field_content_valid(def, fld->data, raw_len) :
                                        content_valid(codec, fld->data, raw_len))) return false;
        if (def->length.fixed_width) wire_len = def->max_len;
    }

    padding = wire_len - raw_len;
    if (padding != 0u && (codec->padding == ISO_PAD_NONE || codec->content == ISO_CONTENT_XN))
        return false;

    wire_bytes = packed ? (wire_len + 1u) / 2u : wire_len;
    if (!pack_len_hdr((uint16_t)wire_len, &def->length, out + *pos, cap - *pos, &prefix) ||
        wire_bytes > cap - *pos - prefix) return false;
    offset = *pos + prefix;
    *pos = offset + wire_bytes;

    if (wire_len == 0u) return true;
    fill = pad_symbol(codec);
    if (!packed) {
        const size_t start = pad_left ? padding : 0u;
        hps_memset(out + offset, fill, wire_bytes);
        hps_memcpy(out + offset + start, fld->data, raw_len);
        return true;
    }

    /* Odd packed widths use one spare nibble on the selected padding side. */
    packed_start = pad_left ? padding + (wire_len % 2u) : 0u;
    fill_nibble = field_nibble(codec, fill);
    hps_memset(out + offset, 0, wire_bytes);
    for (i = 0u; i < wire_bytes * 2u; ++i) {
        const uint8_t nibble = i >= packed_start && i - packed_start < raw_len
            ? field_nibble(codec, fld->data[i - packed_start]) : fill_nibble;
        if (nibble > 15u) return false;
        if (i % 2u == 0u) out[offset + i / 2u] |= (uint8_t)(nibble << 4);
        else out[offset + i / 2u] |= nibble;
    }
    return true;
}

bool iso8583_unpack_field(iso8583_dto_t *msg, const iso8583_field_def_t *def,
                                const uint8_t *in, size_t avail, size_t *consumed,
                                bool legacy) {
    const iso8583_field_codec_t *codec = &def->codec;
    const bool packed = packed_encoding(codec->encoding);
    uint16_t length = def->max_len;
    size_t prefix;
    size_t bytes;
    size_t i;
    uint8_t *data = NULL;

    if (!unpack_len_hdr(&length, &def->length, in, avail, &prefix)) return false;
    if (length == 0u) {
        if (!def->allow_empty) return false;
    } else if (length < def->min_len || length > def->max_len ||
               (def->length.fixed_width && length != def->max_len)) {
        return false;
    }

    bytes = packed ? ((size_t)length + 1u) / 2u : length;
    if (bytes > avail - prefix || !iso8583_dto_reserve_decoded(msg, length, &data)) return false;
    if (length != 0u) {
        if (packed) {
            const bool left = left_padding(codec->padding);
            const size_t skip = length % 2u != 0u && left ? 1u : 0u;
            if (length % 2u != 0u) {
                const uint8_t spare = left ? (uint8_t)(in[prefix] >> 4)
                                          : (uint8_t)(in[prefix + bytes - 1u] & 15u);
                if (spare != field_nibble(codec, pad_symbol(codec))) return false;
            }
            for (i = 0u; i < length; ++i) {
                const size_t nibble = i + skip;
                const uint8_t byte = in[prefix + nibble / 2u];
                const uint8_t value = nibble % 2u == 0u ? (uint8_t)(byte >> 4) : (uint8_t)(byte & 15u);
                data[i] = field_symbol(codec, value, legacy && def->number == 35u);
            }
        } else {
            hps_memcpy(data, in + prefix, length);
        }
        if (!field_content_valid(def, data, length)) return false;
    }

    iso8583_dto_commit_decoded(msg, def->number, data, length);
    *consumed = prefix + bytes;
    return true;
}

static bool field_def_valid(const iso8583_field_def_t *def) {
    const iso8583_length_t *length = &def->length;
    const iso8583_field_codec_t *codec = &def->codec;
    if (!iso8583_data_field_number(def->number) || def->min_len > def->max_len ||
        def->max_len >= ISO8583_STORAGE_MAX) return false;
    if (length->has_prefix) {
        if (length->type < ISO_LEN_LVAR || length->type > ISO_LEN_LLLVAR ||
            (unsigned long)length->encoding > ISO_LENGTH_UINT16_BE ||
            def->max_len > prefix_max(length)) return false;
    } else if (!length->fixed_width || length->type != ISO_LEN_FIXED ||
               (def->allow_empty && def->max_len != 0u)) {
        return false;
    }
    if (def->max_len == 0u && !def->allow_empty) return false;
    return iso8583_field_codec_is_valid(codec);
}

/* Keep standalone validation in sync with the profile encoder. */
bool (iso8583_field_def_is_valid)(const iso8583_field_def_t *self)
{
    return self && field_def_valid(self);
}

bool iso8583_profile_valid(const iso8583_profile_t *profile) {
    hps_vec_storage(seen, uint8_t, 24) = { 0 };
    size_t i;

    if ((!profile->fields && profile->field_count != 0u) ||
        profile->field_count > ISO8583_MAX_FIELD_NUM - 2u) return false;
    if ((profile->mti_encoding != ISO_MTI_ASCII && profile->mti_encoding != ISO_MTI_BCD &&
         profile->mti_encoding != ISO_MTI_UINT16_BE) ||
        (profile->bitmap_encoding != ISO_FMT_BINARY && profile->bitmap_encoding != ISO_FMT_ASCII))
        return false;

    for (i = 0u; i < profile->field_count; ++i) {
        const iso8583_field_def_t *def = &profile->fields[i];
        if (!field_def_valid(def) || hps_bitmap_test(seen, sizeof(seen), def->number)) return false;
        (void)hps_bitmap_write(seen, sizeof(seen), def->number, true);
    }
    return true;
}

iso8583_field_codec_t *iso8583_field_codec_init(
    iso8583_field_codec_t *self, iso8583_format_t encoding, iso8583_field_content_t content,
    iso8583_pad_t padding)
{
    if (!self) return NULL;
    self->encoding = encoding;
    self->content = content;
    self->padding = padding;
    return self;
}

iso8583_field_codec_t (iso8583_field_codec_value)(
    iso8583_format_t encoding_, iso8583_field_content_t content_, iso8583_pad_t padding_)
{
    iso8583_field_codec_t result;
    (void)iso8583_field_codec_init(&result, encoding_, content_, padding_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef iso8583_field_codec_make
iso8583_field_codec_t (iso8583_field_codec_make)(
    iso8583_format_t encoding_, iso8583_field_content_t content_, iso8583_pad_t padding_)
{
    return iso8583_field_codec_value(encoding_, content_, padding_);
}

void iso8583_field_codec_set_encoding(iso8583_field_codec_t *const self, iso8583_format_t value)
{
    if (self) self->encoding = value;
}

iso8583_format_t iso8583_field_codec_get_encoding(const iso8583_field_codec_t *const self)
{
    return self ? self->encoding : (iso8583_format_t)0;
}

void iso8583_field_codec_set_content(iso8583_field_codec_t *const self, iso8583_field_content_t value)
{
    if (self) self->content = value;
}

iso8583_field_content_t iso8583_field_codec_get_content(const iso8583_field_codec_t *const self)
{
    return self ? self->content : (iso8583_field_content_t)0;
}

void iso8583_field_codec_set_padding(iso8583_field_codec_t *const self, iso8583_pad_t value)
{
    if (self) self->padding = value;
}

iso8583_pad_t iso8583_field_codec_get_padding(const iso8583_field_codec_t *const self)
{
    return self ? self->padding : (iso8583_pad_t)0;
}

iso8583_field_codec_t *(iso8583_field_codec_default)(iso8583_field_codec_t *self)
{
    static const iso8583_field_codec_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

iso8583_field_codec_t *(iso8583_field_codec_copy)(
    iso8583_field_codec_t *self,
    const iso8583_field_codec_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

iso8583_field_codec_t *(iso8583_field_codec_move)(
    iso8583_field_codec_t *self,
    iso8583_field_codec_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)iso8583_field_codec_default(other);
    }
    return self;
}

void (iso8583_field_codec_clear)(iso8583_field_codec_t *self)
{
    (void)iso8583_field_codec_default(self);
}

void (iso8583_field_codec_swap)(iso8583_field_codec_t *a, iso8583_field_codec_t *b)
{
    iso8583_field_codec_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (iso8583_field_codec_is_valid)(const iso8583_field_codec_t *codec)
{
    if (!codec) return false;
    /* These enums start at zero. Unsigned bounds also reject negative values. */
    if ((unsigned long)codec->encoding > ISO_FMT_BCD_TRACK2 ||
        (unsigned long)codec->content > ISO_CONTENT_Z ||
        (unsigned long)codec->padding > ISO_PAD_LEFT_F) return false;
    if (codec->content == ISO_CONTENT_B && codec->encoding != ISO_FMT_BINARY) return false;
    if (packed_encoding(codec->encoding)) {
        if (codec->padding == ISO_PAD_LEFT_SPACE || codec->padding == ISO_PAD_RIGHT_SPACE)
            return false;
        if (codec->content != ISO_CONTENT_ANY && codec->content != ISO_CONTENT_N &&
            codec->content != ISO_CONTENT_XN && codec->content != ISO_CONTENT_Z) return false;
    }
    return true;
}

bool (iso8583_field_codec_equals)(const iso8583_field_codec_t *a, const iso8583_field_codec_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return a->encoding == b->encoding &&
           a->content == b->content &&
           a->padding == b->padding;
}

bool (iso8583_field_codec_is_default)(const iso8583_field_codec_t *self)
{
    static const iso8583_field_codec_t empty = { 0 };
    return iso8583_field_codec_equals(self, &empty);
}

uint8_t *(iso8583_field_codec_to_string)(
    const iso8583_field_codec_t *self,
    uint8_t *buffer,
    size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "iso8583_field_codec");
    hps_object_text_unsigned(&out, "encoding=", (uint64_t)self->encoding);
    hps_object_text_unsigned(&out, ", content=", (uint64_t)self->content);
    hps_object_text_unsigned(&out, ", padding=", (uint64_t)self->padding);
    return hps_object_text_finish(&out);
}
