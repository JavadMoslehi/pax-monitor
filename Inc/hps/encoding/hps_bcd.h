#ifndef HPS_BCD_H
#define HPS_BCD_H

#include "hps/enum/traits.h"

/*
 * hps_bcd.h -- Packed & Unpacked Binary-Coded Decimal (BCD) utilities.
 *
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, single-evaluation inline ops,
 *             strict nibble validation & overflow checks.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

    /* Helper to build 64-bit constants without LL/ULL literals (strict C89/C++98 safe) */
#define HPS_BCD_U64_FROM_HALVES_(hi32_, lo32_) \
    ((((uint64_t)(uint32_t)(hi32_)) << 32) | ((uint64_t)(uint32_t)(lo32_)))

/* Maximum decimal values representable in fixed-width packed BCD integers */
#define HPS_BCD_UINT8_MAX_DEC   99u
#define HPS_BCD_UINT16_MAX_DEC  9999u
#define HPS_BCD_UINT32_MAX_DEC  99999999ul
/* 9,999,999,999,999,999 == 0x002386F26FC0FFFF */
#define HPS_BCD_UINT64_MAX_DEC  HPS_BCD_U64_FROM_HALVES_(0x002386F2ul, 0x6FC0FFFFul)

typedef enum hps_bcd_pad_e {
        HPS_BCD_PAD_LEFT = 0,  /* e.g. "123" -> 0x01 0x23 (pad_nibble=0x0) */
        HPS_BCD_PAD_RIGHT = 1   /* e.g. "123" -> 0x12 0x3F (pad_nibble=0xF) */
    } hps_bcd_pad;

#define HPS_BCD_PAD_ITEMS(item_) \
    item_(HPS_BCD_PAD_LEFT, "HPS_BCD_PAD_LEFT") \
    item_(HPS_BCD_PAD_RIGHT, "HPS_BCD_PAD_RIGHT")

HPS_ENUM_DECLARE(hps_bcd_pad, hps_bcd_pad, HPS_BCD_PAD_ITEMS);

    /* ==========================================================================
     * 1. Nibble & Byte Validation (C89..C23 & C++ safe, single evaluation)
     * ========================================================================== */

    static hps_inline bool hps_bcd_nibble_is_valid(uint8_t nibble) {
        return (nibble <= 9u);
    }

    static hps_inline bool hps_bcd_byte_is_valid(uint8_t bcd) {
        return (((bcd >> 4) & 0x0Fu) <= 9u) && ((bcd & 0x0Fu) <= 9u);
    }

    /* ==========================================================================
     * 2. Scalar Packed BCD <-> Unsigned Integer Conversions (Fast Unchecked)
     * ========================================================================== */

    static hps_inline uint8_t hps_bcd_to_uint8(uint8_t bcd) {
        return (uint8_t)((((bcd >> 4) & 0x0Fu) * 10u) + (bcd & 0x0Fu));
    }

    static hps_inline uint8_t hps_uint8_to_bcd(uint8_t val) {
        return (uint8_t)(((val / 10u) << 4) | (val % 10u));
    }

    static hps_inline uint16_t hps_bcd_to_uint16(uint16_t bcd) {
        uint16_t hi = (uint16_t)hps_bcd_to_uint8((uint8_t)((bcd >> 8) & 0xFFu));
        uint16_t lo = (uint16_t)hps_bcd_to_uint8((uint8_t)(bcd & 0xFFu));
        return (uint16_t)((hi * 100u) + lo);
    }

    static hps_inline uint16_t hps_uint16_to_bcd(uint16_t val) {
        uint8_t hi = hps_uint8_to_bcd((uint8_t)((val / 100u) % 100u));
        uint8_t lo = hps_uint8_to_bcd((uint8_t)(val % 100u));
        return (uint16_t)(((uint16_t)hi << 8) | (uint16_t)lo);
    }

    static hps_inline uint32_t hps_bcd_to_uint32(uint32_t bcd) {
        uint32_t hi = (uint32_t)hps_bcd_to_uint16((uint16_t)((bcd >> 16) & 0xFFFFu));
        uint32_t lo = (uint32_t)hps_bcd_to_uint16((uint16_t)(bcd & 0xFFFFu));
        return (hi * (uint32_t)10000u) + lo;
    }

    static hps_inline uint32_t hps_uint32_to_bcd(uint32_t val) {
        uint16_t hi = hps_uint16_to_bcd((uint16_t)((val / 10000ul) % 10000ul));
        uint16_t lo = hps_uint16_to_bcd((uint16_t)(val % 10000ul));
        return ((uint32_t)hi << 16) | (uint32_t)lo;
    }

    static hps_inline uint64_t hps_bcd_to_uint64(uint64_t bcd) {
        uint64_t hi = (uint64_t)hps_bcd_to_uint32((uint32_t)((bcd >> 32) & 0xFFFFFFFFul));
        uint64_t lo = (uint64_t)hps_bcd_to_uint32((uint32_t)(bcd & 0xFFFFFFFFul));
        return (hi * (uint64_t)100000000ul) + lo;
    }

    static hps_inline uint64_t hps_uint64_to_bcd(uint64_t val) {
        uint64_t packed = 0u;
        unsigned int shift = 0u;
        /* Remove four decimal digits at a time until the existing 32-bit
         * encoder can handle the rest. Long division in base 2^16 keeps each
         * intermediate below 10000 * 65536, even on a 32-bit target. */
        while (val > HPS_BCD_UINT32_MAX_DEC) {
            uint64_t quotient = 0u;
            uint32_t remainder = 0u;
            unsigned int word;
            for (word = 0u; word < 4u; ++word) {
                uint32_t part = (remainder << 16) | (uint32_t)(val >> 48);
                uint32_t q = part / 10000u;
                remainder = part - q * 10000u;
                quotient = (quotient << 16) | q;
                val <<= 16;
            }
            packed |= (uint64_t)hps_uint16_to_bcd((uint16_t)remainder) << shift;
            val = quotient;
            shift += 16u;
        }
        /* A uint64_t has at most 20 decimal digits, hence shift <= 48. */
        return packed | ((uint64_t)hps_uint32_to_bcd((uint32_t)val) << shift);
    }

    /* Short convenience aliases */
