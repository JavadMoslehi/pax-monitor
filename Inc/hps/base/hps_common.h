#ifndef HPS_COMMON_H
#define HPS_COMMON_H

/*
 * hps_common.h -- High-Performance Systems (HPS) portable C foundation.
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, zero SDK/libc header coupling.
 */

#include "hps/base/hps_byte.h"
#include "hps/base/hps_inline.h"
#include "hps/base/hps_static_assert.h"
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_status.h"

/* ==========================================================================
 * 1. Portable Boolean (C89..C23 & C++98..C++23)
 * ========================================================================== */
#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
  /* C++ and C23 provide bool, true and false. */
#elif !defined(__bool_true_false_are_defined) && !defined(bool)
#  if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
     /* _Bool is a built-in C99 keyword (avoids missing/broken SDK <stdbool.h>) */
#    define bool  _Bool
#    define true  1
#    define false 0
#    define __bool_true_false_are_defined 1
#  elif defined(_MSC_VER)
#    include <stdbool.h>
#  else
     typedef unsigned char bool;
#    define true  ((bool)1)
#    define false ((bool)0)
#    define __bool_true_false_are_defined 1
#  endif
#endif

#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ==========================================================================
 * 3. Compiler Dialect & Compile-Time Assertions
 * ========================================================================== */
#ifndef HPS_RESTRICT
#  if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#    define HPS_RESTRICT restrict
#  elif defined(_MSC_VER)
#    define HPS_RESTRICT __restrict
#  else
#    define HPS_RESTRICT
#  endif
#endif

#if defined(__cplusplus) || (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L))
#  define HPS_ZERO_INIT_  {}
#else
#  define HPS_ZERO_INIT_  { 0 }
#endif

#if defined(__GNUC__) || defined(__clang__)
#  define HPS_PACKED_PREFIX
#  define HPS_PACKED_SUFFIX __attribute__((__packed__))
#elif defined(__CC_ARM) && !defined(__clang__)
#  define HPS_PACKED_PREFIX __packed
#  define HPS_PACKED_SUFFIX
#elif defined(__ICCARM__) || defined(__IAR_SYSTEMS_ICC__)
#  define HPS_PACKED_PREFIX __packed
#  define HPS_PACKED_SUFFIX
#else
#  define HPS_PACKED_PREFIX
#  define HPS_PACKED_SUFFIX
#endif

HPS_STATIC_ASSERT(hps_bool_is_1_byte,   sizeof(bool) == 1u);
HPS_STATIC_ASSERT(hps_i8_is_1_byte,     sizeof(int8_t) == 1u);
HPS_STATIC_ASSERT(hps_u8_is_1_byte,     sizeof(uint8_t) == 1u);
HPS_STATIC_ASSERT(hps_i16_is_2_bytes,   sizeof(int16_t) == 2u);
HPS_STATIC_ASSERT(hps_u16_is_2_bytes,   sizeof(uint16_t) == 2u);
HPS_STATIC_ASSERT(hps_i32_is_4_bytes,   sizeof(int32_t) == 4u);
HPS_STATIC_ASSERT(hps_u32_is_4_bytes,   sizeof(uint32_t) == 4u);
HPS_STATIC_ASSERT(hps_i64_is_8_bytes,   sizeof(int64_t) == 8u);
HPS_STATIC_ASSERT(hps_u64_is_8_bytes,   sizeof(uint64_t) == 8u);
HPS_STATIC_ASSERT(hps_uptr_matches_ptr, sizeof(uintptr_t) == sizeof(void *));

/* ==========================================================================
 * 4. Bounds Helpers, Status Codes & Non-Owning Views
 * ========================================================================== */
#define HPS_ARR_LEN(arr_) (sizeof(arr_) / sizeof((arr_)[0]))

#ifndef HPS_STR_MAX_CAP
#  define HPS_STR_MAX_CAP   4095u
#endif
#ifndef HPS_VEC_MAX_CAP
#  define HPS_VEC_MAX_CAP   8192u
#endif

#define HPS_CT_CHECK_(cond_) (sizeof(char[(cond_) ? 1 : -1]))
#define HPS_CHECKED_CAP_(cap_, max_) \
    ((cap_) + 0u * HPS_CT_CHECK_(((cap_) > 0) && ((cap_) <= (max_))))
#define HPS_STR_LIT_CHECK_(cap_, lit_) \
    ((cap_) + 0u * HPS_CT_CHECK_(((cap_) > 0) && ((cap_) <= HPS_STR_MAX_CAP) && ((sizeof(lit_) - 1u) <= (size_t)(cap_))))

#ifdef __cplusplus
}
#endif

#endif /* HPS_COMMON_H */
