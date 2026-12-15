#ifndef HPS_UI_HPS_MENU_TYPE_H
#define HPS_UI_HPS_MENU_TYPE_H
#include "hps/string/hps_fixed_str.h"

#include "hps/ui/hps_menu_action_fn.h"
#include "hps/ui/hps_menu_guard_fn.h"
#include "hps/ui/hps_menu_limits.h"

#ifdef __cplusplus
extern "C" {
#endif

struct hps_menu_s;

typedef struct hps_menu_s {
    hps_cstr_field(title, (HPS_MENU_TITLE_MAX) - 1u);
    const void         *tag;           /* optional brand/i18n descriptor (e.g. const i18n_text_t*) */
    hps_menu_action_fn  action;
    hps_menu_guard_fn   guard;
    void               *user_ctx;      /* per-node context passed to action/guard */

    int32_t             selected_index;/* 1-based index into children [1..child_count] */
    int32_t             top_index;     /* 1-based first visible row */

    int32_t             child_count;
    struct hps_menu_s  *children[HPS_MENU_MAX_CHILDREN];
} hps_menu_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_MENU_TYPE_H */
