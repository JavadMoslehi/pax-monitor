#include "../Inc/Emv.h"
//====================================================================================================================
void emv_selectMasterFile_getCommandApdu(CommandApdu* outputCommandApdu) {
	iso14443_createCommandApduCase2(outputCommandApdu, ISO_7816_COMMAND_APDU_CLASS, ISO_7816_COMMAND_APDU_INSTRUCTION_SELECT_FILE,
		0x04, 0x00, RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
}
//====================================================================================================================
void emv_selectFileByName_getCommandApdu(CommandApdu* outputCommandApdu, char* inputStringOfFileName) {
	unsigned char outputArray[512] = { 0 };
	int outputArrayLength = 0;
	unsignedCharArray_reset(outputArray, ARRAY_LENGTH(outputArray));
	string_convertAsciiStringToUnsignedCharArray(outputArray, &outputArrayLength, inputStringOfFileName);
	iso14443_createCommandApduCase4(outputCommandApdu,
		ISO_7816_COMMAND_APDU_CLASS,
		ISO_7816_COMMAND_APDU_INSTRUCTION_SELECT_FILE,
		0x04,
		0x00,
		outputArrayLength,
		outputArray,
		RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
}
//====================================================================================================================
void emv_selectApplicationByAid_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char inputApplicationAid[], unsigned short inputApplicationAidLength) {
	iso14443_createCommandApduCase4(outputCommandApdu, ISO_7816_COMMAND_APDU_CLASS,
		ISO_7816_COMMAND_APDU_INSTRUCTION_SELECT_FILE, 0x04, 0x00,
		inputApplicationAidLength, inputApplicationAid, (unsigned short)RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
}
//====================================================================================================================
void emv_getProcessingOption_getTlvs(Tlv outputTlvsOfPdol[], int* outputTlvsOfPdolLength, unsigned char inputArray[], int inputArrayLength) {
	tlv_parseUnsingedCharArrayAsTls(outputTlvsOfPdol, outputTlvsOfPdolLength, inputArray, inputArrayLength);
}

//void emv_getProcessingOption_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char inputArray[], int inputArrayLength) {
void emv_getProcessingOption_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char inputArray[], int inputArrayLength, char* inputAmountThatItShouldBeAuthorisedByContactlessPaltform) {
	int i;
#ifdef DEBUG_LEVEL_ON_KAHROBA
	LOG_HEX(LOG_MOD_CARD, "{ pdol: ", inputArray, inputArrayLength);
#endif
	//================================================================================================================
#define TLV_ARRAY_LENGTH_MAXIMUM	20
	Tlv *tlvs = tlvArray_new(TLV_ARRAY_LENGTH_MAXIMUM);//Tlv tlvs[20] = { 0 };
	if (tlvs == NULL) {
		commandApdu_reset(outputCommandApdu);
		return;
	}
	int tlvsLength = 0;	
	//================================================================================================================
	tlv_parseUnsingedCharArrayAsTls(tlvs, &tlvsLength, inputArray, inputArrayLength);
	//================================================================================================================
	for (i = 0; i < tlvsLength; i++) {
		unsigned char data[512] = { 0 };
		int dataLength = 0;

		switch (tlv_getTag(&tlvs[i])) {
		case EMV_TAG_CARD_DATA_OBJECT_LIST:
		case 0x9FF0:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TERMINAL_TRANSACTION_PROCESSING_INFORMATION);
			break;
		case EMV_TAG_AMOUNT_AUTHORISED:
			//string_convertHexStringToUnsignedCharArray(data, &dataLength, EMV_VALUE_AMOUNT_AUTHORISED);
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)inputAmountThatItShouldBeAuthorisedByContactlessPaltform);
			break;
		case EMV_TAG_TRANSACTION_CURRENCY_CODE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TRANSACTION_CURRENCY_CODE);
			break;
		case EMV_TAG_TERMINAL_COUNTRY_CODE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TERMINAL_COUNTRY_CODE);
			break;
		case EMV_TAG_TERMINAL_TYPE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TERMINAL_TYPE);
			break;
		case EMV_TAG_TRANSACTION_TYPE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TRANSACTION_TYPE);
			break;
		}
		tlv_setValue(&tlvs[i], data, dataLength);
	}
	//================================================================================================================
	unsigned char data[COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH] = { 0 };
	int dataLength = 0;
	//================================================================================================================
	if (inputArrayLength == 0 || inputArray == NULL) {
		unsigned char temporary[] = { 0x80, 0x00 };
		memmove(data, temporary, ARRAY_LENGTH(temporary));
		dataLength = ARRAY_LENGTH(temporary);
	}
	else {
		//------------------------------------------------------------------------------------------------------------		
		for (i = 0; i < tlvsLength; i++) {
			unsigned char temporary[512] = { 0 };
			unsigned short temporaryLength = 0;
			tlv_getValue(&tlvs[i], temporary, &temporaryLength);
			memmove(data + dataLength, temporary, temporaryLength);
			dataLength += temporaryLength;
		}
#ifdef DEBUG_LEVEL_ON_KAHROBA
		LOG_HEX(LOG_MOD_CARD, "{ data: ", data, dataLength);
#endif
		//------------------------------------------------------------------------------------------------------------
		memmove(data + unsignedLongLong_getNumberOfByteOfValue(dataLength), data, dataLength);
		memmove(data, &dataLength, unsignedLongLong_getNumberOfByteOfValue(dataLength));
		dataLength += unsignedLongLong_getNumberOfByteOfValue(dataLength);
#ifdef DEBUG_LEVEL_ON_KAHROBA
		LOG_HEX(LOG_MOD_CARD, "{ data: ", data, dataLength);
#endif
		//------------------------------------------------------------------------------------------------------------
		memmove(data + unsignedLongLong_getNumberOfByteOfValue(EMV_TAG_COMMAND_TEMPLATE), data, dataLength);
		switch (unsignedLongLong_getNumberOfByteOfValue(EMV_TAG_COMMAND_TEMPLATE)) {
		case 1:
			data[0] = EMV_TAG_COMMAND_TEMPLATE;
			break;
		case 2:
			unsignedCharArray_setUnsignedShortAtIndex(data, ARRAY_LENGTH(data), dataLength, EMV_TAG_COMMAND_TEMPLATE);
			break;
		case 4:
			unsignedCharArray_setUnsignedIntAtIndex(data, ARRAY_LENGTH(data), dataLength, EMV_TAG_COMMAND_TEMPLATE);//this have bug for extended tag
			break;
		case 8:
			unsignedCharArray_setUnsignedLongLongAtIndex(data, ARRAY_LENGTH(data), dataLength, EMV_TAG_COMMAND_TEMPLATE);//this have bug for extended tag
			break;
		}
		dataLength += unsignedLongLong_getNumberOfByteOfValue(EMV_TAG_COMMAND_TEMPLATE);//This is for tag extended
#ifdef DEBUG_LEVEL_ON_KAHROBA
		LOG_HEX(LOG_MOD_CARD, "{ data: ", data, dataLength);
#endif
		//------------------------------------------------------------------------------------------------------------
	}
	//================================================================================================================
	iso14443_createCommandApduCase4(outputCommandApdu, 0x80,
		ISO_7816_COMMAND_APDU_INSTRUCTION_GET_PROCESSING_OPTIONS, 0x00, 0x00, dataLength, data, RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
	//================================================================================================================
	tlvArray_delete(tlvs, TLV_ARRAY_LENGTH_MAXIMUM);
}
//====================================================================================================================
void emv_readRecord_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char recordNumber) {
	iso14443_createCommandApduCase2(outputCommandApdu, ISO_7816_COMMAND_APDU_CLASS,
		ISO_7816_COMMAND_APDU_INSTRUCTION_READ_RECORD, recordNumber, 0x0C, RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
}
//====================================================================================================================
void emv_generateApplicationCryptogram_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char inputArray[], int inputArrayLength, Transaction* inputTransaction) {
	int i;
	//================================================================================================================
	const int tlvArrayLengthMaximum = 20;
	Tlv* tlvs = tlvArray_new(tlvArrayLengthMaximum);//Tlv tlvs[20] = { 0 };
	if (tlvs == NULL) {
		commandApdu_reset(outputCommandApdu);
		return;
	}
	int tlvsLength = 0;
	//================================================================================================================
	tlv_parseUnsingedCharArrayAsTls(tlvs, &tlvsLength, inputArray, inputArrayLength);
	//================================================================================================================
	unsigned char dateTimeString[20 + 1] = { 0 };
	//dateTime_toString(&inputTransaction->solarDateTime, dateTimeString, sizeof(dateTimeString));
	dateTime_toString(&inputTransaction->gregorianDateTime, (char*)dateTimeString, sizeof(dateTimeString));
	unsigned char dateString[6 + 1] = { 0 };
	string_substringFromIndexToLength((char*)dateString, (char*)dateTimeString, 2, 6);
	unsigned char timeString[6 + 1] = { 0 };
	string_subStringFromIndex((char*)timeString, (char*)dateTimeString, 8);
	//================================================================================================================

	//these values must be found in future from Mrs Amini
	for (i = 0; i < tlvsLength; i++) {
		unsigned char data[COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH] = { 0 };
		int dataLength = 0;
		switch (tlv_getTag(&tlvs[i])) {
		case EMV_TAG_AMOUNT_AUTHORISED:
			//string_convertHexStringToUnsignedCharArray(data, &dataLength, EMV_VALUE_AMOUNT_AUTHORISED);
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)inputTransaction->amount);
			break;
		case EMV_TAG_AMOUNT_OTHER:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_AMOUNT_OTHER);
			break;
		case EMV_TAG_TERMINAL_COUNTRY_CODE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TERMINAL_COUNTRY_CODE);
			break;
		case EMV_TAG_TERMINAL_VERIFICATION_RESULT://?????
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TERMINAL_VERIFICATION_RESULT);
			break;
		case EMV_TAG_TRANSACTION_CURRENCY_CODE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TRANSACTION_CURRENCY_CODE);
			break;
		case EMV_TAG_TRANSACTION_DATE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, dateString);
			break;
		case EMV_TAG_TRANSACTION_TIME:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, timeString);
			break;
		case EMV_TAG_TRANSACTION_TYPE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_TRANSACTION_TYPE);
			break;
		case EMV_TAG_UNPREDICTABLE_NUMBER: 
			unsignedInt_convertToHexString(inputTransaction->kahroba.randomNumber,int_generateRandomNumber(1000000000, 9999999999));
			string_convertHexStringToUnsignedCharArray(data, &dataLength, inputTransaction->kahroba.randomNumber);
			break;
		case EMV_TAG_TERMINAL_TYPE:
			string_convertHexStringToUnsignedCharArray(data, &dataLength,(unsigned char*)EMV_VALUE_TERMINAL_TYPE);
			break;
		case EMV_TAG_CARD_HOLDER_VERIFICATION_RESULT://?????
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_CARD_HOLDER_VERIFICATION_RESULT);
			break;
		case EMV_TAG_MERCHANT_NAME_AND_LOCATION://?????
			string_convertHexStringToUnsignedCharArray(data, &dataLength, (unsigned char*)EMV_VALUE_MERCHANT_NAME_AND_LOCATION);
			break;
		}
		tlv_setValue(&tlvs[i], data, dataLength);
	}
	//================================================================================================================
	//================================================================================================================
	unsigned char data[COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH] = { 0 };
	unsigned short dataLength = 0;
	for (i = 0; i < tlvsLength; i++) {
		unsigned char output[512] = { 0 };
		unsigned short outputLength = 0;
		tlv_getValue(&tlvs[i], output, &outputLength);
		memmove(data + dataLength, output, outputLength);
		dataLength += outputLength;
	}
