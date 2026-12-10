#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include "app/primitive_types.h"
#include "app/menu_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DSP_LINE1    0
#define DSP_LINE2    0x01
#define DSP_LINE3    0x02
#define DSP_LINE4    0x04
#define DSP_LINE5    0x08
#define DSP_LINE6    0x10
#define DSP_LINE7    0x20
#define DSP_LINE8    0x40
#define DSP_LINE2_7  0x21

typedef struct display_ops_s {
    void    (*clear)(void);
    void    (*clear_line)(int32_t line);
    void    (*set_backlight)(uint8_t mode);
    void    (*set_icon)(uint8_t icon, uint8_t mode);
    bool    (*is_color)(void);
    int32_t (*max_cols)(void);
    int32_t (*max_rows)(void);
    int32_t (*char_width)(void);
    int32_t (*row_height)(void);
    void    (*draw_text)(int32_t line, int32_t col, const char *text);
    void    (*draw_text_aligned)(const char *text, int32_t line, int32_t align);
    void    (*draw_text_center)(int32_t line, const char *text);
    void    (*draw_text_highlight)(int32_t line, int32_t col, const char *text);
    void    (*draw_title)(const char *title);
    void    (*show_menu)(Menu *menu);
    int32_t (*draw_image)(const char *file_name, int32_t line);
    int32_t (*start_gif)(int32_t x, int32_t y, char *file_name);
    int32_t (*stop_gif)(int32_t gif_id);
    void    (*beep_error)(void);
} display_ops_t;

const display_ops_t *display_ops_get(void);

void display_show_text(int n_line, int n_row, const char *sz_text);
/* Text drawing accepts UTF-8. The PAX driver encodes it for the device. */
void display_show_text_l(int n_line, int n_row, const char *sz_text);
void display_show_text_from_right(int n_line, int n_row, const char *sz_text);
void display_show_text_hightlight(int n_line, int n_row, const char *sz_text);
void screen_show_string_on_center(int n_line, const char *sz_text);
void display_show_text_center_new(int n_line, const char *sz_text);
void display_get_text_center(int n_line, const char *sz_text);
void display_get_text_center_new(int n_line, const char *sz_text);
void display_show_text_title(const char *sz_text);
void display_show_menu_title(const char *sz_menu_title);
void display_message(const char *input_message, int line_number, int how_to_align);
void display_convert_number_to_persian(char *sz_text);

void dis_clear_screen_new(void);
void display_beep_not_ok(void);

void display_show_menu(Menu *menu);
void display_format_menu(char *result, int menu_number, char *sz_menu_title, bool b_last_item, bool b_first_item);
void dis_show_text_from_right2(int n_line, int n_row, const char *sz_text);
int  display_image(const char *fileName, int i_line);
int  display_gif_start(int starting_x_coordinate, int starting_y_coordinate, char *image_file_name);
int  display_gif_stop(int gif_number);

#ifdef __cplusplus
}
#endif

#endif /* __DISPLAY_H__ */
