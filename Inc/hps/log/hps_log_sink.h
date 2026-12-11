#ifndef HPS_LOG_HPS_LOG_SINK_H
#define HPS_LOG_HPS_LOG_SINK_H

#include "hps/log/hps_log_write_fn.h"
#include "hps/log/hps_log_flush_fn.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_log_sink_s {
        hps_log_write_fn write;      /* required: output callback */
        hps_log_flush_fn flush;      /* optional: flush callback (may be NULL) */
        void* ctx;        /* opaque user context */
        unsigned char      max_level;  /* max severity accepted (e.g. WARN for flash) */
        bool               enabled;
    } hps_log_sink;

#ifdef __cplusplus
}
#endif

#endif /* HPS_LOG_HPS_LOG_SINK_H */
