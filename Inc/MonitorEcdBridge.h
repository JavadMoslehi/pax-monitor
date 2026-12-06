#ifndef _MONITOR_ECD_BRIDGE_H_
#define _MONITOR_ECD_BRIDGE_H_

#include "PrimitiveTypes.h"
#include "hps/string/cstr.h"
#include "DateTime.h"
#include "Timer.h"
#include "Battery.h"
#include "RgbColor.h"
#include "merchant/business_id.h"
#include "TransactionTypes.h"
#include "MenuTypes.h"
#include "Keyboard.h"
#include "Display.h"
#include "MagneticCardReader.h"
#include "Printer.h"
#include "Smart.h"
#include "PiccReader.h"
#include "Shift.h"
#include "FileManagement.h"
#include "Bitmap.h"
#include "Menu.h"
#include "Customer.h"
#include "UI.h"
#include "Messaging.h"
#include "Transaction.h"
#include "Reciept.h"
#include "Terminal.h"
#include "hal/hal_net.h"
#include "DES.h"
#include "Iso8583Message.h"
#include "TerminalConfig.h"
#include "BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "Language.h"
#include "HardwareSpecification.h"
#include "Version.h"
#include "PrimitiveTypes.h"
#include "Iso8583Message.h"

/* Two-step 0800 config process codes used with isoManagement */
#define ECD_MGMT_PROC_GET_INFO  990001
#define ECD_MGMT_PROC_GET_KEYS  990002

int  monitor_ecd_packMessage(Iso8583Message *msg, Transaction *tr);
int  monitor_ecd_unpackMessage(const unsigned char *res, int len, Transaction *tr);
bool monitor_ecd_isMatchingResponse(void);
void monitor_ecd_3des_decrypt_hex32(const char *enc_hex32, const char *key_hex32, char out_plain_hex32[33]);

#endif /* _MONITOR_ECD_BRIDGE_H_ */
