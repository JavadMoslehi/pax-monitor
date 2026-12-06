#ifndef _SMART_H
#define _SMART_H

#include "app/primitive_types.h"
#include "hal/device/hal_timer.h"

#define SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE                      0
#define SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE                          2
#define SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE                        0
#define SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE                            1
#define SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS   0
#define SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS       1

typedef struct {
    Timer timer;
} PinpadSetting;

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

// ICC Send command 
#define ICC_COMMAND_RET_OK									RET_OK
#define ICC_COMMAND_ERR										-1
#define ICC_COMMAND_REQ_ERR								    -2
#define ICC_COMMAND_RES_ERR								    -3
#define ICC_COMMAND_CARD_REMOVAL							-4
#define ICC_COMMAND_CARD_MUTE								-5
#define ICC_COMMAND_CARD_PB									-6

// ICC status in the reader

#define ET_SMC_STATUS_ICC_START								0x00
#define ET_SMC_STATUS_ICC_UNKNOWN							ET_SMC_STATUS_ICC_START + 0x00 // For 2 - 5 SAM slots (because "IccDetect" function reset slot).
#define ET_SMC_STATUS_ICC_PRESENT							ET_SMC_STATUS_ICC_START + 0x01 // ICC present in reader
#define ET_SMC_STATUS_ICC_ABSENT							ET_SMC_STATUS_ICC_START + 0x02 // ICC not present in reader

// ICC power on  error codes

#define ET_SMC_ERROR_START				0
#define ET_SMC_SUCCESSFUL				ET_SMC_ERROR_START + 0x00

#define CR2_PPK_OK			0
#define CR2_PPK_FAIL		-1
#define CR2_GET_PINBLK_OK				CR2_PPK_OK+1

#define CR2_GET_PINBLK_FAIL				CR2_PPK_OK-1
typedef struct {

	unsigned char  DataIn[512];
	unsigned char Command[5 + 1];
	unsigned char  DataOut[512];

	unsigned char comType;

	unsigned short DataInLen;  // absolute data in len
	unsigned short CommandLen; // absolute Command len
	unsigned short Lc;
	unsigned short Le;
	unsigned short LenOut;

	unsigned char  SWA;
	unsigned char  SWB;

} ICC_Command;

int Smrt_WaitForSmartCardInsertion(void);
unsigned char Smrt_InitSmartCard(unsigned char i_bySlot, unsigned char* o_pbyATRLen, unsigned char* o_pbyATR);
int Smrt_ICCDetect();
int Smrt_ICCCommand(APDU_SEND* i_sRequest, APDU_RESP* o_sResponse);
int Smrt_SendCommand(ICC_Command *io_commands);
unsigned short Smrt_GetSmartCardStatus();
void Smrt_WaitForSmartCardRemoval(void);
int Smrt_GetdPinBlk(void);
int Smrt_CmndPinBlk(unsigned char* o_byaPinblk);
#endif



