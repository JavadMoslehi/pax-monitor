
#include "../Inc/Common.h"
#include "../Inc/ECR.h"
#include "../Inc/Display.h"
#include "../Inc/net.h"
//======================================================================================================

//======================================================================================================
int _netConnect2Management = 0;
int _netTempDial = 0;

//======================================================================================================
//main function
int mdm_dial_1() {
	LOG_DBG(LOG_MOD_NET, "mdm_dial() 1");
	unsigned char ucRet = 0x0a;

	char szTel[32] = { 0 };
	memset(szTel, 0, sizeof(szTel));
	COMM_PARA para = { 0 };

	memset(&para, 0, sizeof(para));
	if (_netConnect2Management) {
		if (*m_managementCenter.transactionTelephone) {
			LOG_DBG(LOG_MOD_NET, "mdm_dial() 2");
			sprintf(szTel, "%s%s.", m_managementCenter.managementCode, m_managementCenter.transactionTelephone);
		}
		else {
			LOG_DBG(LOG_MOD_NET, "mdm_dial() 3");
			return false;
		}
	}
	else {
		if (*(terminalConfig.netSetting.hdlc.telephoneNumber1) && *(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			LOG_DBG(LOG_MOD_NET, "mdm_dial() 4");
			sprintf(szTel, "%s;%s.", terminalConfig.netSetting.hdlc.telephoneNumber1, terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber1)) {
			LOG_DBG(LOG_MOD_NET, "mdm_dial() 5");
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber1);
		}
		else if (*(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
			LOG_DBG(LOG_MOD_NET, "mdm_dial() 6");
			sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber2);
		}
		else {
			LOG_DBG(LOG_MOD_NET, "mdm_dial() 7");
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
		LOG_DBG(LOG_MOD_NET, "mdm_dial() 8, ucRet: %hhd", ucRet);
		if (ucRet == 0 || ucRet == 0x0a) {
			LOG_DBG(LOG_MOD_NET, "mdm_dial() 9");
			timer_createDelay(100);
			ucRet = ModemCheck();
			LOG_DBG(LOG_MOD_NET, "mdm_dial() 9, ModemDial: %hhx", ucRet);
			//return (ucRet == 0 || ucRet == 0x0a);
			if (ucRet == 0) {
				LOG_DBG(LOG_MOD_NET, "mdm_dial() 10");
				return true;
			}
		}
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
	LOG_DBG(LOG_MOD_NET, "mdm_dial() 14, ucRet: %hhx", ucRet);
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
	LOG_DBG(LOG_MOD_NET, "mdm_dial() 1,ucRet: %hhx", ucRet);

	if (ucRet == 0 || ucRet == 0x0a) {
		timer_createDelay(100);
		ucRet = ModemCheck();
		LOG_DBG(LOG_MOD_NET, "mdm_dial() 2,ucRet: %hhx", ucRet);
		return (ucRet == 0 || ucRet == 0x0a);
	}
	LOG_DBG(LOG_MOD_NET, "mdm_dial() 3,");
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
		LOG_DBG(LOG_MOD_NET, "ModemDial%02X", (unsigned int)(unsigned char)(ucRet));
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
	LOG_DBG(LOG_MOD_NET, "ModemDial() ucRet: %hhx", ucRet);



	if (ucRet == 0 || ucRet == 0x0a) {
		timer_createDelay(100);
		ucRet = ModemCheck();
		LOG_DBG(LOG_MOD_NET, "ModemCheck() ucRet: %hhx", ucRet);
		return (ucRet == 0 || ucRet == 0x0a);

	}
	LOG_DBG(LOG_MOD_NET, "ucRet: %hhx", ucRet);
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
	LOG_DBG(LOG_MOD_NET, "mdm_hangup() 1");
	OnHook();
}
//====================================================================================================================
int net_init(void) {
	switch (terminalConfig_getConnectionType()) {
	case CONNECTION_TYPE_GPRS: {
		return wl_Init("");		
		//return  (0 == wl_Init(""));
	} break;
	case CONNECTION_TYPE_WIFI:{
		return wifi_initializeWifi(true, false);
	}
	break;
	case CONNECTION_TYPE_HDLC:{
		return true;
	} break;
	case CONNECTION_TYPE_LAN:{
		int ret;
		bool bDhcp = (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0);
		if (bDhcp) {
			if ((ret = DhcpStart()) < 0) {
				return false;
			}
		}
		else {
			DhcpStop();
			if ((ret = EthSet(terminalConfig.netSetting.lan.localIP,
				terminalConfig.netSetting.lan.subNetworkMask, 
				terminalConfig.netSetting.lan.broadcastIpAddress, 0)) != 0) {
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
	LOG_DBG(LOG_MOD_NET, "net_preconnect() 1");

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
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 2");
		break;
	}
		if (bChangeConnection == false) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 3");
		TryCount = 1;
	}
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS && g_simCard == false) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 4");
		return false;
	}
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 5");
		mdm_hangup();
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 6");
		return mdm_dial();
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 7");
		long state;
		if (0 != EthGet(0, 0, 0, 0, &state)) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 8");
			bres = false;
			return false;
			//goto end;
		}
		if (state & 0x1) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 9");
			;
		}
		else {
			//DEBUG("Eth Link Failed.");
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 10");
			bres = false;
			//goto end;
			return false;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 11");
		int fRet = -1;
		RouteSetDefault(WIFI_ROUTE_NUM);//danger
		fRet = wifi_isEstablishedNetwork();
		if (fRet != SUCCESSFULL) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 12");
			if (wifi_initializeWifi(false, false) == 0) {
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 13");
				return true;
			}
			else {
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 14");
				int ret = -1;
				ret = cust_ChangeAutoConnectionType(false, TryCount);
				if (ret != 1) {
					LOG_DBG(LOG_MOD_NET, "net_preconnect() 15");
					return false;
				}
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 16");
				return true;
			}
		}
		else {
			//bres = false;
			//goto end;danger
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 17");
			return true;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		int ret = -1;
		RouteSetDefault(GPRS_ROUTE_NUM);//danger
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 18");
		if (terminalConfig_getAutoChangeConnectionTypeStatus() == true) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 19");
			while ((ret = WlPppCheck()) == 1) {
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 20");
				timer_createDelay(100);
			}

			if (ret == 0) {
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 21");
				return true;
			}
			else {
				int ret = -1;
				ret = cust_ChangeAutoConnectionType(false, TryCount);
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 22");
				if (ret == -1) {
					LOG_DBG(LOG_MOD_NET, "net_preconnect() 23");
					return  false;
				}
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 24");
				return true;
			}
		}
		else {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 25");
			return true;
		}
	}
	//else
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
	//	return false;
	else {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 26");
		return true;
	}
	//danger

