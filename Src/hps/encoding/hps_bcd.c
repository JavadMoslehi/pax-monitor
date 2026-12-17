#include "hps/encoding/hps_bcd.h"
#include "hps/memory/hps_memory.h"
/* ==========================================================================
 * Checked Scalar Conversions
 * ========================================================================== */

hps_status hps_bcd_to_uint8_checked(uint8_t bcd, uint8_t* out_val) {
    if (!out_val) return HPS_ERR_NULL_ARG;
    if (!hps_bcd_byte_is_valid(bcd)) return HPS_ERR_POLICY_VIOLATION;
    *out_val = hps_bcd_to_uint8(bcd);
    return HPS_OK;
}

hps_status hps_uint8_to_bcd_checked(uint8_t val, uint8_t* out_bcd) {
    if (!out_bcd) return HPS_ERR_NULL_ARG;
    if (val > (uint8_t)HPS_BCD_UINT8_MAX_DEC) return HPS_ERR_OVERFLOW;
    *out_bcd = hps_uint8_to_bcd(val);
    return HPS_OK;
}

hps_status hps_bcd_to_uint16_checked(uint16_t bcd, uint16_t* out_val) {
    if (!out_val) return HPS_ERR_NULL_ARG;
    if (!hps_bcd_byte_is_valid((uint8_t)((bcd >> 8) & 0xFFu)) ||
        !hps_bcd_byte_is_valid((uint8_t)(bcd & 0xFFu))) {
        return HPS_ERR_POLICY_VIOLATION;
    }
    *out_val = hps_bcd_to_uint16(bcd);
    return HPS_OK;
}

hps_status hps_uint16_to_bcd_checked(uint16_t val, uint16_t* out_bcd) {
    if (!out_bcd) return HPS_ERR_NULL_ARG;
    if (val > (uint16_t)HPS_BCD_UINT16_MAX_DEC) return HPS_ERR_OVERFLOW;
    *out_bcd = hps_uint16_to_bcd(val);
    return HPS_OK;
}

hps_status hps_bcd_to_uint32_checked(uint32_t bcd, uint32_t* out_val) {
    size_t i;
    if (!out_val) return HPS_ERR_NULL_ARG;
    for (i = 0u; i < 4u; ++i) {
        uint8_t b = (uint8_t)((bcd >> (i * 8u)) & 0xFFu);
        if (!hps_bcd_byte_is_valid(b)) return HPS_ERR_POLICY_VIOLATION;
    }
    *out_val = hps_bcd_to_uint32(bcd);
    return HPS_OK;
}

hps_status hps_uint32_to_bcd_checked(uint32_t val, uint32_t* out_bcd) {
    if (!out_bcd) return HPS_ERR_NULL_ARG;
    if (val > (uint32_t)HPS_BCD_UINT32_MAX_DEC) return HPS_ERR_OVERFLOW;
    *out_bcd = hps_uint32_to_bcd(val);
    return HPS_OK;
}

hps_status hps_bcd_to_uint64_checked(uint64_t bcd, uint64_t* out_val) {
    size_t i;
    if (!out_val) return HPS_ERR_NULL_ARG;
    for (i = 0u; i < 8u; ++i) {
        uint8_t b = (uint8_t)((bcd >> (i * 8u)) & 0xFFu);
        if (!hps_bcd_byte_is_valid(b)) return HPS_ERR_POLICY_VIOLATION;
    }
    *out_val = hps_bcd_to_uint64(bcd);
    return HPS_OK;
}

hps_status hps_uint64_to_bcd_checked(uint64_t val, uint64_t* out_bcd) {
    if (!out_bcd) return HPS_ERR_NULL_ARG;
    if (val > HPS_BCD_UINT64_MAX_DEC) return HPS_ERR_OVERFLOW;
    *out_bcd = hps_uint64_to_bcd(val);
    return HPS_OK;
}

/* ==========================================================================
 * Big-Endian Byte Buffer <-> Integer Conversions
 * ========================================================================== */

hps_status hps_bcd_bytes_to_uint8(const uint8_t* bcd, size_t len, uint8_t* out_val) {
    if (!bcd || !out_val) return HPS_ERR_NULL_ARG;
    if (len == 0u || len > 1u) return HPS_ERR_OUT_OF_RANGE;
    return hps_bcd_to_uint8_checked(bcd[0], out_val);
}

