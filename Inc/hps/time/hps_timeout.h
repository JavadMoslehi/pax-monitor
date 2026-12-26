#ifndef HPS_TIMEOUT_H
#define HPS_TIMEOUT_H

#include "hps/base/hps_expression.h"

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

#define HPS_TIMEOUT_INIT(started_ms_, duration_ms_) \
    { (started_ms_), (duration_ms_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
hps_timeout_t *hps_timeout_init(hps_timeout_t *self, uint64_t started_ms, uint64_t duration_ms);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_timeout_t *(hps_timeout_default)(hps_timeout_t *self);
hps_timeout_t *(hps_timeout_copy)(hps_timeout_t *self, const hps_timeout_t *other);
hps_timeout_t *(hps_timeout_move)(hps_timeout_t *self, hps_timeout_t *other);
void (hps_timeout_clear)(hps_timeout_t *self);
void (hps_timeout_swap)(hps_timeout_t *a, hps_timeout_t *b);
bool (hps_timeout_is_valid)(const hps_timeout_t *self);
bool (hps_timeout_equals)(const hps_timeout_t *a, const hps_timeout_t *b);
bool (hps_timeout_is_default)(const hps_timeout_t *self);
uint8_t *(hps_timeout_to_string)(const hps_timeout_t *self, uint8_t *buffer, size_t capacity);

hps_timeout_t (hps_timeout_value)(uint64_t started_ms_, uint64_t duration_ms_);
hps_timeout_t (hps_timeout_make)(uint64_t started_ms_, uint64_t duration_ms_);

#if HPS_C_IS_C99
#define hps_timeout_make(started_ms_, duration_ms_) \
    HPS_LVALUE(hps_timeout_t, \
    .started_ms = (started_ms_), .duration_ms = (duration_ms_))
#else
#define hps_timeout_make hps_timeout_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void hps_timeout_set_started_ms(hps_timeout_t *const self, uint64_t value);
uint64_t hps_timeout_get_started_ms(const hps_timeout_t *const self);
void hps_timeout_set_duration_ms(hps_timeout_t *const self, uint64_t value);
uint64_t hps_timeout_get_duration_ms(const hps_timeout_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIMEOUT_H */
