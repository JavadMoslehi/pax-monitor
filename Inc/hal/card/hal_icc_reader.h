#ifndef _ICCREADER_H
#define _ICCREADER_H
//============================================================================================================
#include "hal/card/hal_command_apdu.h"
#include "hal/card/hal_response_apdu.h"
//============================================================================================================
unsigned char iccReader_initialize(unsigned char slot, unsigned char *answerToReset);
void iccReader_close(unsigned char slot);
void iccReader_setParameter(unsigned char slot, unsigned char autoresp);
unsigned char iccReader_transmit(unsigned char slot, CommandApdu *commandApdu, ResponseApdu *responseApdu);
unsigned char iccReader_detectIcc(unsigned char slot);
//============================================================================================================
#endif // !_ICCREADER_H


