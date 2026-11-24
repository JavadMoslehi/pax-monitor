#include "../Inc/Kahroba.h"

//====================================================================================================================
#include "../Inc/Customer.h"
#include "../Inc/Transaction.h"
//====================================================================================================================

int kahroba_setData(Tlv outputTlvs[], int outputTlvsLength, Transaction* inputTransaction) {
	int i;
	unsigned char dateTimeString[20 + 1] = { 0 };
	////dateTime_toString(dateTime, dateTimeString, sizeof(dateTimeString));
	//dateTime_toString(&inputTransaction->solarDateTime, dateTimeString, sizeof(dateTimeString));
	dateTime_toString(&inputTransaction->gregorianDateTime, dateTimeString, sizeof(dateTimeString));
	unsigned char dateString[6 + 1] = { 0 };
	string_substringFromIndexToLength(dateString, dateTimeString, 2, 6);
	unsigned char timeString[6 + 1] = { 0 };
	string_subStringFromIndex(timeString, dateTimeString, 8);

	for (i = 0; i < outputTlvsLength; i++) {
		if (tlv_getLength(&outputTlvs[i]) == 0) {
			unsigned char temporary[512] = { 0 };
			int/*unsigned short*/ temporaryLength = 0;
			switch (tlv_getTag(&outputTlvs[i])) {
			case EMV_TAG_TRANSACTION_CURRENCY_CODE:
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_TRANSACTION_CURRENCY_CODE);
				break;
			case EMV_TAG_TERMINAL_VERIFICATION_RESULT:
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_TERMINAL_VERIFICATION_RESULT);
				break;
			case EMV_TAG_TRANSACTION_DATE:
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, dateString);
				break;
			case EMV_TAG_TRANSACTION_TYPE:
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_TRANSACTION_TYPE);
				break;
			case EMV_TAG_AMOUNT_AUTHORISED:
				//string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_AMOUNT_AUTHORISED);
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, inputTransaction->amount);
				break;
			case EMV_TAG_AMOUNT_OTHER:
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_AMOUNT_OTHER);
				break;
			case EMV_TAG_TERMINAL_COUNTRY_CODE:
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_TERMINAL_COUNTRY_CODE);
				break;
			case EMV_TAG_TRANSACTION_TIME:
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, timeString);
				break;
			case EMV_TAG_CARD_HOLDER_VERIFICATION_RESULT://?????
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_CARD_HOLDER_VERIFICATION_RESULT);
				break;
			case EMV_TAG_TERMINAL_TYPE:
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_TERMINAL_TYPE);
				break;
			case EMV_TAG_UNPREDICTABLE_NUMBER:
				//string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, stringOfRandomNumber);
				string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, inputTransaction->kahroba.randomNumber);
				break;
			default:
				break;
			}
			tlv_setValue(&outputTlvs[i], temporary, (unsigned short)temporaryLength);
		}
	}
	return 0;
}
int kahroba_transmit(Transaction* transaction) {
	int32_t i;
	int32_t result;
	uint16_t tagsListMustBePresentInField55[] = {
		EMV_TAG_TRANSACTION_CURRENCY_CODE,
		EMV_TAG_APPLICATION_PRIMARY_ACCOUNT_NUMBER_SEQUENCE_NUMBER,
		EMV_TAG_APPLICATION_INTERCHANGE_PROFILE,
		EMV_TAG_DEDICATED_FILE_NAME,
		EMV_TAG_TERMINAL_VERIFICATION_RESULT,
		EMV_TAG_TRANSACTION_DATE,
		EMV_TAG_TRANSACTION_TYPE,
		EMV_TAG_AMOUNT_AUTHORISED,
		EMV_TAG_AMOUNT_OTHER,
		EMV_TAG_APPLICATION_VERSION_NUMBER,
		EMV_TAG_ISSUER_APPLICATION_DATA,
		EMV_TAG_TERMINAL_COUNTRY_CODE,
		EMV_TAG_TRANSACTION_TIME,
		EMV_TAG_APPLICATION_CRYPTOGRAM,
		EMV_TAG_CRYPTOGRAM_INFORMATION_DATA,
		EMV_TAG_CARD_HOLDER_VERIFICATION_RESULT,
		EMV_TAG_TERMINAL_TYPE,
		EMV_TAG_APPLICATION_TRANSACTION_COUNTER,
		EMV_TAG_UNPREDICTABLE_NUMBER,
		EMV_TAG_TRACK_2_EQUIVALENT_DATA,
		EMV_TAG_TRACK_1_CVC3,
		EMV_TAG_APPLICATION_LABLE,
		EMV_TAG_LAST_4_DIGITS_OF_PAN,
		EMV_TAG_ISSUER_IDENTIFICATION_NUMBER,
	};
	
	//------------------------------------------------------------------------------------------------------------------------------------------
	Tlv* tlvsListForField55 = tlvArray_new(ARRAY_LENGTH(tagsListMustBePresentInField55));
	if (tlvsListForField55 == NULL) {
		/*goto cleanup;*/
		return -1;
	}

	int32_t tlvsListForField55Length = ARRAY_LENGTH(tagsListMustBePresentInField55);
	for (i = 0; i < tlvsListForField55Length; i++) {
		tlv_setTag(&tlvsListForField55[i], tagsListMustBePresentInField55[i]);
	}
	//------------------------------------------------------------------------------------------------------------------------------------------
	switch (result = kahroba_getData(tlvsListForField55, tlvsListForField55Length, transaction)) {
	case 0://only response 0 is successfull
	{
		//tlvArray_debug(tlvsListForField55, tlvsListForField55Length);

		transaction_setField55(transaction, "");
		for (i = 0; i < tlvsListForField55Length; i++) {
			int8_t hexString[TLV_MAXIMUM_LENGTH_OF_VALUE + 1] = { 0 };
			tlv_convertToHexString(&tlvsListForField55[i], hexString);
			switch (tlv_getTag(&tlvsListForField55[i])) {
			case EMV_TAG_TRACK_2_EQUIVALENT_DATA:
				strcpy(customer_magneticCard_track2,
					hexString +
					unsignedShort_getNumberOfDigitsOfValue(tlv_getTag(&tlvsListForField55[i])) +
					unsignedShort_getNumberOfDigitsOfValue(tlv_getLength(&tlvsListForField55[i])));
				transaction_setTrack2(transaction, hexString +
					unsignedShort_getNumberOfDigitsOfValue(tlv_getTag(&tlvsListForField55[i])) +
					unsignedShort_getNumberOfDigitsOfValue(tlv_getLength(&tlvsListForField55[i])));
				break;

			case EMV_TAG_TRACK_1_CVC3:
			{
				////the lines that has been commented is true, but shaparak want to get 2020202020202020202020202020202020202020202020202020202020 as field 56
				//char tagString[(sizeof(uint16_t) * 2) + 1] = { 0 };
				//char lengthString[(sizeof(uint16_t) * 2) + 1] = { 0 };
				//sprintf(tagString, "%X", tlv_getTag(&tlvsListForField55[i]));
				//sprintf(lengthString, "%X", tlv_getLength(&tlvsListForField55[i]));
				//transaction_setField56(transaction, hexString + strlen(tagString) + strlen(lengthString));
				//debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__,__LINE__, NULL, "hexString: %s", hexString);
				//debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, NULL, "transaction->field56: %s", transaction->field56);


				//transaction_setField56(transaction, "\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20");
				memset(transaction->field56, 0, sizeof(transaction->field56));
				memset(transaction->field56, 0x20, 29);
			}
			break;

			case EMV_TAG_LAST_4_DIGITS_OF_PAN:
				transaction_kahroba_setLast4DigitsOfPan(transaction, hexString +
					unsignedShort_getNumberOfDigitsOfValue(tlv_getTag(&tlvsListForField55[i])) +
					unsignedShort_getNumberOfDigitsOfValue(tlv_getLength(&tlvsListForField55[i])));
				break;


			case EMV_TAG_APPLICATION_LABLE:
			{
				uint8_t o[(16 * 2) + 1] = { 0 };
				hex2bin(o, hexString + 2 + 2, strlen(hexString + 2 + 2));
				transaction_kahroba_setApplicationLable(transaction, o);
			}
			break;

			default:
				transaction_addField55(transaction, hexString);
				break;
			}
		}
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction->field56: %s", transaction->field56);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction.field55: %s", transaction->field55);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction.amount: %s", transaction->amount);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction.track2: %s", transaction->track2);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "customer_magneticCard_track2: %s", customer_magneticCard_track2);
		//---------------------------------------------------------------------------------------------------------------------
		BeepF(4, 200);
		//---------------------------------------------------------------------------------------------------------------------
	}
	break;
	default:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "kahroba_getData() result: %d", result);
		//display error
		tlvArray_delete(tlvsListForField55, tlvsListForField55Length);
		displayBeepNotOk();
		return -2;
	}
	break;
	}
	tlvArray_delete(tlvsListForField55, tlvsListForField55Length);
	return 0;
}

