#include "hal/card/hal_iso7816.h"
//============================================================================================================


//============================================================================================================
CommandApdu* iso7816_createCommandApduCase1(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2) {
	return commandApdu_createCase1(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2);
}
CommandApdu* iso7816_createCommandApduCase2(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputEpilogueDataLength) {
	return commandApdu_createCase2(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputEpilogueDataLength);
}
CommandApdu* iso7816_createCommandApduCase3(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData) {
	return commandApdu_createCase3(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputDataLength, inputData);
}
CommandApdu* iso7816_createCommandApduCase4(CommandApdu* commandApdu, unsigned char inputClass, unsigned char inputInstruction, unsigned char inputParameter1, unsigned char inputParameter2, unsigned short inputDataLength, unsigned char* inputData, unsigned short inputEpilogueDataLength) {
	return commandApdu_createCase4(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputDataLength, inputData, inputEpilogueDataLength);
}
void iso7816_resetCommandApdu(CommandApdu* thisResponseApdu) {
	commandApdu_reset(thisResponseApdu);
}
void iso7816_resetResponseApdu(ResponseApdu* thisResponseApdu) {
	responseApdu_reset(thisResponseApdu);
}
void iso7816_parseResponseApdu(ResponseApdu* inputResponseApdu, unsigned short* outputDataLength, unsigned char* outputData, unsigned char* outputSw1, unsigned char* outputSw2) {
	responseApdu_parse(inputResponseApdu, outputDataLength, outputData, outputSw1, outputSw2);
}
bool iso7816_isOkResponseApdu(ResponseApdu* thisResponseApdu) {
	return responseApdu_isOk(thisResponseApdu);
}
char* iso7816_getDescriptionOfResponseApdu(ResponseApdu* thisResponseApdu, char* outputString) {
	return responseApdu_getDescriptionOfSw1Sw2(thisResponseApdu, outputString);
}
void iso7816_debugApdu(CommandApdu *commandApdu, ResponseApdu * responseApdu) {
	commandApdu_debug(commandApdu);
	responseApdu_debug(responseApdu);
}
int iso7816_detectIcc(unsigned char slot) {
	return iccReader_detectIcc(slot);
}
unsigned char iso7816_transmitIcc(unsigned char slot, CommandApdu* commandApdu, ResponseApdu *responseApdu) {
	iso7816_resetResponseApdu(responseApdu);
	return iccReader_transmit(slot,commandApdu, responseApdu);
}

//============================================================================================================


