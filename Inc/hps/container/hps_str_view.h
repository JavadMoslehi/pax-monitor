#ifndef HPS_CONTAINER_HPS_STR_VIEW_H
#define HPS_CONTAINER_HPS_STR_VIEW_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_str_view_s {
    const char *data;
    size_t      length;
} hps_str_view;

/* INIT requires a valid borrowed range. make and set also normalize NULL. */
#define HPS_STR_VIEW_INIT(data_, length_) { (data_), (length_) }

/* A null source produces an empty view. No storage is allocated. */
hps_str_view *hps_str_view_init(hps_str_view *self, const char *data, size_t length);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_str_view *(hps_str_view_default)(hps_str_view *self);
hps_str_view *(hps_str_view_copy)(hps_str_view *self, const hps_str_view *other);
hps_str_view *(hps_str_view_move)(hps_str_view *self, hps_str_view *other);
void (hps_str_view_clear)(hps_str_view *self);
void (hps_str_view_swap)(hps_str_view *a, hps_str_view *b);
bool (hps_str_view_is_valid)(const hps_str_view *self);
bool (hps_str_view_equals)(const hps_str_view *a, const hps_str_view *b);
bool (hps_str_view_is_default)(const hps_str_view *self);
uint8_t *(hps_str_view_to_string)(const hps_str_view *self, uint8_t *buffer, size_t capacity);

hps_str_view (hps_str_view_value)(const char *data, size_t length);
hps_str_view (hps_str_view_make)(const char *data, size_t length);
#define hps_str_view_make hps_str_view_value
void hps_str_view_set(hps_str_view *const self, const char *data, size_t length);
const char *hps_str_view_get_data(const hps_str_view *const self);
size_t hps_str_view_get_length(const hps_str_view *const self);

#if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define HPS_STR_VIEW_LIT(lit_) ((hps_str_view){ .data = (lit_), .length = sizeof(lit_) - 1u })
#endif

#ifdef __cplusplus
}
#endif

#endif /* HPS_CONTAINER_HPS_STR_VIEW_H */
