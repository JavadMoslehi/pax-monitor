#ifndef HPS_LOG_H
#define HPS_LOG_H

/*
 * hps_log.h -- Portable, zero-heap, multi-sink layered logger for HPS.
 *
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, zero SDK/libc vsnprintf coupling.
 *
 * Usage in any .c file:
 *   #define HPS_LOG_MOD  MOD_NET
 *   #include "hps/hps_log.h"
 *
 *   HPS_LOG_I("Connecting to %s:%u", ip, port);
 *   HPS_LOG_E("NetConnect failed: ret=%d", ret);
 *   HPS_LOG_HEX(HPS_LOG_LVL_DBG, "TX 0800", buf, len);
 */

#include <stdarg.h>
#include <stddef.h>

#if defined(__cplusplus)
 /* C++ provides native bool, true, false */
#elif !defined(__bool_true_false_are_defined) && !defined(bool)
#  if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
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

    /* ============================================================================
     * 1. Severity Levels
     * ============================================================================ */
#define HPS_LOG_LVL_NONE   0u
#define HPS_LOG_LVL_ERR    1u
#define HPS_LOG_LVL_WARN   2u
#define HPS_LOG_LVL_INFO   3u
#define HPS_LOG_LVL_DBG    4u
#define HPS_LOG_LVL_TRACE  5u

     /* ============================================================================
      * 2. Compile-Time Configuration (override via -D or before #include)
      * ============================================================================ */
#ifndef HPS_LOG_MAX_MODULES
#  define HPS_LOG_MAX_MODULES    32u
#endif

#ifndef HPS_LOG_MAX_SINKS
#  define HPS_LOG_MAX_SINKS      4u
#endif

#ifndef HPS_LOG_LINE_BUF_SIZE
#  define HPS_LOG_LINE_BUF_SIZE  384u
#endif

#ifndef HPS_LOG_COMPILE_LEVEL
#  ifdef RELEASE
#    define HPS_LOG_COMPILE_LEVEL HPS_LOG_LVL_NONE
#  else
#    define HPS_LOG_COMPILE_LEVEL HPS_LOG_LVL_TRACE
#  endif
#endif

#ifndef HPS_LOG_MOD
#  define HPS_LOG_MOD            0u
#endif

#ifndef HPS_LOG_FILE_EN
#  define HPS_LOG_FILE_EN        1
#endif

      /* ============================================================================
       * 3. Compiler Feature Detection (ISO C99+ Variadic Macros vs Strict ISO C89)
       * ============================================================================ */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define HPS_LOG_HAS_VA_MACROS  1
#  define HPS_LOG_FUNC_          __func__
#elif defined(__cplusplus) && (__cplusplus >= 201103L)
#  define HPS_LOG_HAS_VA_MACROS  1
#  define HPS_LOG_FUNC_          __func__
#elif defined(_MSC_VER) && (_MSC_VER >= 1400)
#  define HPS_LOG_HAS_VA_MACROS  1
#  define HPS_LOG_FUNC_          __FUNCTION__
#else
#  define HPS_LOG_HAS_VA_MACROS  0
#  if (defined(__GNUC__) || defined(__clang__)) && !defined(__STRICT_ANSI__)
#    define HPS_LOG_FUNC_        __func__
#  else
#    define HPS_LOG_FUNC_        ""
#  endif
#endif

       /* ============================================================================
        * 4. Per-Function Scope Override (zero memory, zero unused-var warnings)
        *    0 = forced OFF in this function
        *    1 = inherit file + module + global settings (default)
        *    2 = forced ON in this function (bypasses module & file mute)
        * ============================================================================ */
    enum { _hps_log_scope_ = 1 };
#define HPS_LOG_FUNC_OFF()  enum { _hps_log_scope_ = 0 }
#define HPS_LOG_FUNC_ON()   enum { _hps_log_scope_ = 2 }

    /* ============================================================================
     * 5. Pluggable Sink VTable & Platform Hooks
     * ============================================================================ */
    typedef void (*hps_log_write_fn)(const char* data, size_t len, void* ctx);
    typedef void (*hps_log_flush_fn)(void* ctx);
    typedef unsigned long (*hps_log_time_ms_fn)(void* ctx);
    typedef void (*hps_log_lock_fn)(bool lock, void* ctx);

    typedef struct hps_log_sink_s {
        hps_log_write_fn write;      /* required: output callback */
        hps_log_flush_fn flush;      /* optional: flush callback (may be NULL) */
        void* ctx;        /* opaque user context */
        unsigned char      max_level;  /* max severity accepted (e.g. WARN for flash) */
        bool               enabled;
    } hps_log_sink;

    typedef struct hps_log_hooks_s {
        hps_log_time_ms_fn time_ms;  /* optional: monotonic ms since boot */
        hps_log_lock_fn    lock;     /* optional: mutex lock/unlock for RTOS/Linux */
        void* ctx;
    } hps_log_hooks;

    /* ============================================================================
     * 6. Runtime Configuration & Core Engine API
     * ============================================================================ */
    void          hps_log_init(unsigned char default_mod_level);
    void          hps_log_set_hooks(const hps_log_hooks* hooks);
    void          hps_log_set_ansi_color(bool enabled);

    int           hps_log_add_sink(const hps_log_sink* sink);
    bool          hps_log_remove_sink(int sink_id);
    bool          hps_log_set_sink_level(int sink_id, unsigned char max_level);
    void          hps_log_flush_all(void);

    bool          hps_log_reg_module(unsigned int mod_id, const char* short_name, unsigned char level);
    void          hps_log_set_mod_level(unsigned int mod_id, unsigned char level);
    unsigned char hps_log_get_mod_level(unsigned int mod_id);
    void          hps_log_set_global_level(unsigned char level);
    unsigned char hps_log_get_global_level(void);

    bool          hps_log_should_emit(unsigned int mod_id, unsigned char level,
        int scope_en, int file_en);

    /* Internal emit entry points */
    void          hps_log_vemit(unsigned char level, unsigned int mod_id,
        const char* file, const char* func, long line,
        const char* fmt, va_list args);
    void          hps_log_emit(unsigned char level, unsigned int mod_id,
        const char* file, const char* func, long line,
        const char* fmt, ...);
    void          hps_log_hexdump(unsigned char level, unsigned int mod_id,
        const char* file, const char* func, long line,
        const char* title, const void* data, size_t len);

    /* Strict C89 currying entry point & compiled-out no-op sink */
    typedef void (*hps_log_curried_fn)(const char* fmt, ...);
    hps_log_curried_fn hps_log_at_(unsigned char level, unsigned int mod_id,
        const char* file, const char* func, long line,
        int scope_en, int file_en);
    void                 hps_log_noop_(const char* fmt, ...);

    /* ============================================================================
     * 7. Unified Public Logging Macros (Identical Call-Site in C89 and C99+)
     * ============================================================================ */
