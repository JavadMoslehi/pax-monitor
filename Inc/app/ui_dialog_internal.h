#ifndef APP_UI_DIALOG_INTERNAL_H
#define APP_UI_DIALOG_INTERNAL_H

#include "hps/base/hps_bool_type.h"

#ifdef __cplusplus
extern "C" {
#endif

bool ui_show_dialog_internal(int n_dlg_type, const char* szLine0, const char* szLine1, const char* szLine2, const char* szLine3, const char* szLine4);

#ifdef __cplusplus
}
#endif

#endif /* APP_UI_DIALOG_INTERNAL_H */
