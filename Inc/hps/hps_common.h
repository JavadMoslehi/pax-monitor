#ifndef HPS_COMMON_H
#define HPS_COMMON_H

/*
 * hps_common.h -- High Performance & Security (HPS) portable C foundation.
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, zero SDK/domain coupling.
 */

#include <stddef.h>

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

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Portable static inline, restrict & zero-init -------------------- */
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

/* ---- Portable packed qualifiers (for binary persistence layouts) ----- */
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

/* ---- Compile-time assertions (C89..C23 & C++) ------------------------ */
#if defined(__cplusplus) && (__cplusplus >= 201103L)
#  define HPS_STATIC_ASSERT(name_, cond_) static_assert((cond_), #name_)
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#  define HPS_STATIC_ASSERT(name_, cond_) _Static_assert((cond_), #name_)
#else
#  define HPS_STATIC_ASSERT(name_, cond_) \
       typedef char hps_static_assert_##name_[(cond_) ? 1 : -1]
#endif

HPS_STATIC_ASSERT(hps_bool_is_1_byte, sizeof(bool) == 1u);

/* Compile-time array element count */
#define HPS_ARR_LEN(arr_) (sizeof(arr_) / sizeof((arr_)[0]))

/* Hard sanity limits (override with -D if a project needs larger bounds) */
#ifndef HPS_STR_MAX_CAP
#  define HPS_STR_MAX_CAP   4095u
#endif
#ifndef HPS_VEC_MAX_CAP
#  define HPS_VEC_MAX_CAP   8192u
#endif

/* Compile-time capacity & literal-fit validators (zero runtime cost) */
#define HPS_CT_CHECK_(cond_) (sizeof(char[(cond_) ? 1 : -1]))
#define HPS_CHECKED_CAP_(cap_, max_) \
    ((cap_) + 0u * HPS_CT_CHECK_(((cap_) > 0) && ((cap_) <= (max_))))
#define HPS_STR_LIT_CHECK_(cap_, lit_) \
    ((cap_) + 0u * HPS_CT_CHECK_(((cap_) > 0) && ((cap_) <= HPS_STR_MAX_CAP) && ((sizeof(lit_) - 1u) <= (size_t)(cap_))))

/* ---- Unified status codes (no _t suffix: hps_ namespace is unique) --- */
typedef enum hps_status_e {
    HPS_OK = 0,
    HPS_ERR_NULL_ARG,
    HPS_ERR_OVERFLOW,         /* input exceeds container capacity */
    HPS_ERR_UNDERFLOW,        /* pop/front/back on empty container */
    HPS_ERR_OUT_OF_RANGE,     /* index >= length */
    HPS_ERR_POLICY_VIOLATION, /* character or element rejected by policy */
    HPS_ERR_EXACT_LEN,        /* assign_exact length != capacity */
    HPS_ERR_CORRUPT_STATE     /* length > capacity or missing NUL */
} hps_status;

#define HPS_NPOS ((size_t)-1)

/* Non-owning read-only views (zero-copy interop across any container size) */
typedef struct hps_str_view_s {
    const char *data;
    size_t      length;
} hps_str_view;

typedef struct hps_bytes_view_s {
    const unsigned char *data;
    size_t               length;
} hps_bytes_view;

/* C89/C99/C++ safe view constructors */
HPS_STATIC_INLINE hps_str_view hps_str_view_make(const char *data, size_t length) {
    hps_str_view v;
    v.data   = data ? data : "";
    v.length = data ? length : 0u;
    return v;
}

HPS_STATIC_INLINE hps_bytes_view hps_bytes_view_make(const unsigned char *data, size_t length) {
    hps_bytes_view v;
    v.data   = data;
    v.length = data ? length : 0u;
    return v;
}

#if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define HPS_STR_VIEW_LIT(lit_) ((hps_str_view){ .data = (lit_), .length = sizeof(lit_) - 1u })
#endif

/* Volatile memory wipe (prevents dead-store elimination on sensitive data) */
void hps_secure_zero(void *ptr, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* HPS_COMMON_H */
