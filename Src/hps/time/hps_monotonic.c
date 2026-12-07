#include "hps/time/hps_monotonic.h"

hps_status hps_monotonic_init(hps_monotonic_t *out, const hps_monotonic_ops_t *ops, void *ctx) {
    if (!out || !ops) {
        return HPS_ERR_NULL_ARG;
    }
    if (!ops->now_ms) {
        out->ops = (const hps_monotonic_ops_t *)0;
        out->ctx = (void *)0;
        return HPS_ERR_INVALID_ARG;
    }
    out->ops = ops;
    out->ctx = ctx;
    return HPS_OK;
}

hps_status hps_monotonic_validate(const hps_monotonic_t *clock) {
    if (!clock) {
        return HPS_ERR_NULL_ARG;
    }
    if (!clock->ops || !clock->ops->now_ms) {
        return HPS_ERR_INVALID_STATE;
    }
    return HPS_OK;
}

hps_status hps_monotonic_now(const hps_monotonic_t *clock, uint64_t *out_ms) {
    hps_status st;
    uint64_t sample = 0u;
    if (!out_ms) {
        return HPS_ERR_NULL_ARG;
    }
    st = hps_monotonic_validate(clock);
    if (st != HPS_OK) {
        return st;
    }
    st = clock->ops->now_ms(clock->ctx, &sample);
    if (st != HPS_OK) {
        return st;
    }
    *out_ms = sample;
    return HPS_OK;
}
