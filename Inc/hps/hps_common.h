#ifndef HPS_COMMON_H
#define HPS_COMMON_H

/*
 * hps_common.h -- High Performance & Security (HPS) portable C foundation.
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, zero SDK/libc header coupling.
 */

#include "hps/base/hps_stddef.h"

/* ==========================================================================
 * 1. Portable Boolean (C89..C23 & C++98..C++23)
 * ========================================================================== */
#if defined(__cplusplus)
  /* C++ provides native bool, true, false */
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

/* ==========================================================================
 * 2. Portable Fixed-Width Integers (C89..C23 & C++98..C++23, freestanding)
 * ========================================================================== */
#if !defined(_STDINT_H) && !defined(_STDINT_H_) && !defined(__stdint_h) && \
    !defined(_MSC_STDINT_H_DEFINED) && !defined(HPS_STDINT_DEFINED)
#  define HPS_STDINT_DEFINED 1

#  if (defined(__cplusplus) && (__cplusplus >= 201103L)) || \
      (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L) && !defined(__arm__)) || \
      (defined(_MSC_VER) && (_MSC_VER >= 1600))
#    include <stdint.h>
#  else
     /* 8-bit exact-width */
#    if defined(__INT8_TYPE__) && defined(__UINT8_TYPE__)
       typedef __INT8_TYPE__   int8_t;
       typedef __UINT8_TYPE__  uint8_t;
#    else
       typedef signed char     int8_t;
       typedef unsigned char   uint8_t;
#    endif

     /* 16-bit exact-width */
#    if defined(__INT16_TYPE__) && defined(__UINT16_TYPE__)
       typedef __INT16_TYPE__  int16_t;
       typedef __UINT16_TYPE__ uint16_t;
#    elif defined(__SHRT_MAX__) && (__SHRT_MAX__ != 32767)
       typedef signed int      int16_t;
       typedef unsigned int    uint16_t;
#    else
       typedef signed short    int16_t;
       typedef unsigned short  uint16_t;
#    endif

     /* 32-bit exact-width */
#    if defined(__INT32_TYPE__) && defined(__UINT32_TYPE__)
       typedef __INT32_TYPE__  int32_t;
       typedef __UINT32_TYPE__ uint32_t;
#    elif defined(__INT_MAX__) && (__INT_MAX__ == 32767)
       typedef signed long     int32_t;
       typedef unsigned long   uint32_t;
#    else
       typedef signed int      int32_t;
       typedef unsigned int    uint32_t;
#    endif

     /* 64-bit exact-width */
#    if defined(__INT64_TYPE__) && defined(__UINT64_TYPE__)
       typedef __INT64_TYPE__  int64_t;
       typedef __UINT64_TYPE__ uint64_t;
#    elif defined(_MSC_VER)
       typedef signed __int64   int64_t;
       typedef unsigned __int64 uint64_t;
#    elif (defined(__LONG_MAX__) && (__LONG_MAX__ > 2147483647L)) || defined(__LP64__)
       typedef signed long     int64_t;
       typedef unsigned long   uint64_t;
#    else
#      if defined(__GNUC__) || defined(__clang__)
         __extension__ typedef signed long long   int64_t;
         __extension__ typedef unsigned long long uint64_t;
#      else
         typedef signed long long   int64_t;
         typedef unsigned long long uint64_t;
#      endif
#    endif

     /* Minimum-width & fast types */
     typedef int8_t   int_least8_t;
     typedef uint8_t  uint_least8_t;
     typedef int16_t  int_least16_t;
     typedef uint16_t uint_least16_t;
     typedef int32_t  int_least32_t;
     typedef uint32_t uint_least32_t;
     typedef int64_t  int_least64_t;
     typedef uint64_t uint_least64_t;

     typedef int8_t   int_fast8_t;
     typedef uint8_t  uint_fast8_t;
     typedef int32_t  int_fast16_t;
     typedef uint32_t uint_fast16_t;
     typedef int32_t  int_fast32_t;
     typedef uint32_t uint_fast32_t;
     typedef int64_t  int_fast64_t;
     typedef uint64_t uint_fast64_t;

     /* Pointer-sized & max-width integer types */