//end:
	if (bres == false) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 27");
		bres = mdm_dial();
		if (bres) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 28");
			_netTempDial = true;
		}
	}
	LOG_DBG(LOG_MOD_NET, "net_preconnect() 29, bres: %d", bres);
	return bres;
}


int net_preconnect(bool bChangeConnection) {
	LOG_DBG(LOG_MOD_NET, "net_preconnect() 1");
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
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 2");
		break;
	}
	if (bChangeConnection == false) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 3");
		TryCount = 1;
	}
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS && g_simCard == false) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 4");
		return false;
	}
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 5");
		mdm_hangup();
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 6");
		return mdm_dial();
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 7");
		long state;
		if (0 != EthGet(0, 0, 0, 0, &state)) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 8");
			bres = false;
			return false;
			//goto end;
		}
		if (state & 0x1) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 9");
			;
		}
		else {
			//DEBUG("Eth Link Failed.");
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 10");
			bres = false;
			//goto end;
			return false;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 11");
		int fRet = -1;
		RouteSetDefault(WIFI_ROUTE_NUM);//danger
		fRet = wifi_isEstablishedNetwork();
		if (fRet <= 0) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 12");
			if (wifi_initializeWifi(false, false) == 0) {
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 13");
				return true;
			}
			else {
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 14");
				int ret = -1;
				ret = cust_ChangeAutoConnectionType(false, TryCount);
				if (ret != 1) {
					LOG_DBG(LOG_MOD_NET, "net_preconnect() 15");
					return false;
				}
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 16");
				return true;
			}
		}
		else {
			//bres = false;
			//goto end;danger
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 17");
			return true;
		}
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		int ret = RouteSetDefault(GPRS_ROUTE_NUM);//danger
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 18, ret: %d", ret);
		if (terminalConfig_getAutoChangeConnectionTypeStatus() == true) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 19");
			while ((ret = WlPppCheck()) == 1) {
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 20");
				timer_createDelay(100);
			}

			if (ret == 0) {
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 21");
				return true;
			}
			else {
				ret = cust_ChangeAutoConnectionType(false, TryCount);
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 22ret: %d", ret);
				if (ret == -1) {
					LOG_DBG(LOG_MOD_NET, "net_preconnect() 23");
					return  false;
				}
				LOG_DBG(LOG_MOD_NET, "net_preconnect() 24");
				return true;
			}
		}
		else {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 25");
			return true;
		}
	}
	//else
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
	//	return false;
	else {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 26");
		return true;
	}
	//danger

