#ifndef HPS_UI_HPS_MENU_SESSION_H
#define HPS_UI_HPS_MENU_SESSION_H

#include "hps/ui/hps_ui_ops.h"
#include "hps/ui/hps_menu_title_fn.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_menu_session_s {
    const hps_ui_ops_t *ops;
    void               *ops_ctx;
    hps_menu_title_fn   resolve_title; /* optional: if NULL, uses node->title directly */
    uint32_t            idle_timeout_ms;
    int32_t             page_step;     /* items jumped on HPS_KEY_MENU (0 -> max_visible) */
} hps_menu_session_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_MENU_SESSION_H */
