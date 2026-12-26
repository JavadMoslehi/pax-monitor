#ifndef HPS_CONTAINER_HPS_BYTES_VIEW_H
#define HPS_CONTAINER_HPS_BYTES_VIEW_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_bytes_view_s {
    const uint8_t *data;
    size_t         length;
} hps_bytes_view;

/* INIT requires a valid borrowed range. make and set also normalize NULL. */
#define HPS_BYTES_VIEW_INIT(data_, length_) { (data_), (length_) }

/* A null source produces an empty view. No storage is allocated. */
hps_bytes_view *hps_bytes_view_init(hps_bytes_view *self, const uint8_t *data, size_t length);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_bytes_view *(hps_bytes_view_default)(hps_bytes_view *self);
hps_bytes_view *(hps_bytes_view_copy)(hps_bytes_view *self, const hps_bytes_view *other);
hps_bytes_view *(hps_bytes_view_move)(hps_bytes_view *self, hps_bytes_view *other);
void (hps_bytes_view_clear)(hps_bytes_view *self);
void (hps_bytes_view_swap)(hps_bytes_view *a, hps_bytes_view *b);
bool (hps_bytes_view_is_valid)(const hps_bytes_view *self);
bool (hps_bytes_view_equals)(const hps_bytes_view *a, const hps_bytes_view *b);
bool (hps_bytes_view_is_default)(const hps_bytes_view *self);
uint8_t *(hps_bytes_view_to_string)(const hps_bytes_view *self, uint8_t *buffer, size_t capacity);

hps_bytes_view (hps_bytes_view_value)(const uint8_t *data, size_t length);
hps_bytes_view (hps_bytes_view_make)(const uint8_t *data, size_t length);
#define hps_bytes_view_make hps_bytes_view_value
void hps_bytes_view_set(hps_bytes_view *const self, const uint8_t *data, size_t length);
const uint8_t *hps_bytes_view_get_data(const hps_bytes_view *const self);
size_t hps_bytes_view_get_length(const hps_bytes_view *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_CONTAINER_HPS_BYTES_VIEW_H */