#    if defined(__INTPTR_TYPE__) && defined(__UINTPTR_TYPE__)
       typedef __INTPTR_TYPE__  intptr_t;
       typedef __UINTPTR_TYPE__ uintptr_t;
#    elif defined(_WIN64) || defined(__LP64__) || defined(__x86_64__) || defined(__aarch64__)
       typedef int64_t          intptr_t;
       typedef uint64_t         uintptr_t;
#    else
       typedef int32_t          intptr_t;
       typedef uint32_t         uintptr_t;
#    endif

     typedef int64_t  intmax_t;
     typedef uint64_t uintmax_t;

     /* Exact-width limit macros (strict C89 & C++98 safe) */
#    ifndef INT8_MIN
#      define INT8_MIN   (-128)
#    endif
#    ifndef INT8_MAX
#      define INT8_MAX   127
#    endif
#    ifndef UINT8_MAX
#      define UINT8_MAX  255u
#    endif
#    ifndef INT16_MIN
#      define INT16_MIN  (-32768)
#    endif
#    ifndef INT16_MAX
#      define INT16_MAX  32767
#    endif
#    ifndef UINT16_MAX
#      define UINT16_MAX 65535u
#    endif
#    ifndef INT32_MIN
#      define INT32_MIN  (-2147483647 - 1)
#    endif
#    ifndef INT32_MAX
#      define INT32_MAX  2147483647
#    endif
#    ifndef UINT32_MAX
#      define UINT32_MAX 4294967295u
#    endif
#    ifndef UINT64_MAX
#      define UINT64_MAX (~(uint64_t)0u)
#    endif
#    ifndef INT64_MAX
#      define INT64_MAX  ((int64_t)(UINT64_MAX >> 1))
#    endif
#    ifndef INT64_MIN
#      define INT64_MIN  (-INT64_MAX - 1)
#    endif
#    ifndef SIZE_MAX
#      define SIZE_MAX   ((size_t)-1)
#    endif

     /* Integer constant macros */
#    ifndef INT8_C
#      define INT8_C(v)   (v)
#    endif
#    ifndef UINT8_C
#      define UINT8_C(v)  (v ## U)
#    endif
#    ifndef INT16_C
#      define INT16_C(v)  (v)
#    endif
#    ifndef UINT16_C
#      define UINT16_C(v) (v ## U)
#    endif
#    ifndef INT32_C
#      define INT32_C(v)  (v)
#    endif
#    ifndef UINT32_C
#      define UINT32_C(v) (v ## U)
#    endif
#    ifndef INT64_C
#      if defined(_MSC_VER)
#        define INT64_C(v)  (v ## i64)
#        define UINT64_C(v) (v ## ui64)
#      elif (defined(__LONG_MAX__) && (__LONG_MAX__ > 2147483647L)) || defined(__LP64__)
#        define INT64_C(v)  (v ## L)
#        define UINT64_C(v) (v ## UL)
#      else
#        define INT64_C(v)  ((int64_t)(v))
#        define UINT64_C(v) ((uint64_t)(v))
#      endif
#    endif
#  endif
#endif /* HPS_STDINT_DEFINED */

