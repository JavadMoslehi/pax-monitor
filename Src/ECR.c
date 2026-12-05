#include "../Inc/ECR.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"


TAuth_Data gsAuth_Data;
TAuth_Calc gsAuth_Calc;

int ecr_LanInit(void) {
	long Ethstate;
	
	ethLink = 1; //off
	
	strcpy(ip_server, "0.0.0.0");
	
	port_server = terminalConfig.netSetting.lan.localPort;

	if (terminalConfig.netSetting.lan.localPort == 0) {
		terminalConfig.netSetting.lan.localPort = 8080;
	}
	
	NetCloseSocket(netSock);
	
	if (EthGet(ipGet, maskGet, NULL, NULL, &Ethstate) == NET_OK) {   //checking the Ethernet Link
		DEBUG("EthState");
		DEBUGDWORD(Ethstate);
		DEBUG("ipGet");
		DEBUG(ipGet);
		DEBUG("maskGet");
		DEBUG(maskGet);
			
		if (!(Ethstate & 0x01)) {//link not Ok
			if (!ethLink) {
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_LAN_CONNECTION_ERROR);
			}
			ethLink =1;
			return FAIL;
		}
		ethLink = 0;
		DEBUG("ethLink");
		DEBUGDWORD(ethLink);
	}
	
	if(!ethLink) {
		netAddrlen = sizeof(NET_SOCKADDR);
		netSock = -1;
		
		////DEBUGGING
		//if((bEth = EthGet(ipGet, maskGet, gwGet , dnsGet ,ethState)) <0) {
		//	DEBUG("EthGet Failed");
		//	DEBUGDWORD(bEth);
		//}
		
		if (SockAddrSet((NET_SOCKADDR*)&servAddr, ip_server, port_server) < 0) {
			DEBUG("SockSet Unsuccessful");
			return FAIL;
		}

		////DEBUGGING
		//if(SockAddrGet((NET_SOCKADDR*)&servAddr , ip_server , &port_server )<0)	{
		//	DEBUG("SockGet Unsuccessful");
		//	return FAIL;
		//}

		DEBUG("Creating Socket");
		if ((netSock = NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0)) < 0) {  //tcp  //netSock is now the Socket Handle.
			DEBUG("Net sock Creation Failed");
			DEBUGDWORD(netSock);
			return FAIL;
		} else if(netSock >= 0) {
			DEBUG("Binding to socket");
			if (NetBind(netSock, (struct net_sockaddr*)&servAddr, netAddrlen) < 0) {
				DEBUG("Net Sock Failed to bind netAddress to Socket");
				DEBUGDWORD(NetBind(netSock, (struct net_sockaddr*)&servAddr , netAddrlen));
				return FAIL;
			}
			
			DEBUG("Listening");
			if (NetListen(netSock, 3) < 0) { //Listen as a server
				DEBUG("Failed to Listen");
				DEBUGDWORD(NetListen(netSock, 3));
				return FAIL;
			}

			DEBUG("Unblocking");
			if (Netioctl(netSock, CMD_IO_SET, true) != 0) {  //setting to unblock while receiving data
				DEBUG("Unblock Set Failed");
				return FAIL;
			}
			newSocket = -1;
		}//end of else if netSock
	}//end of ethLink
	return SUCCESSFULL;
}
//PC-POS
bool i_ECR_Falg = false;
int ecr_PCPOS(void) {
	int i = 0;
	int ret = FAIL; 
	int failstop = 0;
	int ret_tran;
	unsigned char byRet = 0;
	unsigned char byRecChar = 0;
	char tmp[4 + 1]={0};	
	//int bPeep;
	char tmpLan[5] ={0};
	unsigned char byRetLan;
	unsigned char lanBuf;
	unsigned char* p = &byRecChar;
	//===========================================================SERIAL============================================================
	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) {
		byRet = pal_serial_recv_byte((unsigned char)terminalConfig.uECRPort, &byRecChar, 100);
		if(!byRet) {
			//bPeep = PortPeep((char)terminalConfig.uECRPort , &byRecChar , 100); //messes with rs232 data buffer
			//DEBUG("Peep");
			//DEBUGDWORD(bPeep);
			
			DEBUG("byRecChar");
			sprintf(tmp, "%02x", byRecChar);
			DEBUG(tmp);

			sprintf(tmp, "%02x", byRecChar);
			if (strcmp(tmp, stxPCPOS) == 0) {
				bool bRes = true;
				if (terminal_checkIsThereAnyTransactionForSending()) {
					int i;
					bRes = false;
					for (i = 0; i < 3; i++) {
						if (terminal_sendTheRemainingTransaction(true)) {
							timer_setTimeOut(&transactionReverseTimer, 30001);
							transaction_setOkLastTransaction();
							bRes = true;
							break;
						}
					}
				}
				if (!bRes) {
					unsigned char o_ErrorNo[4 + 1] = { 0 };
					magneticCardReader_reset();
					timer_start(&transactionReverseTimer);
					strcpy((char *)o_ErrorNo , "-1");
					ecr_SendError(o_ErrorNo);
				} 
				else {
					DEBUG("strcmp");
					
					i_ECR_Falg = true;
					terminalConfig.pcPosStatus = true;
					terminalConfig_saveFile();
					screen_setBackLight(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
					ret_tran = ecr_ReceiveSerial();
					ecr_ResetSerial(terminalConfig.uECRPort);
					terminalConfig.pcPosStatus = false;
					terminalConfig_saveFile();
					i_ECR_Falg = false;
					net_postDisconnect();
					beh_ResetIdle();
					ret = SUCCESSFULL;
					if (ret_tran == CUSTOMER_OK) {
						ret = SUCCESSFULL;
					}
				}
			}
		} else if (byRet != failstop) {
			/*
			//DEBUGGING
			DEBUG("Port Receive Failed");
			DEBUGDWORD(byRet);
			bPeep = PortPeep((char)terminalConfig.uECRPort , &byRecChar , 100);
			DEBUG("Peep");
			DEBUGDWORD(bPeep);
			*/
			failstop = byRet;
		}
	}
	//========================================================END OF SERIAL========================================================

	//=============================================================LAN=============================================================
	if (EthGet(ipGet, maskGet, gwGet, NULL, NULL) == NET_OK) {//for printer(Key:1)
		strcpy(terminalConfig.netSetting.lan.localIP, ipGet);
		//strcpy(terminalConfig.netSetting.lan.szSubNetworkMask , maskGet);
		strcpy(terminalConfig.netSetting.lan.broadcastIpAddress, gwGet);
	}
	
	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN) {

		long ethState;
		int netState;

		EthGet(ipGet2, maskGet2, NULL, NULL, &ethState);
		if (strcmp(ipGet2, ipGet) != 0) {
			NetCloseSocket(netSock);
			NetCloseSocket(newSocket);
			ecr_LanInit();
		}
		if (strcmp(maskGet2, maskGet) != 0) {
			NetCloseSocket(netSock);
			NetCloseSocket(newSocket);
			ecr_LanInit();
		}
		if (terminalConfig.netSetting.lan.localPort != port_server) {
			NetCloseSocket(netSock);
			NetCloseSocket(newSocket);
			ecr_LanInit();
		}


		if (ethLink) { //if ethLink in "ecr_LanInit()" is not connected
			//EthGet(NULL, NULL, NULL , NULL ,&ethState);
			if (ethState & 0x01) {//when link is connected	
				DEBUG("EthLink Now available");
				NetCloseSocket(netSock);
				ecr_LanInit();
			}
		}
		else if (!ethLink) {
			if (!(ethState & 0x01)) {//suddenly disconnected
				DEBUG("EthLink NOT available");
				NetCloseSocket(netSock);
				NetCloseSocket(newSocket);
				ecr_LanInit();
			}
			if (netSock >= 0) {
				if (newSocket <= 0) {
					if (NetListen(netSock, 3) < 0) {//Listen as a server
						DEBUG("Failed to Listen");
						DEBUGDWORD(NetListen(netSock, 3));
					}
					if ((newSocket = NetAccept(netSock, (struct net_sockaddr*)&servAddr, &netAddrlen)) < 0) {
						//DEBUG("Socket handle with client Failed to Accept");
						//DEBUGDWORD(newSocket);
					}
				}
				else if (newSocket > 0) {
					netState = Netioctl(newSocket, CMD_EVENT_GET, 0);
					//DEBUG("newNetState");
					//DEBUGDWORD(netState);
					if (netState > 0) {
						if (netState & SOCK_EVENT_ERROR) {
							NetCloseSocket(newSocket);
							newSocket = -1;
						}
						if (netState & SOCK_EVENT_READ) {
							byRetLan = NetRecv(newSocket, &lanBuf, 1, 0);
							if (byRetLan > 0) {
								//DEBUG("Port Receive Successful");
								sprintf(tmpLan, "%02x", lanBuf);
								if (strcmp(tmpLan, "02") == 0) {
									bool bRes = true;
									if (terminal_checkIsThereAnyTransactionForSending()) {
										int i;
										bRes = false;
										for (i = 0; i < 3; i++) {

											if (terminal_sendTheRemainingTransaction(true)) {
												timer_setTimeOut(&transactionReverseTimer, 30001);
												transaction_setOkLastTransaction();
												bRes = true;
												break;
											}
										}
									}
									if (!bRes) {
										magneticCardReader_reset();
										timer_start(&transactionReverseTimer);
									}
									else {


										i_ECR_Falg = true;
										terminalConfig.pcPosStatus = true;
										terminalConfig_saveFile();
										screen_setBackLight(SCREEN_BACK_LIGHT_TURN_ON_FOR_ALWAYS);
										ret_tran = ecr_ReceiveSerial();
										ecr_ResetSerial(terminalConfig.uECRPort);
										terminalConfig.pcPosStatus = false;
										terminalConfig_saveFile();
										i_ECR_Falg = false;
										net_postDisconnect();
										beh_ResetIdle();
										if (ret_tran == CUSTOMER_OK)
											ret = SUCCESSFULL;
									}
								}
								//byRetLan = -1; 
							}
							else if (byRetLan != failstop) {
								/*
								DEBUG("Port Receive Failed");
								DEBUGDWORD(byRetLan);

								DEBUG("netSock");
								DEBUGDWORD(netSock);

								DEBUG("newSocket");
								DEBUGDWORD(newSocket);

								*/
								failstop = byRetLan;
							}
						}//netState & SOCK_EVENT_READ
					} //netState
				}//end of if newSock
			}//end of if netSock
			else {
				ecr_LanInit();
			}
		}//end of  ethLink
	}//end of ecr lan
	//=========================================================End of LAN=========================================================
	return ret;
}
int ecr_SendError(unsigned char* i_ErrorNo) {
	unsigned long dwFragmentLen = 5;
	int fRet = CRP_SUCCESSFUL;
	char* sMsg;
	unsigned char g_Buffer[50] = { 0 };
	
	int len;
	char cipher[4096];
	char key[8 + 1] = "9ps)h#EH";
	
	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		return fRet;
	}
	
	memset((char *)&g_Buffer, 0x00, sizeof(g_Buffer));
	memset((char *)&sMsg, 0x00, sizeof(sMsg));
	sMsg = (char *)&g_Buffer[0];


	memset((char *)&cipher, 0x00, sizeof(cipher));


	memcpy(sMsg,"", 1);//STX
	sMsg += 1;

	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_RAHAN) {
		des_encrypt_pf_full((char*)i_ErrorNo, key, cipher, true);
		len = strlen(cipher);
		DEBUG("send cipher len");
		DEBUGDWORD(len);
		memcpy(sMsg, cipher, len);
		sMsg += len;
	} else {
		memcpy(sMsg, i_ErrorNo, strlen((char *)i_ErrorNo));
		sMsg +=  strlen((char *)i_ErrorNo);
	}
	memcpy(sMsg, "", 1);//EOT
	sMsg += 1;

	dwFragmentLen = strlen((char *)g_Buffer);
	fRet = ecr_SendData(g_Buffer, &dwFragmentLen);
	
	return fRet;
}
//calc...
void _CalcDecrypt(char *_Str, int _StrLen) {
	unsigned char key[] = { 0x7A, 0x5B, 0x34, 0xF2, 0xD9, 0x8C, 0x9E, 0x2F };
	int i = 0;

	_Str[_StrLen - 1] = _Str[_StrLen - 1] ^ 0x91;
	for (i = _StrLen - 2; i >= 0; i--)
		_Str[i] = _Str[i] ^ _Str[_StrLen - 1];

	_Str[0] = _Str[0] ^ 0x7A;
	for (i = 1; i <= _StrLen; i++)
		_Str[i] = _Str[i] ^ _Str[0];

	for (i = 0; i < _StrLen; i++)
		_Str[i] = _Str[i] ^ key[i % sizeof(key)];
}
char Get_LRC(char* pbData, int iCount) {
	char chLRC = 0;

	while (iCount > 0) {
		chLRC ^= *pbData++;
		iCount--;
	}
	return chLRC;
}

