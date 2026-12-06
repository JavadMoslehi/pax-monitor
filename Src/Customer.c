#include "../Inc/Customer.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "pal/pal_magcard.h"
#include "hps/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(cust_rrn_pool, 16u, 8u)
#include "pal/pal_timer.h"
//=============================================================================
#include "../Inc/Common.h"
#include "../Inc/net.h"
#include "../Inc/EventManagement.h"
#include "../Inc/Utility.h"
#include "../Inc/Wifi.h"
#include "../Inc/wl.h"
#include "../Inc/FontManagement.h"
#include "../Inc/FileManagement.h"
#include <arabic_farsi_api.h>
#include "../Inc/Reciept.h"
#include "../Inc/Iso8583Message.h"
#include "../Inc/Transaction.h"
//=============================================================================
unsigned char hasBeenEnteredPin1ByPos;

extern GAS_MOVAZE_ITEM  g_GasMovazeItemObj;
extern GAS_SILANDR_ITEM  g_GasSilandrItemObj;
extern GAS_MOVAZE  g_GasMovazeObj;
extern GAS_SILANDR  g_GasSilandrObj;
extern OIL_INQUIRY  g_OilInquiryObj;
//=============================================================================================================
extern bool repscroll_HeaderMustPrint ;//defined in PrintForm....(F.F.)
//=============================================================================================================
int _Rep_Trans_Scroll_AllCount;
int _Rep_Trans_Scroll_SaleCount;
int _Rep_Trans_Scroll_ChargeCount;
int _Rep_Trans_Scroll_BillCount;
char _Rep_Trans_Scroll_Positions[100];
//=============================================================================================================
char pinpadRecieveData[256];
//=============================================================================================================
int pinpadCommunication_receiveData(const char* szSend, int nTimeout, int nField, bool bSec, const char* amt, bool bPos) {
	char amount[12 + 1] = { 0 };
	int ret = 0;
	char* p = pinpadRecieveData;
	int cBuff = 0;
	char keyPressedOnPosByUser;
	//char szAmount[13] = { 0 };
	//strcpy(szAmount, amt);

	
	
	hasBeenEnteredPin1ByPos = false;
	//v4.3.1-PF990610
	if (bPos && (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE && terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS)) {//swipe card on pos && simultaneous pin
		//ret = ui_GetPin(customer_magneticCard_plainedTextPin1, nField, bSec, amt);
		char szEnteredPin[4 + 1] = { 0 };
		char szDisplayPin[4 + 1] = { 0 };
		char buffer[32] = { 0 };
		char bufferAmt[16 + 1] = { 0 };

		Timer timer;
		int nPinLength;
		int i;
		//char c;



		int nL = 0;
		int PPret;

		int nLine1 = TR("مبلغ (ریال):", "Please Enter PIN");
		int nLine2 = bSec ? TR("لطفا رمز خودرا واردکنید", "Please Enter PIN") : -1;

		timer_setTimerNumber(&timer, 0);
		timer_setTimeOut(&timer, 25 SECONDS);
		timer_start(&timer);

		keyboard_clearBuffer();
		screen_clear();
		if (nLine1 == TR("مبلغ (ریال):", "Please Enter PIN")) {
			if (nLine2 != -1) {
				screen_arabicFont_setReverseMode(1, 1);
				screen_showStringOnCenter(0, TR_CP1256("خرید شارژ", "Print Balance Wage"));
				screen_arabicFont_setReverseMode(0, 1);
			} /* else {
			  screen_arabicFont_setReverseMode(1, 1);
			  displayShowText(0, 0, TR_CP1256("نامعتبر است", "Response Code Reversal Balance Is Invalid 13"));
			  screen_arabicFont_setReverseMode(0, 1);
			  }
			  */
			strcpy(amount, amt);
			if (amount) {
				char* p = amount;
				char tmp[32] = { 0 };
				strcpy(buffer, TR_CP1256("مبلغ (ریال): ", "Amount (Rial): "));
				/* already CP1256 */
				while (*p == '0') p++;
				strcpy(bufferAmt, ((*p) ? p : "0"));
				common_ThousandsGroup(bufferAmt, tmp);

				if ((int)(strlen(buffer) + strlen(tmp)) < screen_getRowHeight()) {
					strcat(buffer, tmp);
				}
				else {
					memset(buffer, 0, sizeof(buffer));
					strcpy(buffer, tmp);
					strcat(buffer, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));
				}

				switch (screen_isColor()) {
				case true:

					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
					screen_arabicFont_setReverseMode(1, 1);
					screen_showStringOnCenter(0, buffer);
					screen_arabicFont_setReverseMode(0, 1);
	
					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
					break;
				case false:
					screen_arabicFont_setReverseMode(1, 1);
					screen_showStringOnCenter(0, buffer);
					screen_arabicFont_setReverseMode(0, 1);
					break;
				}
			}


			displayShowText(1, 0, TR_CP1256("ورود مبلغ(ریال)", "Enter PIN"));

			screen_arabicFont_setReverseMode(1, 1);
			switch (screen_isColor()) {
			case true:
				screen_showStringOnCenter(4, TR_CP1256("کارمزد موجودی 0441 ریال", "Enter PIN By Customer"));
				break;
			case false:
				screen_showStringOnCenter(3, TR_CP1256("کارمزد موجودی 0441 ریال", "Enter PIN By Customer"));
				break;
			}
			screen_arabicFont_setReverseMode(0, 1);
			nL = 2;
		}






		//kbmute(1);
		while (!timer_isTimedOut(&timer)) {
			memset(szDisplayPin, ' ', sizeof(szDisplayPin));
			if ((nPinLength = strlen(szEnteredPin)) == 4) {
				memset(szDisplayPin, '*', 4);
			}
			else {
				//szDisplayPin[0] = '_';
				for (i = 1; i <= nPinLength; i++) {
					szDisplayPin[i] = '*';
				}
			}
			szDisplayPin[4] = '\0';

			ScrClrRect(0, nL * ((screen_getRowHeight() - screen_getRowHeight() / 6) / 2), 320, (nL + 1) * ((screen_getRowHeight() - screen_getRowHeight() / 6) / 2));
			displayGetTextCenter(nL, szDisplayPin);
			
			
			while (!(keyPressedOnPosByUser = keyboard_getKey())) {
				if (timer_isTimedOut(&timer)) {
					return false;
				}

				//=====================================================================================================
				///////////PinPad
				PPret = pal_serial_recv(PINPAD, p + cBuff, 256 - cBuff, 100);
				if (PPret < 0) {
					////khata dar bargharariye ertebat
					//uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("لغو عملیات توسط کاربر", "Pp Error Connection Failed"));
					//return 0;
				}
				else if (PPret == 0) {
					//break;
				}
				else {
					if (cBuff == 0) {
						while (*p != '\x02') {
							p++;
							PPret--;
							if (PPret == 0) {
								break;
							}
						}
					}
					if (PPret > 0) {
						cBuff += PPret;
						if (strchr(p, '\x04')) {
							goto cleanupPinPad;
						}
					}
				}
				//////////////////
				//timer_createDelay(100);
				continue;
			}

			if (keyPressedOnPosByUser != NULL) {
				hasBeenEnteredPin1ByPos = true;
			}

			switch (keyPressedOnPosByUser) {
			case KBD_KEY0:case KBD_KEY1:case KBD_KEY2:case KBD_KEY3:case KBD_KEY4:
			case KBD_KEY5:case KBD_KEY6:case KBD_KEY7:case KBD_KEY8:case KBD_KEY9:
				if (nPinLength < 4) {
					szEnteredPin[nPinLength] = keyPressedOnPosByUser - KBD_KEY0 + '0';
					szEnteredPin[nPinLength + 1] = '\0';
				}
				break;
			case KBD_ENTER:
				if (nPinLength == 4) {
					strcpy(customer_magneticCard_plainedTextPin1, szEnteredPin);
					return true;
				}
				break;
			case KBD_CLEAR:
				if (nPinLength > 0) {
					szEnteredPin[nPinLength - 1] = '\0';
				}
				break;
			case KBD_CANCEL:
				return false;
				// case KBD_TIMEOUT:
				// return false;
			}
		}
	}
	else {


		while (nTimeout-- > 0) {
			ret = pal_serial_recv(PINPAD, p + cBuff, 256 - cBuff, 1000); //300
																   /////////////////////////
																   //test
																   /*
																   {
																   char buff[2048] = { 0 };
																   bin2hex(buff, p, strlen(p));
																   DEBUG("Received");
																   DEBUGDWORD(ret);
																   DEBUGDWORD(strlen(p));
																   DEBUG(buff);
																   //DEBUG_RS232(buff);
																   }
																   */
																   /////////////////////////

																   //DEBUGDWORD(ret);
			if (ret < 0) {
				if (ret == -255) {
					continue;
				}
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("لغو عملیات توسط کاربر", "Pp Error Connection Failed"));
				return 0;
			}
			else if (ret == 0) {
				//break;
			}
			else {
				if (cBuff == 0) {
					while (*p != '\x02') {
						p++;
						ret--;
						if (ret == 0)
							break;
					}
				}
				if (ret > 0) {
					cBuff += ret;
					if (strchr(p, '\x04')) {
						goto cleanupPinPad;
					}
				}
			}
		}
	}








	/////////////////////////////////
	/*
	//test
	#ifdef _DEBUG_ON_RS232
	{
	char buff[2048] = { 0 };
	DEBUG("Received");
	DEBUGDWORD(strlen(p));
	bin2hex(buff, p, strlen(p));
	DEBUG_RS232(buff);
	}
	#endif
	*/
	/////////////////////////////////

cleanupPinPad:
	if (cBuff == 0 || (*p != '\x02') || 0 == strchr(p + 1, '\x04')) {
		cBuff = 0;
		memset(pinpadRecieveData, 0, 256);
		return 0;
	}

	//if (!terminalConfig_getKeyBeepStatus())
	//kbmute(0);

	return (*szSend == *pinpadRecieveData);

