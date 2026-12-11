#ifndef HPS_UI_HPS_MENU_ACTION_FN_H
#define HPS_UI_HPS_MENU_ACTION_FN_H

#include "hps/ui/hps_menu_result.h"

#ifdef __cplusplus
extern "C" {
#endif

struct hps_menu_s;

typedef hps_menu_result_t (*hps_menu_action_fn)(struct hps_menu_s *node, void *ctx);

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_MENU_ACTION_FN_H */
