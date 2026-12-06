#include "../Inc/Terminal.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "hps/hps_mempool.h"
#include "pal/pal_clock.h"
//===============================================================================================================================================
#include "../Inc/Encoding.h"
#include "MonitorEcdBridge.h"
//===============================================================================================================================================
void merchant_Format(void) {
	//   baseinfo_WaitForInformation();
}
void terminal_terminalConfig_changeHdlcTel1(void) {
	if (ui_netSetting_hdlc_changeTelNumber(1)) {
		terminalConfig_saveFile();
	}
}
void terminal_terminalConfig_changeHdlcTel2(void) {

	if (ui_netSetting_hdlc_changeTelNumber(2)) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeHdlcNii(void) {
	if (ui_netSetting_hdlc_changeNii()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeHdlcTone(void) {
	if (ui_netSetting_hdlc_changeTone()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanHostIP(void) {
	if (ui_netSetting_lan_changeHostIp()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanPortNo(void) {
	if (ui_netSetting_lan_changePortNumber()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanLocalPortNo(void) {
	if (ui_netSetting_lan_changeLocalPortNumber()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanDHCP(void) {
	if (ui_netSetting_lan_changeDhcp())
		terminalConfig_saveFile();
}
void merchant_ChangeWifiDHCP(void) {
	if (ui_netSetting_wifi_changeDhcp())
		terminalConfig_saveFile();
}
void merchant_WifiSearch(void) {
	unsigned char signalLevel = -1;
	bool isEmptyParam = true;
	bool firstTimeFlag= true;
	WifiConnectionConfig wifiConnectionConfig;
	memset(&wifiConnectionConfig, 0, sizeof(wifiConnectionConfig));

	screen_clear();
	showMessageBox(TR("در حال بارگذاری ...", "Please Wait"), TR("رمز وای فای :", "Connecting WiFi"), NULL/*MB_LOADING*/, BOTTOM, NULL);
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);

	if (strlen(terminalConfig.netSetting.wifi.ssid) == 0) {
		isEmptyParam = true;
	}
	else {
		isEmptyParam = false;
		wifi_getWifiConnectionConfig(&wifiConnectionConfig);
	}

	if (!isEmptyParam) {
		unsigned char userPessedKey = NONE_KEY;
		if (uiShowDialog(DIALOG_OK_CANCEL, 2, TR("تنظیمات وای فای", "WiFi Search Again"), TR("عدم ارتباط با وای فای", "WiFi Search Again"))) {
			firstTimeFlag = true;
		}
		else {
			firstTimeFlag = false;
		}
	}
	else {
		firstTimeFlag = true;
	}
	if (wifi_searchNetwork(&wifiConnectionConfig, terminalConfig.netSetting.wifi.dhcpFlag, &signalLevel, firstTimeFlag, false, false) == SUCCESSFULL) {
		terminalConfig_setConnectionType(CONNECTION_TYPE_WIFI);
		terminalConfig_saveFile();
		m_ForceDisconnect = true;
		LOG_INFO(LOG_MOD_WIFI, "Connection type switched to WIFI (%d) and saved", (int)CONNECTION_TYPE_WIFI);
	}

	screen_color_gif_stop(0);
}
void merchant_WifiOff(void) {
	int fRet = wifi_closeWifi();
	if (fRet != SUCCESSFULL)
		fRet = 0;
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
}
void merchant_WifiOn(void) {
	screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
	wifi_powerOnWifi(false, false, false);
}
void merchant_ChangeLanLocalIP(void) {
	if (ui_netSetting_lan_changeLocalIp()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(terminalConfig.netSetting.lan.localIP, 0, 0, 0))) {
			DEBUGDWORD(ret);
		}
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanGateway(void) {
	if (ui_netSetting_lan_changeGatewayIp()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(0, 0, terminalConfig.netSetting.lan.broadcastIpAddress, 0))) {
			DEBUGDWORD(ret);
		}
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLanSubnetMask(void) {
	if (ui_netSetting_lan_changeSubnetMaskIp()) {
		int ret;
		DhcpStop();
		if (0 != (ret = EthSet(0, terminalConfig.netSetting.lan.subNetworkMask, 0, 0))) {
			DEBUGDWORD(ret);
		}
		terminalConfig_saveFile();
    }
}
void merchant_ChangeHostIP(void) {
	if (ui_GetMerchantHostIP())
		terminalConfig_saveFile();
}
void merchant_ChangeSubNetworkMask(void) {
	if (ui_GetMerchantSubNetworkMask()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeBroadcastIpAddress(void) {
	if (ui_GetMerchantBroadcastIpIP()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeHostPort(void) {
	if (ui_GetMerchantHostPort()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeLocalIP(void) {
	if (ui_GetMerchantLocalIP())
		terminalConfig_saveFile();
}
void merchant_ChangeWifiIP(void) {
	if (ui_GetMerchantWifiIP())
		terminalConfig_saveFile();
}
void merchant_ChangeWifiMask(void) {
	if (ui_GetMerchantWifiMask())
		terminalConfig_saveFile();
}
void merchant_ChangeWifiGat(void) {
	if (ui_GetMerchantWifiGat())
		terminalConfig_saveFile();
}
//=========================================================================================================================
void merchant_ShowTerminalInfo(void) {
	ui_ShowTerminalInfo();
}
//=========================================================================================================================

void merchant_ChangeManagerPassword(void) {
	char szPassword[5] = { 0 };
	char szNewPassword1[5] = { 0 };
	char szNewPassword2[5] = { 0 };
	if (ui_GetPin(szPassword, false, 0)) {
		if (atol(szPassword) == terminalConfig.supportSetting.staticPassword) {
			if (ui_GetNewPin(szNewPassword1)) {
				if (ui_RegetNewPin(szNewPassword2)) {
					if (strcmp(szNewPassword1, szNewPassword2) == 0) {
						terminalConfig.supportSetting.staticPassword = atol(szNewPassword1);
						terminalConfig_saveFile();
						ui_ShowPasswordChanged();
					}
					else {
						ui_ShowPasswordDoesNotMatch();
					}
				}
			}
		}
		else {
			ui_ShowInvalidPin();
		}
	}
	else {
	}
}

bool terminal_hasBusinessId() {
#ifndef _CFG_TST
	if ((strlen(terminalConfig_getMainTerminalId()) == 0)  ||
		(strlen(terminalConfig_getMainMerchantId()) == 0)  ||
		(strlen(terminalConfig_getChargeTerminalId()) == 0)||
		(strlen(terminalConfig_getChargeMerchantId()) == 0)) {
		return false;
	}
	else {
		return true;
	}
#else
	if (*terminalConfig.voucherId == '\0' || *terminalConfig.merchantBusinessId.voucherId== '\0') {
		return false;
	}
	else {
		return true;
	}
#endif

}










void terminal_changeMerchantTel(void) {
	if (ui_ChangeMerchantTelNumber()) {
		terminalConfig_saveFile();
	}
}
void terminal_changeMerchantZip(void) {
    if (ui_merchantInformation_changeZip()) {
		terminalConfig_saveFile();
    }
}
void terminal_changeMerchantNumber(void) {
    if (ui_ChangeMerchantNumber()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeVouchMerchantNumber(void) {
	if (ui_ChangeVouchMerchantNumber()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeVoucherNumber(void) {
    if (ui_ChangeVoucherNumber()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeTerminalNumber(void) {
    if (ui_ChangeTerminalNumber()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeMerchantName(void) {
	if (ui_ChangeMerchantName()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeMerchantAddress(void) {
	if (ui_ChangeMerchantAddress()) {
		terminalConfig_saveFile();
    }
}
void terminal_changeConnectionAPN(void) {
	if (ui_ChangeConnectionAPN()) {
		terminalConfig_saveFile();
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
		net_cleanup();
		net_init();
	}
}
void merchant_ChangeConnectionSSL(void) {
	if (ui_ChangeConnectionSSL()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeKeyboardBeep(void) {
	if (ui_ChangeKeyboardBeep()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeTwoLine(void) {
	if (ui_ChangeTwoLine()) {
		terminalConfig_saveFile();
	}
}
void terminal_changeSleep(void) {
	if (ui_ChangeSleep()) {
		terminalConfig_saveFile();
	}
}
void terminal_autoChangeConnection(void) {
	if (ui_AutoChangeConnection()) {
		terminalConfig_saveFile();
    }
}
void merchant_ChangeConnectionLocalPort(void) {
	if (ui_ChangeConnectionLocalPort()) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeShowTransaction(int index) {
	int id;

	switch (index) {
	case 0:
		id = TR("مشتری", "Customer Purchase");
		break;
	case 1:
		id = TR("شماره پایانه", "Customer Balance");
		break;
	case 2:
		id = TR("همراه اول", "Customer Bill Payment");
		break;
	case 3:
		id = TR("انجام گردید", "Customer Mobile Top-Up");
		break;
	case 4:
		if (0)
			id = TR("یکشنبه", "Customer Payment Service");
		else
			id = TR("شناسه پرداخت:", "Customer Sale with ID");
		break;
	default:
		return;
	}
	if (ui_ChangeShowTransaction(id, index)) {
		terminalConfig_saveFile();
	}
}
void merchant_ChangeActiveSIM(void) {
	if (ui_ShowChangeActiveSIM()) {
		terminalConfig_saveFile();


		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
		net_cleanup();
		net_init();
	}
}

void merchant_ChangeReceiptSignLines(int lines) {
	switch (lines) {
	case 4:
		if (terminalConfig.ReceiptSignLines == 4)
			return;

		terminalConfig.ReceiptSignLines = 4;
		terminalConfig_saveFile();
		break;
	case 8:
		if (terminalConfig.ReceiptSignLines == 8)
			return;

		terminalConfig.ReceiptSignLines = 8;
		break;
	case 12:
		if (terminalConfig.ReceiptSignLines == 12)
			return;

		terminalConfig.ReceiptSignLines = 12;
		break;

	default:
		terminalConfig.ReceiptSignLines = 12;
		break;
	}

	terminalConfig_saveFile();
}
int merchant_ChangeConnectionType(int connType) {
	int ret = -1;
	switch (connType) {
	case CONNECTION_TYPE_HDLC:
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC)
			return ret;
		terminalConfig_setConnectionType(CONNECTION_TYPE_HDLC);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connType == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connType == CONNECTION_TYPE_LAN ? TR("شبکه", "LAN") : (connType == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
		terminalConfig_saveFile();

		net_init();
		break;
	//==============================================================================================================
	case CONNECTION_TYPE_LAN:
	{
		int returnValue;
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN)
			return ret;

		terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connType == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connType == CONNECTION_TYPE_LAN ? TR("شبکه", "LAN") : (connType == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
		terminalConfig_saveFile();
		returnValue = net_init();
	}
	break;
	//==============================================================================================================
	case CONNECTION_TYPE_WIFI:
	{
		int ret1 = -1;
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
			return ret;
		}
		terminalConfig_setConnectionType(CONNECTION_TYPE_WIFI);

		ret1 = net_init();
		if (ret1 == -1) {
			terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
			terminalConfig_saveFile();
			return ret1;
		}
		else {
			m_ForceDisconnect = true;
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connType == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connType == CONNECTION_TYPE_LAN ? TR("شبکه", "LAN") : (connType == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
		}
	}
	break;
	//==============================================================================================================
	case CONNECTION_TYPE_GPRS:
	{
		int ret1 = -1;
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS)
			return ret;

		if (uiShowDialog(DIALOG_CANCEL_OK, 1, TR("چاپ رسید دوم", "Ask Poweroff"))) {
			terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
			screen_showStringOnCenter(2, TR_CP1256("در حال بارگذاری ...", "Please Wait"));
			terminalConfig_saveFile();
			m_ForceDisconnect = true;
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, TR("نوع ارتباط به", "Connection changed to"), (connType == CONNECTION_TYPE_HDLC ? TR("تلفن", "Modem") : (connType == CONNECTION_TYPE_LAN ? TR("شبکه", "LAN") : (connType == CONNECTION_TYPE_WIFI ? TR("وای فای", "WiFi") : TR("جی پی آر اس", "GPRS")))), TR("تغییر یافت", "successfully"));
			pal_system_reboot();//PowerOff();
		}
		else {
			return ret;
		}
	}
	break;
	//==============================================================================================================
	default:
		switch (deviceModel) {
		case DEVICE_MODEL_D210_COLOR:
		case DEVICE_MODEL_S910_COLOR:
		case DEVICE_MODEL_S910_MONO:
		case DEVICE_MODEL_S90_COLOR:
		case DEVICE_MODEL_S90_MONO:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			ids = TR("تلفن", "Connection Type GPRS");
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				return ret;
			}
			terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
			break;
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
			ids = TR("جی پی آر اس", "Connection Type LAN");
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				return ret;
			}
			terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
			break;
		}
		break;
	//==============================================================================================================
	}
	terminalConfig_saveFile();
	return ret;
}

int	merchant_ResetPass(int flag_Type) {
	screen_clear();

	if (flag_Type == 1)
		terminalConfig.merchantPassword = 0;
	terminalConfig_saveFile();

	showMessageBox(TR("مغایرت مانده سرفصل", "Enter Terminal PIN"), TR("نوع شیفت به ", "Change Shift Type Succeeded"), NULL/*MB_SUCCESSFULL*/, BOTTOM, DIALOG_SHOW_ANY_KEY);

	return SUCCESSFULL;
}
int merchant_ChangePass(int flag_Type) {
	char lpszNewPIN[5] = { 0 };
	char lpszNewConfirmPIN[5] = { 0 };

	screen_clear();

	while (true) {
		//get new pass
		memset(lpszNewPIN, 0, sizeof(lpszNewPIN));
		if (ui_GetNewPin_Admin(lpszNewPIN, 1) == 0)
			return FAIL;
		if (flag_Type == 1) {
			terminalConfig.merchantPassword = atol(lpszNewPIN);
			terminalConfig_saveFile();
			showMessageBox(TR("کاربری تعریف نشده.", "Change Shift Change PIN Succeeded"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
			//keyboard_waitForPressingKey();
			return SUCCESSFULL;
		}
		else {
			//get confirm pass
			memset(lpszNewConfirmPIN, 0, sizeof(lpszNewConfirmPIN));
			if (ui_GetNewPin_Admin(lpszNewConfirmPIN, 2) == 0)
				return FAIL;

			//check confirm pass
			if (strcmp(lpszNewPIN, lpszNewConfirmPIN) == 0) {
				terminalConfig.supportSetting.staticPassword = atol(lpszNewConfirmPIN);
				terminalConfig_saveFile();

				showMessageBox(TR("کاربری تعریف نشده.", "Change Shift Change PIN Succeeded"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
				//keyboard_waitForPressingKey();
				return SUCCESSFULL;
			}
			else {
				showMessageBox(TR("توجه", "Warning"), TR("کاربر مورد نظر یافت نشد", "Shift User Badpin"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
				//keyboard_waitForPressingKey();
			}
		}
	}
	return FAIL;
}
//-------------------------------------------------------------------------------------------------------------

unsigned char unsignedChar_convertFromIntegerToBcd(unsigned char input) {
	unsigned char c1 = input / 10;
	unsigned char c2 = input % 10;
	unsigned char output = (c1 * 16) + c2;
	return output;
}
unsigned char unsignedChar_convertFromBcdToInteger(unsigned char input) {
	unsigned char output = ((((input) >> 4) & 0xf) * 10 + ((input) & 0xf));
	return output;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
void terminal_getDateTime(DateTime* outputDateTime) {
	uint8_t arDate[7] = { 0 };
	pal_clock_read_bcd(arDate);
	dateTime_setYear(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[0]) + 2000);
	dateTime_setMonth(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[1]));
	dateTime_setDay(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[2]) );
	dateTime_setHours(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[3]));
	dateTime_setMinutes(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[4]));
	dateTime_setSecond(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[5]) );
	dateTime_setWeekDay(outputDateTime, unsignedChar_convertFromBcdToInteger(arDate[6]));
}
void terminal_setDateTime(DateTime* inputDateTime) {
	unsigned char arDate[7] = {0};
	if (dateTime_getYear(inputDateTime) > 2000) {
		arDate[0] = unsignedChar_convertFromIntegerToBcd((unsigned char)(dateTime_getYear(inputDateTime) - 2000));
	}
	else {
		arDate[0] = unsignedChar_convertFromIntegerToBcd((unsigned char)dateTime_getYear(inputDateTime));
	}
	arDate[1] = unsignedChar_convertFromIntegerToBcd(dateTime_getMonth(inputDateTime));
	arDate[2] = unsignedChar_convertFromIntegerToBcd(dateTime_getDay(inputDateTime));
	arDate[3] = unsignedChar_convertFromIntegerToBcd(dateTime_getHours(inputDateTime));
	arDate[4] = unsignedChar_convertFromIntegerToBcd(dateTime_getMinutes(inputDateTime));
	arDate[5] = unsignedChar_convertFromIntegerToBcd(dateTime_getSecond(inputDateTime));
	arDate[6] = unsignedChar_convertFromIntegerToBcd(dateTime_getWeekDay(inputDateTime));
	pal_clock_write_bcd(arDate);
}
int terminal_piccDetector() {
	unsigned char result;
	bool contactlessReader;
	unsigned short time = 2 SECONDS;

	contactlessReader = hasContactlessReader();

	switch (contactlessReader) {
	case true:
		ui_showApproximateSmartCardOrMobile();
		unsigned char  mode = 0;
		Timer timer;
		timer_setTimerNumber(&timer, 0);
		timer_setTimeOut(&timer, 15 SECONDS);
		timer_start(&timer);
		while (!timer_isTimedOut(&timer)) {
			result = iso14443_detectPicc(mode, NULL, NULL, NULL, NULL);
			LOG_DBG(LOG_MOD_TERMINAL, "piccReader: %02X", (unsigned int)(unsigned char)(result));
			if (result == PICC_RESPONSE_SUCCESSFULLY_DETECTED) {
				screen_clear();
				pal_system_beep();
				screen_showStringOnCenter(1, TR_CP1256("فاقد ماژول غیر تماسی", "Picc Detected"));
				//for delying
				ui_getConfirmFromUser(time);
				return PICC_OK;
			}
			else if (result == PICC_RESPONSE_INTERFACE_CHIP_DOES_NOT_EXIST_OR_ANORMAL) {
				screen_clear();
				screen_showStringOnCenter(1, TR_CP1256("لغو توسط کاربر", "Picc Not Detected"));
				ui_getConfirmFromUser(time);
				return PICC_NOT_OK;
			}
			else if (keyboard_isPressedCancleKey()) { //if cancel is pressed just return
				//timer_createDelay(100 MILISECONDS);
				screen_clear();
				screen_showStringOnCenter(1, TR_CP1256("شناسایی موفق", "Picc Canceled"));
				ui_getConfirmFromUser(time);
				return PICC_CANCELED;
			}
		}
		screen_clear();
		screen_showStringOnCenter(1, TR_CP1256("لغو توسط کاربر", "Picc Not Detected"));
		ui_getConfirmFromUser(time);
		return PICC_NOT_OK;
		break;
	case false:
		screen_clear();
		screen_showStringOnCenter(1, TR_CP1256(" کارت خود را مقابل دستگاه بگیرید", "Picc Not Exist"));
		ui_getConfirmFromUser(time);
		return PICC_NOT_EXIST;
	default:
		return 0;
	}

}

