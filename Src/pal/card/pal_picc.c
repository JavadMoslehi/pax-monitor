#include <posapi.h>
#include "pal/card/pal_picc.h"
#include "hps/memory/hps_memory.h"

unsigned char pal_picc_open(void) {
	return PiccOpen();
}
unsigned char pal_picc_setup(unsigned char mode) {
	PICC_PARA params;
	hps_zero_obj(params);
	return PiccSetup(mode, &params);
}
unsigned char pal_picc_detect(unsigned char detect_mode, unsigned char *output_card_type, unsigned char *output_card_serial_number, unsigned char *card_logical_channel, unsigned char *output_card_response_information) {
	return PiccDetect(detect_mode, output_card_type, output_card_serial_number, card_logical_channel, output_card_response_information);
}
unsigned char pal_picc_transmit(command_apdu *command, response_apdu *response)
{
    APDU_SEND input;
    APDU_RESP output;
    unsigned char status;

    if (!command || !response || command->Lc > sizeof(input.DataIn)) {
        return 1u;
    }
    hps_zero_obj(input);
    hps_zero_obj(output);
    hps_memcpy(input.Command, command->Command, sizeof(input.Command));
    input.Lc = command->Lc;
    input.Le = command->Le;
    hps_memcpy(input.DataIn, command->DataIn, input.Lc);
    status = PiccIsoCommand(0, &input, &output);
    if (status != 0u) return status;
    if (output.LenOut > sizeof(response->DataOut)) return 1u;
    response->LenOut = output.LenOut;
    response->SWA = output.SWA;
    response->SWB = output.SWB;
    hps_memcpy(response->DataOut, output.DataOut, output.LenOut);
    return status;
}

unsigned char pal_picc_remove(unsigned char stop_mode, unsigned char card_logical_channel) {
	return PiccRemove(stop_mode, card_logical_channel);
}
void pal_picc_close(void) {
	PiccClose();
}

