#ifndef _SMART_H
#define _SMART_H

#include "PrimitiveTypes.h"
#include "Timer.h"

#define SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE                      0
#define SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE                          2
#define SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE                        0
#define SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE                            1
#define SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS   0
#define SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS       1

typedef struct {
    Timer timer;
} PinpadSetting;

#include "PrimitiveTypes.h"
#include "hps/string/cstr.h"
#include "DateTime.h"
#include "Timer.h"
#include "Battery.h"
#include "RgbColor.h"
#include "merchant/business_id.h"
#include "TransactionTypes.h"
#include "MenuTypes.h"
#include "Keyboard.h"
#include "Display.h"
#include "MagneticCardReader.h"
#include "Printer.h"
#include "Smart.h"
#include "PiccReader.h"
#include "Shift.h"
#include "FileManagement.h"
#include "Bitmap.h"
#include "Menu.h"
#include "Customer.h"
#include "UI.h"
#include "Messaging.h"
#include "Transaction.h"
#include "Reciept.h"
#include "Terminal.h"
#include "hal/hal_net.h"
#include "DES.h"
#include "Iso8583Message.h"
#include "TerminalConfig.h"
#include "BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "Language.h"
#include "HardwareSpecification.h"
#include "Version.h"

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



