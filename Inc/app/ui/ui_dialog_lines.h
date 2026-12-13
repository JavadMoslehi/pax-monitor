#ifndef APP_UI_DIALOG_LINES_H
#define APP_UI_DIALOG_LINES_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { UI_DIALOG_ROW_COUNT = 5 };

typedef struct ui_dialog_lines_s {
    const char *text[UI_DIALOG_ROW_COUNT];
    size_t count;
    int dlg_type;
} ui_dialog_lines_t;


#define UI_DIALOG_LINES_INIT_BY_DIALOG_TYPE(dlg_type) { { NULL }, (0u), (dlg_type) }

#define UI_DIALOG_LINES_ZERO_INIT UI_DIALOG_LINES_INIT_BY_DIALOG_TYPE(0)
ui_dialog_lines_t ui_dialog_lines_make(int dlg_type);


/* Initialize the list before use. Appending borrows text and reserves one
 * line even for NULL or an empty string. Failure leaves the list unchanged. */
bool ui_dialog_lines_add(ui_dialog_lines_t *self, const char *text);

/* Text must remain valid until this call returns. A full list starts at row 0.
 * A shorter list starts at row 1, just like ui_show_dialog(). */
bool ui_dialog_lines_show(const ui_dialog_lines_t *items);

#ifdef __cplusplus
}
#endif

#endif /* APP_UI_DIALOG_LINES_H */
