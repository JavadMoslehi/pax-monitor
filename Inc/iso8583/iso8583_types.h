#ifndef ISO8583_TYPES_H
#define ISO8583_TYPES_H

/*
 * iso8583_types.h — Portable fixed-width types for the ISO 8583 layer.
 * Deliberately avoids <stdint.h> so it never collides with legacy SDK
 * headers (such as PAX Monitor's CommonTypes.h) that manually typedef
 * int8_t/uint8_t/uint16_t/uint32_t.
 */

#include <stddef.h>
#include <stdbool.h>
#include "hps/hps_common.h"

typedef unsigned char  iso_u8_t;
typedef unsigned short iso_u16_t;
typedef unsigned int   iso_u32_t;

HPS_STATIC_ASSERT(iso_u8_is_1_byte,   sizeof(iso_u8_t) == 1u);
HPS_STATIC_ASSERT(iso_u16_is_2_bytes, sizeof(iso_u16_t) == 2u);
HPS_STATIC_ASSERT(iso_u32_is_4_bytes, sizeof(iso_u32_t) == 4u);

#endif /* ISO8583_TYPES_H */
