
#include "../Inc/net.h"
//======================================================================================================

//======================================================================================================
int _netConnect2Management = 0;
int _netTempDial = 0;

//======================================================================================================
//main function
int mdm_dial_1() {
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 1", NULL);
	unsigned char ucRet = 0x0a;

	char szTel[32] = { 0 };
	memset(szTel, 0, sizeof(szTel));
	COMM_PARA para = { 0 };

	memset(&para, 0, sizeof(para));
	if (_netConnect2Management) {
		if (*m_managementCenter.transactionTelephone) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 2", NULL);
			sprintf(szTel, "%s%s.", m_managementCenter.managementCode, m_managementCenter.transactionTelephone);
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 3", NULL);
			return false;
		}
	}
	else {
		if (*(terminalConfig.netSetting.hdlc.telephoneNumber1) && *(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 4", NULL);
			sprintf(szTel, "%s;%s.", terminalConfig.netSetting.hdlc.telephoneNumber1, terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber1)) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 5", NULL);
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber1);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 6", NULL);
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 7", NULL);
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
			return false;
		}
	}
	memcpy(&para, "\x00\x00\x14\x0a\x46\x08\x03\x02\x04\x00", 10);
	switch (terminalConfig.netSetting.hdlc.baudrate) {
	case 0x00:
		para.SSETUP = 0x03;
		break;
	case 0x01:
		para.SSETUP = 0x23;
		break;
	default:
		para.SSETUP = 0x43;
		break;
	}
	while (ucRet == 0x0a) {		
		ucRet = ModemDial(&para, (unsigned char*)szTel, 0);
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 8, ", "ucRet: %hhd", ucRet);
		if (ucRet == 0 || ucRet == 0x0a) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 9", NULL);
			timer_createDelay(100);
			ucRet = ModemCheck();
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 9, ", "ModemDial: %hhx", ucRet);
			//return (ucRet == 0 || ucRet == 0x0a);
			if (ucRet == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 10", NULL);
				return true;
			}
		}
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 14, ", "ucRet: %hhx", ucRet);
	return false;
}


