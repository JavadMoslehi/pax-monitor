#ifndef HPS_TIMEOUT_H
#define HPS_TIMEOUT_H

/*
 * hps_timeout.h -- Stateless 64-bit Timeout Value Type.
 *
 * No internal lock and no mutable shared state: reentrant on independent copies.
 * Timestamps must come from the same monotonic 64-bit clock domain.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_timeout_s {
    uint64_t started_ms;
    uint64_t duration_ms;
} hps_timeout_t;

hps_timeout_t hps_timeout_start_at(uint64_t now_ms, uint64_t duration_ms);
hps_status    hps_timeout_remaining_at(hps_timeout_t timeout, uint64_t now_ms, uint64_t *out_ms);
hps_status    hps_timeout_expired_at(hps_timeout_t timeout, uint64_t now_ms, bool *out_expired);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIMEOUT_H */
