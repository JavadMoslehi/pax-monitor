#ifndef _DEBUG_H
#define _DEBUG_H

/*
 * Debug.h -- PAX Monitor logging facade mounted on top of hps_log.
 *
 * Standards : Strict ISO C89/C90 through C23 & C++11+.
 * Engine    : Inc/hps/hps_log.h + Src/hps/hps_log.c (multi-sink, per-module
 *             severity levels, zero-heap bounded micro-formatter, C89/C99 dual API).
 *
 * You can use either:
 *   1) Existing PAX Monitor macros:
 *        LOG_INIT();
 *        LOG_ERR(LOG_MOD_NET, "NetConnect failed: ret=%d", ret);
 *        LOG_INFO(LOG_MOD_ECD, "0800 OK, TID=%s", tid);
 *        LOG_DBG(LOG_MOD_WIFI, "rssi=%d", rssi);
 *        LOG_MARK(LOG_MOD_NET);
 *        LOG_HEX(LOG_MOD_ECD, "TX 0800", buf, len);
 *   2) Or native hps_log per-file macros in new/refactored files:
 *        #define HPS_LOG_MOD  LOG_ID_NET
 *        #include "Debug.h"
 *        HPS_LOG_I("Connecting to %s:%u", ip, port);
 */

#include <stdarg.h>
#include <stddef.h>
#include "hps/hps_log.h"
#include "../Inc/Version.h"
#include "../Inc/CommonTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DEBUG_MAXIMUM_LENGTH_BUFFER  HPS_LOG_LINE_BUF_SIZE

/* ============================================================================
 * 1. Compiler Detection & Severity Levels (delegated to hps_log.h)
 * ============================================================================ */
#define DEBUG_HAS_VA_MACROS  HPS_LOG_HAS_VA_MACROS
#define DEBUG_FUNC_NAME      HPS_LOG_FUNC_

#define LOG_LVL_NONE         HPS_LOG_LVL_NONE
#define LOG_LVL_ERR          HPS_LOG_LVL_ERR
#define LOG_LVL_WARN         HPS_LOG_LVL_WARN
#define LOG_LVL_INFO         HPS_LOG_LVL_INFO
#define LOG_LVL_DBG          HPS_LOG_LVL_DBG
#define LOG_LVL_TRACE        HPS_LOG_LVL_TRACE

/* ============================================================================
 * 2. Module IDs (for hps_log) & Bitmask Aliases (for legacy LOG_MOD_* calls)
 * ============================================================================ */
enum {
	LOG_ID_APP       = 0u,
	LOG_ID_NET       = 1u,
	LOG_ID_GPRS      = 2u,
	LOG_ID_WIFI      = 3u,
	LOG_ID_SSL       = 4u,
	LOG_ID_ECD       = 5u,
	LOG_ID_ISO       = 6u,
	LOG_ID_TXN       = 7u,
	LOG_ID_CUSTOMER  = 8u,
	LOG_ID_TERMINAL  = 9u,
	LOG_ID_TERM_CHG  = 10u,
	LOG_ID_MGMT      = 11u,
	LOG_ID_CONFIG    = 12u,
	LOG_ID_EVENT     = 13u,
	LOG_ID_RECEIPT   = 14u,
	LOG_ID_DEMO_RCPT = 15u,
	LOG_ID_PRINTER   = 16u,
	LOG_ID_CARD      = 17u,
	LOG_ID_TLV       = 18u,
	LOG_ID_TMS       = 19u,
	LOG_ID_FILE      = 20u,
	LOG_ID_BATTERY   = 21u,
	LOG_ID_UI        = 22u,
	LOG_ID_COUNT     = 23u
};

#define LOG_MOD_APP       (1u << LOG_ID_APP)
#define LOG_MOD_NET       (1u << LOG_ID_NET)
#define LOG_MOD_GPRS      (1u << LOG_ID_GPRS)
#define LOG_MOD_WIFI      (1u << LOG_ID_WIFI)
#define LOG_MOD_SSL       (1u << LOG_ID_SSL)
#define LOG_MOD_ECD       (1u << LOG_ID_ECD)
#define LOG_MOD_ISO       (1u << LOG_ID_ISO)
#define LOG_MOD_TXN       (1u << LOG_ID_TXN)
#define LOG_MOD_CUSTOMER  (1u << LOG_ID_CUSTOMER)
#define LOG_MOD_TERMINAL  (1u << LOG_ID_TERMINAL)
#define LOG_MOD_TERM_CHG  (1u << LOG_ID_TERM_CHG)
#define LOG_MOD_MGMT      (1u << LOG_ID_MGMT)
#define LOG_MOD_CONFIG    (1u << LOG_ID_CONFIG)
#define LOG_MOD_EVENT     (1u << LOG_ID_EVENT)
#define LOG_MOD_RECEIPT   (1u << LOG_ID_RECEIPT)
#define LOG_MOD_DEMO_RCPT (1u << LOG_ID_DEMO_RCPT)
#define LOG_MOD_PRINTER   (1u << LOG_ID_PRINTER)
#define LOG_MOD_CARD      (1u << LOG_ID_CARD)
#define LOG_MOD_TLV       (1u << LOG_ID_TLV)
#define LOG_MOD_TMS       (1u << LOG_ID_TMS)
#define LOG_MOD_FILE      (1u << LOG_ID_FILE)
#define LOG_MOD_BATTERY   (1u << LOG_ID_BATTERY)
#define LOG_MOD_UI        (1u << LOG_ID_UI)
#define LOG_MOD_ALL       0xFFFFFFFFu