// from older function that we used with Abachi
int mdm_dial_2() {
	unsigned char ucRet;
	char szTel[32] = { 0 };
	COMM_PARA para;


	//DEBUG_("mdmDial");
	memset(szTel, 0x00, sizeof(szTel));
	memset(&para, 0x00, sizeof(para));
	if (_netConnect2Management) {
		if (*m_managementCenter.transactionTelephone) {
			DEBUG(m_managementCenter.transactionTelephone);
			sprintf(szTel, "%s%s.", m_managementCenter.managementCode, m_managementCenter.transactionTelephone);
		}
		else {
			return false;
		}
		//DEBUG_(szTel);
	}
	else {
		//	DEBUG_(terminalConfig.hdlc.szTelNumber1);
		if (*(terminalConfig.netSetting.hdlc.telephoneNumber1) && *(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			sprintf(szTel, "%s;%s.", terminalConfig.netSetting.hdlc.telephoneNumber1, terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber1)) {
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber1);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
			return false;
		}
		//DEBUG_(szTel);

	}
	memcpy(&para, "\x00\x00\x14\x0a\x46\x08\x03\x02\x04\x00", 10);
	switch (terminalConfig.netSetting.hdlc.baudrate) {
	case 0x00: para.SSETUP = 0x03; break;
	case 0x01: para.SSETUP = 0x23; break;
	default: para.SSETUP = 0x43; break;
	}
	//DEBUG_("tel");

	//return TRUE ;
	ucRet = ModemDial(&para, (unsigned char*)szTel, 0);
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 1,", "ucRet: %hhx", ucRet);

	if (ucRet == 0 || ucRet == 0x0a) {
		timer_createDelay(100);
		ucRet = ModemCheck();
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 2,", "ucRet: %hhx", ucRet);
		return (ucRet == 0 || ucRet == 0x0a);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_dial() 3,", NULL);
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
	return false;
}

//Fixed with this function for releasing with Abachi
int mdm_dial_3() {
	unsigned char ucRet;
	char szTel[32] = { 0 };
	COMM_PARA para;


	//DEBUG_("mdmDial");
	memset(szTel, 0x00, sizeof(szTel));
	memset(&para, 0x00, sizeof(para));
	if (_netConnect2Management) {
		if (*m_managementCenter.transactionTelephone) {
			DEBUG(m_managementCenter.transactionTelephone);
			sprintf(szTel, "%s%s.", m_managementCenter.managementCode, m_managementCenter.transactionTelephone);
		}
		else {
			return false;
		}
		//DEBUG_(szTel);
	}
	else {
		//	DEBUG_(terminalConfig.hdlc.szTelNumber1);
		if (*(terminalConfig.netSetting.hdlc.telephoneNumber1) && *(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			sprintf(szTel, "%s;%s.", terminalConfig.netSetting.hdlc.telephoneNumber1, terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber1)) {
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber1);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
			return false;
		}
		//DEBUG_(szTel);

	}
	memcpy(&para, "\x00\x00\x14\x0a\x46\x08\x03\x02\x04\x00", 10);
	switch (terminalConfig.netSetting.hdlc.baudrate) {
	case 0x00: para.SSETUP = 0x03; break;
	case 0x01: para.SSETUP = 0x23; break;
	default: para.SSETUP = 0x43; break;
	}
	//DEBUG_("tel");

	//return TRUE ;
	ucRet = ModemDial(&para, (unsigned char*)szTel, 0);


	if (ucRet == 0 || ucRet == 0x0a) {
		timer_createDelay(100);
		ucRet = ModemCheck();
		communicationPort_usb_character_sendAsHexaDecimal("ModemDial", ucRet, "");
		return (ucRet == 0 || ucRet == 0x0a);
	}
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
	return false;
}

int mdm_dial() {
	unsigned char ucRet;
	char szTel[32] = { 0 };
	COMM_PARA para;


	memset(szTel, 0x00, sizeof(szTel));
	memset(&para, 0x00, sizeof(para));
	if (_netConnect2Management) {
		if (*m_managementCenter.transactionTelephone) {
			DEBUG(m_managementCenter.transactionTelephone);
			sprintf(szTel, "%s%s.", m_managementCenter.managementCode, m_managementCenter.transactionTelephone);
		}
		else {
			return false;
		}
		//DEBUG_(szTel);
	}
	else {
		if (*(terminalConfig.netSetting.hdlc.telephoneNumber1) && *(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			sprintf(szTel, "%s;%s.", terminalConfig.netSetting.hdlc.telephoneNumber1, terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber1)) {
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber1);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
			return false;
		}
		//DEBUG_(szTel);

	}
	memcpy(&para, "\x00\x00\x14\x0a\x46\x08\x03\x02\x04\x00", 10);
	switch (terminalConfig.netSetting.hdlc.baudrate) {
	case 0x00: para.SSETUP = 0x03; break;
	case 0x01: para.SSETUP = 0x23; break;
	default: para.SSETUP = 0x43; break;
	}
	//DEBUG_("tel");
	//return TRUE ;

	unsigned char mode = 0;// 1; //0;
	if (mode == 1) {
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_CONNECTING_DATA1, IDS_COM_CONNECTING_DATA2);
	}
	ucRet = ModemDial(&para, (unsigned char*)szTel, mode);
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "ModemDial() ", "ucRet: %hhx", ucRet);



	if (ucRet == 0 || ucRet == 0x0a) {
		timer_createDelay(100);
		ucRet = ModemCheck();
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "ModemCheck() ", "ucRet: %hhx", ucRet);
		return (ucRet == 0 || ucRet == 0x0a);

	}
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, NULL, "ucRet: %hhx", ucRet);
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
	return false;
}
int mdm_send(unsigned char* pData, int len) {
	//	unsigned char ucRet;

	if (ModemTxd(pData, len) != 0) {
		return false;
	}
	return true;
}

int mdm_recv(unsigned char* buffer, unsigned short* pBuffLen) {
	unsigned char ucRet;
	/*
	while ((ucRet = ModemCheck()) == 0x01) {
		timer_createDelay(100);
	}

	if (ucRet != 0) {
		DEBUGDWORD(ucRet);
		return false;
	}
	*/
	while ((ucRet = ModemRxd(buffer, pBuffLen)) == 0x0c) {
		timer_createDelay(100);
	}

	if (ucRet != 0) {
		return false;
	}/*
	if (0 != (ucRet = ModemReset())) {
		DEBUGDWORD(ucRet);
		return false;
	}
	*/
	return true;
}

void mdm_hangup(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "mdm_hangup() 1", NULL);
	OnHook();
}
//====================================================================================================================
int net_init(void) {
	switch (terminalConfig_getConnectionType()) {
	case CONNECTION_TYPE_GPRS:
	{
		int ret = -1;
		ret = wl_Init("");
		return ret;
		//return  (0 == wl_Init(""));
	}
	//break;
	case CONNECTION_TYPE_WIFI:
	{
		int ret = -1;
		ret = wifi_initializeWifi(true, false);
		return  ret;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		return true;
	}
	//break;

	case CONNECTION_TYPE_LAN:
	{
		int ret;
		bool bDhcp = (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0);
		if (bDhcp) {
			if ((ret = DhcpStart()) < 0) {
				return false;
			}
		}
		else {
			DhcpStop();
			if ((ret = EthSet(terminalConfig.netSetting.lan.localIP, terminalConfig.netSetting.lan.subNetworkMask, terminalConfig.netSetting.lan.broadcastIpAddress, 0)) != 0) {
				return false;
			}
		}
		if ((ret = RouteSetDefault(0)) < 0) {
			if (bDhcp) {
				DhcpStop();
			}
			return false;
		}

		if (terminalConfig_getSslStatus()) {
			ssl_Init();
		}
		return true;
	}
	//break;
	}


	return false;
	/*
	else
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
	return false;
	*/
}

