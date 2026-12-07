#include "hal/card/hal_command_apdu.h"
//============================================================================================================
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "hps/memory/hps_mempool.h"
HPS_MEMPOOL_DEFINE(cmd_apdu_pool, command_apdu, 8u)
//============================================================================================================
void command_apdu_reset(command_apdu* thisCommandApdu) {
	memset(thisCommandApdu, 0, sizeof(thisCommandApdu));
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
	thisCommandApdu->command[0] = card_class;
}
unsigned char command_apdu_get_class(command_apdu* thisCommandApdu) {
	return thisCommandApdu->command[0];
}
void command_apdu_set_insruction(command_apdu* thisCommandApdu, unsigned char instruction) {
	thisCommandApdu->command[1] = instruction;
}
unsigned char command_apdu_get_instruction(command_apdu* thisCommandApdu) {
	return thisCommandApdu->command[1];
}
void command_apdu_set_parameter1(command_apdu* thisCommandApdu, unsigned char parameter1) {
	thisCommandApdu->command[2] = parameter1;
}
unsigned char command_apdu_get_parameter1(command_apdu* thisCommandApdu) {
	return thisCommandApdu->command[2];
}
void command_apdu_set_parameter2(command_apdu* thisCommandApdu, unsigned char parameter2) {
	thisCommandApdu->command[3] = parameter2;
}
unsigned char command_apdu_get_parameter2(command_apdu* thisCommandApdu) {
	return thisCommandApdu->command[3];
}
void command_apdu_set_data_length(command_apdu* thisCommandApdu, unsigned short length_of_data) {
	thisCommandApdu->Lc = length_of_data;
}
unsigned char command_apdu_get_data_length(command_apdu* thisCommandApdu) {
	return (unsigned char)thisCommandApdu->Lc;
}
void command_apdu_set_data(command_apdu* thisCommandApdu, unsigned char data[], unsigned short length_of_data) {
	thisCommandApdu->Lc = length_of_data;
	memset(&thisCommandApdu->data_in,0, sizeof(thisCommandApdu->data_in));
	memcpy(&thisCommandApdu->data_in, data, length_of_data);
}
void command_apdu_get_data(command_apdu* thisCommandApdu, unsigned char data[], unsigned short *length_of_data) {
	*length_of_data = thisCommandApdu->Lc;
	memcpy(data, thisCommandApdu->data_in, thisCommandApdu->Lc);
}
void command_apdu_set_epilogue_data_length(command_apdu* thisCommandApdu, unsigned short epilogue_data_length) {
	thisCommandApdu->le = epilogue_data_length;
}
unsigned short command_apdu_get_epilogue_data_length(command_apdu* thisCommandApdu) {
	return thisCommandApdu->le;
}
//====================================================================================================================
//This is true for apdu

//CommandApdu* commandApdu_createCase1(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2) {
//	commandApdu_reset(thisCommandApdu);
//	commandApdu_setClass(thisCommandApdu, inputClass);
//	commandApdu_setInsruction(thisCommandApdu, inputInstruction);
//	commandApdu_setParameter1(thisCommandApdu, inputParameter1);
//	commandApdu_setParameter2(thisCommandApdu, inputParameter2);
//	commandApdu_setDataLength(thisCommandApdu, 0x0000);
//	commandApdu_setEpilogueDataLength(thisCommandApdu, 0x0000);
//	return thisCommandApdu;
//}
//CommandApdu* commandApdu_createCase2(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputEpilogueDataLength) {
//	commandApdu_reset(thisCommandApdu);
//	commandApdu_setClass(thisCommandApdu, inputClass);
//	commandApdu_setInsruction(thisCommandApdu, inputInstruction);
//	commandApdu_setParameter1(thisCommandApdu, inputParameter1);
//	commandApdu_setParameter2(thisCommandApdu, inputParameter2);
//	commandApdu_setDataLength(thisCommandApdu, 0x0000);
//	commandApdu_setEpilogueDataLength(thisCommandApdu, inputEpilogueDataLength);
//	return thisCommandApdu;
//}
//CommandApdu* commandApdu_createCase3(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData) {
//	commandApdu_reset(thisCommandApdu);
//	commandApdu_setClass(thisCommandApdu, inputClass);
//	commandApdu_setInsruction(thisCommandApdu, inputInstruction);
//	commandApdu_setParameter1(thisCommandApdu,  inputParameter1);
//	commandApdu_setParameter2(thisCommandApdu,  inputParameter2);
//	commandApdu_setDataLength(thisCommandApdu, inputDataLength);
//	commandApdu_setData(thisCommandApdu, inputData, inputDataLength);
//	commandApdu_setEpilogueDataLength(thisCommandApdu, 0x0000);
//	return thisCommandApdu;
//}
//CommandApdu* commandApdu_createCase4(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData, unsigned short inputEpilogueDataLength) {
//	commandApdu_reset(thisCommandApdu);
//	commandApdu_setClass(thisCommandApdu, inputClass);
//	commandApdu_setInsruction(thisCommandApdu, inputInstruction);
//	commandApdu_setParameter1(thisCommandApdu, inputParameter1);
//	commandApdu_setParameter2(thisCommandApdu, inputParameter2);
//	commandApdu_setDataLength(thisCommandApdu, inputDataLength);
//	commandApdu_setData(thisCommandApdu, inputData, inputDataLength);
//	commandApdu_setEpilogueDataLength(thisCommandApdu, inputEpilogueDataLength);
//	return thisCommandApdu;
//}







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
void command_apdu_debug(command_apdu* thisCommandApdu) {
#ifdef DEBUG_LEVEL_ON_SMART_CARD_APDU
	LOG_DBG(LOG_MOD_CARD, "Pos------------------->Card, ");
	{
		LOG_HEX(LOG_MOD_CARD, "{thisCommandApdu->class instruction parameter1 parameter2: ", thisCommandApdu->command, ARRAY_LENGTH(thisCommandApdu->command));
		if (thisCommandApdu->Lc != NULL) {
			LOG_DBG(LOG_MOD_CARD, "{thisCommandApdu->lengthOfSendingData: %04X},", (unsigned int)(unsigned short)(thisCommandApdu->Lc));
			LOG_HEX(LOG_MOD_CARD, "{thisCommandApdu->sendingData: ", thisCommandApdu->data_in, thisCommandApdu->Lc);
		}
		LOG_DBG(LOG_MOD_CARD, "{thisCommandApdu->lengthOfExpectedData: %04X}, ", (unsigned int)(unsigned short)(thisCommandApdu->le));
	}
	LOG_DBG(LOG_MOD_CARD, "Pos------------------->Card, ");
#endif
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
//	uchar ret = 0;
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
//	uchar ret;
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

