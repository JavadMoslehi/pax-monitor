#include "../Inc/EventManagement.h"
//=============================================================================================================================================

#include "../Inc/Common.h"

#include "../Inc/FontManagement.h"
#include "../Inc/net.h"
#include "../Inc/Wifi.h"
#include "../Inc/Utility.h"
#include <arabic_farsi_api.h>
#include "../Inc/wl.h"
#include "../Inc/ECR.h"
#include "../Inc/Smart.h"
#include "../Inc/Terminal.h"
//=================================================================================================================================

//=================================================================================================================================
int i_ImageIndex = 0;
//===============================================================================================================================
void displayStringOnLcd(char* inputString, int xCoordinate, int yCoordinate) {
	ScrGotoxy(xCoordinate, yCoordinate);
	Lcdprintf(inputString);
}
void displayToUserThisVersionIsDebug() {
#ifndef RELEASE
	LOG_INIT();
	LOG_DBG(LOG_MOD_APP, "Com USB has been opened,");
	screen_clear();
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW_GREEN));
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_color_setBackGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_CYAN));
	//-----------------------------------------------------------------------------------------------------------------------------
	ScrFontSet(ASCII);
	//-----------------------------------------------------------------------------------------------------------------------------
	displayStringOnLcd("Debug Version is", 0, 0);
	displayStringOnLcd("active on com port", 0, 2);
	displayStringOnLcd("Press Enter key", 0, 4);
	displayStringOnLcd("to continue", 0, 6);
	while (true) {
		if (keyboard_getKey() == KEYENTER) {
			screen_clear();

			break;
		}
	}
#endif
}
//=================================================================================================================================
bool bIsMenuSecond;

void eventManagement_manageAllEvents() {
	int gifNo = 0;
	DateTime local = { 0 };
	char serialNumber[50 + 1] = { 0 };
	ReadSN(serialNumber);
	//=========================================================================================================
	displayToUserThisVersionIsDebug();
	//=========================================================================================================
	timer_initializeTimers();
	//=========================================================================================================
	m_AutoChangeConnection = false;
	m_ForceDisconnect = false;
	bIsMenuSecond = false;
	//===========================================================================================================================================
	beh_InitializeDevice();
	beh_InitializeClasses();
	//===========================================================================================================================================
	{
		unsigned char terminalInformation[32] = { 0 };
		memset(&terminalInformation, 0, sizeof(terminalInformation));
		GetTermInfo(terminalInformation);
		//=========================================================================================================================
		if (terminalInformation[12] != 0) {
			thisDevice.hasContactlessReader = true;
		}
		else {
			thisDevice.hasContactlessReader = false;
		}
		//=========================================================================================================================
		if (terminalInformation[15] != 0) {
			thisDevice.hasContactReader = true;
		}
		else {
			thisDevice.hasContactReader = false;
		}
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
		char i;
		for (i = 0; i < ARRAY_LENGTH(terminalInformation); i++) {
			LOG_DBG(LOG_MOD_APP, "terminalInformation[%d]: %d, ", (int)(i), (int)(terminalInformation[i]));
		}
#endif
		//=========================================================================================================================
		switch (terminalInformation[0]) {
		case 16:
		{
			deviceModel = DEVICE_MODEL_D210_COLOR;
			thisDevice.model = DEVICE_MODEL_D210_COLOR;
		}
		break;

		case 7:
		{
			ST_LCD_INFO lcd;
			memset(&lcd, 0, sizeof(lcd));
			if (terminalInformation[9] == 0) {
				ReadVerInfo(terminalInformation);
				if (terminalInformation[1] == 3) {
					CLcdGetInfo(&lcd);
					if (lcd.height > 65) {
						deviceModel = DEVICE_MODEL_S80_COLOR;
						thisDevice.model = DEVICE_MODEL_S80_COLOR;
					}
					else {
						deviceModel = DEVICE_MODEL_S80_MONO;
						thisDevice.model = DEVICE_MODEL_S80_MONO;
					}
				}
			}
			else {
				ReadVerInfo(terminalInformation);
				if (terminalInformation[1] == 3) {
					CLcdGetInfo(&lcd);
					if (lcd.height > 65) {
						deviceModel = DEVICE_MODEL_S80_COLOR_GPRS;
						thisDevice.model = DEVICE_MODEL_S80_COLOR_GPRS;
					}
					else {
						deviceModel = DEVICE_MODEL_S80_MONO_GPRS;
						thisDevice.model = DEVICE_MODEL_S80_MONO_GPRS;
					}
				}
			}
		}
		break;

		case 10:
		{
			ST_LCD_INFO lcd;
			memset(&lcd, 0, sizeof(ST_LCD_INFO));
			ReadVerInfo(terminalInformation);
			if (terminalInformation[1] == 3) {
				CLcdGetInfo(&lcd);
				if (lcd.height > 65) {
					deviceModel = DEVICE_MODEL_S90_COLOR;
					thisDevice.model = DEVICE_MODEL_S90_COLOR;
				}
				else {
					deviceModel = DEVICE_MODEL_S90_MONO;
					thisDevice.model = DEVICE_MODEL_S90_MONO;
				}
			}
		}
		break;

		case 26:
		{
			ST_LCD_INFO lcd;
			memset(&lcd, 0, sizeof(ST_LCD_INFO));
			ReadVerInfo(terminalInformation);
			if (terminalInformation[1] == 3) {
				CLcdGetInfo(&lcd);
				if (lcd.height > 65) {
					deviceModel = DEVICE_MODEL_S910_COLOR;
					thisDevice.model = DEVICE_MODEL_S910_COLOR;
				}
				else {
					deviceModel = DEVICE_MODEL_S910_MONO;
					thisDevice.model = DEVICE_MODEL_S910_MONO;
				}
			}
		}
		break;

		case 14:
		{
			ST_LCD_INFO lcd;
			memset(&lcd, 0, sizeof(ST_LCD_INFO));
			ReadVerInfo(terminalInformation);
			if (terminalInformation[1] == 3) {
				CLcdGetInfo(&lcd);
				if (lcd.height > 65) {
					deviceModel = DEVICE_MODEL_S58_COLOR;
					thisDevice.model = DEVICE_MODEL_S58_COLOR;
				}
				else {
					deviceModel = DEVICE_MODEL_S58_MONO;
					thisDevice.model = DEVICE_MODEL_S58_MONO;
				}
			}
		}
		break;

		default:
		{
			deviceModel = DEVICE_MODEL_UNKNOWN;
			thisDevice.model = DEVICE_MODEL_UNKNOWN;
		}
		break;
		}
		//=========================================================================================================================
		fontManagement_arabic_initialize();
		screen_arabicFont_initialize();
		printer_arabicFont_initialize();
		//=========================================================================================================================
		if (deviceModel == DEVICE_MODEL_UNKNOWN || thisDevice.model == DEVICE_MODEL_UNKNOWN) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_UMKHOWN_DEVICE);
			return;
		}
		//=========================================================================================================================
	}
	//===========================================================================================================================================
	terminalConfig_loadConfig();
	//===========================================================================================================================================
	keyboard_setKeyBeepStatus(terminalConfig_getKeyBeepStatus());
	//===========================================================================================================================================
	terminalConfig_loadAllShifts();
	//===========================================================================================================================================
	showMessageBox(IDS_PLEASE_WAIT, IDS_SYSTEM_LOADING, MB_LOADING, BOTTOM, NULL);
	//===========================================================================================================================================
	if (!net_init()) {
		// BUGGY: Handle Error
	}
	display_gif_stop(gifNo);
	//===========================================================================================================================================
	beh_ResetIdle();
	//===========================================================================================================================================
	screen_setBackLight(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
	//===========================================================================================================================================
	terminalConfig_resumeCurrentPcPosStatus();
	//===========================================================================================================================================
	terminalConfig_loadAllProjects();
	//===========================================================================================================================================
	if (terminalConfig.sleepStatus == true) {
		timer_start(&sleepTimer);
	}
	timer_start(&backlightTimer);
	timer_start(&sslDisconnectTimer);


	//tms_changeNextDateTimeToSchedule(&local, serialNumber);
	//terminalConfig_setLocalDateTimeToConnectToTms(&local);

	//terminalConfig_debugTime(&local);

	////===========================================================================================================================================
	//switch (thisDevice.hasContactlessReader) {
	//case true:
	//{
	//	unsigned char result = iso14443_openPiccReader();
	//	//communicationPort_usb_int_sendAsDecimal("result of opening picc reader: ", result, ", ");
	//	////result = piccReader_setupParameters('r', piccReaderParameters);
	//	////communicationPort_usb_int_sendAsDecimal("result of setting up parameters picc reader: ", result, ", ");
	//}
	//break;
	//case 0:
	//	break;
	//}
	//===========================================================================================================================================
	//switch (thisDevice.hasContactlessReader) {
	//case true:
	//{
	//	unsigned char result = iso14443_openPiccReader();
	//	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, NULL, "iso14443_openPiccReader(): %hhd", result);
	//	////result = piccReader_setupParameters('r', piccReaderParameters);
	//	////communicationPort_usb_int_sendAsDecimal("result of setting up parameters picc reader: ", result, ", ");
	//	
	//	
	//}
	//break;
	//case 0:
	//	break;
	//}
	//===========================================================================================================================================
	while (true) {//34 20 43
		//=======================================================================================================================================
		eventManagement_detectHasTimersBeenTimedout(NULL, NULL);
		//=======================================================================================================================================
		eventManagement_detectTimeToSendingReverseTransaction(NULL, NULL);
		//=======================================================================================================================================
		eventManagement_detectMagneticCardSwipping(NULL, NULL);
		//=======================================================================================================================================
		eventManagement_detectPcPos(NULL, NULL);
		//=======================================================================================================================================
		eventManagement_detectkeyPressed(NULL, NULL);
		//=======================================================================================================================================
		
		//eventManagement_detectTimeToGettingSharing(NULL, NULL);//commented by Moslehi		
		//eventManagement_detectTimeToGetUpdatingConfigFromManagementCenter(NULL, NULL);//last connecting to tms
		
		//=======================================================================================================================================
		eventManagement_detectTimeConnectToConfigurationServer(NULL, NULL);
		eventManagement_detectTimeToDownloadApplication(NULL, NULL);
		//if (m_managementCenter.updateStatus) {
		//	bool resultOfConnectingToTms = (terminal_connectToTmsAndDownloadingAndInstalling());
		//	debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "resultOfConnectingToTms: %s", string_boolalpha(resultOfConnectingToTms));
		//	terminal_saveManagement();
		//	terminalConfig_saveFile();
		//}
		//=======================================================================================================================================

		SysIdle();
		//=======================================================================================================================================
	}
	//=============================================================================================================================
	beh_UninitializeDevice();
	//=============================================================================================================================
	net_cleanup();
	//=========================================================================================================================
}



