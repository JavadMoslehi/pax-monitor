#include "hps/time/hps_timer.h"

static hps_status timer_enter(hps_timer_t *timer) {
    hps_status st;
    if (!timer) {
        return HPS_ERR_NULL_ARG;
    }
    if (!timer->initialized) {
        return HPS_ERR_INVALID_STATE;
    }
    st = hps_lock_acquire(&timer->lock);
    if (st != HPS_OK) {
        return st;
    }
    if (timer->faulted) {
        (void)hps_lock_release(&timer->lock);
        return HPS_ERR_FAULTED;
    }
    return HPS_OK;
}

static hps_status timer_leave(hps_timer_t *timer, hps_status op_status) {
    hps_status rel = hps_lock_release(&timer->lock);
    if (rel != HPS_OK) {
        timer->faulted = true;
        return rel;
    }
    return op_status;
}

static hps_status timer_compute_running_elapsed(const hps_timer_t *timer, uint64_t now_ms, uint64_t *out_elapsed) {
    uint64_t delta;
    uint64_t room;
    if (now_ms < timer->started_ms) {
        return HPS_ERR_CORRUPT_STATE;
    }
    delta = now_ms - timer->started_ms;
    if (timer->elapsed_ms >= timer->duration_ms) {
        *out_elapsed = timer->duration_ms;
        return HPS_OK;
    }
    room = timer->duration_ms - timer->elapsed_ms;
    *out_elapsed = (delta >= room) ? timer->duration_ms : (timer->elapsed_ms + delta);
    return HPS_OK;
}

hps_status hps_timer_init(hps_timer_t *timer, hps_monotonic_t clock, hps_lock_t lock) {
    hps_status st;
    if (!timer) {
        return HPS_ERR_NULL_ARG;
    }
    timer->initialized = false;
    timer->faulted     = false;

    st = hps_monotonic_validate(&clock);
    if (st != HPS_OK) {
        return st;
    }
    st = hps_lock_validate(&lock);
    if (st != HPS_OK) {
        return st;
    }

    timer->clock       = clock;
    timer->lock        = lock;
    timer->started_ms  = 0u;
    timer->duration_ms = 0u;
    timer->elapsed_ms  = 0u;
    timer->state       = HPS_TIMER_IDLE;
    timer->initialized = true;
    timer->faulted     = false;
    return HPS_OK;
}

hps_status hps_timer_start(hps_timer_t *timer, uint64_t duration_ms) {
    uint64_t now = 0u;
    hps_status st = timer_enter(timer);
    if (st != HPS_OK) {
        return st;
    }
    st = hps_monotonic_now(&timer->clock, &now);
    if (st == HPS_OK) {
        timer->started_ms  = now;
        timer->duration_ms = duration_ms;
        timer->elapsed_ms  = 0u;
        timer->state       = HPS_TIMER_RUNNING;
    }
    return timer_leave(timer, st);
}

hps_status hps_timer_restart(hps_timer_t *timer) {
    uint64_t now = 0u;
    hps_status st = timer_enter(timer);
    if (st != HPS_OK) {
        return st;
    }
    st = hps_monotonic_now(&timer->clock, &now);
    if (st == HPS_OK) {
        timer->started_ms = now;
        timer->elapsed_ms = 0u;
        timer->state      = HPS_TIMER_RUNNING;
    }
    return timer_leave(timer, st);
}

hps_status hps_timer_pause(hps_timer_t *timer) {
    uint64_t now = 0u;
    uint64_t total_elapsed = 0u;
    hps_status st = timer_enter(timer);
    if (st != HPS_OK) {
        return st;
    }
    if (timer->state != HPS_TIMER_RUNNING) {
        return timer_leave(timer, HPS_ERR_INVALID_STATE);
    }
    st = hps_monotonic_now(&timer->clock, &now);
    if (st == HPS_OK) {
        st = timer_compute_running_elapsed(timer, now, &total_elapsed);
    }
    if (st == HPS_OK) {
        timer->elapsed_ms = total_elapsed;
        timer->state      = HPS_TIMER_PAUSED;
    }
    return timer_leave(timer, st);
}

hps_status hps_timer_resume(hps_timer_t *timer) {
    uint64_t now = 0u;
    hps_status st = timer_enter(timer);
    if (st != HPS_OK) {
        return st;
    }
    if (timer->state != HPS_TIMER_PAUSED) {
        return timer_leave(timer, HPS_ERR_INVALID_STATE);
    }
    st = hps_monotonic_now(&timer->clock, &now);
    if (st == HPS_OK) {
        timer->started_ms = now;
        timer->state      = HPS_TIMER_RUNNING;
    }
    return timer_leave(timer, st);
}

hps_status hps_timer_stop(hps_timer_t *timer) {
    uint64_t now = 0u;
    uint64_t total_elapsed = 0u;
    hps_status st = timer_enter(timer);
    if (st != HPS_OK) {
        return st;
    }
    if (timer->state == HPS_TIMER_RUNNING) {
        st = hps_monotonic_now(&timer->clock, &now);
        if (st == HPS_OK) {
            st = timer_compute_running_elapsed(timer, now, &total_elapsed);
        }
        if (st == HPS_OK) {
            timer->elapsed_ms = total_elapsed;
            timer->state      = HPS_TIMER_STOPPED;
        }
    } else if (timer->state == HPS_TIMER_PAUSED) {
        timer->state = HPS_TIMER_STOPPED;
        st = HPS_OK;
    } else {
        st = HPS_ERR_INVALID_STATE;
    }
    return timer_leave(timer, st);
}

hps_status hps_timer_reset(hps_timer_t *timer) {
    hps_status st = timer_enter(timer);
    if (st != HPS_OK) {
        return st;
    }
    timer->started_ms = 0u;
    timer->elapsed_ms = 0u;
    timer->state      = HPS_TIMER_IDLE;
    return timer_leave(timer, HPS_OK);
}

hps_status hps_timer_snapshot(hps_timer_t *timer, hps_timer_snapshot_t *out) {
    hps_timer_snapshot_t snap = { 0u, 0u, 0u, HPS_TIMER_IDLE, false };
    uint64_t now = 0u;
    uint64_t elapsed = 0u;
    hps_status st;

    if (!out) {
        return HPS_ERR_NULL_ARG;
    }
    st = timer_enter(timer);
    if (st != HPS_OK) {
        return st;
    }

    snap.duration_ms = timer->duration_ms;
    snap.state       = timer->state;

    if (timer->state == HPS_TIMER_RUNNING) {
        st = hps_monotonic_now(&timer->clock, &now);
        if (st == HPS_OK) {
            st = timer_compute_running_elapsed(timer, now, &elapsed);
        }
        if (st == HPS_OK) {
            snap.elapsed_ms   = elapsed;
            snap.remaining_ms = (elapsed >= snap.duration_ms) ? 0u : (snap.duration_ms - elapsed);
            snap.expired      = (snap.remaining_ms == 0u);
        }
    } else if (timer->state == HPS_TIMER_IDLE) {
        snap.elapsed_ms   = 0u;
        snap.remaining_ms = snap.duration_ms;
        snap.expired      = false;
        st = HPS_OK;
    } else {
        elapsed = (timer->elapsed_ms > snap.duration_ms) ? snap.duration_ms : timer->elapsed_ms;
        snap.elapsed_ms   = elapsed;
        snap.remaining_ms = snap.duration_ms - elapsed;
        snap.expired      = (snap.remaining_ms == 0u);
        st = HPS_OK;
    }

    st = timer_leave(timer, st);
    if (st == HPS_OK) {
        *out = snap;
    }
    return st;
}
