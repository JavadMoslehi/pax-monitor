#ifndef APP_MENU_RESULT_H
#define APP_MENU_RESULT_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum menu_result_e {
    MENU_STAY = 0,
    MENU_EXIT_ALL
} menu_result;
typedef menu_result menu_result_t;

#define MENU_RESULT_ITEMS(item_) \
    item_(MENU_STAY, "MENU_STAY") \
    item_(MENU_EXIT_ALL, "MENU_EXIT_ALL")

HPS_ENUM_DECLARE(menu_result, menu_result, MENU_RESULT_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_MENU_RESULT_H */
