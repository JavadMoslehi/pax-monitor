#include "app/menu/raster_view.h"
#include "app/menu/menu.h"
#include "app/i18n/language.h"
#include "hal/ui/hal_display.h"
#include "hal/device/hal_lcd.h"
#include "pal/ui/pal_screen_io.h"
#include "hps/string/hps_fixed_str.h"
#include "hps/string/cstr.h"

enum {
    APP_MENU_FORMAT_CAP = 256,
    APP_MENU_TITLE_CAP = 2 * MENU_TITLE_LENGTH + 1
};

static void display_copy_bounded(char *dst, size_t dst_cap, const char *src) {
    if (!dst || dst_cap == 0u) return;
    if (!src) {
        dst[0] = '\0';
        return;
    }
    hps_cstr_copy_padded(dst, src, dst_cap - 1u);
    dst[dst_cap - 1u] = '\0';
}

void display_show_menu(Menu *menu) {
    int visible_count;
    int max_visible;
    int row;

    if (!menu) return;

    max_visible = screen_get_maximum_menu_items_which_can_be_showed();
    if (max_visible <= 0) return;
    if (hal_raster_enabled() && raster_menu(menu,max_visible)) return;
    {
        hps_cstr_define(titleBuf, 2 * MENU_TITLE_LENGTH);
        display_show_menu_title(menu_get_rendered_title(menu, titleBuf, sizeof(titleBuf)));
    }
    if (menu->selected_index > menu->top_index + (max_visible - 1)) {
        menu->top_index = menu->selected_index - (max_visible - 1);
    }
    if (menu->selected_index < menu->top_index) {
        menu->top_index = menu->selected_index;
    }
    if (menu->top_index < 1) {
        menu->top_index = 1;
    }

    visible_count = ((menu->submenu.length - menu->top_index) > (max_visible - 1))
        ? max_visible
        : (menu->submenu.length - menu->top_index + 1);
    if (visible_count < 0) visible_count = 0;

    screen_arabic_font_set_align(lang_is_rtl(lang_get()) ? PAL_TEXT_ALIGN_RIGHT : PAL_TEXT_ALIGN_LEFT);

    for (row = 0; row < visible_count; ++row) {
        hps_cstr_define(szTempMenu, APP_MENU_FORMAT_CAP);
        hps_cstr_define(itemTitle, APP_MENU_TITLE_CAP);

        int item_idx = menu->top_index + row - 1;
        Menu *item = (item_idx >= 0 && item_idx < (int)menu->submenu.length) ? menu->submenu.data[item_idx] : NULL;
        if (!item) continue;

        menu_get_rendered_title(item, itemTitle, sizeof(itemTitle));
        display_format_menu(
            szTempMenu,
            menu->top_index + row,
            itemTitle,
            ((menu->top_index + visible_count) <= (int)menu->submenu.length) && (row == (max_visible - 1)),
            (menu->top_index > 1) && (row == 0)
        );

        if ((menu->top_index + row) == menu->selected_index) {
            display_show_text_hightlight(row + 1, 0, szTempMenu);
        } else {
            display_show_text(row + 1, 0, szTempMenu);
        }
    }

    for (row = visible_count + 1; row <= max_visible; ++row) {
        display_show_text(row, 0, "                    ");
    }
    screen_arabic_font_set_align(PAL_TEXT_ALIGN_RIGHT);
}

void display_format_menu(char *result, int menu_number, char *sz_menu_title, bool b_last_item, bool b_first_item) {
    if (!result) return;
    {
        hps_cstr_define(temp, APP_MENU_FORMAT_CAP);
        hps_cstr_define(menu_title, APP_MENU_TITLE_CAP);
        display_copy_bounded(menu_title, sizeof(menu_title), sz_menu_title);
        if (lang_is_rtl(lang_get())) {
            hps_cstr_format(temp, sizeof(temp), " %d-%s", menu_number, menu_title);
        } else {
            hps_cstr_format(temp, sizeof(temp), " %d. %s", menu_number, menu_title);
        }

        if (b_last_item || b_first_item) {
            int n_width = 0;
            if (screen_is_color()) {
                n_width = 300;
            } else {
                int n_temp = 0;
                screen_get_size(&n_width, &n_temp);
            }
            {
                int n_str_width = screen_arabic_font_get_string_width((unsigned char *)temp);
                int n_space_width = screen_arabic_font_get_string_width((unsigned char *)" ");
                while (n_space_width > 0 && (n_str_width + n_space_width < n_width) && (hps_cstr_length(temp) + 2u < sizeof(temp))) {
                    hps_cstr_append_unbounded(temp, " ");
                    n_str_width += n_space_width;
                }
            }
        }
        display_copy_bounded(result, 256u, temp);
    }
}

void display_show_menu_title(const char *sz_menu_title) {
    hps_cstr_field(sz_temp, (2 * MENU_TITLE_LENGTH + 2) - 1u);
    hps_cstr_format(sz_temp, sizeof(sz_temp), " %s", sz_menu_title ? sz_menu_title : "");
    screen_show_string_on_center(0, sz_temp);
}