int kahroba_getData(Tlv outputTlvs[], int outputTlvsLength, Transaction* transaction) {
	//============================================================================================================================
	int i;
	//int j;
	//============================================================================================================================
	int transmittingResult = 0;
	//============================================================================================================================
	CommandApdu* commandApdu = NULL;
	if ((commandApdu = commandApdu_new()) == NULL) {
		return (transmittingResult = -1);
	}
	ResponseApdu* responseApdu = NULL;
	if ((responseApdu = responseApdu_new()) == NULL) {
		commandApdu_new(commandApdu);
		return (transmittingResult = -1);
	}
	//============================================================================================================================
	uint8_t sw1 = 0;
	uint8_t sw2 = 0;
	//============================================================================================================================
#define OUTPUT_ARRAY_MAXIMUM_LENGTH			RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH
	unsigned char* outputArray = unsignedCharArray_new(OUTPUT_ARRAY_MAXIMUM_LENGTH);//unsigned char output[OUTPUT_ARRAY_MAXIMUM_LENGTH];
	if (outputArray == NULL) {
		responseApdu_delete(responseApdu);
		commandApdu_new(commandApdu);
		return (transmittingResult = -1);
	}
	unsigned short outputArrayLength;
	//============================================================================================================================
	char description[100 + 1] = { 0 };
	//============================================================================================================================
	Tlv* foundTlv = tlv_new();
	if (!foundTlv) {
		unsignedCharArray_delete(outputArray);
		responseApdu_delete(responseApdu);
		commandApdu_new(commandApdu);
		return (transmittingResult = -1);
	}
	//============================================================================================================================

#define OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH					50
	//Tlv outputTlvs[OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH] = { 0 };
	Tlv* outputTlvArray = tlvArray_new(OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
	int outputTlvArrayLength = 0;
	//============================================================================================================================
	if (outputTlvArray == NULL) {
		tlv_delete(foundTlv);
		unsignedCharArray_delete(outputArray);
		responseApdu_delete(responseApdu);
		commandApdu_new(commandApdu);
		return (transmittingResult = -1);
	}
	else {
		//=======================================================================================================================================

//		emv_selectMasterFile_getCommandApdu(commandApdu);
//		switch (transmittingResult = iso14443_transmit(commandApdu, responseApdu)) {
//		case 0:
//			break;
//		default:
//#ifdef DEBUG_LEVEL_ON_KAHROBA
//			communicationPort_usb_character_sendAsHexaDecimal("transmittingResult: ", transmittingResult, "");
//#endif
//			goto deletingObjects;
//		}
//#ifdef DEBUG_LEVEL_ON_KAHROBA
//		iso14443_getDescriptionOfResponseApdu(responseApdu, description);
//		communicationPort_usb_string_send("description: ", description, ", ");
//#endif
//		unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
//		iso14443_parseResponseApdu(responseApdu, &outputArrayLength, &outputArray[0], &sw1, &sw2);
//		if (sw1 == 0x90 && sw2 == 0x00) {
//#ifdef DEBUG_LEVEL_ON_KAHROBA
//			communicationPort_usb_unsignedCharArray_sendAsHexaDecimal("{Master file selecting result: ", outputArray, outputArrayLength, "},");
//#endif
//			//tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
//			//tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, outputArray, outputArrayLength, inputTagArray, inputTagArrayLength);
//			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
//		}
//		else {
//			return -3;
//		}

		//=======================================================================================================================================
		emv_selectFileByName_getCommandApdu(commandApdu, EMV_PAYMENT_SYSTEM_DIRECTORY_2);
		switch (transmittingResult = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "deletingObjects 1", NULL);
			goto deletingObjects;
		}
		unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parseResponseApdu(responseApdu, &outputArrayLength, &outputArray[0], &sw1, &sw2);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "description: %s", iso14443_getDescriptionOfResponseApdu(responseApdu, description));
		if (iso14443_isOkResponseApdu(responseApdu)) {
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			unsigned short tagsList[] = { EMV_TAG_APPLICATION_IDENTIFIER };
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, outputArray, outputArrayLength, tagsList, ARRAY_LENGTH(tagsList));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, outputArrayLength, EMV_TAG_APPLICATION_IDENTIFIER);
			//tlv_debug(foundTlv);
		}
		else {
			return -3;
		}


		//=======================================================================================================================================
		tlv_getValue(foundTlv, outputArray, &outputArrayLength);
		unsignedCharArray_convertToHexString(transaction->kahroba.applicationId, outputArray, outputArrayLength);
		emv_selectApplicationByAid_getCommandApdu(commandApdu, outputArray, outputArrayLength);
		switch (transmittingResult = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "deletingObjects 2", NULL);
			goto deletingObjects;
		}
		unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parseResponseApdu(responseApdu, &outputArrayLength, &outputArray[0], &sw1, &sw2);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "description: %s", iso14443_getDescriptionOfResponseApdu(responseApdu, description));

		if (iso14443_isOkResponseApdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, outputTlvsLength, outputArray, outputArrayLength);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			unsigned short tagsList[] = { EMV_TAG_PROCESSING_OPTIONS_DATA_OBJECT_LIST, EMV_TAG_ISSUER_IDENTIFICATION_NUMBER };
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, outputArray, outputArrayLength, tagsList, ARRAY_LENGTH(tagsList));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			{
				tlv_reset(foundTlv);
				tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, outputArrayLength, EMV_TAG_ISSUER_IDENTIFICATION_NUMBER);
				unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
				tlv_getValue(foundTlv, outputArray, &outputArrayLength);
				unsignedCharArray_convertToHexString(transaction->kahroba.bin, outputArray, outputArrayLength);
				//debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL,
				//	"transaction_kahroba_getBin(transaction): %s",
				//	transaction_kahroba_getBin(transaction));
			}

			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, outputArrayLength, EMV_TAG_PROCESSING_OPTIONS_DATA_OBJECT_LIST);
			//tlv_debug(foundTlv);
		}
		else {
			return -3;
		}
		//=======================================================================================================================================
		unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		tlv_getValue(foundTlv, outputArray, &outputArrayLength);
		//emv_getProcessingOption_getCommandApdu(commandApdu, outputArray, outputArrayLength);
		emv_getProcessingOption_getCommandApdu(commandApdu, outputArray, outputArrayLength, transaction->amount);
		switch (transmittingResult = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "deletingObjects 3", NULL);
			goto deletingObjects;
		}
		unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parseResponseApdu(responseApdu, &outputArrayLength, &outputArray[0], &sw1, &sw2);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "description: %s", iso14443_getDescriptionOfResponseApdu(responseApdu, description));
		if (iso14443_isOkResponseApdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, outputTlvsLength, outputArray, outputArrayLength);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			uint16_t tagsList[] = { EMV_TAG_APPLICATION_INTERCHANGE_PROFILE, EMV_TAG_APPLICATION_FILE_LOCATOR };
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, outputArray, outputArrayLength, tagsList, ARRAY_LENGTH(tagsList));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, outputArrayLength, EMV_TAG_APPLICATION_FILE_LOCATOR);
			tlv_debug(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, foundTlv);
		}
		else {
			return -3;
		}

		//=======================================================================================================================================
		// save two tags for cdol1
		//=======================================================================================================================================

		unsigned char afl[100] = { 0 };
		unsigned short aflLength = 0;
		tlv_getValue(foundTlv, afl, &aflLength);
		tlv_debug(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, foundTlv);
