#include "hal/device/hal_lcd.h"
#include "hps/memory/hps_memory.h"
//=============================================================================================================
#include "pal/sdk/arabic_farsi_api.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "app/protocol/messaging.h"
#include "app/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
//=============================================================================================================
unsigned char screen_arabic_font_display_string_at_coordinate(unsigned char *input_string, unsigned short x_coordinate, unsigned short y_coordinate) {
	char text[256];
	font_prepare_pax_text((const char *)input_string, text, sizeof(text));
	return ArScrPrintAtXY(x_coordinate, y_coordinate, (unsigned char *)text);
}
unsigned char screen_arabic_font_display_string_at_current_coordinate(unsigned char *input_string) {
	char text[256];
	font_prepare_pax_text((const char *)input_string, text, sizeof(text));
	return ArScrPrint((unsigned char *)text);
}
unsigned char screen_arabic_font_display_string_at_x_coordinate(unsigned char *input_string, unsigned short x_coordinate) {
	char text[256];
	font_prepare_pax_text((const char *)input_string, text, sizeof(text));
	return ArScrPrintAtX(x_coordinate, (unsigned char *)text);
}
unsigned char screen_arabic_font_display_string_at_y_coordinate(unsigned char *input_string, unsigned short y_coordinate) {
	char text[256];
	font_prepare_pax_text((const char *)input_string, text, sizeof(text));
	return ArScrPrintAtY(y_coordinate, (unsigned char *)text);
}
unsigned short screen_arabic_font_set_left_indent(unsigned short indent) {
	return ArScrLeftIndent(indent);
}
unsigned short screen_arabic_font_set_right_indent(unsigned short indent) {
	return ArScrRightIndent(indent);
}
unsigned short screen_arabic_font_set_line_spacing(unsigned short indent) {
	return ArScrLineSpacing(indent);
}
void screen_arabic_font_set_font_width(unsigned char flag) {
	ArScrDoubleWidth(flag);
}
void screen_arabic_font_set_font_height(unsigned char flag) {
	ArScrDoubleHeight(flag);
}
void screen_arabic_font_optimize_line_from_top_and_bottom(unsigned char flag, unsigned char maxBlank) {
	ArScrLineHeightOptimize(flag, maxBlank);
}
void screen_arabic_font_set_reverse_mode(unsigned char flag, unsigned char  fillLine) {
	ArScrReverse(flag, fillLine);
}
void screen_arabic_font_set_align(unsigned char align) {
	ArScrAlign(align);
}
int screen_arabic_font_get_string_width(unsigned char *input_string) {
	char text[256];
	font_prepare_pax_text((const char *)input_string, text, sizeof(text));
	return ArScrGetStrWidth((unsigned char *)text);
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
    ScrGetLcdSize(width, height);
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
	ScrClrRect(0, line_number * screen_get_row_height(), 320, (line_number + 1) * screen_get_row_height() - 1);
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
	ScrCls();
	//-----------------------------------------------------------------------------------------------------------------------------
}
void screen_set_back_light(unsigned char mode) {
	ScrBackLight(mode);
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
	screen_arabic_font_set_align(AR_ALIGN_RIGHT);
}
//=============================================================================================================
int screen_color_get_lcd_information(lcd_information *lcdInformation) {
	return CLcdGetInfo(lcdInformation);
}
int screen_color_set_fore_ground_color(unsigned int rgbColor) {
	return CLcdSetFgColor(rgbColor);
}
int screen_color_set_back_ground_color(unsigned int rgbColor) {
	return CLcdSetBgColor(rgbColor);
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
	return CLcdClrLine(startline, endline);
}
int screen_color_gif_start(const char* gifFileName, int x_coordinate, int y_coordinate) {
	int gif_no = 0;
	switch (screen_is_color()) {
	case true:
		gif_no = CLcdBgDrawGif(x_coordinate, y_coordinate, gifFileName);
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
		result = CLcdBgClrGif(gif_number);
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
	ScrSetIcon(icon, mode);
}

//=================================================================================================================================
//lcd_touch

