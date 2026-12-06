#ifndef _FONT_MANAGEMENT_H_
#define _FONT_MANAGEMENT_H_

#include "Font.h"
#include "Language.h"

#define FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT      FONT_SIZE_08
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT      FONT_SIZE_12
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT      FONT_SIZE_16
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT      FONT_SIZE_24
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD FONT_SIZE_24_BOLD
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT      FONT_SIZE_32
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD FONT_SIZE_32_BOLD
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_40_DOTS_HEIGHT      FONT_SIZE_40
#define FONET_MANAGEMENT_SCREEN_INDEX_OF_40_DOTS_HEIGHT_BOLD FONT_SIZE_40_BOLD

#define FONET_MANAGEMENT_PRINTER_INDEX_OF_08_DOTS_HEIGHT      FONT_SIZE_08
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_12_DOTS_HEIGHT      FONT_SIZE_12
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_16_DOTS_HEIGHT      FONT_SIZE_16
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_24_DOTS_HEIGHT      FONT_SIZE_24
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_24_DOTS_HEIGHT_BOLD FONT_SIZE_24_BOLD
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT      FONT_SIZE_32
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD FONT_SIZE_32_BOLD
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT      FONT_SIZE_40
#define FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD FONT_SIZE_40_BOLD
#define FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT                FONT_PRINTER_DEFAULT_SIZE

typedef struct {
    unsigned int  printerFileHandle;
    unsigned char printerFileName[50 + 1];
    unsigned int  screenFileHandle;
    unsigned char screenFileName[50 + 1];
} FontManagement;

#define screenFontFileHandle  g_display_font_handle
#define printerFontFileHandle g_printer_font_handle

unsigned int  fontManagement_arabic_openFontFile(unsigned char *fontFileName);
void          fontManagement_arabic_closeFontFile(unsigned int fontFileHandle);
unsigned char fontManagement_arabic_selectScreenFont(unsigned int fontFileHandle, unsigned char fontIndex);
unsigned char fontManagement_arabic_selectPrinterFont(unsigned int fontFileHandle, unsigned char fontIndex);
char          fontManagement_arabic_getDisplay(int index);
char          fontManagement_arabic_convertCharacterToAscii(char c);
char          fontManagement_arabic_convertCharacterToPaxPS(char c);
void          fontManagement_arabic_convertStringToAscii(char *szText, int nLen, int bRev);
void          fontManagement_arabic_convertStringToPaxPS(char *szText, int nLen, int bRev);
unsigned int  fontManagement_utf8ToPaxPS(const char *utf8, char *outCp1256, unsigned int outCap);
unsigned int  fontManagement_paxPsToUtf8(const char *cp1256, char *outUtf8, unsigned int outCap);
char         *fontManagement_utf8ToPaxPSRing(const char *utf8);

#ifndef TR_CP1256
#  define TR_CP1256(fa_str_, en_str_) fontManagement_utf8ToPaxPSRing(TR((fa_str_), (en_str_)))
#endif
void          fontManagement_arabic_selectFont(int bScr, int nNewIndex);
int           fontManagement_arabic_initialize(void);
void          fontManagement_arabic_cleanUp(void);
void          fontManagement_arabic_changeD210Font(void);

#endif /* _FONT_MANAGEMENT_H_ */