#if HPS_LOG_HAS_VA_MACROS
     /* --- ISO C99+ path: direct __VA_ARGS__ (reentrant, zero static state) --- */
#  define HPS_LOG_WRITE_(lvl_, mod_, ...) \
       do { \
           if (hps_log_should_emit((mod_), (lvl_), _hps_log_scope_, HPS_LOG_FILE_EN)) { \
               hps_log_emit((lvl_), (mod_), __FILE__, HPS_LOG_FUNC_, __LINE__, __VA_ARGS__); \
           } \
       } while (0)

#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_ERR
#    define HPS_LOG_E(...) HPS_LOG_WRITE_(HPS_LOG_LVL_ERR,   HPS_LOG_MOD, __VA_ARGS__)
#  else
#    define HPS_LOG_E(...) ((void)0)
#  endif
#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_WARN
#    define HPS_LOG_W(...) HPS_LOG_WRITE_(HPS_LOG_LVL_WARN,  HPS_LOG_MOD, __VA_ARGS__)
#  else
#    define HPS_LOG_W(...) ((void)0)
#  endif
#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_INFO
#    define HPS_LOG_I(...) HPS_LOG_WRITE_(HPS_LOG_LVL_INFO,  HPS_LOG_MOD, __VA_ARGS__)
#  else
#    define HPS_LOG_I(...) ((void)0)
#  endif
#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_DBG
#    define HPS_LOG_D(...) HPS_LOG_WRITE_(HPS_LOG_LVL_DBG,   HPS_LOG_MOD, __VA_ARGS__)
#  else
#    define HPS_LOG_D(...) ((void)0)
#  endif
#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_TRACE
#    define HPS_LOG_T(...) HPS_LOG_WRITE_(HPS_LOG_LVL_TRACE, HPS_LOG_MOD, __VA_ARGS__)
#  else
#    define HPS_LOG_T(...) ((void)0)
#  endif

#else
     /* --- Strict ISO C89 path: function-pointer currying (no __VA_ARGS__) --- */
#  define HPS_LOG_CURRY_(lvl_) \
       hps_log_at_((lvl_), HPS_LOG_MOD, __FILE__, HPS_LOG_FUNC_, __LINE__, _hps_log_scope_, HPS_LOG_FILE_EN)

#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_ERR
#    define HPS_LOG_E HPS_LOG_CURRY_(HPS_LOG_LVL_ERR)
#  else
#    define HPS_LOG_E 1 ? (void)0 : hps_log_noop_
#  endif
#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_WARN
#    define HPS_LOG_W HPS_LOG_CURRY_(HPS_LOG_LVL_WARN)
#  else
#    define HPS_LOG_W 1 ? (void)0 : hps_log_noop_
#  endif
#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_INFO
#    define HPS_LOG_I HPS_LOG_CURRY_(HPS_LOG_LVL_INFO)
#  else
#    define HPS_LOG_I 1 ? (void)0 : hps_log_noop_
#  endif
#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_DBG
#    define HPS_LOG_D HPS_LOG_CURRY_(HPS_LOG_LVL_DBG)
#  else
#    define HPS_LOG_D 1 ? (void)0 : hps_log_noop_
#  endif
#  if HPS_LOG_COMPILE_LEVEL >= HPS_LOG_LVL_TRACE
#    define HPS_LOG_T HPS_LOG_CURRY_(HPS_LOG_LVL_TRACE)
#  else
#    define HPS_LOG_T 1 ? (void)0 : hps_log_noop_
#  endif
#endif

/* Multi-line canonical hex + ASCII dump (identical in C89 and C99+) */
#if HPS_LOG_COMPILE_LEVEL > HPS_LOG_LVL_NONE
#  define HPS_LOG_HEX(lvl_, title_, data_, len_) \
       do { \
           if (((lvl_) <= HPS_LOG_COMPILE_LEVEL) && \
               hps_log_should_emit(HPS_LOG_MOD, (lvl_), _hps_log_scope_, HPS_LOG_FILE_EN)) { \
               hps_log_hexdump((lvl_), HPS_LOG_MOD, __FILE__, HPS_LOG_FUNC_, __LINE__, \
                               (title_), (data_), (size_t)(len_)); \
           } \
       } while (0)
#else
#  define HPS_LOG_HEX(lvl_, title_, data_, len_) ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif /* HPS_LOG_H */
