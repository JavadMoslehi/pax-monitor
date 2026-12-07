#include "emv/kahroba.h"
#include "pal/pal_system.h"

//====================================================================================================================
#include "app/customer.h"
#include "app/transaction.h"
//====================================================================================================================

int kahroba_set_data(Tlv outputTlvs[], int output_tlvs_length, Transaction* inputTransaction) {
	int i;
	unsigned char date_time_string[20 + 1] = { 0 };
	////dateTime_toString(dateTime, dateTimeString, sizeof(dateTimeString));
	//dateTime_toString(&inputTransaction->solarDateTime, dateTimeString, sizeof(dateTimeString));
	date_time_to_string(&inputTransaction->gregorianDateTime, date_time_string, sizeof(date_time_string));
	unsigned char date_string[6 + 1] = { 0 };
	string_substring_from_index_to_length(date_string, date_time_string, 2, 6);
	unsigned char time_string[6 + 1] = { 0 };
	string_sub_string_from_index(time_string, date_time_string, 8);

	for (i = 0; i < output_tlvs_length; i++) {
		if (tlv_getLength(&outputTlvs[i]) == 0) {
			unsigned char temporary[512] = { 0 };
			int/*unsigned short*/ temporary_length = 0;
			switch (tlv_getTag(&outputTlvs[i])) {
			case EMV_TAG_TRANSACTION_CURRENCY_CODE:
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, EMV_VALUE_TRANSACTION_CURRENCY_CODE);
				break;
			case EMV_TAG_TERMINAL_VERIFICATION_RESULT:
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, EMV_VALUE_TERMINAL_VERIFICATION_RESULT);
				break;
			case EMV_TAG_TRANSACTION_DATE:
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, date_string);
				break;
			case EMV_TAG_TRANSACTION_TYPE:
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, EMV_VALUE_TRANSACTION_TYPE);
				break;
			case EMV_TAG_AMOUNT_AUTHORISED:
				//string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, EMV_VALUE_AMOUNT_AUTHORISED);
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, inputTransaction->amount);
				break;
			case EMV_TAG_AMOUNT_OTHER:
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, EMV_VALUE_AMOUNT_OTHER);
				break;
			case EMV_TAG_TERMINAL_COUNTRY_CODE:
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, EMV_VALUE_TERMINAL_COUNTRY_CODE);
				break;
			case EMV_TAG_TRANSACTION_TIME:
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, time_string);
				break;
			case EMV_TAG_CARD_HOLDER_VERIFICATION_RESULT://?????
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, EMV_VALUE_CARD_HOLDER_VERIFICATION_RESULT);
				break;
			case EMV_TAG_TERMINAL_TYPE:
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, EMV_VALUE_TERMINAL_TYPE);
				break;
			case EMV_TAG_UNPREDICTABLE_NUMBER:
				//string_convertHexStringToUnsignedCharArray(temporary, &temporaryLength, stringOfRandomNumber);
				string_convert_hex_string_to_unsigned_char_array(temporary, &temporary_length, inputTransaction->kahroba.random_number);
				break;
			default:
				break;
			}
			tlv_setValue(&outputTlvs[i], temporary, (unsigned short)temporary_length);
		}
	}
	return 0;
}
int kahroba_transmit(Transaction* transaction) {
	int32_t i;
	int32_t result;
	uint16_t tags_list_must_be_present_in_field55[] = {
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
	Tlv* tlvsListForField55 = tlvArray_new(ARRAY_LENGTH(tags_list_must_be_present_in_field55));
	if (tlvsListForField55 == NULL) {
		/*goto cleanup;*/
		return -1;
	}

	int32_t tlvs_list_for_field55_length = ARRAY_LENGTH(tags_list_must_be_present_in_field55);
	for (i = 0; i < tlvs_list_for_field55_length; i++) {
		tlv_setTag(&tlvsListForField55[i], tags_list_must_be_present_in_field55[i]);
	}
	//------------------------------------------------------------------------------------------------------------------------------------------
	switch (result = kahroba_get_data(tlvsListForField55, tlvs_list_for_field55_length, transaction)) {
	case 0://only response 0 is successfull
	{
		//tlvArray_debug(tlvsListForField55, tlvsListForField55Length);

		transaction_set_field55(transaction, "");
		for (i = 0; i < tlvs_list_for_field55_length; i++) {
			int8_t hex_string[TLV_MAXIMUM_LENGTH_OF_VALUE + 1] = { 0 };
			tlv_convertToHexString(&tlvsListForField55[i], hex_string);
			switch (tlv_getTag(&tlvsListForField55[i])) {
			case EMV_TAG_TRACK_2_EQUIVALENT_DATA:
				strcpy(customer_magnetic_card_track2,
					hex_string +
					unsigned_short_get_number_of_digits_of_value(tlv_getTag(&tlvsListForField55[i])) +
					unsigned_short_get_number_of_digits_of_value(tlv_getLength(&tlvsListForField55[i])));
				transaction_set_track2(transaction, hex_string +
					unsigned_short_get_number_of_digits_of_value(tlv_getTag(&tlvsListForField55[i])) +
					unsigned_short_get_number_of_digits_of_value(tlv_getLength(&tlvsListForField55[i])));
				break;

			case EMV_TAG_TRACK_1_CVC3:
			{
				////the lines that has been commented is true, but shaparak want to get 2020202020202020202020202020202020202020202020202020202020 as field 56
				//char tagString[(sizeof(uint16_t) * 2) + 1] = { 0 };
				//char lengthString[(sizeof(uint16_t) * 2) + 1] = { 0 };
				//sprintf(tagString, "%X", tlv_getTag(&tlvsListForField55[i]));
				//sprintf(lengthString, "%X", tlv_getLength(&tlvsListForField55[i]));
				//transaction_setField56(transaction, hexString + strlen(tagString) + strlen(lengthString));


				//transaction_setField56(transaction, "\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20");
				memset(transaction->field56, 0, sizeof(transaction->field56));
				memset(transaction->field56, 0x20, 29);
			}
			break;

			case EMV_TAG_LAST_4_DIGITS_OF_PAN:
				transaction_kahroba_set_last4_digits_of_pan(transaction, hex_string +
					unsigned_short_get_number_of_digits_of_value(tlv_getTag(&tlvsListForField55[i])) +
					unsigned_short_get_number_of_digits_of_value(tlv_getLength(&tlvsListForField55[i])));
				break;


			case EMV_TAG_APPLICATION_LABLE:
			{
				uint8_t o[(16 * 2) + 1] = { 0 };
				hex2bin(o, hex_string + 2 + 2, strlen(hex_string + 2 + 2));
				transaction_kahroba_set_application_lable(transaction, o);
			}
			break;

			default:
				transaction_add_field55(transaction, hex_string);
				break;
			}
		}
		LOG_DBG(LOG_MOD_CARD, "transaction->field56: %s", transaction->field56);
		LOG_DBG(LOG_MOD_CARD, "transaction.field55: %s", transaction->field55);
		LOG_DBG(LOG_MOD_CARD, "transaction.amount: %s", transaction->amount);
		LOG_DBG(LOG_MOD_CARD, "transaction.track2: %s", transaction->track2);
		LOG_DBG(LOG_MOD_CARD, "customer_magneticCard_track2: %s", customer_magnetic_card_track2);
		//---------------------------------------------------------------------------------------------------------------------
		pal_system_beep_freq(4, 200);
		//---------------------------------------------------------------------------------------------------------------------
	}
	break;
	default:
	{
		LOG_DBG(LOG_MOD_CARD, "kahroba_getData() result: %d", result);
		//display error
		tlvArray_delete(tlvsListForField55, tlvs_list_for_field55_length);
		display_beep_not_ok();
		return -2;
	}
	break;
	}
	tlvArray_delete(tlvsListForField55, tlvs_list_for_field55_length);
	return 0;
}

int kahroba_get_data(Tlv outputTlvs[], int output_tlvs_length, Transaction* transaction) {
	//============================================================================================================================
	int i;
	//int j;
	//============================================================================================================================
	int transmitting_result = 0;
	//============================================================================================================================
	command_apdu* commandApdu = NULL;
	if ((commandApdu = command_apdu_new()) == NULL) {
		return (transmitting_result = -1);
	}
	response_apdu* responseApdu = NULL;
	if ((responseApdu = response_apdu_new()) == NULL) {
		command_apdu_new(commandApdu);
		return (transmitting_result = -1);
	}
	//============================================================================================================================
	uint8_t sw1 = 0;
	uint8_t sw2 = 0;
	//============================================================================================================================
#define OUTPUT_ARRAY_MAXIMUM_LENGTH			RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH
	unsigned char* output_array = unsigned_char_array_new(OUTPUT_ARRAY_MAXIMUM_LENGTH);//unsigned char output[OUTPUT_ARRAY_MAXIMUM_LENGTH];
	if (output_array == NULL) {
		response_apdu_delete(responseApdu);
		command_apdu_new(commandApdu);
		return (transmitting_result = -1);
	}
	unsigned short output_array_length;
	//============================================================================================================================
	char description[100 + 1] = { 0 };
	//============================================================================================================================
	Tlv* foundTlv = tlv_new();
	if (!foundTlv) {
		unsigned_char_array_delete(output_array);
		response_apdu_delete(responseApdu);
		command_apdu_new(commandApdu);
		return (transmitting_result = -1);
	}
	//============================================================================================================================

#define OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH					50
	//Tlv outputTlvs[OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH] = { 0 };
	Tlv* outputTlvArray = tlvArray_new(OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
	int output_tlv_array_length = 0;
	//============================================================================================================================
	if (outputTlvArray == NULL) {
		tlv_delete(foundTlv);
		unsigned_char_array_delete(output_array);
		response_apdu_delete(responseApdu);
		command_apdu_new(commandApdu);
		return (transmitting_result = -1);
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
		emv_select_file_by_name_get_command_apdu(commandApdu, EMV_PAYMENT_SYSTEM_DIRECTORY_2);
		switch (transmitting_result = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			LOG_DBG(LOG_MOD_CARD, "deletingObjects 1");
			goto deletingObjects;
		}
		unsigned_char_array_reset(output_array, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parse_response_apdu(responseApdu, &output_array_length, &output_array[0], &sw1, &sw2);
		LOG_DBG(LOG_MOD_CARD, "description: %s", iso14443_get_description_of_response_apdu(responseApdu, description));
		if (iso14443_is_ok_response_apdu(responseApdu)) {
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			unsigned short tags_list[] = { EMV_TAG_APPLICATION_IDENTIFIER };
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &output_tlv_array_length, output_array, output_array_length, tags_list, ARRAY_LENGTH(tags_list));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, output_array_length, EMV_TAG_APPLICATION_IDENTIFIER);
			//tlv_debug(foundTlv);
		}
		else {
			return -3;
		}


		//=======================================================================================================================================
		tlv_getValue(foundTlv, output_array, &output_array_length);
		unsigned_char_array_convert_to_hex_string(transaction->kahroba.application_id, output_array, output_array_length);
		emv_select_application_by_aid_get_command_apdu(commandApdu, output_array, output_array_length);
		switch (transmitting_result = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			LOG_DBG(LOG_MOD_CARD, "deletingObjects 2");
			goto deletingObjects;
		}
		unsigned_char_array_reset(output_array, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parse_response_apdu(responseApdu, &output_array_length, &output_array[0], &sw1, &sw2);
		LOG_DBG(LOG_MOD_CARD, "description: %s", iso14443_get_description_of_response_apdu(responseApdu, description));

		if (iso14443_is_ok_response_apdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, output_tlvs_length, output_array, output_array_length);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			unsigned short tags_list[] = { EMV_TAG_PROCESSING_OPTIONS_DATA_OBJECT_LIST, EMV_TAG_ISSUER_IDENTIFICATION_NUMBER };
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &output_tlv_array_length, output_array, output_array_length, tags_list, ARRAY_LENGTH(tags_list));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			{
				tlv_reset(foundTlv);
				tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, output_array_length, EMV_TAG_ISSUER_IDENTIFICATION_NUMBER);
				unsigned_char_array_reset(output_array, OUTPUT_ARRAY_MAXIMUM_LENGTH);
				tlv_getValue(foundTlv, output_array, &output_array_length);
				unsigned_char_array_convert_to_hex_string(transaction->kahroba.bin, output_array, output_array_length);
				//	"transaction_kahroba_getBin(transaction): %s",
				//	transaction_kahroba_getBin(transaction));
			}

			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, output_array_length, EMV_TAG_PROCESSING_OPTIONS_DATA_OBJECT_LIST);
			//tlv_debug(foundTlv);
		}
		else {
			return -3;
		}
		//=======================================================================================================================================
		unsigned_char_array_reset(output_array, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		tlv_getValue(foundTlv, output_array, &output_array_length);
		//emv_getProcessingOption_getCommandApdu(commandApdu, outputArray, outputArrayLength);
		emv_get_processing_option_get_command_apdu(commandApdu, output_array, output_array_length, transaction->amount);
		switch (transmitting_result = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			LOG_DBG(LOG_MOD_CARD, "deletingObjects 3");
			goto deletingObjects;
		}
		unsigned_char_array_reset(output_array, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parse_response_apdu(responseApdu, &output_array_length, &output_array[0], &sw1, &sw2);
		LOG_DBG(LOG_MOD_CARD, "description: %s", iso14443_get_description_of_response_apdu(responseApdu, description));
		if (iso14443_is_ok_response_apdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, output_tlvs_length, output_array, output_array_length);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			uint16_t tags_list[] = { EMV_TAG_APPLICATION_INTERCHANGE_PROFILE, EMV_TAG_APPLICATION_FILE_LOCATOR };
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &output_tlv_array_length, output_array, output_array_length, tags_list, ARRAY_LENGTH(tags_list));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, output_array_length, EMV_TAG_APPLICATION_FILE_LOCATOR);
		}
		else {
			return -3;
		}

		//=======================================================================================================================================
		// save two tags for cdol1
		//=======================================================================================================================================

		unsigned char afl[100] = { 0 };
		unsigned short afl_length = 0;
		tlv_getValue(foundTlv, afl, &afl_length);
