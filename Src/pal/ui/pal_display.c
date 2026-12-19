#include <posapi.h>
#include "pal/device/pal_system.h"
#include "pal/ui/pal_display.h"
#include "pal/ui/pal_screen_io.h"
#include "pal/ui/pal_bitmap.h"
#include "hal/device/hal_lcd.h"
#include "hps/string/hps_fixed_str.h"
#include "hps/string/cstr.h"

static void display_render_aligned(int line, int col, const char *text, int align) {
    if (align >= 0) {
        screen_arabic_font_set_align((unsigned char)align);
    }
    screen_arabic_font_display_string_at_coordinate(
        (unsigned char *)text,
        (unsigned short)(col * screen_get_character_width()),
        (unsigned short)(line * screen_get_row_height())
    );
    if (align >= 0) {
        screen_arabic_font_set_align(PAL_TEXT_ALIGN_RIGHT);
    }
}

static void display_clear_and_center(int n_line, const char *sz_text, bool wide_line3) {
    if (wide_line3 && n_line == 3) {
        /* Physical line 5 belongs to the lower half of prompt row 2. */
        ScrClrLine(6, 8);
    } else if (n_line == 4) {
        ScrClrLine((unsigned char)((n_line * 2) - 1), (unsigned char)((n_line * 2) + 2));
    } else if (n_line != 0) {
        ScrClrLine((unsigned char)(n_line * 2), (unsigned char)(n_line * 2));
    }
    display_render_aligned(n_line, 0, sz_text, PAL_TEXT_ALIGN_CENTER);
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
    pal_system_beep_freq(0, 400);
    pal_system_beep_freq(4, 200);
    pal_system_beep_freq(0, 400);
}

void display_convert_number_to_persian(char *sz_text) {
    size_t i;
    size_t len;
    if (!sz_text) return;
    len = hps_cstr_length(sz_text);
    for (i = 0u; i < len; ++i) {
        if ('0' <= sz_text[i] && sz_text[i] <= '9') {
            sz_text[i] = (char)(sz_text[i] + 80);
        }
    }
}

void display_show_text_l(int n_line, int n_row, const char *sz_text) {
    display_render_aligned(n_line, n_row, sz_text, PAL_TEXT_ALIGN_LEFT);
}

void display_show_text(int n_line, int n_row, const char *sz_text) {
    display_render_aligned(n_line, n_row, sz_text, -1);
}

void display_show_text_hightlight(int n_line, int n_row, const char *sz_text) {
    screen_arabic_font_set_reverse_mode(1, 1);
    display_show_text(n_line, n_row, sz_text);
    screen_arabic_font_set_reverse_mode(0, 0);
}

void display_show_text_from_right(int n_line, int n_row, const char *sz_text) {
    display_render_aligned(n_line, n_row, sz_text, PAL_TEXT_ALIGN_LEFT);
}

void display_show_text_center_new(int n_line, const char *sz_text) {
    display_render_aligned(n_line, 0, sz_text, PAL_TEXT_ALIGN_CENTER);
}

void screen_show_string_on_center(int n_line, const char *sz_text) {
    display_render_aligned(n_line, 0, sz_text, PAL_TEXT_ALIGN_CENTER);
}

int display_image(const char *file_name, int line) {
    return bmp_draw_icon_image(file_name, line);
}

void display_message(const char *input_message, int line_number, int how_to_align) {
    display_render_aligned(line_number, 0, input_message, how_to_align);
}

void display_get_text_center(int n_line, const char *sz_text) {
    display_clear_and_center(n_line, sz_text, false);
}

void display_get_text_center_new(int n_line, const char *sz_text) {
    display_clear_and_center(n_line, sz_text, true);
}

void display_show_text_title(const char *sz_text) {
    screen_arabic_font_set_reverse_mode(1, 1);
    display_render_aligned(0, 0, sz_text, PAL_TEXT_ALIGN_CENTER);
    screen_arabic_font_set_reverse_mode(0, 1);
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
static void dsp_if_show_menu(struct menu_s *menu)                                      { display_show_menu(menu); }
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
