#include "pal/sdk/Display.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "pal/sdk/Font.h"
#include "pal/sdk/arabic_farsi_api.h"
#include "app/utility.h"
#include "app/menu.h"
#include "hal/device/hal_lcd.h"
#include "pal/pal_bitmap.h"
#include <stdio.h>
#include <string.h>

static void display_copy_bounded(char *dst, size_t dst_cap, const char *src) {
    if (!dst || dst_cap == 0u) return;
    if (!src) {
        dst[0] = '\0';
        return;
    }
    strncpy(dst, src, dst_cap - 1u);
    dst[dst_cap - 1u] = '\0';
}

static void display_render_aligned(int line, int col, const char *text, int align, bool to_pax_ps) {
    char buf[256];
    display_copy_bounded(buf, sizeof(buf), text);
    if (to_pax_ps) {
        font_str_to_pax_ps(buf, screen_get_maximum_column(), false);
    }
    if (align >= 0) {
        screen_arabic_font_set_align((unsigned char)align);
    }
    screen_arabic_font_display_string_at_coordinate(
        (unsigned char *)buf,
        (unsigned short)(col * screen_get_character_width()),
        (unsigned short)(line * screen_get_row_height())
    );
    if (align >= 0) {
        screen_arabic_font_set_align(AR_ALIGN_RIGHT);
    }
}

static void display_clear_and_center(int n_line, const char *sz_text, bool wide_line3) {
    if (n_line == 4 || (wide_line3 && n_line == 3)) {
        ScrClrLine((unsigned char)((n_line * 2) - 1), (unsigned char)((n_line * 2) + 2));
    } else if (n_line != 0) {
        ScrClrLine((unsigned char)(n_line * 2), (unsigned char)(n_line * 2));
    }
    display_render_aligned(n_line, 0, sz_text, AR_ALIGN_CENTER, false);
}

int display_gif_start(int starting_x_coordinate, int starting_y_coordinate, char *image_file_name) {
    if (!image_file_name || !screen_is_color()) return 0;
    return CLcdBgDrawGif(starting_x_coordinate, starting_y_coordinate, image_file_name);
}

int display_gif_stop(int gif_number) {
    if (!screen_is_color()) return 0;
    return screen_color_gif_stop((unsigned int)gif_number);
}

void display_beep_not_ok(void) {
    BeepF(0, 400);
    BeepF(4, 200);
    BeepF(0, 400);
}

void display_convert_number_to_persian(char *sz_text) {
    size_t i;
    size_t len;
    if (!sz_text) return;
    len = strlen(sz_text);
    for (i = 0u; i < len; ++i) {
        if ('0' <= sz_text[i] && sz_text[i] <= '9') {
            sz_text[i] = (char)(sz_text[i] + 80);
        }
    }
}

void display_show_text_l(int n_line, int n_row, const char *sz_text) {
    display_render_aligned(n_line, n_row, sz_text, AR_ALIGN_LEFT, true);
}

void display_show_text(int n_line, int n_row, const char *sz_text) {
    display_render_aligned(n_line, n_row, sz_text, -1, false);
}

void display_show_text_hightlight(int n_line, int n_row, const char *sz_text) {
    screen_arabic_font_set_reverse_mode(1, 1);
    display_show_text(n_line, n_row, sz_text);
    screen_arabic_font_set_reverse_mode(0, 0);
}

void display_show_text_from_right(int n_line, int n_row, const char *sz_text) {
    display_render_aligned(n_line, n_row, sz_text, AR_ALIGN_LEFT, false);
}

void display_show_text_center_new(int n_line, const char *sz_text) {
    display_render_aligned(n_line, 0, sz_text, AR_ALIGN_CENTER, false);
}

void screen_show_string_on_center(int n_line, const char *sz_text) {
    display_render_aligned(n_line, 0, sz_text, AR_ALIGN_CENTER, false);
}

int display_image(const char *fileName, int i_line) {
    int n_width = 0;
    int n_height = 0;
    if (!fileName) return -1;
    ScrGetLcdSize(&n_width, &n_height);
    return bmp_draw_bg_image(n_width - 20, i_line * 20, fileName);
}

void display_message(const char *input_message, int line_number, int how_to_align) {
    display_render_aligned(line_number, 0, input_message, how_to_align, false);
}

void display_get_text_center(int n_line, const char *sz_text) {
    display_clear_and_center(n_line, sz_text, false);
}

void display_get_text_center_new(int n_line, const char *sz_text) {
    display_clear_and_center(n_line, sz_text, true);
}

void display_show_text_title(const char *sz_text) {
    screen_arabic_font_set_reverse_mode(1, 1);
    display_render_aligned(0, 0, sz_text, AR_ALIGN_CENTER, false);
    screen_arabic_font_set_reverse_mode(0, 1);
}

