#ifndef PAL_FONT_SIZE_H
#define PAL_FONT_SIZE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum font_size_e {
    FONT_SIZE_08      = 1,
    FONT_SIZE_12      = 2,
    FONT_SIZE_16      = 3,
    FONT_SIZE_24      = 4,
    FONT_SIZE_24_BOLD = 5,
    FONT_SIZE_32      = 6,
    FONT_SIZE_32_BOLD = 7,
    FONT_SIZE_40      = 8,
    FONT_SIZE_40_BOLD = 9
} font_size;

#define FONT_SIZE_ITEMS(item_) \
    item_(FONT_SIZE_08, "FONT_SIZE_08") \
    item_(FONT_SIZE_12, "FONT_SIZE_12") \
    item_(FONT_SIZE_16, "FONT_SIZE_16") \
    item_(FONT_SIZE_24, "FONT_SIZE_24") \
    item_(FONT_SIZE_24_BOLD, "FONT_SIZE_24_BOLD") \
    item_(FONT_SIZE_32, "FONT_SIZE_32") \
    item_(FONT_SIZE_32_BOLD, "FONT_SIZE_32_BOLD") \
    item_(FONT_SIZE_40, "FONT_SIZE_40") \
    item_(FONT_SIZE_40_BOLD, "FONT_SIZE_40_BOLD")

HPS_ENUM_DECLARE(font_size, font_size, FONT_SIZE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* PAL_FONT_SIZE_H */