void beh_InitializeDevice(void) {
	SystemInit();
	screen_setBackLight(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
	m_hMainHandle = 0;
	magneticCardReader_open();
	printer_open();

	WlSwitchPower(1);
}

void beh_ResetStatusBar(void) {
	//==================================================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
		screen_icon_set(SCREEN_ICON_BATTERY, SCREEN_ICON_DISABLE);
	}
	//==================================================================================================================
	{
		unsigned char usig = 5;
		int ret;

		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
			wifi_isEstablishedNetwork();
		}
		else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS && g_simCard == true) {
			screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
			if (0 == (ret = WlPppCheck())) {
				WlGetSignal(&usig);
			}
			else {
				usig = 5;
				if (ret < 0) {
					WlPppLogin((unsigned char*)terminalConfig.netSetting.gprs.apn, 0, 0, 0x01, 0, 10000);
				}
			}
		}
		screen_icon_set(SCREEN_ICON_SIGNAL, usig == 5 ? SCREEN_ICON_DISABLE : 6 - usig); //sim antenna
	}
	//==================================================================================================================
	screen_icon_set(SCREEN_ICON_LOCK, terminal_checkIsThereAnyTransactionForSending() ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE);
	//==================================================================================================================
}

void beh_ResetIdle(void) {
	terminalConfig.pcPosStatus = false;
	terminalConfig_saveFile();
	//==================================================================================================================
	keyboard_clearBuffer();
	//==================================================================================================================
	cust_CustomerReset();
	//==================================================================================================================
	screen_clear();
	//==================================================================================================================
	bmp_DrawLogo();
	//==================================================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
		screen_icon_set(SCREEN_ICON_BATTERY, SCREEN_ICON_DISABLE);
		break;
	}
	//==================================================================================================================
	{
		unsigned char signal = 5;
		switch (terminalConfig_getConnectionType()) {
		case CONNECTION_TYPE_WIFI:
			
			wifi_isEstablishedNetwork();
			
			//if (wifi_isEstablishedNetwork() == false) {
			//	net_Refresh();
			//	wifi_isEstablishedNetwork();
			//}
			break;
		case CONNECTION_TYPE_GPRS:
			if (g_simCard) {
				
				screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
				int ret;
				if ((ret = WlPppCheck()) == 0) {
					WlGetSignal(&signal);
				}
				else {
					signal = 5;
					if (ret < 0) {
						WlPppLogin((unsigned char*)terminalConfig.netSetting.gprs.apn, 0, 0, 0x01, 0, 10000);
					}
				}
			}
			break;
		case CONNECTION_TYPE_HDLC:
			OnHook();
			break;
		}
		screen_icon_set(SCREEN_ICON_SIGNAL, (signal == 5 ? SCREEN_ICON_DISABLE : 6 - signal)); //sim antenna
	}
	//==================================================================================================================
	screen_icon_set(SCREEN_ICON_LOCK, ((terminal_checkIsThereAnyTransactionForSending() == true) ? SCREEN_ICON_ENABLE : SCREEN_ICON_DISABLE));
	//==================================================================================================================
	magneticCardReader_reset();
	//==================================================================================================================
	timer_start(&menuTimer);
	//==================================================================================================================
	i_ImageIndex++;
	//==================================================================================================================
}

void beh_UninitializeDevice(void) {
	magneticCardReader_close();
	printer_close();
}

void beh_InitializeClasses() {
	cust_CustomerReset();
}


int _nAlphaSec = -1;
extern TAuth_Data gsAuth_Data;

