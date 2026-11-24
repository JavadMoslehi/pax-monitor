#ifndef _DEBUG_H
#define _DEBUG_H

/*
 * Debug.h — Dual-standard (ISO C89 strict + ISO C99+) layered logging system.
 *
 * Controls:
 *  1) Module bitmask  : LOG_MOD_* + LOG_ACTIVE_MASK (compile-time & runtime)
 *  2) Severity level  : LOG_LVL_ERR..LOG_LVL_TRACE  (compile-time & runtime)
 *  3) Per-file toggle : #undef LOG_FILE_EN / #define LOG_FILE_EN 0
 *  4) Per-func toggle : LOG_FUNC_OFF(); / LOG_FUNC_ON(); at top of function
 *
 * Auto-detects C99+ variadic macros (__VA_ARGS__) vs. strict ISO C89 currying
 * (function pointer returned by debug_log_at), exposing the EXACT SAME API:
 *   LOG_INIT();
 *   LOG_ERR(LOG_MOD_NET, "connect failed: ret=%d", ret);
 *   LOG_DBG(LOG_MOD_ECD, "stan=%d", stan);
 *   LOG_MARK(LOG_MOD_NET);
 *   LOG_HEX(LOG_MOD_ECD, "TX 0800", buf, len);
 */

#include <stdarg.h>
#include <stddef.h>

#if defined(__cplusplus)
  /* C++ built-in bool */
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

#include "../Inc/Version.h"
#include "../Inc/CommonTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DEBUG_MAXIMUM_LENGTH_BUFFER 2048

/* ============================================================================
 * 1. Compiler Feature Detection (ISO C99+ Variadic Macros vs Strict ISO C89)
 * ============================================================================ */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define DEBUG_HAS_VA_MACROS 1
#  define DEBUG_FUNC_NAME     __func__
#elif defined(__cplusplus) && (__cplusplus >= 201103L)
#  define DEBUG_HAS_VA_MACROS 1
#  define DEBUG_FUNC_NAME     __func__
#elif defined(_MSC_VER) && (_MSC_VER >= 1400)
#  define DEBUG_HAS_VA_MACROS 1
#  define DEBUG_FUNC_NAME     __FUNCTION__
#else
#  define DEBUG_HAS_VA_MACROS 0
#  if (defined(__GNUC__) || defined(__clang__)) && !defined(__STRICT_ANSI__)
#    define DEBUG_FUNC_NAME   __func__
#  else
#    define DEBUG_FUNC_NAME   ""
#  endif
#endif

/* ============================================================================
 * 2. Severity Levels
 * ============================================================================ */
#define LOG_LVL_NONE   0u
#define LOG_LVL_ERR    1u
#define LOG_LVL_WARN   2u
#define LOG_LVL_INFO   3u
#define LOG_LVL_DBG    4u
#define LOG_LVL_TRACE  5u

/* ============================================================================
 * 3. Module Bitmask (32 independent layers)
 * ============================================================================ */
#define LOG_MOD_APP       (1u << 0)
#define LOG_MOD_NET       (1u << 1)
#define LOG_MOD_GPRS      (1u << 2)
#define LOG_MOD_WIFI      (1u << 3)
#define LOG_MOD_SSL       (1u << 4)
#define LOG_MOD_ECD       (1u << 5)
#define LOG_MOD_ISO       (1u << 6)
#define LOG_MOD_TXN       (1u << 7)
#define LOG_MOD_CUSTOMER  (1u << 8)
#define LOG_MOD_TERMINAL  (1u << 9)
#define LOG_MOD_TERM_CHG  (1u << 10)
#define LOG_MOD_MGMT      (1u << 11)
#define LOG_MOD_CONFIG    (1u << 12)
#define LOG_MOD_EVENT     (1u << 13)
#define LOG_MOD_RECEIPT   (1u << 14)
#define LOG_MOD_DEMO_RCPT (1u << 15)
#define LOG_MOD_PRINTER   (1u << 16)
#define LOG_MOD_CARD      (1u << 17)
#define LOG_MOD_TLV       (1u << 18)
#define LOG_MOD_TMS       (1u << 19)
#define LOG_MOD_FILE      (1u << 20)
#define LOG_MOD_BATTERY   (1u << 21)
#define LOG_MOD_UI        (1u << 22)
#define LOG_MOD_ALL       0xFFFFFFFFu

/* ============================================================================
 * 4. Master Build Configuration (single switchboard for the entire project)
 * ============================================================================ */
