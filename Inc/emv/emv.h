#ifndef _EMV_H
#define _EMV_H
//====================================================================================================================
#include "hal/card/hal_iso7816.h"
#include "hal/card/hal_iso14443.h"
#include "hps/string/cstr.h"
#include "tlv/ber_tlv.h"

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
void emv_selectMasterFile_getCommandApdu(CommandApdu* outputCommandApdu);
void emv_selectFileByName_getCommandApdu(CommandApdu* outputCommandApdu, char* inputStringOfFileName);
void emv_selectApplicationByAid_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char inputApplicationAid[], unsigned short inputApplicationAidLength);
void emv_getProcessingOption_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char inputArray[], int inputArrayLength, char* inputAmountThatItShouldBeAuthorisedByContactlessPaltform);
void emv_readRecord_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char recordNumber);
void emv_generateApplicationCryptogram_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char inputArray[], int inputArrayLength, Transaction* inputTransaction);
//====================================================================================================================

//====================================================================================================================
int int_generateRandomNumber(unsigned int inputFloor, unsigned int inputCeil);

#endif



