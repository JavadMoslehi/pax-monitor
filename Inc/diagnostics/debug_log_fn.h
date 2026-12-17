#ifndef APP_DEBUG_LOG_FN_H
#define APP_DEBUG_LOG_FN_H

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*debug_log_fn_t)(unsigned int mod, const char* fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* APP_DEBUG_LOG_FN_H */
