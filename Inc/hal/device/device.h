#ifndef HAL_DEVICE_DEVICE_H
#define HAL_DEVICE_DEVICE_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

typedef struct {
    unsigned char model;
    unsigned char has_contactless_reader;
    unsigned char has_contact_reader;
} device;

#ifdef __cplusplus
extern "C" {
#endif

#define DEVICE_INIT(model_, has_contactless_reader_, has_contact_reader_) \
    { (model_), (has_contactless_reader_), (has_contact_reader_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
device *device_init(
    device *self, unsigned char model, unsigned char has_contactless_reader,
    unsigned char has_contact_reader);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
device *(device_default)(device *self);
device *(device_copy)(device *self, const device *other);
device *(device_move)(device *self, device *other);
void (device_clear)(device *self);
void (device_swap)(device *a, device *b);
bool (device_is_valid)(const device *self);
bool (device_equals)(const device *a, const device *b);
bool (device_is_default)(const device *self);
uint8_t *(device_to_string)(const device *self, uint8_t *buffer, size_t capacity);

device (device_value)(
    unsigned char model_, unsigned char has_contactless_reader_,
    unsigned char has_contact_reader_);
device (device_make)(
    unsigned char model_, unsigned char has_contactless_reader_,
    unsigned char has_contact_reader_);

#if HPS_C_IS_C99
#define device_make(model_, has_contactless_reader_, has_contact_reader_) \
    HPS_LVALUE(device, \
    .model = (model_), .has_contactless_reader = (has_contactless_reader_), \
    .has_contact_reader = (has_contact_reader_))
#else
#define device_make device_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void device_set_model(device *const self, unsigned char value);
unsigned char device_get_model(const device *const self);
void device_set_has_contactless_reader(device *const self, unsigned char value);
unsigned char device_get_has_contactless_reader(const device *const self);
void device_set_has_contact_reader(device *const self, unsigned char value);
unsigned char device_get_has_contact_reader(const device *const self);

#ifdef __cplusplus
}
#endif

#endif /* HAL_DEVICE_DEVICE_H */