int eventManagement_detectHasTimersBeenTimedout(char* outputString, char* inputString) {
	i18n_t f;
	(timer_isTimedOut(&menuTimer)) ? (beh_ResetIdle()) : (NULL);
	//=======================================================================================================================================
	(terminalConfig.sleepStatus && timer_isTimedOut(&sleepTimer)) ? (beh_ResetIdle()) : (NULL);
	//=======================================================================================================================================
	switch (timer_isTimedOut(&backlightTimer)) {
	case true:
		switch (deviceModel) {
		case DEVICE_MODEL_S80_COLOR:case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S58_COLOR:case DEVICE_MODEL_S58_MONO:
		case DEVICE_MODEL_S80_COLOR_GPRS:case DEVICE_MODEL_S80_MONO_GPRS:
			break;
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S90_MONO:case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S910_COLOR:case DEVICE_MODEL_S910_MONO:
			screen_setBackLight(SCREEN_BACK_LIGHT_TURN_OFF);
			break;
		}
		bIsMenuSecond = true;
		break;
	case false:
		break;
	}
	//=======================================================================================================================================
	switch (terminalConfig.sleepStatus && timer_isTimedOut(&sleepTimer)) {
	case true:
		//=========================================================================================================================================
		magneticCardReader_close();
		switch (deviceModel) {
		case DEVICE_MODEL_S80_COLOR:case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S58_MONO:case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S80_COLOR_GPRS:case DEVICE_MODEL_S80_MONO_GPRS:
			break;
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S90_MONO:case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S910_COLOR:case DEVICE_MODEL_S910_MONO:
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 3, IDS_SYSTEM_SLEEP_MSG, IDS_SYSTEM_SLEEP_MSG_2, IDS_SYSTEM_SLEEP_MSG_3);
			break;
		}
		//============================================================================================================================================
		if (SysSleep(NULL) > 0) {
			LOG_DBG(LOG_MOD_BATTERY, "System was in sleep mode and successfully waked up");
		} else {
			LOG_DBG(LOG_MOD_BATTERY, "System can't go to in sleep mode");
		}
		//============================================================================================================================================
		magneticCardReader_open();
		m_ForceDisconnect = true;
		wl_Disconnect();
		timer_start(&sleepTimer);
		timer_start(&backlightTimer);
		//beh_ResetIdle();
		(terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) ?
		(
		//onSleepWifi()
		wifi_powerOnWifi(true, true, true)
		)
		:
		(NULL);
		beh_ResetIdle();
		//============================================================================================================================================
		break;
	case false:
		break;
	}
	//===========================================================================================================================================
	return 0;
}

int eventManagement_detectTimeToSendingReverseTransaction(char* outputString, char* inputString) {
	if (terminal_checkIsThereAnyTransactionForSending()&&/*(timer_getTimeOut(&transactionReverseTimer) < 30001) &&*/ (timer_isTimedOut(&transactionReverseTimer) == true)) {


		if (terminal_sendTheRemainingTransaction(true)) {
			timer_setTimeOut(&transactionReverseTimer, 30001);
		}
		else {
			if (timer_getTimeOut(&transactionReverseTimer) < 15000) {
				timer_setTimeOut(&transactionReverseTimer, (timer_getTimeOut(&transactionReverseTimer) * 2));
			}
			else {
				timer_setTimeOut(&transactionReverseTimer, 30000);
			}
			timer_start(&transactionReverseTimer);
			//uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
		}
		beh_ResetIdle();
	}
	//===========================================================================================================================================
	return 0;
}
//int eventManagement_detectContactlessDevice(char* outputString, char* inputString) {
//	int result = -1;
//	if (thisDevice.hasContactlessReader && ((result = iso14443_openPiccReader()) == 0)) {
//		//debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, NULL, "result of opening picc reader: %d", result);
//		unsigned char mode = 0;
//		unsigned char* cardType = NULL;
//		unsigned char* serialNumber = NULL;
//		unsigned char* cardLogicalChannel = NULL;
//		unsigned char* detailedError = NULL;
//		if ((result = iso14443_detectPicc(mode, cardType, serialNumber, cardLogicalChannel, detailedError)) == 0) {
//			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, NULL, "result of detecting picc: %d", result);
//			//screen_setBackLight(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
//			customer_contactLessTransaction();
//		}
//		iso14443_closePiccReader();
//		//debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, "closing picc reader", NULL);
//	}
//	//===========================================================================================================================================
//	return (int)result;
//}

