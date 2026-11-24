#include "../inc/tms.h"




//typedef enum {
//	COMMUNICATION_MODE_SERIAL = 0,
//	COMMUNICATION_MODE_MODEM = 1,
//	COMMUNICATION_MODE_LAN = 2,
//	COMMUNICATION_MODE_GPRS = 3,
//	COMMUNICATION_MODE_CDMA = 4,
//	COMMUNICATION_MODE_PPP = 5,
//	COMMUNICATION_MODE_WIFI = 6,
//} CommunicationMode;

bool tms_isHourInBetween7AmTo9Pm(const DateTime*const thisDateTime) {
	return(7 <= dateTime_getHours(thisDateTime) && dateTime_getHours(thisDateTime) <= 21);
}
bool tms_isHourInDistanceOfGettingUpdateTms(const DateTime* const thisLocalDateTime) {
	DateTime currentDateTime = { 0 };
	terminal_getDateTime(&currentDateTime);
	return (7 <= thisLocalDateTime->hour && thisLocalDateTime->hour < 21);
 
	//return (
	//	currentDateTime.day == thisLocalDateTime->day
	//	&&
	//	7 <= thisLocalDateTime->hour && thisLocalDateTime->hour < 21
	//	)
	//	;
}
bool tms_isItTimeToConnecToTmsForDownloading_1() {
	DateTime currentDateTime = { 0 };
	terminal_getDateTime(&currentDateTime);
	DateTime* localDateTimeToConnectToTms = terminalConfig_getLocalDateTimeToConnectToTms();
	//return (
	//	terminal_hasBusinessId()
	//	&&
	//	(dateTime_getDay(&currentDateTime) == dateTime_getDay(localDateTimeToConnectToTms))
	//	&&
	//	(dateTime_getHours(&currentDateTime) == dateTime_getHours(localDateTimeToConnectToTms)));
	return (
		terminal_hasBusinessId()
		&&
		(dateTime_getDay(&currentDateTime) == dateTime_getDay(localDateTimeToConnectToTms))
		&&
		(dateTime_getHours(&currentDateTime) == dateTime_getHours(localDateTimeToConnectToTms))
		&&
		(dateTime_getMinutes(&currentDateTime) == dateTime_getMinutes(localDateTimeToConnectToTms))
		);
}
void tms_changeHourTo7AmTo9Pm(DateTime* localDateTimeToConnectToTms) {	
	if (!localDateTimeToConnectToTms || tms_isHourInBetween7AmTo9Pm(localDateTimeToConnectToTms)) {
		localDateTimeToConnectToTms ? dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", localDateTimeToConnectToTms) : NULL;
		return;
	}
	dateTime_getHours(localDateTimeToConnectToTms) > 21 ? dateTime_setHours(localDateTimeToConnectToTms, dateTime_getHours(localDateTimeToConnectToTms) - 14) : NULL;
	dateTime_getHours(localDateTimeToConnectToTms) < 7 ? dateTime_setHours(localDateTimeToConnectToTms, dateTime_getHours(localDateTimeToConnectToTms) + 14) : NULL;
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", localDateTimeToConnectToTms);
}
bool tms_isItTimeToConnecToTmsForDownloading() {
	DateTime currentDateTime = { 0 };
	terminal_getDateTime(&currentDateTime);
	DateTime* localDateTimeToConnectToTms = terminalConfig_getLocalDateTimeToConnectToTms();

	return (
		terminal_hasBusinessId()
		&&
		(dateTime_getDay(&currentDateTime) == dateTime_getDay(localDateTimeToConnectToTms))
		&&
		(dateTime_getHours(&currentDateTime) == dateTime_getHours(localDateTimeToConnectToTms))
		&&
		(dateTime_getMinutes(&currentDateTime) == dateTime_getMinutes(localDateTimeToConnectToTms))
		);
	

}
DateTime* const tms_changeNextDateTimeToSchedule_1(DateTime* const thisLocalDateTime, uint8_t* serialNumber, bool todayTmsStatusRemoteDownload) {
	if (!thisLocalDateTime || !serialNumber || (strlen(serialNumber) == 0) || string_length(serialNumber) < 5 || !string_isDecimal(serialNumber + strlen(serialNumber) - 5)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "thisLocalDateTime: ", thisLocalDateTime);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t _5LastDigitsOfSerialNumber[5 + 1];
	strncpy(_5LastDigitsOfSerialNumber, serialNumber + strlen(serialNumber) - 5, 5);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hourString[1 + 1] = { 0 };
	strncpy(hourString, _5LastDigitsOfSerialNumber, sizeof(hourString) - 1);
	uint8_t hour = atoi(hourString);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t minuteString[2 + 1] = { 0 };
	strncpy(minuteString, _5LastDigitsOfSerialNumber + 1, sizeof(minuteString) - 1);
	uint8_t minute = atoi(minuteString);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t secondString[2 + 1] = { 0 };
	strncpy(secondString, _5LastDigitsOfSerialNumber + 1 + 2, sizeof(secondString) - 1);
	uint8_t second = atoi(secondString);
	//---------------------------------------------------------------------------------------------------------------------------------------	
	dateTime_setHours(thisLocalDateTime, (dateTime_getHours(thisLocalDateTime) + hour + (todayTmsStatusRemoteDownload ? 0 : 8)) % 23);
	dateTime_setMinutes(thisLocalDateTime, (dateTime_getMinutes(thisLocalDateTime) + minute) % 59);
	dateTime_setSecond(thisLocalDateTime, (dateTime_getSecond(thisLocalDateTime) + second) % 59);
	//---------------------------------------------------------------------------------------------------------------------------------------
	int i = 0;
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "Before while, thisLocalDateTime: ", thisLocalDateTime);
	while (!tms_isHourInDistanceOfGettingUpdateTms(thisLocalDateTime)) {
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "At while 1, thisLocalDateTime: ", thisLocalDateTime);
		dateTime_setHours(thisLocalDateTime, dateTime_getHours(thisLocalDateTime) + 1);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "At while 2, thisLocalDateTime: ", thisLocalDateTime);
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	todayTmsStatusRemoteDownload ? dateTime_setDay(thisLocalDateTime, dateTime_getDay(thisLocalDateTime) + 1) : NULL;
	//---------------------------------------------------------------------------------------------------------------------------------------
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "result thisLocalDateTime: ", thisLocalDateTime);
	//---------------------------------------------------------------------------------------------------------------------------------------
	return thisLocalDateTime;
}
bool tms_isTheFirstTime() {
	DateTime dateTime1 = *terminalConfig_getLocalDateTimeToConnectToTms();
	DateTime dateTime2;
	memset(&dateTime2, 0, sizeof(DateTime));
	return (memcmp(&dateTime1, &dateTime2, sizeof(DateTime)) == 0);
}
DateTime* const tms_setOnlyTimeBasedOnSerialNumber(DateTime* const thisLocalDateTime, uint8_t* serialNumber) {
	if (!thisLocalDateTime || string_isEmpty(serialNumber) || string_length(serialNumber) < 5 || !string_isDecimal(serialNumber + strlen(serialNumber) - 5)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t _5LastDigitsOfSerialNumber[5 + 1];
	strncpy(_5LastDigitsOfSerialNumber, serialNumber + strlen(serialNumber) - 5, 5);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hourString[1 + 1] = { 0 };
	strncpy(hourString, _5LastDigitsOfSerialNumber, sizeof(hourString) - 1);
	uint8_t hour = atoi(hourString);
	(0 <= hour && hour <= 7) ? hour += 12 : NULL;
	dateTime_setHours(thisLocalDateTime, hour);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t minuteString[2 + 1] = { 0 };
	strncpy(minuteString, _5LastDigitsOfSerialNumber + 1, sizeof(minuteString) - 1);
	uint8_t minute = atoi(minuteString);
	dateTime_setMinutes(thisLocalDateTime, minute);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t secondString[2 + 1] = { 0 };
	strncpy(secondString, _5LastDigitsOfSerialNumber + 1 + 2, sizeof(secondString) - 1);
	uint8_t second = atoi(secondString);
	dateTime_setSecond(thisLocalDateTime, second);
	//---------------------------------------------------------------------------------------------------------------------------------------
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "result thisLocalDateTime: ", thisLocalDateTime);
	//---------------------------------------------------------------------------------------------------------------------------------------
	return thisLocalDateTime;
}
void tms_ifItIsNeedItShouldBeSetDateTimeToConnectToTms_1() {
	//if (tms_isTheFirstTime()) {
	//	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "the first time to connect to tms", NULL);
	//	DateTime localDateTimeToConnectToTms = { 0 };
	//	terminal_getDateTime(&localDateTimeToConnectToTms);
	//	terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
	//	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "the first time to connect to tms, localDateTimeToConnectToTms: ", &localDateTimeToConnectToTms);
	//	terminalConfig_saveFile();
	//}

	if (tms_isTheFirstTime()) {
		DateTime localDateTimeToConnectToTms = { 0 };
		terminal_getDateTime(&localDateTimeToConnectToTms);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", &localDateTimeToConnectToTms);
		uint8_t serialNumber[32 + 1] = { 0 };
		ReadSN(serialNumber);
		tms_changeNextDateTimeToSchedule(&localDateTimeToConnectToTms, serialNumber, false);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", &localDateTimeToConnectToTms);
		terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
		terminalConfig_saveFile();
	}
}
void tms_ifItIsNeedItShouldBeSetDateTimeToConnectToTms() {
	//if (tms_isTheFirstTime()) {
	//	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "the first time to connect to tms", NULL);
	//	DateTime localDateTimeToConnectToTms = { 0 };
	//	terminal_getDateTime(&localDateTimeToConnectToTms);
	//	terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
	//	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "the first time to connect to tms, localDateTimeToConnectToTms: ", &localDateTimeToConnectToTms);
	//	terminalConfig_saveFile();
	//}

	if (tms_isTheFirstTime()) {
		DateTime localDateTimeToConnectToTms = { 0 };
		terminal_getDateTime(&localDateTimeToConnectToTms);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", &localDateTimeToConnectToTms);
		uint8_t serialNumber[32 + 1] = { 0 };
		ReadSN(serialNumber);
		tms_setOnlyTimeBasedOnSerialNumber(&localDateTimeToConnectToTms, serialNumber);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", &localDateTimeToConnectToTms);
		terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
		//terminalConfig_setTodayDownloadingStatus(true);
		//terminalConfig_setTryCount(3);
		terminalConfig_saveFile();
	}
}
DateTime* const tms_changeNextDateTimeToSchedule(DateTime* const thisLocalDateTime, uint8_t* serialNumber, bool todayTmsRemoteDownloadStatus) {
	if (!thisLocalDateTime || !serialNumber || (strlen(serialNumber) == 0) || string_length(serialNumber) < 5 || !string_isDecimal(serialNumber + strlen(serialNumber) - 5)) {
		return !thisLocalDateTime ? NULL : thisLocalDateTime;
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "thisLocalDateTime: ", thisLocalDateTime);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t _5LastDigitsOfSerialNumber[5 + 1];
	strncpy(_5LastDigitsOfSerialNumber, serialNumber + strlen(serialNumber) - 5, 5);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t hourString[1 + 1] = { 0 };
	strncpy(hourString, _5LastDigitsOfSerialNumber, sizeof(hourString) - 1);
	uint8_t hour = atoi(hourString);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t minuteString[2 + 1] = { 0 };
	strncpy(minuteString, _5LastDigitsOfSerialNumber + 1, sizeof(minuteString) - 1);
	uint8_t minute = atoi(minuteString);
	//---------------------------------------------------------------------------------------------------------------------------------------
	uint8_t secondString[2 + 1] = { 0 };
	strncpy(secondString, _5LastDigitsOfSerialNumber + 1 + 2, sizeof(secondString) - 1);
	uint8_t second = atoi(secondString);
	//---------------------------------------------------------------------------------------------------------------------------------------	
	dateTime_setHours(thisLocalDateTime, (dateTime_getHours(thisLocalDateTime) + hour + (todayTmsRemoteDownloadStatus ? 0 : 8)) % 23);
	dateTime_setMinutes(thisLocalDateTime, (dateTime_getMinutes(thisLocalDateTime) + minute) % 59);
	dateTime_setSecond(thisLocalDateTime, (dateTime_getSecond(thisLocalDateTime) + second) % 59);
	//---------------------------------------------------------------------------------------------------------------------------------------
	int i = 0;
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "Before while, thisLocalDateTime: ", thisLocalDateTime);
	while (!tms_isHourInDistanceOfGettingUpdateTms(thisLocalDateTime)) {
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "At while 1, thisLocalDateTime: ", thisLocalDateTime);
		dateTime_setHours(thisLocalDateTime, dateTime_getHours(thisLocalDateTime) + 1);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "At while 2, thisLocalDateTime: ", thisLocalDateTime);
	}
	//---------------------------------------------------------------------------------------------------------------------------------------
	todayTmsRemoteDownloadStatus ? dateTime_setDay(thisLocalDateTime, dateTime_getDay(thisLocalDateTime) + 1) : NULL;
	//---------------------------------------------------------------------------------------------------------------------------------------
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "result thisLocalDateTime: ", thisLocalDateTime);
	//---------------------------------------------------------------------------------------------------------------------------------------
	return thisLocalDateTime;
}
int32_t tms_download() {
	screen_clear();
	int32_t result;
	TmsCommunicationParameters tmsCommunicationParameters;
	if (0 != (result = tmsCommunicationParameters_setDefaultConfig(&tmsCommunicationParameters, tmsCommunicationParameters_getConnectionType()))) {
		debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
		return result;
	}
	result = RemoteLoadApp(&tmsCommunicationParameters); // start to download
	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "result of downloading: %d", result);
	tmsCommunicationParameters_freeDefaultConfigMemory(&tmsCommunicationParameters);
	return result;
}
int tms_remoteDownload() {
	screen_clear();
	uint8_t byConnectionType = tmsCommunicationParameters_getConnectionType();
	int32_t result;
	TmsCommunicationParameters sCommPara;
	memset(&sCommPara, 0, sizeof(TmsCommunicationParameters));
	if (0 != (result = tmsCommunicationParameters_setDefaultConfig(&sCommPara, byConnectionType))) {
		debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
		return result;
	}
	result = RemoteLoadApp(&sCommPara); // start to download
	debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
	tmsCommunicationParameters_freeDefaultConfigMemory(&sCommPara);
	return result;
}