void display_show_menu(Menu *menu) {
    int visible_count;
    int max_visible;
    int row;

    if (!menu) return;

    max_visible = screen_get_maximum_menu_items_which_can_be_showed();
    if (max_visible <= 0) return;
    {
        char titleBuf[64] = { 0 };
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

    screen_arabic_font_set_align(lang_is_rtl(lang_get()) ? AR_ALIGN_RIGHT : AR_ALIGN_LEFT);

    for (row = 0; row < visible_count; ++row) {
        hps_cstr_define(szTempMenu, 256);
        hps_cstr_define(itemTitle, 64);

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
    screen_arabic_font_set_align(AR_ALIGN_RIGHT);
}

void display_format_menu(char *result, int menu_number, char *sz_menu_title, bool b_last_item, bool b_first_item) {
    if (!result) return;
    {
        hps_cstr_define(temp, 256);
        hps_cstr_define(menu_title, 64);
        display_copy_bounded(menu_title, sizeof(menu_title), sz_menu_title);
        if (lang_is_rtl(lang_get())) {
            snprintf(temp, sizeof(temp), " %d-%s", menu_number, menu_title);
        } else {
            snprintf(temp, sizeof(temp), " %d. %s", menu_number, menu_title);
        }

        if (b_last_item || b_first_item) {
            int n_width = 0;
            if (screen_is_color()) {
                n_width = 300;
            } else {
                int n_temp = 0;
                ScrGetLcdSize(&n_width, &n_temp);
            }
            {
                int n_str_width = screen_arabic_font_get_string_width((unsigned char *)temp);
                int n_space_width = screen_arabic_font_get_string_width((unsigned char *)" ");
                while (n_space_width > 0 && (n_str_width + n_space_width < n_width) && (strlen(temp) + 2u < sizeof(temp))) {
                    strcat(temp, " ");
                    n_str_width += n_space_width;
                }
            }
        }
        display_copy_bounded(result, 256u, temp);
    }
}

void display_show_menu_title(const char *sz_menu_title) {
    char sz_temp[64];
    snprintf(sz_temp, sizeof(sz_temp), " %s", sz_menu_title ? sz_menu_title : "");
    screen_show_string_on_center(0, sz_temp);
}

void dis_clear_screen_new(void) {
    screen_clear();
}

void dis_show_text_from_right2(int n_line, int n_row, const char *sz_text) {
    display_show_text_from_right(n_line, n_row, sz_text);
}

static void dsp_if_clear(void)                                                { screen_clear(); }
static void dsp_if_clear_line(int32_t line)                                   { screen_clear_line((int)line); }
static void dsp_if_set_backlight(uint8_t mode)                                { screen_set_back_light(mode); }
static void dsp_if_set_icon(uint8_t icon, uint8_t mode)                       { screen_icon_set(icon, mode); }
static bool dsp_if_is_color(void)                                             { return (screen_is_color() != 0); }
static int32_t dsp_if_max_cols(void)                                          { return (int32_t)screen_get_maximum_column(); }
static int32_t dsp_if_max_rows(void)                                          { return (int32_t)screen_get_maximum_row(); }
static int32_t dsp_if_char_width(void)                                        { return (int32_t)screen_get_character_width(); }
static int32_t dsp_if_row_height(void)                                        { return (int32_t)screen_get_row_height(); }
static void dsp_if_draw_text(int32_t line, int32_t col, const char *text)     { display_show_text((int)line, (int)col, text); }
static void dsp_if_draw_aligned(const char *text, int32_t line, int32_t al)   { display_message(text, (int)line, (int)al); }
static void dsp_if_draw_center(int32_t line, const char *text)                { screen_show_string_on_center((int)line, text); }
static void dsp_if_draw_highlight(int32_t line, int32_t col, const char *t)   { display_show_text_hightlight((int)line, (int)col, t); }
static void dsp_if_draw_title(const char *title)                              { display_show_menu_title(title); }
static void dsp_if_show_menu(Menu *menu)                                      { display_show_menu(menu); }
static int32_t dsp_if_draw_image(const char *file_name, int32_t line)         { return (int32_t)display_image(file_name, (int)line); }
static int32_t dsp_if_start_gif(int32_t x, int32_t y, char *file_name)        { return (int32_t)display_gif_start((int)x, (int)y, file_name); }
static int32_t dsp_if_stop_gif(int32_t gif_id)                                { return (int32_t)display_gif_stop((int)gif_id); }
static void dsp_if_beep_error(void)                                           { display_beep_not_ok(); }

static const display_ops_t s_display_ops = {
    dsp_if_clear,
    dsp_if_clear_line,
    dsp_if_set_backlight,
    dsp_if_set_icon,
    dsp_if_is_color,
    dsp_if_max_cols,
    dsp_if_max_rows,
    dsp_if_char_width,
    dsp_if_row_height,
    dsp_if_draw_text,
    dsp_if_draw_aligned,
    dsp_if_draw_center,
    dsp_if_draw_highlight,
    dsp_if_draw_title,
    dsp_if_show_menu,
    dsp_if_draw_image,
    dsp_if_start_gif,
    dsp_if_stop_gif,
    dsp_if_beep_error
};

const display_ops_t *display_ops_get(void) {
    return &s_display_ops;
}