//end:
	if (bres == false) {
		LOG_DBG(LOG_MOD_NET, "net_preconnect() 27");
		bres = mdm_dial();
		if (bres) {
			LOG_DBG(LOG_MOD_NET, "net_preconnect() 28");
			_netTempDial = true;
		}
	}
	LOG_DBG(LOG_MOD_NET, "net_preconnect() 29, bres: %d", bres);
	return bres;
}

//main function
int net_connect(void) {
	LOG_DBG(LOG_MOD_NET, "net_connect() 1");
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS && g_simCard == false) {
		LOG_DBG(LOG_MOD_NET, "net_connect() 2");
		return false;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
		||
		terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		LOG_DBG(LOG_MOD_NET, "net_connect() 3");
		return (0 == wl_Connect());
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
		LOG_DBG(LOG_MOD_NET, "net_connect() 4");
		unsigned char ucRet;
		int tries = 0;
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_CONNECTING_DATA1, IDS_COM_CONNECTING_DATA2);
		
		while (tries++ < 600) {
			ucRet = ModemCheck();
			LOG_DBG(LOG_MOD_NET, "net_connect() 5, ucRet: %hhx", ucRet);
			if (ucRet == 0x0a) {
				LOG_DBG(LOG_MOD_NET, "net_connect() 6");
				timer_createDelay(100);
				continue;
			}
			LOG_DBG(LOG_MOD_NET, "net_connect() 7");
			break;
		}
		LOG_DBG(LOG_MOD_NET, "net_connect() 8, ucRet: %hhx", ucRet);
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
		const char* dstIp = _netConnect2Management ? m_managementCenter.transactionIp : terminalConfig.netSetting.lan.hostIP;
		unsigned short dstPort = _netConnect2Management ? (unsigned short)atoi(m_managementCenter.transactionPort) : terminalConfig.netSetting.lan.hostPort;
		NetTransportProto proto = terminalConfig_getSslStatus() ? NET_PROTO_SSL : NET_PROTO_TCP;
		if (net_connectEndpoint(dstIp, dstPort, proto, true, _netConnect2Management != 0) != 0) {
			return false;
		}
	}
	LOG_DBG(LOG_MOD_NET, "net_connect() 23");
	/*else
	{
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
		return 0;
	}*/
	return true;
}




