#ifndef _MONITOR_ECD_BRIDGE_H_
#define _MONITOR_ECD_BRIDGE_H_

#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/pax/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/pax/sdk/FileManagement.h"
#include "hps/hps_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/pax/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/pax/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "app/primitive_types.h"
#include "protocol/iso8583_message.h"

/* Two-step 0800 config process codes used with isoManagement */
#define ECD_MGMT_PROC_GET_INFO  990001
#define ECD_MGMT_PROC_GET_KEYS  990002

int  monitor_ecd_packMessage(Iso8583Message *msg, Transaction *tr);
int  monitor_ecd_unpackMessage(const unsigned char *res, int len, Transaction *tr);
bool monitor_ecd_isMatchingResponse(void);
void monitor_ecd_3des_decrypt_hex32(const char *enc_hex32, const char *key_hex32, char out_plain_hex32[33]);

#endif /* _MONITOR_ECD_BRIDGE_H_ */
