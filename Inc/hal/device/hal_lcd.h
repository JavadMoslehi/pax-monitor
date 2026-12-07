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
typedef ST_LCD_INFO LcdInformation;
typedef TS_ATTR_T TouchLcdAttribute;
typedef TS_POINT_T TouchLcdPoint;
//=============================================================================================================
unsigned char screen_arabicFont_displayStringAtCoordinate(unsigned char *inputString, unsigned short xCoordinate, unsigned short yCoordinate);
unsigned char screen_arabicFont_displayStringAtCurrentCoordinate(unsigned char *inputString);
unsigned char screen_arabicFont_displayStringAtXCoordinate(unsigned char *inputString, unsigned short xCoordinate);
unsigned char screen_arabicFont_displayStringAtYCoordinate(unsigned char *inputString, unsigned short yCoordinate);
unsigned short screen_arabicFont_setLeftIndent(unsigned short indent);
unsigned short screen_arabicFont_setRightIndent(unsigned short indent);
unsigned short screen_arabicFont_setLineSpacing(unsigned short indent);
void screen_arabicFont_setFontWidth(unsigned char flag);
void screen_arabicFont_setFontHeight(unsigned char flag);
void screen_arabicFont_optimizeLineFromTopAndBottom(unsigned char flag, unsigned char maxBlank);
void screen_arabicFont_setReverseMode(unsigned char flag, unsigned char  fillLine);
void screen_arabicFont_setAlign(unsigned char align);
int screen_arabicFont_getStringWidth(unsigned char *inputString);
//=============================================================================================================
int screen_getMaximumMenuItemsWhichCanBeShowed(void);
int screen_getMaximumColumn(void);
int screen_getMaximumRow(void);
int screen_getCharacterWidth(void);
int screen_getRowHeight(void);
void screen_clearLine(int lineNumber);
void screen_clear(void);
void screen_setBackLight(unsigned char mode);
//=============================================================================================================
void screen_arabicFont_initialize();
//=============================================================================================================
int screen_color_getLcdInformation(LcdInformation *lcdInformation);
int screen_color_setForeGroundColor(unsigned int rgbColor);
int screen_color_setBackGroundColor(unsigned int rgbColor);

//=============================================================================================================
unsigned char lcd_isColor();
//=============================================================================================================

//int screen_color_setBackGroundImage(const char* imageFileName, hps_coordinate_t coordinate);
int screen_color_clearLine(unsigned int startline, unsigned int endline);
int screen_color_gif_start(const char* gifFileName, int xCoordinate, int yCoordinate);
int screen_color_gif_stop(unsigned int gifNumber);

unsigned char screen_isColor();
//=============================================================================================================
void screen_icon_set(unsigned char icon, unsigned char mode);

#endif