int eventManagement_detectMagneticCardSwipping(char* outputString, char* inputString) {
	char customerCardTrack2[50] = { 0 };
	if (magneticCardReader_readWithoutWaitting(customerCardTrack2)) {
		screen_setBackLight(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
		//--------------------------------------------------
		int sendReversalStatus = true;
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i;
			sendReversalStatus = false;
			for (i = 0; i < 3; i++) {
				if (terminal_sendTheRemainingTransaction(true)) {
					timer_setTimeOut(&transactionReverseTimer, 30001);
					transaction_setOkLastTransaction();
					sendReversalStatus = true;
					break;
				}
			}
		}

		//--------------------------------------------------
		if (sendReversalStatus) {
			menu_showCustomerMenuAfterGettingCardTrack2(customerCardTrack2);
		}
		else {
			magneticCardReader_reset();
			timer_start(&transactionReverseTimer);
		}
		//--------------------------------------------------
		memset(customerCardTrack2, NULL, sizeof(customerCardTrack2));
		if (terminalConfig.sleepStatus == true) {
			timer_start(&sleepTimer);
		}
		timer_start(&backlightTimer);
		beh_ResetIdle();
	}
	//===========================================================================================================================================
	return 0;
}
int eventManagement_detectPcPos(char* outputString, char* inputString) {

	return ecr_PCPOS();
}
int eventManagement_detectkeyPressed(char* outputString, char* inputString) {
	char keyPressedByUser = '\0';
	if ((keyPressedByUser = keyboard_getKey()) != '\0') {
		screen_setBackLight(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
		keyPressed_detectKey(keyPressedByUser);
		if (terminalConfig.sleepStatus == true) {
			timer_start(&sleepTimer);
		}
		timer_start(&backlightTimer);
		beh_ResetIdle();
	}
	//===========================================================================================================================================
	return 0;
}
//main function
int eventManagement_detectTimeToGettingSharing_1(char* outputString, char* inputString) {
	LOG_MARK(LOG_MOD_EVENT);

	DateTime dateTime = { 0 };
	char dateTimeStringInFormatMMDDHHMM[8 + 1] = { 0 };
	bool result;

	memset(&dateTime, 0, sizeof(DateTime));
	terminal_getDateTime(&dateTime);
	sprintf(dateTimeStringInFormatMMDDHHMM,
		"%02d%02d%02d%02d",
		dateTime_getMonth(&dateTime),
		dateTime_getDay(&dateTime),
		dateTime_getHours(&dateTime),
		dateTime_getMinutes(&dateTime));


	//if (strcmp(szDate, m_managementCenter.monthDayHourMinuteStringOfLastConnection) != 0) {

	if ((strlen(terminalConfig_getMainMerchantId()) != 0)) {
		if (
			(
				(strncmp(dateTimeStringInFormatMMDDHHMM, m_managementCenter.monthDayHourMinuteStringOfLastConnection, 4) < 0)
				)
			||
			(
				(strncmp(dateTimeStringInFormatMMDDHHMM, m_managementCenter.monthDayHourMinuteStringOfLastConnection, 4) > 0)
				&&
				(strncmp(dateTimeStringInFormatMMDDHHMM + 4, m_managementCenter.monthDayHourMinuteStringOfLastConnection + 4, 4) >= 0)
				)
			) {
			result = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);

			if (terminalConfig_getSubLengthBusinessId() > 0) {
				ManagementCenter m = m_managementCenter;//V2.3.61
				terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();//V2.3.61
			}
			if (terminalConfig.menuStatus[8] == 1) {

				ManagementCenter m = m_managementCenter;//V2.3.61
				terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();//V2.3.61


				//terminalConfig.menuStatus[8] = 0;
			}
			terminalConfig_saveFile();
			if (result) {
				Reboot();
			}
		}
	}
	//===========================================================================================================================================
	return 0;
}
//2.314 version for p001 changes
int eventManagement_detectTimeToGettingSharing(char* outputString, char* inputString) {
	LOG_MARK(LOG_MOD_EVENT);
	//Added by Moslehi on 1402/11/06 friday=========================================================================================================================
	LOG_DBG(LOG_MOD_EVENT, "terminalConfig.configurationServer.todayTryCount: %d", terminalConfig.configurationServer.todayTryCount);
	switch (terminal_hasBusinessId()) {
	case false:
		LOG_MARK(LOG_MOD_EVENT);
		menu_terminalConfig_changeBusinessId();
		LOG_MARK(LOG_MOD_EVENT);
		break;
	case true:
		break;
	}
	//Added by Moslehi on 1402/11/06 friday=========================================================================================================================

	DateTime dateTime = { 0 };
	char dateTimeStringInFormatMMDDHHMM[8 + 1] = { 0 };
	bool result;

	memset(&dateTime, 0, sizeof(DateTime));
	terminal_getDateTime(&dateTime);
	sprintf(dateTimeStringInFormatMMDDHHMM,
		"%02d%02d%02d%02d",
		dateTime_getMonth(&dateTime),
		dateTime_getDay(&dateTime),
		dateTime_getHours(&dateTime),
		dateTime_getMinutes(&dateTime));


	//if (strcmp(szDate, m_managementCenter.monthDayHourMinuteStringOfLastConnection) != 0) {

	if ((strlen(terminalConfig_getMainMerchantId()) != 0)) {
		if (			(				(strncmp(dateTimeStringInFormatMMDDHHMM, m_managementCenter.monthDayHourMinuteStringOfLastConnection, 4) < 0)				)
			||
			(
				(strncmp(dateTimeStringInFormatMMDDHHMM, m_managementCenter.monthDayHourMinuteStringOfLastConnection, 4) > 0)
				&&
				(strncmp(dateTimeStringInFormatMMDDHHMM + 4, m_managementCenter.monthDayHourMinuteStringOfLastConnection + 4, 4) >= 0)
				)
			) {
			result = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);

			if (terminalConfig_getSubLengthBusinessId() > 0) {
				ManagementCenter m = m_managementCenter;//V2.3.61
				terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();//V2.3.61
			}
			if (terminalConfig.menuStatus[8] == 1) {

				ManagementCenter m = m_managementCenter;//V2.3.61
				terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();//V2.3.61


				//terminalConfig.menuStatus[8] = 0;
			}
			terminalConfig_saveFile();
			if (result) {
				Reboot();
			}
		}
	}
	//===========================================================================================================================================
	return 0;
}
int eventManagement_detectTimeToGetUpdatingConfigFromManagementCenter_1(char* outputString, char* inputString) {
	LOG_DBG(LOG_MOD_TMS, "terminalConfig.configUpdateDateTime: %s", terminalConfig.configUpdateDateTime);
	if (m_managementCenter.updateStatus) {
	
		DateTime currentDateTime = { 0 };
		terminal_getDateTime(&currentDateTime);
		char dateTime[12 + 1] = { 0 };
		sprintf(dateTime, "%02d%02d%02d%02d%02d%02d",
			dateTime_getYear(&currentDateTime) - 2000,
			dateTime_getMonth(&currentDateTime),
			dateTime_getDay(&currentDateTime),
			dateTime_getHours(&currentDateTime),
			dateTime_getMinutes(&currentDateTime),
			dateTime_getSecond(&currentDateTime));
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, &terminalConfig.configUpdateDateTime);
#ifndef _CFG_TST
		if ((*terminalConfig.configUpdateDateTime == '\0') || (strcmp(dateTime, terminalConfig.configUpdateDateTime) >= 0)) {
			bool bRes = terminal_connectToTms();
			LOG_DBG(LOG_MOD_TMS, "bRes: %s", string_boolalpha(bRes));
			if (!bRes) {
				char mDay[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

				if ((dateTime_getYear(&currentDateTime) % 4) == 0) {
					LOG_MARK(LOG_MOD_TMS);
					mDay[1] = 29;
				}
				LOG_MARK(LOG_MOD_TMS);
				dateTime_setHours(&currentDateTime, dateTime_getHours(&currentDateTime) + 4);//currentDateTime.hour += 4;
				dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, &terminalConfig.configUpdateDateTime);

				if (dateTime_getHours(&currentDateTime) > 23) {
					dateTime_setHours(&currentDateTime, dateTime_getHours(&currentDateTime) - 24);//currentDateTime.hour -= 24;
					dateTime_setDay(&currentDateTime, dateTime_getDay(&currentDateTime) + 1);//currentDateTime.day++;
					if (dateTime_getDay(&currentDateTime) > mDay[dateTime_getMonth(&currentDateTime) - 1]) {
						dateTime_setDay(&currentDateTime, 1);// currentDateTime.day = 1;
						dateTime_setMonth(&currentDateTime, dateTime_getMonth(&currentDateTime) + 1);//currentDateTime.month++;
						if (dateTime_getMonth(&currentDateTime) > 12) {
							dateTime_setMonth(&currentDateTime, 1);
							dateTime_setYear(&currentDateTime, (dateTime_getYear(&currentDateTime)) + 1);//currentDateTime.year++;
						}
					}
				}
				dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, &currentDateTime);
				sprintf(terminalConfig.configUpdateDateTime,
					"%02d%02d%02d%02d%02d%02d",
					dateTime_getYear(&currentDateTime) - 2000,
					dateTime_getMonth(&currentDateTime),
					dateTime_getDay(&currentDateTime),
					dateTime_getHours(&currentDateTime),
					dateTime_getMinutes(&currentDateTime),
					dateTime_getSecond(&currentDateTime));
				dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, NULL, &terminalConfig.configUpdateDateTime);
				terminalConfig_saveFile();
			}
		}
