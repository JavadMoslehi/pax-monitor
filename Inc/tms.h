#ifndef _TMS_H__INCLUDED
#define _TMS_H__INCLUDED

#include <posapi.h>
#include <posapi_all.h>
#include "DateTime.h"
#include "../Inc/Common.h"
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
DateTime* const tms_changeNextDateTimeToSchedule(DateTime* const thisLocalDateTime, uint8_t* serialNumber, bool todayTmsRemoteDownloadStatus);
int32_t tms_download();
int tms_remoteDownload();
bool tms_isTheFirstTime();
DateTime* const tms_setOnlyTimeBasedOnSerialNumber(DateTime* const thisLocalDateTime, uint8_t* serialNumber);
void tms_ifItIsNeedItShouldBeSetDateTimeToConnectToTms();

int tms_connect(bool testStatus);

#endif