//cleanupPos:
	cBuff = 0;
	memset(pinpadRecieveData, 0, 256);
	//if (!terminalConfig_getKeyBeepStatus())
	//kbmute(0);

	//send Cancel to PP
	{

	}
	//
	return ret;
}
int pinpadCommunication_sendData(const char *sendingDataArray, int sendingDataArrayLength) {
	int ret;
	pal_serial_open(PINPAD, "115200,8,n,1"); 
	if ((ret = pal_serial_send(PINPAD,(unsigned char *)sendingDataArray, (unsigned short)sendingDataArrayLength)) == (-1)) {
		if ((ret = pal_serial_open(PINPAD, "115200,8,n,1")) != 0) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("لغو عملیات توسط کاربر", "Pp Error Connection Failed"));
			return false;
		}
		if (0 >= (ret = pal_serial_send(PINPAD,(unsigned char *)sendingDataArray, (unsigned short)sendingDataArrayLength))) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("لغو عملیات توسط کاربر", "Pp Error Connection Failed"));
			return false;
		}
		DEBUG("protSends err");
		DEBUGDWORD(ret);
	} else if (ret != 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("لغو عملیات توسط کاربر", "Pp Error Connection Failed"));
		return false;
	}
	return true;
}
unsigned char pinpadCommunication_isPinpadExists() {
	char tmpBuffer[1024] = { 0 };
	int nTimeout;

	screen_clear();
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("خاموش شود", "In Searching Pinpad")/*TR("پین پد اشتباه است", "Wait For Pinpad")*/);



	strcpy(tmpBuffer, "\x02\x45\x43\x48\x4F\x04"/*ECHO Command*/);
	if (!pinpadCommunication_sendData(tmpBuffer, 6)) {

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("درانتظار پاسخ از پین پد", "Pinpad Not Found"));
		return false;
	}



	//v4.3.1-PF990610
	nTimeout = 6;
	memset(pinpadRecieveData, 0, 256);
	if (!pinpadCommunication_receiveData(tmpBuffer, nTimeout, false, false, NULL, false)) {

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("درانتظار پاسخ از پین پد", "Pinpad Not Found"));
		return false;
	}




	if (strncmp("OK", pinpadRecieveData + 1, 2)) {

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("درانتظار پاسخ از پین پد", "Pinpad Not Found"));
		return false;
	}


	return true;
}
int pinpadCommunication_getPinBlock(const char* amt, const char* szPAN, int nField, bool bSec) {
	char buffer[1024];
	char tmpBuffer[1024] = { 0 };
	int nTimeout;
	int ret;
	char* p;
	memset(buffer, 0, sizeof(buffer));
	buffer[0] = '\x02';
	sprintf(buffer + 1, "PINPAD*3*0*%s*%s*%d", amt ? amt : "000000000000", szPAN, strlen(szPAN));
	//sprintf(buffer + 1, "PINPAD*3*0*%s*%s*%d*%d", amt ? amt : "000000000000", szPAN, strlen(szPAN), timeout * 10);
	buffer[strlen(buffer)] = '\x04';
	
	screen_clear();
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("پین پد اشتباه است", "Wait For Pinpad"));

	//strcpy(tmpBuffer, "\x02\x45\x43\x48\x4F\x04"/*ECHO Command*/);
	//if (!pinpadCommunication_sendData(tmpBuffer, 6)) {
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("درانتظار پاسخ از پین پد", "Pinpad Not Found"));
	//	return false;
	//}
	////v4.3.1-PF990610
	//nTimeout = 6;
	//memset(pinpadRecieveData, 0, 256);
	//if (!pinpadCommunication_receiveData(tmpBuffer, nTimeout, nField, bSec, amt, false)) {
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("درانتظار پاسخ از پین پد", "Pinpad Not Found"));
	//	return false;
	//}
	//if (strncmp("OK", pinpadRecieveData + 1, 2)) {
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("درانتظار پاسخ از پین پد", "Pinpad Not Found"));
	//	return false;
	//}

	////FARROKHI-pinpad
	///*
	//ret = pinpadCommunication_sendData(buffer, strlen(buffer), 20);
	//if(ret == 2)
	//{
	//return 2;
	//}
	//else if(!ret)
	//{
	//uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("پین پد در دسترس نیست", "Operation Failed"));
	//return 0;
	//}
	//*/



	//v4.3.1-PF990610
	if (!pinpadCommunication_sendData(buffer, strlen(buffer))) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("درانتظار پاسخ از پین پد", "Pinpad Not Found"));
		return false;
	}


	nTimeout = 60;
	memset(pinpadRecieveData, 0, 256);
	ret = pinpadCommunication_receiveData(buffer, nTimeout, nField, bSec, amt, true);




	if (ret == 2) {//Pos Pin receive Successful
		memset(customer_magneticCard_cipheredTextPin1, 0, sizeof(customer_magneticCard_cipheredTextPin1));
		return true;
	}
	else if (ret < 0) { //Pos Pin receive Failed
		return false;
	}
	else if (ret == 1) {//PP receive Successful
						////TODO: This line has been commented by Moslehi
						//memset(customer_magneticCard_plainedTextPin1, 0, sizeof(customer_magneticCard_plainedTextPin1));


		if (hasBeenEnteredPin1ByPos == true) {
			memset(buffer, 0, sizeof(buffer));
			memset(customer_magneticCard_cipheredTextPin1, 0, sizeof(customer_magneticCard_cipheredTextPin1));
			return true;
		}
		else {
			;
		}
	}
	else if (ret == 0) { //PP receive Failed
						 ////TODO: Added by Moslehi, This beloow line must will be commented
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("پین پد در دسترس نیست", "Operation Failed"));
		return false;
	}

	/*
	if (!pinpadCommunication_sendData(buffer, strlen(buffer), 20, nField, bSec, amt)) {
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("پین پد در دسترس نیست", "Operation Failed"));
	return 0;
	}
	*/

	//v4.0.1
	//DEBUG(pinpadRecieveData);
	if (strncmp(pinpadRecieveData + 1, "0000000000000000", 16) == 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("پاسخی دریافت نشد", "Pinpad Customer Cancel")); //TR("پین پد در دسترس نیست", "Operation Failed")
		return false;
	}
	else if (strncmp(pinpadRecieveData + 1, "1111111111111111", 16) == 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, TR("ترازو پند", "Pp Card Reading Error"));
		return false;
	}



	p = pinpadRecieveData + 1;

	{
		char* pCust = customer_magneticCard_track2;

		int index = 37;

		memset(customer_magneticCard_track2, 0, sizeof(customer_magneticCard_track2));

		while (*p != '*' && index-- > 0)
			* pCust++ = *p++;
	}
	if (*p != '*') {
		return false;
	}

	memset(customer_magneticCard_cipheredTextPin1, 0, sizeof(customer_magneticCard_cipheredTextPin1));
	strncpy(customer_magneticCard_cipheredTextPin1, p + 1, 16);

	return true;
}
//=============================================================================================================
//=================================================================================================
char* cust_GenerateAndSetRRNForTransaction(Transaction *transaction) {
	char* referenceNumber = (char *)cust_rrn_pool_malloc(sizeof(char) * (12 + 1));
	//=============================================================================================
	{
		int randomNumber = common_GenerateRandomNumber(10000, 100000, transaction->solarDateTime);
		char stringOfRandomNumber[5 + 1];
		memset(&stringOfRandomNumber, 0, sizeof(stringOfRandomNumber));
		sprintf(stringOfRandomNumber, "%05d", randomNumber);
		memcpy(referenceNumber + 0, stringOfRandomNumber, 5);
	}
	//=============================================================================================
	{
		int spentDaysFromStartingSolarYear = dateTime_getSpentDaysFromStartOfSolarYear(&transaction->solarDateTime);
		char stringOfSpentDaysFromStartingSolarYear[3 + 1];
		sprintf(stringOfSpentDaysFromStartingSolarYear, "%03d", spentDaysFromStartingSolarYear);
		memcpy(referenceNumber + 0 + 5, stringOfSpentDaysFromStartingSolarYear, 3);
	}
	//=============================================================================================
	{
		char stringOfAuditNumber[12 + 1];
		char twoLastDigitsOfAuditNumber[2 + 1];

		memset(&stringOfAuditNumber, 0, sizeof(stringOfAuditNumber));
		memset(&twoLastDigitsOfAuditNumber, 0, sizeof(twoLastDigitsOfAuditNumber));
		
		sprintf(stringOfAuditNumber, "%d", transaction->traceNumber);//sprintf(stringOfAuditNumber, "%lld", transaction->auditNumber);
		
		if (strlen(stringOfAuditNumber) > 1) {
			memcpy(twoLastDigitsOfAuditNumber, stringOfAuditNumber + (strlen(stringOfAuditNumber) - 2), 2);
		}
		else {
			twoLastDigitsOfAuditNumber[0] = '0';
			twoLastDigitsOfAuditNumber[1] = stringOfAuditNumber[0];
		}
		memcpy(referenceNumber + 0 + 5 + 3, twoLastDigitsOfAuditNumber, 2);
	}
	//=============================================================================================
	{
		char stringOfTransactionSeconds[2 + 1];
		memset(&stringOfTransactionSeconds, 0, sizeof(stringOfTransactionSeconds));
		sprintf(stringOfTransactionSeconds, "%02d", transaction->solarDateTime.seconds);
		memcpy(referenceNumber + 0 + 5 + 3 + 2, stringOfTransactionSeconds, 2);
	}
	//=============================================================================================
	referenceNumber[0 + 5 + 3 + 2 + 2] = '\0';
	//=============================================================================================
	transaction_setReferenceNumber(transaction, referenceNumber);
	//=============================================================================================
	return referenceNumber;
}
//=============================================================================
//=============================================================================
int cust_ChangeAutoConnectionType(int bFlagConnect, int TryCount) {
	int bConnect = false;
	int i = 0;
	int ret = -1;

	m_ForceDisconnect = true;
	if (terminalConfig_getAutoChangeConnectionTypeStatus() == false) {
		return -1;
	}

	for(i = 0 ; i < TryCount ; i++) {
		if (uiShowDialog(DIALOG_OK_CANCEL, 1, TR("گزارش براساس تاریخ-ساعت", "Changed Connection"))) {
			if(terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				int res = -1;
				res = merchant_ChangeConnectionType(CONNECTION_TYPE_WIFI);
				if(res != -1) {
					RouteSetDefault(WIFI_ROUTE_NUM);
					terminalConfig_saveFile();
					screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_ENABLE);
					m_AutoChangeConnection = true;
					ret = res;
					break;
				}
			} else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
				int res = -1;
				res = merchant_ChangeConnectionType(CONNECTION_TYPE_GPRS);
				if(res != -1) {
					RouteSetDefault(GPRS_ROUTE_NUM);
					terminalConfig_saveFile();
					screen_icon_set(SCREEN_ICON_SIGNAL, SCREEN_ICON_ENABLE);
					m_AutoChangeConnection = true;
					ret = res;
					break;
				}
			}

			if (bFlagConnect) {
				bConnect = net_connect();
				if (bConnect) {
					break;
				}
			} else {
				if (ret == 1) {
					break;
				}
			}
		} else {
			ret = -1;
			break;
		}
	}
	return ret;
}
bool cust_CheckTransLimit(Transaction* pti) {
	//TODO: Added for handling flash memory pos and maximum file transactions
	int maximumFileCount = 0;
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
	maximumFileCount = MAX_FILE_COUNT;
		break;
	case DEVICE_MODEL_S910_COLOR:
	maximumFileCount = MAX_FILE_COUNT / 8;
		break;
	case DEVICE_MODEL_S910_MONO:
    maximumFileCount = MAX_FILE_COUNT / 16;
		break;
	}

	if (terminalConfig_getMerchantCurrentShift(pti->terminalId)->shiftNumber == 0) {
		merchant_LoadCurrentShift(pti->terminalId);
	}
	
	//if (fexist(FILE_NAME_OF_LAST_TRANSACTION) == -1) {
	//	return true;
	//}
	//BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS
	if (fileManagement_getFileSizeByName((char *)terminalConfig_getAllTransactionsFileName(pti->terminalId)) >=
		(int)(/*MAX_FILE_COUNT*/(maximumFileCount - 1) * sizeof(Transaction))) {//BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS
		;
	} else {
		return true;
	}
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("تراکنش ناشناخته", "Error Trans Limit"), TR("در حال انجام", "Error Trans Limit"));
	return false;
}
bool cust_CheckShiftLimit(const char* szTerminalID) {
	if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber >= MAX_SHIFTS) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("انتخاب پذیرنده", "Shift Number Limit"), TR("سقف تعداد شیفتها", "Shift Number Limit"));
		return false;
	}
	return true;
}
void cust_CustomerReset(void) {
    memset(customer_magneticCard_track2, NULL, sizeof(customer_magneticCard_track2));
    memset(customer_magneticCard_plainedTextPin1, NULL, sizeof(customer_magneticCard_plainedTextPin1));
}
//this is main function
bool cust_GetPin(bool bSec, char* amt) { //Reworked //v2.2.30-PF990624
	bool ret = true;
	//   return ui_GetPin(customer_plainedPin1, bSec, amt);
	switch (terminalConfig.reserved[15]) {
	case SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE:
	{
		if (!strlen(customer_magneticCard_track2)) {
			magneticCardReader_reset();
			ui_ShowSwipeMagnet();
			if (!magneticCardReader_read(customer_magneticCard_track2)) {
				return false;
			}
		}
		ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt);
	}
	break;
	case SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE:
	{
		if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE
			&&
			terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {

			if (!strlen(customer_magneticCard_track2)) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					return false;
				}
			}
			//Pin-Pad
			if (!pinpadCommunication_getPinBlock(amt, customer_magneticCard_track2, false, bSec)) {
				ret = false;
			}
			
			if (!strlen(customer_magneticCard_plainedTextPin1)) {
				if (!strlen(customer_magneticCard_cipheredTextPin1) || !strcmp(customer_magneticCard_track2, "0")) {
					if (ret != false)
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ورود همزمان رمز", "Pinpad Data Wrong"), TR("اطلاعات دریافتی از", "Pinpad Data Wrong"));
					ret = false;
				}
			}
			//pthread_cond_broadcast(&_cond);
		}
		//==========================================================================================
		else if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE && terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
			if (strlen(customer_magneticCard_track2) == 0) {
				strcpy(customer_magneticCard_track2, "0");
			}
			//Pin-Pad
			if (!pinpadCommunication_getPinBlock(amt, customer_magneticCard_track2, false, bSec)) {
				ret = false;
			}

			if (!strlen(customer_magneticCard_plainedTextPin1)) {
				if (!strlen(customer_magneticCard_cipheredTextPin1) || !strcmp(customer_magneticCard_track2, "0")) {
					if (ret != false)
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ورود همزمان رمز", "Pinpad Data Wrong"), TR("اطلاعات دریافتی از", "Pinpad Data Wrong"));
					ret = false;
				}
			}
			//pthread_cond_broadcast(&_cond);
		}
		//==========================================================================================
		else if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE && terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
			if (!strlen(customer_magneticCard_track2)) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					return false;
				}
			}
			//Pin-Pad
			if (!pinpadCommunication_getPinBlock(amt, customer_magneticCard_track2, false, bSec)) {
				ret = false;
			}
			if (!strlen(customer_magneticCard_plainedTextPin1)) {//v4.3.1-PF990610		
				if (!strlen(customer_magneticCard_cipheredTextPin1) || !strcmp(customer_magneticCard_track2, "0")) { //v4.0.1
					if (ret != false) //v4.0.5-PF981226
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ورود همزمان رمز", "Pinpad Data Wrong"), TR("اطلاعات دریافتی از", "Pinpad Data Wrong"));
					ret = false;
				}
			}
			//pthread_cond_broadcast(&_cond);
		}
		//==========================================================================================
		else if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE && terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
			//Poshtibani nemishavad
			ret = false;
		}
	}
	break;
	}


	return ret;
}
//this is test function for handling 76 response and no pin transaction
bool cust_GetPinForKahroba(Transaction* thisTransaction, bool bSec, char* amt) {
	bool ret = true;
	//   return ui_GetPin(customer_plainedPin1, bSec, amt);
	switch (terminalConfig.reserved[15]) {
	case SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE:
		if (!strlen(customer_magneticCard_track2)) {
			LOG_MARK(LOG_MOD_CARD);
			//magneticCardReader_reset();
			//ui_ShowSwipeMagnet();
			//if (!magneticCardReader_read(customer_magneticCard_track2)) {
			//	return false;
			//}
			magneticCardReader_reset();
			ui_ShowSwipeMagnet();
			//if (!magneticCardReader_read(customer_magneticCard_track2)) {

			//ui_showApproximateSmartCardOrMobile();
			if (customer_tapKahrobaOrSwipeMagneticCard(thisTransaction, customer_magneticCard_track2) != 0) {
				LOG_MARK(LOG_MOD_CARD);
				return false;
			}
		}
		LOG_DBG(LOG_MOD_CARD, "pinRequirement: %s", string_boolalpha(transaction_kahroba_getPinRequirement(thisTransaction)));
		switch (transaction_isKahroba(thisTransaction)) {
		case true:
			transaction_kahroba_getPinRequirement(thisTransaction)
				?
				(ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt))
				:
				NULL;
			LOG_DBG(LOG_MOD_CARD, "ret: %s", string_boolalpha(ret));
			break;
		case false:
			ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt);
			LOG_DBG(LOG_MOD_CARD, "ret: %s", string_boolalpha(ret));
			break;
		}

		//if (transaction_isKahroba(thisTransaction) && transaction_kahroba_getPinRequirement(thisTransaction)) {
		//	ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt);
		//	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %s", string_boolalpha(ret));
		//}
		//else {
		//	ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt);
		//	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %s", string_boolalpha(ret));
		//}
		break;
	case SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE:
	{
		if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE
			&&
			terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {

			if (!strlen(customer_magneticCard_track2)) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					return false;
				}
			}
			//Pin-Pad
			if (!pinpadCommunication_getPinBlock(amt, customer_magneticCard_track2, false, bSec)) {
				ret = false;
			}

			if (!strlen(customer_magneticCard_plainedTextPin1)) {
				if (!strlen(customer_magneticCard_cipheredTextPin1) || !strcmp(customer_magneticCard_track2, "0")) {
					if (ret != false)
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ورود همزمان رمز", "Pinpad Data Wrong"), TR("اطلاعات دریافتی از", "Pinpad Data Wrong"));
					ret = false;
				}
			}
			//pthread_cond_broadcast(&_cond);
		}
		//==========================================================================================
		else if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE && terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
			if (strlen(customer_magneticCard_track2) == 0) {
				strcpy(customer_magneticCard_track2, "0");
			}
			//Pin-Pad
			if (!pinpadCommunication_getPinBlock(amt, customer_magneticCard_track2, false, bSec)) {
				ret = false;
			}

			if (!strlen(customer_magneticCard_plainedTextPin1)) {
				if (!strlen(customer_magneticCard_cipheredTextPin1) || !strcmp(customer_magneticCard_track2, "0")) {
					if (ret != false)
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ورود همزمان رمز", "Pinpad Data Wrong"), TR("اطلاعات دریافتی از", "Pinpad Data Wrong"));
					ret = false;
				}
			}
			//pthread_cond_broadcast(&_cond);
		}
		//==========================================================================================
		else if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE && terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
			if (!strlen(customer_magneticCard_track2)) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					return false;
				}
			}
			//Pin-Pad
			if (!pinpadCommunication_getPinBlock(amt, customer_magneticCard_track2, false, bSec)) {
				ret = false;
			}
			if (!strlen(customer_magneticCard_plainedTextPin1)) {//v4.3.1-PF990610		
				if (!strlen(customer_magneticCard_cipheredTextPin1) || !strcmp(customer_magneticCard_track2, "0")) { //v4.0.1
					if (ret != false) //v4.0.5-PF981226
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ورود همزمان رمز", "Pinpad Data Wrong"), TR("اطلاعات دریافتی از", "Pinpad Data Wrong"));
					ret = false;
				}
			}
			//pthread_cond_broadcast(&_cond);
		}
		//==========================================================================================
		else if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE && terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
			//Poshtibani nemishavad
			ret = false;
		}
	}
	break;
	}
	return ret;
}


