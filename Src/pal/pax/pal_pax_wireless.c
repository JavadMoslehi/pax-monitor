
#include "Common.h"
#include "pal/pal_timer.h"
//#include <posapi.h>
#include "ssl.h"
#include "net.h"
#include "Utility.h"

int _netSock = -1;

int wl_Init(const char* sSIMPIN) {
	int ret;
	g_simCard = true;

	WlPppLogout();
	WlSelSim(0);

	LOG_INFO(LOG_MOD_GPRS, "WlInit start (apn='%s')", terminalConfig.netSetting.gprs.apn);
	ret = WlInit((unsigned char*)sSIMPIN);
	LOG_INFO(LOG_MOD_GPRS, "WlInit ret=%d", ret);
	if (ret != 0) {
		display_gif_stop(0);
		if (ret == -212) { /* already initialized */
			ret = 0;
		}
		else if (ret == -209) {
			LOG_ERR(LOG_MOD_GPRS, "No SIM card detected (ret=-209) -> g_simCard=false");
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_ERROR_NO_SIMCARD_1, IDS_ERROR_NO_SIMCARD_2, IDS_ERROR_NO_SIMCARD_3);
			g_simCard = false;
			return -1;
		}
		else {
			LOG_ERR(LOG_MOD_GPRS, "WlInit failed: ret=%d", ret);
			return -1;
		}
	}
	ret = WlPppLogin((unsigned char*)terminalConfig.netSetting.gprs.apn, 0, 0, 0x01, -1, 10000);
	LOG_INFO(LOG_MOD_GPRS, "WlPppLogin(apn='%s') ret=%d", terminalConfig.netSetting.gprs.apn, ret);
	if (ret != 0) {
		if (ret == -13) { /* timeout: continue async */
			return 0;
		}
		LOG_ERR(LOG_MOD_GPRS, "WlPppLogin failed: ret=%d", ret);
		return -1;
	}
	return 0;
}

#include "FontManagement.h"

bool wl_Check(void) {
	int ret;

	while (1 == (ret = WlPppCheck())) {
		timer_createDelay(100);
	}

	if (ret < 0) {
		if (ret == -202) {
			char buffer[64];
			screen_clear();
			strcpy(buffer, "\xa2\xaa\xf7\x20\x90\xa2\xfe\x95\x20\xf6\x97\xf7\x8d");
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
			screen_showStringOnCenter(0, buffer);
			strcpy(buffer, "\xa2\xa2\x9b\xf5\x20\xfd\xa5\x90\xa2\xf7\x90\x20\xf9\x90\xa4");
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
			screen_showStringOnCenter(2, buffer);
			pal_timer_delay_ms(5000u);
			Reboot();
		}
		return (wl_Init("") == 0);
	}
	return true;
}

void wl_Disconnect(void) {


	if (terminalConfig_getSslStatus()) {
		//set timeout for ssl connect speed
		if (m_ForceDisconnect) {
			ssl_disconnect();
			m_ForceDisconnect = false;
		}
		else {
			if (timer_isTimedOut(&sslDisconnectTimer)) {
				ssl_disconnect();
				timer_start(&sslDisconnectTimer);
			}
		}

	}
	else if (_netSock >= 0) {
		NetCloseSocket(_netSock);
		_netSock = -1;
	}
}

int wl_Connect(void) {
	int gifNo = 0;
	gifNo = showMessageBox(IDS_COM_CONNECTING_DATA1, IDS_COM_CONNECTING_DATA2, MB_WAITING, BOTTOM, NULL);

	wl_Disconnect();

	switch (terminalConfig_getConnectionType()) {
	case CONNECTION_TYPE_WIFI: {
		char wIp[20] = { 0 }, wMask[20] = { 0 }, wGw[20] = { 0 }, wDns[20] = { 0 };
		int rRoute = RouteSetDefault(WIFI_ROUTE_NUM);
		int rDev = NetDevGet(WIFI_ROUTE_NUM, wIp, wMask, wGw, wDns);
		if ((rDev != 0 || wIp[0] == '\0' || strcmp(wIp, "0.0.0.0") == 0) &&
		    terminalConfig.netSetting.wifi.dhcpFlag == DHCP_IP) {
			int t = 0;
			DhcpStart();
			while (t++ < 20) {
				timer_createDelay(150);
				memset(wIp, 0, sizeof(wIp));
				rDev = NetDevGet(WIFI_ROUTE_NUM, wIp, wMask, wGw, wDns);
				if (rDev == 0 && wIp[0] != '\0' && strcmp(wIp, "0.0.0.0") != 0) {
					break;
				}
			}
		}
		LOG_INFO(LOG_MOD_WIFI, "wl_Connect WiFi: route=%d dev=%d ip=%s gw=%s",
		         rRoute, rDev, wIp, wGw);
		if (rDev != 0 || wIp[0] == '\0' || strcmp(wIp, "0.0.0.0") == 0) {
			LOG_ERR(LOG_MOD_WIFI, "wl_Connect aborted: WiFi has no valid IP");
			display_gif_stop(gifNo);
			goto error;
		}
		break;
	}
	case CONNECTION_TYPE_GPRS:
		RouteSetDefault(GPRS_ROUTE_NUM);
		LOG_MARK(LOG_MOD_GPRS);
		break;
	default:
		LOG_MARK(LOG_MOD_GPRS);
		break;
	}
	//==================================================================================================
	{
		const char* dstIp = _netConnect2Management ? m_managementCenter.transactionIp : terminalConfig.netSetting.gprs.hostIP;
		unsigned short dstPort = _netConnect2Management ? (unsigned short)atoi(m_managementCenter.transactionPort) : terminalConfig.netSetting.gprs.hostPort;
		NetTransportProto proto = terminalConfig_getSslStatus() ? NET_PROTO_SSL : NET_PROTO_TCP;
		if (net_connectEndpoint(dstIp, dstPort, proto, false, false) != 0) {
			display_gif_stop(gifNo);
			goto error;
		}
	}
	LOG_MARK(LOG_MOD_GPRS);
	display_gif_stop(gifNo);
	return 0;

error:
	{
		LOG_MARK(LOG_MOD_GPRS);
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI || terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
			showMessageBox(IDS_MENU2_CAN_NOT_CONNECT, 0, MB_ERROR, TOP, NULL);
			{
				char ch;
				Timer ts;
				LOG_MARK(LOG_MOD_GPRS);
				timer_setTimerNumber(&ts, 0);
				timer_setTimeOut(&ts, 10 SECONDS);
				timer_start(&ts);
				while (!(ch = keyboard_getKey())) {
					if (timer_isTimedOut(&ts))
						break;
					timer_createDelay(100);
					continue;
				}
				timer_start(&ts);
			}
		}
		LOG_MARK(LOG_MOD_GPRS);
		display_gif_stop(gifNo);
		return -1;
	}
}

