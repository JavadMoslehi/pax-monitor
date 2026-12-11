#ifndef _SMART_H
#define _SMART_H

#include "hal/card/hal_command_apdu.h"
#include "hal/card/hal_response_apdu.h"
#include "app/base/primitive_types.h"
#include "hal/device/hal_timer.h"

#define SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE                      0
#define SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE                          2
#define SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE                        0
#define SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE                            1
#define SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS   0
#define SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS       1

#include "hal/card/pinpad_setting.h"

#include "app/base/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "hal/ui/hal_display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "hal/storage/hal_storage.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "app/ui/app_ui.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"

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


