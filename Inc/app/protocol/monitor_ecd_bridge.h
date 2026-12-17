#include "service/payment_switch.h"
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
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
#include "app/base/primitive_types.h"
#include "app/protocol/iso8583_message.h"

/* Use "121" for the ROJEH switch profile. The existing ECD profile uses "129". */
#ifndef ECD_SWITCH_NII
#define ECD_SWITCH_NII "129"
#endif
HPS_STATIC_ASSERT(ecd_switch_nii_size, sizeof(ECD_SWITCH_NII) == 4u);

/* Two-step 0800 config process codes used with isoManagement */
#define ECD_MGMT_PROC_GET_INFO  990001
#define ECD_MGMT_PROC_GET_KEYS  990002

//#define ECD_DEFAULT_KEY "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C"

#define ECD_DEFAULT_MASTER_KEY "1C1C1C1C1C1C1C1C1010101010101010"
#define ECD_DEFAULT_INIT_MAC_KEY "1C1C1C1C1C1C1C1C1B1B1B1B1B1B1B1B"

int  monitor_ecd_pack_message(payment_exchange_t *exchange, hps_byte_buffer_t *msg, transaction_t *tr);
int  monitor_ecd_unpack_message(payment_exchange_t *exchange, const unsigned char *res, int len, transaction_t *tr);
bool monitor_ecd_is_matching_response(const payment_exchange_t *exchange);
/* Debug transport trace. A framed byte span includes the 2-byte length. */
void monitor_ecd_log_frame(const char *transport, bool receive, bool framed,
                           const uint8_t *frame, size_t length);
void monitor_ecd_3des_decrypt_hex32(const char *enc_hex32, const char *key_hex32, char out_plain_hex32[33]);

#endif /* _MONITOR_ECD_BRIDGE_H_ */
