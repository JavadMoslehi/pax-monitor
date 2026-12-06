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
CommandApdu* iso7816_createCommandApduCase1(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2);
CommandApdu* iso7816_createCommandApduCase2(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputEpilogueDataLength);
CommandApdu* iso7816_createCommandApduCase3(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData);
CommandApdu* iso7816_createCommandApduCase4(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData, unsigned short inputEpilogueDataLength);
void iso7816_resetCommandApdu(CommandApdu* thisResponseApdu);
void iso7816_resetResponseApdu(ResponseApdu* thisResponseApdu);
char* iso7816_getDescriptionOfResponseApdu(ResponseApdu* thisResponseApdu, char* outputString);
void iso7816_parseResponseApdu(ResponseApdu* inputResponseApdu, unsigned short* outputDataLength, unsigned char* outputData, unsigned char* outputSw1, unsigned char* outputSw2);
bool iso7816_isOkResponseApdu(ResponseApdu* thisResponseApdu);
void iso7816_debugApdu(CommandApdu *commandApdu, ResponseApdu * responseApdu);
//============================================================================================================
#endif // _ISO7816_H



