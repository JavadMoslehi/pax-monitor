#ifndef APP_MENU_SUBMENU_H
#define APP_MENU_SUBMENU_H

#include "hps/container/hps_fixed_vec.h"
#include "app/menu/menu_types_limits.h"

struct menu_s;

hps_vec_declare(menu_submenu, struct menu_s *, MENU_MAXIMUM_NUMBER_OF_SUB_MENU);

#endif /* APP_MENU_SUBMENU_H */
