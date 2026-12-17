#include "hps/encoding/hps_bcd.h"
#include "hps/ui/hps_rgb_color.h"
#include "hps/memory/hps_bits.h"
#include "hps/memory/hps_sequence.h"
#include "hps/memory/hps_memory_bytes.h"
#include "hps/encoding/hps_binary.h"
#include "hps/encoding/hps_hex.h"
#include "hps/string/hps_string.h"

#define CHECK(expr) do { if (!(expr)) { return __LINE__; } } while (0)

int main(void)
{
    uint8_t bytes[16];
    uint8_t byte;
    uint8_t nibble;
    char digit;
    char text[] = " a\0B ";
    char out[8] = "safe";
    unsigned int i;
    size_t pos;
    size_t count;
    bool flag;
    hps_byte_buffer_t buf;
    uint64_t value;
    uint32_t decimal;
    static const uint8_t packed[] = { 0x99u, 0x99u, 0x99u, 0x99u };
    CHECK(hps_bcd_bytes_to_uint32(packed, sizeof(packed), &decimal) == HPS_OK);
    CHECK(decimal == 99999999u && hps_bcd_to_uint32(0x99999999u) == decimal);
    CHECK(rgb_color_get_orgb(255u, 128u, 1u, 2u) == 0xff800102u);
    for (i = 0u; i <= 255u; ++i) {
        byte = (uint8_t)i;
        CHECK(hps_byte_make(hps_byte_high(byte), hps_byte_low(byte), &byte) == HPS_OK);
        CHECK(byte == i && hps_byte_reverse_bits(hps_byte_reverse_bits(byte)) == byte);
        CHECK(hps_ascii_is_binary(byte) == ((i == 48u) || (i == 49u)));
        CHECK(hps_ascii_is_octal(byte) == ((i >= 48u) && (i <= 55u)));
        CHECK(hps_ascii_is_hex(byte) == (((i >= 48u) && (i <= 57u)) ||
              ((i >= 65u) && (i <= 70u)) || ((i >= 97u) && (i <= 102u))));
        CHECK(hps_nibble_to_hex(hps_byte_low(byte), i < 128u, &digit) == HPS_OK);
        CHECK(hps_hex_to_nibble((uint8_t)digit, &nibble) == HPS_OK && nibble == (i % 16u));
    }
    CHECK(hps_hex_to_nibble('G', &byte) == HPS_ERR_INVALID_ARG && byte == 255u);
    CHECK(hps_byte_make(1u, 16u, &byte) == HPS_ERR_OUT_OF_RANGE && byte == 255u);
    CHECK(hps_byte_set_low(&byte, 2u) == HPS_OK && byte == 242u);
    CHECK(hps_byte_set_high(&byte, 0u) == HPS_OK && byte == 2u);
    CHECK(hps_byte_buffer_init(&buf, bytes, sizeof(bytes)) == HPS_OK);
    CHECK(hps_bits_fill(bytes, 2u, 7u, 2u, HPS_MSB0, true) == HPS_OK);
    CHECK(bytes[0] == 1u && bytes[1] == 128u);
    CHECK(hps_bits_get(bytes, 2u, 8u, HPS_MSB0, &flag) == HPS_OK && flag);
    CHECK(hps_bits_toggle(bytes, 2u, 0u, HPS_LSB0) == HPS_OK && bytes[0] == 0u);
    CHECK(hps_bits_find(bytes, 2u, 2u, HPS_LSB0, true, &pos) == HPS_OK && pos == 15u);
    CHECK(hps_bits_count(bytes, 2u, &count) == HPS_OK && count == 1u);
    CHECK(hps_bits_fill(bytes, 2u, 8u, (size_t)-1, HPS_MSB0, false) == HPS_ERR_OUT_OF_RANGE);
    CHECK(hps_bits_set(bytes, 2u, 16u, HPS_LSB0, true) == HPS_ERR_OUT_OF_RANGE && bytes[1] == 128u);
    CHECK(hps_binary_write(bytes, 3u, 1u, 2u, HPS_BIG_ENDIAN, 0x1234u) == HPS_OK);
    CHECK(hps_binary_read(bytes, 3u, 1u, 2u, HPS_LITTLE_ENDIAN, &value) == HPS_OK && value == 0x3412u);
    CHECK(hps_binary_write(bytes, 3u, 1u, 1u, HPS_BIG_ENDIAN, 256u) == HPS_ERR_OVERFLOW && bytes[1] == 18u);
    CHECK(hps_binary_write(bytes, 9u, 1u, 8u, HPS_LITTLE_ENDIAN, (uint64_t)-1) == HPS_OK);
    CHECK(hps_binary_read(bytes, 9u, 1u, 8u, HPS_LITTLE_ENDIAN, &value) == HPS_OK && value == (uint64_t)-1);
    CHECK(hps_bytes_find(text, 5u, "\0B", 2u, 0u) == 2u);
    CHECK(hps_bytes_rfind("aaaa", 4u, "aa", 2u) == 2u);
    CHECK(hps_bytes_count("aaaaa", 5u, "aa", 2u) == 2u);
    CHECK(hps_bytes_starts_with(text, 5u, " a", 2u) && hps_bytes_ends_with(text, 5u, "B ", 2u));
    CHECK(hps_string_trim(text, 5u, &pos, &count) == HPS_OK && pos == 1u && count == 3u);
    CHECK(hps_string_case(text, 5u, false) == HPS_OK && text[3] == 'b');
    CHECK(hps_string_to_cstr(text, 5u, out, sizeof(out)) == HPS_ERR_INVALID_ARG && out[0] == 's');
    CHECK(hps_string_to_cstr(text, 2u, out, 2u) == HPS_ERR_OVERFLOW && out[0] == 's');
    CHECK(hps_string_to_cstr(text, 2u, out, 3u) == HPS_OK && out[2] == 0);
    CHECK(hps_bytes_reverse(text, 5u) == HPS_OK && text[1] == 'b');
    CHECK(hps_string_append_uint32(&buf, 123u) == HPS_OK);
    CHECK(hps_bytes_replace(&buf, 1u, 1u, "AB", 2u) == HPS_OK && buf.length == 4u);
    CHECK(hps_bytes_replace(&buf, 0u, 0u, "x", (size_t)-1) == HPS_ERR_OVERFLOW);
    CHECK(hps_memcmp(bytes, "1AB3", 4u) == 0);
    CHECK(hps_string_append_json(&buf, "\0", 1u) == HPS_OK);
    CHECK(buf.length == 12u && hps_memcmp(bytes + 4, "\"\\u0000\"", 8u) == 0);
    CHECK(hps_string_append_json(&buf, "abc", 3u) == HPS_ERR_OVERFLOW && buf.length == 12u);
    return 0;
}