hps_status hps_bcd_bytes_to_uint16(const uint8_t* bcd, size_t len, uint16_t* out_val) {
    uint16_t acc = 0u;
    size_t i;
    if (!bcd || !out_val) return HPS_ERR_NULL_ARG;
    if (len == 0u || len > 2u) return HPS_ERR_OUT_OF_RANGE;
    for (i = 0u; i < len; ++i) {
        if (!hps_bcd_byte_is_valid(bcd[i])) return HPS_ERR_POLICY_VIOLATION;
        acc = (uint16_t)((acc * 100u) + (uint16_t)hps_bcd_to_uint8(bcd[i]));
    }
    *out_val = acc;
    return HPS_OK;
}

hps_status hps_bcd_bytes_to_uint32(const uint8_t* bcd, size_t len, uint32_t* out_val) {
    uint32_t acc = 0ul;
    size_t i;
    if (!bcd || !out_val) return HPS_ERR_NULL_ARG;
    if (len == 0u || len > 4u) return HPS_ERR_OUT_OF_RANGE;
    for (i = 0u; i < len; ++i) {
        if (!hps_bcd_byte_is_valid(bcd[i])) return HPS_ERR_POLICY_VIOLATION;
        acc = (acc * (uint32_t)100u) + (uint32_t)hps_bcd_to_uint8(bcd[i]);
    }
    *out_val = acc;
    return HPS_OK;
}

hps_status hps_bcd_bytes_to_uint64(const uint8_t* bcd, size_t len, uint64_t* out_val) {
    uint64_t acc = (uint64_t)0u;
    size_t i;
    if (!bcd || !out_val) return HPS_ERR_NULL_ARG;
    if (len == 0u || len > 8u) return HPS_ERR_OUT_OF_RANGE;
    for (i = 0u; i < len; ++i) {
        if (!hps_bcd_byte_is_valid(bcd[i])) return HPS_ERR_POLICY_VIOLATION;
        acc = (acc * (uint64_t)100u) + (uint64_t)hps_bcd_to_uint8(bcd[i]);
    }
    *out_val = acc;
    return HPS_OK;
}

hps_status hps_uint8_to_bcd_bytes(uint8_t val, uint8_t* out_bcd, size_t bcd_len) {
    if (!out_bcd) return HPS_ERR_NULL_ARG;
    if (bcd_len == 0u) return HPS_ERR_OUT_OF_RANGE;
    if (val > (uint8_t)HPS_BCD_UINT8_MAX_DEC) return HPS_ERR_OVERFLOW;
    hps_memset(out_bcd, 0, bcd_len);
    out_bcd[bcd_len - 1u] = hps_uint8_to_bcd(val);
    return HPS_OK;
}

hps_status hps_uint16_to_bcd_bytes(uint16_t val, uint8_t* out_bcd, size_t bcd_len) {
    size_t idx;
    if (!out_bcd) return HPS_ERR_NULL_ARG;
    if (bcd_len == 0u) return HPS_ERR_OUT_OF_RANGE;
    if (val > (uint16_t)HPS_BCD_UINT16_MAX_DEC) return HPS_ERR_OVERFLOW;
    if (bcd_len == 1u && val > 99u) return HPS_ERR_OVERFLOW;
    hps_memset(out_bcd, 0, bcd_len);
    idx = bcd_len;
    while (idx > 0u && val > 0u) {
        --idx;
        out_bcd[idx] = hps_uint8_to_bcd((uint8_t)(val % 100u));
        val = (uint16_t)(val / 100u);
    }
    return HPS_OK;
}

hps_status hps_uint32_to_bcd_bytes(uint32_t val, uint8_t* out_bcd, size_t bcd_len) {
    size_t idx;
    if (!out_bcd) return HPS_ERR_NULL_ARG;
    if (bcd_len == 0u) return HPS_ERR_OUT_OF_RANGE;
    if (val > (uint32_t)HPS_BCD_UINT32_MAX_DEC) return HPS_ERR_OVERFLOW;
    hps_memset(out_bcd, 0, bcd_len);
    idx = bcd_len;
    while (idx > 0u && val > 0ul) {
        --idx;
        out_bcd[idx] = hps_uint8_to_bcd((uint8_t)(val % 100ul));
        val /= 100ul;
    }
    if (val > 0ul) return HPS_ERR_OVERFLOW;
    return HPS_OK;
}

