#ifndef HPS_SEQUENCE_H
#define HPS_SEQUENCE_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_status.h"
#include "hps/memory/hps_byte_buffer.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Byte counts for both text and binary data. A NULL region must have zero
 * length. Empty patterns are rejected by find/count. A miss returns length.
 * Count skips overlapping matches. Empty prefixes and suffixes match.
 * Replacement input must be disjoint from the destination buffer. */

size_t hps_bytes_find(const void *data, size_t length, const void *pattern,
                      size_t width, size_t start);
size_t hps_bytes_rfind(const void *data, size_t length, const void *pattern, size_t width);
size_t hps_bytes_count(const void *data, size_t length, const void *pattern, size_t width);
bool hps_bytes_starts_with(const void *data, size_t length, const void *pattern, size_t width);
bool hps_bytes_ends_with(const void *data, size_t length, const void *pattern, size_t width);
hps_status_t hps_bytes_reverse(void *data, size_t length);
hps_status_t hps_bytes_replace(hps_byte_buffer_t *buffer, size_t offset, size_t removed,
                               const void *source, size_t count);

#ifdef __cplusplus
}
#endif
#endif