#ifdef DEBUG_LEVEL_ON_KAHROBA
		LOG_HEX(LOG_MOD_CARD, "{AFL: ", afl, afl_length);
#endif
		//=======================================================================================================================================
		LOG_DBG(LOG_MOD_CARD, "reading record number: %hhd", afl[1]);
		emv_read_record_get_command_apdu(commandApdu, afl[1]);
		switch (transmitting_result = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			LOG_DBG(LOG_MOD_CARD, "deletingObjects 4");

			goto deletingObjects;
		}
		unsigned_char_array_reset(output_array, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parse_response_apdu(responseApdu, &output_array_length, &output_array[0], &sw1, &sw2);
		LOG_DBG(LOG_MOD_CARD, "description: %s", iso14443_get_description_of_response_apdu(responseApdu, description));
		if (iso14443_is_ok_response_apdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, output_tlvs_length, output_array, output_array_length);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			uint16_t tags_list[] = {
				EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1,
			};
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &output_tlv_array_length, output_array, output_array_length, tags_list, ARRAY_LENGTH(tags_list));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, output_array_length, EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1);
			//tlv_debug(foundTlv);
		}
		else {
			return -3;
		}
		//=======================================================================================================================================
		unsigned char cdol1[100] = { 0 };
		unsigned short cdol1_length = 0;
		tlv_getValue(foundTlv, cdol1, &cdol1_length);
