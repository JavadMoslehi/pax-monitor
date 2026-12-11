#ifndef APP_PAGE_TEXT_LIST_H
#define APP_PAGE_TEXT_LIST_H

#include "hps/container/hps_fixed_vec.h"
#include "app/ui/page_text_capacity.h"

hps_vec_declare(page_text_list, const char *, PAGE_TEXT_CAPACITY);

#ifdef __cplusplus
extern "C" {
#endif

/* Borrow text for this call. NULL entries reserve blank lines.
 * Five entries start on row 0. Shorter lists start on row 1. */
bool ui_show_cstr_items(int dlg_type, const page_text_list_t *items);

#ifdef __cplusplus
}
#endif

#endif /* APP_PAGE_TEXT_LIST_H */
