#ifndef HPS_UI_HPS_MENU_GUARD_FN_H
#define HPS_UI_HPS_MENU_GUARD_FN_H

#include "hps/base/hps_policy.h"

#ifdef __cplusplus
extern "C" {
#endif

struct hps_menu_s;

typedef bool              (*hps_menu_guard_fn)(const struct hps_menu_s *node, void *ctx);

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_MENU_GUARD_FN_H */