int net_connectTcp(const char* ip, unsigned short port, bool bindLanIf) {
	NET_SOCKADDR saddr;
	int ret;

	if (!ip || ip[0] == '\0' || port == 0) {
		LOG_ERR(LOG_MOD_NET, "TCP invalid endpoint: ip='%s' port=%u", ip ? ip : "", (unsigned int)port);
		return -1;
	}
	LOG_INFO(LOG_MOD_NET, "TCP connecting to %s:%u (bindLan=%d)", ip, (unsigned int)port, bindLanIf ? 1 : 0);
	memset(&saddr, 0, sizeof(saddr));
	if ((ret = SockAddrSet(&saddr, (char*)ip, (unsigned short)port)) != 0) {
		LOG_ERR(LOG_MOD_NET, "SockAddrSet failed: ret=%d", ret);
		return ret;
	}
	if ((_netSock = NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0)) < 0) {
		LOG_ERR(LOG_MOD_NET, "NetSocket failed: ret=%d", _netSock);
		return _netSock;
	}
	if (bindLanIf) {
		if ((ret = Netioctl(_netSock, CMD_IF_SET, 0)) < 0) {
			LOG_ERR(LOG_MOD_NET, "Netioctl(CMD_IF_SET, 0) failed: ret=%d", ret);
			NetCloseSocket(_netSock);
			_netSock = -1;
			return ret;
		}
	} else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		char wIp[20] = { 0 }, wMask[20] = { 0 }, wGw[20] = { 0 }, wDns[20] = { 0 };
		int rRoute = RouteSetDefault(WIFI_ROUTE_NUM);
		int rDev = NetDevGet(WIFI_ROUTE_NUM, wIp, wMask, wGw, wDns);
		int rPingGw = (wGw[0] != '\0') ? NetPing(wGw, 3000, 32) : -99;
		int rPingSrv = NetPing((char*)ip, 3000, 32);
		LOG_INFO(LOG_MOD_WIFI, "WiFi net: route=%d dev=%d ip=%s gw=%s pingGw=%d pingSrv=%d",
		         rRoute, rDev, wIp, wGw, rPingGw, rPingSrv);
	}
	ret = NetConnect(_netSock, &saddr, sizeof(saddr));
	if (ret != 0) {
		if (!bindLanIf && (ret == NET_ERR_ISCONN || ret == -16)) {
			LOG_INFO(LOG_MOD_NET, "TCP already connected (ret=%d, sock=%d)", ret, _netSock);
			return 0;
		}
		LOG_ERR(LOG_MOD_NET, "NetConnect(%s:%u) failed: ret=%d", ip, (unsigned int)port, ret);
		NetCloseSocket(_netSock);
		_netSock = -1;
		return ret;
	}
	LOG_INFO(LOG_MOD_NET, "TCP connected OK (sock=%d)", _netSock);
	return 0;
}

int net_connectSsl(const char* ip, unsigned short port, bool initSsl) {
	int sret;
	if (!ip || ip[0] == '\0' || port == 0) {
		LOG_ERR(LOG_MOD_SSL, "SSL invalid endpoint: ip='%s' port=%u", ip ? ip : "", (unsigned int)port);
		return -1;
	}
	if (initSsl) {
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
		ssl_Init();
	}
	LOG_INFO(LOG_MOD_SSL, "SSL connecting to %s:%u", ip, (unsigned int)port);
	sret = ssl_Connect((char*)ip, (short)port);
	if (sret < 0) {
		LOG_ERR(LOG_MOD_SSL, "ssl_Connect(%s:%u) failed: ret=%d", ip, (unsigned int)port, sret);
		return -1;
	}
	LOG_INFO(LOG_MOD_SSL, "SSL connected OK (handle=%d)", handleOfSslSocket);
	return 0;
}

int net_connectEndpoint(const char* ip, unsigned short port, NetTransportProto proto,
                        bool bindLanIf, bool initSsl) {
	LOG_INFO(LOG_MOD_NET, "Endpoint %s:%u proto=%s", ip ? ip : "", (unsigned int)port,
	         (proto == NET_PROTO_SSL) ? "SSL" : "TCP");
	if (proto == NET_PROTO_SSL) {
		return net_connectSsl(ip, port, initSsl);
	}
	return net_connectTcp(ip, port, bindLanIf);
}

