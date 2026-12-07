#ifndef _ISO14443_H
#define _ISO14443_H
//============================================================================================================
#include "hal/card/hal_picc_reader.h"
//============================================================================================================
command_apdu* iso14443_create_command_apdu_case1(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2);
command_apdu* iso14443_create_command_apdu_case2(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_epilogue_data_length);
command_apdu* iso14443_create_command_apdu_case3(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData);
command_apdu* iso14443_create_command_apdu_case4(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData, unsigned short input_epilogue_data_length);
void iso14443_reset_command_apdu(command_apdu* thisResponseApdu);
void iso14443_reset_response_apdu(response_apdu* thisResponseApdu);
char* iso14443_get_description_of_response_apdu(response_apdu* thisResponseApdu, char* output_string);
void iso14443_parse_response_apdu(response_apdu* inputResponseApdu, unsigned short* outputDataLength, unsigned char* output_data, unsigned char* outputSw1, unsigned char* outputSw2);
bool iso14443_is_ok_response_apdu(response_apdu* thisResponseApdu);
void iso14443_debug_apdu(command_apdu* commandApdu, response_apdu* responseApdu);
unsigned char iso14443_detect_picc(unsigned char detect_mode, unsigned char *output_card_type, unsigned char *output_card_serial_number, unsigned char *card_logical_channel, unsigned char *output_card_response_information);
unsigned char iso14443_transmit(command_apdu* commandApdu, response_apdu *responseApdu);
unsigned char iso14443_open_picc_reader();
void iso14443_close_picc_reader();
//============================================================================================================
#endif // !_ISO14443_H