int ecr_Parser_Calc(char* i_Data) {
	char *p1 = i_Data;
	//char *p2;
	char temp[512] = { 0 };
	int i;
	int ret;
	char szAmount[12 +1] = { 0 };
	unsigned char o_ErrorNo[5];
	char _MyLRC = 0;
	char _CalcLRC = 0;
	char _CalcLRCText[3 + 1] = { 0 };
	int _datapos = 0, _lrcpos, _7DPos = 0;
	//DWORD _ACKBuffLen = 42 ;
	//char _ACKBuff[] = "\x7B\x22\x53\x54\x58\x22\x3A\x22\x02\x22\x2C\x22\x44\x61\x74\x61\x22\x3A\x22\x06\x22\x2C\x22\x45\x54\x58\x22\x3A\x22\x03\x22\x2C\x22\x4C\x52\x43\x22\x3A\x22\x07\x22\x7D\0" ;
	//BYTE _ACKBuff[] = "{\"STX\":\"\x02\",\"Data\":\"\x06\",\"ETX\":\"\x03\",\"LRC\":\"\x07\"}\0" ;
	//{"STX":"02","Data":"06","ETX":"03","LRC":"07"}

	DEBUG_RS232("FARHAD\r\n");
	DEBUG_RS232("Data=");
	for (i = 0; i < 70; i++)
		DEBUG_hex_RS232(i_Data[i]);
	DEBUG_RS232("\r\n");

	if (memcmp(i_Data, "\x22\x53\x54\x58\x22\x3a\x22\x02\x22", 9) != 0) {//STX Check
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	DEBUG_RS232("STX OK.\r\n");

	if (memcmp(i_Data + 37, "\x22\x45\x54\x58\x22\x3a\x22\x03\x22", 9) != 0) {//ETX Check
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	DEBUG_RS232("ETX OK.\r\n");

	if (memcmp(i_Data + 47, "\x22\x4C\x52\x43\x22\x3a\x22", 7) != 0) {//LRC Check
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	_lrcpos = 48;
	DEBUG_RS232("LRCPosition=");
	DEBUG_int_RS232(_lrcpos);
	DEBUG_RS232("\r\n");

	if (memcmp(i_Data + 11, "Data", 4) != 0) {//Data Check
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	DEBUG_RS232("Data OK.\r\n");

	_datapos = 11;
	DEBUG_RS232("DataPosition=");
	DEBUG_int_RS232(_datapos);
	DEBUG_RS232("\r\n");

	_MyLRC = Get_LRC(i_Data + _datapos + 7, 17);
	_MyLRC ^= 0x02;
	_MyLRC ^= 0x03;
	DEBUG_RS232("MyLRC=");
	DEBUG_int_RS232(_MyLRC);
	DEBUG_RS232("\r\n");

	for (i = 100; i > 40; i--)
		if (i_Data[i] == 0 && i_Data[i - 1] != 0) {
			if (i_Data[i - 1] == '}')
				_7DPos = i;
			break;
		}
	if (!_7DPos) {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	DEBUG_RS232("'}' OK.\r\n");
	DEBUG_RS232("'}' Pos=");
	DEBUG_int_RS232(_7DPos);
	DEBUG_RS232("\r\n");

	//strncpy(_CalcLRCText, i_Data + _lrcpos + 6, (_7DPos - 1) - (_lrcpos + 6) - 1) ;
	//_CalcLRC = atoi(_CalcLRCText) ;
	//DEBUG_RS232(_CalcLRCText) ;
	//DEBUG_RS232("CalcLRC=");
	//DEBUG_int_RS232(_CalcLRC) ;
	//DEBUG_RS232("\r\n") ;
	//if(_MyLRC != _CalcLRC)
	//{
	//	strcpy((char *)o_ErrorNo , "-100");
	//	showMessageBox(IDS_DATA_INVALID , 0 ,MB_WARRNING , TOP, DIALOG_SHOW_SLEEP);
	//	ecr_SendError(o_ErrorNo);
	//	return CUSTOMER_NOK;
	//}

	memcpy(temp, i_Data + _datapos + 7, 17);
	DEBUG_RS232("NewDataHex=");
	for (i = 0; i < 17; i++)
		DEBUG_hex_RS232(temp[i]);
	DEBUG_RS232("\r\n");

	_CalcDecrypt(temp, 17);
	DEBUG_RS232("NewData=");
	DEBUG_RS232(temp);
	DEBUG_RS232("\r\n");

	if (temp[0] != 'K' || temp[1] != 'I' || temp[2] != 'C' || temp[3] != 'C' || temp[4] != 'C') {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	strncpy(szAmount, temp + 5, 12);
	DEBUG_RS232("szAmount=");
	DEBUG_RS232(szAmount);
	DEBUG_RS232("\r\n");
	DEBUG("szAmount");
	DEBUG(szAmount);


	//ecr_SendData(_ACKBuff, &_ACKBuffLen);

	//........PURCHASE.........
	
	if (strlen(terminalConfig_getMainTerminalId()) == 0) {  //check for peykarbandi
		strcpy((char *)o_ErrorNo, "-202");
		showMessageBox(IDS_TERM_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	memcpy(gsAuth_Data.Auth_AMOUNT, szAmount, MAX_AMOUNT_LEN);

	ret = customer_purchase(false, true);

	if (ret == CUSTOMER_NOK) {
		//strcpy((char *)o_ErrorNo , "-1");
		//ecr_SendError(o_ErrorNo);
	}

	return ret;
}

int ecr_Parser_Pand(char* i_Data) {
	char* p1 = i_Data;
	char* p2;
	char temp[512] = { 0 };
	int i, j, len;
	int ret;
	char szAmount[13] = { 0 };

	unsigned char o_ErrorNo[5];
	unsigned char test = '\x0D';

	memset(o_ErrorNo, 0, sizeof(o_ErrorNo));
	memset(temp, 0, sizeof(temp));
	memset((unsigned char *)&gsAuth_Data, 0, sizeof(TAuth_Data));

	p1 = strchr(p1, '\x06');		//Tag
	if (!p1) { //if p1 is NULL
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	if (*p1 != '\x06') {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	p1++;	  //Len

	p1++;

	p2 = strchr(p1, '\x0D');
	len = (int)(p2 - p1);

	DEBUG("len");
	DEBUGDWORD(len);

	strncpy(temp, p1, len);  //Value
	temp[len] = '\0';

	DEBUG("temp");
	DEBUG(temp);

	if (len > MAX_AMOUNT_LEN || len <= 3) {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	if (len != 12) {
		for (i = 0; i < 12 - len; i++)
			szAmount[i] = '0';
	}

	j = 0;
	for (i = 12 - len; i < 12; i++) {
		szAmount[i] = temp[j];
		j++;
	}

	DEBUG("szAmount");
	DEBUG(szAmount);

	//........PURCHASE.........

	if (strlen(terminalConfig_getMainTerminalId()) == 0) {   //check for peykarbandi
		strcpy((char *)o_ErrorNo, "-202");
		showMessageBox(IDS_TERM_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	memcpy(gsAuth_Data.Auth_AMOUNT, szAmount, MAX_AMOUNT_LEN);

	ret = customer_purchase(false, true);

	if (ret == CUSTOMER_NOK) {
		strcpy((char *)o_ErrorNo, "-1");
		ecr_SendError(o_ErrorNo);
	}

	return ret;
}

int ecr_Parser_Saman(char* i_Data) {
	char* p1 = i_Data;
	//char* p2;
	char temp[512] = { 0 };
	int i, j;
	int ret;
	char szAmount[13] = { 0 };

	int len2;
	int maxDataLen;

	unsigned char o_ErrorNo[5];

	memset(o_ErrorNo, 0, sizeof(o_ErrorNo));
	memset(temp, 0, sizeof(temp));
	memset((unsigned char*)&gsAuth_Data, 0, sizeof(TAuth_Data));

	maxDataLen = *p1;
	DEBUG("maxDataLen");
	DEBUGDWORD(maxDataLen);

	i = 0;
	while (i < maxDataLen) {// skipping 00s
		p1++;
		i++;
		if (*p1 == '\x72')
			break;
	}
	if (!p1) {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	if (*p1 != '\x72') {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	p1 = strchr(p1, '\xb1');		//Tag

	if (!p1) {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	if (*p1 != '\xb1') {//NOTE: if the data contains 00 it will return EXCEPTION
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, NULL);
		keyboard_waitForPressingKey();
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	p1 = strchr(p1, '\x81');   //amount data tag
	if (!p1) {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	if (*p1 != '\x81') {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	p1++;	  //Len

	len2 = (int)*p1;

	DEBUG("len2");
	DEBUGDWORD(len2);

	p1++;

	strncpy(temp, p1, len2);  //Value
	temp[len2] = '\0';

	DEBUG("temp");
	DEBUG(temp);

	if (len2 > MAX_AMOUNT_LEN || len2 <= 3) {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		//keyboard_waitForPressingKey();
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	if (len2 != 12) {
		for (i = 0; i < 12 - len2; i++)
			szAmount[i] = '0';
	}

	j = 0;
	for (i = 12 - len2; i < 12; i++) {
		szAmount[i] = temp[j];
		j++;
	}

	DEBUG("szAmount");
	DEBUG(szAmount);

	//........PURCHASE.........

	if (strlen(terminalConfig_getMainTerminalId()) == 0) {   //check for peykarbandi
		strcpy((char *)o_ErrorNo, "-202");
		showMessageBox(IDS_TERM_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;

	}

	memcpy(gsAuth_Data.Auth_AMOUNT, szAmount, MAX_AMOUNT_LEN);

	ret = customer_purchase(false, true);

	if (ret == CUSTOMER_NOK) {
		strcpy((char *)o_ErrorNo, "-1");
		ecr_SendError(o_ErrorNo);
	}

	return ret;
}

int ecr_Parser_Rahan(char* i_Data) {
	int i;
	int j;
	int k = 0;
	int iLoc[100] = { 0 };
	int iLen = 0;

	char cBufferInfo[4096] = { 0 };
	char cbuff[4096] = { 0 };

	unsigned short wBuffLen = 0;
	unsigned char byState = 0;
	char tmp[5] = { 0 };

	int dlen;
	//int clen;
	char fulltext[4096] = { 0 }; //1024
	char key[8 + 1] = "9ps)h#EH";
	char szLenbuff[3] = { 0 };
	int nLenAddData1;
	char cipher_eot[4096] = { 0 }; //1024
	char cipher[4096] = { 0 };  //was 1024
	char eot;

	unsigned char o_ErrorNo[5] = { 0 };


	memset((unsigned char*)&gsAuth_Data, 0, sizeof(TAuth_Data));

	//..............Decrypting............//
	dlen = strlen(i_Data);

	DEBUG("dlen");
	DEBUGDWORD(dlen);

	strcpy(cipher_eot, i_Data);

	for (i = 0; i < dlen; i++) {	//detaching eot	
		sprintf(tmp, "%02x", cipher_eot[i]);
		if (strcmp(tmp, "04") == 0) {
			eot = cipher_eot[i];
		}
	}


	strncpy(cipher, i_Data, dlen - 1);  //detaching eot

	////////////Encryption/////////////
	/*
	des_encrypt_pf_full(cipher ,key ,fulltext , true);	//for test purposes

	DEBUG("Sending cipher");
	NetSend(newSocket ,fulltext,strlen(fulltext) ,0);  //DEBUG
	*/
	////////////////////////////////////
	//for encryption just replace with des_encrypt_pf_full(cipher ,key ,fulltext , true);
	/////////////DECRYPTION//////////////

	des_decrypt_pf_full(cipher, key, fulltext, true);
	/*
	DEBUG("Sending fulltex");
	NetSend(newSocket ,fulltext,strlen(fulltext) ,0);  //DEBUG
	*/
	////////////////////////////////////

	dlen = strlen(fulltext);
	fulltext[dlen] = eot; //attaching eot
	strcpy(cBufferInfo, fulltext);

	//strcpy(cBufferInfo, "00002K776963|15|062006362102591|06107865|1|000000001000|000000000000123123|01|000000000000000000|01|000000000000000000|00|000000000000|00|00000000000000000000|12345678901234567890|20|f6fb8d20f990a42096eea4aa|82f6fb8d20f990a42096eea4aa|8320f697f5|8120f4f2a8|f4f8a220f697f5|8320f697f5|8120f4f2a8|f4f8a220f697f5|f4f8a220f697f5|8120f4f2a8|f4f8a220f697f5|8320f697f5|8120f4f2a8|f4f8a220f697f5|8320f697f5|8120f4f2a8|f4f8a220f697f5|8120f4f2a8|f4f8a220f697f5|8120f4f2a8|");																																																																																															   //-->|
	/*With AddDataLen*/
	//strcpy(cBufferInfo, "00002K776963|15|062006362102591|06107865|1|000000001000|000000000000123123|01|000000000000000000|01|000000000000000000|00|000000000000|00|00000000000000000000|12345678901234567890|20|20|f6fb8d20f990a420f6fb8d20f990a42096eea4aa|07|f4f8a220f697f5|05|8320f697f5|05|8120f4f2a8|07|f4f8a220f697f5|05|8320f697f5|05|8120f4f2a8|07|f4f8a220f697f5|07|f4f8a220f697f5|05|8120f4f2a8|07|f4f8a220f697f5|05|8320f697f5|05|8120f4f2a8|07|f4f8a220f697f5|05|8320f697f5|05|8120f4f2a8|07|f4f8a220f697f5|05|8320f697f5|05|8120f4f2a8|07|f4f8a220f697f5|");
	//...............Parsing.............//	
	/*bAddData = 0;
	bAddData_2 = 0;
	bAddData_3 = 0;*/
	iLen = strlen(cBufferInfo);


	j = 0;
	for (i = 0; i < iLen; i++) {
		memset(tmp, 0, sizeof(tmp));
		sprintf(tmp, "%02x", cBufferInfo[i]);
		if (cBufferInfo[i] == '|' || strcmp(tmp, "04") == 0) {
			iLoc[j] = i;
			j++;
		}
	}
	i = 0;
	if (j < 16) {
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return FAIL;
	}
	for (k = 1; k <= j; i++, k++) {
		memset(cbuff, 0, sizeof(cbuff));
		byState = k;

		switch (byState) {
		case SERIAL:
			if (iLoc[i] > MAX_SERIAL_LEN) {
				wBuffLen = MAX_SERIAL_LEN;
			}
			else
				wBuffLen = iLoc[i];

			memcpy(cbuff, cBufferInfo, wBuffLen);
			memcpy(gsAuth_Data.Auth_SERIAL, cbuff, MAX_SERIAL_LEN);
			common_trimLeft(gsAuth_Data.Auth_SERIAL, '0');
			DEBUG(gsAuth_Data.Auth_SERIAL);
			break;

		case MERCHNT_COUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_MERCHNT_COUNT_LEN) {
				wBuffLen = MAX_MERCHNT_COUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);

			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_MERCHNT_COUNT, cbuff, MAX_MERCHNT_COUNT_LEN);
			DEBUG(gsAuth_Data.Auth_MERCHNT_COUNT);
			break;

		case MERCHANT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_MERCHANT_LEN) {
				wBuffLen = MAX_MERCHANT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_MERCHANT, cbuff, MAX_MERCHANT_LEN);
			DEBUG(gsAuth_Data.Auth_MERCHANT);
			break;

		case TERMINAL:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_TERMINAL_LEN) {
				wBuffLen = MAX_TERMINAL_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_TERMINAL, cbuff, MAX_TERMINAL_LEN);
			DEBUG(gsAuth_Data.Auth_TERMINAL);
			break;
		case TYPE:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_TYPE_LEN) {
				wBuffLen = MAX_TYPE_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_TYPE, cbuff, MAX_TYPE_LEN);
			DEBUG(gsAuth_Data.Auth_TYPE);
			break;
		case ECRAMOUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_AMOUNT_LEN) {
				wBuffLen = MAX_AMOUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_AMOUNT, cbuff, MAX_AMOUNT_LEN);
			DEBUG(gsAuth_Data.Auth_AMOUNT);
			break;
		case ID:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_ID_LEN) {
				wBuffLen = MAX_ID_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_ID, cbuff, MAX_ID_LEN);
			DEBUG(gsAuth_Data.Auth_ID);
			break;
		case SETTEL_COUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_SETTEL_COUNT_LEN) {
				wBuffLen = MAX_SETTEL_COUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_SETTEL_COUNT, cbuff, MAX_SETTEL_COUNT_LEN);
			DEBUG(gsAuth_Data.Auth_SETTEL_COUNT);
			break;
		case SETTEL_NO:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_SETTEL_NO_LEN) {
				wBuffLen = MAX_SETTEL_NO_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_SETTEL_NO, cbuff, MAX_SETTEL_NO_LEN);
			DEBUG(gsAuth_Data.Auth_SETTEL_NO);
			break;
		case SERVICE_COUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_SERVICE_COUNT_LEN) {
				wBuffLen = MAX_SERVICE_COUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_SERVICE_COUNT, cbuff, MAX_SERVICE_COUNT_LEN);
			DEBUG(gsAuth_Data.Auth_SERVICE_COUNT);
			break;
		case SERVICE_NO:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_SERVICE_NO_LEN) {
				wBuffLen = MAX_SERVICE_NO_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_SERVICE_NO, cbuff, MAX_SERVICE_NO_LEN);
			DEBUG(gsAuth_Data.Auth_SERVICE_NO);
			break;
		case TASHIM_COUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_TASHIM_COUNT_LEN) {
				wBuffLen = MAX_TASHIM_COUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_TASHIM_COUNT, cbuff, MAX_TASHIM_COUNT_LEN);
			DEBUG(gsAuth_Data.Auth_TASHIM_COUNT);
			break;
		case TASHIM_AMOUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_TASHIM_AMOUNT_LEN) {
				wBuffLen = MAX_TASHIM_AMOUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_TASHIM_AMOUNT, cbuff, MAX_TASHIM_AMOUNT_LEN);
			DEBUG(gsAuth_Data.Auth_TASHIM_AMOUNT);
			break;
		case BANK_CODE:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_BANK_CODE_LEN) {
				wBuffLen = MAX_BANK_CODE_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_BANK_CODE, cbuff, MAX_BANK_CODE_LEN);
			DEBUG(gsAuth_Data.Auth_BANK_CODE);
			break;
		case BILL_ID:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_BILL_ID_LEN) {
				wBuffLen = MAX_BILL_ID_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_BILL_ID, cbuff, MAX_BILL_ID_LEN);
			common_trimLeft(gsAuth_Data.Auth_BILL_ID, '0');
			DEBUG(gsAuth_Data.Auth_BILL_ID);
			break;
		case PAY_ID:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_PAY_ID_LEN) {
				wBuffLen = MAX_PAY_ID_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_PAY_ID, cbuff, MAX_PAY_ID_LEN);
			common_trimLeft(gsAuth_Data.Auth_PAY_ID, '0');
			DEBUG(gsAuth_Data.Auth_PAY_ID);
			break;
			// Additional data without limit
		case ADD_COUNT:
		{
			int count = 0, c = 0;


			if (cBufferInfo[iLen - 2] != '|') {//checking for the last pipe
				strcpy((char *)o_ErrorNo, "-100");
				showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
				ecr_SendError(o_ErrorNo);
				return FAIL;
			}


			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_ADD_COUNT_LEN) {
				wBuffLen = MAX_ADD_COUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			if (atoi(cbuff) > 20) {//was 8
				BYTE o_ErrorNo[5] = { 0 };

				strcpy((char *)o_ErrorNo, "-100");
				showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
				ecr_SendError(o_ErrorNo);
				return FAIL;
			}
			memcpy(gsAuth_Data.Auth_ADD_COUNT, cbuff, MAX_ADD_COUNT_LEN);
			count = atoi(gsAuth_Data.Auth_ADD_COUNT);

			DEBUG("Count =");
			DEBUGDWORD(count);

			if (count > 0) {
				if (count > 20)
					count = 20;
				memset(gsAuth_Data.Auth_ADD_DATA, 0, sizeof(gsAuth_Data.Auth_ADD_DATA));
				for (c = 0; c < count; c++) {
					//with AddDatalen
					i++;
					if (((iLoc[i] - iLoc[i - 1]) - 1) == 0) {
						BYTE o_ErrorNo[5] = { 0 };
						strcpy((char *)o_ErrorNo, "-100");
						showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
						ecr_SendError(o_ErrorNo);
						return FAIL;
					}
					if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_ADD_DATA_LEN)
						wBuffLen = MAX_ADD_DATA_LEN;
					else
						wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);

					memset(szLenbuff, 0, sizeof(szLenbuff));
					memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
					memcpy(szLenbuff, cbuff, MAX_ADD_DATA_LEN);
					nLenAddData1 = atoi(szLenbuff);
					//
					i++;
					if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_ADD_DATA)
						wBuffLen = MAX_ADD_DATA;
					else
						wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);


					memset(cbuff, 0, sizeof(cbuff));
					memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
					memcpy(gsAuth_Data.Auth_ADD_DATA[c], cbuff, strlen(cbuff));

					DEBUG(gsAuth_Data.Auth_ADD_DATA[c]);

				}
				/*  print-test
				{
					int i = 0;
					char buffer[256];
					char buffer_hex[128] = {0};
					for(i = 0 ; i < atoi(gsAuth_Data.Auth_ADD_COUNT) ; i++)
					{
						if(strlen(gsAuth_Data.Auth_ADD_DATA[i]) != 0){
							memset(buffer,0,sizeof(buffer));
							memset(buffer_hex,0,sizeof(buffer_hex));

							strcpy(buffer, gsAuth_Data.Auth_ADD_DATA[i]);
							Hexstring_to_Hex(buffer , buffer_hex);
							strTrimSpace(buffer_hex);
							fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
							printer_PrintLine(buffer_hex, 'c');
							ScrCls();
							PrnStr("%s\n", buffer_hex);
							printer_start();
							PrnInit();
						}
					}
				}
				*/
			}
			//return SUCCESSFULL;
		}
		break;

		default:
			break;
		}
	}

	DEBUG("SUCCESSFULL");
	return SUCCESSFULL;
}

