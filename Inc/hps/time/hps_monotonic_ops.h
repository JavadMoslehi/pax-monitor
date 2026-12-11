#ifndef HPS_TIME_HPS_MONOTONIC_OPS_H
#define HPS_TIME_HPS_MONOTONIC_OPS_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_monotonic_ops_s {
    hps_status (*now_ms)(void *ctx, uint64_t *out_ms);
} hps_monotonic_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_MONOTONIC_OPS_H */
