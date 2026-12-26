#include "app/ui/ui_dialog_lines.h"
#include "app/i18n/text.h"
#include <assert.h>
int main(void)
{
    ui_dialog_lines_t lines = ui_dialog_lines_make(0);
    unsigned int i;
    assert(!ui_dialog_lines_add(NULL, "x"));
    assert(!ui_dialog_lines_add(&lines, NULL));
    assert(!ui_dialog_lines_add(&lines, ""));
    assert(!lines.count);
    assert(ui_dialog_lines_add_blank(&lines));
    assert(lines.count == 1 && !lines.text[0][0]);
    for (i = 1; i < UI_DIALOG_ROW_COUNT; ++i)
        assert(ui_dialog_lines_add(&lines, TXT(AMOUNT_RIAL)));
    assert(!ui_dialog_lines_add_blank(&lines));
    assert(!ui_dialog_lines_add(&lines, "overflow"));
    assert(lines.count == UI_DIALOG_ROW_COUNT);
    {
        ui_dialog_lines_t saved;
        uint8_t text[80];
        assert(ui_dialog_lines_copy(&saved, &lines) == &saved);
        assert(ui_dialog_lines_equals(&lines, &saved));
        assert(ui_dialog_lines_to_string(&saved, text, sizeof(text)) == text);
        assert(ui_dialog_lines_move(&lines, &saved) == &lines);
        assert(ui_dialog_lines_is_default(&saved));
        saved.count = UI_DIALOG_ROW_COUNT + 1u;
        assert(!ui_dialog_lines_is_valid(&saved));
    }
    assert(!ui_dialog_lines_init(NULL, 2));
    assert(ui_dialog_lines_init(&lines, 2) == &lines);
    assert(lines.dlg_type == 2 && lines.count == 0u);
    for (i = 0; i < UI_DIALOG_ROW_COUNT; ++i) assert(!lines.text[i]);
    return 0;
}