bool cust_CheckPrinterPaper(void) {
    while (printer_isExsitPaper() == false) {
		if (!uiShowDialog(DIALOG_CANCEL_OK, 2, TR("کارمزد: 0441 ریال", "Out of Paper"), TR("کاغذ تمام شد", "Try Again"))) {
            return false;
        }
    }
    return true;
}
void customer_initializeTransaction(Transaction* transaction, char cIsoMsgType) {
	strcpy(transaction->track2, customer_magneticCard_track2);
	strcpy(transaction->encryptedPin1, customer_magneticCard_plainedTextPin1);
	




	transaction->cIsoMsgType = cIsoMsgType;

	transaction->processCode = -1;

	transaction->actionCode = -1;

	strcpy(transaction->balance, "000000000000");

	transaction->OperatorType = OPERATOR_INVALID;

	transaction->communicationError = 0;


	switch (transaction->cIsoMsgType) {
	case isoEmvFinancial:
	case isoSale:
	case isoSalewID:
		break;
	default:
		terminal_getDateTime(&transaction->gregorianDateTime);
		dateTime_convertDateFromGregorianToPersian(&transaction->solarDateTime, &transaction->gregorianDateTime);
		break;
	}
	//terminal_getDateTime(&transaction->gregorianDateTime);
	//dateTime_convertDateFromGregorianToPersian(&transaction->solarDateTime, &transaction->gregorianDateTime);


	switch (transaction->cIsoMsgType) {
	case isoManagement:
		break;
	default:
		transaction->traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
		break;
	}

	transaction->bSecondaryPrint = false;

	transaction->messageTypeId = 0;

	transaction->nPrintType = PRINT_TYPE_FULL;

	transaction->bIsReversal = false;

	memset(transaction->field46, 0, sizeof(transaction->field46));

	memset(transaction->reserved, 0, sizeof(transaction->reserved));

	memset(transaction->referenceNumber, 0, sizeof(transaction->referenceNumber));
	terminalConfig_setSpecialTpduStatus(false);

	if (terminalConfig_getShiftStatus() == true) {
		transaction->nShift = terminalConfig_getMerchantCurrentShift(transaction->terminalId)->shiftNumber;
	}
	

	if (strlen(terminalConfig_getPosId()) != 0) {
		strcpy(transaction->posId, terminalConfig_getPosId());
	}
	else {
		memset(transaction->posId, 0, strlen(transaction->posId));
	}
	if (!transaction->testStatus) {
		terminalConfig_saveFile();
	}

}
//Gas========================================================================================
//==================================================================================================
//==================================================================================================
//==================================================================================================
//==================================================================================================
//==================================================================================================
int read_delimilator(char* begin, char* out, char delimitor, int skip) {
	char *end;
	if (begin == NULL) {
		return -1;
	}

	end = strchr(begin, delimitor);
	if (end != NULL) {
		int len = end - begin;
		if (skip == 0) {
			memcpy(out, begin, len);
			out[len] = 0;
		}
		return len;
	} else {
		return 0;
	}
}
//==================================================================================================
CustomerResult customer_bakery_printCurrentTurnForCustomer() {
	return CUSTOMER_OK;
}
CustomerResult customer_turning_printCurrentTurnForCustomer() {
	printform_printCurrentTurnOfBusinessTurning(NULL, 0);
	return CUSTOMER_OK;
}
CustomerResult customer_purchase(bool bWID, bool bPcPos) {
	LOG_DBG(LOG_MOD_CUSTOMER, "bWID: %s", string_boolalpha(bWID));
	LOG_DBG(LOG_MOD_CUSTOMER, "bPcPos: %s", string_boolalpha(bPcPos));

	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = { 0 };
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	unsigned char CustomerRecieptStatus = 0;
	//----------------------------------------------------------------------------------------------------------------
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();
	//----------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	terminal_getDateTime(&transaction.gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&transaction.solarDateTime, &transaction.gregorianDateTime);
		//----------------------------------------------------------------------------------------------------------------
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
		ret = CUSTOMER_OK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.terminalId: %s", transaction.terminalId);
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.merchantId: %s", transaction.merchantId);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (cust_CheckTransLimit(&transaction) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (0) {}
	else {
		bool isMarket = false;
		if (bWID) {
			isMarket = false;
		}
		else {
			isMarket = true;
		}
		if (0) {}
		else {
			if (!ui_GetAmount(transaction.amount, isMarket)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		if (!ui_GetAmountBonus(transaction.balance)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		strcpy(amtBalance, transaction.balance);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (bWID) {
		if (0) {}
		else {
			//========================================================================================================
			if (!ui_GetSaleID(transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			//========================================================================================================
			if (0) {}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		common_AddAmounts(transaction.amount, transaction.balance, amt);
	}
	else {
		strcpy(amt, transaction.amount);
	}
	//----------------------------------------------------------------------------------------------------------------
	screen_clear();
	//if (!cust_GetPin(false, amt)) {
	if (!cust_GetPinForKahroba(&transaction, false, amt)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (0) {}
	//----------------------------------------------------------------------------------------------------------------

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&transaction);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	transaction.testStatus = false;



	switch (transaction_isKahroba(&transaction)) {
	case true:
		customer_initializeTransaction(&transaction, isoEmvFinancial);
		break;
	case false:
		customer_initializeTransaction(&transaction, bWID ? isoSalewID : isoSale);
		break;
	}

	//cust_GenerateAndSetRRNForTransaction(&tran_info);//tran_GenerateAndSetRRN(&Tran_Gas_Info);

	if (!terminalConfig_printHasCondition(&transaction)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	//else if (terminalConfig_printHasCondition(&transaction) == 2) {
	//	terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
	//}



	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
		//	printform_PrePrint(&transaction);
	}

	if (0) {}

	if (terminalConfig.reserved[17] == true) {
		strcpy(transaction.balance, amtBalance);
	}

	transaction_send(&transaction, bConnect);


	if (transaction_isKahroba(&transaction) && (transaction.actionCode == 76) && (transaction_kahroba_getPinRequirement(&transaction) == false)) {
		//================================================================
		transaction_kahroba_setPinRequirement(&transaction, true);
		//================================================================
		transaction_debug(&transaction);
		//================================================================
		screen_clear();
		//if (!cust_GetPin(false, amt)) {
		if (!cust_GetPinForKahroba(&transaction, false, transaction.amount)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		//================================================================
		strcpy(transaction.encryptedPin1, customer_magneticCard_plainedTextPin1);
		//================================================================
		transaction.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
		terminalConfig_saveFile();
		//================================================================
		transaction_send(&transaction, bConnect);
		//================================================================
	}

	if (0) {}



	bool customerResult = customer_checkTransactionResult(&transaction);
	LOG_DBG(LOG_MOD_CUSTOMER, "customerResult: %s", string_boolalpha(customerResult));
	if (!transaction_isSuccessful(&transaction)) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if (terminal_checkIsThereAnyTransactionForSending()) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			int i = 0;
			for (i = 0; i < 1; i++) {
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
				if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					transaction_setOkLastTransaction();
					showMessageBox(TR("تراکنش اصلاحیه", "Merchant Reversal Success"), NULL, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					LOG_MARK(LOG_MOD_CUSTOMER);
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
		LOG_MARK(LOG_MOD_CUSTOMER);
	}
	else if (terminalConfig.reserved[17] == 0x01) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if (atoi(transaction.balance) > 0) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			if (uiShowDialog(DIALOG_CANCEL_OK, 2, TR("مبلغ انعام (ریال)", "Print Bonus Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
				LOG_MARK(LOG_MOD_CUSTOMER);
				printform_PrintBonus(&transaction);
			}
		}
	}
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult == true) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		return ret;
	}
	else {
		LOG_MARK(LOG_MOD_CUSTOMER);
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	LOG_MARK(LOG_MOD_CUSTOMER);
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
	LOG_DBG(LOG_MOD_CUSTOMER, "in to cleanup");
	if ((transaction_isKahroba(&transaction)) && (ret == CUSTOMER_NOK)) {
		transaction_setOkLastTransaction();
		LOG_DBG(LOG_MOD_CUSTOMER, "ret: %d", ret);
		net_disconnect();
		LOG_DBG(LOG_MOD_CUSTOMER, "ret: %d", ret);
		return ret;
	}
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	net_disconnect();
	//printform_PrePrint_Failed(&transaction, 0);
	if (printform_PrintReceiptHeader(&transaction) == true) {
		LOG_MARK(LOG_MOD_CUSTOMER);
		printform_PrintTransactionFailed(&transaction);
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "ret: %d", ret);
	return ret;
}


CustomerResult customer_termeCard_getBalance(void) {
	CustomerResult customerResult = CUSTOMER_OK;
	Transaction transaction;
	int bConnect = false;

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			customerResult = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}





	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x01)) {
		customerResult = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&transaction)) {
		customerResult = CUSTOMER_NOK;
		goto cleanup;
	}

	if (!cust_GetPin(true, 0)) {
		customerResult = CUSTOMER_NOK;
		goto cleanup;
	}

	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				customerResult = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	customer_initializeTransaction(&transaction, isoTermeCardInquiry);
	//cust_GenerateAndSetRRNForTransaction(&transaction);

	transaction_send(&transaction, bConnect);
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.amount: %s", transaction.amount);
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction.balance: %s", transaction.balance);


	customer_checkTransactionResult(&transaction);




	return customerResult;
cleanup:
	return customerResult;
}

















CustomerResult customer_account_getBalance(void) {
	CustomerResult customerResult = CUSTOMER_OK;
	Transaction transaction = {0};
	int bConnect = false;

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			customerResult = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x01)) {
		customerResult = false;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!cust_CheckTransLimit(&transaction)) {
		customerResult = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
    if (!cust_GetPin(true, 0)) {
		customerResult = CUSTOMER_NOK;
		goto cleanup;
    }
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
		||
		terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				customerResult = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	customer_initializeTransaction(&transaction, isoBalanceInquiry);
	//cust_GenerateAndSetRRNForTransaction(&tran_info);




	transaction_send(&transaction, bConnect);
    bool customerResponse = customer_checkTransactionResult(&transaction);
	if (customerResponse == true) {
		return customerResult;
	}
	else {
		goto cleanup;
	}


	return customerResult;
cleanup:
	
    return customerResult;
}
CustomerResult customer_normalCharge(Operator type, unsigned long amount) {
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction;
	int i;
	int nNumber;
	char sTemp[12 + 1];
	int bConnect = false;
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 1");
#endif

	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x02)) {
		ret = false;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 2, transaction.terminalId: %s", (const char*)(transaction.terminalId));
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 2, transaction.merchantId: %s", (const char*)(transaction.merchantId));
#endif
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 3");
#endif

	if ((nNumber = ui_GetNumberofCharges()) == 0) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 4, nNumber: %d", (int)(nNumber));
#endif

	sprintf(sTemp, "%012d", nNumber * amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 5, sTemp: %s", (const char*)(sTemp));
#endif
	if (!cust_GetPin(false, sTemp)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 6");
#endif
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 7");
#endif
	
	//printform_PrePrint(&transaction);

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 8");
#endif
	for (i = 0; i < nNumber; i++) {
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 9");
#endif
		customer_initializeTransaction(&transaction, isoNormalCharge);
		//cust_GenerateAndSetRRNForTransaction(&transaction);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 10");
#endif
		transaction.OperatorType = type;
		transaction.ServiceType = SERVICE_TYPE_CHARGE;
		sprintf(transaction.amount, "%012d", amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 11, transaction.amount: %s", (const char*)(transaction.amount));
#endif
		sprintf(transaction.balance, "%012d", amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_normalCharge() 12, tran_info.balance: %s", (const char*)(transaction.balance));
#endif
		if (!transaction_send(&transaction, bConnect)) {
			//goto cleanup;
		}

		bool customerResult = customer_checkTransactionResult(&transaction);
		if (transaction_isSuccessful(&transaction)) {
			net_disconnect(); //BUGGY
			timer_createDelay(500);
		}/* else {
			if (terminal_checkIsThereAnyTransactionForSending()) {  //-reversal BUGGY
				int i = 0;
				for (i = 0; i < 2; i++) {//v.j
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
					if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
						transaction_setOkLastTransaction();
						showMessageBox(TR("اخطار", "Transaction Response"), TR("تراکنش اصلاحیه", "Merchant Reversal Success"), MB_REVERSAL_SUCCESSFULL, TOP, NULL);
					} else {
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
						//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
						timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
						timer_start(&transactionReverseTimer);
					}
				}
			}
			ret = CUSTOMER_NOK;
			goto cleanup;
		}*/

		if (customerResult == true) {
			return ret;
		}
		else {
			goto cleanup;
		}

	}
cleanup:
	net_disconnect();

	printform_PrePrint_Failed_Charge(&transaction);
	return ret;
}
CustomerResult customer_directCharge(TopupType type, char* i_Amount, char* i_MobileNo, Operator o_OperatorType) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 1");
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() %s", (const char*)(i_Amount));
#endif

	unsigned long amount = 0;
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = {0};
	char sTemp[13] = { 0 };
	int bConnect = false;


	memset(&transaction, 0, sizeof(Transaction));

	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 2");
#endif
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x02)) {
		ret = false;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 3, transaction.terminalId: %s", (const char*)(transaction.terminalId));
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 4, transaction.merchantId: %s", (const char*)(transaction.merchantId));
#endif
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 5");
#endif

	common_ConvertString2Amount(i_Amount, &amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 6");
#endif

	sprintf(sTemp, "%012d", amount);
	if (!cust_GetPin(false, sTemp)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 7");
#endif
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 8");
#endif
	//printform_PrePrint(&transaction);
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));

	customer_initializeTransaction(&transaction, isoDirectCharge);
	//cust_GenerateAndSetRRNForTransaction(&transaction);

	memcpy(transaction.saleId, i_MobileNo, 11 + 1);

	transaction.OperatorType = o_OperatorType;
	transaction.ServiceType = SERVICE_TYPE_CHARGE;
	sprintf(transaction.amount, "%012d", amount);
	if (!transaction_send(&transaction, bConnect)) {
		//goto cleanup;
 
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 9");

	}
 
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 10");


	bool customerResult = customer_checkTransactionResult(&transaction);

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 11");

	transaction_setOkLastTransaction();

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 12");

	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult == true) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 13");
		return ret;
	}
	else {

		LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 14");
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 15");

	net_disconnect();

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 16");
	printform_PrePrint_Failed_Charge(&transaction);

	LOG_DBG(LOG_MOD_CUSTOMER, "customer_directCharge() 17");

	return ret;
}
CustomerResult customer_bill_inquiry(Transaction* pti) {
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 1");


	int bConnect = false;
	int Counter = 0;;
FirstLine:
	//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)danger
	bConnect = net_connect();

	if (!bConnect) {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 2");
		m_ForceDisconnect = true;
		pti->communicationError = COMM_ERR_NOSERVER;
	}
	else {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 3");

		//net_send(pti);
		if (!net_send(pti)) {
			LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 4");

			if (pti->communicationError == COMM_ERR_SENDINGFAILED && Counter == 0) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 5");

				bConnect = false;
				Counter++;
				m_ForceDisconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (pti->communicationError == 0) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 6");
				pti->communicationError = COMM_ERR_BADFORMAT;
			}
			m_ForceDisconnect = true;
			net_disconnect();
		}
	}
	if (transaction_isSuccessful(pti)) {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 7");
		pti->actionCode = -1;
		return CUSTOMER_OK;
	}
	else {
		LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 8");

		if (pti->communicationError) {
			LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 9");
			ui_ShowCommunicationError(pti->communicationError, false);
		}
		else {
			LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 10");

			if (pti->actionCode == 48) {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 11");
				customer_checkTransactionResult(pti);
			}
			else {
				LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 12");
				ui_ShowTransactionError2(pti, false);
			}
		}
	}
	LOG_DBG(LOG_MOD_CUSTOMER, "customer_bill_inquiry() 13");
	return CUSTOMER_NOK;
}
CustomerResult customer_bill_pay_1(bool pcPos) {
	CustomerResult ret = CUSTOMER_OK;
	bool customerResponse;
	char BillID[18 + 1] = { 0 };
	char BillAmount[18 + 1] = { 0 };

	Transaction transaction = { 0 };
	char tempAmount[18 + 1] = { 0 };
	int bConnect = false;
	

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		}
		break;
	}




	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, /*0x00*/0x01)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	//================================================================================================================
	if (0) {}
	else {
		if (ui_GetBillID(BillID)) {
			if (ui_GetBillAmount(BillID, BillAmount)) {

				transaction.ServiceType = SERVICE_TYPE_BILL_PAYMENT;

				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
				customer_initializeTransaction(&transaction, isoBillPaymentInq);
				//cust_GenerateAndSetRRNForTransaction(&tran_info);


				strcpy(transaction.billId, BillID);
				strcpy(transaction.payId, BillAmount);



				if ((ret = customer_bill_inquiry(&transaction)) == CUSTOMER_OK) {
					char* p = transaction.amount;
					while (*p == '\0') {
						p++;
					}
					strcpy(BillAmount, *p ? p : "0");
					if (ui_ShowBillDetails(BillID, BillAmount)) {
						if (!cust_GetPin(false, transaction.amount)) {
							ret = CUSTOMER_NOK;
							goto cleanup;
						}
						//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)
						bConnect = net_connect();
						if (!bConnect) {
							m_ForceDisconnect = true;
						}
						//printform_PrePrint(&transaction);


						//v2.2.30-PF990625
						strcpy(transaction.track2, customer_magneticCard_track2);
						strcpy(transaction.encryptedPin1, customer_magneticCard_plainedTextPin1);


						transaction.cIsoMsgType = isoBillPayment;
						transaction.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
						terminalConfig_saveFile();
						
						transaction_send(&transaction, bConnect);
						customerResponse = customer_checkTransactionResult(&transaction);
						if (customerResponse == true) {
							return ret;
						}
						else {
							goto cleanup;
						}
					}
				}
			}
			else {
				ret = CUSTOMER_NOK;
			}
		}
		else {
			ret = CUSTOMER_NOK;
		}
	}
	return ret;

