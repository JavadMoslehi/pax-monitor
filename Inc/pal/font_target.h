#ifndef PAL_FONT_TARGET_H
#define PAL_FONT_TARGET_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum font_target_e {
    FONT_TARGET_DISPLAY = 0,
    FONT_TARGET_PRINTER
} font_target;

#define FONT_TARGET_ITEMS(item_) \
    item_(FONT_TARGET_DISPLAY, "FONT_TARGET_DISPLAY") \
    item_(FONT_TARGET_PRINTER, "FONT_TARGET_PRINTER")

HPS_ENUM_DECLARE(font_target, font_target, FONT_TARGET_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* PAL_FONT_TARGET_H */
