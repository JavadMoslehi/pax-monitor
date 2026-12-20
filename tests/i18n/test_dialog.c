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
    return 0;
}