#ifdef DEBUG_LEVEL_ON_KAHROBA
		communicationPort_usb_unsignedCharArray_sendAsHexaDecimal("{AFL: ", afl, aflLength, "},");
#endif
		//=======================================================================================================================================
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "reading record number: %hhd", afl[1]);
		emv_readRecord_getCommandApdu(commandApdu, afl[1]);
		switch (transmittingResult = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "deletingObjects 4", NULL);

			goto deletingObjects;
		}
		unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parseResponseApdu(responseApdu, &outputArrayLength, &outputArray[0], &sw1, &sw2);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "description: %s", iso14443_getDescriptionOfResponseApdu(responseApdu, description));
		if (iso14443_isOkResponseApdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, outputTlvsLength, outputArray, outputArrayLength);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			uint16_t tagsList[] = {
				EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1,
			};
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, outputArray, outputArrayLength, tagsList, ARRAY_LENGTH(tagsList));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, outputArrayLength, EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1);
			//tlv_debug(foundTlv);
		}
		else {
			return -3;
		}
		//=======================================================================================================================================
		unsigned char cdol1[100] = { 0 };
		unsigned short cdol1Length = 0;
		tlv_getValue(foundTlv, cdol1, &cdol1Length);
#ifdef DEBUG_LEVEL_ON_KAHROBA
		communicationPort_usb_unsignedCharArray_sendAsHexaDecimal("{cdol1: ", cdol1, cdol1Length, "},");
