#ifndef _ISO14443_H
#define _ISO14443_H
//============================================================================================================
#include "hal/card/hal_picc_reader.h"
//============================================================================================================
CommandApdu* iso14443_createCommandApduCase1(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2);
CommandApdu* iso14443_createCommandApduCase2(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputEpilogueDataLength);
CommandApdu* iso14443_createCommandApduCase3(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData);
CommandApdu* iso14443_createCommandApduCase4(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData, unsigned short inputEpilogueDataLength);
void iso14443_resetCommandApdu(CommandApdu* thisResponseApdu);
void iso14443_resetResponseApdu(ResponseApdu* thisResponseApdu);
char* iso14443_getDescriptionOfResponseApdu(ResponseApdu* thisResponseApdu, char* outputString);
void iso14443_parseResponseApdu(ResponseApdu* inputResponseApdu, unsigned short* outputDataLength, unsigned char* outputData, unsigned char* outputSw1, unsigned char* outputSw2);
bool iso14443_isOkResponseApdu(ResponseApdu* thisResponseApdu);
void iso14443_debugApdu(CommandApdu* commandApdu, ResponseApdu* responseApdu);
unsigned char iso14443_detectPicc(unsigned char detectMode, unsigned char *outputCardType, unsigned char *outputCardSerialNumber, unsigned char *cardLogicalChannel, unsigned char *outputCardResponseInformation);
unsigned char iso14443_transmit(CommandApdu* commandApdu, ResponseApdu *responseApdu);
unsigned char iso14443_openPiccReader();
void iso14443_closePiccReader();
//============================================================================================================
#endif // !_ISO14443_H