#ifndef RELEASE
#  define DEBUG_LEVEL
#  define COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
#  define LOG_GLOBAL_LEVEL  LOG_LVL_DBG
#  define LOG_ACTIVE_MASK   ( \
        LOG_MOD_APP      | \
        LOG_MOD_NET      | \
        LOG_MOD_GPRS     | \
        LOG_MOD_WIFI     | \
        LOG_MOD_SSL      | \
        LOG_MOD_ECD      | \
        LOG_MOD_TERM_CHG | \
        LOG_MOD_CONFIG   )
#else
#  define LOG_GLOBAL_LEVEL  LOG_LVL_NONE
#  define LOG_ACTIVE_MASK   0u
#endif

/* Per-file override: put "#undef LOG_FILE_EN" / "#define LOG_FILE_EN 0" at top of a .c file */
#ifndef LOG_FILE_EN
#  define LOG_FILE_EN 1
#endif

/* Per-function override: put LOG_FUNC_OFF(); or LOG_FUNC_ON(); at top of any function */
enum { _log_scope_en_ = 1 };
#define LOG_FUNC_OFF()  enum { _log_scope_en_ = 0 }
#define LOG_FUNC_ON()   enum { _log_scope_en_ = 2 }

/* ============================================================================
 * 5. Runtime Control & Core Functions (implemented in Src/Debug.c, C89 clean)
 * ============================================================================ */
void          log_init(void);
void          log_set_mask(unsigned int mask);
unsigned int  log_get_mask(void);
void          log_enable_mod(unsigned int mod);
void          log_disable_mod(unsigned int mod);
void          log_set_level(unsigned char level);
unsigned char log_get_level(void);
bool          log_is_enabled(unsigned int mod, unsigned char level);

void debug_log_v(unsigned char level, const char* file, const char* func, long line,
                 const char* title, const char* fmt, va_list args);
void debug_log_emit(unsigned char level, const char* file, const char* func, long line,
                    const char* fmt, ...);
void debug_log_hex(unsigned char level, const char* file, const char* func, long line,
                   const char* title, const void* data, size_t len);

/* Strict C89 currying entry point & RELEASE no-op sink */
typedef void (*debug_log_fn_t)(unsigned int mod, const char* fmt, ...);
debug_log_fn_t debug_log_at(unsigned char level, const char* file, const char* func,
                            long line, int scope_en, int file_en);
void           debug_log_noop(unsigned int mod, const char* fmt, ...);

/* Legacy-compatible wrapper (const-correct; retained for backward compatibility) */
void debug_sendToPort(bool debugLevel, const char* thisFile, const char* thisFunction,
                      long thisLine, const char* title, const char* description, ...);

/* ============================================================================
 * 6. Unified Public Logging Macros (Auto C99+ Variadic / Strict C89 Currying)
 * ============================================================================ */
#ifndef RELEASE
#  define LOG_INIT() log_init()

#  define LOG_CHECK_(mod, lvl) \
       ((_log_scope_en_ == 2) || \
        ((_log_scope_en_ == 1) && (LOG_FILE_EN) && ((lvl) <= LOG_GLOBAL_LEVEL) && log_is_enabled((mod), (lvl))))

#  if DEBUG_HAS_VA_MACROS
     /* --- ISO C99+ path: direct __VA_ARGS__ (reentrant, zero static context) --- */
#    define LOG_WRITE_(mod, lvl, ...) \
         do { \
             if (LOG_CHECK_((mod), (lvl))) { \
                 debug_log_emit((lvl), __FILE__, DEBUG_FUNC_NAME, __LINE__, __VA_ARGS__); \
             } \
         } while (0)

#    define LOG_ERR(mod, ...)   LOG_WRITE_((mod), LOG_LVL_ERR,   __VA_ARGS__)
#    define LOG_WARN(mod, ...)  LOG_WRITE_((mod), LOG_LVL_WARN,  __VA_ARGS__)
#    define LOG_INFO(mod, ...)  LOG_WRITE_((mod), LOG_LVL_INFO,  __VA_ARGS__)
#    define LOG_DBG(mod, ...)   LOG_WRITE_((mod), LOG_LVL_DBG,   __VA_ARGS__)
#    define LOG_TRACE(mod, ...) LOG_WRITE_((mod), LOG_LVL_TRACE, __VA_ARGS__)
#  else
     /* --- Strict ISO C89 path: function-pointer currying (no __VA_ARGS__ needed) --- */