int ecr_Parser(char* i_Data) {
	int i;
	int j;
	int k = 0;
	int iLoc[30] = { 0 };
	int iLen = 0;

	char cBufferInfo[1024] = { 0 };
	char cbuff[1024] = { 0 };

	//for addDataLen
	char szLenbuff[3] = { 0 };
	unsigned short wBuffLen = 0;
	unsigned char byState = 0;

	memset((unsigned char *)&gsAuth_Data, 0, sizeof(TAuth_Data));

	strcpy(cBufferInfo, (char *)i_Data);

	iLen = strlen(cBufferInfo);

	////////////////////////////////////
	/*
	//test
	{
		char buff[2048] = { 0 };
		char slen[2], slencnv[8];
		strcpy(buff, cBufferInfo);
		slen[0] = buff[0];
		slen[1] = buff[iLen -1];
		bin2hex(slencnv, (byte*)slen, 2);
		PrnStr("%s\n", slencnv);
		PrnStr("%s\n", buff);
		printer_start();
		PrnInit();
	}
	*/
	/////////////////////////////////////

	j = 0;
	for (i = 0; i < iLen; i++) {
		char tmp[5] = { 0 };
		sprintf(tmp, "%02x", cBufferInfo[i]);
		if (cBufferInfo[i] == '|' || strcmp(tmp, "04") == 0) {
			iLoc[j] = i;
			j++;
		}
	}
	i = 0;
	if (/* j < 16*/ j < 8) { //v2.2.30-PF990622 //tashim
		unsigned char o_ErrorNo[5] = { 0 };
		strcpy((char *)o_ErrorNo, "-100");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return FAIL;
	}

	for (k = 1; k <= j; i++, k++) {
		memset(cbuff, 0, sizeof(cbuff));
		byState = k;

		switch (byState) {
		case SERIAL:
			if (iLoc[i] > MAX_SERIAL_LEN) {
				wBuffLen = MAX_SERIAL_LEN;
			}
			else
				wBuffLen = iLoc[i];

			memcpy(cbuff, cBufferInfo, wBuffLen);
			memcpy(gsAuth_Data.Auth_SERIAL, cbuff, MAX_SERIAL_LEN);
			common_trimLeft(gsAuth_Data.Auth_SERIAL, '0');
			break;

		case MERCHNT_COUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_MERCHNT_COUNT_LEN) {
				wBuffLen = MAX_MERCHNT_COUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);

			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_MERCHNT_COUNT, cbuff, MAX_MERCHNT_COUNT_LEN);
			break;

		case MERCHANT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_MERCHANT_LEN) {
				wBuffLen = MAX_MERCHANT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_MERCHANT, cbuff, MAX_MERCHANT_LEN);
			break;

		case TERMINAL:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_TERMINAL_LEN) {
				wBuffLen = MAX_TERMINAL_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_TERMINAL, cbuff, MAX_TERMINAL_LEN);
			break;
		case TYPE:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_TYPE_LEN) {
				wBuffLen = MAX_TYPE_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_TYPE, cbuff, MAX_TYPE_LEN);
			break;
		case ECRAMOUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_AMOUNT_LEN) {
				wBuffLen = MAX_AMOUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_AMOUNT, cbuff, MAX_AMOUNT_LEN);
			break;
		case ID:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_ID_LEN) {
				wBuffLen = MAX_ID_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_ID, cbuff, MAX_ID_LEN);
			break;
		case SETTEL_COUNT:
			if (!strcmp(gsAuth_Data.Auth_TYPE, "10")) {//Tashim
				if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_ADD_DATA_LARGE) {
					wBuffLen = MAX_ADD_DATA_LARGE;
				}
				else
					wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
				memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
				memcpy(gsAuth_Data.Auth_ADD_DATA_1, cbuff, wBuffLen);
			}
			else {
				if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_SETTEL_COUNT_LEN) {
					wBuffLen = MAX_SETTEL_COUNT_LEN;
				}
				else
					wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
				memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
				memcpy(gsAuth_Data.Auth_SETTEL_COUNT, cbuff, MAX_SETTEL_COUNT_LEN);
			}
			break;
		case SETTEL_NO:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_SETTEL_NO_LEN) {
				wBuffLen = MAX_SETTEL_NO_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_SETTEL_NO, cbuff, MAX_SETTEL_NO_LEN);
			break;
		case SERVICE_COUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_SERVICE_COUNT_LEN) {
				wBuffLen = MAX_SERVICE_COUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_SERVICE_COUNT, cbuff, MAX_SERVICE_COUNT_LEN);
			break;
		case SERVICE_NO:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_SERVICE_NO_LEN) {
				wBuffLen = MAX_SERVICE_NO_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_SERVICE_NO, cbuff, MAX_SERVICE_NO_LEN);
			break;
		case TASHIM_COUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_TASHIM_COUNT_LEN) {
				wBuffLen = MAX_TASHIM_COUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_TASHIM_COUNT, cbuff, MAX_TASHIM_COUNT_LEN);
			break;
		case TASHIM_AMOUNT:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_TASHIM_AMOUNT_LEN) {
				wBuffLen = MAX_TASHIM_AMOUNT_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_TASHIM_AMOUNT, cbuff, MAX_TASHIM_AMOUNT_LEN);
			break;
		case BANK_CODE:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_BANK_CODE_LEN) {
				wBuffLen = MAX_BANK_CODE_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_BANK_CODE, cbuff, MAX_BANK_CODE_LEN);
			break;
		case BILL_ID:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_BILL_ID_LEN) {
				wBuffLen = MAX_BILL_ID_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_BILL_ID, cbuff, MAX_BILL_ID_LEN);
			common_trimLeft(gsAuth_Data.Auth_BILL_ID, '0');
			break;
		case PAY_ID:
			if (((iLoc[i] - iLoc[i - 1]) - 1) > MAX_PAY_ID_LEN) {
				wBuffLen = MAX_PAY_ID_LEN;
			}
			else
				wBuffLen = (iLoc[i] - iLoc[i - 1] - 1);
			memcpy(cbuff, cBufferInfo + iLoc[i - 1] + 1, wBuffLen);
			memcpy(gsAuth_Data.Auth_PAY_ID, cbuff, MAX_PAY_ID_LEN);
			common_trimLeft(gsAuth_Data.Auth_PAY_ID, '0');
			break;
			/*	case LEN_ADD_DATA_1 :
				  if(((iLoc[i] - iLoc[i-1])-1)>MAX_ADD_DATA_LEN)
					{
						wBuffLen = MAX_ADD_DATA_LEN;
					}
					else
						wBuffLen=(iLoc[i]-iLoc[i-1]-1);

					memset(szLenbuff,0,sizeof(szLenbuff));
					memcpy(cbuff,cBufferInfo+iLoc[i-1]+1,wBuffLen);
					memcpy(szLenbuff , cbuff , MAX_ADD_DATA_LEN);
					DEBUG("lenData1");
					DEBUG(szLenbuff);
					DEBUGDWORD(atoi(szLenbuff));
					nLenAddData1 = atoi(szLenbuff);
					bAddData = 1;
			  break;
			  case ADD_DATA_1 :
					if(((iLoc[i] - iLoc[i-1])-1)>MAX_ADD_DATA)
					{
						wBuffLen=MAX_ADD_DATA;
					}
					else
						wBuffLen=(iLoc[i]-iLoc[i-1]-1);

					memcpy(cbuff,cBufferInfo+iLoc[i-1]+1,wBuffLen);
					memcpy(gsAuth_Data.Auth_ADD_DATA_1 , cbuff , MAX_ADD_DATA);

					DEBUG("AddData");
					DEBUG(gsAuth_Data.Auth_ADD_DATA_1);

					bAddData = 1;
			  break;
			 case LEN_ADD_DATA_2 :
				  if(((iLoc[i] - iLoc[i-1])-1)>MAX_ADD_DATA_LEN)
					{
						wBuffLen = MAX_ADD_DATA_LEN;
					}
					else
						wBuffLen=(iLoc[i]-iLoc[i-1]-1);

				  memset(szLenbuff,0,sizeof(szLenbuff));
					memcpy(cbuff,cBufferInfo+iLoc[i-1]+1,wBuffLen);
					memcpy(szLenbuff , cbuff , MAX_ADD_DATA_LEN);
					DEBUG("lenData1");
					DEBUG(szLenbuff);
					DEBUGDWORD(atoi(szLenbuff));
					nLenAddData2 = atoi(szLenbuff);
					//bAddData = 1;
			  break;
			   case ADD_DATA_2 :
					if(((iLoc[i] - iLoc[i-1])-1)>MAX_ADD_DATA)
					{
						wBuffLen=MAX_ADD_DATA;
					}
					else
						wBuffLen=(iLoc[i]-iLoc[i-1]-1);

					memcpy(cbuff,cBufferInfo+iLoc[i-1]+1,wBuffLen);
					memcpy(gsAuth_Data.Auth_ADD_DATA_2 , cbuff , MAX_ADD_DATA);

					DEBUG("AddData2");
					DEBUG(gsAuth_Data.Auth_ADD_DATA_2);

					bAddData_2 = 1;
			  break;
			 case LEN_ADD_DATA_3 :
				  if(((iLoc[i] - iLoc[i-1])-1)>MAX_ADD_DATA_LEN)
					{
						wBuffLen = MAX_ADD_DATA_LEN;
					}
					else
						wBuffLen=(iLoc[i]-iLoc[i-1]-1);

					  memset(szLenbuff,0,sizeof(szLenbuff));
					memcpy(cbuff,cBufferInfo+iLoc[i-1]+1,wBuffLen);
					memcpy(szLenbuff , cbuff , MAX_ADD_DATA_LEN);
					DEBUG("lenData1");
					DEBUG(szLenbuff);
					nLenAddData3 = atoi(szLenbuff);
					//bAddData_3 = 1;
			  break;
			 case ADD_DATA_3 :
					if(((iLoc[i] - iLoc[i-1])-1)>MAX_ADD_DATA)
					{
						wBuffLen=MAX_ADD_DATA;
					}
					else
						wBuffLen=(iLoc[i]-iLoc[i-1]-1);

					memcpy(cbuff,cBufferInfo+iLoc[i-1]+1,wBuffLen);
					memcpy(gsAuth_Data.Auth_ADD_DATA_3 , cbuff , MAX_ADD_DATA);

					DEBUG("AddData3");
					DEBUG(gsAuth_Data.Auth_ADD_DATA_3);

					bAddData_3 = 1;*/
			break;
		default:
			break;
		}
	}

	return SUCCESSFULL;
}


