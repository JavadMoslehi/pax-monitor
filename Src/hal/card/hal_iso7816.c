#include "hal/card/hal_iso7816.h"
//============================================================================================================


//============================================================================================================
command_apdu* iso7816_create_command_apdu_case1(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2) {
	return command_apdu_create_case1(commandApdu, input_class, input_instruction, input_parameter1, input_parameter2);
}
command_apdu* iso7816_create_command_apdu_case2(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_epilogue_data_length) {
	return command_apdu_create_case2(commandApdu, input_class, input_instruction, input_parameter1, input_parameter2, input_epilogue_data_length);
}
command_apdu* iso7816_create_command_apdu_case3(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData) {
	return command_apdu_create_case3(commandApdu, input_class, input_instruction, input_parameter1, input_parameter2, input_data_length, inputData);
}
command_apdu* iso7816_create_command_apdu_case4(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData, unsigned short input_epilogue_data_length) {
	return command_apdu_create_case4(commandApdu, input_class, input_instruction, input_parameter1, input_parameter2, input_data_length, inputData, input_epilogue_data_length);
}
void iso7816_reset_command_apdu(command_apdu* thisResponseApdu) {
	command_apdu_reset(thisResponseApdu);
}
void iso7816_reset_response_apdu(response_apdu* thisResponseApdu) {
	response_apdu_reset(thisResponseApdu);
}
void iso7816_parse_response_apdu(response_apdu* inputResponseApdu, unsigned short* outputDataLength, unsigned char* output_data, unsigned char* outputSw1, unsigned char* outputSw2) {
	response_apdu_parse(inputResponseApdu, outputDataLength, output_data, outputSw1, outputSw2);
}
bool iso7816_is_ok_response_apdu(response_apdu* thisResponseApdu) {
	return response_apdu_is_ok(thisResponseApdu);
}
char* iso7816_get_description_of_response_apdu(response_apdu* thisResponseApdu, char* output_string) {
	return response_apdu_get_description_of_sw1_sw2(thisResponseApdu, output_string);
}
void iso7816_debug_apdu(command_apdu *commandApdu, response_apdu * responseApdu) {
	command_apdu_debug(commandApdu);
	response_apdu_debug(responseApdu);
}
int iso7816_detect_icc(unsigned char slot) {
	return icc_reader_detect_icc(slot);
}
unsigned char iso7816_transmit_icc(unsigned char slot, command_apdu* commandApdu, response_apdu *responseApdu) {
	unsigned char status;

	iso7816_reset_response_apdu(responseApdu);
	status = icc_reader_transmit(slot, commandApdu, responseApdu);
	iso7816_debug_apdu(commandApdu, responseApdu);
	return status;
}

//============================================================================================================


