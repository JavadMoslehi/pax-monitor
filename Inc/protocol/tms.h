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

} TmsResult;

bool tms_isItTimeToConnecToTmsForDownloading();
bool tms_isHourInDistanceOfGettingUpdateTms(const DateTime* const thisLocalDateTime);
DateTime* tms_changeNextDateTimeToSchedule(DateTime* const thisLocalDateTime, uint8_t* serialNumber, bool todayTmsRemoteDownloadStatus);
int32_t tms_download();
int tms_remoteDownload();
bool tms_isTheFirstTime();
DateTime* tms_setOnlyTimeBasedOnSerialNumber(DateTime* const thisLocalDateTime, uint8_t* serialNumber);
void tms_ifItIsNeedItShouldBeSetDateTimeToConnectToTms();

int tms_connect(bool testStatus);

#endif
