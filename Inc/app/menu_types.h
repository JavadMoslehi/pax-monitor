#ifndef _MENU_TYPES_H
#define _MENU_TYPES_H

#include "app/primitive_types.h"
#include "app/language.h"
#include "hps/string/hps_fixed_str.h"
#include <hps/container/hps_fixed_vec.h>

typedef enum menu_result_e {
    MENU_STAY = 0,
    MENU_EXIT_ALL
} menu_result;

typedef menu_result menu_result_t;

typedef menu_result (*menu_action_fn_t)(void);
typedef bool        (*menu_guard_fn_t)(void);

#define MENU_TITLE_LENGTH               40
#define MENU_MAXIMUM_NUMBER_OF_SUB_MENU 16

enum {
    MENU_BATCH_IN_PAGE_FOR_MONITOR = 4,
};


typedef struct menu_s {
    i18n_t          i18n;
    hps_cstr_field(title, 2 * MENU_TITLE_LENGTH); /* UTF-8 or legacy menu text. */
    menu_action_fn_t action;
    menu_guard_fn_t  guard;
    int             selected_index;
    int             top_index;
    hps_vec_field(submenu, struct menu_s*, MENU_MAXIMUM_NUMBER_OF_SUB_MENU);
} menu_t;
typedef menu_t Menu;

/* Menu Initializer Macros for Simplicity */
#define MENU_I18N_INIT(fa_txt_, en_txt_)  { .fa = (fa_txt_), .en = (en_txt_) }
#define MENU_INIT(fa_title_, en_title_, act_, grd_) \
    { \
        .i18n = MENU_I18N_INIT(fa_title_, en_title_), \
        .action = (act_), \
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
