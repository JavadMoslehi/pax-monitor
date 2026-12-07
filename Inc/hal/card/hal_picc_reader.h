#ifndef _PICCREADER_H
#define _PICCREADER_H

extern unsigned char hasDevicePiccReader;
//=========================================================================================
#include "hal/card/hal_command_apdu.h"
#include "hal/card/hal_response_apdu.h"
//==================================================================================================
typedef PICC_PARA picc_reader_parameters;
picc_reader_parameters* piccReaderParameters;
//==================================================================================================
typedef enum {
	PICC_RESPONSE_SUCCESSFULLY_DETECTED = 0x00,
	PICC_RESPONSE_PARAMETER_ERROR = 0x01,
	PICC_RESPONSE_CLOSE_MODULE = 0x02,
	PICC_RESPONSE_THERE_IS_NO_CARD = 0x03,
	PICC_RESPONSE_THERE_IS_TOO_MUCH_CARD = 0x04,
	PICC_RESPONSE_PROTOCOL_ERROR = 0x06,
	PICC_RESPONSE_CARD_IS_NOT_ACTIVE = 0x13,
	PICC_RESPONSE_THERE_IS_MULTI_CARD_CONFLICT = 0x14,
	PICC_RESPONSE_NO_RESPONSE_TIMEOUT = 0x15,
	PICC_RESPONSE_PROTOCOL_ERROR_0x16 = 0x16,
	PICC_RESPONSE_COMMUNICATION_TRANSMITION_ERROR = 0x17,
	PICC_RESPONSE_M1_CARD_AUTHENTICATION_FAILURE = 0x18,
	PICC_RESPONSE_SECTOR_IS_NOT_CERTIFIED = 0x19,
	PICC_RESPONSE_THE_DATA_FORMAT_OF_VALUE_BLOCK_IS_INCORRECT = 0x1A,
	PICC_RESPONSE_CARD_STILL_IN_SENSING_AREA = 0x1B,
	PICC_RESPONSE_CARD_STATUS_ERROR = 0x1C,
	PICC_RESPONSE_INTERFACE_CHIP_DOES_NOT_EXIST_OR_ANORMAL = 0xff,
} response_of_picc;
#define PICC_READER_RETURN_SUCCESS										0x00
#define PICC_READER_RETURN_PARAMETER_ERROR								0x01
#define PICC_READER_RETURN_MODULE_CLOSE									0x02
#define PICC_READER_RETURN_THERE_IS_NO_CARD_IN_SENSING_AREA				0x03
#define PICC_READER_RETURN_THERE_IS_TOO_MUCH_CARD_IN_SENSING_AREA		0x04
#define PICC_READER_RETURN_PROTOCOL_ERROR_0x06							0x06
#define PICC_READER_RETURN_CARD_IS_NOT_ACTIVE							0x13
#define PICC_READER_RETURN_THERE_IS_MULTI_CARD_CONFLICT					0x14
#define PICC_READER_RETURN_NO_RESPONSE_TIMEOUT							0x15
#define PICC_READER_RETURN_PROTOCOL_ERROR_0x16							0x16
#define PICC_READER_RETURN_COMMUNICATION_TRANSMITION_ERROR				0x17
#define PICC_READER_RETURN_M1_CARD_AUTHENTICATION_FAILURE				0x18
#define PICC_READER_RETURN_SECTOR_IS_NOT_CERTIFIED						0x19
#define PICC_READER_RETURN_THE_DATA_FORMAT_OF_VALUE_BLOCK_IS_INCORRECT	0x1A
#define PICC_READER_RETURN_CARD_STILL_IN_SENSING_AREA					0x1B
#define PICC_READER_RETURN_CARD_STATUS_ERROR							0x1C
//--------------------------------------------------------------------------------------------------
#define PICC_DETECT_MODE_1_CARD				'\0'
#define PICC_DETECT_MODE_1_CARD_TYPE_a		'a'
#define PICC_DETECT_MODE_1_CARD_TYPE_A		'A'
#define PICC_DETECT_MODE_1_CARD_TYPE_b		'b'
#define PICC_DETECT_MODE_1_CARD_TYPE_B		'B'
#define PICC_DETECT_MODE_1_CARD_TYPE_m		'm'
#define PICC_DETECT_MODE_1_CARD_TYPE_M		'M'
//--------------------------------------------------------------------------------------------------
#define PICC_FOUND_CARD_TYPE_A				'A'
#define PICC_FOUND_CARD_TYPE_B				'B'
#define PICC_FOUND_CARD_TYPE_M1				'M'
//--------------------------------------------------------------------------------------------------
#define PICC_CARD_LOGICAL_CHANNEL_00		0	
#define PICC_CARD_LOGICAL_CHANNEL_01		1	
#define PICC_CARD_LOGICAL_CHANNEL_02		2	
#define PICC_CARD_LOGICAL_CHANNEL_03		3	
#define PICC_CARD_LOGICAL_CHANNEL_04		4	
#define PICC_CARD_LOGICAL_CHANNEL_05		5	
#define PICC_CARD_LOGICAL_CHANNEL_06		6	
#define PICC_CARD_LOGICAL_CHANNEL_07		7	
#define PICC_CARD_LOGICAL_CHANNEL_08		8	
#define PICC_CARD_LOGICAL_CHANNEL_09		9	
#define PICC_CARD_LOGICAL_CHANNEL_10		10
#define PICC_CARD_LOGICAL_CHANNEL_11		11
#define PICC_CARD_LOGICAL_CHANNEL_12		12
#define PICC_CARD_LOGICAL_CHANNEL_13		13
#define PICC_CARD_LOGICAL_CHANNEL_14		14
//--------------------------------------------------------------------------------------------------
#define PICC_STOP_MODE_h					'h'
#define PICC_STOP_MODE_H					'H'
#define PICC_STOP_MODE_r					'r'
#define PICC_STOP_MODE_R					'R'
#define PICC_STOP_MODE_e					'e'
#define PICC_STOP_MODE_E					'E'
//--------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------
unsigned char picc_reader_open();
unsigned char picc_reader_setup_parameters(unsigned char mode, picc_reader_parameters *piccReaderParameters);
unsigned char picc_reader_detect_picc(unsigned char detect_mode, unsigned char *output_card_type, unsigned char *output_card_serial_number, unsigned char *card_logical_channel, unsigned char *output_card_response_information);
unsigned char picc_reader_transmit(command_apdu* commandApdu, response_apdu *responseApdu);
unsigned char picc_reader_send_stop_command_to_picc(unsigned char stop_mode, unsigned char card_logical_channel);
void picc_reader_close_picc_reader();
//==================================================================================================




#endif // _PICCREADER_H


