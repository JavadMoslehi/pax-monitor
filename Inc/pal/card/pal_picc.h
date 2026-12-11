#ifndef PAL_CARD_PAL_PICC_H
#define PAL_CARD_PAL_PICC_H

#include "pal/card/pal_apdu_command.h"
#include "pal/card/pal_apdu_response.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned char pal_picc_open(void);
unsigned char pal_picc_setup(unsigned char mode);
unsigned char pal_picc_detect(unsigned char mode, unsigned char *type, unsigned char *serial, unsigned char *channel, unsigned char *info);
unsigned char pal_picc_transmit(command_apdu *command, response_apdu *response);
unsigned char pal_picc_remove(unsigned char mode, unsigned char channel);
void pal_picc_close(void);

#ifdef __cplusplus
}
#endif

#endif