int wl_SendTransaction(Transaction* transaction, int flag_ShowTitle) {
	Iso8583Message iso8583Message = { 0 };
	unsigned char sendingBuffer[1024] = { 0 };
	unsigned char recievingBuffer[1024] = { 0 };
	int ret = 0;

	memset(recievingBuffer, 0, sizeof(recievingBuffer));
	memset(sendingBuffer, 0, sizeof(sendingBuffer));

	////iso8583Message_initialize(&b, bBuff + 2, 512);
	iso8583Message_initialize(&iso8583Message, sendingBuffer + 2, sizeof(sendingBuffer) - 2);

	if ((ret = iso8583Message_packMessage(&iso8583Message, transaction)) < 0) {
		return false;
	}

	sendingBuffer[0] = ((char *)&iso8583Message.currentPosition)[1];
	sendingBuffer[1] = ((char *)&iso8583Message.currentPosition)[0];
	

	if (terminalConfig_getSslStatus() == true) {
	
		//----------------------------------------------------------
		if (flag_ShowTitle) {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_SEND_DATA1, IDS_COM_SEND_DATA2);
		}
		if ((ret = ssl_Send((char*)sendingBuffer, iso8583Message.currentPosition + 2)) < 0) {
			transaction->communicationError = COMM_ERR_SENDINGFAILED;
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

		//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<============================================
		if (flag_ShowTitle) {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_RECEIVING_DATA1, IDS_COM_RECEIVING_DATA2);
		}

		//if (0 > (ret = ssl_Recv((char*)bBuffRes, 512))) {
		if ((ret = ssl_Recv((char*)recievingBuffer, 1024)) < 0) {

			/*DEBUG("rec.....fail");
			DEBUGDWORD(ret);*/
			transaction->communicationError = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
			return false;
		}
	} 
	else {
		//---------------------------------------------------------------
		if (flag_ShowTitle) {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_SEND_DATA1, IDS_COM_SEND_DATA2);
		}
		if (NetSend(_netSock, (char*)sendingBuffer, iso8583Message.currentPosition + 2, 0) < 0) {

			transaction->communicationError = COMM_ERR_SENDINGFAILED;
			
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
		//---------------------------------------------------------------
		if (flag_ShowTitle) {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_RECEIVING_DATA1, IDS_COM_RECEIVING_DATA2);
		}

		//if (0 > NetRecv(_netSock, (char*)bBuffRes, 512, 0)) {
		if ((ret = net_recvFramedTcp(_netSock, recievingBuffer, sizeof(recievingBuffer))) < 0) {
			transaction->communicationError = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
			return false;
		}
	}


	transaction->communicationError = 0;
	
	iso8583Message_reset(&iso8583Message);
	((char*)&iso8583Message.currentPosition)[1] = recievingBuffer[0];
	((char*)&iso8583Message.currentPosition)[0] = recievingBuffer[1];

	if (iso8583Message.currentPosition > 1000) {
		transaction->communicationError = COMM_ERR_NOTIMPLEMENTED;
		return false;
	}
	memcpy(iso8583Message.data, (recievingBuffer + 2), iso8583Message.currentPosition);
	if (0 > (ret = iso8583Message_unpackMessage(iso8583Message.data, iso8583Message.currentPosition, transaction))) {
		return false;
	}
	return true;
}

void wl_Cleanup(void) {
	wl_Disconnect();
	WlPppLogout();
}

