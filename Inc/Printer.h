#ifndef _PRINTER_H_
#define _PRINTER_H_
//=============================================================================================================
#include "../Inc/CommonTypes.h"


#include "../Inc/Common.h"
#include "../Inc/FontManagement.h"
//#include <arabic_farsi_api.h>
#include "../Inc/arabic_farsi_api.h"
//=============================================================================================================
#define PRINTER_IS_Success												0x00
#define PRINTER_IS_BUSY													0x01
#define PRINTER_HAS_NOT_PAPER											0x02
#define PRINTER_FORMAT_OF_DATA_PACKET_HAS_ERROR							0x03
#define PRINTER_HAS_PROBLEM												0x04
#define PRINTER_IS_OVER_HEATING											0x08
#define PRINTER_VOLTAGE_IS_TOO_LOW										0x09
#define PRINTER_IS_UNFINISHED											0xF0
#define PRINTER_HAS_NOT_FONT											0xFC
#define PRINTER_PACKAGE_IS_TOO_LONG										0xFE
//=============================================================================================================
typedef ST_FONT PrinterFont;
char m_PrintText[5 * 1024];
//=============================================================================================================


unsigned char printer_initialize();
int printer_selectPrinterFont(PrinterFont *SingleCodeFont, PrinterFont *MultiCodeFont);
void printer_setPrintingFont(unsigned char asciiFont, unsigned char extendedFont);
void printer_feedPrintingPaper(short pixel);
unsigned char printer_printLogo(unsigned char *logo);
unsigned char printer_start();
unsigned char printer_getStatus();
void printer_setLeftBoundaryCharacter(unsigned short indent);
void printer_setFontWidth(int singleCodingFontWidth, int multiCodingFontWidth);
void printer_setFontHeight(int singleCodingFontHeight, int multiCodingFontHeight);
//=============================================================================================================
unsigned char printer_arabic_printStringOnThisPosition(unsigned char *inputString);
unsigned short printer_arabic_setLeftIndent(unsigned short indent);
unsigned short printer_arabic_setRightIndent(unsigned short indent);
unsigned short printer_arabic_setLineSpacing(unsigned short indent);
void printer_arabic_setFontWidth(unsigned char flag);
void printer_arabic_setFontHeight(unsigned char flag);
void printer_arabic_optimizeLineFromTopAndBottom(unsigned char flag, unsigned char maxBlank);
void printer_arabic_setReverseModePrinting(unsigned char flag, unsigned char  fillLine);
void printer_arabic_setAlign(unsigned char align);
int printer_arabic_getStringWidthBasedOnCurrentPrinterFont(unsigned char *inputString);
//=============================================================================================================
void printer_arabicFont_initialize();
//=============================================================================================================









int printer_getLengthWidth(void);
void printer_feedPaper(void);
void printer_open(void);
void printer_close(void);
unsigned char printer_isExsitPaper();
void printer_PrintLineRev(char* szText);
void printer_PrintLine(char* szText, char Align);
unsigned char printer_flush(unsigned char* result);
void printer_printSpecialServicesLogo();
void printer_printShaparakLogo(unsigned char bHeader);
void printer_PrintBarCode(char* szText, char Align);
//=============================================================================================================

#endif


