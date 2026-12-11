#include "hal/card/hal_command_apdu.h"
#include "hps/memory/hps_memory.h"
//============================================================================================================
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
#include "hps/memory/hps_mempool.h"
HPS_MEMPOOL_DEFINE(cmd_apdu_pool, command_apdu, 8u)
//============================================================================================================
void command_apdu_reset(command_apdu* thisCommandApdu) {
	hps_memset(thisCommandApdu, 0, sizeof(thisCommandApdu));
}
command_apdu* command_apdu_new() {
	command_apdu* commandApdu = (command_apdu*)cmd_apdu_pool_malloc(sizeof(command_apdu));
	if (commandApdu == NULL) {
		return NULL;
	}
	command_apdu_reset(commandApdu);
	return commandApdu;
}
void command_apdu_delete(command_apdu* thisCommandApdu) {
	(void)cmd_apdu_pool_free(thisCommandApdu);
}
void command_apdu_set_class(command_apdu* thisCommandApdu, unsigned char card_class) {
	thisCommandApdu->Command[0] = card_class;
}
unsigned char command_apdu_get_class(command_apdu* thisCommandApdu) {
	return thisCommandApdu->Command[0];
}
void command_apdu_set_insruction(command_apdu* thisCommandApdu, unsigned char instruction) {
	thisCommandApdu->Command[1] = instruction;
}
unsigned char command_apdu_get_instruction(command_apdu* thisCommandApdu) {
	return thisCommandApdu->Command[1];
}
void command_apdu_set_parameter1(command_apdu* thisCommandApdu, unsigned char parameter1) {
	thisCommandApdu->Command[2] = parameter1;
}
unsigned char command_apdu_get_parameter1(command_apdu* thisCommandApdu) {
	return thisCommandApdu->Command[2];
}
void command_apdu_set_parameter2(command_apdu* thisCommandApdu, unsigned char parameter2) {
	thisCommandApdu->Command[3] = parameter2;
}
unsigned char command_apdu_get_parameter2(command_apdu* thisCommandApdu) {
	return thisCommandApdu->Command[3];
}
void command_apdu_set_data_length(command_apdu* thisCommandApdu, unsigned short length_of_data) {
	thisCommandApdu->Lc = length_of_data;
}
unsigned char command_apdu_get_data_length(command_apdu* thisCommandApdu) {
	return (unsigned char)thisCommandApdu->Lc;
}
void command_apdu_set_data(command_apdu* thisCommandApdu, unsigned char data[], unsigned short length_of_data) {
	thisCommandApdu->Lc = length_of_data;
	hps_zero_obj(thisCommandApdu->DataIn);
	hps_memcpy(&thisCommandApdu->DataIn, data, length_of_data);
}
void command_apdu_get_data(command_apdu* thisCommandApdu, unsigned char data[], unsigned short *length_of_data) {
	*length_of_data = thisCommandApdu->Lc;
	hps_memcpy(data, thisCommandApdu->DataIn, thisCommandApdu->Lc);
}
void command_apdu_set_epilogue_data_length(command_apdu* thisCommandApdu, unsigned short epilogue_data_length) {
	thisCommandApdu->Le = epilogue_data_length;
}
unsigned short command_apdu_get_epilogue_data_length(command_apdu* thisCommandApdu) {
	return thisCommandApdu->Le;
}
//====================================================================================================================
//This is true for apdu








//these functions are for testing, if these functions act correctly, use them and up functions should be deleted
command_apdu* command_apdu_create_case4(command_apdu* thisCommandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData, unsigned short input_epilogue_data_length) {
	command_apdu_reset(thisCommandApdu);
	command_apdu_set_class(thisCommandApdu, input_class);
	command_apdu_set_insruction(thisCommandApdu, input_instruction);
	command_apdu_set_parameter1(thisCommandApdu, input_parameter1);
	command_apdu_set_parameter2(thisCommandApdu, input_parameter2);
	command_apdu_set_data_length(thisCommandApdu, input_data_length);
	command_apdu_set_data(thisCommandApdu, inputData, input_data_length);
	command_apdu_set_epilogue_data_length(thisCommandApdu, input_epilogue_data_length);
	return thisCommandApdu;
}
command_apdu* command_apdu_create_case3(command_apdu* thisCommandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData) {
	command_apdu_create_case4(thisCommandApdu, input_class, input_instruction, input_parameter1, input_parameter2, input_data_length, inputData, 0x0000);
	return thisCommandApdu;
}
command_apdu* command_apdu_create_case2(command_apdu* thisCommandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_epilogue_data_length) {
	command_apdu_create_case4(thisCommandApdu, input_class, input_instruction, input_parameter1, input_parameter2, 0x0000, NULL, input_epilogue_data_length);
	return thisCommandApdu;
}
command_apdu* command_apdu_create_case1(command_apdu* thisCommandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2) {
	command_apdu_create_case4(thisCommandApdu, input_class, input_instruction, input_parameter1, input_parameter2, 0x0000, NULL, 0x0000);
	return thisCommandApdu;
}



