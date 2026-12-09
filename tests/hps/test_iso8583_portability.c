#include "hps/iso8583/iso8583_engine.h"

static const iso8583_field_def_t definitions[] = {
    ISO8583_FIELD_DEF(3u, 6u, ISO_LEN_FIXED, ISO_LENGTH_ASCII, ISO_FMT_BCD,
            ISO_PAD_LEFT_ZERO, ISO_CONTENT_N),
    ISO8583_FIELD_DEF(130u, 10u, ISO_LEN_LVAR, ISO_LENGTH_UINT8, ISO_FMT_BINARY,
            ISO_PAD_NONE, ISO_CONTENT_B)
};
static const iso8583_profile_t profile =
    ISO8583_PROFILE_INIT(definitions, sizeof(definitions) / sizeof(definitions[0]),
                         ISO_MTI_BCD, ISO_FMT_BINARY);
static const iso8583_field_def_t required_field =
    ISO8583_FIELD_DEF_INIT(7u, 2u, 10u,
        ISO8583_LENGTH_INIT(true, false, ISO_LEN_LLVAR, ISO_LENGTH_UINT8),
        ISO8583_FIELD_CODEC_INIT(ISO_FMT_ASCII, ISO_CONTENT_N, ISO_PAD_NONE), false, true);
static const iso8583_mti_t mti = ISO8583_MTI_INIT('0', '2', '0', '0', ISO_FMT_BCD);
static iso8583_t request = ISO8583_INIT();

int main(void)
{
    uint8_t bytes[64];
    hps_byte_buffer_t buf;
    iso8583_dto_t response = ISO8583_DTO_INIT();
    iso8583_format_t format = ISO8583_FORMAT_INIT;
    iso8583_len_type_t len_type = ISO8583_LEN_TYPE_INIT;
    iso8583_length_encoding_t length_encoding = ISO8583_LENGTH_ENCODING_INIT;
    iso8583_pad_t pad = ISO8583_PAD_INIT;
    iso8583_field_content_t content = ISO8583_FIELD_CONTENT_INIT;
    iso_mti_encoding_t mti_encoding = ISO8583_MTI_ENCODING_INIT;
    iso_mac_fn_t mac = ISO8583_MAC_FN_INIT;

    if (format != ISO_FMT_ASCII || len_type != ISO_LEN_FIXED ||
        length_encoding != ISO_LENGTH_ASCII || pad != ISO_PAD_NONE ||
        content != ISO_CONTENT_ANY || mti_encoding != ISO_MTI_ASCII || mac != NULL)
        return 6;
    if (required_field.number != 7u || required_field.min_len != 2u ||
        required_field.max_len != 10u || !required_field.length.has_prefix ||
        required_field.length.fixed_width || required_field.length.type != ISO_LEN_LLVAR ||
        required_field.length.encoding != ISO_LENGTH_UINT8 ||
        required_field.codec.encoding != ISO_FMT_ASCII ||
        required_field.codec.content != ISO_CONTENT_N || required_field.codec.padding != ISO_PAD_NONE ||
        required_field.allow_empty || !required_field.required)
        return 7;
    if (mti.digits[0] != '0' || mti.digits[1] != '2' || mti.digits[2] != '0' ||
        mti.digits[3] != '0' || mti.format != ISO_FMT_BCD ||
        request.mti.format != ISO_FMT_BCD || request.mti.digits[0] != 0u ||
        request.bitmap.format != ISO_FMT_BINARY || request.bitmap.count != 1u ||
        request.bitmap.primary[0] != 0u || request.bitmap.secondary[7] != 0u ||
        request.bitmap.tertiary[7] != 0u || request.count != 0u || request.storage_used != 0u ||
        request.storage[ISO8583_STORAGE_MAX - 1u] != 0u ||
        request.fields[ISO8583_MAX_ACTIVE_DE - 1u].data != NULL)
        return 8;

    if (definitions[0].number != 3u || definitions[0].min_len != 1u ||
        definitions[0].max_len != 6u || definitions[0].length.has_prefix ||
        !definitions[0].length.fixed_width || definitions[0].allow_empty ||
        definitions[0].required || definitions[0].codec.encoding != ISO_FMT_BCD)
        return 1;
    if (definitions[1].number != 130u || definitions[1].min_len != 0u ||
        definitions[1].max_len != 10u || !definitions[1].length.has_prefix ||
        definitions[1].length.fixed_width || !definitions[1].allow_empty ||
        definitions[1].required || definitions[1].length.encoding != ISO_LENGTH_UINT8)
        return 2;

    if (!iso8583_message_set_mti(&request, "0200") || !iso8583_put_str(&request, 3u, "123") ||
        !iso8583_put_empty(&request, 130u) ||
        hps_byte_buffer_init(&buf, bytes, sizeof(bytes)) != HPS_OK ||
        iso8583_message_pack(&buf, &request, &profile) != HPS_OK)
        return 3;
    if (buf.length != 30u || bytes[0] != 0x02u || bytes[1] != 0x00u ||
        bytes[2] != 0xA0u || bytes[10] != 0x80u || bytes[18] != 0x40u ||
        bytes[26] != 0x00u || bytes[27] != 0x01u || bytes[28] != 0x23u || bytes[29] != 0x00u)
        return 4;
    if (iso8583_message_unpack(&response, hps_bytes_view_make(bytes, buf.length), &profile) != HPS_OK ||
        response.bitmap.count != 3u || !iso8583_has_field(&response, 130u))
        return 5;
    return 0;
}