hps_status hps_uint64_to_bcd_bytes(uint64_t val, uint8_t* out_bcd, size_t bcd_len) {
    size_t idx;
    uint64_t packed;
    if (!out_bcd) return HPS_ERR_NULL_ARG;
    if (bcd_len == 0u) return HPS_ERR_OUT_OF_RANGE;
    if (val > HPS_BCD_UINT64_MAX_DEC) return HPS_ERR_OVERFLOW;
    hps_memset(out_bcd, 0, bcd_len);
    idx = bcd_len;
    packed = hps_uint64_to_bcd(val);
    while (idx > 0u && packed != 0u) {
        --idx;
        out_bcd[idx] = (uint8_t)packed;
        packed >>= 8;
    }
    if (packed != 0u) return HPS_ERR_OVERFLOW;
    return HPS_OK;
}

/* ==========================================================================
 * Buffer Validation & Digit Counting
 * ========================================================================== */

bool hps_bcd_is_valid(const uint8_t* buf, size_t len) {
    size_t i;
    if (len > 0u && !buf) return false;
    for (i = 0u; i < len; ++i) {
        if (!hps_bcd_byte_is_valid(buf[i])) return false;
    }
    return true;
}

bool hps_bcd_is_valid_padded(const uint8_t* buf, size_t len, uint8_t pad_nibble) {
    size_t i;
    uint8_t p = (uint8_t)(pad_nibble & 0x0Fu);
    if (len > 0u && !buf) return false;
    for (i = 0u; i < len; ++i) {
        uint8_t hi = (uint8_t)((buf[i] >> 4) & 0x0Fu);
        uint8_t lo = (uint8_t)(buf[i] & 0x0Fu);
        if ((hi > 9u && hi != p) || (lo > 9u && lo != p)) {
            return false;
        }
    }
    return true;
}

size_t hps_bcd_digit_count(const uint8_t* buf, size_t len, uint8_t pad_nibble) {
    size_t count = 0u;
    size_t i;
    uint8_t p = (uint8_t)(pad_nibble & 0x0Fu);
    if (!buf) return 0u;
    for (i = 0u; i < len; ++i) {
        uint8_t hi = (uint8_t)((buf[i] >> 4) & 0x0Fu);
        uint8_t lo = (uint8_t)(buf[i] & 0x0Fu);
        if (hi <= 9u && !(p <= 9u && hi == p && count == 0u)) {
            ++count;
        }
        if (lo <= 9u && !(p <= 9u && lo == p && count == 0u)) {
            ++count;
        }
    }
    return count;
}

/* ==========================================================================
 * Packed BCD <-> ASCII & Unpacked BCD Conversions
 * ========================================================================== */

hps_status hps_bcd_to_ascii(const uint8_t* bcd,
    size_t bcd_len,
    char* out_ascii,
    size_t out_cap,
    size_t* out_len) {
    size_t needed = (bcd_len * 2u) + 1u;
    size_t i;
    if (!out_ascii || (bcd_len > 0u && !bcd)) return HPS_ERR_NULL_ARG;
    if (out_cap < needed) return HPS_ERR_OVERFLOW;

    for (i = 0u; i < bcd_len; ++i) {
        uint8_t hi = (uint8_t)((bcd[i] >> 4) & 0x0Fu);
        uint8_t lo = (uint8_t)(bcd[i] & 0x0Fu);
        if (hi > 9u || lo > 9u) {
            out_ascii[0] = '\0';
            if (out_len) *out_len = 0u;
            return HPS_ERR_POLICY_VIOLATION;
        }
        out_ascii[i * 2u] = (char)('0' + hi);
        out_ascii[i * 2u + 1u] = (char)('0' + lo);
    }
    out_ascii[bcd_len * 2u] = '\0';
    if (out_len) *out_len = bcd_len * 2u;
    return HPS_OK;
}

