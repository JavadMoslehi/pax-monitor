#ifndef HPS_SIZE_H
#define HPS_SIZE_H

#include <hps/base/hps_base.h>

typedef struct hps_size_s {
    size_t width;
    size_t height;
} hps_size_t;

#ifdef __cplusplus
extern "C" {
#endif

#define HPS_SIZE_INIT(width_, height_) \
    { (width_), (height_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
hps_size_t *(hps_size_init)(hps_size_t *self, size_t width, size_t height);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_size_t *(hps_size_default)(hps_size_t *self);
hps_size_t *(hps_size_copy)(hps_size_t *self, const hps_size_t *other);
hps_size_t *(hps_size_move)(hps_size_t *self, hps_size_t *other);
void (hps_size_clear)(hps_size_t *self);
void (hps_size_swap)(hps_size_t *a, hps_size_t *b);
bool (hps_size_is_valid)(const hps_size_t *self);
bool (hps_size_equals)(const hps_size_t *a, const hps_size_t *b);
bool (hps_size_is_default)(const hps_size_t *self);
hps_size_t *(hps_size_reset)(hps_size_t *self);
bool (hps_size_is_empty)(const hps_size_t *self);
bool (hps_size_try_set)(hps_size_t *self, size_t width, size_t height);
bool (hps_size_try_get)(const hps_size_t *self, size_t *width, size_t *height);
bool (hps_size_try_set_width)(hps_size_t *self, size_t value);
bool (hps_size_try_get_width)(const hps_size_t *self, size_t *out);
bool (hps_size_try_set_height)(hps_size_t *self, size_t value);
bool (hps_size_try_get_height)(const hps_size_t *self, size_t *out);
int32_t (hps_size_compare)(const hps_size_t *a, const hps_size_t *b);
uint32_t (hps_size_hash)(const hps_size_t *self);
uint8_t *(hps_size_to_string)(const hps_size_t *self, uint8_t *buffer, size_t capacity);
char *(hps_size_to_cstr)(const hps_size_t *self, char *buffer, size_t capacity);

hps_size_t (hps_size_value)(size_t width_, size_t height_);
hps_size_t (hps_size_make)(size_t width_, size_t height_);

#if HPS_C_IS_C99
#define hps_size_make(width_, height_) \
    HPS_LVALUE(hps_size_t, \
    .width = (width_), .height = (height_))
#else
#define hps_size_make hps_size_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void (hps_size_set_width)(hps_size_t *const self, size_t value);
size_t (hps_size_get_width)(const hps_size_t *const self);
void (hps_size_set_height)(hps_size_t *const self, size_t value);
size_t (hps_size_get_height)(const hps_size_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_SIZE_H */
