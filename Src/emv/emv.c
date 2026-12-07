#include "emv/emv.h"
//====================================================================================================================
void emv_select_master_file_get_command_apdu(command_apdu* outputCommandApdu) {
	iso14443_create_command_apdu_case2(outputCommandApdu, ISO_7816_COMMAND_APDU_CLASS, ISO_7816_COMMAND_APDU_INSTRUCTION_SELECT_FILE,
		0x04, 0x00, RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
}
//====================================================================================================================
void emv_select_file_by_name_get_command_apdu(command_apdu* outputCommandApdu, char* inputStringOfFileName) {
	unsigned char output_array[512] = { 0 };
	int output_array_length = 0;
	unsigned_char_array_reset(output_array, ARRAY_LENGTH(output_array));
	string_convert_ascii_string_to_unsigned_char_array(output_array, &output_array_length, inputStringOfFileName);
	iso14443_create_command_apdu_case4(outputCommandApdu,
		ISO_7816_COMMAND_APDU_CLASS,
		ISO_7816_COMMAND_APDU_INSTRUCTION_SELECT_FILE,
		0x04,
		0x00,
		output_array_length,
		output_array,
		RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
}
//====================================================================================================================
void emv_select_application_by_aid_get_command_apdu(command_apdu* outputCommandApdu, unsigned char input_application_aid[], unsigned short input_application_aid_length) {
	iso14443_create_command_apdu_case4(outputCommandApdu, ISO_7816_COMMAND_APDU_CLASS,
		ISO_7816_COMMAND_APDU_INSTRUCTION_SELECT_FILE, 0x04, 0x00,
		input_application_aid_length, input_application_aid, (unsigned short)RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
}
//====================================================================================================================
void emv_get_processing_option_get_tlvs(Tlv outputTlvsOfPdol[], int* outputTlvsOfPdolLength, unsigned char input_array[], int input_array_length) {
	tlv_parseUnsingedCharArrayAsTls(outputTlvsOfPdol, outputTlvsOfPdolLength, input_array, input_array_length);
}

//void emv_getProcessingOption_getCommandApdu(CommandApdu* outputCommandApdu, unsigned char inputArray[], int inputArrayLength) {
void emv_get_processing_option_get_command_apdu(command_apdu* outputCommandApdu, unsigned char input_array[], int input_array_length, char* inputAmountThatItShouldBeAuthorisedByContactlessPaltform) {
	int i;
#ifdef DEBUG_LEVEL_ON_KAHROBA
	LOG_HEX(LOG_MOD_CARD, "{ pdol: ", input_array, input_array_length);
#endif
	//================================================================================================================
#define TLV_ARRAY_LENGTH_MAXIMUM	20
	Tlv *tlvs = tlvArray_new(TLV_ARRAY_LENGTH_MAXIMUM);//Tlv tlvs[20] = { 0 };
	if (tlvs == NULL) {
		command_apdu_reset(outputCommandApdu);
		return;
	}
	int tlvs_length = 0;	
	//================================================================================================================
	tlv_parseUnsingedCharArrayAsTls(tlvs, &tlvs_length, input_array, input_array_length);
	//================================================================================================================
	for (i = 0; i < tlvs_length; i++) {
		unsigned char data[512] = { 0 };
		int data_length = 0;

		switch (tlv_getTag(&tlvs[i])) {
		case EMV_TAG_CARD_DATA_OBJECT_LIST:
		case 0x9FF0:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TERMINAL_TRANSACTION_PROCESSING_INFORMATION);
			break;
		case EMV_TAG_AMOUNT_AUTHORISED:
			//string_convertHexStringToUnsignedCharArray(data, &dataLength, EMV_VALUE_AMOUNT_AUTHORISED);
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)inputAmountThatItShouldBeAuthorisedByContactlessPaltform);
			break;
		case EMV_TAG_TRANSACTION_CURRENCY_CODE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TRANSACTION_CURRENCY_CODE);
			break;
		case EMV_TAG_TERMINAL_COUNTRY_CODE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TERMINAL_COUNTRY_CODE);
			break;
		case EMV_TAG_TERMINAL_TYPE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TERMINAL_TYPE);
			break;
		case EMV_TAG_TRANSACTION_TYPE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TRANSACTION_TYPE);
			break;
		}
		tlv_setValue(&tlvs[i], data, data_length);
	}
	//================================================================================================================
	unsigned char data[COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH] = { 0 };
	int data_length = 0;
	//================================================================================================================
	if (input_array_length == 0 || input_array == NULL) {
		unsigned char temporary[] = { 0x80, 0x00 };
		memmove(data, temporary, ARRAY_LENGTH(temporary));
		data_length = ARRAY_LENGTH(temporary);
	}
	else {
		//------------------------------------------------------------------------------------------------------------		
		for (i = 0; i < tlvs_length; i++) {
			unsigned char temporary[512] = { 0 };
			unsigned short temporary_length = 0;
			tlv_getValue(&tlvs[i], temporary, &temporary_length);
			memmove(data + data_length, temporary, temporary_length);
			data_length += temporary_length;
		}
#ifdef DEBUG_LEVEL_ON_KAHROBA
		LOG_HEX(LOG_MOD_CARD, "{ data: ", data, data_length);
#endif
		//------------------------------------------------------------------------------------------------------------
		memmove(data + unsigned_long_long_get_number_of_byte_of_value(data_length), data, data_length);
		memmove(data, &data_length, unsigned_long_long_get_number_of_byte_of_value(data_length));
		data_length += unsigned_long_long_get_number_of_byte_of_value(data_length);
#ifdef DEBUG_LEVEL_ON_KAHROBA
		LOG_HEX(LOG_MOD_CARD, "{ data: ", data, data_length);
#endif
		//------------------------------------------------------------------------------------------------------------
		memmove(data + unsigned_long_long_get_number_of_byte_of_value(EMV_TAG_COMMAND_TEMPLATE), data, data_length);
		switch (unsigned_long_long_get_number_of_byte_of_value(EMV_TAG_COMMAND_TEMPLATE)) {
		case 1:
			data[0] = EMV_TAG_COMMAND_TEMPLATE;
			break;
		case 2:
			unsigned_char_array_set_unsigned_short_at_index(data, ARRAY_LENGTH(data), data_length, EMV_TAG_COMMAND_TEMPLATE);
			break;
		case 4:
			unsigned_char_array_set_unsigned_int_at_index(data, ARRAY_LENGTH(data), data_length, EMV_TAG_COMMAND_TEMPLATE);//this have bug for extended tag
			break;
		case 8:
			unsigned_char_array_set_unsigned_long_long_at_index(data, ARRAY_LENGTH(data), data_length, EMV_TAG_COMMAND_TEMPLATE);//this have bug for extended tag
			break;
		}
		data_length += unsigned_long_long_get_number_of_byte_of_value(EMV_TAG_COMMAND_TEMPLATE);//This is for tag extended
#ifdef DEBUG_LEVEL_ON_KAHROBA
		LOG_HEX(LOG_MOD_CARD, "{ data: ", data, data_length);
#endif
		//------------------------------------------------------------------------------------------------------------
	}
	//================================================================================================================
	iso14443_create_command_apdu_case4(outputCommandApdu, 0x80,
		ISO_7816_COMMAND_APDU_INSTRUCTION_GET_PROCESSING_OPTIONS, 0x00, 0x00, data_length, data, RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
	//================================================================================================================
	tlvArray_delete(tlvs, TLV_ARRAY_LENGTH_MAXIMUM);
}
//====================================================================================================================
void emv_read_record_get_command_apdu(command_apdu* outputCommandApdu, unsigned char record_number) {
	iso14443_create_command_apdu_case2(outputCommandApdu, ISO_7816_COMMAND_APDU_CLASS,
		ISO_7816_COMMAND_APDU_INSTRUCTION_READ_RECORD, record_number, 0x0C, RESPONSE_APDU_DATA_OUT_MAXIMUM_LENGTH);
}
//====================================================================================================================
void emv_generate_application_cryptogram_get_command_apdu(command_apdu* outputCommandApdu, unsigned char input_array[], int input_array_length, Transaction* inputTransaction) {
	int i;
	//================================================================================================================
	const int tlv_array_length_maximum = 20;
	Tlv* tlvs = tlvArray_new(tlv_array_length_maximum);//Tlv tlvs[20] = { 0 };
	if (tlvs == NULL) {
		command_apdu_reset(outputCommandApdu);
		return;
	}
	int tlvs_length = 0;
	//================================================================================================================
	tlv_parseUnsingedCharArrayAsTls(tlvs, &tlvs_length, input_array, input_array_length);
	//================================================================================================================
	unsigned char date_time_string[20 + 1] = { 0 };
	//dateTime_toString(&inputTransaction->solarDateTime, dateTimeString, sizeof(dateTimeString));
	date_time_to_string(&inputTransaction->gregorianDateTime, (char*)date_time_string, sizeof(date_time_string));
	unsigned char date_string[6 + 1] = { 0 };
	string_substring_from_index_to_length((char*)date_string, (char*)date_time_string, 2, 6);
	unsigned char time_string[6 + 1] = { 0 };
	string_sub_string_from_index((char*)time_string, (char*)date_time_string, 8);
	//================================================================================================================

	//these values must be found in future from Mrs Amini
	for (i = 0; i < tlvs_length; i++) {
		unsigned char data[COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH] = { 0 };
		int data_length = 0;
		switch (tlv_getTag(&tlvs[i])) {
		case EMV_TAG_AMOUNT_AUTHORISED:
			//string_convertHexStringToUnsignedCharArray(data, &dataLength, EMV_VALUE_AMOUNT_AUTHORISED);
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)inputTransaction->amount);
			break;
		case EMV_TAG_AMOUNT_OTHER:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_AMOUNT_OTHER);
			break;
		case EMV_TAG_TERMINAL_COUNTRY_CODE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TERMINAL_COUNTRY_CODE);
			break;
		case EMV_TAG_TERMINAL_VERIFICATION_RESULT://?????
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TERMINAL_VERIFICATION_RESULT);
			break;
		case EMV_TAG_TRANSACTION_CURRENCY_CODE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TRANSACTION_CURRENCY_CODE);
			break;
		case EMV_TAG_TRANSACTION_DATE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, date_string);
			break;
		case EMV_TAG_TRANSACTION_TIME:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, time_string);
			break;
		case EMV_TAG_TRANSACTION_TYPE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_TRANSACTION_TYPE);
			break;
		case EMV_TAG_UNPREDICTABLE_NUMBER: 
			unsigned_int_convert_to_hex_string(inputTransaction->kahroba.random_number,int_generate_random_number(1000000000, 9999999999));
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, inputTransaction->kahroba.random_number);
			break;
		case EMV_TAG_TERMINAL_TYPE:
			string_convert_hex_string_to_unsigned_char_array(data, &data_length,(unsigned char*)EMV_VALUE_TERMINAL_TYPE);
			break;
		case EMV_TAG_CARD_HOLDER_VERIFICATION_RESULT://?????
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_CARD_HOLDER_VERIFICATION_RESULT);
			break;
		case EMV_TAG_MERCHANT_NAME_AND_LOCATION://?????
			string_convert_hex_string_to_unsigned_char_array(data, &data_length, (unsigned char*)EMV_VALUE_MERCHANT_NAME_AND_LOCATION);
			break;
		}
		tlv_setValue(&tlvs[i], data, data_length);
	}
	//================================================================================================================
	//================================================================================================================
	unsigned char data[COMMAND_APDU_DATA_IN_MAXIMUM_LENGTH] = { 0 };
	unsigned short data_length = 0;
	for (i = 0; i < tlvs_length; i++) {
		unsigned char output[512] = { 0 };
		unsigned short output_length = 0;
		tlv_getValue(&tlvs[i], output, &output_length);
		memmove(data + data_length, output, output_length);
		data_length += output_length;
	}