unsigned char nMerchantIndex = 0;

CustomerResult ecr_Check_Data() {
	CustomerResult ret = CUSTOMER_OK;
	char sn[32] = { 0 }, tmp[20] = { 0 };
	int type;
	unsigned char o_ErrorNo[5] = { 0 };
	char trimAmount[13];
	int len, lenTrim;

	memset(sn, 0, 32);
	pal_system_read_sn((unsigned char*)sn);

	strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);
	len = strlen(gsAuth_Data.Auth_AMOUNT);
	common_trimLeft(trimAmount, '0');
	lenTrim = strlen(trimAmount);


	if (strcmp(gsAuth_Data.Auth_SERIAL, sn) != 0) {
		strcpy((char*)o_ErrorNo, "-201");
		showMessageBox(IDS_SERIAL_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}

	nMerchantIndex = 0;
	if (terminal_hasBusinessId() == true) {
		if (string_compare(terminalConfig_getMainMerchantId(), gsAuth_Data.Auth_MERCHANT) == 0) {
			nMerchantIndex += 0x01;
		}
		else if (string_compare(terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_0), gsAuth_Data.Auth_MERCHANT) == 0) {
			nMerchantIndex += 0x02;
		}
		else if (string_compare(terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_1), gsAuth_Data.Auth_MERCHANT) == 0) {
			nMerchantIndex += 0x04;
		}
		else if (string_compare(terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_2), gsAuth_Data.Auth_MERCHANT) == 0) {
			nMerchantIndex += 0x08;
		}
	}
	if (nMerchantIndex == 0) {
		strcpy((char*)o_ErrorNo, "-203");
		showMessageBox(IDS_MERCH_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}


	if ((nMerchantIndex & 0x01) && strcmp(terminalConfig_getMainTerminalId(), gsAuth_Data.Auth_TERMINAL) == 0) {
		nMerchantIndex = 1;
	}
	else if ((nMerchantIndex & 0x02) && strcmp(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0), gsAuth_Data.Auth_TERMINAL) == 0) {
		nMerchantIndex = 2;
	}
	else if ((nMerchantIndex & 0x04) && strcmp(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1), gsAuth_Data.Auth_TERMINAL) == 0) {
		nMerchantIndex = 3;
	}
	else if ((nMerchantIndex & 0x08) && strcmp(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2), gsAuth_Data.Auth_TERMINAL) == 0) {
		nMerchantIndex = 4;
	}
	else {
		strcpy((char*)o_ErrorNo, "-202");
		showMessageBox(IDS_TERM_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);

		DEBUG("nMerchantIndex");
		DEBUGDWORD(nMerchantIndex);

		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
	}
	type = atoi(gsAuth_Data.Auth_TYPE);
	////sprintf(&type , "%02x" , &gsAuth_Data.Auth_TYPE[0]);
	DEBUG("type");
	DEBUGDWORD(type);
	switch (type) {
	case 0:
#ifdef _PARMISS
		ret = cust_Purchase_Parmiss(true);
#else
		if (terminal_hasBusinessId() == false) {
			ui_showTerminalHasNoConfig();
			return CUSTOMER_NOK;
		}
		if (len == 0 || lenTrim <= 3) {
			strcpy((char *)o_ErrorNo, "-100");
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
			ecr_SendError(o_ErrorNo);
			return CUSTOMER_NOK;
		}
		ret = customer_purchase(false, true);
#endif
		break;
	case 1:
#ifdef _PARMISS
		ret = cust_Purchase_Parmiss(true);
#else
		if (terminal_hasBusinessId() == false) {
			ui_showTerminalHasNoConfig();
			return CUSTOMER_NOK;
		}
		if (len == 0 || lenTrim <= 3) {
			strcpy((char *)o_ErrorNo, "-100");
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
			ecr_SendError(o_ErrorNo);
			return CUSTOMER_NOK;
		}
		ret = customer_purchase(true, true);
#endif
		break;
	case 2:
		break;
	case 3:
		break;
	case 4:
		break;
	case 5:
		break;
	case 6:
		if (terminal_hasBusinessId() == false) {
			ui_showTerminalHasNoConfig();
			return CUSTOMER_NOK;
		}
		ret = customer_bill_pay(true);
		break;
	case 8:
		if (terminal_checkTransactionbySaleID(gsAuth_Data.Auth_ID)) {
			ret = CUSTOMER_OK;
		}
		else {
			strcpy((char *)o_ErrorNo, "-205");
			//showMessageBox(IDS_DATA_INVALID , 0 ,MB_WARRNING , TOP, NULL);
			ecr_SendError(o_ErrorNo);
			return CUSTOMER_NOK;
		}
		break;
	case 10: //Tashim //v2.2.30-PF990622 
	{
		if (terminal_hasBusinessId() == false) {
			ui_showTerminalHasNoConfig();
			return CUSTOMER_NOK;
		}
		char* pP1 = gsAuth_Data.Auth_ADD_DATA_1;
		while (*pP1) {
			if (*pP1 == '#')
				* pP1 = '|';
			pP1++;
		}

		ret = customer_purchase(false, true);
	}
	break;
	default:
		strcpy((char *)o_ErrorNo, "-204");
		showMessageBox(IDS_DATA_INVALID, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
		ecr_SendError(o_ErrorNo);
		return CUSTOMER_NOK;
		break;
	}
	if (ret == CUSTOMER_NOK) {
		strcpy((char *)o_ErrorNo, "-1");
		ecr_SendError(o_ErrorNo);
	}
	return ret;
}

