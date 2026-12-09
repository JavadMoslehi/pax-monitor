#ifndef HPS_ENCODING_HPS_HEX_H
#define HPS_ENCODING_HPS_HEX_H

#include "hps/base/hps_stddef.h"
#include "hps/base/hps_stdint.h"
#include "hps/base/hps_status.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Buffers must be disjoint. Encode writes uppercase text and a trailing NUL.
 * Decode accepts either case and writes exactly length / 2 bytes. The entire
 * input is validated before any output is written. Capacities include all
 * writable storage, including the terminator for encode. */
hps_status_t hps_hex_encode(const uint8_t *input, size_t length, char *output, size_t capacity);
hps_status_t hps_hex_decode(const char *input, size_t length, uint8_t *output, size_t capacity);

#ifdef __cplusplus
}
#endif

#endif