#    define LOG_ERR   debug_log_at(LOG_LVL_ERR,   __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#    define LOG_WARN  debug_log_at(LOG_LVL_WARN,  __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#    define LOG_INFO  debug_log_at(LOG_LVL_INFO,  __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#    define LOG_DBG   debug_log_at(LOG_LVL_DBG,   __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#    define LOG_TRACE debug_log_at(LOG_LVL_TRACE, __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#  endif

#  define LOG_MARK(mod) \
       do { \
           if (LOG_CHECK_((mod), LOG_LVL_DBG)) { \
               debug_log_emit(LOG_LVL_DBG, __FILE__, DEBUG_FUNC_NAME, __LINE__, ""); \
           } \
       } while (0)

#  define LOG_HEX(mod, title, data, len) \
       do { \
           if (LOG_CHECK_((mod), LOG_LVL_DBG)) { \
               debug_log_hex(LOG_LVL_DBG, __FILE__, DEBUG_FUNC_NAME, __LINE__, (title), (data), (size_t)(len)); \
           } \
       } while (0)
#else
#  define LOG_INIT()                      ((void)0)
#  define LOG_MARK(mod)                   ((void)0)
#  define LOG_HEX(mod, title, data, len)  ((void)0)
#  if DEBUG_HAS_VA_MACROS
#    define LOG_ERR(mod, ...)             ((void)0)
#    define LOG_WARN(mod, ...)            ((void)0)
#    define LOG_INFO(mod, ...)            ((void)0)
#    define LOG_DBG(mod, ...)             ((void)0)
#    define LOG_TRACE(mod, ...)           ((void)0)
#  else
#    define LOG_ERR                       1 ? (void)0 : debug_log_noop
#    define LOG_WARN                      1 ? (void)0 : debug_log_noop
#    define LOG_INFO                      1 ? (void)0 : debug_log_noop
#    define LOG_DBG                       1 ? (void)0 : debug_log_noop
#    define LOG_TRACE                     1 ? (void)0 : debug_log_noop
#  endif
#endif

/* ============================================================================
 * 7. Legacy Module Value Aliases (for dateTime_debug / tlv_debug / old #ifdefs)
 * ============================================================================ */
#define DEBUG_LEVEL_ON_BATTERY_VALUE           log_is_enabled(LOG_MOD_BATTERY,   LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_NET_VALUE               log_is_enabled(LOG_MOD_NET,       LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_WIFI_VALUE              log_is_enabled(LOG_MOD_WIFI,      LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_NET_WIRELESS_VALUE      log_is_enabled(LOG_MOD_GPRS,      LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_NET_SSL_VALUE           log_is_enabled(LOG_MOD_SSL,       LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_PICC_READER_VALUE       log_is_enabled(LOG_MOD_CARD,      LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_KAHROBA_VALUE           log_is_enabled(LOG_MOD_CARD,      LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_ISO8583_VALUE           log_is_enabled(LOG_MOD_ISO,       LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_RECIEPT_VALUE           log_is_enabled(LOG_MOD_RECEIPT,   LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE      log_is_enabled(LOG_MOD_DEMO_RCPT, LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_PAPER_RECIEPT_VALUE     log_is_enabled(LOG_MOD_RECEIPT,   LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_TRANSACTION_VALUE       log_is_enabled(LOG_MOD_TXN,       LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_CUSTOMER_VALUE          log_is_enabled(LOG_MOD_CUSTOMER,  LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_PRINTER_VALUE           log_is_enabled(LOG_MOD_PRINTER,   LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE log_is_enabled(LOG_MOD_TERM_CHG,  LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_DO_MANAGEMENT_VALUE     log_is_enabled(LOG_MOD_MGMT,      LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_TMS_VALUE               log_is_enabled(LOG_MOD_TMS,       LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE   log_is_enabled(LOG_MOD_FILE,      LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_DATE_TIME_VALUE         log_is_enabled(LOG_MOD_TERMINAL,  LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE   log_is_enabled(LOG_MOD_CONFIG,    LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE  log_is_enabled(LOG_MOD_EVENT,     LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_TERMINAL_VALUE          log_is_enabled(LOG_MOD_TERMINAL,  LOG_LVL_DBG)
#define DEBUG_LEVEL_ON_TLV_VALUE               log_is_enabled(LOG_MOD_TLV,       LOG_LVL_DBG)

#ifdef __cplusplus
}
#endif

#endif /* !_DEBUG_H */
