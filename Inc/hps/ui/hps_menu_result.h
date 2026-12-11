#ifndef HPS_UI_HPS_MENU_RESULT_H
#define HPS_UI_HPS_MENU_RESULT_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_menu_result_e {
    HPS_MENU_STAY     = 0,
    HPS_MENU_EXIT_ALL = 1
} hps_menu_result_t;

#define HPS_MENU_RESULT_ITEMS(item_) \
    item_(HPS_MENU_STAY, "HPS_MENU_STAY") \
    item_(HPS_MENU_EXIT_ALL, "HPS_MENU_EXIT_ALL")

HPS_ENUM_DECLARE(hps_menu_result_t, hps_menu_result, HPS_MENU_RESULT_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_MENU_RESULT_H */
