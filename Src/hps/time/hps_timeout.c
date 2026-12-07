#include "hps/time/hps_timeout.h"

hps_timeout_t hps_timeout_start_at(uint64_t now_ms, uint64_t duration_ms) {
    hps_timeout_t t;
    t.started_ms  = now_ms;
    t.duration_ms = duration_ms;
    return t;
}

hps_status hps_timeout_remaining_at(hps_timeout_t timeout, uint64_t now_ms, uint64_t *out_ms) {
    uint64_t elapsed;
    if (!out_ms) {
        return HPS_ERR_NULL_ARG;
    }
    if (now_ms < timeout.started_ms) {
        return HPS_ERR_CORRUPT_STATE;
    }
    elapsed = now_ms - timeout.started_ms;
    if (elapsed >= timeout.duration_ms) {
        *out_ms = 0u;
    } else {
        *out_ms = timeout.duration_ms - elapsed;
    }
    return HPS_OK;
}

hps_status hps_timeout_expired_at(hps_timeout_t timeout, uint64_t now_ms, bool *out_expired) {
    uint64_t rem = 0u;
    hps_status st;
    if (!out_expired) {
        return HPS_ERR_NULL_ARG;
    }
    st = hps_timeout_remaining_at(timeout, now_ms, &rem);
    if (st != HPS_OK) {
        return st;
    }
    *out_expired = (rem == 0u);
    return HPS_OK;
}
