#ifndef _PRINTER_H_
#define _PRINTER_H_

#include "app/primitive_types.h"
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
#include "pal/pax/sdk/Font.h"
#include "pal/pax/sdk/arabic_farsi_api.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING             0
#define SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING           1
#define SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_OFF                  0
#define SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON                   1
#define SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED           2
#define SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON_AND_AUTOPRINTING  3
#define SETTINGS_OF_PAPER_RECIEPT_BILL_IS_OFF                      0
#define SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON                       1
#define SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF                 0
#define SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON                  1

typedef enum {
    PRINT_TYPE_HEADER  = 1,
    PRINT_TYPE_REMNENT = 2,
    PRINT_TYPE_FULL    = 3
} PrintType;

#define PRINTER_IS_Success                       0x00
#define PRINTER_IS_BUSY                          0x01
#define PRINTER_HAS_NOT_PAPER                    0x02
#define PRINTER_FORMAT_OF_DATA_PACKET_HAS_ERROR  0x03
#define PRINTER_HAS_PROBLEM                      0x04
#define PRINTER_IS_OVER_HEATING                  0x08
#define PRINTER_VOLTAGE_IS_TOO_LOW               0x09
#define PRINTER_IS_UNFINISHED                    0xF0
#define PRINTER_HAS_NOT_FONT                     0xFC
#define PRINTER_PACKAGE_IS_TOO_LONG              0xFE

typedef ST_FONT PrinterFont;
extern char m_PrintText[5 * 1024];

typedef struct printer_ops_s {
    uint8_t (*init)(void);
    void    (*open)(void);
    void    (*close)(void);
    uint8_t (*status)(void);
    bool    (*has_paper)(void);
    int32_t (*line_width_chars)(void);
    void    (*feed_pixels)(int16_t pixels);
    void    (*feed_line)(void);
    void    (*print_line)(char *text, char align);
    void    (*print_line_rev)(char *text);
    uint8_t (*print_logo)(uint8_t *logo);
    void    (*print_barcode)(char *text, char align);
    bool    (*flush)(uint8_t *out_result);
} printer_ops_t;

const printer_ops_t *printer_ops_get(void);

unsigned char  printer_initialize(void);
int            printer_selectPrinterFont(PrinterFont *SingleCodeFont, PrinterFont *MultiCodeFont);
void           printer_setPrintingFont(unsigned char asciiFont, unsigned char extendedFont);
void           printer_feedPrintingPaper(short pixel);
unsigned char  printer_printLogo(unsigned char *logo);
unsigned char  printer_start(void);
unsigned char  printer_getStatus(void);
void           printer_setLeftBoundaryCharacter(unsigned short indent);
void           printer_setFontWidth(int singleCodingFontWidth, int multiCodingFontWidth);
void           printer_setFontHeight(int singleCodingFontHeight, int multiCodingFontHeight);

unsigned char  printer_arabic_printStringOnThisPosition(unsigned char *inputString);
unsigned short printer_arabic_setLeftIndent(unsigned short indent);
unsigned short printer_arabic_setRightIndent(unsigned short indent);
unsigned short printer_arabic_setLineSpacing(unsigned short indent);
void           printer_arabic_setFontWidth(unsigned char flag);
void           printer_arabic_setFontHeight(unsigned char flag);
void           printer_arabic_optimizeLineFromTopAndBottom(unsigned char flag, unsigned char maxBlank);
void           printer_arabic_setReverseModePrinting(unsigned char flag, unsigned char fillLine);
void           printer_arabic_setAlign(unsigned char align);
int            printer_arabic_getStringWidthBasedOnCurrentPrinterFont(unsigned char *inputString);
void           printer_arabicFont_initialize(void);

int            printer_getLengthWidth(void);
void           printer_feedPaper(void);
void           printer_open(void);
void           printer_close(void);
unsigned char  printer_isExsitPaper(void);
void           printer_PrintLineRev(char *szText);
void           printer_PrintLine(char *inputText, char Align);
unsigned char  printer_flush(unsigned char *result);
void           printer_printSpecialServicesLogo(void);
void           printer_printShaparakLogo(unsigned char bHeader);
void           printer_PrintBarCode(char *szText, char Align);

#ifdef __cplusplus
}
#endif

#endif /* _PRINTER_H_ */