#define hps_bcd_to_u8(v)       hps_bcd_to_uint8(v)
#define hps_u8_to_bcd(v)       hps_uint8_to_bcd(v)
#define hps_bcd_to_u16(v)      hps_bcd_to_uint16(v)
#define hps_u16_to_bcd(v)      hps_uint16_to_bcd(v)
#define hps_bcd_to_u32(v)      hps_bcd_to_uint32(v)
#define hps_u32_to_bcd(v)      hps_uint32_to_bcd(v)
#define hps_bcd_to_u64(v)      hps_bcd_to_uint64(v)
#define hps_u64_to_bcd(v)      hps_uint64_to_bcd(v)
#define hps_bcd_to_integer(v)  hps_bcd_to_uint8(v)
#define hps_integer_to_bcd(v)  hps_uint8_to_bcd(v)

/* ==========================================================================
 * 3. Checked Scalar Packed BCD <-> Unsigned Integer Conversions
 * ========================================================================== */

    hps_status hps_bcd_to_uint8_checked(uint8_t bcd, uint8_t* out_val);
    hps_status hps_uint8_to_bcd_checked(uint8_t val, uint8_t* out_bcd);

    hps_status hps_bcd_to_uint16_checked(uint16_t bcd, uint16_t* out_val);
    hps_status hps_uint16_to_bcd_checked(uint16_t val, uint16_t* out_bcd);

    hps_status hps_bcd_to_uint32_checked(uint32_t bcd, uint32_t* out_val);
    hps_status hps_uint32_to_bcd_checked(uint32_t val, uint32_t* out_bcd);

    hps_status hps_bcd_to_uint64_checked(uint64_t bcd, uint64_t* out_val);
    hps_status hps_uint64_to_bcd_checked(uint64_t val, uint64_t* out_bcd);

    /* ==========================================================================
     * 4. Big-Endian Packed BCD Byte Buffer <-> Unsigned Integer Conversions
     * ========================================================================== */

    hps_status hps_bcd_bytes_to_uint8(const uint8_t* bcd, size_t len, uint8_t* out_val);
    hps_status hps_bcd_bytes_to_uint16(const uint8_t* bcd, size_t len, uint16_t* out_val);
    hps_status hps_bcd_bytes_to_uint32(const uint8_t* bcd, size_t len, uint32_t* out_val);
    hps_status hps_bcd_bytes_to_uint64(const uint8_t* bcd, size_t len, uint64_t* out_val);

    hps_status hps_uint8_to_bcd_bytes(uint8_t val, uint8_t* out_bcd, size_t bcd_len);
    hps_status hps_uint16_to_bcd_bytes(uint16_t val, uint8_t* out_bcd, size_t bcd_len);
    hps_status hps_uint32_to_bcd_bytes(uint32_t val, uint8_t* out_bcd, size_t bcd_len);
    hps_status hps_uint64_to_bcd_bytes(uint64_t val, uint8_t* out_bcd, size_t bcd_len);

    /* ==========================================================================
     * 5. Buffer Validation, ASCII & Unpacked BCD Conversions, Counter Increment
     * ========================================================================== */

    bool       hps_bcd_is_valid(const uint8_t* buf, size_t len);
    bool       hps_bcd_is_valid_padded(const uint8_t* buf, size_t len, uint8_t pad_nibble);
    size_t     hps_bcd_digit_count(const uint8_t* buf, size_t len, uint8_t pad_nibble);

    /* Converts every nibble of `bcd[0..bcd_len)` to ASCII '0'..'9' + NUL terminator */
    hps_status hps_bcd_to_ascii(const uint8_t* bcd,
        size_t bcd_len,
        char* out_ascii,
        size_t out_cap,
        size_t* out_len);

    /* Converts padded BCD (e.g. right-padded 0xF PAN or left-zero-padded field) to ASCII */
    hps_status hps_bcd_to_ascii_trimmed(const uint8_t* bcd,
        size_t bcd_len,
        uint8_t pad_nibble,
        hps_bcd_pad pad_side,
        char* out_ascii,
        size_t out_cap,
        size_t* out_len);

    /* Packs ASCII digits '0'..'9' into packed BCD with left or right nibble padding */
    hps_status hps_ascii_to_bcd(const char* ascii,
        size_t ascii_len,
        hps_bcd_pad pad_side,
        uint8_t pad_nibble,
        uint8_t* out_bcd,
        size_t out_cap,
        size_t* out_bcd_len);

    /* Packed BCD (2 digits/byte) <-> Unpacked BCD (1 digit/byte: 0x00..0x09) */
    hps_status hps_bcd_to_unpacked(const uint8_t* packed,
        size_t packed_len,
        uint8_t* out_unpacked,
        size_t out_cap,
        size_t* out_len);

    hps_status hps_unpacked_to_bcd(const uint8_t* unpacked,
        size_t unpacked_len,
        hps_bcd_pad pad_side,
        uint8_t pad_nibble,
        uint8_t* out_packed,
        size_t out_cap,
        size_t* out_packed_len);

    /* In-place +1 increment on big-endian packed BCD counter (e.g. 3-byte STAN) */
    hps_status hps_bcd_increment(uint8_t* bcd, size_t len, uint8_t* out_carry);

#ifdef __cplusplus
}
#endif

#endif /* HPS_BCD_H */