#endif
	}
	//===========================================================================================================================================
	return 0;
}
int eventManagement_detectTimeToGetUpdatingConfigFromManagementCenter_2(char* outputString, char* inputString) {
	if (terminal_hasBusinessId()) {
		DateTime localDateTimeToConnectToTms = { 0 };
		terminal_getDateTime(&localDateTimeToConnectToTms);
		terminalConfig_setLocalDateTimeToConnectToTms(&localDateTimeToConnectToTms);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", &localDateTimeToConnectToTms);
		terminalConfig_saveFile();
	}
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", terminalConfig_getLocalDateTimeToConnectToTms());
	if (tms_isItTimeToConnecToTmsForDownloading(terminalConfig_getLocalDateTimeToConnectToTms())) {
		//----------------------------------------------------------------------------------------------------------------------------------------------------		
		bool todayTmsRemoteDownloadStatus = terminal_connectToTmsAndDownloadingAndInstalling();
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		uint8_t serialNumber[32 + 1] = { 0 };
		ReadSN(serialNumber);
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		DateTime local = { 0 };
		memcpy(&local, terminalConfig_getLocalDateTimeToConnectToTms(), sizeof(local));
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		tms_changeNextDateTimeToSchedule(&local, serialNumber, todayTmsRemoteDownloadStatus);
		terminalConfig_setLocalDateTimeToConnectToTms(&local);
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		terminalConfig_saveFile();
		//----------------------------------------------------------------------------------------------------------------------------------------------------
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "local: ", &local);
		dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "localDateTimeToConnectToTms: ", terminalConfig_getLocalDateTimeToConnectToTms());
		//----------------------------------------------------------------------------------------------------------------------------------------------------
	}
	//===========================================================================================================================================
	return 0;
}
int eventManagement_detectTimeToGetUpdatingConfigFromManagementCenter_3(char* outputString, char* inputString) {
	return tms_connect(false);
}
int eventManagement_detectTimeToGetUpdatingConfigFromManagementCenter(char* outputString, char* inputString) {
	return tms_connect(false);
}
int eventManagement_detectTimeConnectToConfigurationServer_1(char* outputString, char* inputString) {
	LOG_MARK(LOG_MOD_EVENT);
	//--------------------------------------------------------------------------------------------------------------------
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	bool firstTimeStatus = terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
	//--------------------------------------------------------------------------------------------------------------------
	DateTime currentDateTime = { 0 };
	terminal_getDateTime(&currentDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &currentDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
	//--------------------------------------------------------------------------------------------------------------------
	if ((result = terminalConfig_configurationServer_isItTimeToConnect(&currentDateTime, firstTimeStatus)) == true) {
		int ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
		terminalConfig_saveFile();
		terminal_saveManagement();
		//--------------------------------------------------------------------------------------------------------------------
		m_managementCenter.updateStatus ? terminal_connectToTmsAndDownloadingAndInstalling() : NULL;
		terminal_saveManagement();
		//--------------------------------------------------------------------------------------------------------------------
		if (terminalConfig_getSubLengthBusinessId() > 0) {
			ManagementCenter m = m_managementCenter;//V2.3.61
			terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
			m_managementCenter = m;//V2.3.61
			//m_managementCenter.updateStatus = false;//V2.3.61
			terminalConfig_saveFile();//V2.3.61
		}
		if (terminalConfig.menuStatus[8] == MENU_STATUS_SHARING_ACTIVE) {
			ManagementCenter m = m_managementCenter;//V2.3.61
			terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
			m_managementCenter = m;
			//m_managementCenter.updateStatus = false;//V2.3.61
			terminalConfig_saveFile();
			//terminalConfig.menuStatus[8] = MENU_STATUS_SHARING_DEACTIVE;
		}
		//=====================================================================================================================
		DateTime dt = (*terminalConfig_configurationServer_getLastConnectionDateTime());
		dateTime_setDay(&dt, dateTime_getDay(&dt) + 1);
		terminalConfig_configurationServer_setLastConnectionDateTime(&dt);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TMS_CONNETING_TOMMOROW, IDS_TMS_HAS_BEEN_SET);
		//=====================================================================================================================
		terminalConfig_saveFile();
		//=====================================================================================================================

		terminalConfig_saveFile();
		//=====================================================================================================================
		ret ? Reboot() : NULL;
		//=====================================================================================================================
	}
	return result ? 0 : -1;
}
int eventManagement_detectTimeConnectToConfigurationServer_2(char* outputString, char* inputString) {
	LOG_MARK(LOG_MOD_EVENT);
	//--------------------------------------------------------------------------------------------------------------------
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	DateTime currentDateTime = { 0 };
	terminal_getDateTime(&currentDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &currentDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
	//--------------------------------------------------------------------------------------------------------------------
	bool firstTimeStatus = terminalConfig_configurationServer_isTheFirstTime();
	//--------------------------------------------------------------------------------------------------------------------


	//--------------------------------------------------------------------------------------------------------------------
	if (firstTimeStatus
		||
		(result = terminalConfig_configurationServer_isItTimeToConnect(&currentDateTime, firstTimeStatus)) == true) {
		int ret = terminal_connectToManagement(terminal_hasBusinessId() ? TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID : TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, firstTimeStatus ? true : false);
		terminalConfig_saveFile();
		terminal_saveManagement();
		//--------------------------------------------------------------------------------------------------------------------
		//bool resultOfConnectingToTms = (m_managementCenter.updateStatus) ? (terminal_connectToTmsAndDownloadingAndInstalling()) : (false);
		//terminal_saveManagement();
		//--------------------------------------------------------------------------------------------------------------------
		if (terminalConfig_getSubLengthBusinessId() > 0) {
			ManagementCenter m = m_managementCenter;//V2.3.61
			terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
			m_managementCenter = m;//V2.3.61
			//m_managementCenter.updateStatus = false;//V2.3.61
			terminalConfig_saveFile();//V2.3.61
		}
		if (terminalConfig.menuStatus[8] == MENU_STATUS_SHARING_ACTIVE) {
			ManagementCenter m = m_managementCenter;//V2.3.61
			terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
			m_managementCenter = m;
			//m_managementCenter.updateStatus = false;//V2.3.61
			terminalConfig_saveFile();
			//terminalConfig.menuStatus[8] = MENU_STATUS_SHARING_DEACTIVE;
		}
		//=====================================================================================================================
		if (terminal_hasBusinessId()) {
			DateTime dt = (*terminalConfig_configurationServer_getLastConnectionDateTime());
			dateTime_setDay(&dt, dateTime_getDay(&dt) + 1);
			terminalConfig_configurationServer_setLastConnectionDateTime(&dt);
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TMS_CONNETING_TOMMOROW, IDS_TMS_HAS_BEEN_SET);
		}
		//=====================================================================================================================
		terminalConfig_saveFile();
		//=====================================================================================================================
		ret ? Reboot() : NULL;
		//=====================================================================================================================
	}
	return result ? 0 : -1;
}
int eventManagement_detectTimeConnectToConfigurationServer_33333333(char* outputString, char* inputString) {
	bool result = false;
	//--------------------------------------------------------------------------------------------------------------------
	DateTime currentDateTime = { 0 };
	terminal_getDateTime(&currentDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &currentDateTime);
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
	//--------------------------------------------------------------------------------------------------------------------
	terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
	dateTime_debug(DEBUG_LEVEL_ON_TMS_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
	//--------------------------------------------------------------------------------------------------------------------
	switch (terminal_hasBusinessId()) {
	case false:
		LOG_MARK(LOG_MOD_EVENT);
		menu_terminalConfig_changeBusinessId();
		LOG_MARK(LOG_MOD_EVENT);
		break;
	case true:
		LOG_MARK(LOG_MOD_EVENT);
		//--------------------------------------------------------------------------------------------------------------------
		bool firstTimeStatus = terminalConfig_configurationServer_isTheFirstTime();
		LOG_DBG(LOG_MOD_TMS, "firstTimeStatus: %s", string_boolalpha(firstTimeStatus));
		//--------------------------------------------------------------------------------------------------------------------
		if (firstTimeStatus
			||
			(result = terminalConfig_configurationServer_isItTimeToConnect(&currentDateTime, firstTimeStatus)) == true) {
			int ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
			LOG_DBG(LOG_MOD_TMS, "ret: %d", ret);
			terminalConfig_saveFile();
			terminal_saveManagement();
			//--------------------------------------------------------------------------------------------------------------------
			//bool resultOfConnectingToTms = (m_managementCenter.updateStatus) ? (terminal_connectToTmsAndDownloadingAndInstalling()) : (false);
			//terminal_saveManagement();
			//--------------------------------------------------------------------------------------------------------------------
			if (terminalConfig_getSubLengthBusinessId() > 0) {
				ManagementCenter m = m_managementCenter;//V2.3.61
				terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();//V2.3.61
			}
			if (terminalConfig.menuStatus[8] == MENU_STATUS_SHARING_ACTIVE) {
				ManagementCenter m = m_managementCenter;//V2.3.61
				terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
				m_managementCenter = m;
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();
				//terminalConfig.menuStatus[8] = MENU_STATUS_SHARING_DEACTIVE;
			}
			//=====================================================================================================================
			if (terminal_hasBusinessId()) {
				DateTime dt = (*terminalConfig_configurationServer_getLastConnectionDateTime());
				dateTime_setDay(&dt, dateTime_getDay(&dt) + 1);
				terminalConfig_configurationServer_setLastConnectionDateTime(&dt);
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TMS_CONNETING_TOMMOROW, IDS_TMS_HAS_BEEN_SET);
			}
			//=====================================================================================================================
			terminalConfig_saveFile();
			//=====================================================================================================================
			ret ? Reboot() : NULL;
			//=====================================================================================================================
		}
		break;
	}


	return result ? 0 : -1;
}
static unsigned char s_firstBootSelectedConn = 0;

