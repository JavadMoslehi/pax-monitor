#include "hal/card/hal_command_apdu.h"
//============================================================================================================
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
#include "hps/hps_mempool.h"
HPS_MEMPOOL_DEFINE(cmd_apdu_pool, CommandApdu, 8u)
//============================================================================================================
void commandApdu_reset(CommandApdu* thisCommandApdu) {
	memset(thisCommandApdu, 0, sizeof(thisCommandApdu));
}
CommandApdu* commandApdu_new() {
	CommandApdu* commandApdu = (CommandApdu*)cmd_apdu_pool_malloc(sizeof(CommandApdu));
	if (commandApdu == NULL) {
		return NULL;
	}
	commandApdu_reset(commandApdu);
	return commandApdu;
}
void commandApdu_delete(CommandApdu* thisCommandApdu) {
	(void)cmd_apdu_pool_free(thisCommandApdu);
}
void commandApdu_setClass(CommandApdu* thisCommandApdu, unsigned char cardClass) {
	thisCommandApdu->Command[0] = cardClass;
}
unsigned char commandApdu_getClass(CommandApdu* thisCommandApdu) {
	return thisCommandApdu->Command[0];
}
void commandApdu_setInsruction(CommandApdu* thisCommandApdu, unsigned char instruction) {
	thisCommandApdu->Command[1] = instruction;
}
unsigned char commandApdu_getInstruction(CommandApdu* thisCommandApdu) {
	return thisCommandApdu->Command[1];
}
void commandApdu_setParameter1(CommandApdu* thisCommandApdu, unsigned char parameter1) {
	thisCommandApdu->Command[2] = parameter1;
}
unsigned char commandApdu_getParameter1(CommandApdu* thisCommandApdu) {
	return thisCommandApdu->Command[2];
}
void commandApdu_setParameter2(CommandApdu* thisCommandApdu, unsigned char parameter2) {
	thisCommandApdu->Command[3] = parameter2;
}
unsigned char commandApdu_getParameter2(CommandApdu* thisCommandApdu) {
	return thisCommandApdu->Command[3];
}
void commandApdu_setDataLength(CommandApdu* thisCommandApdu, unsigned short lengthOfData) {
	thisCommandApdu->Lc = lengthOfData;
}
unsigned char commandApdu_getDataLength(CommandApdu* thisCommandApdu) {
	return (unsigned char)thisCommandApdu->Lc;
}
void commandApdu_setData(CommandApdu* thisCommandApdu, unsigned char data[], unsigned short lengthOfData) {
	thisCommandApdu->Lc = lengthOfData;
	memset(&thisCommandApdu->DataIn,0, sizeof(thisCommandApdu->DataIn));
	memcpy(&thisCommandApdu->DataIn, data, lengthOfData);
}
void commandApdu_getData(CommandApdu* thisCommandApdu, unsigned char data[], unsigned short *lengthOfData) {
	*lengthOfData = thisCommandApdu->Lc;
	memcpy(data, thisCommandApdu->DataIn, thisCommandApdu->Lc);
}
void commandApdu_setEpilogueDataLength(CommandApdu* thisCommandApdu, unsigned short epilogueDataLength) {
	thisCommandApdu->Le = epilogueDataLength;
}
unsigned short commandApdu_getEpilogueDataLength(CommandApdu* thisCommandApdu) {
	return thisCommandApdu->Le;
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
CommandApdu* commandApdu_createCase4(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData, unsigned short inputEpilogueDataLength) {
	commandApdu_reset(thisCommandApdu);
	commandApdu_setClass(thisCommandApdu, inputClass);
	commandApdu_setInsruction(thisCommandApdu, inputInstruction);
	commandApdu_setParameter1(thisCommandApdu, inputParameter1);
	commandApdu_setParameter2(thisCommandApdu, inputParameter2);
	commandApdu_setDataLength(thisCommandApdu, inputDataLength);
	commandApdu_setData(thisCommandApdu, inputData, inputDataLength);
	commandApdu_setEpilogueDataLength(thisCommandApdu, inputEpilogueDataLength);
	return thisCommandApdu;
}
CommandApdu* commandApdu_createCase3(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData) {
	commandApdu_createCase4(thisCommandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputDataLength, inputData, 0x0000);
	return thisCommandApdu;
}
CommandApdu* commandApdu_createCase2(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputEpilogueDataLength) {
	commandApdu_createCase4(thisCommandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, 0x0000, NULL, inputEpilogueDataLength);
	return thisCommandApdu;
}
CommandApdu* commandApdu_createCase1(CommandApdu* thisCommandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2) {
	commandApdu_createCase4(thisCommandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, 0x0000, NULL, 0x0000);
	return thisCommandApdu;
}



//====================================================================================================================
void commandApdu_debug(CommandApdu* thisCommandApdu) {
#ifdef DEBUG_LEVEL_ON_SMART_CARD_APDU
	LOG_DBG(LOG_MOD_CARD, "Pos------------------->Card, ");
	{
		LOG_HEX(LOG_MOD_CARD, "{thisCommandApdu->class instruction parameter1 parameter2: ", thisCommandApdu->Command, ARRAY_LENGTH(thisCommandApdu->Command));
		if (thisCommandApdu->Lc != NULL) {
			LOG_DBG(LOG_MOD_CARD, "{thisCommandApdu->lengthOfSendingData: %04X},", (unsigned int)(unsigned short)(thisCommandApdu->Lc));
			LOG_HEX(LOG_MOD_CARD, "{thisCommandApdu->sendingData: ", thisCommandApdu->DataIn, thisCommandApdu->Lc);
		}
		LOG_DBG(LOG_MOD_CARD, "{thisCommandApdu->lengthOfExpectedData: %04X}, ", (unsigned int)(unsigned short)(thisCommandApdu->Le));
	}
	LOG_DBG(LOG_MOD_CARD, "Pos------------------->Card, ");
#endif
}
//====================================================================================================================

//====================================================================================================================
void apdu_debug(CommandApdu* commandApdu, ResponseApdu* responseApdu) {
	commandApdu_debug(commandApdu);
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

