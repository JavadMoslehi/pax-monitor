#ifndef APP_MENU_TYPE_H
#define APP_MENU_TYPE_H

#include "app/i18n/i18n.h"
#include "app/menu/menu_action_fn.h"
#include "app/menu/menu_guard_fn.h"
#include "app/menu/menu_title_text.h"
#include "app/menu/menu_submenu.h"

struct menu_s;

typedef struct menu_s {
    i18n_t          i18n;
    hps_cstr_field(title, 2 * MENU_TITLE_LENGTH); /* UTF-8 or legacy menu text. */
    menu_action_fn_t action;
    menu_guard_fn_t  guard;
    void *action_obj;
    size_t action_size;
    void *guard_obj;
    size_t guard_size;
    int             selected_index;
    int             top_index;
    hps_vec_field(submenu, menu_submenu_t);
} menu_t;
typedef menu_t Menu;

#endif /* APP_MENU_TYPE_H */