int tms_connect(bool testStatus) {
	//--------------------------------------------------------------------------------------------------------------------
	if (!terminal_hasBusinessId()) {
		debug_sendToPort(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "terminal has no business id", NULL);
		testStatus ? ui_showTerminalHasNoConfig() : NULL;
		return -1;
	}
	//--------------------------------------------------------------------------------------------------------------------
	bool result;
	switch (testStatus)	{
	case true:
		result = terminal_connectToTmsAndDownloadingAndInstalling();
		break;
	case false:
		tms_ifItIsNeedItShouldBeSetDateTimeToConnectToTms();
		//--------------------------------------------------------------------------------------------------------------------
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", terminalConfig_getLocalDateTimeToConnectToTms());
		DateTime currentDateTime = { 0 };
		terminal_getDateTime(&currentDateTime);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &currentDateTime);
		//--------------------------------------------------------------------------------------------------------------------
		if (tms_isItTimeToConnecToTmsForDownloading(terminalConfig_getLocalDateTimeToConnectToTms())) {
			result = terminal_connectToTmsAndDownloadingAndInstalling();
			DateTime local = (*terminalConfig_getLocalDateTimeToConnectToTms());
			dateTime_setDay(&local, dateTime_getDay(&local) + 1);
			terminalConfig_setLocalDateTimeToConnectToTms(&local);
			terminalConfig_saveFile();
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TMS_CONNETING_TOMMOROW, IDS_TMS_HAS_BEEN_SET);
			dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "local: ", &local);
			dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", terminalConfig_getLocalDateTimeToConnectToTms());
		}
		break;
	}
	//--------------------------------------------------------------------------------------------------------------------
	return (result ? 0 : -1);
}
