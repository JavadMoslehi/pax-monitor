#ifndef HPS_BARCODE_H
#define HPS_BARCODE_H
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_stdint.h"
#include "hps/base/hps_status.h"
#include "hps/base/hps_attributes.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum { HPS_CODE128_B, HPS_QR_L } hps_barcode_kind_t;
/* Packed MSB first, one means ink. Quiet zones included. Caller owns data. */
typedef struct {
    uint8_t *data;
    size_t capacity;
    size_t width;
    size_t height;
    size_t stride;
} hps_bitmap_t;
/* QR byte mode versions 1..5, L. Code 128 B printable ASCII, 1..64.
 * Input must not overlap output. On error no encoded image is published. */
HPS_NODISCARD hps_status_t hps_barcode_make(hps_barcode_kind_t kind,
    const uint8_t *data, size_t length, unsigned int scale, hps_bitmap_t *out);
#ifdef __cplusplus
}
#endif
#endif