static menu_result firstBoot_pickWifi(void)  { s_firstBootSelectedConn = CONNECTION_TYPE_WIFI; return MENU_EXIT_ALL; }
static menu_result firstBoot_pickGprs(void)  { s_firstBootSelectedConn = CONNECTION_TYPE_GPRS; return MENU_EXIT_ALL; }
static menu_result firstBoot_pickLan(void)   { s_firstBootSelectedConn = CONNECTION_TYPE_LAN;  return MENU_EXIT_ALL; }
static menu_result firstBoot_pickModem(void) { s_firstBootSelectedConn = CONNECTION_TYPE_HDLC; return MENU_EXIT_ALL; }

static void eventManagement_runFirstBootConnectionWizard(void) {
	unsigned char termInfo[32] = { 0 };
	bool hasModem, hasLan, hasGprs, hasWifi;
	Menu *connMenu;

	GetTermInfo(termInfo);
	hasModem = (termInfo[2]  != 0);
	hasLan   = (termInfo[8]  != 0);
	hasGprs  = (termInfo[9]  != 0);
	hasWifi  = (termInfo[11] != 0);

	LOG_INFO(LOG_MOD_APP, "First-boot wizard: hw capabilities wifi=%d gprs=%d lan=%d modem=%d",
	         (int)hasWifi, (int)hasGprs, (int)hasLan, (int)hasModem);

	s_firstBootSelectedConn = 0;
	connMenu = menu_createI18n(I18N_FA_EN("\xD8\xAA\xD9\x86\xD8\xB8\xDB\x8C\xD9\x85 \xD9\x86\xD9\x88\xD8\xB9 \xD8\xA7\xD8\xB1\xD8\xAA\xD8\xA8\xD8\xA7\xD8\xB7", "Connection Setup"), NULL, NULL);
	if (!connMenu) {
		return;
	}

	if (hasWifi)  menu_addSubI18n(connMenu, I18N_FA_EN("\xD9\x88\xD8\xA7\xDB\x8C\xE2\x80\x8C\xD9\x81\xD8\xA7\xDB\x8C (WiFi)", "WiFi"),   firstBoot_pickWifi,  NULL);
	if (hasGprs)  menu_addSubI18n(connMenu, I18N_FA_EN("\xD8\xB3\xDB\x8C\xD9\x85\xE2\x80\x8C\xDA\xA9\xD8\xA7\xD8\xB1\xD8\xAA (GPRS)", "GPRS"), firstBoot_pickGprs,  NULL);
	if (hasLan)   menu_addSubI18n(connMenu, I18N_FA_EN("\xD8\xB4\xD8\xA8\xDA\xA9\xD9\x87 (LAN)", "LAN"),     firstBoot_pickLan,   NULL);
	if (hasModem) menu_addSubI18n(connMenu, I18N_FA_EN("\xD9\x85\xD9\x88\xD8\xAF\xD9\x85 (Dialup)", "Modem"), firstBoot_pickModem, NULL);

	if (connMenu->submenu.length == 1) {
		/* Only one hardware connection exists -> auto-select without asking */
		if (hasWifi)       s_firstBootSelectedConn = CONNECTION_TYPE_WIFI;
		else if (hasGprs)  s_firstBootSelectedConn = CONNECTION_TYPE_GPRS;
		else if (hasLan)   s_firstBootSelectedConn = CONNECTION_TYPE_LAN;
		else if (hasModem) s_firstBootSelectedConn = CONNECTION_TYPE_HDLC;
	} else if (connMenu->submenu.length > 1) {
		ui_ShowMenu(connMenu);
	}
	menu_destroyMenu(connMenu);

	if (s_firstBootSelectedConn == 0) {
		LOG_WARN(LOG_MOD_APP, "First-boot connection wizard canceled by user");
		return;
	}

	terminalConfig_setConnectionType(s_firstBootSelectedConn);
	terminalConfig_saveFile();
	m_ForceDisconnect = true;

	/* 1) Media-specific setup */
	switch (s_firstBootSelectedConn) {
	case CONNECTION_TYPE_WIFI:
		merchant_WifiSearch();
		break;
	case CONNECTION_TYPE_GPRS:
		ui_ChangeConnectionAPN();
		break;
	case CONNECTION_TYPE_LAN:
		ui_netSetting_lan_changeDhcp();
		break;
	default:
		break;
	}

	/* 2) Server IP & Port */
	if (s_firstBootSelectedConn == CONNECTION_TYPE_LAN) {
		ui_netSetting_lan_changeHostIp();
		ui_netSetting_lan_changePortNumber();
	} else if (s_firstBootSelectedConn == CONNECTION_TYPE_WIFI ||
	           s_firstBootSelectedConn == CONNECTION_TYPE_GPRS) {
		ui_GetMerchantHostIP();
		ui_GetMerchantHostPort();
	}

	/* 3) SSL enable / disable */
	ui_ChangeConnectionSSL();

	terminalConfig_saveFile();
	LOG_INFO(LOG_MOD_APP, "First-boot wizard completed: connType=%d ssl=%d host=%s:%u",
	         (int)terminalConfig_getConnectionType(),
	         (int)terminalConfig_getSslStatus(),
	         terminalConfig.netSetting.gprs.hostIP,
	         (unsigned int)terminalConfig.netSetting.gprs.hostPort);
}

