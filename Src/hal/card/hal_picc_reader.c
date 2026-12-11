#include "hal/card/hal_picc_reader.h"
#include "pal/card/pal_picc.h"

unsigned char hasDevicePiccReader = 0;

unsigned char picc_reader_open(void)
{
    return pal_picc_open();
}

unsigned char picc_reader_setup_parameters(unsigned char mode)
{
    return pal_picc_setup(mode);
}

unsigned char picc_reader_detect_picc(unsigned char mode, unsigned char *type, unsigned char *serial, unsigned char *channel, unsigned char *info)
{
    return pal_picc_detect(mode, type, serial, channel, info);
}

unsigned char picc_reader_transmit(command_apdu *command, response_apdu *response)
{
    return pal_picc_transmit(command, response);
}

unsigned char picc_reader_send_stop_command_to_picc(unsigned char mode, unsigned char channel)
{
    return pal_picc_remove(mode, channel);
}

void picc_reader_close_picc_reader(void)
{
    pal_picc_close();
}