#endif
		//=======================================================================================================================================
		//transaction_kahroba_setPinRequirement(transaction, true);
		//=======================================================================================================================================
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "reading record number: %hhd", afl[2]);
		emv_readRecord_getCommandApdu(commandApdu, afl[2]);
		switch (transmittingResult = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "deletingObjects 5", NULL);
			goto deletingObjects;
		}
		unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parseResponseApdu(responseApdu, &outputArrayLength, &outputArray[0], &sw1, &sw2);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "description: %s", iso14443_getDescriptionOfResponseApdu(responseApdu, description));
		if (iso14443_isOkResponseApdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, outputTlvsLength, outputArray, outputArrayLength);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			unsigned short tagsList[] = { EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1 };
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, outputArray, outputArrayLength, tagsList, ARRAY_LENGTH(tagsList));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, outputArrayLength, EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1);
			//tlv_debug(foundTlv);
		}
		else {
			return -3;
		}

		//=======================================================================================================================================
		emv_generateApplicationCryptogram_getCommandApdu(commandApdu, cdol1, cdol1Length, transaction);
		switch (transmittingResult = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "deletingObjects 6", NULL);

			goto deletingObjects;
		}

		unsignedCharArray_reset(outputArray, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parseResponseApdu(responseApdu, &outputArrayLength, &outputArray[0], &sw1, &sw2);
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "description: %s", iso14443_getDescriptionOfResponseApdu(responseApdu, description));
		if (iso14443_isOkResponseApdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, outputTlvsLength, outputArray, outputArrayLength);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			unsigned short tagsList[] = {
				EMV_TAG_CRYPTOGRAM_INFORMATION_DATA,
				EMV_TAG_APPLICATION_TRANSACTION_COUNTER,
				EMV_TAG_APPLICATION_CRYPTOGRAM,
				EMV_TAG_ISSUER_APPLICATION_DATA,
			};
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(
				outputTlvArray, &outputTlvArrayLength,
				outputArray, (int)outputArrayLength,
				tagsList, ARRAY_LENGTH(tagsList));

			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);

			for (i = 0; i < outputTlvArrayLength; i++) {
				switch (tlv_getTag(&outputTlvArray[i])) {
				case EMV_TAG_APPLICATION_CRYPTOGRAM:
				{
					char tempArray[500] = { 0 };
					unsigned short tempArrayLength = 0;
					tlv_getValue(&outputTlvArray[i], tempArray, &tempArrayLength);
					unsignedCharArray_convertToHexString(transaction->kahroba.applicationCryptogram, tempArray, tempArrayLength);
				}
				break;
				}
			}
		}
		else {
			return -3;
		}
		//=======================================================================================================================================
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction->applicationCryptogram: ", transaction->kahroba.applicationCryptogram);
		(string_convertStringAsDecimalBaseToUnsignedLongLong(transaction->amount) > 2000000) ?
			transaction_kahroba_setPinRequirement(transaction, true)
			:
			transaction_kahroba_setPinRequirement(transaction, false)
			;
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction_kahroba_getPinRequirement(transaction): %s", string_boolalpha(transaction_kahroba_getPinRequirement(transaction)));
		kahroba_setData(outputTlvs, outputTlvsLength, transaction);
		//=======================================================================================================================================
		goto deletingObjects;
		//=======================================================================================================================================
	}
deletingObjects:
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "in deletingObjects, transmittingResult: %d", transmittingResult);
	tlvArray_delete(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
	tlv_delete(foundTlv);
	unsignedCharArray_delete(outputArray);
	responseApdu_delete(responseApdu);
	commandApdu_new(commandApdu);
	return transmittingResult;
}