int eventManagement_detectTimeConnectToConfigurationServer(char* outputString, char* inputString) {
	bool result = false;
	//DateTime currentDateTime = { 0 };
	//terminal_getDateTime(&currentDateTime);
	//dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &currentDateTime);
	//dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
	////--------------------------------------------------------------------------------------------------------------------
	//terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
	//dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
	//--------------------------------------------------------------------------------------------------------------------
	switch (terminal_hasBusinessId()) {
	case false: {
		static bool s_autoConfigTried = false;
		if (!s_autoConfigTried) {
			s_autoConfigTried = true;
			LOG_INFO(LOG_MOD_APP, "No TID/MID yet -> running first-boot connection wizard + 0800 config");
			eventManagement_runFirstBootConnectionWizard();
			menu_terminalConfig_changeBusinessId();
			terminalConfig_configurationServer_setNextDateTimeToSchedule();
			terminalConfig_configurationServer_setNeedToConnectToday(false);
			terminalConfig_saveFile();
			if (!terminal_hasBusinessId()) {
				LOG_WARN(LOG_MOD_APP, "Initial config failed; loop paused so you can configure WiFi/GPRS/LAN from menu");
			}
		}
		break;
	}
	case true:
		LOG_DBG(LOG_MOD_EVENT, "-------------------------------------------------------------");
		//--------------------------------------------------------------------------------------------------------------------
		bool firstTimeStatus = terminalConfig_configurationServer_isTheFirstTime();
		if (string_hasContent(inputString)) {
			firstTimeStatus = (strcmp(inputString, "{firstTimeStatus: true}") == 0);
		}
		LOG_DBG(LOG_MOD_EVENT, "firstTimeStatus: %s", string_boolalpha(firstTimeStatus));
		//--------------------------------------------------------------------------------------------------------------------
		DateTime currentDateTime = { 0 };
		terminal_getDateTime(&currentDateTime);
		dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &currentDateTime);
		//terminalConfig_configurationServer_ifItIsNeedItShouldBeSetDateTime();
		dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
		if ((result = terminalConfig_configurationServer_isItTimeToConnect(&currentDateTime, firstTimeStatus)) == true) {
			int ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
			LOG_DBG(LOG_MOD_EVENT, "ret: %d", ret);
			terminalConfig_saveFile();
			terminal_saveManagement();
			//--------------------------------------------------------------------------------------------------------------------
			//bool resultOfConnectingToTms = (m_managementCenter.updateStatus) ? (terminal_connectToTmsAndDownloadingAndInstalling()) : (false);
			//terminal_saveManagement();
			//--------------------------------------------------------------------------------------------------------------------
			if (terminalConfig_getSubLengthBusinessId() > 0) {
				ManagementCenter m = m_managementCenter;//V2.3.61
				ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
				LOG_DBG(LOG_MOD_EVENT, "ret: %d", ret);
				m_managementCenter = m;//V2.3.61
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();//V2.3.61
			}
			if (terminalConfig.menuStatus[8] == MENU_STATUS_SHARING_ACTIVE) {
				ManagementCenter m = m_managementCenter;//V2.3.61
				ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
				LOG_DBG(LOG_MOD_EVENT, "ret: %d", ret);
				m_managementCenter = m;
				//m_managementCenter.updateStatus = false;//V2.3.61
				terminalConfig_saveFile();
				//terminalConfig.menuStatus[8] = MENU_STATUS_SHARING_DEACTIVE;
			}
			//=====================================================================================================================
			if (ret) {
				//DateTime dt = (*terminalConfig_configurationServer_getLastConnectionDateTime());
				//dateTime_setDay(&dt, dateTime_getDay(&dt) + 1);
				//terminalConfig_configurationServer_setLastConnectionDateTime(&dt);
				//dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
				//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_TMS_CONNETING_TOMMOROW, IDS_TMS_HAS_BEEN_SET);


				terminalConfig_configurationServer_setNextDateTimeToSchedule();
				terminalConfig_configurationServer_setNeedToConnectToday(false);
				dateTime_debug(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "lastConnectionDateTime: ", terminalConfig_configurationServer_getLastConnectionDateTime());
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_TMS_CONNETING_TOMMOROW, IDS_TMS_HAS_BEEN_SET);
			}
			//=====================================================================================================================
			terminalConfig_saveFile();
			//=====================================================================================================================
			ret ? Reboot() : NULL;
			//=====================================================================================================================
		}
		LOG_DBG(LOG_MOD_EVENT, "-------------------------------------------------------------");
		break;
	}


	return result ? 0 : -1;
}
int eventManagement_detectTimeToDownloadApplication(char* outputString, char* inputString) {
	//bool resultOfConnectingToTms = (m_managementCenter.updateStatus) ? (terminal_connectToTmsAndDownloadingAndInstalling()) : (false);
	bool resultOfConnectingToTms = false;
	if (m_managementCenter.updateStatus) {
		resultOfConnectingToTms = terminal_connectToTmsAndDownloadingAndInstalling();
		LOG_DBG(LOG_MOD_EVENT, "resultOfConnectingToTms: %s", string_boolalpha(resultOfConnectingToTms));
		terminal_saveManagement();
		terminalConfig_saveFile();
	}
	LOG_DBG(LOG_MOD_EVENT, "resultOfConnectingToTms: %s", string_boolalpha(resultOfConnectingToTms));
	return 0;

	
}