hps_status hps_bcd_to_ascii_trimmed(const uint8_t* bcd,
    size_t bcd_len,
    uint8_t pad_nibble,
    hps_bcd_pad pad_side,
    char* out_ascii,
    size_t out_cap,
    size_t* out_len) {
    size_t total_nibbles = bcd_len * 2u;
    size_t start = 0u;
    size_t end = total_nibbles;
    size_t idx;
    size_t written = 0u;
    uint8_t p = (uint8_t)(pad_nibble & 0x0Fu);

    if (!out_ascii || (bcd_len > 0u && !bcd)) return HPS_ERR_NULL_ARG;
    if (out_cap == 0u) return HPS_ERR_OVERFLOW;

    if (pad_side == HPS_BCD_PAD_LEFT) {
        while (start < end) {
            uint8_t nib = (uint8_t)((start & 1u) == 0u
                ? ((bcd[start >> 1] >> 4) & 0x0Fu)
                : (bcd[start >> 1] & 0x0Fu));
            if (nib != p) break;
            ++start;
        }
        if (start == end && total_nibbles > 0u && p == 0u) {
            start = end - 1u;
        }
    }
    else {
        while (end > start) {
            size_t pos = end - 1u;
            uint8_t nib = (uint8_t)((pos & 1u) == 0u
                ? ((bcd[pos >> 1] >> 4) & 0x0Fu)
                : (bcd[pos >> 1] & 0x0Fu));
            if (nib != p) break;
            --end;
        }
    }

    if ((end - start) + 1u > out_cap) {
        return HPS_ERR_OVERFLOW;
    }

    for (idx = start; idx < end; ++idx) {
        uint8_t nib = (uint8_t)((idx & 1u) == 0u
            ? ((bcd[idx >> 1] >> 4) & 0x0Fu)
            : (bcd[idx >> 1] & 0x0Fu));
        if (nib > 9u) {
            out_ascii[0] = '\0';
            if (out_len) *out_len = 0u;
            return HPS_ERR_POLICY_VIOLATION;
        }
        out_ascii[written++] = (char)('0' + nib);
    }
    out_ascii[written] = '\0';
    if (out_len) *out_len = written;
    return HPS_OK;
}

hps_status hps_ascii_to_bcd(const char* ascii,
    size_t ascii_len,
    hps_bcd_pad pad_side,
    uint8_t pad_nibble,
    uint8_t* out_bcd,
    size_t out_cap,
    size_t* out_bcd_len) {
    size_t packed_len = (ascii_len + 1u) / 2u;
    size_t i;
    uint8_t pad = (uint8_t)(pad_nibble & 0x0Fu);

    if (!out_bcd || (ascii_len > 0u && !ascii)) return HPS_ERR_NULL_ARG;
    if (out_cap < packed_len) return HPS_ERR_OVERFLOW;

    for (i = 0u; i < ascii_len; ++i) {
        if (ascii[i] < '0' || ascii[i] > '9') {
            return HPS_ERR_POLICY_VIOLATION;
        }
    }

    if (packed_len == 0u) {
        if (out_bcd_len) *out_bcd_len = 0u;
        return HPS_OK;
    }

    if ((ascii_len & 1u) == 0u) {
        for (i = 0u; i < packed_len; ++i) {
            uint8_t hi = (uint8_t)(ascii[i * 2u] - '0');
            uint8_t lo = (uint8_t)(ascii[i * 2u + 1u] - '0');
            out_bcd[i] = (uint8_t)((hi << 4) | lo);
        }
    }
    else if (pad_side == HPS_BCD_PAD_LEFT) {
        out_bcd[0] = (uint8_t)((pad << 4) | (uint8_t)(ascii[0] - '0'));
        for (i = 1u; i < packed_len; ++i) {
            uint8_t hi = (uint8_t)(ascii[i * 2u - 1u] - '0');
            uint8_t lo = (uint8_t)(ascii[i * 2u] - '0');
            out_bcd[i] = (uint8_t)((hi << 4) | lo);
        }
    }
    else {
        for (i = 0u; i + 1u < packed_len; ++i) {
            uint8_t hi = (uint8_t)(ascii[i * 2u] - '0');
            uint8_t lo = (uint8_t)(ascii[i * 2u + 1u] - '0');
            out_bcd[i] = (uint8_t)((hi << 4) | lo);
        }
        out_bcd[packed_len - 1u] = (uint8_t)(((uint8_t)(ascii[ascii_len - 1u] - '0') << 4) | pad);
    }

    if (out_bcd_len) *out_bcd_len = packed_len;
    return HPS_OK;
}