#ifdef DEBUG_LEVEL_ON_KAHROBA
		LOG_HEX(LOG_MOD_CARD, "{cdol1: ", cdol1, cdol1_length);
#endif
		//=======================================================================================================================================
		//transaction_kahroba_setPinRequirement(transaction, true);
		//=======================================================================================================================================
		LOG_DBG(LOG_MOD_CARD, "reading record number: %hhd", afl[2]);
		emv_read_record_get_command_apdu(commandApdu, afl[2]);
		switch (transmitting_result = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			LOG_DBG(LOG_MOD_CARD, "deletingObjects 5");
			goto deletingObjects;
		}
		unsigned_char_array_reset(output_array, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parse_response_apdu(responseApdu, &output_array_length, &output_array[0], &sw1, &sw2);
		LOG_DBG(LOG_MOD_CARD, "description: %s", iso14443_get_description_of_response_apdu(responseApdu, description));
		if (iso14443_is_ok_response_apdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, output_tlvs_length, output_array, output_array_length);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			unsigned short tags_list[] = { EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1 };
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvArray, &output_tlv_array_length, output_array, output_array_length, tags_list, ARRAY_LENGTH(tags_list));
			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);
			tlv_reset(foundTlv);
			tlvArray_findFirstElementByTag(foundTlv, outputTlvArray, output_array_length, EMV_TAG_CARD_RISK_MANAGEMENT_DATA_OBJECT_LIST_1);
			//tlv_debug(foundTlv);
		}
		else {
			return -3;
		}

		//=======================================================================================================================================
		emv_generate_application_cryptogram_get_command_apdu(commandApdu, cdol1, cdol1_length, transaction);
		switch (transmitting_result = iso14443_transmit(commandApdu, responseApdu)) {
		case 0:
			break;
		default:
			LOG_DBG(LOG_MOD_CARD, "deletingObjects 6");

			goto deletingObjects;
		}

		unsigned_char_array_reset(output_array, OUTPUT_ARRAY_MAXIMUM_LENGTH);
		iso14443_parse_response_apdu(responseApdu, &output_array_length, &output_array[0], &sw1, &sw2);
		LOG_DBG(LOG_MOD_CARD, "description: %s", iso14443_get_description_of_response_apdu(responseApdu, description));
		if (iso14443_is_ok_response_apdu(responseApdu)) {
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_getValueFromUnsignedCharArrayAsTlv(outputTlvs, output_tlvs_length, output_array, output_array_length);
			//--------------------------------------------------------------------------------------------------------------------
			tlvArray_reset(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
			unsigned short tags_list[] = {
				EMV_TAG_CRYPTOGRAM_INFORMATION_DATA,
				EMV_TAG_APPLICATION_TRANSACTION_COUNTER,
				EMV_TAG_APPLICATION_CRYPTOGRAM,
				EMV_TAG_ISSUER_APPLICATION_DATA,
			};
			tlv_findTagsListFromThisUnsignedCharArrayAsTlv(
				outputTlvArray, &output_tlv_array_length,
				output_array, (int)output_array_length,
				tags_list, ARRAY_LENGTH(tags_list));

			//tlvArray_debug(outputTlvArray, outputTlvArrayLength);

			for (i = 0; i < output_tlv_array_length; i++) {
				switch (tlv_getTag(&outputTlvArray[i])) {
				case EMV_TAG_APPLICATION_CRYPTOGRAM:
				{
					char temp_array[500] = { 0 };
					unsigned short temp_array_length = 0;
					tlv_getValue(&outputTlvArray[i], temp_array, &temp_array_length);
					unsigned_char_array_convert_to_hex_string(transaction->kahroba.application_cryptogram, temp_array, temp_array_length);
				}
				break;
				}
			}
		}
		else {
			return -3;
		}
		//=======================================================================================================================================
		LOG_DBG(LOG_MOD_CARD, "transaction->applicationCryptogram: ", transaction->kahroba.application_cryptogram);
		(string_convert_string_as_decimal_base_to_unsigned_long_long(transaction->amount) > 2000000) ?
			transaction_kahroba_set_pin_requirement(transaction, true)
			:
			transaction_kahroba_set_pin_requirement(transaction, false)
			;
		LOG_DBG(LOG_MOD_CARD, "transaction_kahroba_getPinRequirement(transaction): %s", string_boolalpha(transaction_kahroba_get_pin_requirement(transaction)));
		kahroba_set_data(outputTlvs, output_tlvs_length, transaction);
		//=======================================================================================================================================
		goto deletingObjects;
		//=======================================================================================================================================
	}
deletingObjects:
	LOG_DBG(LOG_MOD_CARD, "in deletingObjects, transmittingResult: %d", transmitting_result);
	tlvArray_delete(outputTlvArray, OUTPUT_TLV_ARRAY_MAXIMUM_LENGTH);
	tlv_delete(foundTlv);
	unsigned_char_array_delete(output_array);
	response_apdu_delete(responseApdu);
	command_apdu_new(commandApdu);
	return transmitting_result;
}

