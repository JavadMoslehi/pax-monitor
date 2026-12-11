#include "hal/card/hal_iso14443.h"
//============================================================================================================
#include "pal/monitor/pal_serial.h"


//============================================================================================================
command_apdu* iso14443_create_command_apdu_case1(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2) {
	return command_apdu_create_case1(commandApdu, input_class, input_instruction, input_parameter1, input_parameter2);
}
command_apdu* iso14443_create_command_apdu_case2(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_epilogue_data_length) {
	return command_apdu_create_case2(commandApdu, input_class, input_instruction, input_parameter1, input_parameter2, input_epilogue_data_length);
}
command_apdu* iso14443_create_command_apdu_case3(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData) {
	return command_apdu_create_case3(commandApdu, input_class, input_instruction, input_parameter1, input_parameter2, input_data_length, inputData);
}
command_apdu* iso14443_create_command_apdu_case4(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData, unsigned short input_epilogue_data_length) {
	return command_apdu_create_case4(commandApdu, input_class, input_instruction, input_parameter1, input_parameter2, input_data_length, inputData, input_epilogue_data_length);
}
void iso14443_reset_command_apdu(command_apdu* thisResponseApdu) {
	command_apdu_reset(thisResponseApdu);
}
void iso14443_reset_response_apdu(response_apdu *thisResponseApdu) {
	response_apdu_reset(thisResponseApdu);
}
void iso14443_parse_response_apdu(response_apdu* thisResponseApdu, unsigned short* outputDataLength, unsigned char* output_data,unsigned char* outputSw1, unsigned char* outputSw2) {
	response_apdu_parse(thisResponseApdu, outputDataLength, output_data, outputSw1, outputSw2);
}
bool iso14443_is_ok_response_apdu(response_apdu* thisResponseApdu) {
	return response_apdu_is_ok(thisResponseApdu);
}
char* iso14443_get_description_of_response_apdu(response_apdu* thisResponseApdu, char* output_string) {
	return response_apdu_get_description_of_sw1_sw2(thisResponseApdu, output_string);
}
void iso14443_debug_apdu(command_apdu *commandApdu, response_apdu *responseApdu) {

	command_apdu_debug(commandApdu);
	response_apdu_debug(responseApdu);
}
unsigned char iso14443_detect_picc(unsigned char detect_mode, unsigned char *output_card_type, unsigned char *output_card_serial_number, unsigned char *card_logical_channel, unsigned char *output_card_response_information) {
	return picc_reader_detect_picc(detect_mode, output_card_type, output_card_serial_number, card_logical_channel, output_card_response_information);
}
unsigned char iso14443_transmit(command_apdu* commandApdu, response_apdu* responseApdu) {
	iso14443_reset_response_apdu(responseApdu);
	unsigned char result = picc_reader_transmit(commandApdu, responseApdu);
	iso14443_debug_apdu(commandApdu, responseApdu);
	return result;
}
unsigned char iso14443_open_picc_reader() {
	return picc_reader_open();
}
void iso14443_close_picc_reader() {
	picc_reader_close_picc_reader();
}


//============================================================================================================