//====================================================================================================================
void command_apdu_debug(command_apdu *apdu) {
    if (apdu == NULL) {
        return;
    }
    LOG_TRACE(LOG_MOD_CARD, "APDU request: CLA=%02X INS=%02X Lc=%u Le=%u",
              (unsigned int)apdu->Command[0], (unsigned int)apdu->Command[1],
              (unsigned int)apdu->Lc, (unsigned int)apdu->Le);
}
//====================================================================================================================

//====================================================================================================================
void apdu_debug(command_apdu* commandApdu, response_apdu* responseApdu) {
	command_apdu_debug(commandApdu);
}
//====================================================================================================================


























































































































































////============================================================================================================
///*------------------------------------------------------------
//* FiLEName: apdu.c
//* Author: masoud
//* Date: 2017-11-21
//------------------------------------------------------------*/
//
////#include "include.h"
//unsigned char checkAPDU(ResponseApdu* response, unsigned short SW12) {
//	return (response->SWA * 0x100 + response->SWB) == SW12;
//}
//unsigned char authenticatePED_part1(int SrcKeyIdx, int KeySetVer, int DivType, unsigned char Mode, unsigned char * Uid, unsigned char * EncRndB, unsigned char * EncSessionKey) {
//	unsigned char ret;
//	int iRet = OsPedDFAuthDiver(SrcKeyIdx, KeySetVer, DivType, Mode, Uid, EncRndB, EncSessionKey);
//	ret = (iRet == 0x00);
//	return ret;
//}
//unsigned char authenticatePED_part2(unsigned char * EncRndA) {
//	unsigned char ret;
//
//	int iRet = OsPedDFAuthMerge(EncRndA, 8);
//
//	ret = (iRet == 0x00);
//
//	return ret;
//}
//unsigned char trancievePICCAPDU(unsigned char CLA, unsigned char INS, unsigned char P1, unsigned char P2, unsigned char* Data, unsigned char LC, unsigned char LE, ResponseApdu* response, unsigned short expectedSW12) {
//	unsigned char ret = 0;
//	CommandApdu apdu;
//
//	apdu.Command[0] = CLA;
//	apdu.Command[1] = INS;
//	apdu.Command[2] = P1;
//	apdu.Command[3] = P2;
//	apdu.Lc = LC;
//	apdu.Le = LE;
//	memcpy(&apdu.DataIn[0], &Data[0], LC);
//
//	//OsPiccIsoCommand(0, &apdu, response);
//	piccReader_transmit(&apdu, response);
//
//	ret = checkAPDU(response, expectedSW12);
//
//	return ret;
//}
//unsigned char trancieveDESPICCAPDU(unsigned char INS, unsigned char* Data, unsigned char LC, unsigned char autoAF, ResponseApdu* response, unsigned short expectedSW12) {
//	unsigned char ret;
//	unsigned char tmpBuffer[512];
//	unsigned short tmpBufferIndex = 0;
//	CommandApdu apdu;
//	int iRet = 0xFF;
//	do {
//		if ((iRet == 0xFF) || (!autoAF) || (response->SWB != 0xAF)) {
//			apdu.Command[0] = 0x90;
//			apdu.Command[1] = INS;
//			apdu.Command[2] = 0x00;
//			apdu.Command[3] = 0x00;
//			apdu.Lc = LC;
//			if (Data) {
//				memcpy(&apdu.DataIn[0], &Data[0], LC);
//			}
//			apdu.Le = 0x0100;
//		}
//		else {
//			apdu.Command[0] = 0x90;
//			apdu.Command[1] = 0xAF;
//			apdu.Command[2] = 0x00;
//			apdu.Command[3] = 0x00;
//			apdu.Lc = 0x00;
//			apdu.Le = 0x0100;
//		}
//		//iRet = OsPiccIsoCommand(0, &apdu, response);
//		iRet = piccReader_transmit(&apdu, response);
//		if ((response->SWA == 0x91) && ((response->SWB == 0x00)
//			||
//			(response->SWB == 0xAF)) && (response->LenOut > 0)) {
//			memcpy(&tmpBuffer[tmpBufferIndex], response->DataOut, response->LenOut);
//			tmpBufferIndex += response->LenOut;
//		}
//	} while (autoAF && (response->SWB == 0xAF) && (tmpBufferIndex <= 512));
//
//	if (tmpBufferIndex > 0) {
//		memcpy(&response->DataOut[0], &tmpBuffer[0], tmpBufferIndex);
//		response->LenOut = tmpBufferIndex;
//	}
//	ret = checkAPDU(response, expectedSW12);
//	return ret;
//}
//unsigned char getAID(ResponseApdu* response) {
//	unsigned char ret;
//	CommandApdu apdu;
//	int iRet = 0xFF;
//
//	apdu.Command[0] = 0x90;
//	apdu.Command[1] = 0x6A;
//	apdu.Command[2] = 0x00;
//	apdu.Command[3] = 0x00;
//	apdu.Lc = 0;
//	apdu.Le = 0x0100;
//
//	//iRet = OsPiccIsoCommand(0, &apdu, response);
//	iRet = piccReader_transmit(&apdu, response);
//	ret = (iRet == 0x00) ? 1 : 0;
//	return ret;
//}
////============================================================================================================