int ecr_ReceiveFromSerial(unsigned char* o_pbyData , unsigned long * o_pdwDataLen , unsigned long i_dwMaxDataLen){
	int ulResult = CRP_SUCCESSFUL;
	int iIndex = 0 , i = 0;
	unsigned long dwDataLen = i_dwMaxDataLen;
	unsigned char szData[4096]={0};  //1024
	char tmp[5]={0};

	while(true)	{		
		if (net_ECR_ReceiveData_(szData + iIndex, &dwDataLen, 1) != SUCCESSFULL) {
			ulResult = CRP_ERROR_CONNECTION;
			break;
		}
		if(!dwDataLen)		{
			ulResult = CRP_ERROR_CONNECTION;
			break;
		}
		i = iIndex;
		sprintf(tmp , "%02x" , szData[iIndex]);
		if(strcmp(tmp , "04") == 0)        {
            ulResult = CRP_SUCCESSFUL;
            break;
        }
		iIndex++;
	}

	DEBUG("iIndex");		
	DEBUGDWORD(iIndex);

	*o_pdwDataLen = (unsigned long) iIndex;
	DEBUG("iIndex");
	memcpy(o_pbyData, szData, strlen((char *)szData));
	DEBUG("iIndex");

	return ulResult;
} 
int ecr_ReceiveFromSerial_Calc(unsigned char* o_pbyData, unsigned long * o_pdwDataLen, unsigned long i_dwMaxDataLen) {



	int ulResult = CRP_SUCCESSFUL;
	int iIndex = 0;
	int i = 0;
	unsigned long dwDataLen = i_dwMaxDataLen;
	unsigned char szData[500] = { 0 };
	char tmp[5] = { 0 };

	while (true) {
		if (net_ECR_ReceiveData_(szData + iIndex, &dwDataLen, 1) != SUCCESSFULL) {
			ulResult = CRP_ERROR_CONNECTION;
			break;
		}
		if (!dwDataLen) {
			ulResult = CRP_ERROR_CONNECTION;
			break;
		}
		if (szData[iIndex] == '}') {
			ulResult = CRP_SUCCESSFUL;
			break;
		}
		iIndex++;
	}
	//DEBUG_RS232((char *)szData);

	DEBUG("iIndex");
	DEBUGDWORD(iIndex);


	*o_pdwDataLen = (unsigned long)iIndex;
	memcpy(o_pbyData, szData, 200/*strlen((char *)szData)*/);

	//DEBUG((char *)o_pbyData);
	/*DEBUG_RS232("111213");
	DEBUG_RS232((char *)o_pbyData);
	DEBUG_RS232("(char *)&o_pbyData");
	DEBUG_RS232((char *)o_pbyData);*/



	return ulResult;
}

