#ifndef HPS_LOG_HPS_LOG_WRITE_FN_H
#define HPS_LOG_HPS_LOG_WRITE_FN_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*hps_log_write_fn)(const char* data, size_t len, void* ctx);

#ifdef __cplusplus
}
#endif

#endif /* HPS_LOG_HPS_LOG_WRITE_FN_H */
