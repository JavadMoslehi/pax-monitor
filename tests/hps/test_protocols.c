#include "hps/iso8583/iso8583_engine.h"
#include "tlv/ber_tlv.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void check_tlv(void)
{
    const uint8_t expected[] = {0x9f, 0x02, 0x02, 0x12, 0x34};
    uint8_t wire[32], value[8];
    uint16_t wire_length = 0u, value_length = 0u;
    uint64_t tag = 0u;
    Tlv node = {0};
    int8_t hex[32] = {0};

    assert(tlv_setTagLengthValueInUnsignedCharArrayAsTlv(
        wire, &wire_length, 0x9f02u, expected + 3, 2u) == sizeof(expected));
    assert(wire_length == sizeof(expected));
    assert(memcmp(wire, expected, sizeof(expected)) == 0);
    tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(
        &tag, value, &value_length, wire, wire_length);
    assert(tag == 0x9f02u && value_length == 2u && memcmp(value, expected + 3, 2u) == 0);
    tlv_setTag(&node, tag);
    tlv_setValue(&node, value, value_length);
    assert(tlv_convertToHexString(&node, hex) == hex);
    assert(strcmp((const char *)hex, "9F02021234") == 0);
}

static void check_iso8583(void)
{
    const iso_field_def_t defs[] = {
        {3u, 6u, ISO_LEN_FIXED, ISO_FMT_ASCII, ISO_FMT_ASCII, ISO_PAD_NONE}
    };
    const unsigned char expected[] = {
        '0', '2', '0', '0', 0x20, 0, 0, 0, 0, 0, 0, 0,
        '0', '0', '0', '0', '0', '0'
    };
    iso8583_t msg, read_back;
    iso_u8_t wire[64];
    char field[7];
    size_t length = 0u;

    iso8583_init(&msg);
    iso8583_set_bitmap_format(&msg, ISO_FMT_BINARY);
    assert(iso8583_set_mti(&msg, ISO_FMT_ASCII, "0200"));
    assert(iso8583_put_str(&msg, 3u, "000000"));
    assert(iso8583_pack(&msg, defs, 1u, wire, sizeof(wire), &length));
    assert(length == sizeof(expected) && memcmp(wire, expected, length) == 0);
    iso8583_init(&read_back);
    iso8583_set_bitmap_format(&read_back, ISO_FMT_BINARY);
    assert(iso8583_set_mti(&read_back, ISO_FMT_ASCII, "0200"));
    assert(iso8583_unpack(&read_back, defs, 1u, wire, length));
    assert(iso8583_get_str(&read_back, 3u, field, sizeof(field)) == 6u);
    assert(strcmp(field, "000000") == 0);
}

int main(void)
{
    check_tlv();
    check_iso8583();
    puts("PASS: BER-TLV legacy aliases and ISO8583 wire vectors");
    return 0;
}