int ecr_ReceiveFromSerial_Pand(unsigned char* o_pbyData, unsigned long * o_pdwDataLen, unsigned long i_dwMaxDataLen) {
	int ulResult = CRP_SUCCESSFUL;
	int iIndex = 0, i = 0;
	unsigned long dwDataLen = i_dwMaxDataLen;
	unsigned char szData[1024] = { 0 };
	char tmp[5] = { 0 };

	while (true) {
		if (net_ECR_ReceiveData_(szData + iIndex, &dwDataLen, 1) != SUCCESSFULL) {
			ulResult = CRP_ERROR_CONNECTION;
			break;
		}
		if (!dwDataLen) {
			ulResult = CRP_ERROR_CONNECTION;
			break;
		}
		i = iIndex;
		sprintf(tmp, "%02x", szData[iIndex]);

		//		DEBUGGING
		/*
		DEBUG("szData Contents =");
		screen_clear();
		screen_showStringOnCenter(1 , tmp);
		keyboard_waitForPressingKey();
		*/
		if (strcmp(tmp, "0d") == 0) {
			ulResult = CRP_SUCCESSFUL;
			break;
		}
		iIndex++;

	}

	DEBUG("iIndex");
	DEBUGDWORD(iIndex);

	*o_pdwDataLen = (unsigned long)iIndex;
	memcpy(o_pbyData, szData, strlen((char *)szData));

	DEBUG("ulResult");
	DEBUGDWORD(ulResult);

	return ulResult;
}

