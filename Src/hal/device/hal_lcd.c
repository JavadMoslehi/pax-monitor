#include "hal/device/hal_lcd.h"
//=============================================================================================================
#include "pal/pax/sdk/arabic_farsi_api.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/pax/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/pax/sdk/FileManagement.h"
#include "hps/hps_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/pax/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/pax/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
//=============================================================================================================
unsigned char screen_arabicFont_displayStringAtCoordinate(unsigned char *inputString, unsigned short xCoordinate, unsigned short yCoordinate) {
	return ArScrPrintAtXY(xCoordinate, yCoordinate, inputString);
}
unsigned char screen_arabicFont_displayStringAtCurrentCoordinate(unsigned char *inputString) {
	return ArScrPrint(inputString);
}
unsigned char screen_arabicFont_displayStringAtXCoordinate(unsigned char *inputString, unsigned short xCoordinate) {
	return ArScrPrintAtX(xCoordinate, inputString);
}
unsigned char screen_arabicFont_displayStringAtYCoordinate(unsigned char *inputString, unsigned short yCoordinate) {
	return ArScrPrintAtY(yCoordinate, inputString);
}
unsigned short screen_arabicFont_setLeftIndent(unsigned short indent) {
	return ArScrLeftIndent(indent);
}
unsigned short screen_arabicFont_setRightIndent(unsigned short indent) {
	return ArScrRightIndent(indent);
}
unsigned short screen_arabicFont_setLineSpacing(unsigned short indent) {
	return ArScrLineSpacing(indent);
}
void screen_arabicFont_setFontWidth(unsigned char flag) {
	ArScrDoubleWidth(flag);
}
void screen_arabicFont_setFontHeight(unsigned char flag) {
	ArScrDoubleHeight(flag);
}
void screen_arabicFont_optimizeLineFromTopAndBottom(unsigned char flag, unsigned char maxBlank) {
	ArScrLineHeightOptimize(flag, maxBlank);
}
void screen_arabicFont_setReverseMode(unsigned char flag, unsigned char  fillLine) {
	ArScrReverse(flag, fillLine);
}
void screen_arabicFont_setAlign(unsigned char align) {
	ArScrAlign(align);
}
int screen_arabicFont_getStringWidth(unsigned char *inputString) {
	return ArScrGetStrWidth(inputString);
}
//=============================================================================================================
int screen_getMaximumMenuItemsWhichCanBeShowed(void) {
	switch (screen_isColor()) {
	case true:
		return terminalConfig.reserved[11] ? 3 : 4;
	case false:
		return 3;
	}
	return 4;
}
int screen_getMaximumColumn(void) {
	return 26;
}
int screen_getMaximumRow(void) {
	return 9;
}
int screen_getCharacterWidth(void) {
	switch (screen_isColor()) {
	case true:
		return terminalConfig.reserved[11] ? 6 : 12;
	case false:
		return 6;

	}
	return 12;
}
int screen_getRowHeight(void) {
	switch (screen_isColor()) {
	case true:
		return terminalConfig.reserved[11] ? 16 : 36;
	case false:
		return 16;
	}
	return 36;
}
void screen_clearLine(int lineNumber) {
	ScrClrRect(0, lineNumber * screen_getRowHeight(), 320, (lineNumber + 1) * screen_getRowHeight() - 1);
}
void screen_clear(void) {

	//=============================================================================================================================
	switch (screen_isColor()) {
	case true:
		//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_DARK_BLUE));
		////-----------------------------------------------------------------------------------------------------------------------------
		//screen_color_setBackGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));


		screen_color_setForeGroundColor(terminalConfig_getDefaultForeGroundColor());
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_color_setBackGroundColor(terminalConfig_getDefaultBackGroundColor());
		break;
	case false:
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	ScrCls();
	//-----------------------------------------------------------------------------------------------------------------------------
}
void screen_setBackLight(unsigned char mode) {
	ScrBackLight(mode);
}
//==============================================================================================================
void screen_arabicFont_initialize() {
	screen_arabicFont_setReverseMode(0, 0);
	screen_arabicFont_setLeftIndent(0);
	screen_arabicFont_setRightIndent(0);
	screen_arabicFont_setFontWidth(0);
	screen_arabicFont_setFontHeight(0);
	screen_arabicFont_setLineSpacing(0);
	screen_arabicFont_optimizeLineFromTopAndBottom(0, 0);
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}
//=============================================================================================================
int screen_color_getLcdInformation(LcdInformation *lcdInformation) {
	return CLcdGetInfo(lcdInformation);
}
int screen_color_setForeGroundColor(unsigned int rgbColor) {
	return CLcdSetFgColor(rgbColor);
}
int screen_color_setBackGroundColor(unsigned int rgbColor) {
	return CLcdSetBgColor(rgbColor);
}


//=============================================================================================================
unsigned char lcd_isColor() {
	LcdInformation lcd;
	memset(&lcd, 0, sizeof(lcd));
	screen_color_getLcdInformation(&lcd);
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
int screen_color_clearLine(unsigned int startline, unsigned int endline) {
	return CLcdClrLine(startline, endline);
}
int screen_color_gif_start(const char* gifFileName, int xCoordinate, int yCoordinate) {
	int gifNo = 0;
	switch (screen_isColor()) {
	case true:
		gifNo = CLcdBgDrawGif(xCoordinate, yCoordinate, gifFileName);
		break;
	case false:
		break;
	}
	return gifNo;
}
int screen_color_gif_stop(unsigned int gifNumber) {
	int result = 0;
	switch (screen_isColor()) {
	case true:
		result = CLcdBgClrGif(gifNumber);
		break;
	case false:
		break;
	}
	return result;
}

unsigned char screen_isColor() {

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

