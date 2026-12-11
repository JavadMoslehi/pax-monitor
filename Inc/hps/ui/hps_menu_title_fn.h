#ifndef HPS_UI_HPS_MENU_TITLE_FN_H
#define HPS_UI_HPS_MENU_TITLE_FN_H

#include "hps/ui/hps_menu_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef const char *(*hps_menu_title_fn)(hps_menu_t *node, char *buf, size_t cap, void *ctx);

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_MENU_TITLE_FN_H */