int ecr_ReceiveFromSerial_Saman(unsigned char* o_pbyData, unsigned long * o_pdwDataLen, unsigned long i_dwMaxDataLen) {
	int ulResult = CRP_SUCCESSFUL;
	int iIndex = 0, i = 0;
	unsigned long dwDataLen = i_dwMaxDataLen;
	unsigned char szData[1024] = { 0 };
	char tmp[5] = { 0 };

	if (net_ECR_ReceiveData_(szData + iIndex, &dwDataLen, 1) == SUCCESSFULL) {
		i_dwMaxDataLen = *szData;
		iIndex++;
		DEBUG("i_dwMaxDataLen");
		DEBUGDWORD(i_dwMaxDataLen);
	}
	else
		ulResult = CRP_ERROR_CONNECTION;

	while (true) {
		if (net_ECR_ReceiveData_(szData + iIndex, &dwDataLen, 1) != SUCCESSFULL) {
			ulResult = CRP_ERROR_CONNECTION;
			break;
		}
		if (!dwDataLen) {
			ulResult = CRP_ERROR_CONNECTION;
			break;
		}
		i = iIndex;
		sprintf(tmp, "%02x", szData[iIndex]);

		if (iIndex == i_dwMaxDataLen) {
			ulResult = CRP_SUCCESSFUL;
			break;
		}
		/*
		if(strcmp(tmp , "fc") == 0)
		{
			ulResult = CRP_SUCCESSFUL;
			break;
		}
		*/
		iIndex++;

	}

	DEBUG("iIndex");
	DEBUGDWORD(iIndex);

	*o_pdwDataLen = (unsigned long)iIndex;
	memcpy(o_pbyData, szData, iIndex);

	return ulResult;
}


CustomerResult ecr_Get_Data() {
	int ret = FAIL;
	unsigned char o_ErrorNo[5] = { 0 };
	CustomerResult ret_Trans = CUSTOMER_OK;
	unsigned char byaCashReceiveData[4096] = { 0 };
	unsigned long dwCashReceivelen = 0;

	DEBUG("Ecr_GetData");
	DEBUGDWORD(terminalConfig.externalDevice);

	switch (terminalConfig.externalDevice) {
	case _MI2_ECR_EXT_DEVICE_TYPE_CALC:
	{
		ret = ecr_ReceiveFromSerial_Calc(byaCashReceiveData, &dwCashReceivelen, 1024);
		DEBUG("LibRECLen=");
		DEBUGDWORD(dwCashReceivelen);

		if (ret == SUCCESSFULL) {
			ret = ecr_Parser_Calc((char*)byaCashReceiveData);
		}

		return (CustomerResult)ret;
	}
	case _MI2_ECR_EXT_DEVICE_TYPE_PAND:
	{
		ret = ecr_ReceiveFromSerial_Pand(byaCashReceiveData, &dwCashReceivelen, 1024);

		if (ret == SUCCESSFULL)
			ret = ecr_Parser_Pand((char *)byaCashReceiveData);

		return (CustomerResult)ret;
	}
	case _MI2_ECR_EXT_DEVICE_TYPE_SAMAN:
	{
		ret = ecr_ReceiveFromSerial_Saman(byaCashReceiveData, &dwCashReceivelen, 1024);

		if (ret == SUCCESSFULL)
			ret = ecr_Parser_Saman((char *)byaCashReceiveData);
		return (CustomerResult)ret;
	}
	case _MI2_ECR_EXT_DEVICE_TYPE_KICCC:
	{
		ret = ecr_ReceiveFromSerial(byaCashReceiveData, &dwCashReceivelen, 1024);

		if (ret == SUCCESSFULL)
			ret = ecr_Parser((char *)byaCashReceiveData);

		if (ret == FAIL)
			return CUSTOMER_NOK;

		ret_Trans = ecr_Check_Data();
		return ret_Trans;
	}
	case _MI2_ECR_EXT_DEVICE_TYPE_RAHAN:
	{
		ret = ecr_ReceiveFromSerial(byaCashReceiveData, &dwCashReceivelen, 4096);

		if (ret == SUCCESSFULL)
			ret = ecr_Parser_Rahan((char *)byaCashReceiveData);

		if (ret == FAIL)
			return CUSTOMER_NOK;

		ret_Trans = ecr_Check_Data();
		return ret_Trans;
	}
	}
	return CUSTOMER_NOK;
}
int ecr_SerialSendDataLan(unsigned char* i_pbyData, unsigned long i_dwDataLen) {
	unsigned char byRet = FAIL;
	WORD wDataLen = 0;

	DEBUG("Net Send");
	wDataLen = (WORD)i_dwDataLen;
	byRet = NetSend(newSocket, i_pbyData, wDataLen, 0);

	timer_setTimerNumber(&pcPosSendingDataTimer, 0);
	timer_setTimeOut(&pcPosSendingDataTimer, 5 SECONDS);

	if (byRet < wDataLen) {
		timer_start(&pcPosSendingDataTimer);
		while (true) {

			if (timer_isTimedOut(&pcPosSendingDataTimer))
				break;
		}
		return SUCCESSFULL;
	}
	else if (byRet == wDataLen)
		return SUCCESSFULL;

	return FAIL;
}

int ecr_SerialSendData(unsigned char* i_pbyData, unsigned long i_dwDataLen) {
	unsigned char byRet = FAIL;
	unsigned short wDataLen = 0;

	wDataLen = (unsigned short)i_dwDataLen;
	pal_serial_reset((char)terminalConfig.uECRPort);
	byRet = pal_serial_send((char)terminalConfig.uECRPort, i_pbyData, (unsigned short)wDataLen);

	timer_setTimerNumber(&pcPosSendingDataTimer, 0);
	timer_setTimeOut(&pcPosSendingDataTimer, 5 SECONDS);

	if (byRet == SUCCESSFULL) {
		timer_start(&pcPosSendingDataTimer);
		while (true) {
			if ((byRet = pal_serial_tx_pending((char)terminalConfig.uECRPort)) == 0)
				break;
			if (timer_isTimedOut(&pcPosSendingDataTimer))
				return FAIL;
		}
		return SUCCESSFULL;
	}
	return FAIL;
}

