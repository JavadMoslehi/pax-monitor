#ifndef _ICCREADER_H
#define _ICCREADER_H
//============================================================================================================
#include "hal/card/hal_command_apdu.h"
#include "hal/card/hal_response_apdu.h"
//============================================================================================================
unsigned char icc_reader_initialize(unsigned char slot, unsigned char *answer_to_reset);
void icc_reader_close(unsigned char slot);
void icc_reader_set_parameter(unsigned char slot, unsigned char autoresp);
unsigned char icc_reader_transmit(unsigned char slot, command_apdu *commandApdu, response_apdu *responseApdu);
unsigned char icc_reader_detect_icc(unsigned char slot);
//============================================================================================================
#endif // !_ICCREADER_H


