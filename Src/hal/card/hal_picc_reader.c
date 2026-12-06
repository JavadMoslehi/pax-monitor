#include "hal/card/hal_picc_reader.h"

unsigned char hasDevicePiccReader = 0;
//============================================================================================================

//============================================================================================================
unsigned char piccReader_open() {
	return PiccOpen();
}
unsigned char piccReader_setupParameters(unsigned char mode, PiccReaderParameters *piccReaderParameters) {
	return PiccSetup(mode, piccReaderParameters);
}
unsigned char piccReader_detectPicc(unsigned char detectMode, unsigned char *outputCardType, unsigned char *outputCardSerialNumber, unsigned char *cardLogicalChannel, unsigned char *outputCardResponseInformation) {
	return PiccDetect(detectMode, outputCardType, outputCardSerialNumber, cardLogicalChannel, outputCardResponseInformation);
}
unsigned char piccReader_transmit(CommandApdu* commandApdu, ResponseApdu *responseApdu) {
	//responseApdu_reset(responseApdu);//This line must be deleted and it is must be set to zero out of this function
	return PiccIsoCommand(PICC_CARD_LOGICAL_CHANNEL_00, commandApdu, responseApdu);
}
unsigned char piccReader_sendStopCommandToPicc(unsigned char stopMode, unsigned char cardLogicalChannel) {
	return PiccRemove(stopMode, cardLogicalChannel);
}
void piccReader_closePiccReader() {
	PiccClose();
}

