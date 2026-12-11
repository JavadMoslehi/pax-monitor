#include "pal/ui/pal_screen_io.h"
#include "hal/device/hal_lcd.h"
#include "hps/memory/hps_memory.h"
//=============================================================================================================
#include "app/base/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "hal/ui/hal_display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "hal/storage/hal_storage.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "app/ui/app_ui.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
//=============================================================================================================
unsigned char screen_arabic_font_display_string_at_coordinate(unsigned char *input_string, unsigned short x_coordinate, unsigned short y_coordinate) {
	return pal_screen_write_at(x_coordinate, y_coordinate, input_string);
}
unsigned char screen_arabic_font_display_string_at_current_coordinate(unsigned char *input_string) {
	return pal_screen_write(input_string);
}
unsigned char screen_arabic_font_display_string_at_x_coordinate(unsigned char *input_string, unsigned short x_coordinate) {
	return pal_screen_write_at_x(x_coordinate, input_string);
}
unsigned char screen_arabic_font_display_string_at_y_coordinate(unsigned char *input_string, unsigned short y_coordinate) {
	return pal_screen_write_at_y(y_coordinate, input_string);
}
unsigned short screen_arabic_font_set_left_indent(unsigned short indent) {
	return pal_screen_set_left_indent(indent);
}
unsigned short screen_arabic_font_set_right_indent(unsigned short indent) {
	return pal_screen_set_right_indent(indent);
}
unsigned short screen_arabic_font_set_line_spacing(unsigned short indent) {
	return pal_screen_set_line_spacing(indent);
}
void screen_arabic_font_set_font_width(unsigned char flag) {
	pal_screen_set_double_width(flag);
}
void screen_arabic_font_set_font_height(unsigned char flag) {
	pal_screen_set_double_height(flag);
}
void screen_arabic_font_optimize_line_from_top_and_bottom(unsigned char flag, unsigned char maxBlank) {
	pal_screen_optimize_line_height(flag, maxBlank);
}
void screen_arabic_font_set_reverse_mode(unsigned char flag, unsigned char  fillLine) {
	pal_screen_set_reverse(flag, fillLine);
}
void screen_arabic_font_set_align(unsigned char align) {
	pal_screen_align(align);
}
int screen_arabic_font_get_string_width(unsigned char *input_string) {
	return pal_screen_text_width(input_string);
}
//=============================================================================================================
int screen_get_maximum_menu_items_which_can_be_showed(void) {
	switch (screen_is_color()) {
	case true:
		return terminalConfig.options.display.compact_mode ? 3 : 4;
	case false:
		return 3;
	}
	return 4;
}
void screen_get_size(int *width, int *height)
{
    pal_screen_size(width, height);
}

int screen_get_maximum_column(void) {
	return 26;
}
int screen_get_maximum_row(void) {
	return 9;
}
int screen_get_character_width(void) {
	switch (screen_is_color()) {
	case true:
		return terminalConfig.options.display.compact_mode ? 6 : 12;
	case false:
		return 6;

	}
	return 12;
}
int screen_get_row_height(void) {
	switch (screen_is_color()) {
	case true:
		return terminalConfig.options.display.compact_mode ? 16 : 36;
	case false:
		return 16;
	}
	return 36;
}
void screen_clear_line(int line_number) {
	pal_screen_clear_rect(0, line_number * screen_get_row_height(), 320, (line_number + 1) * screen_get_row_height() - 1);
}
void screen_clear(void) {

	//=============================================================================================================================
	switch (screen_is_color()) {
	case true:
		//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_DARK_BLUE));
		////-----------------------------------------------------------------------------------------------------------------------------
		//screen_color_setBackGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));


		screen_color_set_fore_ground_color(terminal_config_get_default_fore_ground_color());
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_color_set_back_ground_color(terminal_config_get_default_back_ground_color());
		break;
	case false:
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	pal_screen_clear();
	//-----------------------------------------------------------------------------------------------------------------------------
}
void screen_set_back_light(unsigned char mode) {
	pal_screen_backlight(mode);
}
//==============================================================================================================
void screen_arabic_font_initialize() {
	screen_arabic_font_set_reverse_mode(0, 0);
	screen_arabic_font_set_left_indent(0);
	screen_arabic_font_set_right_indent(0);
	screen_arabic_font_set_font_width(0);
	screen_arabic_font_set_font_height(0);
	screen_arabic_font_set_line_spacing(0);
	screen_arabic_font_optimize_line_from_top_and_bottom(0, 0);
	screen_arabic_font_set_align(PAL_TEXT_ALIGN_RIGHT);
}
//=============================================================================================================
int screen_color_get_lcd_information(lcd_information *lcdInformation) {
	return pal_screen_dimensions(&lcdInformation->width, &lcdInformation->height);
}
int screen_color_set_fore_ground_color(unsigned int rgbColor) {
	return pal_screen_set_foreground(rgbColor);
}
int screen_color_set_back_ground_color(unsigned int rgbColor) {
	return pal_screen_set_background(rgbColor);
}


//=============================================================================================================
unsigned char lcd_is_color() {
	lcd_information lcd;
	hps_zero_obj(lcd);
	screen_color_get_lcd_information(&lcd);
	if (lcd.height > 65) {
		return true;
	}
	else {
		return false;
	}
	return false;
}

//=============================================================================================================

//int screen_color_setBackGroundBoxColor() {
//	return CLcdBgDrawBox(uint left, uint top, uint right, uint bottom, uint color);
//}
int screen_color_clear_line(unsigned int startline, unsigned int endline) {
	return pal_screen_clear_rows(startline, endline);
}
int screen_color_gif_start(const char* gifFileName, int x_coordinate, int y_coordinate) {
	int gif_no = 0;
	switch (screen_is_color()) {
	case true:
		gif_no = pal_screen_start_animation(x_coordinate, y_coordinate, gifFileName);
		break;
	case false:
		break;
	}
	return gif_no;
}
int screen_color_gif_stop(unsigned int gif_number) {
	int result = 0;
	switch (screen_is_color()) {
	case true:
		result = pal_screen_stop_animation(gif_number);
		break;
	case false:
		break;
	}
	return result;
}

unsigned char screen_is_color() {

	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		return true;

	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
		return false;
	}
	return false;
}
//=================================================================================================================================
void screen_icon_set(unsigned char icon, unsigned char mode) {
	pal_screen_set_icon(icon, mode);
}

//=================================================================================================================================
//lcd_touch

