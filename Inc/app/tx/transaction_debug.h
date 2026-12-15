#ifndef APP_TRANSACTION_DEBUG_H
#define APP_TRANSACTION_DEBUG_H

#include "app/tx/transaction_type.h"
#include "app/log/debug.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef RELEASE
/* The wrapper captures the call site for every line of a transaction dump. */
void transaction_debug_at(const char *label, const transaction_t *transaction,
                          const char *file, const char *function, long line);

#define transaction_debug(label_, transaction_) \
    do { \
        if (LOG_CHECK_(LOG_MOD_TXN, LOG_LVL_DBG)) { \
            transaction_debug_at((label_), (transaction_), __FILE__, DEBUG_FUNC_NAME, (long)__LINE__); \
        } \
    } while (0)
#else
#define transaction_debug(label_, transaction_) ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif /* APP_TRANSACTION_DEBUG_H */