cleanup:
	net_disconnect();
	printform_PrePrint_Failed(&transaction, 0);
	return ret;
}
//=============================================================================================================
void BillCalcAmount(char* _PayID, char* _BillAmount)
{
	//BillCalcAmount....
	char _Amount[12 + 1] = { 0 };
	memcpy(_Amount, _PayID, strlen(_PayID) - 5);
	strcat(_Amount, "000");
	strcpy(_BillAmount, _Amount);
}
//=============================================================================================================
CustomerResult customer_bill_pay(bool pcPos) {
	CustomerResult ret = CUSTOMER_OK;
	bool customerResponse;
	char BillID[18 + 1] = { 0 };
	char BillAmount[18 + 1] = { 0 };
	char payId[18+1] = {0};

	Transaction transaction = { 0 };
	char tempAmount[18 + 1] = { 0 };
	int bConnect = false;
	bool billIdCheck = true;
	char prefix[128] = {0};

	//if (!cust_CheckPrinterPaper()) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		}
		break;
	}
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, /*0x00*/0x01)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//================================================================================================================
	if (0) {}
	else {
		if (ui_GetBillID(BillID)) {
			if (ui_GetBillAmount(BillID,BillAmount)) {

				
				
				transaction.ServiceType = SERVICE_TYPE_BILL_PAYMENT;

				customer_initializeTransaction(&transaction, isoBillPaymentInq);
				//cust_GenerateAndSetRRNForTransaction(&tran_info);


				//=================================================================================
				//billid and payid check

				//if (billIdCheck == false) {
				//	screen_clear();
				//	screen_showStringOnCenter(2, TR_CP1256("انجام شد", "Tran Error Inavalid Bill Or Pay"));
				//	ret = CUSTOMER_NOK;
				//	goto cleanup;
				//}

				strcpy(transaction.payId, BillAmount);
				BillCalcAmount(BillAmount,transaction.amount);
				strcpy(transaction.billId, BillID);
				/*strcpy(transaction.payId, BillAmount);*/


				//if ((ret = customer_bill_inquiry(&transaction)) == CUSTOMER_OK) {

				char* p = transaction.amount;
				while (*p == '\0') {
					p++;
				}
				strcpy(BillAmount, *p ? p : "0");
				if (ui_ShowBillDetails(BillID, BillAmount)) {
					if (!cust_GetPin(false, transaction.amount)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				    uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
					if (customer_bill_inquiry(&transaction) == CUSTOMER_NOK) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
					//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)
					bConnect = net_connect();
					if (!bConnect) {
						m_ForceDisconnect = true;
					}
					if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
					//	printform_PrePrint(&transaction);
					}


					//v2.2.30-PF990625
					strcpy(transaction.track2, customer_magneticCard_track2);
					strcpy(transaction.encryptedPin1, customer_magneticCard_plainedTextPin1);


					transaction.cIsoMsgType = isoBillPayment;
					transaction.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
					terminalConfig_saveFile();

					transaction_send(&transaction, bConnect);
					customerResponse = customer_checkTransactionResult(&transaction);
					if (customerResponse == true) {
						fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
						return ret;
					}
					else {
						goto cleanup;
					}

				}

			}
			else {
				ret = CUSTOMER_NOK;
			}
		}
		else {
			ret = CUSTOMER_NOK;
		}
	}
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	return ret;

cleanup:
	net_disconnect();
	printform_PrePrint_Failed(&transaction, 0);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	return ret;
}


int customer_tapKahrobaOrSwipeMagneticCard(Transaction* outputTransaction, char* outputTrack2) {
	int result = -1;
	bool piccReader = false;
	unsigned char mode = 0;
	unsigned char* cardType = NULL;
	unsigned char* serialNumber = NULL;
	unsigned char* cardLogicalChannel = NULL;
	unsigned char* detailedError = NULL;
	if (thisDevice.hasContactlessReader && ((result = iso14443_openPiccReader()) == 0)) {
		LOG_MARK(LOG_MOD_TXN);
		piccReader = true;
	}
	Timer timer;
	timer_start(timer_timer(&timer, 0, 15 SECONDS));
	//while (!magneticCardReader_isSwiped()) {// no swipe?
	while (pal_magcard_swiped() != 0) {// no swipe?
		if (keyboard_isPressedCancleKey()) {// if cancel is pressed just return
			result = -1;
			LOG_DBG(LOG_MOD_TXN, "result: %d", result);
			return result;
		}
		if (timer_isTimedOut(&timer)) {// if timeout's been reached return BUGGY
			result = -2;
			LOG_DBG(LOG_MOD_TXN, "result: %d", result);
			return result;
		}
		if (piccReader && (result = iso14443_detectPicc(mode, cardType, serialNumber, cardLogicalChannel, detailedError)) == 0) {
			//debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,  __func__,__LINE__, NULL, "result of detecting picc: %d", result);
			if ((result = kahroba_transmit(outputTransaction)) == 0) {
				result = 0;
				if (piccReader) {
					iso14443_closePiccReader();
					piccReader = false;
				}
				LOG_DBG(LOG_MOD_TXN, "result: %d", result);
				LOG_DBG(LOG_MOD_TXN, "piccReader: %s", string_boolalpha(piccReader));
				//break;
				return result;
			}
		}
	}
	uint8_t uRet = pal_magcard_read(0, (unsigned char*)outputTrack2, 0);
	if (uRet == 0) {// ERROR reading card
		//any error handling
		result = -4;
		LOG_DBG(LOG_MOD_TXN, "result: %d", result);
		return result;
	}
	result = (uRet & 0x02) ? 0 : -3; // if Track2 data has been read successfully
	LOG_DBG(LOG_MOD_TXN, "result: %d", result);
	LOG_DBG(LOG_MOD_TXN, "outputTrack2: %s", outputTrack2);
	return result;
}

