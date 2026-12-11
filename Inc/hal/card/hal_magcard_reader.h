#ifndef _MAGNETICCARDREADER_H_
#define _MAGNETICCARDREADER_H_

#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "app/protocol/messaging.h"
#include "app/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "hal/device/hal_keyboard.h"
#include <posapi.h>
#include "app/primitive_types.h"

bool magnetic_card_reader_is_swiped();
int magnetic_card_reader_open(void);
void magnetic_card_reader_close(void);
int magnetic_card_reader_read(char* outputTrack2);
int magnetic_card_reader_read_without_waitting(char* outputTrack2);
void magnetic_card_reader_reset();
/* The returned bank name is UTF-8 in the active app language. */
const char *card_get_issuer_bank_name_utf8(const char *bin);

#endif // _MAGNETICCARDREADER_H_