int net_sendRaw(int sock, NetTransportProto proto, const unsigned char* data, int len) {
	int sent = 0;
	if (!data || len <= 0) {
		return -1;
	}
	if (proto == NET_PROTO_SSL) {
		int r = ssl_Send((char*)data, len);
		if (r < 0) {
			LOG_ERR(LOG_MOD_SSL, "ssl_Send failed: ret=%d len=%d", r, len);
			return r;
		}
		return len;
	}
	while (sent < len) {
		int r = NetSend(sock, (char*)(data + sent), len - sent, 0);
		if (r <= 0) {
			LOG_ERR(LOG_MOD_NET, "NetSend failed: r=%d sent=%d/%d", r, sent, len);
			return (r < 0) ? r : -1;
		}
		sent += r;
	}
	return sent;
}

int net_recvRaw(int sock, NetTransportProto proto, unsigned char* buf, int maxBuf) {
	if (!buf || maxBuf <= 0) {
		return -1;
	}
	if (proto == NET_PROTO_SSL) {
		return ssl_Recv((char*)buf, maxBuf);
	}
	return NetRecv(sock, (char*)buf, maxBuf, 0);
}

int net_sendFramed(int sock, NetTransportProto proto, const unsigned char* payload, int payloadLen) {
	unsigned char frame[1024];
	int totalLen = payloadLen + 2;
	if (!payload || payloadLen <= 0 || totalLen > (int)sizeof(frame)) {
		LOG_ERR(LOG_MOD_NET, "Invalid framed send len=%d", payloadLen);
		return -1;
	}
	frame[0] = (unsigned char)((payloadLen >> 8) & 0xFF);
	frame[1] = (unsigned char)(payloadLen & 0xFF);
	memcpy(frame + 2, payload, (size_t)payloadLen);
	if (net_sendRaw(sock, proto, frame, totalLen) < 0) {
		return -1;
	}
	LOG_INFO(LOG_MOD_NET, "%s send framed OK: %d bytes (payload=%d)",
	         (proto == NET_PROTO_SSL) ? "SSL" : "TCP", totalLen, payloadLen);
	return totalLen;
}

int net_recvFramedTcp(int sock, unsigned char* buf, int maxBuf) {
	int got = 0;
	int r;
	int expected;

	if (!buf || maxBuf < 3) {
		return -1;
	}
	while (got < 2) {
		r = NetRecv(sock, (char*)(buf + got), 2 - got, 0);
		if (r <= 0) {
			LOG_ERR(LOG_MOD_NET, "TCP recv len header failed: r=%d got=%d", r, got);
			return (r < 0) ? r : -1;
		}
		got += r;
	}
	expected = (((int)buf[0]) << 8) | (int)buf[1];
	if (expected <= 0 || (expected + 2) > maxBuf) {
		LOG_ERR(LOG_MOD_NET, "TCP invalid frame length: expected=%d max=%d", expected, maxBuf);
		return -1;
	}
	while (got < (expected + 2)) {
		r = NetRecv(sock, (char*)(buf + got), (expected + 2) - got, 0);
		if (r <= 0) {
			LOG_ERR(LOG_MOD_NET, "TCP recv body failed: r=%d got=%d/%d", r, got, expected + 2);
			return (r < 0) ? r : -1;
		}
		got += r;
	}
	LOG_INFO(LOG_MOD_NET, "TCP recv framed OK: %d bytes (payload=%d)", got, expected);
	return got;
}

int net_recvFramed(int sock, NetTransportProto proto, unsigned char* buf, int maxBuf) {
	if (proto == NET_PROTO_SSL) {
		int r = ssl_Recv((char*)buf, maxBuf);
		if (r < 0) {
			LOG_ERR(LOG_MOD_SSL, "SSL recv framed failed: ret=%d", r);
			return r;
		}
		return r;
	}
	return net_recvFramedTcp(sock, buf, maxBuf);
}

