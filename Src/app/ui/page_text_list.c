#include "app/ui/page_text_list.h"
#include "app/ui/ui_dialog_internal.h"

bool ui_show_cstr_items(int dlg_type, const page_text_list_t *items)
{
    const char *args[PAGE_TEXT_CAPACITY] = { NULL };
    size_t start;
    size_t i;

    if (items == NULL || hps_vec_len(*items) > hps_vec_cap(*items)) {
        return false;
    }

    start = hps_vec_is_full(*items) ? 0u : 1u;
    for (i = 0u; i < hps_vec_len(*items); ++i) {
        args[start + i] = hps_vec_data(*items)[i];
    }

    return ui_show_dialog_internal(
        dlg_type, args[0], args[1], args[2], args[3], args[4]);
}
