#include "hal/card/hal_iso14443.h"
//============================================================================================================
#include "pal/pal_serial.h"


//============================================================================================================
CommandApdu* iso14443_createCommandApduCase1(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2) {
	return commandApdu_createCase1(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2);
}
CommandApdu* iso14443_createCommandApduCase2(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputEpilogueDataLength) {
	return commandApdu_createCase2(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputEpilogueDataLength);
}
CommandApdu* iso14443_createCommandApduCase3(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData) {
	return commandApdu_createCase3(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputDataLength, inputData);
}
CommandApdu* iso14443_createCommandApduCase4(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData, unsigned short inputEpilogueDataLength) {
	return commandApdu_createCase4(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputDataLength, inputData, inputEpilogueDataLength);
}
void iso14443_resetCommandApdu(CommandApdu* thisResponseApdu) {
	commandApdu_reset(thisResponseApdu);
}
void iso14443_resetResponseApdu(ResponseApdu *thisResponseApdu) {
	responseApdu_reset(thisResponseApdu);
}
void iso14443_parseResponseApdu(ResponseApdu* thisResponseApdu, unsigned short* outputDataLength, unsigned char* outputData,unsigned char* outputSw1, unsigned char* outputSw2) {
	responseApdu_parse(thisResponseApdu, outputDataLength, outputData, outputSw1, outputSw2);
}
bool iso14443_isOkResponseApdu(ResponseApdu* thisResponseApdu) {
	return responseApdu_isOk(thisResponseApdu);
}
char* iso14443_getDescriptionOfResponseApdu(ResponseApdu* thisResponseApdu, char* outputString) {
	return responseApdu_getDescriptionOfSw1Sw2(thisResponseApdu, outputString);
}
void iso14443_debugApdu(CommandApdu *commandApdu, ResponseApdu *responseApdu) {

	commandApdu_debug(commandApdu);
	responseApdu_debug(responseApdu);
}
unsigned char iso14443_detectPicc(unsigned char detectMode, unsigned char *outputCardType, unsigned char *outputCardSerialNumber, unsigned char *cardLogicalChannel, unsigned char *outputCardResponseInformation) {
	return piccReader_detectPicc(detectMode, outputCardType, outputCardSerialNumber, cardLogicalChannel, outputCardResponseInformation);
}
unsigned char iso14443_transmit(CommandApdu* commandApdu, ResponseApdu* responseApdu) {
	iso14443_resetResponseApdu(responseApdu);
	unsigned char result = piccReader_transmit(commandApdu, responseApdu);
	iso14443_debugApdu(commandApdu, responseApdu);
	return result;
}
unsigned char iso14443_openPiccReader() {
	return piccReader_open();
}
void iso14443_closePiccReader() {
	piccReader_closePiccReader();
}


//============================================================================================================

