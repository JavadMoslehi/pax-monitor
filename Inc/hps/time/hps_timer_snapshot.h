#ifndef HPS_TIME_HPS_TIMER_SNAPSHOT_H
#define HPS_TIME_HPS_TIMER_SNAPSHOT_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/time/hps_timer_state.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_timer_snapshot_s {
    uint64_t          duration_ms;
    uint64_t          elapsed_ms;
    uint64_t          remaining_ms;
    hps_timer_state_t state;
    bool              expired;
} hps_timer_snapshot_t;

#define HPS_TIMER_SNAPSHOT_INIT(duration_ms_, elapsed_ms_, remaining_ms_, state_, expired_) \
    { (duration_ms_), (elapsed_ms_), (remaining_ms_), (state_), (expired_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
hps_timer_snapshot_t *hps_timer_snapshot_init(
    hps_timer_snapshot_t *self, uint64_t duration_ms, uint64_t elapsed_ms,
    uint64_t remaining_ms, hps_timer_state_t state, bool expired);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_timer_snapshot_t *(hps_timer_snapshot_default)(hps_timer_snapshot_t *self);
hps_timer_snapshot_t *(hps_timer_snapshot_copy)(
    hps_timer_snapshot_t *self,
    const hps_timer_snapshot_t *other);
hps_timer_snapshot_t *(hps_timer_snapshot_move)(hps_timer_snapshot_t *self, hps_timer_snapshot_t *other);
void (hps_timer_snapshot_clear)(hps_timer_snapshot_t *self);
void (hps_timer_snapshot_swap)(hps_timer_snapshot_t *a, hps_timer_snapshot_t *b);
bool (hps_timer_snapshot_is_valid)(const hps_timer_snapshot_t *self);
bool (hps_timer_snapshot_equals)(const hps_timer_snapshot_t *a, const hps_timer_snapshot_t *b);
bool (hps_timer_snapshot_is_default)(const hps_timer_snapshot_t *self);
uint8_t *(hps_timer_snapshot_to_string)(
    const hps_timer_snapshot_t *self,
    uint8_t *buffer,
    size_t capacity);

hps_timer_snapshot_t (hps_timer_snapshot_value)(
    uint64_t duration_ms_, uint64_t elapsed_ms_, uint64_t remaining_ms_,
    hps_timer_state_t state_, bool expired_);
hps_timer_snapshot_t (hps_timer_snapshot_make)(
    uint64_t duration_ms_, uint64_t elapsed_ms_, uint64_t remaining_ms_,
    hps_timer_state_t state_, bool expired_);

#if HPS_C_IS_C99
#define hps_timer_snapshot_make(duration_ms_, elapsed_ms_, remaining_ms_, state_, expired_) \
    HPS_LVALUE(hps_timer_snapshot_t, \
    .duration_ms = (duration_ms_), .elapsed_ms = (elapsed_ms_), .remaining_ms = (remaining_ms_), \
    .state = (state_), .expired = (expired_))
#else
#define hps_timer_snapshot_make hps_timer_snapshot_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void hps_timer_snapshot_set_duration_ms(hps_timer_snapshot_t *const self, uint64_t value);
uint64_t hps_timer_snapshot_get_duration_ms(const hps_timer_snapshot_t *const self);
void hps_timer_snapshot_set_elapsed_ms(hps_timer_snapshot_t *const self, uint64_t value);
uint64_t hps_timer_snapshot_get_elapsed_ms(const hps_timer_snapshot_t *const self);
void hps_timer_snapshot_set_remaining_ms(hps_timer_snapshot_t *const self, uint64_t value);
uint64_t hps_timer_snapshot_get_remaining_ms(const hps_timer_snapshot_t *const self);
void hps_timer_snapshot_set_state(hps_timer_snapshot_t *const self, hps_timer_state_t value);
hps_timer_state_t hps_timer_snapshot_get_state(const hps_timer_snapshot_t *const self);
void hps_timer_snapshot_set_expired(hps_timer_snapshot_t *const self, bool value);
bool hps_timer_snapshot_get_expired(const hps_timer_snapshot_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_TIMER_SNAPSHOT_H */