int ecr_SendData(unsigned char* i_pbyData, unsigned long* io_pdwDataLen) {
	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL)
		return ecr_SerialSendData(i_pbyData, (*io_pdwDataLen));

	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN)
		return ecr_SerialSendDataLan(i_pbyData, (*io_pdwDataLen));

	return SUCCESSFULL;
}

int ecr_Generate_Buffer_Send_Data( Transaction* pTranInfo) {
	int retValue = CRP_SUCCESSFUL;
	char sn[32] = { 0 }, tmp[20] = { 0 };
	char *sMsg;
	unsigned char g_Buffer[512] = { 0 };
	unsigned long dwFragmentLen = 512;

	memset((char *)&g_Buffer, 0x00, sizeof(g_Buffer));
	memset((char *)&sMsg, 0x00, sizeof(sMsg));
	sMsg = (char *)&g_Buffer[0];

	memcpy(sMsg, "", 1);//STX
	sMsg += 1;

	memset(tmp, 0, sizeof(tmp));
	sprintf(tmp, "%d", pTranInfo->traceNumber);
	common_PadLeft(tmp, 6, '0');
	memcpy(sMsg, tmp, 6);
	sMsg += 6;
	memcpy(sMsg, "|", 1);
	sMsg += 1;

	memcpy(sMsg, pTranInfo->referenceNumber, 12);
	sMsg += 12;
	memcpy(sMsg, "|", 1);
	sMsg += 1;

	memset(tmp, 0, sizeof(tmp));
	sprintf(tmp, "%d", pTranInfo->actionCode);
	common_PadLeft(tmp, 2, '0');
	memcpy(sMsg, tmp, 2);
	sMsg += 2;
	memcpy(sMsg, "|", 1);
	sMsg += 1;

	memset(sn, 0, 32);
	pal_system_read_sn((unsigned char*)sn);
	common_PadLeft(sn, 12, '0');
	memcpy(sMsg, sn, 12);
	sMsg += 12;
	memcpy(sMsg, "|", 1);
	sMsg += 1;

	memset(tmp, 0, sizeof(tmp));
	sprintf(tmp, "%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d", pTranInfo->solarDateTime.year, pTranInfo->solarDateTime.month, pTranInfo->solarDateTime.day, pTranInfo->gregorianDateTime.hour, pTranInfo->gregorianDateTime.minutes, pTranInfo->gregorianDateTime.seconds);
	memcpy(sMsg, tmp, 14);
	sMsg += 14;
	memcpy(sMsg, "|", 1);
	sMsg += 1;

	memcpy(sMsg, pTranInfo->amount, 12);
	sMsg += 12;
	memcpy(sMsg, "|", 1);
	sMsg += 1;

	memset(tmp, 0, sizeof(tmp));

	//v2.2.29-PF990615
	sprintf(tmp, "%s", pTranInfo->merchantId);
	/*
	switch (nMerchantIndex) //990508MM
	{
	case 1:
		sprintf(tmp, "%s", terminalConfig.merchant1Id);
		break;
	case 2:
		sprintf(tmp, "%s", terminalConfig.merchant2Id);
		break;
	case 3:
		sprintf(tmp, "%s", terminalConfig.merchant3Id);
		break;
	case 4:
		sprintf(tmp, "%s", terminalConfig.merchant4Id);
		break;
	default:
		sprintf(tmp, "%s", terminalConfig.merchant1Id);
		break;
	}
	*/
	//sprintf(tmp , "%s" , terminalConfig.merchant1Id);
	common_PadLeft(tmp, 15, '0');
	memcpy(sMsg, tmp, 15);
	sMsg += 15;
	memcpy(sMsg, "|", 1);
	sMsg += 1;

	memset(tmp, 0, sizeof(tmp));
	//v2.2.29-PF990615
	sprintf(tmp, "%s", pTranInfo->terminalId);
	/*
	switch (nMerchantIndex) //990508MM
	{
	case 1:
		sprintf(tmp, "%s", terminalConfig.terminal1Id);
		break;
	case 2:
		sprintf(tmp, "%s", terminalConfig.terminal2Id);
		break;
	case 3:
		sprintf(tmp, "%s", terminalConfig.terminal3Id);
		break;
	case 4:
		sprintf(tmp, "%s", terminalConfig.terminal4Id);
		break;
	default:
		sprintf(tmp, "%s", terminalConfig.terminal1Id);
		break;
	}
	*/
	//sprintf(tmp , "%s" , terminalConfig.terminal1Id);
	common_PadLeft(tmp, 8, '0');
	memcpy(sMsg, tmp, 8);
	sMsg += 8;
	memcpy(sMsg, "|", 1);
	sMsg += 1;

	memcpy(sMsg, pTranInfo->track2, 16);
	sMsg += 16;

	memcpy(sMsg, "", 1);//EOT
	sMsg += 1;

	dwFragmentLen = strlen((char*)g_Buffer);
	retValue = ecr_SendData(g_Buffer, &dwFragmentLen);

	return retValue;
}

unsigned short ecr_ReceiveSerial(void) {
	unsigned char o_ErrorNo[5];
	CustomerResult ret_Trans = CUSTOMER_OK;
	////check for net connection
	if (!net_preconnect(true)) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
			showMessageBox(IDS_MENU2_CAN_NOT_CONNECT, 0, MB_WARRNING, TOP, NULL);
			timer_start(&menuTimer);
			while (!(keyboard_getKey())) {
				if (timer_isTimedOut(&menuTimer)) {
					goto cleanup;
				}
				timer_createDelay(100);
				continue;
			}
			goto cleanup;
		}
		else if (terminalConfig_getConnectionType() != CONNECTION_TYPE_WIFI) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
			strcpy((char *)o_ErrorNo, "-204");
			DEBUG((char*)o_ErrorNo);
			ecr_SendError(o_ErrorNo);
			ret_Trans = CUSTOMER_NOK;
		}
		goto cleanup;
	}
	////
	ret_Trans = ecr_Get_Data();

cleanup:
	return ret_Trans;
}


int ecr_OpenSerial(unsigned char i_byPortIndex) {
	unsigned char byRet = FAIL;
	int iBaudRate;  //9600
	char szConfig[20] = { 0 };
	
	if(terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_PAND) {
		iBaudRate = 38400;
		strcpy(stxPCPOS, "17");
	} else if(terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_SAMAN) {
		iBaudRate = 19200;
		strcpy(stxPCPOS, "02");
	} else if(terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_KICCC) {
		iBaudRate = 115200;
		strcpy(stxPCPOS, "02");
	} else if(terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		iBaudRate = 115200;
		strcpy(stxPCPOS, "7b");
	}
	//else if(terminalConfig.byECR_EXT_Device ==_MI2_ECR_EXT_DEVICE_TYPE_RAHAN)
	
	sprintf(szConfig,"%d,8,n,1",iBaudRate);
	byRet = pal_serial_open(i_byPortIndex,(unsigned char*)szConfig);
	
	if (byRet != SUCCESSFULL) {
		return FAIL;
	}

	return SUCCESSFULL;
}

int ecr_CloseSerial(unsigned char i_byPortIndex) {
	unsigned char byRet = FAIL;
	byRet = pal_serial_close(i_byPortIndex);

	if (byRet != SUCCESSFULL)
		return FAIL;

	return SUCCESSFULL;
}

int ecr_ResetSerial(unsigned short i_byPortIndex) {
	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) {// SERIAL
		unsigned char byRet = FAIL;

		byRet = ecr_CloseSerial((char)terminalConfig.uECRPort);
		if (byRet != SUCCESSFULL) {
			return FAIL;
		}
		byRet = ecr_OpenSerial((char)terminalConfig.uECRPort);

		if (byRet != SUCCESSFULL) {
			return FAIL;
		}

		return SUCCESSFULL;
	}//end of SERIAL


	if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN) { //LAN
		return SUCCESSFULL;
	}//end of LAN

	return FAIL;
}

void ecr_ConfigurateSerialPort(unsigned char i_byPortIndex) {
	int nPortIndex = 0;
    int iBoudRate=9600;
	switch(i_byPortIndex) {
	case SERIAL_PORT_COM_1: //COM1 check
		nPortIndex = 0;
		break;
	
	case SERIAL_PORT_COM_7:
		nPortIndex = COM_BT;
		break;
	
	default:
		nPortIndex = 0;
	}	
	return;
}