//#ifdef DEBUG_LEVEL_ON_KAHROBA
//	communicationPort_usb_unsignedCharArray_sendAsHexaDecimal("emv_generateApplicationCryptogram_getCommandApdu() {data: ", data, dataLength, "}, ");
//#endif
	//================================================================================================================
	iso14443_create_command_apdu_case4(
		outputCommandApdu,
		0x80,
		ISO_7816_COMMAND_APDU_INSTRUCTION_GENERATE_APPLICATION_CRYPTOGRAM,
		0x80,
		0x00,
		data_length,
		data,
		0x0100);
	//================================================================================================================
	tlvArray_delete(tlvs, tlv_array_length_maximum);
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


int int_generate_random_number(unsigned int input_floor, unsigned int input_ceil) {
	DateTime gregorianDateTime;
	DateTime solarDateTime;
	terminal_get_date_time(&gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&solarDateTime, &gregorianDateTime);
	srand((unsigned int)date_time_generate_random_number_from_this_time(&solarDateTime));
	//============================================================================================================================================
	if (input_floor == input_ceil) {
		if (input_floor < 0) {
			input_floor = 0;
		}
		else if (0 < input_floor && input_floor < 0xFFFFFFFF) {
			;
		}
		else if (input_floor > 0xFFFFFFFF) {
			input_floor = 0xFFFFFFFF;
		}
		if (input_ceil < 0) {
			input_ceil = 0;
		}
		else if (0 < input_ceil && input_ceil < 0xFFFFFFFF) {
			;
		}
		else if (input_ceil > 0xFFFFFFFF) {
			input_ceil = 0xFFFFFFFF;
		}
	}
	//============================================================================================================================================
	return ((rand() % (input_ceil - input_floor)) + input_floor);
}
