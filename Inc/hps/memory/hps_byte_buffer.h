#ifndef HPS_BYTE_BUFFER_H
#define HPS_BYTE_BUFFER_H

#include "hps/base/hps_stddef.h"
#include "hps/base/hps_stdint.h"
#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Fixed-capacity byte buffer over caller-owned, writable storage.
 * Access the members through this API after initialization.
 */
typedef struct hps_byte_buffer_s {
    uint8_t *data;
    size_t capacity;
    size_t length;
} hps_byte_buffer_t;

/* Init and reset zero the whole backing region. NULL storage is allowed at
 * zero capacity. A zero-initialized descriptor is also a valid empty buffer. */
hps_status_t hps_byte_buffer_init(hps_byte_buffer_t *buffer, uint8_t *data, size_t capacity);
hps_status_t hps_byte_buffer_reset(hps_byte_buffer_t *buffer);

const uint8_t *hps_byte_buffer_data(const hps_byte_buffer_t *buffer);
size_t hps_byte_buffer_capacity(const hps_byte_buffer_t *buffer);
size_t hps_byte_buffer_length(const hps_byte_buffer_t *buffer);

/* Counts are binary byte counts. Zero bytes never cause a string scan or an
 * implicit terminator. For insert, the source must be disjoint from the
 * backing region when an existing suffix moves. Append, overwrite, assign
 * and copy_to support overlap. Failed mutations leave the buffer unchanged. */
hps_status_t hps_byte_buffer_append_fill(hps_byte_buffer_t *buffer, uint8_t value, size_t count);
hps_status_t hps_byte_buffer_append(hps_byte_buffer_t *buffer, const uint8_t *data, size_t count);
hps_status_t hps_byte_buffer_append_buffer(hps_byte_buffer_t *buffer, const hps_byte_buffer_t *source);
hps_status_t hps_byte_buffer_insert(hps_byte_buffer_t *buffer, size_t offset, const uint8_t *data, size_t count);

/* Overwrite can extend the length when offset <= current length. */
hps_status_t hps_byte_buffer_overwrite(hps_byte_buffer_t *buffer, size_t offset, const uint8_t *data, size_t count);

/* Erase removes exactly count bytes. Truncate removes the suffix at length. */
hps_status_t hps_byte_buffer_erase(hps_byte_buffer_t *buffer, size_t offset, size_t count);
hps_status_t hps_byte_buffer_truncate(hps_byte_buffer_t *buffer, size_t length);

/* Assign replaces the logical contents. It does not erase the unused tail. */
hps_status_t hps_byte_buffer_assign(hps_byte_buffer_t *buffer, const uint8_t *data, size_t count);
hps_status_t hps_byte_buffer_copy_to(const hps_byte_buffer_t *buffer, uint8_t *destination, size_t capacity);

#ifdef __cplusplus
}
#endif

#endif /* HPS_BYTE_BUFFER_H */
