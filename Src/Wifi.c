#include "../Inc/Wifi.h"
//==================================================================================================
int wifi_openWifiModule() {
	return WifiOpen();
}
int wifi_closeWifiModule() {
	return WifiClose();
}

int wifi_scan(WifiInformation* outputWifiInformation, int numberOfWifiInformation) {
	return WifiScan(outputWifiInformation, numberOfWifiInformation);
}
int wifi_connectToWifiInformation(WifiInformation* wifiInformation, WifiParameter* wifiParameter) {
	return WifiConnect(wifiInformation, wifiParameter);
}
int wifi_getCurrentStatusOfWifiInformation(WifiInformation* outputWifiInformation) {
	return WifiCheck(outputWifiInformation);
}
int wifi_disConnectFromCurrentWifiInformation() {
	return WifiDisconnect();
}
//==================================================================================================



//===================================================================================================
int wifi_copyIPAddressFormatForWifi(unsigned char* destinationIpAddress, unsigned char* sourceIpAddress) {
	unsigned char ip[3] = { 0 };

	memset(ip, 0, sizeof(ip));
	memcpy(ip, sourceIpAddress, 3);
	destinationIpAddress[0] = atoi(ip);

	memset(ip, 0, sizeof(ip));
	memcpy(ip, sourceIpAddress + 4, 3);
	destinationIpAddress[1] = atoi(ip);

	memset(ip, 0, sizeof(ip));
	memcpy(ip, sourceIpAddress + 8, 3);
	destinationIpAddress[2] = atoi(ip);

	memset(ip, 0, sizeof(ip));
	memcpy(ip, sourceIpAddress + 12, 3);
	destinationIpAddress[3] = atoi(ip);

	return SUCCESSFULL;
}
int wifi_isConnectedWifiInformation() {
	int returnValue = false;
	returnValue = wifi_getCurrentStatusOfWifiInformation(NULL);
	//DEBUGDWORD(returnValue);
	if (returnValue != WIFI_STATUS_ERROR_NOT_OPEN) {
		return true;
	}
	return false;
}
int wifi_setWifiConnectionConfig(WifiConnectionConfig* thisWifiConnectionConfig) {
	int fRet = FAIL;

	fRet = NetDevGet(WIFI_ROUTE_NUM, terminalConfig.netSetting.wifi.localIP, terminalConfig.netSetting.wifi.subnetMask, terminalConfig.netSetting.wifi.gateWay, terminalConfig.netSetting.wifi.dns1);
	if (fRet == 0) {
		strcpy(terminalConfig.netSetting.wifi.ssid, thisWifiConnectionConfig->ssid);
		strcpy(terminalConfig.netSetting.wifi.password, thisWifiConnectionConfig->password);
		terminalConfig.netSetting.wifi.encryptedMode = thisWifiConnectionConfig->secureModeStatus;
		fRet = terminalConfig_saveFile();
	}

	if (fRet) {
		return SUCCESSFULL;
	}
	else {
		return FAIL;
	}
}
void wifi_getWifiConnectionConfig(WifiConnectionConfig* thisWifiConnectionConfig) {
	strcpy(thisWifiConnectionConfig->ssid, terminalConfig.netSetting.wifi.ssid);
	strcpy(thisWifiConnectionConfig->password, terminalConfig.netSetting.wifi.password);
	strcpy(thisWifiConnectionConfig->localIPAddress, terminalConfig.netSetting.wifi.localIP);
	strcpy(thisWifiConnectionConfig->subNetworkMask, terminalConfig.netSetting.wifi.subnetMask);
	strcpy(thisWifiConnectionConfig->gateWay, terminalConfig.netSetting.wifi.gateWay);
	strcpy(thisWifiConnectionConfig->dns1, terminalConfig.netSetting.wifi.dns1);
	thisWifiConnectionConfig->secureModeStatus = terminalConfig.netSetting.wifi.encryptedMode;
}
void wifi_resetWifiConnectionConfig(void) {
	memset((void*)&terminalConfig.netSetting.wifi.ssid, NULL, sizeof(terminalConfig.netSetting.wifi.ssid));
	memset((void*)&terminalConfig.netSetting.wifi.password, NULL, sizeof(terminalConfig.netSetting.wifi.password));
	memset((void*)&terminalConfig.netSetting.wifi.localIP, NULL, sizeof(terminalConfig.netSetting.wifi.localIP));
	memset((void*)&terminalConfig.netSetting.wifi.subnetMask, NULL, sizeof(terminalConfig.netSetting.wifi.subnetMask));
	memset((void*)&terminalConfig.netSetting.wifi.gateWay, NULL, sizeof(terminalConfig.netSetting.wifi.gateWay));
	memset((void*)&terminalConfig.netSetting.wifi.dns1, NULL, sizeof(terminalConfig.netSetting.wifi.dns1));
	terminalConfig.netSetting.wifi.encryptedMode = NULL;
}
int wifi_searchNetwork(WifiConnectionConfig *thisWifiConnectionConfig, unsigned char dhcpStatus, unsigned char *signalLevel, unsigned char firstTimeFlag, unsigned char hiddenFlag, unsigned char idleFlag) {
	int returnValue = FAIL;
	int countOfWifiInformations = 0;
	int i = 0;
	int totalPage = 0;
	int currentPage = 0;
	int pageCount = 0;
	int selectedSsidIndexByUser = 0;
	int totIndex = 0;
	unsigned char keyPressedByUser = 0;
	int gifNo = 0;

	unsigned char wifiSsid[512];
	unsigned char foundSsidByPosWifi[512];
	unsigned char wifiPassword[64];
	unsigned char enteredWifiPasswordByUser[128];



	WifiInformation wifiInformations[32];
	WifiParameter wifiParameter;
	WifiConnectionConfig newWifiConnectionConfig;
	//===============================================================================================
	memset(wifiSsid, NULL, sizeof(wifiSsid));
	memset(foundSsidByPosWifi, NULL, sizeof(foundSsidByPosWifi));
	memset(wifiPassword, NULL, sizeof(wifiPassword));
	memset(enteredWifiPasswordByUser, NULL, sizeof(enteredWifiPasswordByUser));
	memset(wifiInformations, 0, sizeof(wifiInformations));
	memset(&wifiParameter, 0, sizeof(wifiParameter));
	memset(&newWifiConnectionConfig, 0, sizeof(newWifiConnectionConfig));
	//===============================================================================================

	//screen_clear();
	display_gif_stop(0);
	//===============================================================================================
	{
		//1.open
		wifi_closeWifiModule();
		returnValue = wifi_openWifiModule();
		if (returnValue != 0) {
			showMessageBox(IDS_WARRNING, IDS_MENU2_CONNECTION_WIFI_NOT_FOUND, MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
			wifi_closeWifiModule();
			return FAIL;
		}
	}
	//===============================================================================================
	{
		//2.scan
		if (firstTimeFlag == true) {
			screen_clear();
			display_gif_stop(0);
			display_gif_stop(gifNo);
			gifNo = showMessageBox(IDS_PLEASE_WAIT, IDS_MENU2_CONNECTION_WIFI_SEARCH, NULL/*MB_LOADING*/, BOTTOM, NULL);
			returnValue = wifi_scan(wifiInformations, 32);
			if (returnValue == 0) {
				display_gif_stop(gifNo);
				showMessageBox(IDS_WARRNING, IDS_MENU2_CONNECTION_WIFI_NOT_FOUND, MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
				wifi_closeWifiModule();
				return FAIL;
			}
			countOfWifiInformations = returnValue;
		}
	}
	//===============================================================================================
	{
		//3.show wifi list and get password
		if (firstTimeFlag == true) {
			screen_clear();
			display_gif_stop(gifNo);
			display_gif_stop(0);

			if (true) {
				selectedSsidIndexByUser = 0;
				totalPage = (countOfWifiInformations + 4) / 5;
				currentPage = 0;
				timer_start(&menuTimer);
				while (!(keyPressedByUser = keyboard_getKey())) {
					if (timer_isTimedOut(&menuTimer)) {
						wifi_closeWifiModule();
						return FAIL;
					}
					if (keyPressedByUser == KEYCANCEL) {
						display_gif_stop(0);
						showMessageBox(IDS_MENU2_CAN_NOT_CONNECT_WIFI, 0, NULL/*MB_WARRNING */, BOTTOM, DIALOG_SHOW_SLEEP);
						wifi_closeWifiModule();
						return FAIL;
					}
					if ((currentPage + 1 == totalPage) && (countOfWifiInformations != 5)) {
						pageCount = countOfWifiInformations % 5;
					}
					else {
						pageCount = 5;
					}

					keyboard_clearBuffer();
					screen_clear();

					for (i = 0; i < pageCount; i++) {
						selectedSsidIndexByUser = currentPage * 5 + i;
						memset(foundSsidByPosWifi, 0, sizeof(foundSsidByPosWifi));
						if (strlen(wifiInformations[selectedSsidIndexByUser].Ssid) > 12) {
							memcpy(foundSsidByPosWifi, wifiInformations[selectedSsidIndexByUser].Ssid, 13);
							strcpy(foundSsidByPosWifi + strlen(foundSsidByPosWifi), "...");
						}
						else {
							memcpy(foundSsidByPosWifi, wifiInformations[selectedSsidIndexByUser].Ssid, strlen(wifiInformations[selectedSsidIndexByUser].Ssid));
						}


						sprintf((char*)wifiSsid, "%d-%s\n", selectedSsidIndexByUser + 1, foundSsidByPosWifi);
						screen_color_gif_stop(0);
						if (i == totIndex % 5) {
							screen_arabicFont_setReverseMode(1, 1);
							displayShowText(i, 1, (char*)wifiSsid);
							screen_arabicFont_setReverseMode(0, 1);
						}
						else {
							displayShowText(i, 1, (char*)wifiSsid);
						}
					}
					memset(foundSsidByPosWifi, NULL, sizeof(foundSsidByPosWifi));


					timer_start(&menuTimer);
					while (!timer_isTimedOut(&menuTimer)) {
						keyPressedByUser = -1;

						if (!(keyPressedByUser = keyboard_getKey())) {
							timer_createDelay(100);
							continue;
						}

						switch (keyPressedByUser) {
						case KEYDOWN:
						{
							if (totIndex < countOfWifiInformations - 1) {
								int oldTot;
								oldTot = totIndex++;
								if ((oldTot % 5 == 4 && totIndex % 5 == 0) && (currentPage < totalPage)) //totIndex > (page + 1) * pageCount
									currentPage = (currentPage + 1) % totalPage;
							}
						}
						break;

						case KEYUP:
						{
							if (totIndex > 0) {
								int oldTot;
								oldTot = totIndex--;
								if ((oldTot % 5 == 0 && totIndex % 5 == 4) && (currentPage > 0))
									currentPage = (currentPage - 1) % totalPage;
							}
						}
						break;

						case KEYENTER:
						{
							goto Continue;
						}

						case KEYCANCEL:
						{
							display_gif_stop(gifNo);
							return FAIL;
						}


						default:
						{
						}
						break;
						}
						break;
					}
					//timer_start(&menuTimer);
				}

			Continue:
				selectedSsidIndexByUser = totIndex;

				if (wifiInformations[selectedSsidIndexByUser].SecMode != WLAN_SEC_UNSEC) {
					display_gif_stop(gifNo);
					returnValue = ui_EnteWifiPass((char *)enteredWifiPasswordByUser);
					if (returnValue) {
						screen_clear();
						gifNo = showMessageBox(IDS_PLEASE_WAIT, IDS_MENU2_CONNECTING_WIFI, NULL/*MB_LOADING*/, BOTTOM, NULL);
						strcpy(wifiPassword, enteredWifiPasswordByUser);
					}
					else {
						display_gif_stop(0);
						wifi_closeWifiModule();
						return FAIL;
					}
				}
			}
		}
		else {
			strcpy(wifiInformations[selectedSsidIndexByUser].Ssid, thisWifiConnectionConfig->ssid);
			wifiInformations[selectedSsidIndexByUser].SecMode = thisWifiConnectionConfig->secureModeStatus;
			strcpy(wifiPassword, thisWifiConnectionConfig->password);
		}








		switch (dhcpStatus) {
		case STATIC_IP:
			wifiParameter.DhcpEnable = 0;
			wifi_copyIPAddressFormatForWifi((unsigned char *)wifiParameter.Ip, (unsigned char *)thisWifiConnectionConfig->localIPAddress);
			wifi_copyIPAddressFormatForWifi((unsigned char *)wifiParameter.Mask, (unsigned char *)thisWifiConnectionConfig->subNetworkMask);
			wifi_copyIPAddressFormatForWifi((unsigned char *)wifiParameter.Gate, (unsigned char *)thisWifiConnectionConfig->gateWay);
		break;

		case DHCP_IP:
			wifiParameter.DhcpEnable = 1;
			if (strcmp(newWifiConnectionConfig.subNetworkMask, "255.255.255.255") != 0) {
				strcpy(newWifiConnectionConfig.subNetworkMask, "255.255.255.255");
				DhcpStart();
			}
			if (strcmp(newWifiConnectionConfig.subNetworkMask, "255.255.255.255") == 0) {
				strcpy(newWifiConnectionConfig.subNetworkMask, "255.255.255.0");
				DhcpStop();
			}
		break;		
		}






		if (wifiInformations[selectedSsidIndexByUser].SecMode == WLAN_SEC_WEP) {
			strcpy((char *)wifiParameter.Wep.Key[wifiParameter.Wep.Idx], (char *)wifiPassword);
		}
		else if (wifiInformations[selectedSsidIndexByUser].SecMode != WLAN_SEC_UNSEC) {
			strcpy((char *)wifiParameter.Wpa, (char *)wifiPassword);
		}
	}
	//===============================================================================================





























	//=============================================================================================================================
	{
		//4.conect to  wifi
		if (!hiddenFlag) {
			screen_clear();
			gifNo = showMessageBox(IDS_PLEASE_WAIT, IDS_MENU2_CONNECTING_WIFI, NULL/*MB_LOADING*/, BOTTOM, NULL);
		}

		returnValue = wifi_connectToWifiInformation(&wifiInformations[selectedSsidIndexByUser], &wifiParameter);

		if (returnValue != SUCCESSFULL) {
			display_gif_stop(0);
			showMessageBox(IDS_MENU2_CAN_NOT_CONNECT_WIFI, 0, NULL/*MB_WARRNING*/, BOTTOM, DIALOG_SHOW_SLEEP);
			//keyboard_waitForPressingKey();
			wifi_closeWifiModule();
			return FAIL;
		}
	}
	//=============================================================================================================================
	{
		//5.check wifi signal
		while (1) {
			unsigned char userPessedKey = NONE_KEY;
			if (!idleFlag) {
				userPessedKey = keyboard_getKey();
				if (userPessedKey == KEYCANCEL) {
					display_gif_stop(0);
					showMessageBox(IDS_MENU2_CAN_NOT_CONNECT_WIFI, 0, NULL/*MB_WARRNING*/, BOTTOM, DIALOG_SHOW_SLEEP);
					//keyboard_waitForPressingKey();
					wifi_closeWifiModule();
					return FAIL;
				}
			}
			

			returnValue = wifi_getCurrentStatusOfWifiInformation(&wifiInformations[selectedSsidIndexByUser]);
			if (returnValue != 0) {
				(*signalLevel) = returnValue;
				break;
			}
		}
	}
	//=============================================================================================================================
	{
		//6.set icon
		if (returnValue == 0) {
			(*signalLevel) = 1;
		}
		screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)(*signalLevel));

		if (returnValue < 0) {
			display_gif_stop(0);
			showMessageBox(IDS_MENU2_CAN_NOT_CONNECT_WIFI, 0, NULL/*MB_WARRNING */, BOTTOM, NULL);

			timer_start(&menuTimer);
			while (!(keyboard_getKey())) {
				if (timer_isTimedOut(&menuTimer)) {
					break;
				}
				timer_createDelay(100);
				continue;
			}
			wifi_closeWifiModule();
			return FAIL;
		}

		if (idleFlag) {
			display_gif_stop(0);
			return SUCCESSFULL;
		}
	}
	//=============================================================================================================================
	{
		//7.save and set param
		{
			strcpy(thisWifiConnectionConfig->ssid, wifiInformations[selectedSsidIndexByUser].Ssid);
			strcpy(thisWifiConnectionConfig->password, wifiPassword);
			thisWifiConnectionConfig->secureModeStatus = wifiInformations[selectedSsidIndexByUser].SecMode;
		}
		{
			strcpy(newWifiConnectionConfig.ssid, wifiInformations[selectedSsidIndexByUser].Ssid);
			strcpy(newWifiConnectionConfig.password, wifiPassword);
			newWifiConnectionConfig.secureModeStatus = wifiInformations[selectedSsidIndexByUser].SecMode;
		}
		switch (dhcpStatus) {
		case STATIC_IP:
		{
			memcpy(newWifiConnectionConfig.localIPAddress, thisWifiConnectionConfig->localIPAddress, sizeof(thisWifiConnectionConfig->localIPAddress));
			memcpy(newWifiConnectionConfig.gateWay, thisWifiConnectionConfig->gateWay, sizeof(thisWifiConnectionConfig->gateWay));
			memcpy(newWifiConnectionConfig.subNetworkMask, thisWifiConnectionConfig->subNetworkMask, sizeof(thisWifiConnectionConfig->subNetworkMask));
		}
		break;
		case DHCP_IP://Dynamic Ip
		{
			memcpy(thisWifiConnectionConfig->localIPAddress, newWifiConnectionConfig.localIPAddress, sizeof(newWifiConnectionConfig.localIPAddress));
			memcpy(thisWifiConnectionConfig->gateWay, newWifiConnectionConfig.gateWay, sizeof(newWifiConnectionConfig.gateWay));
			memcpy(thisWifiConnectionConfig->subNetworkMask, newWifiConnectionConfig.dns1, sizeof(newWifiConnectionConfig.dns1));
		}
		break;
		}
		wifi_setWifiConnectionConfig(&newWifiConnectionConfig);
	}
	//=============================================================================================================================
	display_gif_stop(0);
	//=============================================================================================================================
	return SUCCESSFULL;
}
int wifi_searchWifiInIdleMode(WifiConnectionConfig *wifiConnectionConfig, unsigned char dhcpStatus, unsigned char *signalLevel, unsigned char firstTimeFlag, unsigned char hiddenFlag, unsigned char idleFlag) {
	int returnValue = FAIL;
	int countOfWifiInformations = 0;
	int i = 0;
	int totalPage = 0;
	int currentPage = 0;
	int pageCount = 0;
	int index = 0;
	int totIndex = 0;

	unsigned char keyPressedByUser = 0;

	
	unsigned char wifiSsid[512] = { 0 };
	unsigned char displayingWifiSsid[512] = { 0 };
	unsigned char wifiPassword[64] = { 0 };
	unsigned char enteredPasswordByUser[128] = { 0 };
	

	WifiInformation wifiInformations[32];
	WifiParameter wifiParameter;
	WifiConnectionConfig  thisWifiConnectionConfig;
	int gifNo = 0;

	memset(&wifiInformations, 0, sizeof(wifiInformations));
	memset(&wifiParameter, 0, sizeof(wifiParameter));
	memset(&thisWifiConnectionConfig, 0, sizeof(thisWifiConnectionConfig));

	////screen_clear();
	//screen_color_gif_stop(0);


	//1.open
	wifi_closeWifiModule();
	returnValue = wifi_openWifiModule();
	if (returnValue != 0) {
		//showMessageBox(IDS_WARRNING, IDS_MENU2_CONNECTION_WIFI_NOT_FOUND, MB_ERROR, UNKHOWN, DIALOG_SHOW_SLEEP);
		wifi_closeWifiModule();
		return FAIL;
	}

	//2.scan
	if (firstTimeFlag) {
		returnValue = wifi_scan(wifiInformations, 32);
		if (returnValue == 0) {
			wifi_closeWifiModule();
			return FAIL;
		}
		countOfWifiInformations = returnValue;
	}



	//3.show wifi list and get password	
	strcpy(wifiInformations[index].Ssid, wifiConnectionConfig->ssid);
	wifiInformations[index].SecMode = wifiConnectionConfig->secureModeStatus;
	strcpy(wifiPassword, wifiConnectionConfig->password);

	if (dhcpStatus == STATIC_IP) {
		wifiParameter.DhcpEnable = 0;
		wifi_copyIPAddressFormatForWifi((unsigned char *)wifiParameter.Ip, (unsigned char *)wifiConnectionConfig->localIPAddress);
		wifi_copyIPAddressFormatForWifi((unsigned char *)wifiParameter.Mask, (unsigned char *)wifiConnectionConfig->subNetworkMask);
		wifi_copyIPAddressFormatForWifi((unsigned char *)wifiParameter.Gate, (unsigned char *)wifiConnectionConfig->gateWay);
	}
	else if (dhcpStatus == DHCP_IP) {
		wifiParameter.DhcpEnable = 1;
		if (strcmp(thisWifiConnectionConfig.subNetworkMask, "255.255.255.255") != 0) {
			strcpy(thisWifiConnectionConfig.subNetworkMask, "255.255.255.255");
			DhcpStart();
		}
		if (strcmp(thisWifiConnectionConfig.subNetworkMask, "255.255.255.255") == 0) {
			strcpy(thisWifiConnectionConfig.subNetworkMask, "255.255.255.0");
			DhcpStop();
		}
	}

	if (wifiInformations[index].SecMode == WLAN_SEC_WEP) {
		strcpy((char *)wifiParameter.Wep.Key[wifiParameter.Wep.Idx], (char *)wifiPassword);
	}
	else if (wifiInformations[index].SecMode != WLAN_SEC_UNSEC) {
		strcpy((char *)wifiParameter.Wpa, (char *)wifiPassword);
	}

	//4.conect to  wifi
	returnValue = wifi_connectToWifiInformation(&wifiInformations[index], &wifiParameter);
	if (returnValue != SUCCESSFULL) {
		wifi_closeWifiModule();
		return FAIL;
	}

	//5.check wifi signal
	returnValue = wifi_getCurrentStatusOfWifiInformation(&wifiInformations[index]);

	//6.set icon
	switch (returnValue) {
	case WIFI_SIGNAL_STRENGTH_IS_LESS_THAN_NEGATIVE_80_DB:
		screen_icon_set(SCREEN_ICON_WIFI, WIFI_SIGNAL_STRENGTH_IS_LESS_THAN_NEGATIVE_80_DB);
		break;
	case WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_80DB_AND_LESS_THAN_NEGATIVE_60_DB:
		screen_icon_set(SCREEN_ICON_WIFI, WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_80DB_AND_LESS_THAN_NEGATIVE_60_DB);
		break;
	case WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_60DB:
		screen_icon_set(SCREEN_ICON_WIFI, WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_60DB);
		break;
	default:
		screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
		break;
	}



	//6.set icon
	if (returnValue < 0) {
		wifi_closeWifiModule();
		return FAIL;
	}

	if (idleFlag) {
		return SUCCESSFULL;
	}


	//7.save and set param
	strcpy(wifiConnectionConfig->ssid, wifiInformations[index].Ssid);
	strcpy(wifiConnectionConfig->password, wifiPassword);
	wifiConnectionConfig->secureModeStatus = wifiInformations[index].SecMode;

	strcpy(thisWifiConnectionConfig.ssid, wifiInformations[index].Ssid);
	strcpy(thisWifiConnectionConfig.password, wifiPassword);
	thisWifiConnectionConfig.secureModeStatus = wifiInformations[index].SecMode;


	if (dhcpStatus == STATIC_IP) {
		memcpy(thisWifiConnectionConfig.localIPAddress, wifiConnectionConfig->localIPAddress, sizeof(wifiConnectionConfig->localIPAddress));
		memcpy(thisWifiConnectionConfig.gateWay, wifiConnectionConfig->gateWay, sizeof(wifiConnectionConfig->gateWay));
		memcpy(thisWifiConnectionConfig.subNetworkMask, wifiConnectionConfig->subNetworkMask, sizeof(wifiConnectionConfig->subNetworkMask));
	}
	else if (dhcpStatus == DHCP_IP) {
		memcpy(wifiConnectionConfig->localIPAddress,	thisWifiConnectionConfig.localIPAddress,	sizeof(thisWifiConnectionConfig.localIPAddress));
		memcpy(wifiConnectionConfig->gateWay,			thisWifiConnectionConfig.gateWay,			sizeof(thisWifiConnectionConfig.gateWay));
		memcpy(wifiConnectionConfig->subNetworkMask,	thisWifiConnectionConfig.dns1,				sizeof(thisWifiConnectionConfig.dns1));
	}
	wifi_setWifiConnectionConfig(&thisWifiConnectionConfig);
	return SUCCESSFULL;
}
int wifi_closeWifi(void) {
	int iRet = FAIL;

	if (wifi_isConnectedWifiInformation()) {
		iRet = wifi_disConnectFromCurrentWifiInformation();
		wifi_closeWifiModule();
	}
	return iRet;
}
int wifi_isEstablishedNetwork(void) {
	unsigned char isSuccessefull = FAIL;
	char result;
	WifiConnectionConfig wifiConnectionConfig;
	WifiInformation wifiInformation;
	
	memset((void *)&wifiConnectionConfig, 0, sizeof(wifiConnectionConfig));
	memset((void *)&wifiInformation, 0, sizeof(wifiInformation));
	//==================================================================================================================
	screen_icon_set(SCREEN_ICON_WIFI, (unsigned char)SCREEN_ICON_DISABLE);
	//==================================================================================================================
	wifi_getWifiConnectionConfig(&wifiConnectionConfig);
	strcpy(wifiInformation.Ssid, wifiConnectionConfig.ssid);
	result = wifi_getCurrentStatusOfWifiInformation(&wifiInformation);

	switch (result) {
	case WIFI_SIGNAL_STRENGTH_IS_LESS_THAN_NEGATIVE_80_DB:
		screen_icon_set(SCREEN_ICON_WIFI, WIFI_SIGNAL_STRENGTH_IS_LESS_THAN_NEGATIVE_80_DB);
		isSuccessefull = true;
		break;
	case WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_80DB_AND_LESS_THAN_NEGATIVE_60_DB:
		screen_icon_set(SCREEN_ICON_WIFI, WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_80DB_AND_LESS_THAN_NEGATIVE_60_DB);
		isSuccessefull = true;
		break;
	case WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_60DB:
		screen_icon_set(SCREEN_ICON_WIFI, WIFI_SIGNAL_STRENGTH_IS_MORE_THAN_NEGATIVE_60DB);
		isSuccessefull = true;
		break;
	default:
		screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);

		//Khata ra bargardan

		isSuccessefull = false;
		break;
	}
	//==================================================================================================================
	return isSuccessefull;
}
int wifi_powerOnWifi(unsigned char hiddenFlag, unsigned char searchFlag, unsigned char idleFalg) {


	int result = FAIL;
	int gifNo = 0;
	unsigned char signalLevel = 0;
	WifiConnectionConfig wifiConnectionConfig;
	WifiInformation wifiInformation;
	//===============================================================================================
	memset((void *)&wifiConnectionConfig, NULL, sizeof(wifiConnectionConfig));
	memset((void *)&wifiInformation, NULL, sizeof(wifiInformation));
	//===============================================================================================
	wifi_getWifiConnectionConfig(&wifiConnectionConfig);
	strcpy(wifiInformation.Ssid, wifiConnectionConfig.ssid);
	//===============================================================================================
	if (strlen(wifiInformation.Ssid) == 0 && searchFlag == false) {
		display_gif_stop(gifNo);
		return result;
	} //else {
	//===============================================================================================
	screen_clear();
	gifNo = showMessageBox(IDS_PLEASE_WAIT, IDS_MENU2_CONNECTING_WIFI, NULL/*MB_LOADING*/, BOTTOM, NULL);

	//for first time
	if (strlen(wifiInformation.Ssid) == 0) {
		result = wifi_searchNetwork(&wifiConnectionConfig, terminalConfig.netSetting.wifi.dhcpFlag, &signalLevel, true, hiddenFlag, idleFalg);
	}
	else {
		result = wifi_searchNetwork(&wifiConnectionConfig, terminalConfig.netSetting.wifi.dhcpFlag, &signalLevel, false, hiddenFlag, idleFalg);
	}
	display_gif_stop(gifNo);
	//}
	
	//===============================================================================================
	return result;
}
int wifi_initializeWifi(unsigned char searchFLag, unsigned char idleFlag) {
	int iRet = FAIL;
	iRet = wifi_powerOnWifi(true, searchFLag, idleFlag);
	return iRet;
}
int wifi_refreshWifi(unsigned char mustBeSearched, unsigned char isInIdleMode) {
	int iRet = FAIL;
	unsigned char sigLevel = 0;
	WifiConnectionConfig wifiConnectionConfig;
	WifiInformation wifiInformation;
	int gifNo = 0;

	memset((void *)&wifiConnectionConfig, 0, sizeof(WifiConnectionConfig));
	memset((void *)&wifiInformation, 0, sizeof(WifiInformation));

	wifi_getWifiConnectionConfig(&wifiConnectionConfig);
	strcpy(wifiInformation.Ssid, wifiConnectionConfig.ssid);
	if (strlen(wifiInformation.Ssid) == 0 && mustBeSearched == false) {
		//screen_color_gif_stop(gifNo);
		return FAIL;
	}

	if (strlen(wifiInformation.Ssid) == 0) {
		iRet = wifi_searchWifiInIdleMode(&wifiConnectionConfig, terminalConfig.netSetting.wifi.dhcpFlag, &sigLevel, true, true, false);
	}
	else {
		iRet = wifi_searchWifiInIdleMode(&wifiConnectionConfig, terminalConfig.netSetting.wifi.dhcpFlag, &sigLevel, false, true, false);
	}
	return iRet;
}


