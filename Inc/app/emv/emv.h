#ifndef _EMV_H
#define _EMV_H
//====================================================================================================================
#include "hal/card/hal_iso7816.h"
#include "hal/card/hal_iso14443.h"
#include "hps/string/cstr.h"
#include "app/tlv/ber_tlv.h"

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


//====================================================================================================================
#define	EMV_PAYMENT_SYSTEM_DIRECTORY_1		"1PAY.SYS.DDF01"
#define	EMV_PAYMENT_SYSTEM_DIRECTORY_2		"2PAY.SYS.DDF01"
//====================================================================================================================
#define	EMV_TAG_APPLICATION_IDENTIFIER								0x4F
#define	EMV_TAG_APPLICATION_LABLE									0x50
#define	EMV_TAG_DEDICATED_FILE_NAME									0x84
#define	EMV_TAG_PROCESSING_OPTIONS_DATA_OBJECT_LIST					0x9F38
#define	EMV_TAG_RESPONSE_MESSAGE_TEMPLATE_FORMAT_1					0x80
#define EMV_TAG_COMMAND_TEMPLATE									0x83
#define	EMV_TAG_CARD_DATA_OBJECT_LIST								0xC7
#define	EMV_TAG_TRANSACTION_TYPE									0x9C
#define	EMV_TAG_TRANSACTION_CURRENCY_CODE							0x5F2A
#define	EMV_TAG_AMOUNT_AUTHORISED									0x9F02
#define	EMV_TAG_AMOUNT_OTHER										0x9F03
#define	EMV_TAG_TERMINAL_COUNTRY_CODE								0x9F1A
#define	EMV_TAG_TERMINAL_TYPE										0x9F35
#define	EMV_TAG_APPLICATION_INTERCHANGE_PROFILE						0x82
#define	EMV_TAG_APPLICATION_FILE_LOCATOR							0x94
#define	EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1				0x8C
#define EMV_TAG_TERMINAL_VERIFICATION_RESULT						0x95
#define EMV_TAG_TRANSACTION_DATE									0x9A
#define EMV_TAG_TRANSACTION_TIME									0x9F21
#define EMV_TAG_UNPREDICTABLE_NUMBER								0x9F37
#define EMV_TAG_CARD_HOLDER_VERIFICATION_RESULT						0x9F34
#define EMV_TAG_MERCHANT_NAME_AND_LOCATION							0x9F4E
#define EMV_TAG_CRYPTOGRAM_INFORMATION_DATA							0x9F27
#define EMV_TAG_APPLICATION_TRANSACTION_COUNTER						0x9F36
#define EMV_TAG_APPLICATION_CRYPTOGRAM								0x9F26
#define EMV_TAG_ISSUER_APPLICATION_DATA								0x9F10
#define EMV_TAG_APPLICATION_PRIMARY_ACCOUNT_NUMBER_SEQUENCE_NUMBER	0x5F34
#define EMV_TAG_APPLICATION_VERSION_NUMBER							0x9F08
#define EMV_TAG_TRACK_2_EQUIVALENT_DATA								0x57
#define EMV_TAG_TRACK_1_CVC3										0x9F60
#define EMV_TAG_APPLICATION_LABLE									0x50
#define EMV_TAG_ISSUER_IDENTIFICATION_NUMBER						0x42
#define EMV_TAG_LAST_4_DIGITS_OF_PAN							0x9F25
//====================================================================================================================
#define EMV_VALUE_TERMINAL_TRANSACTION_PROCESSING_INFORMATION		"2400400288"
#define	EMV_VALUE_TRANSACTION_TYPE									"00"//"01"
#define	EMV_VALUE_TRANSACTION_CURRENCY_CODE							"364"
#define	EMV_VALUE_TERMINAL_COUNTRY_CODE								"364"
#define	EMV_VALUE_TERMINAL_TYPE										"21"
//#define	EMV_VALUE_AMOUNT_AUTHORISED									"000000001000"//
#define	EMV_VALUE_AMOUNT_OTHER										"000000000000"
//#define EMV_VALUE_UNPREDICTABLE_NUMBER								"FA5A4768"
#define EMV_VALUE_CARD_HOLDER_VERIFICATION_RESULT					"240002"//"020000"
#define EMV_VALUE_TERMINAL_VERIFICATION_RESULT						"8000008000"//"8000048000"
#define EMV_VALUE_MERCHANT_NAME_AND_LOCATION						"46494D4500000000000000000000000000000000"
//====================================================================================================================
void emv_select_master_file_get_command_apdu(command_apdu* outputCommandApdu);
void emv_select_file_by_name_get_command_apdu(command_apdu* outputCommandApdu, char* inputStringOfFileName);
void emv_select_application_by_aid_get_command_apdu(command_apdu* outputCommandApdu, unsigned char input_application_aid[], unsigned short input_application_aid_length);
void emv_get_processing_option_get_command_apdu(command_apdu* outputCommandApdu, unsigned char input_array[], int input_array_length, char* inputAmountThatItShouldBeAuthorisedByContactlessPaltform);
void emv_read_record_get_command_apdu(command_apdu* outputCommandApdu, unsigned char record_number);
void emv_generate_application_cryptogram_get_command_apdu(command_apdu* outputCommandApdu, unsigned char input_array[], int input_array_length, transaction_t* input_transaction);
//====================================================================================================================

//====================================================================================================================
int int_generate_random_number(unsigned int input_floor, unsigned int input_ceil);

#endif



