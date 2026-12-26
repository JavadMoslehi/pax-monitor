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
ui_dialog_lines_t *ui_dialog_lines_init(ui_dialog_lines_t *self, int dlg_type);
/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
ui_dialog_lines_t *(ui_dialog_lines_default)(ui_dialog_lines_t *self);
ui_dialog_lines_t *(ui_dialog_lines_copy)(ui_dialog_lines_t *self, const ui_dialog_lines_t *other);
ui_dialog_lines_t *(ui_dialog_lines_move)(ui_dialog_lines_t *self, ui_dialog_lines_t *other);
void (ui_dialog_lines_clear)(ui_dialog_lines_t *self);
void (ui_dialog_lines_swap)(ui_dialog_lines_t *a, ui_dialog_lines_t *b);
bool (ui_dialog_lines_is_valid)(const ui_dialog_lines_t *self);
bool (ui_dialog_lines_equals)(const ui_dialog_lines_t *a, const ui_dialog_lines_t *b);
bool (ui_dialog_lines_is_default)(const ui_dialog_lines_t *self);
uint8_t *(ui_dialog_lines_to_string)(const ui_dialog_lines_t *self, uint8_t *buffer, size_t capacity);

ui_dialog_lines_t (ui_dialog_lines_value)(int dlg_type);
ui_dialog_lines_t (ui_dialog_lines_make)(int dlg_type);
#define ui_dialog_lines_make ui_dialog_lines_value


bool ui_dialog_lines_add_blank(ui_dialog_lines_t *self);
/* Borrow a nonempty string. Invalid input leaves the list unchanged. */
bool ui_dialog_lines_add(ui_dialog_lines_t *self, const char *text);

/* Text must remain valid until this call returns. A full list starts at row 0.
 * A shorter list starts at row 1, just like ui_show_dialog(). */
bool ui_dialog_lines_show(const ui_dialog_lines_t *items);

#ifdef __cplusplus
}
#endif

#endif /* APP_UI_DIALOG_LINES_H */