//#ifdef DEBUG_LEVEL_ON_KAHROBA
//	communicationPort_usb_unsignedCharArray_sendAsHexaDecimal("emv_generateApplicationCryptogram_getCommandApdu() {data: ", data, dataLength, "}, ");
//#endif
	//================================================================================================================
	iso14443_createCommandApduCase4(
		outputCommandApdu,
		0x80,
		ISO_7816_COMMAND_APDU_INSTRUCTION_GENERATE_APPLICATION_CRYPTOGRAM,
		0x80,
		0x00,
		dataLength,
		data,
		0x0100);
	//================================================================================================================
	tlvArray_delete(tlvs, tlvArrayLengthMaximum);
	//================================================================================================================
}
void emv_cvm_result() {
	//if ((psLp = CTLTagSeek(0x9F34)) != NULL) {
	//	debug_String("0x9F34:", FALSE);
	//	debug_Bytes(psLp->pbLoc, psLp->sLen, TRUE);
	//}
	//else
	//	debug_String("Tag Not Found!", TRUE);

	////========= Check Pin Required =========
	//CTL_Struct.PinRequired = FALSE;
	//if ((psLp = CTLTagSeek(CLT_TRAN_CVM)) != NULL) {
	//	debug_Bytes(psLp->pbLoc, psLp->sLen, TRUE);
	//	if (psLp->pbLoc[0] & (0x01 << (8 - TRAN_CVM_SIGN))) {
	//		// signature
	//	}
	//	else
	//		if (psLp->pbLoc[0] & (0x01 << (8 - TRAN_CVM_ONL_PIN))) {
	//			// online PIN
	//			CTL_Struct.PinRequired = TRUE;
	//		}
	//		else
	//			if (psLp->pbLoc[0] & (0x01 << (8 - TRAN_CVM_MOBILE))) {
	//				// mobile CVM
	//			}
	//}
	//debug_String("PIN Required:", FALSE);
	//debug_Integer(CTL_Struct.PinRequired, TRUE);
}


int int_generateRandomNumber(unsigned int inputFloor, unsigned int inputCeil) {
	DateTime gregorianDateTime;
	DateTime solarDateTime;
	terminal_getDateTime(&gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&solarDateTime, &gregorianDateTime);
	srand((unsigned int)dateTime_generateRandomNumberFromThisTime(&solarDateTime));
	//============================================================================================================================================
	if (inputFloor == inputCeil) {
		if (inputFloor < 0) {
			inputFloor = 0;
		}
		else if (0 < inputFloor && inputFloor < 0xFFFFFFFF) {
			;
		}
		else if (inputFloor > 0xFFFFFFFF) {
			inputFloor = 0xFFFFFFFF;
		}
		if (inputCeil < 0) {
			inputCeil = 0;
		}
		else if (0 < inputCeil && inputCeil < 0xFFFFFFFF) {
			;
		}
		else if (inputCeil > 0xFFFFFFFF) {
			inputCeil = 0xFFFFFFFF;
		}
	}
	//============================================================================================================================================
	return ((rand() % (inputCeil - inputFloor)) + inputFloor);
}