int net_Refresh() {
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		int ret = -1;
		ret = wl_Init("");
		return  ret;
		//return  (0 == wl_Init(""));
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		int ret = -1;
		ret = wifi_refreshWifi(true, false);
		return  ret;
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
		return true;
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		int ret;
		bool bDhcp = (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0);
		if (bDhcp) {
			if (0 > (ret = DhcpStart())) {
				return 0;
			}
		}
		else {
			DhcpStop();
			if (0 != (ret = EthSet(terminalConfig.netSetting.lan.localIP, terminalConfig.netSetting.lan.subNetworkMask, terminalConfig.netSetting.lan.broadcastIpAddress, 0))) {
				return 0;
			}
		}
		if (0 > (ret = RouteSetDefault(0))) {
			if (bDhcp)
				DhcpStop();
			return 0;
		}
		if (terminalConfig_getSslStatus()) {
			ssl_Init();
		}
		return true;
	}

	return false;
	/*
	else
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
	return false;
	*/
}

//this is main function
int net_preconnect_1(bool bChangeConnection) {
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 1", NULL);

	int bres = true;
	int TryCount = 3;
	//if (deviceModel == DEVICE_MODEL_S910_COLOR) {
	//	bChangeConnection = false;
	//}
	switch (deviceModel) {
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_D210_COLOR:
		bChangeConnection = false;
		//case DEVICE_MODEL_D210_COLOR:
		//case DEVICE_MODEL_S80_COLOR:
		//case DEVICE_MODEL_S80_MONO:
		//case DEVICE_MODEL_S90_MONO:
		//case DEVICE_MODEL_S90_COLOR:
		//case DEVICE_MODEL_S58_MONO:
		//case DEVICE_MODEL_S58_COLOR:
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 2", NULL);
		break;
	}
		if (bChangeConnection == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 3", NULL);
		TryCount = 1;
	}
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS && g_simCard == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 4", NULL);
		return false;
	}
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 5", NULL);
		mdm_hangup();
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 6", NULL);
		return mdm_dial();
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 7", NULL);
		long state;
		if (0 != EthGet(0, 0, 0, 0, &state)) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 8", NULL);
			bres = false;
			return false;
			//goto end;
		}
		if (state & 0x1) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 9", NULL);
			;
		}
		else {
			//DEBUG("Eth Link Failed.");
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 10", NULL);
			bres = false;
			//goto end;
			return false;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 11", NULL);
		int fRet = -1;
		RouteSetDefault(WIFI_ROUTE_NUM);//danger
		fRet = wifi_isEstablishedNetwork();
		if (fRet <= 0) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 12", NULL);
			if (wifi_initializeWifi(false, false) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 13", NULL);
				return true;
			}
			else {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 14", NULL);
				int ret = -1;
				ret = cust_ChangeAutoConnectionType(false, TryCount);
				if (ret != 1) {
					debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 15", NULL);
					return false;
				}
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 16", NULL);
				return true;
			}
		}
		else {
			//bres = false;
			//goto end;danger
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 17", NULL);
			return true;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		int ret = -1;
		RouteSetDefault(GPRS_ROUTE_NUM);//danger
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 18", NULL);
		if (terminalConfig_getAutoChangeConnectionTypeStatus() == true) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 19", NULL);
			while ((ret = WlPppCheck()) == 1) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 20", NULL);
				timer_createDelay(100);
			}

			if (ret == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 21", NULL);
				return true;
			}
			else {
				int ret = -1;
				ret = cust_ChangeAutoConnectionType(false, TryCount);
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 22", NULL);
				if (ret == -1) {
					debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 23", NULL);
					return  false;
				}
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 24", NULL);
				return true;
			}
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 25", NULL);
			return true;
		}
	}
	//else
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
	//	return false;
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 26", NULL);
		return true;
	}
	//danger

//end:
	if (bres == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 27", NULL);
		bres = mdm_dial();
		if (bres) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 28", NULL);
			_netTempDial = true;
		}
	}
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 29, ", "bres: %d", bres);
	return bres;
}


