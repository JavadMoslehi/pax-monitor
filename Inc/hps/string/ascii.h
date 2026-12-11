#ifndef HPS_STRING_ASCII_H
#define HPS_STRING_ASCII_H

#include "hps/base/hps_common.h"

/* ========================= ASCII primitives (Locale-free) ================== */
/* Note: These operate on 7-bit ASCII semantics; bytes outside ASCII range are unchanged. */
static hps_inline uint8_t hps_ascii_is_lower(uint8_t c) { return (c >= (uint8_t)'a') && (c <= (uint8_t)'z'); }
static hps_inline uint8_t hps_ascii_is_upper(uint8_t c) { return (c >= (uint8_t)'A') && (c <= (uint8_t)'Z'); }
static hps_inline uint8_t hps_ascii_is_alpha(uint8_t c) { return hps_ascii_is_lower(c) || hps_ascii_is_upper(c); }
static hps_inline uint8_t hps_ascii_is_digit(uint8_t c) { return (c >= (uint8_t)'0') && (c <= (uint8_t)'9'); }
static hps_inline uint8_t hps_ascii_is_alnum(uint8_t c) { return hps_ascii_is_alpha(c) || hps_ascii_is_digit(c); }
static hps_inline uint8_t hps_ascii_tolower(uint8_t c) { return hps_ascii_is_upper(c) ? (uint8_t)(c + (uint8_t)('a' - 'A')) : c; }
static hps_inline uint8_t hps_ascii_toupper(uint8_t c) { return hps_ascii_is_lower(c) ? (uint8_t)(c - (uint8_t)('a' - 'A')) : c; }


static hps_inline bool hps_ascii_is_space(uint8_t c) {
    return c == (uint8_t)' ' || (c >= (uint8_t)'\t' && c <= (uint8_t)'\r');
}

#endif /* HPS_STRING_ASCII_H */
