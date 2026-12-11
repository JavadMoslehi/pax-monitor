#ifndef APP_TEXT_ALIGNMENT_H
#define APP_TEXT_ALIGNMENT_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

enum TEXT_ALIGNMENT {
    ALIGN_LEFT,
    ALIGN_CENTER,
    ALIGN_RIGHT
};

#define TEXT_ALIGNMENT_ITEMS(item_) \
    item_(ALIGN_LEFT, "ALIGN_LEFT") \
    item_(ALIGN_CENTER, "ALIGN_CENTER") \
    item_(ALIGN_RIGHT, "ALIGN_RIGHT")

HPS_ENUM_DECLARE(enum TEXT_ALIGNMENT, text_alignment, TEXT_ALIGNMENT_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_TEXT_ALIGNMENT_H */