int net_preconnect(bool bChangeConnection) {
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 1", NULL);
	int bres = true;
	int TryCount = 3;
	switch (deviceModel) {
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_D210_COLOR:
		bChangeConnection = false;
		//case DEVICE_MODEL_D210_COLOR:
		//case DEVICE_MODEL_S80_COLOR:
		//case DEVICE_MODEL_S80_MONO:
		//case DEVICE_MODEL_S90_MONO:
		//case DEVICE_MODEL_S90_COLOR:
		//case DEVICE_MODEL_S58_MONO:
		//case DEVICE_MODEL_S58_COLOR:
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 2", NULL);
		break;
	}
	if (bChangeConnection == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 3", NULL);
		TryCount = 1;
	}
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS && g_simCard == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 4", NULL);
		return false;
	}
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 5", NULL);
		mdm_hangup();
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 6", NULL);
		return mdm_dial();
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 7", NULL);
		long state;
		if (0 != EthGet(0, 0, 0, 0, &state)) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 8", NULL);
			bres = false;
			return false;
			//goto end;
		}
		if (state & 0x1) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 9", NULL);
			;
		}
		else {
			//DEBUG("Eth Link Failed.");
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 10", NULL);
			bres = false;
			//goto end;
			return false;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 11", NULL);
		int fRet = -1;
		RouteSetDefault(WIFI_ROUTE_NUM);//danger
		fRet = wifi_isEstablishedNetwork();
		if (fRet <= 0) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 12", NULL);
			if (wifi_initializeWifi(false, false) == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 13", NULL);
				return true;
			}
			else {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 14", NULL);
				int ret = -1;
				ret = cust_ChangeAutoConnectionType(false, TryCount);
				if (ret != 1) {
					debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 15", NULL);
					return false;
				}
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 16", NULL);
				return true;
			}
		}
		else {
			//bres = false;
			//goto end;danger
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 17", NULL);
			return true;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		int ret = RouteSetDefault(GPRS_ROUTE_NUM);//danger
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 18, ", "ret: %d", ret);
		if (terminalConfig_getAutoChangeConnectionTypeStatus() == true) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 19", NULL);
			while ((ret = WlPppCheck()) == 1) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 20", NULL);
				timer_createDelay(100);
			}

			if (ret == 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 21", NULL);
				return true;
			}
			else {
				ret = cust_ChangeAutoConnectionType(false, TryCount);
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 22", "ret: %d", ret);
				if (ret == -1) {
					debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 23", NULL);
					return  false;
				}
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 24", NULL);
				return true;
			}
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 25", NULL);
			return true;
		}
	}
	//else
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
	//	return false;
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 26", NULL);
		return true;
	}
	//danger

//end:
	if (bres == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 27", NULL);
		bres = mdm_dial();
		if (bres) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 28", NULL);
			_netTempDial = true;
		}
	}
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_preconnect() 29, ", "bres: %d", bres);
	return bres;
}

//main function
int net_connect(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 1", NULL);
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS && g_simCard == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 2", NULL);
		return false;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
		||
		terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 3", NULL);
		return (0 == wl_Connect());
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 4", NULL);
		unsigned char ucRet;
		int tries = 0;
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_CONNECTING_DATA1, IDS_COM_CONNECTING_DATA2);
		
		while (tries++ < 600) {
			ucRet = ModemCheck();
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 5, ", "ucRet: %hhx", ucRet);
			if (ucRet == 0x0a) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 6", NULL);
				timer_createDelay(100);
				continue;
			}
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 7", NULL);
			break;
		}
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 8, ", "ucRet: %hhx", ucRet);
		return (ucRet == 0);


		

		//debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__,__func__, __LINE__, "net_connect() 4", NULL);
		//unsigned char ucRet;
		//int tries = 0;
		//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_CONNECTING_DATA1, IDS_COM_CONNECTING_DATA2);
		//
		//int preConnectTries = 1;
		// 
		//while (tries++ < 600) {
		//	ucRet = ModemCheck();
		//	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__,__func__, __LINE__, "net_connect() 5, ", "ucRet: %hhx", ucRet);
		//	if (ucRet == 0x0a) {
		//		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__,__func__, __LINE__, "net_connect() 6", NULL);
		//		timer_createDelay(100);
		//		continue;
		//	}
		//	if (ucRet == 0x0b && preConnectTries != 0) {
		//		net_preconnect(true);
		//		preConnectTries--;
		//		tries = 0;
		//		continue;
		//	}
		//	if (ucRet == 0x33) {
		//		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_ERROR_NO_LINE_FOUND);
		//		break;
		//	}
		//	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__,__func__, __LINE__, "net_connect() 7", NULL);
		//	break;
		//}
		//debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__,__func__, __LINE__, "net_connect() 8, ", "ucRet: %hhx", ucRet);
		//return (ucRet == 0);
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 9", NULL);
		int ret;
		if (_netConnect2Management) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 10", NULL);
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 11", NULL);
			ssl_Init();
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 12", NULL);
			if (0 > (ret = ssl_Connect(m_managementCenter.transactionIp, (short)atoi(m_managementCenter.transactionPort)))) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 13", NULL);
				return false;
			}
		}
		else if (terminalConfig_getSslStatus()) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 14", NULL);
			if (0 > (ret = ssl_Connect(terminalConfig.netSetting.lan.hostIP, terminalConfig.netSetting.lan.hostPort))) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 15", NULL);
				return false;
			}
		}
		else {
			NET_SOCKADDR saddr;
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 16", NULL);
			if (0 != (ret = SockAddrSet(&saddr, terminalConfig.netSetting.lan.hostIP, terminalConfig.netSetting.lan.hostPort))) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 17", NULL);
				return false;
			}
			if (0 > (_netSock = NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0))) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 18", NULL);
				return false;
			}
			if (0 > (ret = Netioctl(_netSock, CMD_IF_SET, 0))) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 19", NULL);
				NetCloseSocket(_netSock);
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 20", NULL);
				return false;
			}
			 
			if (0 > (ret = NetConnect(_netSock, &saddr, sizeof(NET_SOCKADDR)))) {
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 21", NULL);
				NetCloseSocket(_netSock);
				debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 22", NULL);
				return false;
			}
		}
	}
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_connect() 23", NULL);
	/*else
	{
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
		return 0;
	}*/
	return true;
}