CustomerResult customer_contactLessTransaction() {
	//tag 9F10 ba spectra fargh dareh

	//----------------------------------------------------------------------------------------------------
	//At first sending reversal
	//----------------------------------------------------------------------------------------------------
	int i = 0;
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = { 0 };
	int bConnect = false;
	char userAmount[12 + 1] = { 0 };
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();
	//----------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}
	//----------------------------------------------------------------------------------------------------	
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 1");
	//----------------------------------------------------------------------------------------------------
	//At first sending reversal
	//----------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	terminal_getDateTime(&transaction.gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&transaction.solarDateTime, &transaction.gregorianDateTime);
	//----------------------------------------------------------------------------------------------------
	if (!ui_GetAmount(transaction.amount, false)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	////----------------------------------------------------------------------------------------------------
	bool status = false;
	Timer timer;
	timer_start(timer_timer(&timer, 0, 15 SECONDS));
	////----------------------------------------------------------------------------------------------------
	//ui_showApproximateSmartCardOrMobile();
	//unsigned char mode = 0;
	//unsigned char* cardType = NULL;
	//unsigned char* serialNumber = NULL;
	//unsigned char* cardLogicalChannel = NULL;
	//unsigned char* detailedError = NULL;
	//timer_start(timer_timer(&timer, 0, 10 SECONDS));
	//while (!timer_isTimedOut(&timer)) {
	//	if (iso14443_detectPicc(mode, cardType, serialNumber, cardLogicalChannel, detailedError) == PICC_RESPONSE_SUCCESSFULLY_DETECTED) {
	//		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__,__LINE__, "customer_contactLessTransaction() 2", NULL);
	//		break;
	//	}
	//	if (keyboard_isPressedCancleKey()) {//if cancel is pressed just return
	//		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, "customer_contactLessTransaction() 3", NULL);
	//		timer_createDelay(100 MILISECONDS);
	//		return (ret = CUSTOMER_OK);
	//	}
	//}
	//debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, "customer_contactLessTransaction() 4", NULL);
	////----------------------------------------------------------------------------------------------------
	//timer_start(&timer);
	//while (!timer_isTimedOut(&timer)) {
	//	if (kahroba_transmit(&transaction) == 0) {
	//		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, "customer_contactLessTransaction() 5", NULL);
	//		status = true;
	//		break;
	//	}
	//	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, "customer_contactLessTransaction() 6", NULL);
	//}


	if (customer_tapKahrobaOrSwipeMagneticCard(&transaction, customer_magneticCard_track2) == 0) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 5, customer_magneticCard_track2: %s", customer_magneticCard_track2);
		if (transaction_isKahroba(&transaction)) {
			LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 6, ");
			transaction.kahroba.pinRequirement = true;
			status = true;
		}
	}
	if (!status) {
		screen_clear();
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 7");
		//ret = CUSTOMER_NOK;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	////----------------------------------------------------------------------------------------------------
	//if (!ui_GetAmount(transaction.amount, false)) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	////----------------------------------------------------------------------------------------------------
	screen_clear();




	if (!cust_GetPin(false, transaction.amount)) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 8");
		//ret = CUSTOMER_NOK;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 9");
	////----------------------------------------------------------------------------------------------------	
	//switch (terminalConfig_getCustomerRecieptStatus()) {
	//case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
	//	if (!cust_CheckPrinterPaper()) {
	//		ret = CUSTOMER_NOK;
	//		goto cleanup;
	//	}
	//case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
	//	if (printer_isExsitPaper() == false)
	//		uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
	//	break;
	//}
	//----------------------------------------------------------------------------------------------------	
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 10");

		//ret = false;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 11");

	//----------------------------------------------------------------------------------------------------
	if (cust_CheckTransLimit(&transaction) == false) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 12");

		//ret = CUSTOMER_NOK;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 13");
	//----------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
		||
		terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 14");

		bConnect = net_connect();

		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 15");
	//----------------------------------------------------------------------------------------------------
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	customer_initializeTransaction(&transaction, isoEmvFinancial);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 16");
	if (!terminalConfig_printHasCondition(&transaction)) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 17");
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 18");
	//----------------------------------------------------------------------------------------------------
	transaction_send(&transaction, bConnect);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 19");
	bool customerResult = customer_checkTransactionResult(&transaction);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 20");
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 21");
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 22");
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 23");
		return ret;
	}
	else {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 24");
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 25");
cleanup:
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 26");
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 27");
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 28");
	net_disconnect();
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 29");
	printform_PrePrint_Failed(&transaction, 0);
	LOG_DBG(LOG_MOD_CARD, "customer_contactLessTransaction() 30");

	//if (printform_PrintReceiptHeader(&transaction) == true) {
	//	printform_PrintTransactionFailed(&transaction);
	//}
	return ret;
}


bool reciept_showSecondTransaction(Transaction* transaction, int nPrintNumber) {
	LOG_MARK(LOG_MOD_CUSTOMER);
	switch (transaction->cIsoMsgType) {
	case isoBillPayment: {
		LOG_MARK(LOG_MOD_CUSTOMER);
		if ((terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON)) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			//if (uiShowDialog(DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
			return reciept_paper_printTransaction(transaction, nPrintNumber);
			//}
		}
	}
	break;
	case isoDirectCharge:
	case isoNormalCharge:{
		LOG_MARK(LOG_MOD_CUSTOMER);
		return true;
	}
	break;
	default:{
		LOG_MARK(LOG_MOD_CUSTOMER);
		if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON) {
			LOG_MARK(LOG_MOD_CUSTOMER);
			//if (uiShowDialog(DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
			return reciept_paper_printTransaction(transaction, nPrintNumber);
			//}
		}
	}break;
	}
	LOG_MARK(LOG_MOD_CUSTOMER);
	return true;
}

void reciept_printAfterTimeout(Transaction* transaction) {
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
	{
		if (terminalConfig_printHasCondition(transaction)) {
			if (printer_isExsitPaper() == false) {
				uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
				if (printer_isExsitPaper() == true) {
					//=====================================================================================
					uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
					//====================================================================
					reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
					//=====================================================================================
					transaction_sendConfirmationAfterReciept(transaction);
					//=====================================================================================										
					if (!transaction->testStatus) {
						reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
					}
					//=====================================================================================
					return true;
				}
			}
			else {
				uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
				//====================================================================
				reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//=========================================================================================
				transaction_sendConfirmationAfterReciept(transaction);
				if (!transaction->testStatus) {
					reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
				}

				//=========================================================================================
				return true;
			}

		}
	}
	break;
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
	{
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
			if (printer_isExsitPaper() == true) {
				//=====================================================================================
				uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
				//=====================================================================================
				reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//=====================================================================================
				transaction_sendConfirmationAfterReciept(transaction);
				//=====================================================================================
				if (!transaction->testStatus) {
					reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
				}
				//=====================================================================================
				return true;
			}
		}
		else {
			//=========================================================================================
			uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
			//=========================================================================================
			reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
			//=========================================================================================
			transaction_sendConfirmationAfterReciept(transaction);
			//=========================================================================================

			if (!transaction->testStatus) {
				reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
			}
			//=========================================================================================
			return true;
		}
	}
	break;
	}
}

