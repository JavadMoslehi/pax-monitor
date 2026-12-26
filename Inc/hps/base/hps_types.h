#ifndef HPS_BASE_TYPES_H
#define HPS_BASE_TYPES_H

#include "hps/base/hps_byte.h"
#include "hps/base/hps_stdint.h"
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_static_assert.h"

/* Aliases only. Arithmetic conversions and overflow still follow C rules.
 * Disable the short spellings before including any HPS header if an SDK
 * already defines them. The prefixed spellings are always available. */
typedef int8_t    hps_i8;
typedef int16_t   hps_i16;
typedef int32_t   hps_i32;
typedef int64_t   hps_i64;
typedef uint8_t   hps_u8;
typedef uint16_t  hps_u16;
typedef uint32_t  hps_u32;
typedef uint64_t  hps_u64;
typedef ptrdiff_t hps_isize;
typedef size_t    hps_usize;
typedef float     hps_f32;
typedef double    hps_f64;

HPS_STATIC_ASSERT(hps_f32_width, sizeof(hps_f32) == 4u);
HPS_STATIC_ASSERT(hps_f64_width, sizeof(hps_f64) == 8u);
HPS_STATIC_ASSERT(hps_isize_width, sizeof(hps_isize) == sizeof(void *));
HPS_STATIC_ASSERT(hps_usize_width, sizeof(hps_usize) == sizeof(void *));

#if defined(__SIZEOF_INT128__) && __SIZEOF_INT128__ == 16 && defined(__GNUC__)
# define HPS_HAS_INT128 1
__extension__ typedef __int128 hps_i128;
__extension__ typedef unsigned __int128 hps_u128;
#else
# define HPS_HAS_INT128 0
#endif

#ifndef HPS_ENABLE_SHORT_TYPES
# define HPS_ENABLE_SHORT_TYPES 1
#endif

#if HPS_ENABLE_SHORT_TYPES
typedef hps_i8    i8;
typedef hps_i16   i16;
typedef hps_i32   i32;
typedef hps_i64   i64;
typedef hps_u8    u8;
typedef hps_u16   u16;
typedef hps_u32   u32;
typedef hps_u64   u64;
typedef hps_isize isize;
typedef hps_usize usize;
typedef hps_f32   f32;
typedef hps_f64   f64;
# if HPS_HAS_INT128
typedef hps_i128  i128;
typedef hps_u128  u128;
# endif
#endif
#endif