int eth_send(Transaction* pti, int flag_ShowTitle) {
	Iso8583Message iso8583Message;
	unsigned char sendingBuffer[1024];
	unsigned char recievingBuffer[1024];
	int ret;
	//==============================================================================================
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
	communicationPort_usb_string_send("eth_send() 1", "", "");
#endif
	iso8583Message_initialize(&iso8583Message, sendingBuffer + 2, 510);
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
	communicationPort_usb_string_send("eth_send() 2", "", "");
#endif
	//==============================================================================================
	if ((ret = iso8583Message_packMessage(&iso8583Message, pti)) < 0) {
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		communicationPort_usb_string_send("eth_send() 3", "", "");
#endif
		return false;
	}




	sendingBuffer[0] = ((char *)&iso8583Message.currentPosition)[1];
	sendingBuffer[1] = ((char *)&iso8583Message.currentPosition)[0];



	if (terminalConfig_getSslStatus() || _netConnect2Management) {
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		communicationPort_usb_string_send("eth_send() 4", "", "");
#endif
		//==================================================>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
		if (flag_ShowTitle) {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_SEND_DATA1, IDS_COM_SEND_DATA2);
		}
		if (0 > (ret = ssl_Send((char *)sendingBuffer, iso8583Message.currentPosition + 2))) {
			pti->communicationError = COMM_ERR_SENDINGFAILED;
			
			switch (pti->cIsoMsgType) {
			case isoIsacoFinancial:
				transaction_saveIsacoTransaction(pti);
				break;

			case isoFuelFinancial:
				terminal_saveAllFuelTransaction(pti);
				break;

			case isoIsacoVerify:
				break;
			}
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
			communicationPort_usb_string_send("eth_send() 5", "", "");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		communicationPort_usb_string_send("eth_send() 6", "", "");
#endif
		pti->communicationError = COMM_ERR_RECEIVEERROR;
		switch (pti->cIsoMsgType) {
		case isoIsacoFinancial:
			transaction_saveIsacoTransaction(pti);
			break;
		case isoFuelFinancial:
			terminal_saveAllFuelTransaction(pti);
			break;
		case isoIsacoVerify:
			break;
		}		
		transaction_saveInLastTransactionFile(pti);

		//<<<<<<<<<<==========
		if (flag_ShowTitle) {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_RECEIVING_DATA1, IDS_COM_RECEIVING_DATA2);
		}
		
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		communicationPort_usb_string_send("eth_send() 7", "", "");
#endif
		if (0 > (ret = ssl_Recv((char*)recievingBuffer, sizeof(recievingBuffer)))) {
			pti->communicationError = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
			communicationPort_usb_string_send("eth_send() 8", "", "");
#endif
			return false;
		}
	}
	else {

#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		communicationPort_usb_string_send("eth_send() 9", "", "");
#endif
		if (flag_ShowTitle) {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_SEND_DATA1, IDS_COM_SEND_DATA2);
		}

		if (0 > NetSend(_netSock, (char*)sendingBuffer, iso8583Message.currentPosition + 2, 0)) {

#ifdef DEBUG_LEVEL_ON_NET_ETHENET
			communicationPort_usb_string_send("eth_send() 10", "", "");
#endif
			pti->communicationError = COMM_ERR_SENDINGFAILED;
			switch (pti->cIsoMsgType) {
			case isoIsacoFinancial:
				transaction_saveIsacoTransaction(pti);
				break;

			case isoFuelFinancial:
				terminal_saveAllFuelTransaction(pti);
				break;


			case isoIsacoVerify:
				break;
			}
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
			communicationPort_usb_string_send("eth_send() 11", "", "");
#endif
			return false;
		}

		pti->communicationError = COMM_ERR_RECEIVEERROR;
		switch (pti->cIsoMsgType) {
		case isoIsacoFinancial:
			transaction_saveIsacoTransaction(pti);
			break;

		case isoFuelFinancial:
			terminal_saveAllFuelTransaction(pti);
			break;

		case isoIsacoVerify:
			break;
		}
		transaction_saveInLastTransactionFile(pti);

		if (flag_ShowTitle)
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_RECEIVING_DATA1, IDS_COM_RECEIVING_DATA2);
		if (0 > NetRecv(_netSock, (char *)recievingBuffer, 512, 0)) {
			pti->communicationError = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
			communicationPort_usb_string_send("eth_send() 12", "", "");
#endif
			return false;
		}
	}

	pti->communicationError = 0;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
	communicationPort_usb_string_send("eth_send() 13", "", "");