bool customer_checkTransactionResult(Transaction* transaction) {
	LOG_DBG(LOG_MOD_CUSTOMER, "transaction->cIsoMsgType: %d", transaction->cIsoMsgType);
	//=============================================================================================================================
	bool bRevVer;
	bool transactionTruthStatus = false;
	//=============================================================================================================================
	bool isTimeout = true;
	//=============================================================================================================================
	switch (transaction->cIsoMsgType) {
	case isoReversal:
	case isoVerify:

	case isoEmvReversal:
	case isoEmvVerify:

	case isoKishLoverFirstMarketReversal:
	case isoKishLoverFirstMarketVerify:
	case isoKishLoverSecondMarketReversal:
	case isoKishLoverSecondMarketVerify:
		//case isoReversalCharge:
		//case isoVerifyCharge:
	default:
		//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRevVer = false;
	break;
	}
	//================================================================================================
	if (bRevVer) {
		if (transaction_isSuccessful(transaction)) {
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			showMessageBox(TR("صادرکننده", "Transaction Successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
			transaction_setOkLastTransaction();
			//---------------------------------------------------------------------------------------------------------------------
			switch (transaction->cIsoMsgType) {
}
			//---------------------------------------------------------------------------------------------------------------------
		}
		else {
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

			displayBeepNotOk();
			//showMessageBox(NULL, TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation"), MB_ERROR, TOP, NULL);
			showMessageBox(NULL, TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation"), MB_ERROR, TOP, DIALOG_SHOW_NO_SLEEP);
			if (transaction->communicationError) {
				ui_ShowCommunicationError(transaction->communicationError, false);
			}
			else {
				ui_ShowTransactionError2(transaction, false);
			}
		}
		return true;
	}
	//=============================================================================================================================
	//terminal_getDateTime(&transaction->gregorianDateTime);
	//dateTime_convertDateFromGregorianToPersian(&transaction->solarDateTime, &transaction->gregorianDateTime);
	transaction_getDateTime(transaction);
	//=============================================================================================================================

	//TODO: this if else expression is that oil transaction has no support for pinpad(either card swipe or get pin 1)
	switch (transaction->cIsoMsgType) {
	case isoOilInq:
	case isoOilBalance:
	case isoOilSale:
	case isoOilEstelam:
	case isoGasMenu:
	case isoGasAmount:
	case isoGasSale:
		//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;
		//-------------------------------------------------------------------------------------------------------------------------
	default:
	{
		//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			char sendBuff[256];
			memset(sendBuff, 0, sizeof(sendBuff));
			if (transaction->communicationError) {
				sprintf(sendBuff + 1, "RESCODE*-1");
				//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			else if (transaction->actionCode == 0 && (transaction->cIsoMsgType == isoBalanceInquiry || transaction->cIsoMsgType == isoOilBalance)) {//#MRF_981122 //PF_asan
				sprintf(sendBuff + 1, "BALANCE*%s", transaction->balance);
				//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			else {
				sprintf(sendBuff + 1, "RESCODE*%02d", transaction->actionCode);
				//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}

			sendBuff[0] = '\x02';
			sendBuff[strlen(sendBuff)] = '\x04';

			pal_serial_send(PINPAD, sendBuff, (unsigned short)strlen(sendBuff));
			pal_serial_close(PINPAD);
		}
	}
	break;
	}
	//=============================================================================================================================
continue0220Transaction:
	switch (transaction_isSuccessful(transaction)) {
	case true:
	{
		LOG_DBG(LOG_MOD_CUSTOMER, "transaction is successful");
		//-------------------------------------------------------------------------------------------------------------------------

		//if (transactionTruthStatus == true || (lpTran->cIsoMsgType == (-999)&&lpTran->actionCode == 0)) {
		pal_system_beep_freq(4, 200);
		if ((transaction->cIsoMsgType == isoSale || transaction->cIsoMsgType == isoOilSale || transaction->cIsoMsgType == isoParmissSale || transaction->cIsoMsgType == isoGasSale)
			&&
			(terminalConfig.reserved[17] == 0x01)) {//with Bonus(Anaam)
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

			char amt[12 + 1] = { 0 };
			strcpy(amt, transaction->amount);
			common_AddAmounts(amt, transaction->balance, transaction->amount);
			if (_CharityIndex == 0 || _CharityParentIndex == 0) {
				//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				merchant_SaveAllTransaction(transaction);
			}
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			strcpy(transaction->amount, amt);
		}
		else {
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (transaction->testStatus == false) {
				if (_CharityIndex == 0 || _CharityParentIndex == 0) {
					merchant_SaveAllTransaction(transaction);
					//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------
		transaction_sendConfirmationBeforeReciept(transaction);
		//-------------------------------------------------------------------------------------------------------------------------
		transaction->nPrintType = PRINT_TYPE_FULL /*trying to fix Amount not Printing */;
		//-------------------------------------------------------------------------------------------------------------------------
		switch (transaction->cIsoMsgType) {
		case isoBalanceInquiry:
		case isoOilBalance:
		case isoOilEstelam:
		case isoTermeCardInquiry:
			LOG_MARK(LOG_MOD_CUSTOMER);
			break;
			//---------------------------------------------------------------------------------------------------------------------
		default:
		{
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (_CharityParentIndex == 1) {
				//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				showMessageBox(TR("گزارش شیفت با شماره", "Transaction Successful Nikookari"), NULL, MB_SUCCESSFULL, TOP, NULL);
			}
			else {
				//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				switch (transaction_isFinancialType(transaction)) {
				case true:
				{
					//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					//---------------------------------------------------------------------------------------------------------
					switch (terminalConfig_getCustomerRecieptStatus()) {
					case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
					{
						LOG_MARK(LOG_MOD_CUSTOMER);
						//-----------------------------------------------------------------------------------------------------
						if (transaction->cIsoMsgType != isoEmvFinancial) {
							reciept_demo_showTransaction(transaction);
						}
						LOG_MARK(LOG_MOD_CUSTOMER);
						//-----------------------------------------------------------------------------------------------------
						//for (timer_start(&menuTimer); (timer_isTimedOut(&menuTimer) == false); NULL) {
						//	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//	isTimeout = true;
						//	char keyPressedByUser = -1;
						//	if (transaction->cIsoMsgType == isoEmvFinancial) {
						//		keyPressedByUser = KBD_ENTER;
						//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//	}
						//	else {
						//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//		if (!(keyPressedByUser = keyboard_getKey())) {
						//			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//			timer_createDelay(100);
						//			continue;
						//			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//		}
						//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//	}
						//	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//	switch (terminalConfig_getCustomerRecieptStatus()) {
						//	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
						//	{
						//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//		if (terminalConfig_printHasCondition(transaction)) {
						//			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						// 
						//			if (keyPressedByUser == KBD_ENTER) {
						//				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//				if (printer_isExsitPaper() == false) {
						//					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
						//					if (printer_isExsitPaper() == true) {
						//						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//						//=====================================================================================
						//						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//						//====================================================================
						//						reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//						//=====================================================================================
						//						transaction_sendConfirmationAfterReciept(transaction);
						//						//=====================================================================================										
						//						if (!transaction->testStatus) {
						//							reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
						//						}
						//						//=====================================================================================
						//						return true;
						//					}
						//				}
						//				else {
						//					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					//====================================================================
						//					reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					//=========================================================================================
						//					transaction_sendConfirmationAfterReciept(transaction);
						//					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					//=========================================================================================
						//					if (!transaction->testStatus) {
						//						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//						reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
						//						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					}
						//					//=========================================================================================
						// 
						//					//=========================================================================================
						//					return true;
						//				}
						//			}
						//		}
						//	}
						//	break;
						//	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
						//	{
						//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//		transaction->cIsoMsgType == isoEmvFinancial ? (keyPressedByUser = KBD_ENTER) : NULL;
						//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//		if (keyPressedByUser == KBD_ENTER) {
						//			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//			if (printer_isExsitPaper() == false) {
						//				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//				uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
						//				if (printer_isExsitPaper() == true) {
						//					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					//=====================================================================================
						//					uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//					//=====================================================================================
						//					reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//					//=====================================================================================
						//					transaction_sendConfirmationAfterReciept(transaction);
						//					//=====================================================================================
						//					if (!transaction->testStatus) {
						//						reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
						//					}
						//					//=====================================================================================
						//					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					return true;
						//				}
						//			}
						//			else {
						//				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//				//=========================================================================================
						//				uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//				//=========================================================================================
						//				reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//				//=========================================================================================
						//				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//				transaction_sendConfirmationAfterReciept(transaction);
						//				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//				//=========================================================================================
						//				if (!transaction->testStatus) {
						//					reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
						//				}
						//				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//				//=========================================================================================
						//				return true;
						//			}
						//		}
						//	}
						//	break;
						//	}
						//	isTimeout = false;
						//	break;
						//}
						for (timer_start(&menuTimer); (timer_isTimedOut(&menuTimer) == false); NULL) {
							isTimeout = true;
							char keyPressedByUser = -1;


							//if (!(keyPressedByUser = keyboard_getKey())) {
							//	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, "waiting to enter key", NULL);
							//	timer_createDelay(100);
							//	continue;
							//}

							if (transaction->cIsoMsgType == isoEmvFinancial) {
								keyPressedByUser = KBD_ENTER;
							} else if(!(keyPressedByUser = keyboard_getKey())) {
								LOG_DBG(LOG_MOD_CUSTOMER, "waiting to enter key");
								timer_createDelay(100);
								continue;
							}


							if (terminalConfig_printHasCondition(transaction) && (keyPressedByUser == KBD_ENTER)) {
								LOG_MARK(LOG_MOD_CUSTOMER);
								switch (printer_isExsitPaper()) {
								case true:
									LOG_MARK(LOG_MOD_CUSTOMER);
									//====================================================================
									uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
									reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
									//=========================================================================================
									transaction_sendConfirmationAfterReciept(transaction);
									LOG_MARK(LOG_MOD_CUSTOMER);
									//=========================================================================================
									if (!transaction->testStatus) {
										LOG_MARK(LOG_MOD_CUSTOMER);
										reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
									}
									//=========================================================================================
									LOG_DBG(LOG_MOD_CUSTOMER, "terminal_checkIsThereAnyTransactionForSending(): %s", string_boolalpha(terminal_checkIsThereAnyTransactionForSending()));
									//=========================================================================================
									return true;
									break;
								case false:
									LOG_MARK(LOG_MOD_CUSTOMER);
									uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
									if (printer_isExsitPaper() == true) {
										//=====================================================================================
										uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
										LOG_MARK(LOG_MOD_CUSTOMER);
										//====================================================================
										reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
										//=====================================================================================
										transaction_sendConfirmationAfterReciept(transaction);
										//=====================================================================================										
										if (!transaction->testStatus) {
											LOG_MARK(LOG_MOD_CUSTOMER);
											reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
										}
										//=====================================================================================
										LOG_MARK(LOG_MOD_CUSTOMER);
										return true;
									}
									break;
								}
							}
							isTimeout = false;
							break;
						}
						//=========================================================================================================
						if (isTimeout == true) {
							switch (transaction->cIsoMsgType) {
							case isoNormalCharge:
							case isoBillPayment:
								LOG_MARK(LOG_MOD_CUSTOMER);
								reciept_printAfterTimeout(transaction);
								break;
							default:
								LOG_MARK(LOG_MOD_CUSTOMER);
								break;
							}
						}
						//=========================================================================================================
						LOG_MARK(LOG_MOD_CUSTOMER);
						//=========================================================================================================
						transaction_sendConfirmationAfterReciept(transaction);
						//=========================================================================================================
						screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
						//=========================================================================================================
						prePrintFlag = false; //fixed: print without amount
						LOG_MARK(LOG_MOD_CUSTOMER);

						return true;
					}
					break;
					case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
					{
						LOG_MARK(LOG_MOD_CUSTOMER);
						showMessageBox(TR("صادرکننده", "Transaction Successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
						switch (printer_isExsitPaper()) {
						case true:
						{
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
							//=========================================================================================
							reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							transaction_sendConfirmationAfterReciept(transaction);
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=========================================================================================
							if (!transaction->testStatus) {
								reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							}
							//=========================================================================================
							return true;
						}
						break;
						case false:
						{
							LOG_MARK(LOG_MOD_CUSTOMER);
							//=====================================================================================================
							uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
							if (printer_isExsitPaper() == true) {
								LOG_MARK(LOG_MOD_CUSTOMER);
								//=====================================================================================
								uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
								//=====================================================================================
								reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
								//=====================================================================================
								transaction_sendConfirmationAfterReciept(transaction);
								//=====================================================================================
								if (!transaction->testStatus) {
									reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
								}
								//=====================================================================================
								LOG_MARK(LOG_MOD_CUSTOMER);
								return true;
							}
						}
						break;
						}
						//=========================================================================================================
						transaction_sendConfirmationAfterReciept(transaction);
						//=========================================================================================================
						screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
						//=========================================================================================================
						prePrintFlag = false; //fixed: print without amount
					}
					break;
					}
					//---------------------------------------------------------------------------------------------------------
				}
				break;
				case false:
				{
					showMessageBox(TR("صادرکننده", "Transaction Successful"), NULL, MB_SUCCESSFULL, TOP, NULL);
					LOG_MARK(LOG_MOD_CUSTOMER);
				}
				break;
				}
			}
		}
		break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		switch (ui_ShowBalance(transaction)) {
		case true:
		{
			LOG_MARK(LOG_MOD_CUSTOMER);
			////lpTran->nPrintType = PRINT_TYPE_FULL;
			switch (terminalConfig_getCustomerRecieptStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
			{
				LOG_MARK(LOG_MOD_CUSTOMER);
				reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//-----------------------------------------------------------------------------------------------------------------
				if (transaction->cIsoMsgType == (-999)) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					return true;
				}
				//-----------------------------------------------------------------------------------------------------------------
				transaction_sendConfirmationAfterReciept(transaction);
				//-----------------------------------------------------------------------------------------------------------------
				if (terminalConfig_getMerchantRecieptStatus() && transaction_isFinancialType(transaction)) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
				}
				//-----------------------------------------------------------------------------------------------------------------
				screen_clear();
				return true;
				//-----------------------------------------------------------------------------------------------------------------
			}
			break;
			case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
			{
				LOG_MARK(LOG_MOD_CUSTOMER);
				if (printer_isExsitPaper() == false) {
					LOG_MARK(LOG_MOD_CUSTOMER);
					uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
					if (printer_isExsitPaper() == true) {
						LOG_MARK(LOG_MOD_CUSTOMER);
						//=========================================================================================================
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						//=========================================================================================================
						reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//=========================================================================================================
						transaction_sendConfirmationAfterReciept(transaction);
						//=========================================================================================================
						switch (terminalConfig_getMerchantRecieptStatus()) {
						case SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON:
							reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							LOG_MARK(LOG_MOD_CUSTOMER);
							break;
						}
						return true;
					}
				}
				else {
					LOG_MARK(LOG_MOD_CUSTOMER);
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
					reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
					//=============================================================================================================
					transaction_sendConfirmationAfterReciept(transaction);
					//=============================================================================================================
					switch (transaction_isFinancialType(transaction)) {
					case true:
						switch (terminalConfig_getMerchantRecieptStatus()) {
						case SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON:
							LOG_MARK(LOG_MOD_CUSTOMER);
							reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							break;
						}
						break;
					case false:
						LOG_MARK(LOG_MOD_CUSTOMER);
						break;
					}
					return true;
				}
			}
			break;
			}
		}
		break;
		case false:
		{
			LOG_MARK(LOG_MOD_CUSTOMER);
		}
		break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	break;
	//=============================================================================================================================
	case false:
	{
		LOG_DBG(LOG_MOD_CUSTOMER, "transaction is not successful");
		bool bPrint = false;
		bool customerResponse = false;
		displayBeepNotOk();
		//screen_clear();
		//showMessageBox(TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation"), NULL,MB_ERROR , TOP, DIALOG_SHOW_SLEEP);
		//-------------------------------------------------------------------------------------------------------------------------
		switch (transaction->cIsoMsgType) {
}
		//-------------------------------------------------------------------------------------------------------------------------
	
		switch (transaction_shouldItBeReversed(transaction)) {
		case true:
			switch (transaction->cIsoMsgType) {
			default:
				bPrint = true;
				LOG_MARK(LOG_MOD_CUSTOMER);
				break;
			}
			break;
		case false:
			LOG_MARK(LOG_MOD_CUSTOMER);
			if (transaction->cIsoMsgType != isoOilSale
				&&
				transaction->cIsoMsgType != isoGasSale
				&&
				transaction->cIsoMsgType != (-999)
				//Added by Moslehi for isoFuel must not be saved in last transaction
				&&
				transaction->cIsoMsgType != (-999)
				&&
				transaction->cIsoMsgType != (-999)
				) {
				LOG_MARK(LOG_MOD_CUSTOMER);
				transaction_setOkLastTransaction();
			}
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		if (transaction->communicationError) {
			switch (transaction->cIsoMsgType) {
			default:
				LOG_MARK(LOG_MOD_CUSTOMER);
				//customerResponse = ui_ShowCommunicationError(transaction->communicationError, true);
				customerResponse = ui_showCommunicationErrorWithTimeout(transaction->communicationError, true, 2 SECONDS);
				LOG_MARK(LOG_MOD_CUSTOMER);
				//bPrint = bPrint || customerResponse;
				bPrint = true;
				//if (customerResponse == false) {
				//	return true;
				//}
			break;
			}
		}
		else {
			switch (transaction->cIsoMsgType) {
			default:
				LOG_MARK(LOG_MOD_CUSTOMER);
				//customerResponse = ui_ShowTransactionError2(transaction, true);
				customerResponse = ui_showTransactionErrorWithTimeout(transaction, true, 2 SECONDS);
				LOG_MARK(LOG_MOD_CUSTOMER);
				//bPrint = bPrint || customerResponse;
				bPrint = true;
				//if (customerResponse == false) {
				//	//if (printform_PrintReceiptHeader(&transaction) == true) {
				//	//	printform_PrintTransactionFailed(&transaction);
				//	//}
				// 
				//	return true;
				//}
			break;
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------
		switch (transaction->cIsoMsgType) {
		case isoQRGenerate:
			LOG_MARK(LOG_MOD_CUSTOMER);
			if (bPrint) {
				LOG_MARK(LOG_MOD_CUSTOMER);
				LOG_MARK(LOG_MOD_CUSTOMER);
			}
			break;

		default:
			if (bPrint) {
				LOG_MARK(LOG_MOD_CUSTOMER);
				switch (printer_isExsitPaper()) {
				case true:
					switch (transaction->cIsoMsgType) {
					default:
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						LOG_MARK(LOG_MOD_CUSTOMER);
						if (printform_PrintReceiptHeader(transaction) == true) {
							LOG_MARK(LOG_MOD_CUSTOMER);
							printform_PrintTransactionFailed(transaction);
						}
						break;
					}
					break;
				case false:
					
					LOG_MARK(LOG_MOD_CUSTOMER);
					uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
					LOG_MARK(LOG_MOD_CUSTOMER);
					if (printer_isExsitPaper()) {
						LOG_MARK(LOG_MOD_CUSTOMER);
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("این دستگاه پشتیبانی نمی کند", "Printing Receipt For Customer"));
						LOG_MARK(LOG_MOD_CUSTOMER);
						if (printform_PrintReceiptHeader(transaction)) {
							LOG_MARK(LOG_MOD_CUSTOMER);
							printform_PrintTransactionFailed(transaction);
							LOG_MARK(LOG_MOD_CUSTOMER);
						}
					}
					break;
				}			
			}
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	break;
	}
	LOG_MARK(LOG_MOD_CUSTOMER);
	return true;
}
//This is main function

//===============================================================================================


//===============================================================================================
void Report_Trans_Scroll(void) {
	char _szTitlesTemp[64] = { 0 };
	char _szTemp1[64] = { 0 };
	int _nReportTrans = 100;
	unsigned char pressedKey;
	char szTerminalID[8 + 1];
	char szMerchantID[15 + 1];
	//------------------------------------------------------------------------------------------------------------------
	screen_clear();

	screen_arabicFont_setAlign(AR_ALIGN_LEFT);
	//------------------------------------------------------------------------------------------------------------------
	if (!ui_getMerchantIdAndTerminalIdFromUser(szTerminalID, szMerchantID, 0x00)) {
		return;
	}
	//------------------------------------------------------------------------------------------------------------------
	if (!_ShowTransactionSummary_OnUpDownKey(_nReportTrans, szTerminalID)) {
		return;
	}
	//------------------------------------------------------------------------------------------------------------------
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	{
		char keyPressedByUser='\0';
		//--------------------------------------------------------------------------------------------------------------
		timer_start(&menuTimer);
		while (!timer_isTimedOut(&menuTimer)) {
			keyPressedByUser = '\0';
			if (!(keyPressedByUser = keyboard_getKey())) {
				timer_createDelay(100);
				continue;
			}
			else {
				break;
			}
		}
		//--------------------------------------------------------------------------------------------------------------
		if (keyPressedByUser == '\0') {//time outed
			return;
		}
		pressedKey = keyPressedByUser;
	}
	//------------------------------------------------------------------------------------------------------------------


	if (pressedKey == KEYCANCEL) {
		return;
	}

	if (pressedKey == KEYENTER) {
		menu_result ret = MENU_STAY;
		repscroll_HeaderMustPrint = false;

	GoBack:
		screen_clear();
		CLcdBgDrawImg(0, 0, "mnu_RepScroll.jpg");

		if (repscroll_HeaderMustPrint) {
			printform_printBrandFooter();
			printform_printForce(false, false);
			repscroll_HeaderMustPrint = false;
		}


		timer_start(&menuTimer);
		while (!timer_isTimedOut(&menuTimer)) {
			char keyPressedByUser = -1;
			if (!(keyPressedByUser = keyboard_getKey())) {
				timer_createDelay(100);
				continue;
			}
			switch (keyPressedByUser) {
			case KBD_KEY1:
				ret = menu_RepTransScroll_Sale(szTerminalID);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY2:
				ret = menu_RepTransScroll_Charge(szTerminalID);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY3:
				ret = menu_RepTransScroll_Bill(szTerminalID);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_KEY4:
				ret = menu_RepTransScroll_All(szTerminalID);
				if (ret == MENU_STAY)
					goto GoBack;
				break;

			case KBD_CANCEL:
				goto _end;
			}
		}
	_end:
		screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
		/*
		if(repscroll_HeaderMustPrint){
		  printform_printBrandFooter() ;
		  printform_printForce(false,false) ;
		  repscroll_HeaderMustPrint = false ;
		}
		*/
		return;
	}
}
menu_result menu_RepTransScroll_Sale(const char* szTerminalID) {
	if (!_Rep_Trans_Scroll_SaleCount) {
		showMessageBox(TR("نامعتبر است", "Response Code Transaction Not Found 25"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
    menu_RepTransScroll('S', _Rep_Trans_Scroll_SaleCount, szTerminalID) ;//Sale
	screen_clear() ;
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MENU_STAY) ;
}
menu_result menu_RepTransScroll_Charge(const char* szTerminalID) {
	if (!_Rep_Trans_Scroll_ChargeCount) {
		showMessageBox(TR("نامعتبر است", "Response Code Transaction Not Found 25"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
	menu_RepTransScroll('C', _Rep_Trans_Scroll_ChargeCount, szTerminalID) ;//Charge
	screen_clear() ;
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MENU_STAY) ;
}
menu_result menu_RepTransScroll_Bill(const char* szTerminalID) {
	if (!_Rep_Trans_Scroll_BillCount) {
		showMessageBox(TR("نامعتبر است", "Response Code Transaction Not Found 25"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
    menu_RepTransScroll('B', _Rep_Trans_Scroll_BillCount, szTerminalID) ;//Bill
	screen_clear() ;
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MENU_STAY) ;
}
menu_result menu_RepTransScroll_All(const char* szTerminalID) {
	if (!_Rep_Trans_Scroll_AllCount) {
		showMessageBox(TR("نامعتبر است", "Response Code Transaction Not Found 25"), NULL, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MENU_STAY);
	}
	menu_RepTransScroll('A', _Rep_Trans_Scroll_AllCount, szTerminalID);//All
	screen_clear();
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1);
	return (MENU_STAY);
}
void menu_RepTransScroll(char _Transkind, int _TransCount, const char* szTerminalID) {
	FileManagement* fileManagement = NULL;
	Transaction tran_info;
	int nLenghtTran;
	int _Counter;
	int _RecordPos;
	unsigned char _KeyPressed='\0';
	char _szTempTitle[32] = { 0 };
	int first_Flag = 1;

	nLenghtTran = sizeof( Transaction);

	fileManagement = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!fileManagement) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(fileManagement, -nLenghtTran, FILE_SEEK_FROM_CURRENT)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		goto Cleanup;
	}

	screen_clear();
	CLcdBgDrawImg(0, 0, "Print_Next_Prior.jpg");
	
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BADEMJANI));

	_Counter = 1;
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 5);

	_RecordPos = _GetNextPosition(-1, _Transkind);
	fileManagement_seekInFile(fileManagement, -(nLenghtTran * _RecordPos) - nLenghtTran, FILE_SEEK_FROM_END);

	while (fileManagement_readFromFile(fileManagement, &tran_info, nLenghtTran) > 0) {
		timer_start(&menuTimer);
		ScrCls();
		switch (tran_info.cIsoMsgType) {
		case isoSale:
		case isoSalewID:
		case isoParmissSale:
		case isoSubsidy:
		{
			if (_Transkind == 'S' || _Transkind == 'A') {
				memset(_szTempTitle, 0, sizeof(_szTempTitle));
				if (_Transkind == 'S') {
					strcpy(_szTempTitle, TR_CP1256("جزئیات تراکنش خرید", "Purchase Transaction Details"));
				}
				if (_Transkind == 'A') {
					strcpy(_szTempTitle, TR_CP1256("جزئیات تراکنش ها (خرید)", "Transactions Details (Purchase)"));
				}
				/* already CP1256 */
				_PrintDetailsOnScreen(&tran_info, _szTempTitle, _TransCount, _Counter);

				//_KeyPressed = getkey();
				while (!timer_isTimedOut(&menuTimer)) {
					_KeyPressed = keyboard_getKey();
					if (_KeyPressed > 0) {
						break;
					}
				}
			}
		}
		break;
		case isoNormalCharge:
		case isoDirectCharge:
		{
			if (_Transkind == 'C' || _Transkind == 'A') {
				memset(_szTempTitle, 0, sizeof(_szTempTitle));
				if (_Transkind == 'C') {
					strcpy(_szTempTitle, TR_CP1256("جزئیات تراکنش شارژ", "Charge Transaction Details"));
				}
				if (_Transkind == 'A') {
					strcpy(_szTempTitle, TR_CP1256("جزئیات تراکنش ها (شارژ)", "Transactions Details (Charge)"));
				}
				/* already CP1256 */
				_PrintDetailsOnScreen(&tran_info, _szTempTitle, _TransCount, _Counter);

				//_KeyPressed = getkey();
				while (!timer_isTimedOut(&menuTimer)) {
					_KeyPressed = keyboard_getKey();
					if (_KeyPressed > 0) {
						break;
					}
				}
			}
		}
		break;
		case isoBillPayment:
		{
			if (_Transkind == 'B' || _Transkind == 'A') {
				memset(_szTempTitle, 0, sizeof(_szTempTitle));
				if (_Transkind == 'B') {
					strcpy(_szTempTitle, TR_CP1256("جزئیات تراکنش قبض", "Bill Transaction Details"));
				}
				if (_Transkind == 'A') {
					strcpy(_szTempTitle, TR_CP1256("جزئیات تراکنش ها (قبض)", "Transactions Details (Bill)"));
				}
				/* already CP1256 */
				_PrintDetailsOnScreen(&tran_info, _szTempTitle, _TransCount, _Counter);

				//_KeyPressed = getkey();
				while (!timer_isTimedOut(&menuTimer)) {
					_KeyPressed = keyboard_getKey();
					if (_KeyPressed > 0)
						break;
				}
			}
		}
		break;

		case isoOilSale:
		case isoGasSale:
		{
			if (_Transkind == 'A') {
				memset(_szTempTitle, 0, sizeof(_szTempTitle));
				strcpy(_szTempTitle, TR_CP1256("جزئیات تراکنش ها (سوخت)", "Transactions Details (Fuel)"));
				/* already CP1256 */
				_PrintDetailsOnScreen(&tran_info, _szTempTitle, _TransCount, _Counter);

				//_KeyPressed = getkey();
				while (!timer_isTimedOut(&menuTimer)) {
					_KeyPressed = keyboard_getKey();
					if (_KeyPressed > 0)
						break;
				}
			}
		}
		break;
		}

		if (_KeyPressed == KEYDOWN) {//Next
			int _PriorPosition = _RecordPos;
			_RecordPos = _GetNextPosition(_RecordPos, _Transkind);
			if (_PriorPosition != _RecordPos)
				_Counter++;
		}
		if (_KeyPressed == KEYUP) {//Prior
			int _PriorPosition = _RecordPos;
			_RecordPos = _GetPriorPosition(_RecordPos, _Transkind);
			if (_PriorPosition != _RecordPos)
				_Counter--;
		}

		if (_KeyPressed == KEYCANCEL || _KeyPressed < 1) //Exit 
			goto Cleanup;

		if (_KeyPressed == KEYENTER) {//Print
			if (first_Flag == 1) {
				printform_PrintReportDateHeader2(&tran_info, TR("شیفت غیر فعال میباشد", "Show Transactions"));
				printform_PrintCurrentDateTime();
			}
			_Print_RepScrollTransDetails(&tran_info);
			first_Flag++;
		}

		fileManagement_seekInFile(fileManagement, -(nLenghtTran * _RecordPos) - nLenghtTran, FILE_SEEK_FROM_END);
	}

Cleanup:
	fileManagement_closeFile(fileManagement);
	return;
}
//=============================================================================
int _GetNextPosition(int currentPosition, char _TransKind) {
	int position = 0;
	if (_TransKind == 'A') {//All
		if (currentPosition + 1 >= _Rep_Trans_Scroll_AllCount) {
			return(currentPosition);
		}
		else {
			return(currentPosition + 1);
		}
	}
	for (position = currentPosition + 1; position < 100; position++) {
		if (_Rep_Trans_Scroll_Positions[position] == _TransKind) {
			return(position);
		}
	}
	return(currentPosition);
}
int _GetPriorPosition(int currentPosition, char _TransKind) {
	int position = 0 ;
	if (_TransKind == 'A') {//All
		if (currentPosition - 1 < 0) {
			return(currentPosition);
		}
		else {
			return(currentPosition - 1);
		}
	}
	for (position = currentPosition - 1; position >= 0; position--) {
		if (_Rep_Trans_Scroll_Positions[position] == _TransKind) {
			return(position);
		}
	}
	return (currentPosition);
}
void _Print_RepScrollTransDetails( Transaction *tran_info) {
	Print_RepScrollTransDetails(tran_info);
}
void _PrintDetailsOnScreen( Transaction *tran_info, char *_szTempTitle, int _TransCount, int _Counter) {
	char _szTemp1[32] = { 0 };
	char _szThousandsNumber[13] = { 0 };
	
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1);//Big
	screen_arabicFont_setReverseMode(1, 1);
	screen_showStringOnCenter(0, _szTempTitle);
	screen_arabicFont_setReverseMode(0, 0);
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 5);//Small
	screen_arabicFont_setAlign(AR_ALIGN_LEFT);

	memset(_szTemp1, 0, sizeof(_szTemp1));
	strcpy(_szTemp1, TR_CP1256("پیگیری:", "Trace:"));
	/* already CP1256 */
	sprintf(_szTemp1, "%s %d", _szTemp1, tran_info->traceNumber);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,320 - screen_arabicFont_getStringWidth((unsigned char*)_szTemp1) - 6, 1 * screen_getRowHeight() + 1);

	memset(_szTemp1, 0, sizeof(_szTemp1));
	sprintf(_szTemp1, "(%d / %d)", _TransCount, _Counter);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,6, 1 * screen_getRowHeight() + 1);
					  
	memset(_szTemp1, 0, sizeof(_szTemp1));
	strcpy(_szTemp1, TR_CP1256("زمان:", "Time:"));
	/* already CP1256 */
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,320 - screen_arabicFont_getStringWidth((unsigned char*)_szTemp1) - 6, 2 * screen_getRowHeight() - 5);

	memset(_szTemp1, 0, sizeof(_szTemp1));
	sprintf(_szTemp1, "%2.2d:%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", tran_info->gregorianDateTime.hour, tran_info->gregorianDateTime.minutes, tran_info->gregorianDateTime.seconds, tran_info->solarDateTime.day, tran_info->solarDateTime.month, tran_info->solarDateTime.year);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,6, 2 * screen_getRowHeight() - 5);
                      
	memset(_szTemp1, 0, sizeof(_szTemp1));
	strcpy(_szTemp1, card_getIssuerBankNameCp1256(tran_info->track2));
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,320 - screen_arabicFont_getStringWidth((unsigned char*)_szTemp1) - 6, 3 * screen_getRowHeight() - 12);
	memset(_szTemp1, 0, sizeof(_szTemp1));
	strncat(_szTemp1, tran_info->track2 + 12, 4);
	strcat(_szTemp1, " ** ");
	strncat(_szTemp1, tran_info->track2, 6) ;
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,6, 3 * screen_getRowHeight() - 12);

	memset(_szTemp1, 0, sizeof(_szTemp1));
	strcpy(_szTemp1, TR_CP1256("مبلغ(ریال):", "Amount(Rial):"));
	/* already CP1256 */
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1, 320 - screen_arabicFont_getStringWidth((unsigned char*)_szTemp1) - 6, 4 * screen_getRowHeight() - 19);
	{
		char* p = tran_info->amount;
		while (*p == '0') p++;
		memset(_szTemp1, 0, sizeof(_szTemp1));
		strcpy(_szTemp1, *p ? p : "0");
		memset(_szThousandsNumber, 0, sizeof(_szThousandsNumber));
		common_ThousandsGroup(_szTemp1, _szThousandsNumber);
		screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szThousandsNumber, 6, 4 * screen_getRowHeight() - 19);
	}
}
bool _ShowTransactionSummary_OnUpDownKey(int nNumber, const char* szTerminalID) {
	FileManagement* pFs;
	Transaction tran_info;

	char _SaleTotal[13];
	char _ChargeTotal[13];
	char _BillTotal[13];
	char _AllTotal[13];

	char _OilTotal[13];

	char _szTemp1[64] = { 0 };
	char _szTemp2[64] = { 0 };

	char amttmp[13] = { 0 };

	int  nLenghtTran;
	int _StrWidth;

	bool ret = true;

	screen_clear();

	memset(_Rep_Trans_Scroll_Positions, 0, sizeof(_Rep_Trans_Scroll_Positions));

	if (nNumber <= 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		return false;
	}

	nLenghtTran = sizeof(Transaction);

	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		ret = false;
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		ret = false;
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, -nLenghtTran, FILE_SEEK_FROM_CURRENT)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		ret = false;
		goto Cleanup;
	}
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 5);
	screen_arabicFont_setAlign(AR_ALIGN_LEFT);
	CLcdBgDrawImg(0, 0, "Rep_Scroll_Sum.jpg");

	_Rep_Trans_Scroll_AllCount = 0; _Rep_Trans_Scroll_SaleCount = 0; _Rep_Trans_Scroll_ChargeCount = 0; _Rep_Trans_Scroll_BillCount = 0;
	strcpy(_SaleTotal, "000000000000");
	strcpy(_ChargeTotal, "000000000000");
	strcpy(_BillTotal, "000000000000");
	strcpy(_OilTotal, "000000000000");

	while (fileManagement_readFromFile(pFs, &tran_info, nLenghtTran) > 0) {
		_Rep_Trans_Scroll_AllCount++;
		switch (tran_info.cIsoMsgType) {
		case isoSale:
		case isoSalewID:
		case isoParmissSale:
		case isoSubsidy:
		{
			_Rep_Trans_Scroll_Positions[_Rep_Trans_Scroll_AllCount - 1] = 'S';
			_Rep_Trans_Scroll_SaleCount++;
			memset(amttmp, 0, sizeof(amttmp));
			strcpy(amttmp, _SaleTotal);
			common_AddAmounts(tran_info.amount, amttmp, _SaleTotal);
		}
		break;
		case isoNormalCharge:
		case isoDirectCharge: {
			_Rep_Trans_Scroll_Positions[_Rep_Trans_Scroll_AllCount - 1] = 'C';
			_Rep_Trans_Scroll_ChargeCount++;
			memset(amttmp, 0, sizeof(amttmp));
			strcpy(amttmp, _ChargeTotal);
			common_AddAmounts(tran_info.amount, amttmp, _ChargeTotal);
		}
							  break;
		case isoBillPayment: {
			_Rep_Trans_Scroll_Positions[_Rep_Trans_Scroll_AllCount - 1] = 'B';
			_Rep_Trans_Scroll_BillCount++;
			memset(amttmp, 0, sizeof(amttmp));
			strcpy(amttmp, _BillTotal);
			common_AddAmounts(tran_info.amount, amttmp, _BillTotal);
		}
							 break;
		case isoOilSale:
		case isoGasSale:
		{
			memset(amttmp, 0, sizeof(amttmp));
			strcpy(amttmp, _OilTotal);
			common_AddAmounts(tran_info.amount, amttmp, _OilTotal);
		}
		break;
		}
		if (_Rep_Trans_Scroll_AllCount >= nNumber) {
			break;
		}

		if (!fileManagement_seekInFile(pFs, -(nLenghtTran * 2), FILE_SEEK_FROM_CURRENT)) {
			break;
		}
	}

	if (_Rep_Trans_Scroll_AllCount == 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("یافت نشد", "Transaction Not Found"), TR("هیچ تراکنشی", "Transaction Not Found"));
		ret = false;
		goto Cleanup;
	}

	memset(_szTemp1, 0, sizeof(_szTemp1));//Kharid Count
	sprintf(_szTemp1, "%d", _Rep_Trans_Scroll_SaleCount);
	_StrWidth = screen_arabicFont_getStringWidth((unsigned char*)_szTemp1);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,180 + ((235 - 180 - _StrWidth) / 2), 1 * screen_getRowHeight() + 18);

	memset(_szTemp1, 0, sizeof(_szTemp1));//Charge Count
	sprintf(_szTemp1, "%d", _Rep_Trans_Scroll_ChargeCount);
	_StrWidth = screen_arabicFont_getStringWidth((unsigned char*)_szTemp1);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1, 180 + ((235 - 180 - _StrWidth) / 2), 2 * screen_getRowHeight() + 10);

	memset(_szTemp1, 0, sizeof(_szTemp1));//Bill Count
	sprintf(_szTemp1, "%d", _Rep_Trans_Scroll_BillCount);
	_StrWidth = screen_arabicFont_getStringWidth((unsigned char*)_szTemp1);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1, 180 + ((235 - 185 - _StrWidth) / 2), 3 * screen_getRowHeight() + 3);

	memset(_szTemp1, 0, sizeof(_szTemp1));//All Count
	sprintf(_szTemp1, "%d", _Rep_Trans_Scroll_AllCount);
	_StrWidth = screen_arabicFont_getStringWidth((unsigned char*)_szTemp1);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,180 + ((235 - 185 - _StrWidth) / 2), 4 * screen_getRowHeight() - 7);

	{
		char bufferAmt[13] = { 0 };
		char* p;

		p = _SaleTotal;
		while (*p == '0') p++;
		memset(bufferAmt, 0, sizeof(bufferAmt));//Kharid Sum
		strcpy(bufferAmt, ((*p) ? p : "0"));
		common_ThousandsGroup(bufferAmt, _szTemp1);
		screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,8, 1 * screen_getRowHeight() + 18);

		p = _ChargeTotal;
		while (*p == '0') p++;
		memset(bufferAmt, 0, sizeof(bufferAmt));//Charge Sum
		strcpy(bufferAmt, ((*p) ? p : "0"));
		common_ThousandsGroup(bufferAmt, _szTemp1);
		screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,8, 2 * screen_getRowHeight() + 10);

		p = _BillTotal;
		while (*p == '0') p++;
		memset(bufferAmt, 0, sizeof(bufferAmt));//Bill Sum
		strcpy(bufferAmt, ((*p) ? p : "0"));
		common_ThousandsGroup(bufferAmt, _szTemp1);
		screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,8, 3 * screen_getRowHeight() + 3);

		strcpy(_AllTotal, "000000000000");
		memset(amttmp, 0, sizeof(amttmp));
		common_AddAmounts(_SaleTotal, _ChargeTotal, _AllTotal);
		memset(amttmp, 0, sizeof(amttmp));
		strcpy(amttmp, _AllTotal);
		common_AddAmounts(_BillTotal, amttmp, _AllTotal);
		memset(amttmp, 0, sizeof(amttmp));
		strcpy(amttmp, _AllTotal);
		common_AddAmounts(_OilTotal, amttmp, _AllTotal);

		p = _AllTotal;
		while (*p == '0') p++;
		memset(bufferAmt, 0, sizeof(bufferAmt));
		strcpy(bufferAmt, ((*p) ? p : "0"));
		common_ThousandsGroup(bufferAmt, _szTemp1);
		screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,8, 4 * screen_getRowHeight() - 7);
	}

