#ifndef HPS_STRING_H
#define HPS_STRING_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_status.h"
#include "hps/memory/hps_byte_buffer.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Explicit byte length. NUL is data. ASCII operations leave high bytes intact.
 * Builders use the caller's byte buffer without adding a terminator.
 * Export to C string accepts overlap and rejects embedded NUL.
 * JSON input must be disjoint from the buffer and valid UTF-8 or ASCII.
 * The caller owns encoding validation. */

bool hps_ascii_is_binary(uint8_t c);
bool hps_ascii_is_octal(uint8_t c);
bool hps_ascii_is_printable(uint8_t c);
bool hps_ascii_is_control(uint8_t c);
hps_status_t hps_string_case(char *text, size_t length, bool uppercase);
hps_status_t hps_string_trim(const char *text, size_t length, size_t *start, size_t *count);
hps_status_t hps_string_to_cstr(const void *text, size_t length, char *out, size_t capacity);
hps_status_t hps_string_append_uint32(hps_byte_buffer_t *buffer, uint32_t value);
hps_status_t hps_string_append_json(hps_byte_buffer_t *buffer, const char *text, size_t length);

#ifdef __cplusplus
}
#endif
#endif
