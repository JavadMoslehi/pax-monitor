#ifndef HPS_COORDINATE_H
#define HPS_COORDINATE_H

#include "hps/base/hps_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_coordinate_s {
    uint32_t x;
    uint32_t y;
} hps_coordinate_t;

#define HPS_COORDINATE_INIT(x_, y_) \
    { (x_), (y_) }

/* NULL or out-of-range input returns NULL without modifying the destination. */
hps_coordinate_t *(hps_coordinate_init)(hps_coordinate_t *self, size_t x, size_t y);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_coordinate_t *(hps_coordinate_default)(hps_coordinate_t *self);
hps_coordinate_t *(hps_coordinate_copy)(hps_coordinate_t *self, const hps_coordinate_t *other);
hps_coordinate_t *(hps_coordinate_move)(hps_coordinate_t *self, hps_coordinate_t *other);
void (hps_coordinate_clear)(hps_coordinate_t *self);
void (hps_coordinate_swap)(hps_coordinate_t *a, hps_coordinate_t *b);
bool (hps_coordinate_is_valid)(const hps_coordinate_t *self);
bool (hps_coordinate_equals)(const hps_coordinate_t *a, const hps_coordinate_t *b);
bool (hps_coordinate_is_default)(const hps_coordinate_t *self);
hps_coordinate_t *(hps_coordinate_reset)(hps_coordinate_t *self);
bool (hps_coordinate_is_empty)(const hps_coordinate_t *self);
bool (hps_coordinate_try_set)(hps_coordinate_t *self, size_t x, size_t y);
bool (hps_coordinate_try_get)(const hps_coordinate_t *self, uint32_t *x, uint32_t *y);
bool (hps_coordinate_try_set_x)(hps_coordinate_t *self, size_t value);
bool (hps_coordinate_try_get_x)(const hps_coordinate_t *self, uint32_t *out);
bool (hps_coordinate_try_set_y)(hps_coordinate_t *self, size_t value);
bool (hps_coordinate_try_get_y)(const hps_coordinate_t *self, uint32_t *out);
int32_t (hps_coordinate_compare)(const hps_coordinate_t *a, const hps_coordinate_t *b);
uint32_t (hps_coordinate_hash)(const hps_coordinate_t *self);
uint8_t *(hps_coordinate_to_string)(const hps_coordinate_t *self, uint8_t *buffer, size_t capacity);
char *(hps_coordinate_to_cstr)(const hps_coordinate_t *self, char *buffer, size_t capacity);

hps_coordinate_t (hps_coordinate_value)(uint32_t x_, uint32_t y_);
hps_coordinate_t (hps_coordinate_make)(uint32_t x_, uint32_t y_);

#if HPS_C_IS_C99
#define hps_coordinate_make(x_, y_) \
    HPS_LVALUE(hps_coordinate_t, \
    .x = (x_), .y = (y_))
#else
#define hps_coordinate_make hps_coordinate_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void (hps_coordinate_set_x)(hps_coordinate_t *const self, uint32_t value);
uint32_t (hps_coordinate_get_x)(const hps_coordinate_t *const self);
void (hps_coordinate_set_y)(hps_coordinate_t *const self, uint32_t value);
uint32_t (hps_coordinate_get_y)(const hps_coordinate_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_COORDINATE_H */
