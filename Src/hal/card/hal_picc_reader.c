#include "hal/card/hal_picc_reader.h"

unsigned char hasDevicePiccReader = 0;
//============================================================================================================

//============================================================================================================
unsigned char picc_reader_open() {
	return PiccOpen();
}
unsigned char picc_reader_setup_parameters(unsigned char mode, picc_reader_parameters *piccReaderParameters) {
	return PiccSetup(mode, piccReaderParameters);
}
unsigned char picc_reader_detect_picc(unsigned char detect_mode, unsigned char *output_card_type, unsigned char *output_card_serial_number, unsigned char *card_logical_channel, unsigned char *output_card_response_information) {
	return PiccDetect(detect_mode, output_card_type, output_card_serial_number, card_logical_channel, output_card_response_information);
}
unsigned char picc_reader_transmit(command_apdu* commandApdu, response_apdu *responseApdu) {
	//responseApdu_reset(responseApdu);//This line must be deleted and it is must be set to zero out of this function
	return PiccIsoCommand(PICC_CARD_LOGICAL_CHANNEL_00, commandApdu, responseApdu);
}
unsigned char picc_reader_send_stop_command_to_picc(unsigned char stop_mode, unsigned char card_logical_channel) {
	return PiccRemove(stop_mode, card_logical_channel);
}
void picc_reader_close_picc_reader() {
	PiccClose();
}

