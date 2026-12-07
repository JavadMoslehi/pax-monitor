#ifndef _ISO7816_H
#define _ISO7816_H
//====================================================================================================================
#include "hal/card/hal_icc_reader.h"
//====================================================================================================================
#define	ISO_7816_COMMAND_APDU_CLASS												0x00
#define	ISO_7816_COMMAND_APDU_INSTRUCTION_SELECT_FILE							0xA4
#define	ISO_7816_COMMAND_APDU_INSTRUCTION_READ_RECORD							0xB2
#define	ISO_7816_COMMAND_APDU_INSTRUCTION_GET_PROCESSING_OPTIONS				0xA8
#define	ISO_7816_COMMAND_APDU_INSTRUCTION_GENERATE_APPLICATION_CRYPTOGRAM		0xAE
//====================================================================================================================
command_apdu* iso7816_create_command_apdu_case1(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2);
command_apdu* iso7816_create_command_apdu_case2(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_epilogue_data_length);
command_apdu* iso7816_create_command_apdu_case3(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData);
command_apdu* iso7816_create_command_apdu_case4(command_apdu* commandApdu, unsigned char input_class, unsigned char input_instruction, unsigned char input_parameter1, unsigned char input_parameter2, unsigned short input_data_length, unsigned char* inputData, unsigned short input_epilogue_data_length);
void iso7816_reset_command_apdu(command_apdu* thisResponseApdu);
void iso7816_reset_response_apdu(response_apdu* thisResponseApdu);
char* iso7816_get_description_of_response_apdu(response_apdu* thisResponseApdu, char* output_string);
void iso7816_parse_response_apdu(response_apdu* inputResponseApdu, unsigned short* outputDataLength, unsigned char* output_data, unsigned char* outputSw1, unsigned char* outputSw2);
bool iso7816_is_ok_response_apdu(response_apdu* thisResponseApdu);
void iso7816_debug_apdu(command_apdu *commandApdu, response_apdu * responseApdu);
//============================================================================================================
#endif // _ISO7816_H



