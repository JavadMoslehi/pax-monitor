#ifndef _ISO_8583_MESSAGE_H_
#define _ISO_8583_MESSAGE_H_

#include "hps/enum/traits.h"
//==================================================================================================
#include "app/base/primitive_types.h"
#include "hps/string/cstr.h"
#include "hps/memory/hps_byte_buffer.h"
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
#include "app/customer/customer.h"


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

#define E_ISO_ITEMS(item_) \
    item_(isoBeg, "isoBeg") \
    item_(isoBalanceInquiry, "isoBalanceInquiry") \
    item_(isoSale, "isoSale") \
    item_(isoSalewID, "isoSalewID") \
    item_(isoBillPaymentInq, "isoBillPaymentInq") \
    item_(isoBillPayment, "isoBillPayment") \
    item_(isoNormalCharge, "isoNormalCharge") \
    item_(isoVerify, "isoVerify") \
    item_(isoReversal, "isoReversal") \
    item_(isoReversalCharge, "isoReversalCharge") \
    item_(isoManagement, "isoManagement") \
    item_(isoVerifyCharge, "isoVerifyCharge") \
    item_(isoDirectCharge, "isoDirectCharge") \
    item_(isoEnd, "isoEnd")

#ifdef __cplusplus
extern "C" {
#endif
HPS_ENUM_DECLARE(enum eIso, e_iso, E_ISO_ITEMS);
#ifdef __cplusplus
}
#endif



int iso8583_message_pack_message(hps_byte_buffer_t* iso8583Message, Transaction* transaction);
int iso8583_message_unpack_message(const unsigned char* res, int len, Transaction* pti);
bool is_this_recieving_transaction_for_this_sending_transaction(void);

#endif

