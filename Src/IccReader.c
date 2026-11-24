#include "../Inc/IccReader.h"
//============================================================================================================
unsigned char iccReader_initialize(unsigned char slot, unsigned char *answerToReset) {
	return IccInit(slot, answerToReset);
}
void iccReader_close(unsigned char slot) {
	IccClose(slot);
}
void iccReader_setParameter(unsigned char slot, unsigned char autoresp) {
	IccAutoResp(slot, autoresp);
}
unsigned char iccReader_transmit(unsigned char slot, CommandApdu* commandApdu, ResponseApdu *responseApdu) {
	return IccIsoCommand(slot, commandApdu, responseApdu);
}
unsigned char iccReader_detectIcc(unsigned char slot) {
	return IccDetect(slot);
}
//============================================================================================================



