#include "pal/monitor/pal_monotonic.h"
#include "pal/monitor/pal_timer.h"

static hps_status pal_monotonic_now_ms_impl(void *ctx, uint64_t *out_ms) {
    pal_monotonic_t *clock = (pal_monotonic_t *)ctx;
    uint32_t raw;
    uint32_t delta;
    uint64_t next_val = 0u;
    hps_status st;
    hps_status rel;

    if (!clock || !out_ms) {
        return HPS_ERR_NULL_ARG;
    }
    if (!clock->initialized) {
        return HPS_ERR_INVALID_STATE;
    }

    st = hps_lock_acquire(&clock->lock);
    if (st != HPS_OK) {
        return st;
    }
    if (clock->faulted) {
        (void)hps_lock_release(&clock->lock);
        return HPS_ERR_FAULTED;
    }

    raw   = pal_timer_get_count();
    delta = (uint32_t)(raw - clock->previous_ms);
    if ((UINT64_MAX - clock->accumulated_ms) < (uint64_t)delta) {
        st = HPS_ERR_OVERFLOW;
    } else {
        next_val              = clock->accumulated_ms + (uint64_t)delta;
        clock->accumulated_ms = next_val;
        clock->previous_ms    = raw;
        st = HPS_OK;
    }

    rel = hps_lock_release(&clock->lock);
    if (rel != HPS_OK) {
        clock->faulted = true;
        return rel;
    }
    if (st == HPS_OK) {
        *out_ms = next_val;
    }
    return st;
}

static const hps_monotonic_ops_t s_pal_monotonic_ops = {
    pal_monotonic_now_ms_impl
};

hps_status pal_monotonic_init(pal_monotonic_t *clock, hps_lock_t lock) {
    hps_status st;
    if (!clock) {
        return HPS_ERR_NULL_ARG;
    }
    clock->initialized = false;
    clock->faulted     = false;
    st = hps_lock_validate(&lock);
    if (st != HPS_OK) {
        return st;
    }
    clock->lock           = lock;
    clock->previous_ms    = pal_timer_get_count();
    clock->accumulated_ms = 0u;
    clock->initialized    = true;
    clock->faulted        = false;
    return HPS_OK;
}

hps_monotonic_t pal_monotonic_view(pal_monotonic_t *clock) {
    hps_monotonic_t view;
    view.ops = &s_pal_monotonic_ops;
    view.ctx = clock;
    return view;
}