hps_status hps_bcd_to_unpacked(const uint8_t* packed,
    size_t packed_len,
    uint8_t* out_unpacked,
    size_t out_cap,
    size_t* out_len) {
    size_t needed = packed_len * 2u;
    size_t i;
    if (!out_unpacked || (packed_len > 0u && !packed)) return HPS_ERR_NULL_ARG;
    if (out_cap < needed) return HPS_ERR_OVERFLOW;

    for (i = 0u; i < packed_len; ++i) {
        uint8_t hi = (uint8_t)((packed[i] >> 4) & 0x0Fu);
        uint8_t lo = (uint8_t)(packed[i] & 0x0Fu);
        if (hi > 9u || lo > 9u) return HPS_ERR_POLICY_VIOLATION;
        out_unpacked[i * 2u] = hi;
        out_unpacked[i * 2u + 1u] = lo;
    }
    if (out_len) *out_len = needed;
    return HPS_OK;
}

hps_status hps_unpacked_to_bcd(const uint8_t* unpacked,
    size_t unpacked_len,
    hps_bcd_pad pad_side,
    uint8_t pad_nibble,
    uint8_t* out_packed,
    size_t out_cap,
    size_t* out_packed_len) {
    size_t packed_len = (unpacked_len + 1u) / 2u;
    size_t i;
    uint8_t pad = (uint8_t)(pad_nibble & 0x0Fu);

    if (!out_packed || (unpacked_len > 0u && !unpacked)) return HPS_ERR_NULL_ARG;
    if (out_cap < packed_len) return HPS_ERR_OVERFLOW;

    for (i = 0u; i < unpacked_len; ++i) {
        if (unpacked[i] > 9u) return HPS_ERR_POLICY_VIOLATION;
    }

    if (packed_len == 0u) {
        if (out_packed_len) *out_packed_len = 0u;
        return HPS_OK;
    }

    if ((unpacked_len & 1u) == 0u) {
        for (i = 0u; i < packed_len; ++i) {
            out_packed[i] = (uint8_t)((unpacked[i * 2u] << 4) | unpacked[i * 2u + 1u]);
        }
    }
    else if (pad_side == HPS_BCD_PAD_LEFT) {
        out_packed[0] = (uint8_t)((pad << 4) | unpacked[0]);
        for (i = 1u; i < packed_len; ++i) {
            out_packed[i] = (uint8_t)((unpacked[i * 2u - 1u] << 4) | unpacked[i * 2u]);
        }
    }
    else {
        for (i = 0u; i + 1u < packed_len; ++i) {
            out_packed[i] = (uint8_t)((unpacked[i * 2u] << 4) | unpacked[i * 2u + 1u]);
        }
        out_packed[packed_len - 1u] = (uint8_t)((unpacked[unpacked_len - 1u] << 4) | pad);
    }

    if (out_packed_len) *out_packed_len = packed_len;
    return HPS_OK;
}

hps_status hps_bcd_increment(uint8_t* bcd, size_t len, uint8_t* out_carry) {
    size_t i;
    uint8_t carry = 1u;
    if (!bcd) return HPS_ERR_NULL_ARG;
    if (len == 0u) return HPS_ERR_OUT_OF_RANGE;
    if (!hps_bcd_is_valid(bcd, len)) return HPS_ERR_POLICY_VIOLATION;

    i = len;
    while (i > 0u && carry > 0u) {
        uint8_t val;
        --i;
        val = (uint8_t)(hps_bcd_to_uint8(bcd[i]) + carry);
        if (val >= 100u) {
            val = (uint8_t)(val - 100u);
            carry = 1u;
        }
        else {
            carry = 0u;
        }
        bcd[i] = hps_uint8_to_bcd(val);
    }
    if (out_carry) *out_carry = carry;
    return HPS_OK;
}
