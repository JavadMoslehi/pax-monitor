#ifndef _PRINTER_H_
#define _PRINTER_H_

#include "app/primitive_types.h"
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
#include "pal/sdk/Font.h"
#include "pal/sdk/arabic_farsi_api.h"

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
} print_type;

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

typedef ST_FONT printer_font;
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
int            printer_select_printer_font(printer_font *SingleCodeFont, printer_font *MultiCodeFont);
void           printer_set_printing_font(unsigned char ascii_font, unsigned char extended_font);
void           printer_feed_printing_paper(short pixel);
unsigned char  printer_print_logo(unsigned char *logo);
unsigned char  printer_start(void);
unsigned char  printer_get_status(void);
void           printer_set_left_boundary_character(unsigned short indent);
void           printer_set_font_width(int single_coding_font_width, int multi_coding_font_width);
void           printer_set_font_height(int single_coding_font_height, int multi_coding_font_height);

unsigned char  printer_arabic_print_string_on_this_position(unsigned char *input_string);
unsigned short printer_arabic_set_left_indent(unsigned short indent);
unsigned short printer_arabic_set_right_indent(unsigned short indent);
unsigned short printer_arabic_set_line_spacing(unsigned short indent);
void           printer_arabic_set_font_width(unsigned char flag);
void           printer_arabic_set_font_height(unsigned char flag);
void           printer_arabic_optimize_line_from_top_and_bottom(unsigned char flag, unsigned char maxBlank);
void           printer_arabic_set_reverse_mode_printing(unsigned char flag, unsigned char fillLine);
void           printer_arabic_set_align(unsigned char align);
int            printer_arabic_get_string_width_based_on_current_printer_font(const unsigned char *input_string);
void           printer_arabic_font_initialize(void);

int            printer_get_length_width(void);
void           printer_feed_paper(void);
void           printer_open(void);
void           printer_close(void);
unsigned char  printer_is_exsit_paper(void);
/* Text output and width measurement accept UTF-8. */
size_t         printer_text_columns(const char *text);
void           printer_print_line_rev(const char *sz_text);
void           printer_print_line(const char *input_text, char Align);
unsigned char  printer_flush(unsigned char *result);
void           printer_print_special_services_logo(void);
void           printer_print_shaparak_logo(unsigned char b_header);
void           printer_print_bar_code(char *sz_text, char Align);

#ifdef __cplusplus
}
#endif

#endif /* _PRINTER_H_ */
