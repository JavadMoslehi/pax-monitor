#ifndef _TMS_H__INCLUDED
#define _TMS_H__INCLUDED

#include <posapi.h>
#include <posapi_all.h>
#include "DateTime.h"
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
#include "../Inc/TmsCommunicationParameters.h"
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
