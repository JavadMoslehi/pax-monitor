#ifndef _TMS_H__INCLUDED
#define _TMS_H__INCLUDED

#include <posapi.h>
#include <posapi_all.h>
#include "app/date_time.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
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
#include "protocol/tms_comm_params.h"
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

bool tms_is_it_time_to_connec_to_tms_for_downloading();
bool tms_is_hour_in_distance_of_getting_update_tms(const DateTime* const thisLocalDateTime);
DateTime* tms_change_next_date_time_to_schedule(DateTime* const thisLocalDateTime, uint8_t* serialNumber, bool today_tms_remote_download_status);
int32_t tms_download();
int tms_remote_download();
bool tms_is_the_first_time();
DateTime* tms_set_only_time_based_on_serial_number(DateTime* const thisLocalDateTime, uint8_t* serialNumber);
void tms_if_it_is_need_it_should_be_set_date_time_to_connect_to_tms();

int tms_connect(bool test_status);

#endif