Cleanup:
	fileManagement_closeFile(pFs);
	return ret;
}
//=============================================================================
//=============================================================================
//added
typedef struct TestUnitConfig
{

	char terminalId[9];
	char merchantId[16];
	char merchantName[33];
	char merchantPhoneNumber[19];
	char amount[13];
	ConnectionConfig connectionConfig;

}TestUnitConfig;

char* getSaleAndBalanceTpdu() {
	if (!terminalConfig.transactionSetting.tpdu.saleAndBalance) {
		return (char*)NULL;
	}
	return terminalConfig.transactionSetting.tpdu.saleAndBalance;
}
void setSaleAndBalanceTpdu(char* tpdu) {
	if (!tpdu) {
		return;
	}
	hex2bin(terminalConfig.transactionSetting.tpdu.saleAndBalance, tpdu, 6);
}
void setTransactionAmount(Transaction* transaction, char* amount) {
	if (!amount) {
		return;
	}
	if (!transaction) {
		return;
	}
	strcpy(transaction->amount, amount);
}
void setTransactionTerminalId(Transaction* transaction,char* terminalId){
	if (!terminalId) {
		return;
	}
	if (!transaction) {
		return;
	}
	strcpy(transaction->terminalId, terminalId);
}
void setTransactionMerchantId(Transaction* transaction, char* merchantId){
	if (!merchantId) {
		return;
	}
	if (!transaction) {
		return;
	}
	strcpy(transaction->merchantId, merchantId);
}