/* ============================================================================
 * 3. Master Build Configuration
 *    - Active modules start at LOG_GLOBAL_LEVEL (DBG).
 *    - Inactive modules default to LOG_LVL_ERR so critical errors are never lost!
 * ============================================================================ */
#ifndef RELEASE
#  define DEBUG_LEVEL
#  define COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
#  define LOG_GLOBAL_LEVEL   LOG_LVL_DBG
#  define LOG_DEFAULT_LEVEL  LOG_LVL_ERR
#  define LOG_ACTIVE_MASK    ( \
        LOG_MOD_APP      | \
        LOG_MOD_NET      | \
        LOG_MOD_GPRS     | \
        LOG_MOD_WIFI     | \
        LOG_MOD_SSL      | \
        LOG_MOD_ECD      | \
        LOG_MOD_TERM_CHG | \
        LOG_MOD_CONFIG   )
#else
#  define LOG_GLOBAL_LEVEL   LOG_LVL_NONE
#  define LOG_DEFAULT_LEVEL  LOG_LVL_NONE
#  define LOG_ACTIVE_MASK    0u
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
 * 4. PAX PAL & Facade Functions (implemented in Src/Debug.c on top of hps_log)
 * ============================================================================ */
void          log_init(void);
void          log_set_mask(unsigned int mask);
unsigned int  log_get_mask(void);
void          log_enable_mod(unsigned int mod);
void          log_disable_mod(unsigned int mod);
void          log_set_level(unsigned char level);
unsigned char log_get_level(void);
bool          log_is_enabled(unsigned int mod, unsigned char level);
unsigned int  log_mod_to_id(unsigned int mod_mask);

void debug_log_v(unsigned char level, unsigned int mod_mask,
                 const char* file, const char* func, long line,
                 const char* title, const char* fmt, va_list args);
void debug_log_emit(unsigned char level, unsigned int mod_mask,
                    const char* file, const char* func, long line,
                    const char* fmt, ...);
void debug_log_hex(unsigned char level, unsigned int mod_mask,
                   const char* file, const char* func, long line,
                   const char* title, const void* data, size_t len);

/* Strict C89 currying entry point & RELEASE no-op sink */
typedef void (*debug_log_fn_t)(unsigned int mod, const char* fmt, ...);
debug_log_fn_t debug_log_at(unsigned char level, const char* file, const char* func,
                            long line, int scope_en, int file_en);
void           debug_log_noop(unsigned int mod, const char* fmt, ...);

/* Legacy-compatible wrapper (retained for dateTime_debug / tlv_debug) */
void debug_sendToPort(bool debugLevel, const char* thisFile, const char* thisFunction,
                      long thisLine, const char* title, const char* description, ...);

/* ============================================================================
 * 5. Unified Public Logging Macros (Auto C99+ Variadic / Strict C89 Currying)
 * ============================================================================ */
#ifndef RELEASE
#  define LOG_INIT() log_init()

#  define LOG_CHECK_(mod, lvl) \
       hps_log_should_emit(log_mod_to_id((mod)), (lvl), _log_scope_en_, LOG_FILE_EN)

#  if DEBUG_HAS_VA_MACROS
#    define LOG_WRITE_(mod, lvl, ...) \
         do { \
             if (LOG_CHECK_((mod), (lvl))) { \
                 debug_log_emit((lvl), (mod), __FILE__, DEBUG_FUNC_NAME, __LINE__, __VA_ARGS__); \
             } \
         } while (0)

#    define LOG_ERR(mod, ...)   LOG_WRITE_((mod), LOG_LVL_ERR,   __VA_ARGS__)
#    define LOG_WARN(mod, ...)  LOG_WRITE_((mod), LOG_LVL_WARN,  __VA_ARGS__)
#    define LOG_INFO(mod, ...)  LOG_WRITE_((mod), LOG_LVL_INFO,  __VA_ARGS__)
#    define LOG_DBG(mod, ...)   LOG_WRITE_((mod), LOG_LVL_DBG,   __VA_ARGS__)
#    define LOG_TRACE(mod, ...) LOG_WRITE_((mod), LOG_LVL_TRACE, __VA_ARGS__)
#  else
#    define LOG_ERR   debug_log_at(LOG_LVL_ERR,   __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#    define LOG_WARN  debug_log_at(LOG_LVL_WARN,  __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#    define LOG_INFO  debug_log_at(LOG_LVL_INFO,  __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#    define LOG_DBG   debug_log_at(LOG_LVL_DBG,   __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#    define LOG_TRACE debug_log_at(LOG_LVL_TRACE, __FILE__, DEBUG_FUNC_NAME, __LINE__, _log_scope_en_, LOG_FILE_EN)
#  endif

#  define LOG_MARK(mod) \
       do { \
           if (LOG_CHECK_((mod), LOG_LVL_DBG)) { \
               debug_log_emit(LOG_LVL_DBG, (mod), __FILE__, DEBUG_FUNC_NAME, __LINE__, "mark"); \
           } \
       } while (0)

#  define LOG_HEX(mod, title, data, len) \
       do { \
           if (LOG_CHECK_((mod), LOG_LVL_DBG)) { \
               debug_log_hex(LOG_LVL_DBG, (mod), __FILE__, DEBUG_FUNC_NAME, __LINE__, (title), (data), (size_t)(len)); \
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
 * 6. Legacy Module Value Aliases (for dateTime_debug / tlv_debug / old #ifdefs)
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
