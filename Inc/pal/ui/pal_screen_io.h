#ifndef PAL_UI_PAL_SCREEN_IO_H
#define PAL_UI_PAL_SCREEN_IO_H


#ifdef __cplusplus
extern "C" {
#endif

void pal_screen_clear(void);
void pal_screen_backlight(unsigned char mode);
void pal_screen_cursor(unsigned char x, unsigned char y);
unsigned char pal_screen_select_font(unsigned char size);
void pal_screen_draw_logo(unsigned char *image);
void pal_screen_clear_rect(int left, int top, int right, int bottom);
void pal_screen_size(int *width, int *height);
int pal_screen_set_foreground(unsigned int color);
int pal_screen_set_background(unsigned int color);
int pal_screen_clear_rows(unsigned int first, unsigned int last);
int pal_screen_start_animation(int x, int y, const char *path);
int pal_screen_stop_animation(unsigned int animation);
unsigned char pal_screen_write_at(unsigned short x, unsigned short y, unsigned char *text);
unsigned char pal_screen_write(unsigned char *text);
unsigned char pal_screen_write_at_x(unsigned short x, unsigned char *text);
unsigned char pal_screen_write_at_y(unsigned short y, unsigned char *text);
unsigned short pal_screen_set_left_indent(unsigned short indent);
unsigned short pal_screen_set_right_indent(unsigned short indent);
unsigned short pal_screen_set_line_spacing(unsigned short spacing);
void pal_screen_set_double_width(unsigned char enabled);
void pal_screen_set_double_height(unsigned char enabled);
void pal_screen_optimize_line_height(unsigned char enabled, unsigned char max_blank);
void pal_screen_set_reverse(unsigned char enabled, unsigned char fill);
int pal_screen_text_width(unsigned char *text);
void pal_screen_align(unsigned char align);
void pal_screen_set_icon(unsigned char icon, unsigned char mode);
int pal_screen_dimensions(unsigned int *width, unsigned int *height);
int pal_screen_draw_text(unsigned int x, unsigned int y, const char *text);
int pal_screen_print_text(const char *text);
enum { PAL_TEXT_ALIGN_RIGHT, PAL_TEXT_ALIGN_CENTER, PAL_TEXT_ALIGN_LEFT };
#ifdef __cplusplus
}
#endif

#endif