#endif
	iso8583Message_reset(&iso8583Message);
	((char*)&iso8583Message.currentPosition)[1] = recievingBuffer[0];
	((char*)&iso8583Message.currentPosition)[0] = recievingBuffer[1];
	

	if (iso8583Message.currentPosition > 1000) {
		pti->communicationError = COMM_ERR_NOTIMPLEMENTED;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		communicationPort_usb_string_send("eth_send() 14", "", "");
#endif
		return false;
	}

	memcpy(iso8583Message.data, (recievingBuffer + 2), iso8583Message.currentPosition);

	if ((ret = iso8583Message_unpackMessage(iso8583Message.data, iso8583Message.currentPosition, pti)) < 0) {
		pti->communicationError = COMM_ERR_BADFORMAT;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		communicationPort_usb_string_send("eth_send() 15", "", "");
#endif
		return false;
	}
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
	communicationPort_usb_string_send("eth_send() 16", "", "");
#endif

	return true;
}

int net_send(Transaction* transaction) {
	//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	//	unsigned int timeScale1 = timer_getThisTime();
	//	unsigned int timeScale2;
	//#endif



	Iso8583Message b;
	byte bBuff[512];
	byte bBuffRes[512];
	int ret;
	unsigned short uSize = 512;
	int nWidth = 0;
	int nHeight = 0;
	int gifNo;
	//=============================================================================================================================
	ScrGetLcdSize(&nWidth, &nHeight);
	gifNo = display_gif_start(nWidth - 40, nHeight + 30, "waitting_green.gif");
	//=============================================================================================================================
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
		||
		terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {

		ret = wl_SendTransaction(transaction, true);
		display_gif_stop(gifNo);
		//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
		//		timeScale2 = timer_getThisTime();		
		//		communicationPort_usb_int_sendAsDecimal("distance", timeScale2 - timeScale1, "");
		//#endif
				//Here must be checked
		if (isThisRecievingTransactionForThisSendingTransaction() == false) {
			return false;
		}
		return ret;
	}
	//=============================================================================================================================
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
		iso8583Message_initialize(&b, bBuff, 512);
		//iso8583Message_initialize(&b, bBuff, 1024);
		if ((ret = iso8583Message_packMessage(&b, transaction)) < 0) {
			display_gif_stop(gifNo);
			return false;
		}

		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_SEND_DATA1, IDS_COM_SEND_DATA2);
		if (!mdm_send(bBuff, b.currentPosition)) {
			transaction->communicationError = COMM_ERR_SENDINGFAILED;
			display_gif_stop(gifNo);

			switch (transaction->cIsoMsgType) {
			case isoIsacoFinancial:
				transaction_saveIsacoTransaction(transaction);
				break;

			case isoFuelFinancial:
				terminal_saveAllFuelTransaction(transaction);
				break;

			case isoIsacoVerify:
				break;
			}
			return false;
		}

		transaction->communicationError = COMM_ERR_RECEIVEERROR;
		switch (transaction->cIsoMsgType) {
		case isoIsacoFinancial:
			transaction_saveIsacoTransaction(transaction);
			break;

		case isoFuelFinancial:
			terminal_saveAllFuelTransaction(transaction);
			break;

		case isoIsacoVerify:
			break;
		}

		transaction_saveInLastTransactionFile(transaction);







		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_RECEIVING_DATA1, IDS_COM_RECEIVING_DATA2);
		if (!mdm_recv(bBuffRes, &uSize)) {
			transaction->communicationError = COMM_ERR_RECEIVEERROR;
			display_gif_stop(gifNo);
			return false;
		}
		transaction->communicationError = 0;
		//=========================================================================================================================
		if (uSize > 512) {
			//   if (uSize > 1024) { 
			transaction->communicationError = COMM_ERR_NOTIMPLEMENTED;
			display_gif_stop(gifNo);
			return false;
		}
		if ((ret = iso8583Message_unpackMessage(bBuffRes, uSize, transaction)) < 0) {
			//DEBUG("isoRes");
			//DEBUGDWORD(ret);
			////pti->CommunicationError = COMM_ERR_BADFORMAT;
			display_gif_stop(gifNo);
			return false;
		}

		//Here must be checked
		if (isThisRecievingTransactionForThisSendingTransaction() == false) {
			return false;
		}
	}
	//=============================================================================================================================
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		ret = eth_send(transaction, true);
		display_gif_stop(gifNo);
		//Here must be checked
		if (isThisRecievingTransactionForThisSendingTransaction() == false) {
			return false;
		}
		return ret;
	}
	//=============================================================================================================================
	else {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
		display_gif_stop(gifNo);
		return false;
	}
	//=============================================================================================================================
	display_gif_stop(gifNo);
	//=============================================================================================================================
	return true;
}

