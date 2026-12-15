#ifndef ISO8583_BITMAP_H
#define ISO8583_BITMAP_H
#include "hps/container/hps_fixed_vec.h"

#include "hps/base/hps_common.h"
#include "hps/base/hps_standard.h"
#include "hps/iso8583/iso8583_format.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    hps_vec_storage(primary, uint8_t, 8);
    hps_vec_storage(secondary, uint8_t, 8);
    hps_vec_storage(tertiary, uint8_t, 8);
    uint8_t          count;
    iso8583_format_t format;
} iso8583_bitmap_t;

/* Start with an empty primary bitmap. */
#if HPS_C_IS_C99
#define ISO8583_BITMAP_INIT(format_) \
    { .primary = { 0u }, .secondary = { 0u }, .tertiary = { 0u }, \
      .count = 1u, .format = (format_) }
#else
#define ISO8583_BITMAP_INIT(format_) \
    { { 0u }, { 0u }, { 0u }, 1u, (format_) }
#endif

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_BITMAP_H */
