#ifndef _MENU_TYPES_H
#define _MENU_TYPES_H

#include "app/base/primitive_types.h"
#include "app/i18n/language.h"
#include "hps/string/hps_fixed_str.h"
#include <hps/container/hps_fixed_vec.h>

#include "app/menu/menu_result.h"


#include "app/menu/menu_action_fn.h"
#include "app/menu/menu_guard_fn.h"

#include "app/menu/menu_types_limits.h"


#include "app/menu/menu_batch_in_page_for_monitor.h"


#include "app/menu/menu_title_text.h"
struct menu_s;
#include "app/menu/menu_submenu.h"

#include "app/menu/menu_type.h"


/* Menu Initializer Macros for Simplicity */
#define MENU_I18N_INIT(fa_txt_, en_txt_)  { .fa = (fa_txt_), .en = (en_txt_) }
#define MENU_INIT(fa_title_, en_title_, act_, aobj_, asize_, grd_, gobj_, gsize_) \
    { \
        .i18n = MENU_I18N_INIT(fa_title_, en_title_), \
        .action = (act_), \
        .action_obj = (aobj_), .action_size = (asize_), \
        .guard_obj = (gobj_), .guard_size = (gsize_), \
        .guard = (grd_), \
        .selected_index = 0, \
        .top_index = 0 \
    }


//====================================================================
void menu_traverse_down(menu_t* menu);
void menu_traverse_up(menu_t* menu);
void menu_next_group(menu_t* menu);
void menu_go_to_index(menu_t* menu, char key_pressed);
bool menu_validate_guard(const menu_t* menu);
bool menu_validate_gaurd(menu_t* menu);
menu_result_t menu_action(menu_t* menu);
menu_t* menu_get_submenu(menu_t* menu);
//=====================================================================

#endif /* _MENU_TYPES_H */
