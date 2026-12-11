#ifndef HPS_TIME_HPS_MONOTONIC_TYPE_H
#define HPS_TIME_HPS_MONOTONIC_TYPE_H

#include "hps/time/hps_monotonic_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_monotonic_s {
    const hps_monotonic_ops_t *ops;
    void                      *ctx;
} hps_monotonic_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_MONOTONIC_TYPE_H */