int net_send_inBackground(Transaction* pti) {
	Iso8583Message b;
	byte bBuff[512];
	byte bBuffRes[512];
	int ret;
	unsigned short uSize = 512;

	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		ret = wl_SendTransaction(pti, false);
		return ret;
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
		iso8583Message_initialize(&b, bBuff, 512);
		if (0 > (ret = iso8583Message_packMessage(&b, pti))) {
			DEBUG("isoReq");
			return false;
		}

		if (!mdm_send(bBuff, b.currentPosition)) {
			pti->communicationError = COMM_ERR_SENDINGFAILED;
			switch (pti->cIsoMsgType) {
			case isoIsacoFinancial:

				transaction_saveIsacoTransaction(pti);
				break;

			case isoIsacoVerify:
				break;
			}

			return false;
		}
		pti->communicationError = COMM_ERR_RECEIVEERROR;
		switch (pti->cIsoMsgType) {
		case isoIsacoFinancial:
			transaction_saveIsacoTransaction(pti);
			break;
		case isoIsacoVerify:
			break;
		}
		transaction_saveInLastTransactionFile(pti);

		if (!mdm_recv(bBuffRes, &uSize)) {
			pti->communicationError = COMM_ERR_RECEIVEERROR;
			return false;
		}
		//DEBUGDWORD(uSize);
		pti->communicationError = 0;

		if (uSize > 512) {
			pti->communicationError = COMM_ERR_NOTIMPLEMENTED;
			return false;
		}

		if (0 > (ret = iso8583Message_unpackMessage(bBuffRes, uSize, pti))) {
			//DEBUG("isoRes");
			//DEBUG("#4");
			pti->communicationError = COMM_ERR_BADFORMAT;
			return false;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		ret = eth_send(pti, false);
		return ret;
	}
	/*
	else
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
	*/
	return true;
}

void net_disconnect(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_disconnect() 1", NULL);
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_disconnect() 2", NULL);
		//TODO: Added by Moslehi for close
		OnHook();
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_disconnect() 3", NULL);
		wl_Disconnect();
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_disconnect() 4", NULL);
		wl_Disconnect();
		/*if (terminalConfig.sslStatus || _netConnect2Management) {
			DEBUG("here1");
			ssl_disconnect();
		} else if (_netSock >= 0) {
			NetCloseSocket(_netSock);
			_netSock = -1;
		}*/
	}
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_disconnect() 5", NULL);
}

void net_postDisconnect(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_postDisconnect() 1", NULL);
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_postDisconnect() 2", NULL);
		unsigned char ucRet;
		if (0 != (ucRet = ModemReset())) {
			debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_postDisconnect() 3", NULL);
			//DEBUGDWORD(ucRet);
		}
		debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_postDisconnect() 4", NULL);
		mdm_hangup();
		_netTempDial = 0;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_NET_VALUE, __FILE__, __func__, __LINE__, "net_postDisconnect() 5", NULL);
}
void net_postDisconnect_new(void) {
	unsigned char ucRet;
	if ((ucRet = ModemReset()) != 0) {
		//DEBUGDWORD(ucRet);
	}
	mdm_hangup();
	_netTempDial = 0;
}

void net_cleanup(void) {
	//if (terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.byConnectionType == CONNECTION_TYPE_WIFI )danger
	wl_Cleanup();
}


////PC_POS Functions
int net_ECR_pcposReset() { //for serial		
	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN) {
		NetCloseSocket(netSock);
		NetCloseSocket(newSocket);
		netSock = -1;
	}

	if (ecr_CloseSerial((unsigned char)terminalConfig.uECRPort) != SUCCESSFULL)
		DEBUG("Port close Failed");

	if (ecr_OpenSerial((unsigned char)terminalConfig.uECRPort) != SUCCESSFULL) {
		//DEBUGGING
		DEBUG("Serial Open Falied");
		return FAIL;
	}
	DEBUG("Serial Open!");

	return SUCCESSFULL;
}

