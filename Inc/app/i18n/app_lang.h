#ifndef APP_APP_LANG_H
#define APP_APP_LANG_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum app_Lang_e {
        LANG_FA = 0,   /* فارسی (RTL) */
        LANG_EN = 1,   /* English (LTR) */
        /* Future languages can be appended right here:
         * LANG_AR = 2,
         * LANG_TR = 3,
         */
        LANG_COUNT
    } app_lang_t;

#define APP_LANG_ITEMS(item_) \
    item_(LANG_FA, "LANG_FA") \
    item_(LANG_EN, "LANG_EN") \
    item_(LANG_COUNT, "LANG_COUNT")

HPS_ENUM_DECLARE(app_lang_t, app_lang, APP_LANG_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_APP_LANG_H */
