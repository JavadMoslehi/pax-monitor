#ifndef _MONITOR_ECD_BRIDGE_H_
#define _MONITOR_ECD_BRIDGE_H_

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
#include "app/base/primitive_types.h"
#include "app/protocol/iso8583_message.h"

/* Two-step 0800 config process codes used with isoManagement */
#define ECD_MGMT_PROC_GET_INFO  990001
#define ECD_MGMT_PROC_GET_KEYS  990002

int  monitor_ecd_pack_message(hps_byte_buffer_t *msg, Transaction *tr);
int  monitor_ecd_unpack_message(const unsigned char *res, int len, Transaction *tr);
bool monitor_ecd_is_matching_response(void);
void monitor_ecd_3des_decrypt_hex32(const char *enc_hex32, const char *key_hex32, char out_plain_hex32[33]);

#endif /* _MONITOR_ECD_BRIDGE_H_ */