int eth_send(Transaction* pti, int flag_ShowTitle) {
	Iso8583Message iso8583Message;
	unsigned char sendingBuffer[1024];
	unsigned char recievingBuffer[1024];
	int ret;
	//==============================================================================================
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
	LOG_DBG(LOG_MOD_NET, "eth_send() 1");
#endif
	iso8583Message_initialize(&iso8583Message, sendingBuffer + 2, sizeof(sendingBuffer) - 2);
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
	LOG_DBG(LOG_MOD_NET, "eth_send() 2");
#endif
	//==============================================================================================
	if ((ret = iso8583Message_packMessage(&iso8583Message, pti)) < 0) {
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		LOG_DBG(LOG_MOD_NET, "eth_send() 3");
#endif
		return false;
	}




	sendingBuffer[0] = ((char *)&iso8583Message.currentPosition)[1];
	sendingBuffer[1] = ((char *)&iso8583Message.currentPosition)[0];



	if (terminalConfig_getSslStatus()) {
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		LOG_DBG(LOG_MOD_NET, "eth_send() 4");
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
			LOG_DBG(LOG_MOD_NET, "eth_send() 5");
#endif
			return false;
		}
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		LOG_DBG(LOG_MOD_NET, "eth_send() 6");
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
		LOG_DBG(LOG_MOD_NET, "eth_send() 7");
#endif
		if (0 > (ret = ssl_Recv((char*)recievingBuffer, sizeof(recievingBuffer)))) {
			pti->communicationError = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
			LOG_DBG(LOG_MOD_NET, "eth_send() 8");
#endif
			return false;
		}
	}
	else {

#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		LOG_DBG(LOG_MOD_NET, "eth_send() 9");
#endif
		if (flag_ShowTitle) {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_SEND_DATA1, IDS_COM_SEND_DATA2);
		}

		if (0 > NetSend(_netSock, (char*)sendingBuffer, iso8583Message.currentPosition + 2, 0)) {

#ifdef DEBUG_LEVEL_ON_NET_ETHENET
			LOG_DBG(LOG_MOD_NET, "eth_send() 10");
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
			LOG_DBG(LOG_MOD_NET, "eth_send() 11");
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
		if (0 > (ret = net_recvFramedTcp(_netSock, recievingBuffer, sizeof(recievingBuffer)))) {
			pti->communicationError = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
			LOG_DBG(LOG_MOD_NET, "eth_send() 12");
#endif
			return false;
		}
	}

	pti->communicationError = 0;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
	LOG_DBG(LOG_MOD_NET, "eth_send() 13");
#endif
	iso8583Message_reset(&iso8583Message);
	((char*)&iso8583Message.currentPosition)[1] = recievingBuffer[0];
	((char*)&iso8583Message.currentPosition)[0] = recievingBuffer[1];
	

	if (iso8583Message.currentPosition > 1000) {
		pti->communicationError = COMM_ERR_NOTIMPLEMENTED;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		LOG_DBG(LOG_MOD_NET, "eth_send() 14");
#endif
		return false;
	}

	memcpy(iso8583Message.data, (recievingBuffer + 2), iso8583Message.currentPosition);

	if ((ret = iso8583Message_unpackMessage(iso8583Message.data, iso8583Message.currentPosition, pti)) < 0) {
		pti->communicationError = COMM_ERR_BADFORMAT;
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
		LOG_DBG(LOG_MOD_NET, "eth_send() 15");
#endif
		return false;
	}
