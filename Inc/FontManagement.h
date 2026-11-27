#ifndef _FONT_MANAGEMENT_H_
#define _FONT_MANAGEMENT_H_
//=================================================================================================================================
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT			1
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT			2
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT			3
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT			4
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD	5
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT			6
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD	7
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_40_DOTS_HEIGHT			8
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_40_DOTS_HEIGHT_BOLD	9
//=================================================================================================================================
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_08_DOTS_HEIGHT			1
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_12_DOTS_HEIGHT			2
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_16_DOTS_HEIGHT			3
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_24_DOTS_HEIGHT			4
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_24_DOTS_HEIGHT_BOLD		5
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT			6
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD		7
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT			8
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD		9
//=================================================================================================================================
//#define FONET_MANAGEMENT_SCREEN_INDEX_DEFAULT   FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT
#define FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT   FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT
//=================================================================================================================================
typedef struct {
	unsigned int printerFileHandle;
	unsigned char printerFileName[50 + 1];
	//-------------------------------------------
	unsigned int screenFileHandle;
	unsigned char screenFileName[50 + 1];
}FontManagement;
////=================================================================================================================================
//FileManagement* printerFileManagement;
//FileManagement* screenFileManagement;
////=================================================================================================================================
unsigned int screenFontFileHandle;
unsigned int printerFontFileHandle;
//=================================================================================================================================
unsigned int fontManagement_arabic_openFontFile(unsigned char *fontFileName);
void fontManagement_arabic_closeFontFile(unsigned int fontFileHandle);
unsigned char fontManagement_arabic_selectScreenFont(unsigned int fontFileHandle, unsigned char fontIndex);
unsigned char fontManagement_arabic_selectPrinterFont(unsigned int fontFileHandle, unsigned char fontIndex);
//=============================================================================================================
char fontManagement_arabic_getDisplay(int index);
char fontManagement_arabic_convertCharacterToAscii(char c);
char fontManagement_arabic_convertCharacterToPaxPS(char c);
void fontManagement_arabic_convertStringToAscii(char* szText, int nLen, int bRev);
void fontManagement_arabic_convertStringToPaxPS(char* szText, int nLen, int bRev);
unsigned int fontManagement_utf8ToPaxPS(const char* utf8, char* outCp1256, unsigned int outCap);
void fontManagement_arabic_selectFont(int bScr, int nNewIndex);
int fontManagement_arabic_initialize(void);
void fontManagement_arabic_cleanUp(void);
void fontManagement_arabic_changeD210Font(void);
//=============================================================================================================

#endif