int net_ECR_pcposResetLan() {//for Lan		
	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) {
		if (ecr_CloseSerial((unsigned char)terminalConfig.uECRPort) != SUCCESSFULL)
			DEBUG("Port close Failed");
	}

	NetCloseSocket(netSock);
	NetCloseSocket(newSocket);
	netSock = -1;

	if (ecr_LanInit() != SUCCESSFULL);
	//DEBUG("Lan Init Failed");
	return SUCCESSFULL;
}

int net_SerialSendData(BYTE* i_pbyData, DWORD i_dwDataLen) {
	BYTE byRet = FAIL;
	WORD wDataLen = 0;

	wDataLen = (WORD)i_dwDataLen;
	PortReset((char)terminalConfig.uECRPort);
	byRet = PortSends((char)terminalConfig.uECRPort, i_pbyData, (unsigned short)wDataLen);

	if (byRet == SUCCESSFULL) {
		while (true) {
			if (PortTxPoolCheck((char)terminalConfig.uECRPort) == 0)
				break;
		}
		return SUCCESSFULL;
	}
	return FAIL;
}

int net_SerialReceiveData(BYTE* o_pbyData, DWORD* o_pdwDataLen, DWORD i_dwMaxDataLen) {

	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) {//SERIAL 
		unsigned char byRet=0;
		unsigned char bySerialPort=0;
		unsigned long i = 0;

		switch (terminalConfig.uECRPort) {
		case COM1:
			bySerialPort = 0;
			break;
		case COM2:
			bySerialPort = 1;
			break;
		case COM_USB:
			bySerialPort = 11;
			break;
		}

		while (i < i_dwMaxDataLen) {
			byRet = PortRecv(bySerialPort, o_pbyData + i, 1000);
			i++;
		}
		*o_pdwDataLen = i_dwMaxDataLen;

		//DEBUG("*o_pdwDataLen =");
		//DEBUGDWORD(*o_pdwDataLen);

		if (byRet != SUCCESSFULL)
			return FAIL;

		return SUCCESSFULL;
	}//end of SERIAL


	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN) {//LAN
		unsigned char byRet;
		unsigned long i = 0;

		while (i < i_dwMaxDataLen) {
			byRet = NetRecv(newSocket, o_pbyData + i, 1, 0); //was o_pbyData
			i++;
		}
		*o_pdwDataLen = i_dwMaxDataLen;

		//DEBUG("*o_pdwDataLen =");
		//DEBUGDWORD(*o_pdwDataLen);

		if (byRet <= 0) {
			DEBUG("NetRecv FAILED");
			DEBUGDWORD(byRet);
			return FAIL;
		}

		//DEBUG("SUCCESSFUL");
		return SUCCESSFULL;
	} //end of LAN

	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) { //SERIAL
		BYTE byRet, bySerialPort;
		DWORD i = 0;

		switch (terminalConfig.uECRPort)
		{
		case COM1:
			bySerialPort = 0;
			break;
		case COM2:
			bySerialPort = 1;
			break;
		case COM_USB:
			bySerialPort = 11;
			break;
		}

		while (i < i_dwMaxDataLen) {
			byRet = PortRecv(bySerialPort, o_pbyData + i, 1000);
			i++;
		}
		*o_pdwDataLen = i_dwMaxDataLen;

		if (byRet != SUCCESSFULL)
			return FAIL;

		return SUCCESSFULL;
	}//end of SERIAL


	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_PAND || terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_SAMAN || terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_KICCC || terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		BYTE byRet, bySerialPort;
		DWORD i = 0;

		bySerialPort = 0;

		while (i < i_dwMaxDataLen) {
			byRet = PortRecv(bySerialPort, o_pbyData + i, 1000);
			i++;
		}
		*o_pdwDataLen = i_dwMaxDataLen;

		//DEBUG("*o_pdwDataLen =");
		//DEBUGDWORD(*o_pdwDataLen);

		if (byRet != SUCCESSFULL)
			return FAIL;

		return SUCCESSFULL;
	} //end of PAND
	return SUCCESSFULL;

}

int net_ECR_ReceiveData_(BYTE* o_pbyData , DWORD * o_pdwDataLen , DWORD i_dwMaxDataLen){
	return net_SerialReceiveData(o_pbyData,o_pdwDataLen,i_dwMaxDataLen);
}

//// End PC_POS 
int net_LanCheck(void) {
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		long state;
		if (0 != EthGet(0, 0, 0, 0, &state)) {
			return false;
		}
		if (state & 0x1) {
		}
		else
			return false;
	}
	return true;
}

