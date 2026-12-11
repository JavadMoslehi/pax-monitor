#ifndef HPS_UI_HPS_KEY_H
#define HPS_UI_HPS_KEY_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_key_e {
    HPS_KEY_NONE   = 0,
    HPS_KEY_0      = '0',
    HPS_KEY_1      = '1',
    HPS_KEY_2      = '2',
    HPS_KEY_3      = '3',
    HPS_KEY_4      = '4',
    HPS_KEY_5      = '5',
    HPS_KEY_6      = '6',
    HPS_KEY_7      = '7',
    HPS_KEY_8      = '8',
    HPS_KEY_9      = '9',
    HPS_KEY_00     = 0x10,
    HPS_KEY_ENTER  = 0x0D,
    HPS_KEY_CANCEL = 0x1B,
    HPS_KEY_CLEAR  = 0x08,
    HPS_KEY_UP     = 0x26,
    HPS_KEY_DOWN   = 0x28,
    HPS_KEY_MENU   = 0x24,
    HPS_KEY_ALPHA  = 0x11,
    HPS_KEY_FUNC   = 0x12
} hps_key_t;

#define HPS_KEY_ITEMS(item_) \
    item_(HPS_KEY_NONE, "HPS_KEY_NONE") \
    item_(HPS_KEY_0, "HPS_KEY_0") \
    item_(HPS_KEY_1, "HPS_KEY_1") \
    item_(HPS_KEY_2, "HPS_KEY_2") \
    item_(HPS_KEY_3, "HPS_KEY_3") \
    item_(HPS_KEY_4, "HPS_KEY_4") \
    item_(HPS_KEY_5, "HPS_KEY_5") \
    item_(HPS_KEY_6, "HPS_KEY_6") \
    item_(HPS_KEY_7, "HPS_KEY_7") \
    item_(HPS_KEY_8, "HPS_KEY_8") \
    item_(HPS_KEY_9, "HPS_KEY_9") \
    item_(HPS_KEY_00, "HPS_KEY_00") \
    item_(HPS_KEY_ENTER, "HPS_KEY_ENTER") \
    item_(HPS_KEY_CANCEL, "HPS_KEY_CANCEL") \
    item_(HPS_KEY_CLEAR, "HPS_KEY_CLEAR") \
    item_(HPS_KEY_UP, "HPS_KEY_UP") \
    item_(HPS_KEY_DOWN, "HPS_KEY_DOWN") \
    item_(HPS_KEY_MENU, "HPS_KEY_MENU") \
    item_(HPS_KEY_ALPHA, "HPS_KEY_ALPHA") \
    item_(HPS_KEY_FUNC, "HPS_KEY_FUNC")

HPS_ENUM_DECLARE(hps_key_t, hps_key, HPS_KEY_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_KEY_H */
