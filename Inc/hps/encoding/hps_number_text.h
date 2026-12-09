#ifndef HPS_ENCODING_HPS_NUMBER_TEXT_H
#define HPS_ENCODING_HPS_NUMBER_TEXT_H

#include "hps/base/hps_stddef.h"
#include "hps/base/hps_stdint.h"
#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Width zero selects the shortest representation. Positive width zero-pads
 * on the left. Capacity includes the NUL. Output is unchanged on failure. */
hps_status_t hps_uint32_format_decimal(uint32_t value, char *output, size_t capacity, size_t width);
hps_status_t hps_uint32_format_hex(uint32_t value, char *output, size_t capacity, size_t width);

/* Read a decimal prefix from length bytes, allowing leading spaces and tabs.
 * consumed includes those spaces and tabs. Both outputs are required and
 * updated only on success. Compare consumed with length for an exact parse. */
hps_status_t hps_uint32_parse_decimal(const char *input, size_t length, uint32_t *value, size_t *consumed);

#ifdef __cplusplus
}
#endif

#endif