TestUnitConfig getDefaultConfig()  {
	TestUnitConfig defualtConfig;
	strcpy(defualtConfig.terminalId, terminalConfig_getMainTerminalId());
	strcpy(defualtConfig.merchantId, terminalConfig_getMainMerchantId());
	strcpy(defualtConfig.merchantName, terminalConfig_getMainMerchantName());
	strcpy(defualtConfig.merchantPhoneNumber, terminalConfig_getMainMerchantPhoneNumber());
	extern ConnectionConfig getConnectionConfig();
	defualtConfig.connectionConfig = getConnectionConfig();
	//defualtConfig.printingStatus = terminalConfig_getCustomerRecieptStatus();
	return defualtConfig;
}

ConnectionConfig getTestUnitconnectionConfig() {
	ConnectionConfig connectionConfig;

	strcpy(connectionConfig.saleAndBalancetpdu,"60010C0001");
	strcpy(connectionConfig.netSetting.hdlc.telephoneNumber1, "23059");
	strcpy(connectionConfig.netSetting.hdlc.telephoneNumber2, "23069");
	strcpy(connectionConfig.netSetting.gprs.hostIP,   "185.79.63.100");
	strcpy(connectionConfig.netSetting.lan.hostIP,    "185.79.63.100");
	strcpy(connectionConfig.netSetting.wifi.localIP,  "185.79.63.100");
	connectionConfig.netSetting.gprs.hostPort = 17777;
	connectionConfig.netSetting.lan.hostPort =  17777;
	connectionConfig.netSetting.wifi.localPort = 17777;

	return connectionConfig;
}
TestUnitConfig getTestUnitConfig() {
	TestUnitConfig testUnitConfig;

	TR_CP1256("خرید جهاد کالا", "Test Unit Purchase");

	strcpy(testUnitConfig.amount,"1000" );
	strcpy(testUnitConfig.terminalId, "05488808");
	strcpy(testUnitConfig.merchantId, "000000000762836");
	strcpy(testUnitConfig.merchantName, "Maintenance & Repair");//TR("خرید جهاد کالا", "Test Unit Purchase")
	strcpy(testUnitConfig.merchantPhoneNumber, "0218594000");
	testUnitConfig.connectionConfig = getTestUnitconnectionConfig();

	return testUnitConfig;
}

void setDefaultConfig(TestUnitConfig inputConfig, Transaction* outputTransaction) {

	//outputTransaction is optional
	if (outputTransaction) {
		memset(outputTransaction, 0, sizeof(Transaction));

		setTransactionAmount(outputTransaction, inputConfig.amount);
		setTransactionTerminalId(outputTransaction, inputConfig.terminalId);
		setTransactionMerchantId(outputTransaction, inputConfig.merchantId);
	}
	terminalConfig_setMainTerminalId(inputConfig.terminalId);
	terminalConfig_setMainMerchantId(inputConfig.merchantId);
	terminalConfig_setMainMerchantName(inputConfig.merchantName);
	terminalConfig_setMainMerchantPhoneNumber(inputConfig.merchantPhoneNumber);
	//--------------------------------------------------------------	
	setConnectionConfig(inputConfig.connectionConfig);
	//terminalConfig_setCustomerRecieptStatus(defaultConfig.printingStatus);

}

//-------------------------------------------------------------------------------------
bool hasContactlessReader() {
	bool hasContactlessReader;
	unsigned char terminalInformation[32] = { 0 };

	memset(&terminalInformation, 0, sizeof(terminalInformation));
	pal_system_get_term_info(terminalInformation);

	if (terminalInformation[12] != 0) {
		 return hasContactlessReader = true;
	}
	else {
		return hasContactlessReader = false;
	}
}

//-------------------------------------------------------------------------------------
bool checkConnection() {
	//if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
	//	int modemChk = 0x0a;
	//	mdm_dial();
	//	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("ارتباط", "Com Dialing Data"), TR("در حال", "Com Dialing Data"));
	//	while (modemChk == 0x0a) {
	//		modemChk = ModemCheck();
	////	communicationPort_usb_integer_sendAsHexaDecimal("modemchk: ", modemChk, "");
	//	}
	//	screen_clear();
	//}
	if (!net_preconnect(true)) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
			showMessageBox(TR("تغییر خودکار", "Can Not Connect"), NULL, MB_WARRNING, TOP, NULL);
			timer_start(&menuTimer);
			while (!(keyboard_getKey())) {
				if (timer_isTimedOut(&menuTimer)) {
					net_postDisconnect();
					return false;
				}
				timer_createDelay(100);
				continue;
			}
			net_postDisconnect();
			return false;
		}
		else if (terminalConfig_getConnectionType() != CONNECTION_TYPE_WIFI) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
		}
		net_postDisconnect();
		return false;
	}
	else {
		return true;
	}
}
CustomerResult testUnit_purchase(bool bWID, bool bPcPos) {
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 1");
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 2, bWID: %d", (int)(bWID));
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 3, bPcPos: %d", (int)(bPcPos));

	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction;
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	TestUnitConfig defaultConfig;
	TestUnitConfig testUnitConfig;
	unsigned char Recieptstatus;

	Recieptstatus = terminalConfig_getCustomerRecieptStatus();
	terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);

	defaultConfig = getDefaultConfig();
	testUnitConfig = getTestUnitConfig();

	setDefaultConfig(testUnitConfig,&transaction);

	//----------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, TR("گزارش صد تراکنش آخر", "There Is No Paper"), TR("کاغذ وجود ندارد", "Insert The Roll Of Paper"));
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 4, transaction.terminalId: %s", (const char*)(transaction.terminalId));
	LOG_DBG(LOG_MOD_CUSTOMER, "testUnit_purchase() 5, transaction.merchantId: %s", (const char*)(transaction.merchantId));
	if (!checkConnection()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	transaction.piccStatus = terminal_piccDetector();
	//----------------------------------------------------------------------------------------------------------------
	magneticCardReader_reset();
	ui_ShowSwipeMagnet();
	if (!magneticCardReader_read(customer_magneticCard_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	bool isMarket = false;
	if (!ui_GetAmountEditable(transaction.amount, isMarket)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	strcpy(amt, transaction.amount);
	//----------------------------------------------------------------------------------------------------------------
	if (!ui_GetSaleID(transaction.saleId)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (strcmp(transaction.saleId, "1234567890")) {
		showMessageBox(TR("نگهداری و تعمیرات", "Invalid Sale ID"), NULL, MB_WARRNING, TOP, NULL);
		keyboard_waitForPressingKey();
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	screen_clear();
	if (!cust_GetPin(false, amt)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (0) {}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&transaction);
	}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	//transaction_saveInLastTransactionFile(&transaction);


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("چاپ شود", "Processing Transaction"), TR("در حال انجام", "Processing Transaction"));
	strcpy(transaction.track2, customer_magneticCard_track2);
	strcpy(transaction.encryptedPin1, customer_magneticCard_plainedTextPin1);

	//=====================================================================================
	transaction.testStatus = true;
	customer_initializeTransaction(&transaction, isoSalewID);


	transaction_send(&transaction, bConnect);


	bool customerResult = customer_checkTransactionResult(&transaction);
	
	//terminal_checkIsThereAnyTransactionForSending()
	if (!transaction_isSuccessful(&transaction)) {
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i = 0;
			for (i = 0; i < 1; i++) {//v.j//for (i = 0; i < 2; i++) {//v.j
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
				if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(TR("تراکنش اصلاحیه", "Merchant Reversal Success"), NULL, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
		OnHook();
	}
	setDefaultConfig(defaultConfig,NULL);
	terminalConfig_setCustomerRecieptStatus(Recieptstatus);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult == true) {
		return ret;
	}
	else {
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
	terminalConfig_setCustomerRecieptStatus(Recieptstatus);
	net_disconnect();
	setDefaultConfig(defaultConfig,NULL);
	//printform_PrePrint_Failed(&transaction, 0);
	if (printform_PrintReceiptHeader(&transaction) == true) {
		printform_PrintTransactionFailed(&transaction);
	}
	return ret;
}