#ifdef DEBUG_LEVEL_ON_NET_ETHENET
	LOG_DBG(LOG_MOD_NET, "eth_send() 16");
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
	LOG_DBG(LOG_MOD_NET, "net_disconnect() 1");
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
		LOG_DBG(LOG_MOD_NET, "net_disconnect() 2");
		//TODO: Added by Moslehi for close
		OnHook();
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		LOG_DBG(LOG_MOD_NET, "net_disconnect() 3");
		wl_Disconnect();
	}
	else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
		LOG_DBG(LOG_MOD_NET, "net_disconnect() 4");
		wl_Disconnect();
		/*if (terminalConfig.sslStatus || _netConnect2Management) {
			DEBUG("here1");
			ssl_disconnect();
		} else if (_netSock >= 0) {
			NetCloseSocket(_netSock);
			_netSock = -1;
		}*/
	}
	LOG_DBG(LOG_MOD_NET, "net_disconnect() 5");
}

void net_postDisconnect(void) {
	LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 1");
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
		LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 2");
		unsigned char ucRet;
		if (0 != (ucRet = ModemReset())) {
			LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 3");
			//DEBUGDWORD(ucRet);
		}
		LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 4");
		mdm_hangup();
		_netTempDial = 0;
	}
	LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 5");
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

		switch (terminalConfig.uECRPort){
		case COM1:bySerialPort = 0;break;
		case COM2:bySerialPort = 1;break;
		case COM_USB:bySerialPort = 11;break;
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


	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_PAND 
		|| terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_SAMAN
		|| terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_KICCC
		|| terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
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

/* ==========================================================================
 * Generic network_i vtable adapter (TCP + SSL, zero Transaction dependency)
 * ========================================================================== */
static int32_t net_if_init(void)                      { return (int32_t)net_init(); }
static int32_t net_if_preconnect(bool allow_fallback) { return (int32_t)net_preconnect(allow_fallback); }
static int32_t net_if_connect(void)                   { return (int32_t)net_connect(); }
static void    net_if_disconnect(void)                { net_disconnect(); }
static void    net_if_cleanup(void)                   { net_cleanup(); }

static int32_t net_if_connect_tcp(const char *ip, uint16_t port, bool bind_lan) {
    return (int32_t)net_connectTcp(ip, (unsigned short)port, bind_lan);
}
static int32_t net_if_connect_ssl(const char *ip, uint16_t port, bool init_ssl) {
    return (int32_t)net_connectSsl(ip, (unsigned short)port, init_ssl);
}
static int32_t net_if_connect_endpoint(const char *ip, uint16_t port, NetTransportProto proto,
                                       bool bind_lan, bool init_ssl) {
    return (int32_t)net_connectEndpoint(ip, (unsigned short)port, proto, bind_lan, init_ssl);
}
static int32_t net_if_send_raw(net_socket_t sock, NetTransportProto proto, const uint8_t *data, int32_t len) {
    return (int32_t)net_sendRaw((int)sock, proto, (const unsigned char *)data, (int)len);
}
static int32_t net_if_recv_raw(net_socket_t sock, NetTransportProto proto, uint8_t *buf, int32_t max_buf) {
    return (int32_t)net_recvRaw((int)sock, proto, (unsigned char *)buf, (int)max_buf);
}
static int32_t net_if_send_framed(net_socket_t sock, NetTransportProto proto, const uint8_t *payload, int32_t len) {
    return (int32_t)net_sendFramed((int)sock, proto, (const unsigned char *)payload, (int)len);
}
static int32_t net_if_recv_framed(net_socket_t sock, NetTransportProto proto, uint8_t *buf, int32_t max_buf) {
    return (int32_t)net_recvFramed((int)sock, proto, (unsigned char *)buf, (int)max_buf);
}

static const network_i s_network_iface = {
    net_if_init,
    net_if_preconnect,
    net_if_connect,
    net_if_disconnect,
    net_if_cleanup,
    net_if_connect_tcp,
    net_if_connect_ssl,
    net_if_connect_endpoint,
    net_if_send_raw,
    net_if_recv_raw,
    net_if_send_framed,
    net_if_recv_framed
};

const network_i *network_get_interface(void) {
    return &s_network_iface;
}
