#ifndef _LCD_H_
#define _LCD_H_
//=============================================================================================================
#include <posapi.h>
//=============================================================================================================
#include "hps/geometry/coordinate.h"
//=============================================================================================================
#define SCREEN_BACK_LIGHT_TURN_OFF					0
#define SCREEN_BACK_LIGHT_TURN_ON_FOR_1_MINUTE		1
#define SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS		2
//=================================================================================================================================
#define SCREEN_ICON_ENABLE							(unsigned char)OPENICON
#define SCREEN_ICON_DISABLE							(unsigned char)CLOSEICON
//=================================================================================================================================
#define SCREEN_ICON_PHONE							(unsigned char)ICON_PHONE
#define SCREEN_ICON_SIGNAL							(unsigned char)ICON_SIGNAL
#define SCREEN_ICON_PRINTER							(unsigned char)ICON_PRINTER
#define SCREEN_ICON_IC_CARD							(unsigned char)ICON_ICCARD
#define SCREEN_ICON_LOCK							(unsigned char)ICON_LOCK
#define SCREEN_ICON_SPEACKER						(unsigned char)ICON_SPEAKER
#define SCREEN_ICON_BATTERY							(unsigned char)ICON_BATTERY
#define SCREEN_ICON_UP								(unsigned char)ICON_UP
#define SCREEN_ICON_DOWN							(unsigned char)ICON_DOWN
#define SCREEN_ICON_BLUETOOTH						(unsigned char)ICON_BT
#define SCREEN_ICON_WIFI							(unsigned char)ICON_WIFI
#define SCREEN_ICON_LAN								(unsigned char)ICON_LAN
//=================================================================================================================================
#include "hal/device/lcd_information.h"
#include "hal/device/touch_lcd_attribute.h"
#include "hal/device/touch_lcd_point.h"
//=============================================================================================================
/* Text output and width measurement accept UTF-8. */
unsigned char screen_arabic_font_display_string_at_coordinate(unsigned char *input_string, unsigned short x_coordinate, unsigned short y_coordinate);
unsigned char screen_arabic_font_display_string_at_current_coordinate(unsigned char *input_string);
unsigned char screen_arabic_font_display_string_at_x_coordinate(unsigned char *input_string, unsigned short x_coordinate);
unsigned char screen_arabic_font_display_string_at_y_coordinate(unsigned char *input_string, unsigned short y_coordinate);
unsigned short screen_arabic_font_set_left_indent(unsigned short indent);
unsigned short screen_arabic_font_set_right_indent(unsigned short indent);
unsigned short screen_arabic_font_set_line_spacing(unsigned short indent);
void screen_arabic_font_set_font_width(unsigned char flag);
void screen_arabic_font_set_font_height(unsigned char flag);
void screen_arabic_font_optimize_line_from_top_and_bottom(unsigned char flag, unsigned char maxBlank);
void screen_arabic_font_set_reverse_mode(unsigned char flag, unsigned char  fillLine);
void screen_arabic_font_set_align(unsigned char align);
int screen_arabic_font_get_string_width(unsigned char *input_string);
//=============================================================================================================
int screen_get_maximum_menu_items_which_can_be_showed(void);
void screen_get_size(int *width, int *height);
int screen_get_maximum_column(void);
int screen_get_maximum_row(void);
int screen_get_character_width(void);
int screen_get_row_height(void);
void screen_clear_line(int line_number);
void screen_clear(void);
void screen_set_back_light(unsigned char mode);
//=============================================================================================================
void screen_arabic_font_initialize();
//=============================================================================================================
int screen_color_get_lcd_information(lcd_information *lcdInformation);
int screen_color_set_fore_ground_color(unsigned int rgbColor);
int screen_color_set_back_ground_color(unsigned int rgbColor);

//=============================================================================================================
unsigned char lcd_is_color();
//=============================================================================================================

//int screen_color_setBackGroundImage(const char* imageFileName, hps_coordinate_t coordinate);
int screen_color_clear_line(unsigned int startline, unsigned int endline);
int screen_color_gif_start(const char* gifFileName, int x_coordinate, int y_coordinate);
int screen_color_gif_stop(unsigned int gif_number);

unsigned char screen_is_color();
//=============================================================================================================
void screen_icon_set(unsigned char icon, unsigned char mode);

#endif