void keyPressed_detectKey(char character) {
	switch (character) {
		//========================================================================================================
	case KEYATM1:
		menu_customer_bakery_getTurnToCustomer();
		break;
		//========================================================================================================
	case KEYATM2:
		menu_customer_businessTurning_turnToCustomer();
		break;
		//========================================================================================================
	case KEYATM3:
		menu_customer_businessTurning_resetTurning();
		break;
		//========================================================================================================
	case KEYATM4:
		menu_customer_bakery_resetTurning();
		break;
		//========================================================================================================
	case KEYALPHA: {
		DateTime dateTime = { 0 };
		terminal_getDateTime(&dateTime);
		_nAlphaSec = dateTime_getSecond(&dateTime);
	} break;
	//========================================================================================================
	case KBD_MENU:{
		menu_MainMenu();
		magneticCardReader_readWithoutWaitting(NULL);
	} break;
	//========================================================================================================
	case KBD_FUNC:
	{
		menu_MainMenu();
		magneticCardReader_readWithoutWaitting(NULL);
	}
	break;
	//========================================================================================================
	case KBD_CANCEL:
	{
		ui_ShowAbout();
	}
	break;
	//========================================================================================================
	case KBD_CLEAR:{
		if (terminal_hasBusinessId() == false) {
			ui_showTerminalHasNoConfig();
		}
		else {
			menu_QR();
		}
	}break;
	//========================================================================================================
	case KEYUP:{
		switch (screen_isColor()) {
		case true:{
			if (menu_CheckTerminalPassword(IDS_SHOW_TRANSACTIONS)) {
				Report_Trans_Scroll();
			}
		}break;
		case false:
			break;
		}
	}break;
	case KEYDOWN:{
		switch (screen_isColor()) {
		case true:
		{
			if (menu_CheckTerminalPassword(IDS_MENU2_MERCHANT_REPORTS_LASTTRANSACTION)) {
				 terminal_showTransactionLast();
			}
		}
		break;
		case false:
			break;
		}
	}
	//========================================================================================================
	case KBD_ENTER:
	{
		if (deviceModel == DEVICE_MODEL_D210_COLOR && terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
			wifi_isEstablishedNetwork();
		}
	}
	break;
	//========================================================================================================
#ifdef _DEBUG_ME
	//case KEY8:
	//{
	//	printer_PrintBarCode("1234567890120500000000", 'L');
	//}
	//break;
#endif
	//========================================================================================================
	case KEY0:
	{
		if (terminal_hasBusinessId()) {
			if (!net_preconnect(true)) {
				if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
					showMessageBox(IDS_MENU2_CAN_NOT_CONNECT, 0, MB_WARRNING, TOP, NULL);
					timer_start(&menuTimer);
					while (!(keyboard_getKey())) {
						if (timer_isTimedOut(&menuTimer)) {
							net_postDisconnect();
						}
						timer_createDelay(100);
						continue;
					}
					net_postDisconnect();
				}
				else if (terminalConfig_getConnectionType() != CONNECTION_TYPE_WIFI) {
					uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
				}
				net_postDisconnect();
			}
			else {
				menu_customer_quickPurchaseNormal();
			}
		}
	}
	break;
	//========================================================================================================
	case KEY1:
	{
		if (menu_CheckManagerDynamicPassword(IDS_MENU_PRINTCNNSETTINGS)) {
			merchant_Print_Cnn_Settings();
		}
	}
	break;
	//========================================================================================================
	case KEY2:
	{
		if (menu_CheckTerminalPassword(IDS_MENU2_CONNECTION_TYPE)) {
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S58_COLOR:
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S58_MONO:
			case DEVICE_MODEL_S80_COLOR_GPRS:
			case DEVICE_MODEL_S80_MONO_GPRS:
				screen_clear();
				menu2_Manager_connectionType_ShortKey();
				break;
			}
		}
	}
	break;
	//========================================================================================================
	case KEY3:
	{
		//if (menu_CheckManagerDynamicPassword()) {
		//	terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID , true);
		//	if (terminalConfig.menuStatus[8] == 1) {
		//		terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING , false);
		//		terminalConfig.menuStatus[8] = 0;
		//	}
		//	//added by v.j
		//	terminalConfig_saveFile();
		//}

		if (terminalConfig.menuStatus[7] == MENU_STATUS_SPECIAL_SERVICES_ACTIVE) {
			switch (projectOfSpecialServicesIsaco.type) {
			case 1:
			{
				menu_customer_isaco_getLastPurchaseTransaction();
			}
			break;
			}
		}
	}
	break;
	//========================================================================================================
	case KEY4:
	{
		if (menu_CheckTerminalPassword(IDS_MENU2_MERCHANT_REPORTS)) {
			menu_transaction_showReportsMenu();
		}
	}
	break;
	//========================================================================================================
	case KEY5:
	{
		if (menu_CheckTerminalPassword(IDS_MERCHANT_REPORTTOTALLY_CURRENTDATE)) {
			terminal_showTransactionTotally_CurrentDate();
			//terminal_showTransactionTotally();
		}
	}
	break;
	//========================================================================================================
	case KEY6:
	{
		char nfield[32];
		sprintf(nfield, "%d", IDS_MENU2_CHANGE_MERCHANT);
		if (menu_CheckManagerStaticPassword(nfield)) {
			if (strcmp(nfield, "0852") == 0) {
				menu_test();
				memset(nfield, 0, sizeof(nfield));
			}
			else {
				menu_terminalConfig_changeBusinessId();
			}
		}

	}
	break;
	//========================================================================================================
	case KEY7:
	{
#ifndef RELEASE
#endif
	}
	break;
	//========================================================================================================
	case KEY8:{
#ifndef RELEASE
		Reboot();
#endif
	} break;
	//========================================================================================================
	case KEY9:
	{
		switch (terminalConfig.businessSetting.fuelStationSetting.status) {
		case true:
			customer_fuelStation_inquiry10LastTransaction();
			break;
		case false:
			break;
		}
	}
	break;
	//========================================================================================================	
	}
}

void beh_FeedPaper(void) {
	printer_feedPaper();
}

void beh_ResetMenu(void) {
	static bool Index = false;
	Index = !Index;
	screen_clear();
	beh_ShowMenu(Index);
}

void beh_ShowMenu(bool Index) {
	static bool lastIndex = -1;
	timer_start(&menuTimer);

	if (lastIndex == Index)
		return;
	lastIndex = Index;


	if (Index) {
		bmp_DrawLogo();
	}
	else {
		bmp_DrawLogo();
		// ui_showMenuSecond();
	}
}

void beh_showmenuCard() {
	timer_start(&menuTimer);
	ui_showMenuSecond();
}
int onSleepWifi(void) {
	

	
	int iRet = false;
	
	WifiConnectionConfig s_wifi_conn;
	ST_WIFI_AP aps;
	ST_WIFI_PARAM WifiParam;
	uchar wifiKey[64] = { 0 };

	memset((void*)&s_wifi_conn, 0, sizeof(WifiConnectionConfig));
	memset((void*)&aps, 0, sizeof(ST_WIFI_AP));
	memset(&WifiParam, 0, sizeof(WifiParam));

	WifiClose();
	iRet = WifiOpen();
	LOG_DBG(LOG_MOD_WIFI, "onSleepWifi() 1, iRet: %d", iRet);



	wifi_getWifiConnectionConfig(&s_wifi_conn);
	strcpy((char*)aps.Ssid, s_wifi_conn.ssid);

	if (strlen((char*)aps.Ssid) == 0) {
		showMessageBox(IDS_MENU2_CAN_NOT_CONNECT_WIFI, 0, NULL, BOTTOM, DIALOG_SHOW_SLEEP);
		WifiClose();
		return false;
	}

	aps.SecMode = s_wifi_conn.secureModeStatus;
	strcpy((char*)wifiKey, s_wifi_conn.password);

	WifiParam.DhcpEnable = 1;

	if (aps.SecMode == WLAN_SEC_WEP) {
		strcpy((char*)WifiParam.Wep.Key[WifiParam.Wep.Idx], (char*)wifiKey);
	}
	else if (aps.SecMode != WLAN_SEC_UNSEC) {
		strcpy((char*)WifiParam.Wpa, (char*)wifiKey);
	}

	iRet = WifiConnect(&aps, &WifiParam);
	LOG_DBG(LOG_MOD_WIFI, "onSleepWifi() 2, iRet: %d", iRet);
	if (iRet != SUCCESSFULL) {
		showMessageBox(IDS_MENU2_CAN_NOT_CONNECT_WIFI, 0, NULL, BOTTOM, DIALOG_SHOW_SLEEP);
		WifiClose();
		return false;
	}
	//=============================================================================================================================================
	iRet = -1;
	int sigLevel = 0;
	while (iRet <= 0) {
		iRet = WifiCheck(&aps);
		if (iRet > 0) {
			sigLevel = iRet;
			break;
		}
		if (iRet == 0) {
			screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_ENABLE);
		}
	}
	screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)(sigLevel));
	//=============================================================================================================================================
	return true;
}



