#ifndef _SMART_H
#define _SMART_H

#include "hal/card/hal_command_apdu.h"
#include "hal/card/hal_response_apdu.h"
// ICC Send command 
#define ICC_COMMAND_RET_OK 0u
#define ICC_COMMAND_ERR										-1
#define ICC_COMMAND_REQ_ERR								    -2
#define ICC_COMMAND_RES_ERR								    -3
#define ICC_COMMAND_CARD_REMOVAL							-4
#define ICC_COMMAND_CARD_MUTE								-5
#define ICC_COMMAND_CARD_PB									-6

// ICC status in the reader

#define ET_SMC_STATUS_ICC_START								0x00
#define ET_SMC_STATUS_ICC_UNKNOWN							ET_SMC_STATUS_ICC_START + 0x00 // For 2 - 5 SAM slots (because "IccDetect" function reset slot).
#define ET_SMC_STATUS_ICC_PRESENT							ET_SMC_STATUS_ICC_START + 0x01 // ICC present in reader
#define ET_SMC_STATUS_ICC_ABSENT							ET_SMC_STATUS_ICC_START + 0x02 // ICC not present in reader

// ICC power on  error codes

#define ET_SMC_ERROR_START				0
#define ET_SMC_SUCCESSFUL				ET_SMC_ERROR_START + 0x00

#define CR2_PPK_OK			0
#define CR2_PPK_FAIL		-1
#define CR2_GET_PINBLK_OK				CR2_PPK_OK+1

#define CR2_GET_PINBLK_FAIL				CR2_PPK_OK-1
#include "hal/card/icc_command.h"

int smrt_wait_for_smart_card_insertion(void);
unsigned char smrt_init_smart_card(unsigned char i_by_slot, unsigned char* o_pbyATRLen, unsigned char* o_pbyATR);
int smrt_icc_detect();
int smrt_icc_command(command_apdu *request, response_apdu *response);
int smrt_send_command(icc_command *io_commands);
unsigned short smrt_get_smart_card_status();
void smrt_wait_for_smart_card_removal(void);
int smrt_getd_pin_blk(void);
int smrt_cmnd_pin_blk(unsigned char* o_byaPinblk);
#endif