#ifdef __cplusplus
extern "C" {
#endif

/* ==========================================================================
 * 3. Compiler Dialect & Compile-Time Assertions
 * ========================================================================== */
#ifndef HPS_STATIC_INLINE
#  if defined(__cplusplus) || (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L))
#    define HPS_STATIC_INLINE static inline
#  elif defined(_MSC_VER)
#    define HPS_STATIC_INLINE static __inline
#  elif defined(__GNUC__) || defined(__clang__)
#    define HPS_STATIC_INLINE static __inline__
#  else
#    define HPS_STATIC_INLINE static
#  endif
#endif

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

#if defined(__cplusplus) && (__cplusplus >= 201103L)
#  define HPS_STATIC_ASSERT(name_, cond_) static_assert((cond_), #name_)
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#  define HPS_STATIC_ASSERT(name_, cond_) _Static_assert((cond_), #name_)
#else
#  define HPS_STATIC_ASSERT(name_, cond_) \
       typedef char hps_static_assert_##name_[(cond_) ? 1 : -1]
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

typedef enum hps_status_e {
    HPS_OK = 0,
    HPS_ERR_NULL_ARG,
    HPS_ERR_OVERFLOW,         /* input exceeds container capacity */
    HPS_ERR_UNDERFLOW,        /* pop/front/back on empty container */
    HPS_ERR_OUT_OF_RANGE,     /* index >= length */
    HPS_ERR_POLICY_VIOLATION, /* character or element rejected by policy */
    HPS_ERR_EXACT_LEN,        /* assign_exact length != capacity */
    HPS_ERR_CORRUPT_STATE,    /* length > capacity or inconsistent invariant */
    HPS_ERR_INVALID_ARG,      /* invalid non-NULL argument or contract violation */
    HPS_ERR_INVALID_STATE,    /* operation not permitted in current state */
    HPS_ERR_UNSUPPORTED,      /* optional operation not provided by backend */
    HPS_ERR_BUSY,             /* non-blocking lock/resource currently held */
    HPS_ERR_FAULTED           /* object quarantined after critical unlock failure */
} hps_status_t;
typedef hps_status_t hps_status;


#define HPS_NPOS ((size_t)-1)

typedef struct hps_str_view_s {
    const char *data;
    size_t      length;
} hps_str_view;

typedef struct hps_bytes_view_s {
    const uint8_t *data;
    size_t         length;
} hps_bytes_view;

HPS_STATIC_INLINE hps_str_view hps_str_view_make(const char *data, size_t length) {
    hps_str_view v;
    v.data   = data ? data : "";
    v.length = data ? length : 0u;
    return v;
}

HPS_STATIC_INLINE hps_bytes_view hps_bytes_view_make(const uint8_t *data, size_t length) {
    hps_bytes_view v;
    v.data   = data;
    v.length = data ? length : 0u;
    return v;
}

#if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define HPS_STR_VIEW_LIT(lit_) ((hps_str_view){ .data = (lit_), .length = sizeof(lit_) - 1u })
#endif

void hps_secure_zero(void *ptr, size_t len);

#ifdef __cplusplus
}
#endif


/* ==========================================================================
 * 5. Freestanding Memory Operations (Zero string.h / libc dependency)
 * ========================================================================== */
#if defined(__GNUC__) || defined(__clang__)
#  define HPS_MEM_INLINE static __inline__ __attribute__((unused))
#elif defined(_MSC_VER)
#  define HPS_MEM_INLINE static __inline
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define HPS_MEM_INLINE static inline
#else
#  define HPS_MEM_INLINE static
#endif

HPS_MEM_INLINE void *hps_memset(void *dst, int c, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    unsigned char val = (unsigned char)c;
    size_t i;
    if (!d) return dst;
    for (i = 0u; i < n; ++i) d[i] = val;
    return dst;
}

HPS_MEM_INLINE void *hps_memcpy(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    size_t i;
    if (!d || !s || d == s) return dst;
    for (i = 0u; i < n; ++i) d[i] = s[i];
    return dst;
}

HPS_MEM_INLINE void *hps_memmove(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    size_t i;
    if (!d || !s || d == s || n == 0u) return dst;
    if (d < s) {
        for (i = 0u; i < n; ++i) d[i] = s[i];
    } else {
        for (i = n; i > 0u; --i) d[i - 1u] = s[i - 1u];
    }
    return dst;
}

HPS_MEM_INLINE int hps_memcmp(const void *lhs, const void *rhs, size_t n) {
    const unsigned char *a = (const unsigned char *)lhs;
    const unsigned char *b = (const unsigned char *)rhs;
    size_t i;
    if (a == b || n == 0u) return 0;
    if (!a) return -1;
    if (!b) return 1;
    for (i = 0u; i < n; ++i) {
        if (a[i] != b[i]) return (int)a[i] - (int)b[i];
    }
    return 0;
}

#endif /* HPS_COMMON_H */
