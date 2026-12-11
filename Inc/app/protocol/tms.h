#ifndef _TMS_H__INCLUDED
#define _TMS_H__INCLUDED

#include "hps/enum/traits.h"

#include "app/time/date_time.h"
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
#include "app/protocol/tms_comm_params.h"
typedef enum {
	TMS_RESULT_DOWNLOAD_SUCCESS = 0,
	TMS_RESULT_TERMINAL_NOT_EXIT = 1,
	TMS_RESULT_COMMUNICATION_TIMEOUT = 5,
	TMS_RESULT_AUTHENTICATION_FAILED = 1018,
	TMS_RESULT_VERIFICATION_ERROR = 16,
	TMS_RESULT_THE_SIZE_OF_DOWNLOAD_IS_TOO_LARGE = 29,
	TMS_RESULT_APPLICATION_DOES_NOT_EXIST = 30,
	TMS_RESULT_NO_CARRIER = 1001,
	TMS_RESULT_MODEM_NO_RESPONSE_SIGNAL = 1002,
	TMS_RESULT_DISCONNECTED = 1003,
	TMS_RESULT_LINE_BUSY = 1004,
	TMS_RESULT_DIAL_FAILED = 1005,
	TMS_RESULT_USER_CANCELED = 1006,
	TMS_RESULT_SEND_ERROR = 1007,
	TMS_RESULT_NO_RESPONSE_DATA = 1008,
	TMS_RESULT_COMMUNICATION_FAILED = 1010,
	TMS_RESULT_NO_DOWNLOAD_TASK= 1012,
	TMS_RESULT_OPEN_FILE_ERROR= 1013,
	TMS_RESULT_READ_FILE_ERROR= 1014,
	TMS_RESULT_WRITE_FILE_ERROR= 1015,
	TMS_RESULT_CLOSE_FILE_ERROR= 1016,
	TMS_RESULT_AUTHORIZATION_FAILED= 1018,
	TMS_RESULT_THE_SPECIFIC_KEY_IS_NOT_EXIT= 1022,

} tms_result;

#define TMS_RESULT_ITEMS(item_) \
    item_(TMS_RESULT_DOWNLOAD_SUCCESS, "TMS_RESULT_DOWNLOAD_SUCCESS") \
    item_(TMS_RESULT_TERMINAL_NOT_EXIT, "TMS_RESULT_TERMINAL_NOT_EXIT") \
    item_(TMS_RESULT_COMMUNICATION_TIMEOUT, "TMS_RESULT_COMMUNICATION_TIMEOUT") \
    item_(TMS_RESULT_AUTHENTICATION_FAILED, "TMS_RESULT_AUTHENTICATION_FAILED") \
    item_(TMS_RESULT_VERIFICATION_ERROR, "TMS_RESULT_VERIFICATION_ERROR") \
    item_(TMS_RESULT_THE_SIZE_OF_DOWNLOAD_IS_TOO_LARGE, "TMS_RESULT_THE_SIZE_OF_DOWNLOAD_IS_TOO_LARGE") \
    item_(TMS_RESULT_APPLICATION_DOES_NOT_EXIST, "TMS_RESULT_APPLICATION_DOES_NOT_EXIST") \
    item_(TMS_RESULT_NO_CARRIER, "TMS_RESULT_NO_CARRIER") \
    item_(TMS_RESULT_MODEM_NO_RESPONSE_SIGNAL, "TMS_RESULT_MODEM_NO_RESPONSE_SIGNAL") \
    item_(TMS_RESULT_DISCONNECTED, "TMS_RESULT_DISCONNECTED") \
    item_(TMS_RESULT_LINE_BUSY, "TMS_RESULT_LINE_BUSY") \
    item_(TMS_RESULT_DIAL_FAILED, "TMS_RESULT_DIAL_FAILED") \
    item_(TMS_RESULT_USER_CANCELED, "TMS_RESULT_USER_CANCELED") \
    item_(TMS_RESULT_SEND_ERROR, "TMS_RESULT_SEND_ERROR") \
    item_(TMS_RESULT_NO_RESPONSE_DATA, "TMS_RESULT_NO_RESPONSE_DATA") \
    item_(TMS_RESULT_COMMUNICATION_FAILED, "TMS_RESULT_COMMUNICATION_FAILED") \
    item_(TMS_RESULT_NO_DOWNLOAD_TASK, "TMS_RESULT_NO_DOWNLOAD_TASK") \
    item_(TMS_RESULT_OPEN_FILE_ERROR, "TMS_RESULT_OPEN_FILE_ERROR") \
    item_(TMS_RESULT_READ_FILE_ERROR, "TMS_RESULT_READ_FILE_ERROR") \
    item_(TMS_RESULT_WRITE_FILE_ERROR, "TMS_RESULT_WRITE_FILE_ERROR") \
    item_(TMS_RESULT_CLOSE_FILE_ERROR, "TMS_RESULT_CLOSE_FILE_ERROR") \
    item_(TMS_RESULT_AUTHORIZATION_FAILED, "TMS_RESULT_AUTHORIZATION_FAILED") \
    item_(TMS_RESULT_THE_SPECIFIC_KEY_IS_NOT_EXIT, "TMS_RESULT_THE_SPECIFIC_KEY_IS_NOT_EXIT")

#ifdef __cplusplus
extern "C" {
#endif
HPS_ENUM_DECLARE(tms_result, tms_result, TMS_RESULT_ITEMS);
#ifdef __cplusplus
}
#endif


bool tms_is_it_time_to_connec_to_tms_for_downloading();
bool tms_is_hour_in_distance_of_getting_update_tms(const hps_datetime_t* const thisLocalDateTime);
hps_datetime_t* tms_change_next_date_time_to_schedule(hps_datetime_t* const thisLocalDateTime, uint8_t* serialNumber, bool today_tms_remote_download_status);
int32_t tms_download();
int tms_remote_download();
bool tms_is_the_first_time();
hps_datetime_t* tms_set_only_time_based_on_serial_number(hps_datetime_t* const thisLocalDateTime, uint8_t* serialNumber);
void tms_if_it_is_need_it_should_be_set_date_time_to_connect_to_tms();

int tms_connect(bool test_status);

#endif
