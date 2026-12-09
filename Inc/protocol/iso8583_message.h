#ifndef _ISO_8583_MESSAGE_H_
#define _ISO_8583_MESSAGE_H_
//==================================================================================================
#include <string.h>
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "hps/memory/hps_byte_buffer.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include <posapi.h>
#include "app/customer.h"


//==================================================================================================
enum eIso {
	isoBeg,///<start sentinel
    isoBalanceInquiry,
    isoSale,
    isoSalewID,
    isoBillPaymentInq,
    isoBillPayment,
	isoNormalCharge,
    isoVerify,
    isoReversal,
    isoReversalCharge,
	isoManagement,
	isoVerifyCharge,
	isoDirectCharge,
isoEnd///<end sentinel
};


int iso8583_message_pack_message(hps_byte_buffer_t* iso8583Message, Transaction* transaction);
int iso8583_message_unpack_message(const unsigned char* res, int len, Transaction* pti);
bool is_this_recieving_transaction_for_this_sending_transaction(void);

#endif

