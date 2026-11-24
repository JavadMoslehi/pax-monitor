#include "../Inc/Customer.h"
//=============================================================================
#include "../Inc/Common.h"
#include "../Inc/net.h"
#include "../Inc/EventManagement.h"
#include "../Inc/Utility.h"
#include "../Inc/ECR.h"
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
//=============================================================================================================
extern TAuth_Data gsAuth_Data;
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

		int nLine1 = IDS_PLEASE_ENTER_PIN_1;
		int nLine2 = bSec ? IDS_PLEASE_ENTER_PIN_2 : -1;

		timer_setTimerNumber(&timer, 0);
		timer_setTimeOut(&timer, 25 SECONDS);
		timer_start(&timer);

		keyboard_clearBuffer();
		screen_clear();
		if (nLine1 == IDS_PLEASE_ENTER_PIN_1) {
			if (nLine2 != -1) {
				screen_arabicFont_setReverseMode(1, 1);
				screen_showStringOnCenter(0, stringsResource_getStringContent(IDS_PRINT_BALANCE_WAGE));
				screen_arabicFont_setReverseMode(0, 1);
			} /* else {
			  screen_arabicFont_setReverseMode(1, 1);
			  displayShowText(0, 0, stringsResource_getStringContent(IDS_RESPONSE_CODE_REVERSAL_BALANCE_IS_INVALID_13_1));
			  screen_arabicFont_setReverseMode(0, 1);
			  }
			  */
			strcpy(amount, amt);
			if (amount) {
				char* p = amount;
				char tmp[32] = { 0 };
				strcpy(buffer, "\x20\x3a\x28\xf1\x91\xfe\xa4\x29\x20\xe6\xf3\x93\xf5");
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
				while (*p == '0') p++;
				strcpy(bufferAmt, ((*p) ? p : "0"));
				common_ThousandsGroup(bufferAmt, tmp);

				if ((int)(strlen(buffer) + strlen(tmp)) < screen_getRowHeight()) {
					strcat(buffer, tmp);
				}
				else {
					memset(buffer, 0, sizeof(buffer));
					strcpy(buffer, tmp);
					strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_BILLPAYMENT_RIAL));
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


			displayShowText(1, 0, stringsResource_getStringContent(IDS_ENTER_PIN));

			screen_arabicFont_setReverseMode(1, 1);
			switch (screen_isColor()) {
			case true:
				screen_showStringOnCenter(4, stringsResource_getStringContent(IDS_ENTER_PIN_BY_CUSTOMER));
				break;
			case false:
				screen_showStringOnCenter(3, stringsResource_getStringContent(IDS_ENTER_PIN_BY_CUSTOMER));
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
				PPret = PortRecvs(PINPAD, p + cBuff, 256 - cBuff, 100);
				if (PPret < 0) {
					////khata dar bargharariye ertebat
					//uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PP_ERR_CONNECTION_FAILED);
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
			ret = PortRecvs(PINPAD, p + cBuff, 256 - cBuff, 1000); //300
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
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PP_ERR_CONNECTION_FAILED);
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
	PortOpen(PINPAD, "115200,8,n,1"); 
	if ((ret = PortSends(PINPAD,(unsigned char *)sendingDataArray, (unsigned short)sendingDataArrayLength)) == ECR_ERR_CHANNEL_NOT_OPEN) {
		if ((ret = PortOpen(PINPAD, "115200,8,n,1")) != 0) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PP_ERR_CONNECTION_FAILED);
			return false;
		}
		if (0 >= (ret = PortSends(PINPAD,(unsigned char *)sendingDataArray, (unsigned short)sendingDataArrayLength))) {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PP_ERR_CONNECTION_FAILED);
			return false;
		}
		DEBUG("protSends err");
		DEBUGDWORD(ret);
	} else if (ret != 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PP_ERR_CONNECTION_FAILED);
		return false;
	}
	return true;
}
unsigned char pinpadCommunication_isPinpadExists() {
	char tmpBuffer[1024] = { 0 };
	int nTimeout;

	screen_clear();
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_IN_SEARCHING_PINPAD/*IDS_WAIT_FOR_PINPAD*/);



	strcpy(tmpBuffer, "\x02\x45\x43\x48\x4F\x04"/*ECHO Command*/);
	if (!pinpadCommunication_sendData(tmpBuffer, 6)) {

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PINPAD_NOT_FOUND);
		return false;
	}



	//v4.3.1-PF990610
	nTimeout = 6;
	memset(pinpadRecieveData, 0, 256);
	if (!pinpadCommunication_receiveData(tmpBuffer, nTimeout, false, false, NULL, false)) {

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PINPAD_NOT_FOUND);
		return false;
	}




	if (strncmp("OK", pinpadRecieveData + 1, 2)) {

		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PINPAD_NOT_FOUND);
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
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_WAIT_FOR_PINPAD);

	//strcpy(tmpBuffer, "\x02\x45\x43\x48\x4F\x04"/*ECHO Command*/);
	//if (!pinpadCommunication_sendData(tmpBuffer, 6)) {
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PINPAD_NOT_FOUND);
	//	return false;
	//}
	////v4.3.1-PF990610
	//nTimeout = 6;
	//memset(pinpadRecieveData, 0, 256);
	//if (!pinpadCommunication_receiveData(tmpBuffer, nTimeout, nField, bSec, amt, false)) {
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PINPAD_NOT_FOUND);
	//	return false;
	//}
	//if (strncmp("OK", pinpadRecieveData + 1, 2)) {
	//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PINPAD_NOT_FOUND);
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
	//uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_OPERATION_FAILED);
	//return 0;
	//}
	//*/



	//v4.3.1-PF990610
	if (!pinpadCommunication_sendData(buffer, strlen(buffer))) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PINPAD_NOT_FOUND);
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_OPERATION_FAILED);
		return false;
	}

	/*
	if (!pinpadCommunication_sendData(buffer, strlen(buffer), 20, nField, bSec, amt)) {
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_OPERATION_FAILED);
	return 0;
	}
	*/

	//v4.0.1
	//DEBUG(pinpadRecieveData);
	if (strncmp(pinpadRecieveData + 1, "0000000000000000", 16) == 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PINPAD_CUSTOMER_CANCEL); //IDS_OPERATION_FAILED
		return false;
	}
	else if (strncmp(pinpadRecieveData + 1, "1111111111111111", 16) == 0) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_PP_CARD_READING_ERROR);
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
void cust_MakeRRN(Transaction *tran_info, struct TRANSACTION_GAS_INFO * Tran_Gas_Info, struct TRANSACTION_OIL_INFO * Tran_Oil_Info) {
	char buffer[13] = { 0 };
	char szTerm[6] = { 0 };
	char szAudit[7] = { 0 };
	char szTime[4] = { 0 };
	int DoY;

	DoY = dateTime_getDayofYear((int)tran_info->solarDateTime.month, (int)tran_info->solarDateTime.day);

	sprintf(szTime, "%03d", DoY);
	strncpy(szTerm, tran_info->terminalId + 3, 5);
	sprintf(szAudit, "%06d", tran_info->traceNumber);

	sprintf(buffer, "%s%s%s", szTerm, szTime, szAudit + 2);

	strcpy(tran_info->referenceNumber, buffer); //needed for other Refrence handling. ex: Printing 72h because of comm error

	if (Tran_Oil_Info == NULL) {
		strcpy(Tran_Gas_Info->szOilRrn, buffer);
	}
	else if (Tran_Gas_Info == NULL) {
		strcpy(Tran_Oil_Info->szOilRrn, buffer);
	}
}
//=================================================================================================
char* cust_GenerateAndSetRRNForTransaction(Transaction *transaction) {
	char* referenceNumber = (char *)malloc(sizeof(char) * (12 + 1));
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
char* cust_GenerateAndSetRRNForTransactionGasAndOil(Transaction *transaction, struct TRANSACTION_GAS_INFO * Tran_Gas_Info, struct TRANSACTION_OIL_INFO * Tran_Oil_Info) {
	char* referenceNumber = (char *)malloc(sizeof(char) * (12 + 1));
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
	if (Tran_Oil_Info == NULL) {
		memset(Tran_Gas_Info->szOilRrn, 0, sizeof(Tran_Gas_Info->szOilRrn));
		strcpy(Tran_Gas_Info->szOilRrn, referenceNumber);
	}
	//=============================================================================================
	if (Tran_Gas_Info == NULL) {

		memset(Tran_Oil_Info->szOilRrn, 0, sizeof(Tran_Oil_Info->szOilRrn));
		strcpy(Tran_Oil_Info->szOilRrn, referenceNumber);
	}

	return referenceNumber;
}
//=============================================================================
bool cust_isThisCardTrack2ForNoorInstitute(char* inputTrack2) {
	if (inputTrack2 == NULL) {
		return false;
	}
	else {
		if (projectOfNoorInstitute.status == ALGORITHM_TYPE_IS_EXIST) {
			int i;
			char cardBin[/*6*/8 + 1];
			memset(&cardBin[0], NULL, sizeof(cardBin));
			string_substringFromIndexToLength(cardBin, inputTrack2, 0, (sizeof(cardBin) - 1));
			for (i = 0; i < projectOfNoorInstitute.numberOfBins; i++) {
				if (strcmp(cardBin, projectOfNoorInstitute.data[i]) == 0) {
					return true;
				}
				else {
					continue;
				}
			}
			return false;
		}
		else {
			return false;
		}
		
	}
}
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
		if (uiShowDialog(DIALOG_OK_CANCEL, 1, IDS_CHANGED_CONNECTION)) {
			if(terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				int res = -1;
				res = merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_WIFI);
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
				res = merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_GPRS);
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
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_ERROR_TRANS_LIMIT_1, IDS_ERROR_TRANS_LIMIT_3);
	return false;
}
bool cust_CheckShiftLimit(const char* szTerminalID) {
	if (terminalConfig_getMerchantCurrentShift(szTerminalID)->shiftNumber >= MAX_SHIFTS) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_SHIFT_NUMBER_LIMIT_1, IDS_SHIFT_NUMBER_LIMIT_2);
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
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_PINPAD_DATA_WRONG_1, IDS_PINPAD_DATA_WRONG_2);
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
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_PINPAD_DATA_WRONG_1, IDS_PINPAD_DATA_WRONG_2);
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
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_PINPAD_DATA_WRONG_1, IDS_PINPAD_DATA_WRONG_2);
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
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
				debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return false;
			}
		}
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "pinRequirement: %s", string_boolalpha(transaction_kahroba_getPinRequirement(thisTransaction)));
		switch (transaction_isKahroba(thisTransaction)) {
		case true:
			transaction_kahroba_getPinRequirement(thisTransaction)
				?
				(ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt))
				:
				NULL;
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %s", string_boolalpha(ret));
			break;
		case false:
			ret = ui_GetPin(customer_magneticCard_plainedTextPin1, bSec, amt);
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %s", string_boolalpha(ret));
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
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_PINPAD_DATA_WRONG_1, IDS_PINPAD_DATA_WRONG_2);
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
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_PINPAD_DATA_WRONG_1, IDS_PINPAD_DATA_WRONG_2);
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
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_PINPAD_DATA_WRONG_1, IDS_PINPAD_DATA_WRONG_2);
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
		if (!uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_OUTOFPAPER, IDS_TRYAGAIN)) {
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
CustomerResult cust_Purchase_Parmiss(bool bPcPos) {
	CustomerResult ret = CUSTOMER_OK;
	 Transaction tran_info;

	char amt[13] = { 0 };
	char amtBalance[13] = { 0 };

	int bConnect = false;
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();


	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	if (bPcPos) {
		;
	}
	else {
		//1.get factor no
		if (!ui_GetFactorNo(tran_info.FactorNo)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		//2.get customer Id
		if (!ui_GetCustomerId(tran_info.CustomerId)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		//3.get User Id
		if (!ui_GetUserId(tran_info.UserId)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		//4.get  amount
		if (!ui_GetAmount(tran_info.amount, false)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}

	if (terminalConfig.reserved[17] == 0x01) {
		if (!ui_GetAmountBonus(tran_info.balance)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		strcpy(amtBalance, tran_info.balance);
	}

	if (terminalConfig.reserved[17] == 0x01) {
		common_AddAmounts(tran_info.amount, tran_info.balance, amt);
	} else {
		strcpy(amt, tran_info.amount);
	}

	if (!cust_GetPin(false, amt)) {
        ret = CUSTOMER_NOK;
		goto cleanup;
    }

	if(terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if(!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if(result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//printform_PrePrint(&tran_info);
	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&tran_info);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&tran_info, isoParmissSale);

	if (!terminalConfig_printHasCondition(&tran_info)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}


	if (terminalConfig.reserved[17] == 0x01) {
		strcpy(tran_info.balance, amtBalance);
	}
	transaction_send(&tran_info , bConnect);
    
	customer_checkTransactionResult(&tran_info);
	if (bPcPos) {
		int gifNo = 0;
		screen_clear();
		gifNo = showMessageBox(IDS_NULL, IDS_CONNECTING_2PC, MB_PCPOS, BOTTOM, NULL);
		DelayMs(1000);

		switch (screen_isColor()) {
		case true:
			screen_color_gif_stop(gifNo);
			break;
		case false:
			break;
		}
		if (ecr_Generate_Buffer_Send_Data(&tran_info) != SUCCESSFULL) {
			showMessageBox(IDS_UNSUCCESSFULL_2PC, 0, MB_ERROR, TOP, NULL);
		}
	}

	if (!transaction_isSuccessful(&tran_info)) {
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i = 0;
			for (i = 0; i < 2; i++) { //v.j			
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&tran_info, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1 , 0 ,MB_SUCCESSFULL , TOP , NULL);
				} else {
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_NOK;
	} else if (terminalConfig.reserved[17] == 0x01) {
		if (atoi(tran_info.balance) > 0) {
			if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_BONUS_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
				printform_PrintBonus(&tran_info);
			}
		}
	}
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}



cleanup:

	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	printform_PrePrint_Failed_parmiss(&tran_info);
    return ret;
}
void merchant_SendPcPosResult(const Transaction* pti) {
	char sendBuff[1024] = {0};  
	char szCardNo[17];
	char snBuff[64];
	int len;
	char key[8 + 1] = "9ps)h#EH";
	char sendData[256] = {0};
	char sendData_enc[1024] = {0};
	char szid[31] = {0};
	char *p = sendBuff;
	unsigned char result;
	char refNum[12 + 1] = { 0 };
	unsigned long dwFragmentLen = 0;

	DEBUG("SendPCPOSResult");

	memset(snBuff, 0, 64);
	strcpy(snBuff, "0000");
	ReadSN((unsigned char *) (snBuff + 4));
	if (8 != strlen(snBuff + 4))
		strcpy(snBuff + 4, "22222222"); //_TEMP_SERIAL_NO

	strncpy(szCardNo, pti->track2, 16);
	szCardNo[16] = '\0';

	strcpy(szid, pti->saleId);
	common_PadLeft(szid,30,'0');


	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_RAHAN) {
		sprintf(sendData,
			"%06d|%s|%02d|%s|%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d|%s|%s|%s|%s|%s",
			pti->traceNumber, pti->referenceNumber, pti->actionCode,
			snBuff, pti->solarDateTime.year,
			pti->solarDateTime.month, pti->solarDateTime.day,
			pti->gregorianDateTime.hour, pti->gregorianDateTime.minutes,
			pti->gregorianDateTime.seconds, pti->amount, pti->merchantId,
			pti->terminalId, szCardNo,
			szid);
		des_encrypt_pf_full(sendData , key, sendData_enc , true);
		len = strlen(sendData_enc);
		
		memcpy(p,"\x02", 1);
		p += 1;
		memcpy(p , sendData_enc , len);
		p += len;

		memcpy(p,"\x04", 1);
	} 
	else {
		sprintf(sendBuff,
			"\x02%06d|%s|%02d|%s|%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d|%s|%s|%s|%s|%s\x04",
			pti->traceNumber, pti->referenceNumber, pti->actionCode,
			snBuff, pti->solarDateTime.year,
			pti->solarDateTime.month, pti->solarDateTime.day,
			pti->gregorianDateTime.hour, pti->gregorianDateTime.minutes,
			pti->gregorianDateTime.seconds, pti->amount, pti->merchantId,
			pti->terminalId, szCardNo,
			szid);
	}

	dwFragmentLen = strlen(sendBuff);

	//	result = PortSends((unsigned char)terminalConfig.uECRPort, (unsigned char*)sendBuff, (unsigned short)strlen(sendBuff));
	ecr_SendData(sendBuff, &dwFragmentLen);

}
CustomerResult cust_OilInquiry(Transaction* pti) {
	int bConnect = false;
	int Counter = 0;
FirstLine:
	bConnect = net_connect();
	if (!bConnect) {
		m_ForceDisconnect = true;
		pti->communicationError = COMM_ERR_NOSERVER;
	} else {
		if (!net_send(pti)) {
			if (pti->communicationError == COMM_ERR_SENDINGFAILED && Counter == 0) {
				bConnect = false;
				Counter++;
				m_ForceDisconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (pti->communicationError == 0) {
				pti->communicationError = COMM_ERR_BADFORMAT;
			}
			m_ForceDisconnect = true;
			net_disconnect();
		}
	}
	if (transaction_isSuccessful(pti)) {
		pti->actionCode = -1;
		return CUSTOMER_OK;
	}
	else {
		if (pti->communicationError) {
			ui_ShowCommunicationError(pti->communicationError, 0);
		}
		else {
			ui_ShowTransactionError2(pti, 0);
		}
	}
	return CUSTOMER_NOK;
}
CustomerResult cust_OilPurchase(int oil_Type) {
	CustomerResult  ret = CUSTOMER_OK;
    Transaction tran_info;
	char amt[13] = {0};
	int bConnect = false;
	char tmpAmt[32]={0};
	char OilAmount[13] = { 0 };
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();


	Tran_Oil_Info = (TRANSACTION_OIL_INFO *) malloc(sizeof(TRANSACTION_OIL_INFO));
	
	Tran_Oil_Info->oilType = 0;
	memset(Tran_Oil_Info->nOil, 0, sizeof(Tran_Oil_Info->nOil));
	memset(Tran_Oil_Info->szOilRrn, 0, sizeof(Tran_Oil_Info->szOilRrn));
	memset(Tran_Oil_Info->_F48, 0, sizeof(Tran_Oil_Info->_F48));

	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	//v2.2.30-PF990625
	if (!strlen(customer_magneticCard_track2)) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}

	if (!ui_GetVolum(Tran_Oil_Info->nOil, TYPE_OIL)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	} 
	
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

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&tran_info);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&tran_info, isoOilInq);
	Tran_Oil_Info->oilType = oil_Type;
	strcpy(tran_info.amount, Tran_Oil_Info->nOil);
	cust_GenerateAndSetRRNForTransactionGasAndOil(&tran_info, NULL, Tran_Oil_Info);
	//cust_MakeRRN(&tran_info, NULL, Tran_Oil_Info);
	
	if ((ret = cust_OilInquiry(&tran_info)) == CUSTOMER_OK) {//inquiry
		char *p = tran_info.amount;
		while (*p == '\0') p++;
		strcpy(OilAmount, *p ? p : "0");
		if (ui_ShowOilDetails(OilAmount)) {
			//if (!cust_GetPin(false, tran_info.amount)) {
			//	ret = CUSTOMER_NOK;
			//	goto cleanup;
			//}
			//TODO: This if else expression is that oil transaction has no support for pinpad(either card swipe or get pin 1)


			//======================================================================================================
			//if (!cust_GetPin(false, tran_info.amount)) {
			//	ret = CUSTOMER_NOK;
			//	goto cleanup;
			//}
			//TODO: Subject is that oil transaction has no support for pinpad(either card swipe or get pin 1)
			if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
				terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
				terminalConfig_saveFile();
				if (!cust_GetPin(false, tran_info.amount)) {
					ret = CUSTOMER_NOK;
					terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
					terminalConfig_saveFile();
					goto cleanup;
				}
				terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
				terminalConfig_saveFile();
			}
			else {
				if (!cust_GetPin(false, tran_info.amount)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
			//======================================================================================================

			bConnect = net_connect();
			if(!bConnect)
				m_ForceDisconnect = true;

			if(terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING)
			//	 printform_PrePrint(&tran_info);

			//v2.2.30-PF990625
			strcpy(tran_info.track2, customer_magneticCard_track2);
			strcpy(tran_info.encryptedPin1, customer_magneticCard_plainedTextPin1);

			tran_info.cIsoMsgType = isoOilSale;
			tran_info.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
			if (!terminalConfig_printHasCondition(&tran_info)) {
				terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			}

			terminalConfig_saveFile();

			transaction_send(&tran_info , bConnect); //oilPurchase

			// for saving nOil & oilType
			strcpy(tran_info.saleId, Tran_Oil_Info->nOil);
			sprintf(tran_info.szPeymentCount, "%d", Tran_Oil_Info->oilType);

			customer_checkTransactionResult(&tran_info);
		}
	}

	if (!transaction_isSuccessful(&tran_info)) {
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i = 0;
			for (i = 0; i < 1; i++) {
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&tran_info, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1, 0, MB_SUCCESSFULL, TOP, NULL);
				} else {
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL; 
	}

	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}


cleanup:

	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	free(Tran_Oil_Info);
	net_disconnect();

	printform_PrePrint_Failed(&tran_info, 0);
    return ret;
}
//Gas========================================================================================
bool cust_gas_MovazeMenu(void) {
	bool ret = false;
	ret = menu_gas_Movaze();
	return ret; 
}
bool gas_SaleTypeMenu(void) {
	bool ret = false;
	ret = menu_gas_SaleType(); 
	return ret; 
}
bool cust_gas_SilandrMenu(void) {
	bool ret = false;
	ret = menu_gas_Silandr();
	return ret; 
}
CustomerResult cust_GasPurchase(int oil_Type) {
	//==============================================================================================================
	Tran_Gas_Info = (TRANSACTION_GAS_INFO*)malloc(sizeof(TRANSACTION_GAS_INFO));
	memset(Tran_Gas_Info, 0, sizeof(struct TRANSACTION_GAS_INFO));
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	//==============================================================================================================
	CustomerResult ret = CUSTOMER_OK;
	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	Transaction transaction = { 0 };
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	//v2.2.30-PF990625
	if (!strlen(customer_magneticCard_track2)) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	int bConnect = false;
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
	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&transaction);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoGasMenu);
	

	Tran_Gas_Info->oilType = oil_Type;
	cust_GenerateAndSetRRNForTransactionGasAndOil(&transaction, Tran_Gas_Info, NULL);
	//cust_MakeRRN(&tran_info, Tran_Gas_Info, NULL);

	if ((ret = cust_OilInquiry(&transaction)) == CUSTOMER_OK) {//Menu Fetch
		//show movaze menu
		if (!cust_gas_MovazeMenu()) {//TODO
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		Tran_Gas_Info->nGas_Movaze_Id = atoi(g_GasMovazeItemObj.id);

		if (Tran_Gas_Info->oilType == 8 || Tran_Gas_Info->oilType == 11 || Tran_Gas_Info->oilType == 12) {
			if (!gas_SaleTypeMenu()) {//show  sil/balki menu
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			Tran_Gas_Info->nGasSaleType = g_nGasSaleType;
		}
		else if (Tran_Gas_Info->oilType == 7) {//khanevar
			Tran_Gas_Info->nGasSaleType = 1;
		}




		if (Tran_Gas_Info->nGasSaleType == 2) {//balki
			if (!ui_GetVolum(Tran_Gas_Info->nOil, TYPE_GAS)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			sprintf(transaction.amount, "%012d", atoi((char*)Tran_Gas_Info->nOil) * (atoi(transaction.amount)));
		}
		else if (Tran_Gas_Info->nGasSaleType == 1) {//silandri
			if (!cust_gas_SilandrMenu()) {//TODO
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			if (!ui_GetVolum(Tran_Gas_Info->nOil, TYPE_GAS)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			Tran_Gas_Info->nGasSlandrKG = atoi(g_GasSilandrItemObj.kg);
			Tran_Gas_Info->nGasSlandrId = atoi(g_GasSilandrItemObj.id);

			memcpy(&Tran_Gas_Info->nGasSlandrAmount, g_GasSilandrItemObj.amount, strlen(g_GasSilandrItemObj.amount));
			sprintf(transaction.amount, "%012d", atoi((char*)Tran_Gas_Info->nOil) * atoi((char*)Tran_Gas_Info->nGasSlandrAmount));
		}

		//============================new inquiery============================
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		transaction_setIsoMessageType(&transaction, isoGasAmount);
		if ((ret = cust_OilInquiry(&transaction)) == CUSTOMER_OK) {
			debug_sendToPort(true, __FILE__, __func__, __LINE__,  "after second 0110 message, ", "transaction.amount: %s", transaction.amount);
			char* p = transaction.amount;
			while (*p == '\0') p++;
			char OilAmount[12 + 1] = { 0 };
			strcpy(OilAmount, *p ? p : "0");
			if (ui_ShowOilDetails(OilAmount)) {
				//======================================================================================================
				//if (!cust_GetPin(false, tran_info.amount)) {
				//	ret = CUSTOMER_NOK;
				//	goto cleanup;
				//}
				//TODO: Subject is that oil transaction has no support for pinpad(either card swipe or get pin 1)
				if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
					terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
					terminalConfig_saveFile();
					if (!cust_GetPin(false, transaction.amount)) {
						ret = CUSTOMER_NOK;
						terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
						terminalConfig_saveFile();
						goto cleanup;
					}
					terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
					terminalConfig_saveFile();
				}
				else {
					if (!cust_GetPin(false, transaction.amount)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				}
				//======================================================================================================
				bConnect = net_connect();
				if (!bConnect) {
					m_ForceDisconnect = true;
				}

				if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {
					//	printform_PrePrint(&tran_info);
				}

				//v2.2.30-PF990625
				strcpy(transaction.track2, customer_magneticCard_track2);
				strcpy(transaction.encryptedPin1, customer_magneticCard_plainedTextPin1);

				transaction.cIsoMsgType = isoGasSale;
				transaction.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
				if (!terminalConfig_printHasCondition(&transaction)) {
					terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
				}


				terminalConfig_saveFile();

				transaction_send(&transaction, bConnect);

				// for saving nOil & oilType
				sprintf(transaction.billId, "%d", Tran_Gas_Info->nGasSaleType);
				if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_SILADR)
					sprintf(transaction.payId, "%d", Tran_Gas_Info->nGasSlandrKG);
				strcpy(transaction.saleId, Tran_Gas_Info->nOil);
				sprintf(transaction.szPeymentCount, "%d", Tran_Gas_Info->oilType);

				customer_checkTransactionResult(&transaction);
			}
		}
	}
	if (!transaction_isSuccessful(&transaction)) {
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i = 0;
			for (i = 0; i < 1; i++) {
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1, 0, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
	}
	unsigned char CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

cleanup:
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	free(Tran_Gas_Info);
	net_disconnect();

	printform_PrePrint_Failed(&transaction, 0);
	return ret;
}
//==================================================================================================
CustomerResult cust_QR_Generate(bool bPcPos) {
	CustomerResult ret = CUSTOMER_OK;
     Transaction tran_info;
	int bConnect = false;

	Tran_QR_Info = (Transaction_QR_Info *)malloc(sizeof(Transaction_QR_Info)) ;
	memset(Tran_QR_Info->QR_InvoiceNumber, 0, sizeof(Tran_QR_Info->QR_InvoiceNumber)) ;
	memset(Tran_QR_Info->QR_MobileNumber1, 0, sizeof(Tran_QR_Info->QR_MobileNumber1)) ;
	memset(Tran_QR_Info->QR_MobileNumber2, 0, sizeof(Tran_QR_Info->QR_MobileNumber2)) ;
	memset(Tran_QR_Info->_F48, 0, sizeof(Tran_QR_Info->_F48)) ;
	memset(Tran_QR_Info->_F61, 0, sizeof(Tran_QR_Info->_F61)) ;

	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	/*
	strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&tran_info);
	*/

	customer_initializeTransaction(&tran_info, isoQRGenerate);
	cust_GenerateAndSetRRNForTransaction(&tran_info);
	
	if(!ui_GetAmount(tran_info.amount, false)){
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if(!ui_Customer_QR_ChangeMobileNumbers(1, Tran_QR_Info->QR_MobileNumber1)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if(!ui_Customer_QR_ChangeMobileNumbers(2, Tran_QR_Info->QR_MobileNumber2)){
	    ret = CUSTOMER_NOK;
		goto cleanup;
	}
	
	if (terminalConfig.qr.generationReceiptKind != SETTING_OF_QR_GENERATION_RECIEPT_KIND_AUTOMATIC && !ui_Customer_QR_GetInvoiceNumber(Tran_QR_Info->QR_InvoiceNumber)) {
	    ret = CUSTOMER_NOK;
		goto cleanup;
	}
    
	screen_clear();

	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if(!bConnect) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	else{
		bConnect = net_preconnect(false);
		if(!bConnect) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2) ;

	//strcpy(tran_info.szTerminalID, terminalConfig.terminal1Id) ;
	//strcpy(tran_info.szMerchantID, terminalConfig.merchant1Id) ;
	strcpy(tran_info.track2, "5022291073773838=11111111111111111111") ;
	strcpy(tran_info.encryptedPin1, "0000") ;

	if (terminalConfig.qr.generationReceiptKind != SETTING_OF_QR_GENERATION_RECIEPT_KIND_MANUAL) { //Auto Invoice Number....
		memset(Tran_QR_Info->QR_InvoiceNumber, 0, sizeof(Tran_QR_Info->QR_InvoiceNumber));
		sprintf(Tran_QR_Info->QR_InvoiceNumber, "%0.8d%0.2d%0.2d%0.4d", atoi(tran_info.terminalId), tran_info.gregorianDateTime.hour, tran_info.gregorianDateTime.minutes, tran_info.traceNumber);
		Tran_QR_Info->QR_InvoiceNumber[16] = '\0';
	}

	transaction_send(&tran_info, bConnect);

	if (!customer_checkTransactionResult(&tran_info) || !transaction_isSuccessful(&tran_info)) {
		ret = CUSTOMER_FAIL;
	}
	
	if (ret == CUSTOMER_OK) {//Transaction is OK....
		if (strlen(Tran_QR_Info->_F48) > 0) {//Print QR....
			if (printform_QRGenerate(&tran_info)) {
				ret = CUSTOMER_OK;
			} else {
				ret = CUSTOMER_FAIL;
			}
		} else {
			ret = CUSTOMER_FAIL ;
			showMessageBox(IDS_QR_GENERATE_FAIL, 0, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		}
	}

	screen_clear() ;

	if (ret == CUSTOMER_OK) {
		struct TRANSACTION_QR_LAST_FILE qr_tran;
		FileManagement* fs;
		strcpy(qr_tran.InvoiceNumber, Tran_QR_Info->QR_InvoiceNumber);
		fs = fileManagement_openFile(FILE_NAME_OF_QR_LAST_TRANSACTION);
		if (fs == NULL) {
			fs = fileManagement_createFile(FILE_NAME_OF_QR_LAST_TRANSACTION);
		}
		if (fs) {
			truncate(fs->fileHandle, 0);
			write(fs->fileHandle, (unsigned char*)&qr_tran, sizeof(struct TRANSACTION_QR_LAST_FILE));
			fileManagement_closeFile(fs);
		}
	}

cleanup:
	net_disconnect() ;

	free(Tran_QR_Info) ;
    return ret;
}
//==================================================================================================
CustomerResult cust_QR_Inquiry_Last_10Last(char Inquiry_Last_10Last) {
	//cust_QR_Inquiry_Last....	
	struct TRANSACTION_QR_LAST_FILE qr_tran;
	CustomerResult ret = CUSTOMER_OK;
	 Transaction tran_info;
	int bConnect = false;



	Tran_QR_Info = (Transaction_QR_Info *)malloc(sizeof(Transaction_QR_Info));
	memset(Tran_QR_Info->QR_InvoiceNumber, 0, sizeof(Tran_QR_Info->QR_InvoiceNumber));
	memset(Tran_QR_Info->QR_MobileNumber1, 0, sizeof(Tran_QR_Info->QR_MobileNumber1));
	memset(Tran_QR_Info->QR_MobileNumber2, 0, sizeof(Tran_QR_Info->QR_MobileNumber2));
	memset(Tran_QR_Info->_F48, 0, sizeof(Tran_QR_Info->_F48));
	memset(Tran_QR_Info->_F61, 0, sizeof(Tran_QR_Info->_F61));

	//memset(tran_info._F48, 0, 64) ;
	//strcpy(tran_info._F48, "1|02004044;1000;095527;300309523020;6037997308437707;20200322213057") ;
	//strcpy(tran_info._F48, "317C30323030343034343B313030303B3039353532373B3330303330393532333032303B363033373939373330383433373730373B3230323030333232323133303537") ;
	//QR_LastInquiry_F48_Parse_And_Print(tran_info._F48, 1, "123456") ; 
	//return(CUSTOMER_FAIL) ;

	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	if (Inquiry_Last_10Last == 1) {//1Last
		customer_initializeTransaction(&tran_info, isoQRLastInquiry);
	}
	else {//10Last

		customer_initializeTransaction(&tran_info, isoQR10LastInquiry);
	}
	cust_GenerateAndSetRRNForTransaction(&tran_info);


	if (Inquiry_Last_10Last == 1) {//1LastQR....
		if (QR_LoadLastInquiry(&qr_tran) == true) {//read last invoice number from savedfile ....
			strcpy(Tran_QR_Info->QR_InvoiceNumber, qr_tran.InvoiceNumber);
		}
		if (!ui_Customer_QR_GetInvoiceNumber(Tran_QR_Info->QR_InvoiceNumber)) {//input invoice number with user....
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	else {//10Last....

		memset(Tran_QR_Info->QR_InvoiceNumber, 0, sizeof(Tran_QR_Info->QR_InvoiceNumber));
	}

	screen_clear();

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
	else {
		bConnect = net_preconnect(false);
		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);

	strcpy(tran_info.amount, "000000000000\0");

	strcpy(tran_info.track2, "5022291073773838=11111111111111111111");
	strcpy(tran_info.encryptedPin1, "0000");

	transaction_send(&tran_info, bConnect);

	if (!customer_checkTransactionResult(&tran_info) || !transaction_isSuccessful(&tran_info)) {
		ret = CUSTOMER_FAIL;
	}

	if (ret == CUSTOMER_OK) {//Transaction is OK....

		if (strlen(Tran_QR_Info->_F48) > 0) {//Print QR....

			if (Inquiry_Last_10Last == 1) {//1Last

				QR_LastInquiry_F48_Parse_And_Print(Tran_QR_Info->_F48, Inquiry_Last_10Last, Tran_QR_Info->QR_InvoiceNumber);
				
			}
			if (Inquiry_Last_10Last == 2) {//10Last

				QR_LastInquiry_F48_Parse_And_Print(Tran_QR_Info->_F48, Inquiry_Last_10Last, Tran_QR_Info->QR_InvoiceNumber);
			}
		}
		else {

			ret = CUSTOMER_FAIL;
			showMessageBox(IDS_QR_INQUIRY_FAIL, 0, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		}
	}


	screen_clear();

cleanup:
	net_disconnect();
	free(Tran_QR_Info);
	return ret;
}
CustomerResult customer_fuelStation_inquiry10LastTransaction() {
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction;
	int bConnect = false;
	
	fuelStation = (FuelStation *)malloc(sizeof(FuelStation));
	memset(fuelStation->nozzleNumber, 0, sizeof(fuelStation->nozzleNumber));
	memset(fuelStation->field48, 0, sizeof(fuelStation->field48));

	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	customer_initializeTransaction(&transaction, isoFuelStationInquiryTheLast10Transactions);
	cust_GenerateAndSetRRNForTransaction(&transaction);





	{
		if (!ui_Customer_fuelStation_getNozzleNumber()) {//input Nazel number with user....
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		terminalConfig_saveFile();
	}



	strcpy(fuelStation->nozzleNumber, terminalConfig.businessSetting.fuelStationSetting.nozzleNumber);
	//strcpy(fuelStation->nozzleNumber, projectOfFuel.nozzleNumber);
	



	screen_clear();

	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
		||
		terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {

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
	else {
		bConnect = net_preconnect(false);
		if (!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true, 3);
			if (result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);

	strcpy(transaction.amount, "000000000000\0");

	strcpy(transaction.track2, "5022291073773838=11111111111111111111");
	strcpy(transaction.encryptedPin1, "0000");
	transaction_send(&transaction, bConnect);

	if (!customer_checkTransactionResult(&transaction) || !transaction_isSuccessful(&transaction)) {
		ret = CUSTOMER_FAIL;
	}



	if (ret == CUSTOMER_OK) {//Transaction is OK....
		if (strlen(fuelStation->field48) > 0) {
			customer_fuelStation_inquiry10LastTranaction_parseFieldF48(fuelStation->field48, fuelStation->nozzleNumber);

		}
		else {
			ret = CUSTOMER_FAIL;
			showMessageBox(IDS_QR_INQUIRY_FAIL, 0, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		}
	}

	screen_clear();


cleanup:
	net_disconnect();
	free(fuelStation);
	return ret;
}
//==================================================================================================
bool QR_LoadLastInquiry(struct TRANSACTION_QR_LAST_FILE* qr_tr) {
	FileManagement* fs2;
	int nRead =0;

	if (0 != (fs2 = fileManagement_openFile(FILE_NAME_OF_QR_LAST_TRANSACTION))) {
	    nRead = read(fs2->fileHandle, (unsigned char*)qr_tr, sizeof(struct TRANSACTION_QR_LAST_FILE));
		fileManagement_closeFile(fs2) ;
	}

	if (nRead) {
		return(true);
	} else {
		return(false);
	}
}
//==================================================================================================
void QR_LastInquiry_F48_Parse_And_Print(char *_F48, char Inquiry_Last_10Last, char *_InvoiceNumber) {
	int i = 0;
	int j = 0;
	int numberOfTokens = 0;
	char field48[1500] = { 0 };
	//========================================================================================================
	char* records[20] = { 0 };
	//========================================================================================================
	int recordCount = 0;
	char* parsedRecords[20][20] = { 0 };
	//========================================================================================================
	QrRecords qrRecords[20] = { 0 };
	//========================================================================================================
	strcpy(field48, _F48);
	//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	//	communicationPort_usb_string_send("input _F48: ", _F48, "");
	//	communicationPort_usb_string_send("input field48: ", field48, "");
	//	communicationPort_usb_string_send("input Inquiry_Last_10Last: ", Inquiry_Last_10Last, "");
	//	communicationPort_usb_string_send("input _InvoiceNumber: ", _InvoiceNumber, "");
	//#endif
	//========================================================================================================
	numberOfTokens = utility_parseStringByCharacter(field48, "|", records);

	//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	//	communicationPort_usb_int_sendAsDecimal("numberOfTokens: ", numberOfTokens, "");
	//	for (i = 0; i < numberOfTokens; i++) {
	//		communicationPort_usb_stringArray_sendElement("records[", i, "]: ", records[i], "");
	//	}
	//	communicationPort_usb_string_send("input _F48: ", _F48, "");
	//	communicationPort_usb_string_send("input field48: ", field48, "");
	//#endif

	//========================================================================================================
	recordCount = atoi(records[0]);
	i = 0;
	j = 0;
	while (i < recordCount) {
		numberOfTokens = utility_parseStringByCharacter(records[i + 1], ";", parsedRecords[i]);
		//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
		//		for (j = 0; j < numberOfTokens; j++) {
		//			communicationPort_usb_stringBidimensionalArray_sendElement("parsedRecords[", i, "][", j, "]: ", parsedRecords[i][j], ",");
		//		}
		//		communicationPort_usb_string_send("i: ", i, "");
		//		communicationPort_usb_string_send("--------------------------------------------------------", "", "");
		//#endif

		i++;
	}
	//========================================================================================================
	for (i = 0; i < recordCount; i++) {
		j = 0;
		strcpy(qrRecords[i].terminalId, parsedRecords[i][j]);
		j++;
		strcpy(qrRecords[i].amount, parsedRecords[i][j]);
		j++;
		strcpy(qrRecords[i].traceNumber, parsedRecords[i][j]);
		j++;
		strcpy(qrRecords[i].referenceNumber, parsedRecords[i][j]);
		j++;
		strcpy(qrRecords[i].pan, parsedRecords[i][j]);
		j++;
		strcpy(qrRecords[i].dateTime, parsedRecords[i][j]);
		j++;
		strcpy(qrRecords[i].paymentType, parsedRecords[i][j]);
	}
	//========================================================================================================

	//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	//	i = 0;
	//	while (i < recordCount) {
	//		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].terminalId: ", qrRecords[i].terminalId, "");
	//		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].amount: ", qrRecords[i].amount, "");
	//		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].traceNumber: ", qrRecords[i].traceNumber, "");
	//		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].referenceNumber: ", qrRecords[i].referenceNumber, "");
	//		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].pan: ", qrRecords[i].pan, "");
	//		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].dateTime: ", qrRecords[i].dateTime, "");
	//		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].paymentType: ", qrRecords[i].paymentType, "");
	//		communicationPort_usb_string_send("-------------------------------------------------", "", "");
	//		i++;
	//	}
	//#endif

	//========================================================================================================

	//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	//for (i = 0; i < recordCount; i++) {
	//	printform_QrRecords(qrRecords[i], "");
	//}
	//#endif

	//========================================================================================================


	char _AmountWithSeparator[12 + 4 + 1] = { 0 };
	char szTemp[32];
	char szTemp2[16 + 1];	
	i = 0;
	unsigned char keyPressedByUser = '\0';

	while (keyPressedByUser != KEYCANCEL) {
	First:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE//DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].terminalId: ", qrRecords[i].terminalId, "");
		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].amount: ", qrRecords[i].amount, "");
		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].traceNumber: ", qrRecords[i].traceNumber, "");
		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].referenceNumber: ", qrRecords[i].referenceNumber, "");
		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].pan: ", qrRecords[i].pan, "");
		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].dateTime: ", qrRecords[i].dateTime, "");
		communicationPort_usb_stringArray_sendElement("qrRecords[", i, "].paymentType: ", qrRecords[i].paymentType, "");
#endif
		//-----------------------------------------------------------------------------------------------------------------
		switch (screen_isColor()) {
		case true:
			screen_clear();
			CLcdBgDrawImg(0, 0, "Print_Next_Prior.jpg");
			break;
		case false:
		default:
			break;
		}
		//-----------------------------------------------------------------------------------------------------------------
		memset(szTemp, 0, sizeof(szTemp));
		sprintf(szTemp, ")%d/%d(", recordCount, i + 1);
		displayShowTextL(0, 0, szTemp);
		//-----------------------------------------------------------------------------------------------------------------
		memset(szTemp, 0, sizeof(szTemp));
		common_ThousandsGroup(qrRecords[i].amount, _AmountWithSeparator);
		sprintf(szTemp, "%s: %s", stringsResource_getStringContent(IDS_INVOICEAMOUNT), _AmountWithSeparator);
		displayShowText(0, 0, szTemp);
		//-----------------------------------------------------------------------------------------------------------------
		memset(szTemp, 0, sizeof(szTemp));
		sprintf(szTemp, "%s: %s", stringsResource_getStringContent(IDS_TRACENUMBER), qrRecords[i].traceNumber);
		displayShowText(1, 0, szTemp);
		//-----------------------------------------------------------------------------------------------------------------
		memset(szTemp, 0, sizeof(szTemp));
		memset(szTemp2, 0, sizeof(szTemp2));
		strncat(szTemp2, qrRecords[i].pan + 12, 4);
		strcat(szTemp2, " ** ");
		strncat(szTemp2, qrRecords[i].pan, 6);
		sprintf(szTemp, "%s: %s", stringsResource_getStringContent(IDS_CARDNUMBER), szTemp2);
		displayShowText(2, 0, szTemp);
		//-----------------------------------------------------------------------------------------------------------------
		{
			memset(szTemp, 0, sizeof(szTemp));
			DateTime gregorianDateTime;
			DateTime solarDateTime;
			memset(&gregorianDateTime, 0, sizeof(gregorianDateTime));
			memset(&solarDateTime, 0, sizeof(solarDateTime));
			{
				char year[4 + 1] = { 0 };
				char month[2 + 1] = { 0 };
				char day[2 + 1] = { 0 };
				char hour[2 + 1] = { 0 };
				char minute[2 + 1] = { 0 };
				char second[2 + 1] = { 0 };
				strcpy(year, common_SubString(year, qrRecords[i].dateTime, 0, 4));
				strcpy(month, common_SubString(month, qrRecords[i].dateTime, 4, 2));
				strcpy(day, common_SubString(day, qrRecords[i].dateTime, 6, 2));
				strcpy(hour, common_SubString(hour, qrRecords[i].dateTime, 8, 2));
				strcpy(minute, common_SubString(minute, qrRecords[i].dateTime, 10, 2));
				strcpy(second, common_SubString(second, qrRecords[i].dateTime, 12, 2));

				gregorianDateTime.year = (short int)atoi(year);
				gregorianDateTime.month = (char)atoi(month);
				gregorianDateTime.day = (char)atoi(day);
				gregorianDateTime.hour = (char)atoi(hour);
				gregorianDateTime.minutes = (char)atoi(minute);
				gregorianDateTime.seconds = (char)atoi(second);
			}

			dateTime_convertDateFromGregorianToPersian(&solarDateTime,&gregorianDateTime);



			dateTime_convertDateFromGregorianToPersian(&solarDateTime,&gregorianDateTime);

			sprintf(szTemp,
				"%s: %2.2d:%2.2d-%2.2d/%2.2d/%4.4d",
				stringsResource_getStringContent(IDS_ZAMAN),
				solarDateTime.hour,
				solarDateTime.minutes,
				solarDateTime.day,
				solarDateTime.month,
				solarDateTime.year);
			displayShowText(3, 0, szTemp);
		}
		//-----------------------------------------------------------------------------------------------------------------
		timer_start(&menuTimer);
		while (!timer_isTimedOut(&menuTimer)) {
			
			keyPressedByUser = keyboard_getKey();

			switch (keyPressedByUser) {
			case KBD_ENTER:
			{
				printform_QrRecords(qrRecords[i], "");
			}
			break;

			case KBD_CANCEL:
			{
				screen_clear();
				return;
			}
			break;

			case KEYDOWN://Next Record...
			{

				if (0 <= i && i < (recordCount - 1)) {
					i++;
				}
				else {
					i = 0;
				}
				goto First;
			}
			break;

			case KEYUP://Previous Record....
			{
				if (0 < i && i < recordCount) {
					i--;
				}
				else {
					i = recordCount - 1;
				}
				goto First;
			}
			break;
			//case KEY0:
			//{
			//	int k = 0;
			//	for (k = 0; k < recordCount; k++) {
			//		printform_QrRecords(qrRecords[k], "");
			//	}
			//}
			//break;
			
			}
			//timer_createDelay(100);
		}
	}
	screen_color_setBackGroundColor(0xFFFFFFFF);//Clear bg of lcd....
}
void customer_fuelStation_inquiry10LastTranaction_parseFieldF48(char *inputField48, char *inputNozzleNumber) {
	int i = 0;
	int j = 0;
	int numberOfTokens = 0;
	char field48[1500] = { 0 };
	//========================================================================================================
	char* records[20] = { 0 };
	//========================================================================================================
	int recordCount = 0;
	char* parsedRecords[20][20] = { 0 };
	//========================================================================================================
	FuelStationRecord fuelStationRecords[20] = { 0 };
	//========================================================================================================
	strcpy(field48, inputField48);
	//========================================================================================================
	numberOfTokens = utility_parseStringByCharacter(field48, "|", records);

	//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	//	communicationPort_usb_int_sendAsDecimal("numberOfTokens: ", numberOfTokens, "");
	//	for (i = 0; i < numberOfTokens; i++) {
	//		communicationPort_usb_stringArray_sendElement("records[", i, "]: ", records[i], "");
	//	}
	//	communicationPort_usb_string_send("input inputField48: ", inputField48, "");
	//	communicationPort_usb_string_send("input field48: ", field48, "");
	//#endif

	//========================================================================================================
	recordCount = atoi(records[0]);
	i = 0;
	j = 0;
	while (i < recordCount) {
		numberOfTokens = utility_parseStringByCharacter(records[i + 1], ";", parsedRecords[i]);

		//#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
		//		for (j = 0; j < numberOfTokens; j++) {
		//			communicationPort_usb_stringBidimensionalArray_sendElement("parsedRecords[", i, "][", j, "]: ", parsedRecords[i][j], ",");
		//		}
		//		communicationPort_usb_string_send("i: ", i, "");
		//		communicationPort_usb_string_send("--------------------------------------------------------", "", "");
		//#endif

		i++;
	}
	//========================================================================================================
	for (i = 0; i < recordCount; i++) {
		j = 0;
		strcpy(fuelStationRecords[i].terminalId, parsedRecords[i][j]);
		j++;
		strcpy(fuelStationRecords[i].amount, parsedRecords[i][j]);
		j++;
		strcpy(fuelStationRecords[i].traceNumber, parsedRecords[i][j]);
		j++;
		strcpy(fuelStationRecords[i].referenceNumber, parsedRecords[i][j]);
		j++;
		strcpy(fuelStationRecords[i].pan, parsedRecords[i][j]);
		j++;
		strcpy(fuelStationRecords[i].dateTime, parsedRecords[i][j]);
		j++;
		strcpy(fuelStationRecords[i].paymentType, parsedRecords[i][j]);
	}
	//=========================================================================================================
	i = 0;
	//=========================================================================================================
	unsigned char keyPressedByUser = '\0';;
	//=========================================================================================================
	while (keyPressedByUser != KEYCANCEL) {
	First:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
		communicationPort_usb_int_sendAsDecimal("i: ", i, "");
		transaction_fuelStationRecord_debug(&fuelStationRecords[i]);
#endif
		//-----------------------------------------------------------------------------------------------------
		ui_fuelStationRecord_display(&fuelStationRecords[i], i, recordCount);
		//-----------------------------------------------------------------------------------------------------
		timer_start(&menuTimer);
		while (!timer_isTimedOut(&menuTimer)) {
			keyPressedByUser = keyboard_getKey();
			switch (keyPressedByUser) {
			case KBD_ENTER:
				printform_printFuelStationRecord(&fuelStationRecords[i]);
				break;
			case KBD_CANCEL:
				screen_clear();
				return;
				break;
			case KEYDOWN://Next Record...
				if (0 <= i && i < (recordCount - 1)) {
					i++;
				}
				else {
					i = 0;
				}
				goto First;
				break;
			case KEYUP://Previous Record....
				if (0 < i && i < recordCount) {
					i--;
				}
				else {
					i = recordCount - 1;
				}
				goto First;
				break;
			}

		}
	}
	screen_color_setBackGroundColor(0xFFFFFFFF);//Clear bg of lcd....
}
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
bool parse_Oil_Estelam_F48(char* data) {
	char temp[20] = { 0 };
	char temp2[20] = { 0 };
	char temp3 = { 0 };
	char* ptr = data;
	int len;
	//bool ret = true;

	DEBUG("EstelamParse48");

	Tran_Oil_Info->oilType = OILTYPE_UNKNOWN;

	ptr += read_delimilator(ptr, temp, '|', 0) + 1;
	strncpy(temp2, temp, 4);
	if (strcmp(temp2, "KH50") != 0) {
		return false;
	}

	//len
	memset(temp2, 0, sizeof(temp2));
	strncpy(temp2, temp+4, 2);
	len = atoi(temp2);
	data[len+4+2] = '|'; //Passed KH05 + LL

	//Type
	memset(temp2, 0, sizeof(temp2));
	strcpy(temp2, temp + 6);
	temp3 = temp2[0];

	switch (temp3) {
	case 'c': //Cylinder Gass
	case 'C':
		Tran_Gas_Info->nGasSaleType = 1;
		break;
	case 'b': //Bulk Gass
	case 'B':
		Tran_Gas_Info->nGasSaleType = 2;
		break;
	default: //Oil
		Tran_Gas_Info->nGasSaleType = 0;
		Tran_Oil_Info->oilType = atoi(temp2);
		break;
	}


	if (Tran_Gas_Info->nGasSaleType != 0) {//Gass
		DEBUG("GasType");
		DEBUGDWORD(Tran_Gas_Info->nGasSaleType);

		if (Tran_Gas_Info->nGasSaleType == 1) {//cylinder
			DEBUG("Cylinder");

			memset(temp, 0, sizeof(temp));
			ptr += read_delimilator(ptr, temp, '|', 0) + 1;
			Tran_Gas_Info->nGasSlandrKG = atoi(temp);
			DEBUG("Cylinder KG");
			DEBUGDWORD(Tran_Gas_Info->nGasSlandrKG);

			ptr += read_delimilator(ptr, Tran_Gas_Info->nGasSlandrAmount, '|', 0) + 1;
			DEBUG("Gas Amount");
			DEBUG(Tran_Gas_Info->nGasSlandrAmount);

			memset(temp, 0, sizeof(temp));
			ptr += read_delimilator(ptr, temp, '|', 0) + 1;
			Tran_Gas_Info->nGasSlandrId = atoi(temp);
			DEBUG("Cylinder ID");
			DEBUGDWORD(Tran_Gas_Info->nGasSlandrId);

			ptr += read_delimilator(ptr, Tran_Gas_Info->nOil, '|', 0) + 1;
			DEBUG("Cylinder Volum");
			DEBUG(Tran_Gas_Info->nOil);

			memset(temp, 0, sizeof(temp));
			ptr += read_delimilator(ptr, temp, '|', 0) + 1;
			Tran_Gas_Info->oilType = atoi(temp);
			//Tran_Oil_Info->oilType = Tran_Gas_Info->oilType;
			DEBUG("Oil Type");
			DEBUGDWORD(Tran_Gas_Info->oilType);

			memset(temp, 0, sizeof(temp));
			ptr += read_delimilator(ptr, temp, '|', 0) + 1;
			Tran_Gas_Info->nGas_Movaze_Id = atoi(temp);
			DEBUG("Movaze ID");
			DEBUGDWORD(Tran_Gas_Info->nGas_Movaze_Id);

			ptr += read_delimilator(ptr, Tran_Gas_Info->szOilRrn, '|', 0) + 1;
			DEBUG("OilRRN");
			DEBUG(Tran_Gas_Info->szOilRrn);
		}
		else if (Tran_Gas_Info->nGasSaleType == 2) //bulk
		{
			DEBUG("Bulk");

			ptr += read_delimilator(ptr, Tran_Gas_Info->nOil, '|', 0) + 1;
			DEBUG("Gas Volum");
			DEBUG(Tran_Gas_Info->nOil);

			memset(temp, 0, sizeof(temp));
			ptr += read_delimilator(ptr, temp, '|', 0) + 1;
			Tran_Gas_Info->nGas_Movaze_Id = atoi(temp);
			DEBUG("Movaze ID");
			DEBUGDWORD(Tran_Gas_Info->nGas_Movaze_Id);

			memset(temp, 0, sizeof(temp));
			ptr += read_delimilator(ptr, temp, '|', 0) + 1;
			Tran_Gas_Info->oilType = atoi(temp);
			//Tran_Oil_Info->oilType = Tran_Gas_Info->oilType;
			DEBUG("Oil Type");
			DEBUGDWORD(Tran_Gas_Info->oilType);

			ptr += read_delimilator(ptr, Tran_Gas_Info->szOilRrn, '|', 0) + 1;
			DEBUG("OilRRN");
			DEBUG(Tran_Gas_Info->szOilRrn);
		}
	} else { //Oil
		DEBUG("OilType");
		DEBUGDWORD(Tran_Oil_Info->oilType);

		ptr += read_delimilator(ptr, Tran_Oil_Info->nOil, '|', 0) + 1;
		ptr += read_delimilator(ptr, Tran_Oil_Info->szOilRrn, '|', 0) + 1;
	}
	return true;
}
//==================================================================================================
CustomerResult customer_bakery_printCurrentTurnForCustomer() {
	printform_printCurrentTurnOfBakery(NULL, 0);
	return CUSTOMER_OK;
}
CustomerResult customer_turning_printCurrentTurnForCustomer() {
	printform_printCurrentTurnOfBusinessTurning(NULL, 0);
	return CUSTOMER_OK;
}
CustomerResult customer_purchase(bool bWID, bool bPcPos) {
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "bWID: %s", string_boolalpha(bWID));
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "bPcPos: %s", string_boolalpha(bPcPos));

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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	terminal_getDateTime(&transaction.gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&transaction.solarDateTime, &transaction.gregorianDateTime);
		//----------------------------------------------------------------------------------------------------------------
	if (!bPcPos) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
			ret = false;
			goto cleanup;
		}
	}
	else {
		switch (nMerchantIndex) {
		case 1:
			//v2.2.29-PF990615
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			//strcpy(transaction.szTerminalID, terminalConfig.terminal1Id);
			//strcpy(transaction.szMerchantID, terminalConfig.merchant1Id);
			break;
		case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
			strcpy(transaction.terminalId, terminalConfig_getSubTerminalId(nMerchantIndex - 1));
			strcpy(transaction.merchantId, terminalConfig_getSubMerchantId(nMerchantIndex - 1));
			break;

		default:
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction.terminalId: %s", transaction.terminalId);
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction.merchantId: %s", transaction.merchantId);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (cust_CheckTransLimit(&transaction) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (bPcPos) {
		int amount_Len = 0;
		int len = 0;
		char szAmount[12 + 1] = { 0 };
		char trimAmount[12 + 1] = { 0 };
		int ret2;

		memset(szAmount, 0, sizeof(szAmount));

		strcpy(szAmount, "000000000000");
		strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);

		len = strlen(gsAuth_Data.Auth_AMOUNT);
		common_trimLeft(trimAmount, '0');

		//TODO: Added by Moslehi, (atoi(gsAuth_Data.Auth_AMOUNT) >= 500000000) is for amounts which
		//is larger than 500,000,000 rials from PCPOS
		if (strlen(trimAmount) <= 3 || (atoi(gsAuth_Data.Auth_AMOUNT) > 500000000)) {
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, NULL);
			keyboard_waitForPressingKey();
			ret = CUSTOMER_NOK;
			goto cleanup;
		}

		memset(transaction.amount, 0, sizeof(transaction.amount));
		memcpy(szAmount + (12 - len), gsAuth_Data.Auth_AMOUNT, len);
		memcpy(transaction.amount, szAmount, strlen(szAmount));

		memset(tmpAmt, 0, sizeof(tmpAmt));
		common_ThousandsGroup(trimAmount, tmpAmt);

		//v2.2.30-PF990624
		/*
		if((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		if(ret2 == true) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			if (ret2 == 1) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (ret2 == 1) {
					magneticCardReader_reset();
					ui_ShowSwipeMagnet();
					if (!magneticCardReader_read(customer_magneticCard_track2)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				}
			}
			else {
				if ((ret2 = ui_ConfirmAmount(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				strcpy(customer_magneticCard_track2, "0");
			}
		}
	}
	else {
		bool isMarket = false;
		if (bWID) {
			isMarket = false;
		}
		else {
			isMarket = true;
		}
		if ((bWID == true) && (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST)) {
			;
		}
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
		if (bPcPos) {
			memcpy(transaction.saleId, gsAuth_Data.Auth_ID, strlen(gsAuth_Data.Auth_ID));
			if (!ui_ConfirmID(IDS_MENU2_CUSTOMER_SALEWID, transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			//========================================================================================================
			if (!ui_GetSaleID(transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			//========================================================================================================
			if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST) {
				if (!ui_GetAmount(transaction.amount, false)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (terminalConfig.reserved[17] == 0x01) {
					if (!ui_GetAmountBonus(transaction.balance)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
					strcpy(amtBalance, transaction.balance);
				}
			}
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
	if (bPcPos) {
		switch (terminalConfig_getConnectionType()) {
		case CONNECTION_TYPE_HDLC:
		case CONNECTION_TYPE_LAN:
			bConnect = net_connect();
			if (!bConnect) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			break;
		}
	}
	//----------------------------------------------------------------------------------------------------------------

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&transaction);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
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

	if (bPcPos) {//v2.2.30-PF990622
		if (!strcmp(gsAuth_Data.Auth_TYPE, "10")) {//Tashim
			terminalConfig_setSpecialTpduStatus(true);
			strcpy(transaction.field46, gsAuth_Data.Auth_ADD_DATA_1);
		}
	}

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

	if (bPcPos) {
		if (transaction.communicationError == 0) {
			merchant_SendPcPosResult(&transaction);
		}
	}



	bool customerResult = customer_checkTransactionResult(&transaction);
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "customerResult: %s", string_boolalpha(customerResult));
	if (!transaction_isSuccessful(&transaction)) {
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		if (terminal_checkIsThereAnyTransactionForSending()) {
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			int i = 0;
			for (i = 0; i < 1; i++) {
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					transaction_setOkLastTransaction();
					showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1, 0, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	else if (terminalConfig.reserved[17] == 0x01) {
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		if (atoi(transaction.balance) > 0) {
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_BONUS_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				printform_PrintBonus(&transaction);
			}
		}
	}
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult == true) {
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return ret;
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, "in to cleanup", NULL);
	if ((transaction_isKahroba(&transaction)) && (ret == CUSTOMER_NOK)) {
		transaction_setOkLastTransaction();
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
		net_disconnect();
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
		return ret;
	}
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	net_disconnect();
	//printform_PrePrint_Failed(&transaction, 0);
	if (printform_PrintReceiptHeader(&transaction) == true) {
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		printform_PrintTransactionFailed(&transaction);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
	return ret;
}


CustomerResult customer_kishLoverFirstMarket_inquiry(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_kishLoverFirstMarket_inquiry() 1", "", "");
#endif


	int bConnect = false;
	int Counter = 0;;
FirstLine:
	//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)danger
	bConnect = net_connect();

	if (!bConnect) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 2", "", "");
#endif
		m_ForceDisconnect = true;
		thisTransaction->communicationError = COMM_ERR_NOSERVER;
	}
	else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 3", "", "");
#endif
		//net_send(pti);
		if (!net_send(thisTransaction)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 4", "", "");
#endif
			if (thisTransaction->communicationError == COMM_ERR_SENDINGFAILED && Counter == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 5", "", "");
#endif
				bConnect = false;
				Counter++;
				m_ForceDisconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (thisTransaction->communicationError == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 6", "", "");
#endif				
				thisTransaction->communicationError = COMM_ERR_BADFORMAT;
			}
			m_ForceDisconnect = true;
			net_disconnect();
		}
	}
	if (transaction_isSuccessful(thisTransaction)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 7", "", "");
#endif
		thisTransaction->actionCode = -1;
		return CUSTOMER_OK;
	}
	else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 8", "", "");
#endif
		if (thisTransaction->communicationError) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 9", "", "");
#endif
			ui_ShowCommunicationError(thisTransaction->communicationError, false);
		}
		else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 10", "", "");
#endif
			if (thisTransaction->actionCode == 48) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 11", "", "");
#endif
				customer_checkTransactionResult(thisTransaction);
			}
			else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 12", "", "");
#endif
				ui_ShowTransactionError2(thisTransaction, false);
			}
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 13", "", "");
#endif
	return CUSTOMER_NOK;
}
CustomerResult customer_kishLoverFirstMarket_registerCard(bool bWID, bool bPcPos) {

	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = { 0 };
	char nationalCode[10 + 1] = { 0 };
	char phoneNumber[11 + 1] = { 0 };
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	////----------------------------------------------------------------------------------------------------------------
	//switch (terminalConfig_getCustomerRecieptStatus()) {
	//case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
	//	if (!cust_CheckPrinterPaper()) {
	//		ret = CUSTOMER_NOK;
	//		goto cleanup;
	//	}
	//case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
	//	if (printer_isExsitPaper() == false)
	//		uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
	//	break;
	//}
	////----------------------------------------------------------------------------------------------------------------
	if (!bPcPos) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
			ret = false;
			//goto cleanup;
			return ret;
		}
	}
	else {
		switch (nMerchantIndex) {
		case 1:
			//v2.2.29-PF990615
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				//goto cleanup;
				return ret;
			}
			//strcpy(transaction.szTerminalID, terminalConfig.terminal1Id);
			//strcpy(transaction.szMerchantID, terminalConfig.merchant1Id);
			break;
		case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
			strcpy(transaction.terminalId, terminalConfig_getSubTerminalId(nMerchantIndex - 1));
			strcpy(transaction.merchantId, terminalConfig_getSubMerchantId(nMerchantIndex - 1));
			break;
		default:
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				//goto cleanup;
				return ret;
			}
			break;
		}
	}
	////-----------------------------------------------------------------------------------------------------------------------------
	//if (cust_CheckTransLimit(&transaction) == false) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	////-----------------------------------------------------------------------------------------------------------------------------
	//if (bPcPos) {
	//	int amount_Len = 0;
	//	int len = 0;
	//	char szAmount[12 + 1] = { 0 };
	//	char trimAmount[12 + 1] = { 0 };
	//	int ret2;
	//
	//	memset(szAmount, 0, sizeof(szAmount));
	//
	//	strcpy(szAmount, "000000000000");
	//	strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);
	//
	//	len = strlen(gsAuth_Data.Auth_AMOUNT);
	//	common_trimLeft(trimAmount, '0');
	//
	//	//TODO: Added by Moslehi, (atoi(gsAuth_Data.Auth_AMOUNT) >= 500000000) is for amounts which
	//	//is larger than 500,000,000 rials from PCPOS
	//	if (strlen(trimAmount) <= 3 || (atoi(gsAuth_Data.Auth_AMOUNT) > 500000000)) {
	//		showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, NULL);
	//		keyboard_waitForPressingKey();
	//		ret = CUSTOMER_NOK;
	//		goto cleanup;
	//	}
	//
	//	memset(transaction.amount, 0, sizeof(transaction.amount));
	//	memcpy(szAmount + (12 - len), gsAuth_Data.Auth_AMOUNT, len);
	//	memcpy(transaction.amount, szAmount, strlen(szAmount));
	//
	//	memset(tmpAmt, 0, sizeof(tmpAmt));
	//	common_ThousandsGroup(trimAmount, tmpAmt);
	//
	//	//v2.2.30-PF990624
	//	/*
	//	if((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//	}
	//	if(ret2 == true) {
	//	magneticCardReader_reset();
	//	ui_ShowSwipeMagnet();
	//	if (!magneticCardReader_read(customer_magneticCard_track2)) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//	}
	//	}
	//	*/
	//	if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
	//		if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//		if (ret2 == true) {
	//			magneticCardReader_reset();
	//			ui_ShowSwipeMagnet();
	//			if (!magneticCardReader_read(customer_magneticCard_track2)) {
	//				ret = CUSTOMER_NOK;
	//				goto cleanup;
	//			}
	//		}
	//	}
	//	else {
	//		if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
	//			if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
	//				ret = CUSTOMER_NOK;
	//				goto cleanup;
	//			}
	//			if (ret2 == true) {
	//				magneticCardReader_reset();
	//				ui_ShowSwipeMagnet();
	//				if (!magneticCardReader_read(customer_magneticCard_track2)) {
	//					ret = CUSTOMER_NOK;
	//					goto cleanup;
	//				}
	//			}
	//		}
	//		else {
	//			if ((ret2 = ui_ConfirmAmount(tmpAmt)) == false) {
	//				ret = CUSTOMER_NOK;
	//				goto cleanup;
	//			}
	//			strcpy(customer_magneticCard_track2, "0");
	//		}
	//	}
	//}
	//else {
	//	bool isMarket = false;
	//	if (bWID) {
	//		isMarket = false;
	//	}
	//	else {
	//		isMarket = true;
	//	}
	//	if ((bWID == true) && (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST)) {
	//		;
	//	}
	//	else {
	//		if (!ui_GetAmount(transaction.amount, isMarket)) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//	}
	//}
	////----------------------------------------------------------------------------------------------------------------
	//if (terminalConfig.reserved[17] == 0x01) {
	//	if (!ui_GetAmountBonus(transaction.balance)) {
	//		ret = CUSTOMER_NOK;
	//		goto cleanup;
	//	}
	//	strcpy(amtBalance, transaction.balance);
	//}
	////----------------------------------------------------------------------------------------------------------------
	//if (bWID) {
	//	if (bPcPos) {
	//		memcpy(transaction.saleId, gsAuth_Data.Auth_ID, strlen(gsAuth_Data.Auth_ID));
	//		if (!ui_ConfirmID(IDS_MENU2_CUSTOMER_SALEWID, transaction.saleId)) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//	}
	//	else {
	//		//========================================================================================================
	//		if (!ui_GetSaleID(transaction.saleId)) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//		//========================================================================================================
	//		if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST) {
	//			if (!ui_GetAmount(transaction.amount, false)) {
	//				ret = CUSTOMER_NOK;
	//				goto cleanup;
	//			}
	//			if (terminalConfig.reserved[17] == 0x01) {
	//				if (!ui_GetAmountBonus(transaction.balance)) {
	//					ret = CUSTOMER_NOK;
	//					goto cleanup;
	//				}
	//				strcpy(amtBalance, transaction.balance);
	//			}
	//		}
	//	}
	//}
	//
	//----------------------------------------------------------------------------------------------------------------
	//if (terminalConfig.reserved[17] == 0x01) {
	//	common_AddAmounts(transaction.amount, transaction.balance, amt);
	//}
	//else {
	//	strcpy(amt, transaction.amount);
	//}
	//----------------------------------------------------------------------------------------------------------------

	//----------------------------------------------------------------------------------------------------------------
	if (strlen(customer_magneticCard_track2) == 0) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
			return CUSTOMER_NOK;
		}
	}
	//----------------------------------------------------------------------------------------------------------------

	Operator operatorNumber= ui_GetMobileNo(phoneNumber);
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	communicationPort_usb_int_sendAsDecimal("operatorNumber: ", operatorNumber, "");
#endif

	switch (operatorNumber ) {
	case OPERATOR_MTN:
	case OPERATOR_MCI:
	case OPERATOR_RTL:
	case OPERATOR_UNKHOWN:
		break;
	case OPERATOR_INVALID:
		return CUSTOMER_NOK;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (ui_getNationalCode(nationalCode) == false) {
		return CUSTOMER_NOK;
	}
	////----------------------------------------------------------------------------------------------------------------
	//screen_clear();
	//if (!cust_GetPin(false, transaction.amount)) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	////----------------------------------------------------------------------------------------------------------------
	//if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
	//	bConnect = net_connect();
	//	if (!bConnect) {
	//		int result = -1;
	//		result = cust_ChangeAutoConnectionType(true, 3);
	//		if (result == -1) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//	}
	//}
	////----------------------------------------------------------------------------------------------------------------
	//if (bPcPos) {
	//	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC
	//		||
	//		terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
	//
	//		bConnect = net_connect();
	//		if (!bConnect) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//	}
	//}
	////----------------------------------------------------------------------------------------------------------------


	//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&transaction);
	//}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	//transaction_saveInLastTransactionFile(&transaction);


	//terminalConfig.reserved[9] = 0x00;
	//terminalConfig_saveFile();






	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoKishLoverFirstMarketInquiry);
	//cust_GenerateAndSetRRNForTransaction(&tran_info);//tran_GenerateAndSetRRN(&Tran_Gas_Info);




	//if (bPcPos) {//v2.2.30-PF990622
	//	if (!strcmp(gsAuth_Data.Auth_TYPE, "10")) {//Tashim
	//			terminalConfig_setSpecialTpduStatus(true);
	//		strcpy(transaction.field46, gsAuth_Data.Auth_ADD_DATA_1);
	//	}
	//}



	strcpy(transaction.field48, phoneNumber);
	strcat(transaction.field48, "|");
	strcat(transaction.field48, nationalCode);

	switch (customer_kishLoverFirstMarket_inquiry(&transaction)) {
	case CUSTOMER_OK:
		//ui_ShowTransactionSuccessfull();
		BeepF(4, 200);
		screen_clear();
		showMessageBox(IDS_TRANSACTION_SUCCESSFULL, 0, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);//DIALOG_SHOW_ANY_KEY//DIALOG_SHOW_SLEEP//DIALOG_SHOW_NO_SLEEP
		return CUSTOMER_OK;
	case CUSTOMER_NOK:
	default:
		//ui_ShowTransactionUnSuccessfull();

		//displayBeepNotOk();
		//screen_clear();
		//showMessageBox(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION , 0 ,MB_ERROR , TOP, DIALOG_SHOW_SLEEP);
		return CUSTOMER_NOK;
	}

	//transaction_send(&transaction, bConnect);


	//if (bPcPos) {
	//	if (transaction.communicationError == 0) {
	//		merchant_SendPcPosResult(&transaction);
	//	}
	//}

	//bool customerResult = customer_checkTransactionResult(&transaction);


	//if (!transaction_isSuccessful(&transaction)) {
	//	if (terminal_checkIsThereAnyTransactionForSending()) {
	//		int i = 0;
	//		for (i = 0; i < 1; i++) {//v.j//for (i = 0; i < 2; i++) {//v.j
	//			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
	//			if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
	//				transaction_setOkLastTransaction();
	//				showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1, 0, MB_SUCCESSFULL, TOP, NULL);
	//			}
	//			else {
	//				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
	//				//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
	//				timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
	//				timer_start(&transactionReverseTimer);
	//			}
	//		}
	//	}
	//	ret = CUSTOMER_FAIL;
	//}
	//else if (terminalConfig.reserved[17] == 0x01) {
	//	if (atoi(transaction.balance) > 0) {
	//		if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_BONUS_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
	//			printform_PrintBonus(&transaction);
	//		}
	//	}
	//}


//	//-----------------------------------------------------------------------------------------------------------------------------
//	if (customerResult == true) {
//		return ret;
//	}
//	else {
//		goto cleanup;
//	}
//	//-----------------------------------------------------------------------------------------------------------------------------
//cleanup:
//	net_disconnect();
//	//printform_PrePrint_Failed(&transaction, 0);
//	if (printform_PrintReceiptHeader(&transaction) == true) {
//		printform_PrintTransactionFailed(&transaction);
//	}
//	return ret;

}
CustomerResult customer_kishLoverFirstMarket_purchase(bool bWID, bool bPcPos) {

	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = {0};
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	unsigned char CustomerRecieptStatus = 0;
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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!bPcPos) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
			ret = false;
			goto cleanup;
		}
	}
	else {
		switch (nMerchantIndex) {
		case 1:
			//v2.2.29-PF990615
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			//strcpy(transaction.szTerminalID, terminalConfig.terminal1Id);
			//strcpy(transaction.szMerchantID, terminalConfig.merchant1Id);
			break;
		case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
			strcpy(transaction.terminalId, terminalConfig_getSubTerminalId(nMerchantIndex - 1));
			strcpy(transaction.merchantId, terminalConfig_getSubMerchantId(nMerchantIndex - 1));
			break;
		default:
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (cust_CheckTransLimit(&transaction) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (bPcPos) {
		int amount_Len = 0;
		int len = 0;
		char szAmount[12 + 1] = { 0 };
		char trimAmount[12 + 1] = { 0 };
		int ret2;

		memset(szAmount, 0, sizeof(szAmount));

		strcpy(szAmount, "000000000000");
		strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);

		len = strlen(gsAuth_Data.Auth_AMOUNT);
		common_trimLeft(trimAmount, '0');

		//TODO: Added by Moslehi, (atoi(gsAuth_Data.Auth_AMOUNT) >= 500000000) is for amounts which
		//is larger than 500,000,000 rials from PCPOS
		if (strlen(trimAmount) <= 3 || (atoi(gsAuth_Data.Auth_AMOUNT) > 500000000)) {
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, NULL);
			keyboard_waitForPressingKey();
			ret = CUSTOMER_NOK;
			goto cleanup;
		}

		memset(transaction.amount, 0, sizeof(transaction.amount));
		memcpy(szAmount + (12 - len), gsAuth_Data.Auth_AMOUNT, len);
		memcpy(transaction.amount, szAmount, strlen(szAmount));

		memset(tmpAmt, 0, sizeof(tmpAmt));
		common_ThousandsGroup(trimAmount, tmpAmt);

		//v2.2.30-PF990624
		/*
		if((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		if(ret2 == true) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			if (ret2 == 1) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (ret2 == 1) {
					magneticCardReader_reset();
					ui_ShowSwipeMagnet();
					if (!magneticCardReader_read(customer_magneticCard_track2)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				}
			}
			else {
				if ((ret2 = ui_ConfirmAmount(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				strcpy(customer_magneticCard_track2, "0");
			}
		}
	}
	else {
		bool isMarket = false;
		if (bWID) {
			isMarket = false;
		}
		else {
			isMarket = true;
		}
		if ((bWID == true) && (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST)) {
			;
		}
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
		if (bPcPos) {
			memcpy(transaction.saleId, gsAuth_Data.Auth_ID, strlen(gsAuth_Data.Auth_ID));
			if (!ui_ConfirmID(IDS_MENU2_CUSTOMER_SALEWID, transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			//========================================================================================================
			if (!ui_GetSaleID(transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			//========================================================================================================
			if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST) {
				if (!ui_GetAmount(transaction.amount, false)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (terminalConfig.reserved[17] == 0x01) {
					if (!ui_GetAmountBonus(transaction.balance)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
					strcpy(amtBalance, transaction.balance);
				}
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	//if (terminalConfig.reserved[17] == 0x01) {
	//	common_AddAmounts(transaction.amount, transaction.balance, amt);
	//}
	//else {
	//	strcpy(amt, transaction.amount);
	//}
	//----------------------------------------------------------------------------------------------------------------
	screen_clear();
	if (!cust_GetPin(false, transaction.amount)) {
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
	if (bPcPos) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC
			||
			terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {

			bConnect = net_connect();
			if (!bConnect) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&transaction);
	}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&transaction);


	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();



	


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoKishLoverFirstMarketFinancial);
	if (!terminalConfig_printHasCondition(&transaction)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	//cust_GenerateAndSetRRNForTransaction(&tran_info);//tran_GenerateAndSetRRN(&Tran_Gas_Info);


	if (bPcPos) {//v2.2.30-PF990622
		if (!strcmp(gsAuth_Data.Auth_TYPE, "10")) {//Tashim
			terminalConfig_setSpecialTpduStatus(true);
			strcpy(transaction.field46, gsAuth_Data.Auth_ADD_DATA_1);
		}
	}

	



	transaction_send(&transaction, bConnect);


	if (bPcPos) {
		if (transaction.communicationError == 0) {
			merchant_SendPcPosResult(&transaction);
		}
	}

	bool customerResult = customer_checkTransactionResult(&transaction);
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}



	//if (!transaction_isSuccessful(&transaction)) {
	//	if (terminal_checkIsThereAnyTransactionForSending()) {
	//		int i = 0;
	//		for (i = 0; i < 1; i++) {//v.j//for (i = 0; i < 2; i++) {//v.j
	//			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
	//			if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
	//				transaction_setOkLastTransaction();
	//				showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1, 0, MB_SUCCESSFULL, TOP, NULL);
	//			}
	//			else {
	//				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
	//				//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
	//				timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
	//				timer_start(&transactionReverseTimer);
	//			}
	//		}
	//	}
	//	ret = CUSTOMER_FAIL;
	//}
	//else if (terminalConfig.reserved[17] == 0x01) {
	//	if (atoi(transaction.balance) > 0) {
	//		if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_BONUS_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
	//			printform_PrintBonus(&transaction);
	//		}
	//	}
	//}


	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult == true) {
		return ret;
	}
	else {
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	//printform_PrePrint_Failed(&transaction, 0);
	if (printform_PrintReceiptHeader(&transaction) == true) {
		printform_PrintTransactionFailed(&transaction);
	}
	return ret;
}
CustomerResult customer_kishLoverSecondMarket_inquiry(Transaction* thisTransaction) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 1", "", "");
#endif
	

	int bConnect = false;
	int Counter = 0;;
FirstLine:
	//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)danger
	bConnect = net_connect();

	if (!bConnect) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 2", "", "");
#endif
		m_ForceDisconnect = true;
		thisTransaction->communicationError = COMM_ERR_NOSERVER;
	}
	else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 3", "", "");
#endif
		//net_send(pti);
		if (!net_send(thisTransaction)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 4", "", "");
#endif
			if (thisTransaction->communicationError == COMM_ERR_SENDINGFAILED && Counter == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 5", "", "");
#endif
				bConnect = false;
				Counter++;
				m_ForceDisconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (thisTransaction->communicationError == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 6", "", "");
#endif				
				thisTransaction->communicationError = COMM_ERR_BADFORMAT;
			}
			m_ForceDisconnect = true;
			net_disconnect();
		}
	}
	if (transaction_isSuccessful(thisTransaction)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 7", "", "");
#endif
		thisTransaction->actionCode = -1;
		return CUSTOMER_OK;
	}
	else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 8", "", "");
#endif
		if (thisTransaction->communicationError) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 9", "", "");
#endif
			ui_ShowCommunicationError(thisTransaction->communicationError, false);
		}
		else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 10", "", "");
#endif
			if (thisTransaction->actionCode == 48) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 11", "", "");
#endif
				customer_checkTransactionResult(thisTransaction);
			}
			else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 12", "", "");
#endif
				ui_ShowTransactionError2(thisTransaction, false);
			}
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_kishLoverSecondMarket_inquiry() 13", "", "");
#endif
	return CUSTOMER_NOK;
}
char* customer_kishLoverSecondMarket_getRemainedCredit(char* outputCredit, Transaction* thisTransaction) {
	if (thisTransaction == NULL)
		return false;

	strcpy(outputCredit, string_subStringFromLastString(thisTransaction->field48, "|") + string_length("|"));
	return outputCredit;
}
int customer_kishLoverSecondMarket_confirmFromUser_1(Transaction* thisTransaction) {
	if (thisTransaction == NULL)
		return -1;
	char userCredit[12 + 1] = { 0 };
	customer_kishLoverSecondMarket_getRemainedCredit(userCredit, thisTransaction);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("userCredit: ", userCredit, "");
#endif
	if (strcmp(userCredit, "0") == 0) {
		return 1;
	}
	else
	{
		return ui_kishLoverSecondMarket_doYouWantToUseFromYourCredit(userCredit) ? (1) : (2);

	}
}
int customer_kishLoverSecondMarket_confirmFromUser(Transaction*  thisTransaction, char* amount) {
	if (thisTransaction == NULL)
		return -1;
	char userCredit[12 + 1] = { 0 };
	customer_kishLoverSecondMarket_getRemainedCredit(userCredit, thisTransaction);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("userCredit: ", userCredit, "");
#endif
	if (strcmp(userCredit, "0") == 0) {
			strcat(thisTransaction->field48, "|1");
			return CUSTOMER_OK;
	}
	else
	{
		int userResponse = ui_kishLoverSecondMarket_doYouWantToUseFromYourCredit(userCredit) ? (1) : (2);

		char stringOfUserResponse[2 + 1] = { 0 };
		sprintf(stringOfUserResponse, "%d", userResponse);
		strcat(thisTransaction->field48, "|");
		strcat(thisTransaction->field48, stringOfUserResponse);
	#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("after confimation by user, thisTransaction->field48: ", thisTransaction->field48, "");
	#endif

		switch (ui_ConfirmAmount(amount)) {
		case true:
			return CUSTOMER_OK;
		case false:
		default:
			return CUSTOMER_NOK;
		}

	}
}
CustomerResult customer_kishLoverSecondMarket_purchase(bool bWID, bool bPcPos) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_kishLoverSecondMarket_purchase() 1", "", "");
#endif
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction;
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();

	//----------------------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	//----------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!bPcPos) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
			ret = false;
			goto cleanup;
		}
	}
	else {
		switch (nMerchantIndex) {
		case 1:
			//v2.2.29-PF990615
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			//strcpy(transaction.szTerminalID, terminalConfig.terminal1Id);
			//strcpy(transaction.szMerchantID, terminalConfig.merchant1Id);
			break;
		case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
			strcpy(transaction.terminalId, terminalConfig_getSubTerminalId(nMerchantIndex - 1));
			strcpy(transaction.merchantId, terminalConfig_getSubMerchantId(nMerchantIndex - 1));
			break;

		default:
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (cust_CheckTransLimit(&transaction) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	
	//-----------------------------------------------------------------------------------------------------------------------------
	if (bPcPos) {
		int amount_Len = 0;
		int len = 0;
		char szAmount[12 + 1] = { 0 };
		char trimAmount[12 + 1] = { 0 };
		int ret2;

		memset(szAmount, 0, sizeof(szAmount));

		strcpy(szAmount, "000000000000");
		strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);

		len = strlen(gsAuth_Data.Auth_AMOUNT);
		common_trimLeft(trimAmount, '0');

		//TODO: Added by Moslehi, (atoi(gsAuth_Data.Auth_AMOUNT) >= 500000000) is for amounts which
		//is larger than 500,000,000 rials from PCPOS
		if (strlen(trimAmount) <= 3 || (atoi(gsAuth_Data.Auth_AMOUNT) > 500000000)) {
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, NULL);
			keyboard_waitForPressingKey();
			ret = CUSTOMER_NOK;
			goto cleanup;
		}

		memset(transaction.amount, 0, sizeof(transaction.amount));
		memcpy(szAmount + (12 - len), gsAuth_Data.Auth_AMOUNT, len);
		memcpy(transaction.amount, szAmount, strlen(szAmount));

		memset(tmpAmt, 0, sizeof(tmpAmt));
		common_ThousandsGroup(trimAmount, tmpAmt);

		//v2.2.30-PF990624
		/*
		if((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		if(ret2 == true) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			if (ret2 == 1) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (ret2 == true) {
					magneticCardReader_reset();
					ui_ShowSwipeMagnet();
					if (!magneticCardReader_read(customer_magneticCard_track2)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				}
			}
			else {
				if ((ret2 = ui_ConfirmAmount(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				strcpy(customer_magneticCard_track2, "0");
			}
		}
	}
	else {
		bool isMarket = false;
		if (bWID) {
			isMarket = false;
		}
		else {
			isMarket = true;
		}
		if ((bWID == true) && (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST)) {
			;
		}
		else {
			if (!ui_GetAmount(transaction.amount, false)) {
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
	////----------------------------------------------------------------------------------------------------------------
	//if (bWID) {
	//	if (bPcPos) {
	//		memcpy(transaction.saleId, gsAuth_Data.Auth_ID, strlen(gsAuth_Data.Auth_ID));
	//		if (!ui_ConfirmID(IDS_MENU2_CUSTOMER_SALEWID, transaction.saleId)) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//	}
	//	else {
	//		//========================================================================================================
	//		if (!ui_GetSaleID(transaction.saleId)) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//		//========================================================================================================
	//		if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST) {
	//			if (!ui_GetAmount(transaction.amount, false)) {
	//				ret = CUSTOMER_NOK;
	//				goto cleanup;
	//			}
	//			if (terminalConfig.reserved[17] == 0x01) {
	//				if (!ui_GetAmountBonus(transaction.balance)) {
	//					ret = CUSTOMER_NOK;
	//					goto cleanup;
	//				}
	//				strcpy(amtBalance, transaction.balance);
	//			}
	//		}
	//	}
	//}
	////----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		common_AddAmounts(transaction.amount, transaction.balance, amt);
	}
	else {
		strcpy(amt, transaction.amount);
	}
	////----------------------------------------------------------------------------------------------------------------
	screen_clear();
	if (!cust_GetPin(false, amt)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	////----------------------------------------------------------------------------------------------------------------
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
	////----------------------------------------------------------------------------------------------------------------
	//if (bPcPos) {
	//	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC
	//		||
	//		terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
	//
	//		bConnect = net_connect();
	//		if (!bConnect) {
	//			ret = CUSTOMER_NOK;
	//			goto cleanup;
	//		}
	//	}
	//}
	////----------------------------------------------------------------------------------------------------------------
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoKishLoverSecondMarketInquiery);
	if ((ret = customer_kishLoverSecondMarket_inquiry(&transaction)) == CUSTOMER_OK) {

//		char stringOfUserResponse[2 + 1] = {0};
//		sprintf(stringOfUserResponse, "%d", customer_kishLoverSecondMarket_confirmFromUser(&transaction));
//		strcat(transaction.field48, "|");
//		strcat(transaction.field48, stringOfUserResponse);
//#ifdef DEBUG_LEVEL_ON_CUSTOMER
//		communicationPort_usb_string_send("after confimation by user, transaction.field48: ", transaction.field48, "");
//#endif
		//switch (ui_ConfirmAmount(amt)) {
		//case true:
		//	break;
		//case false:
		//	return CUSTOMER_NOK;
		//}
		if (customer_kishLoverSecondMarket_confirmFromUser(&transaction, amt) == CUSTOMER_NOK) {
			return CUSTOMER_NOK;
		}

		if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
		//	printform_PrePrint(&transaction);
		}

		transaction.cIsoMsgType = isoKishLoverSecondMarketFinancial;
		transaction_setAmount(&transaction, amt);
		if (!terminalConfig_printHasCondition(&transaction)) {
			terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
		}

		//transaction.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
		//terminalConfig_saveFile();

		//----------------------------------------------------------------------------------------------------------------
		//screen_clear();
		//if (!cust_GetPin(false, amt)) {
		//	ret = CUSTOMER_NOK;
		//	goto cleanup;
		//}

		//-----------------------------------------------------------------------------------------------------------------------------
		transaction_saveInLastTransactionFile(&transaction);
		terminalConfig_saveFile();
		//-----------------------------------------------------------------------------------------------------------------------------
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		transaction_send(&transaction, bConnect);
		//-----------------------------------------------------------------------------------------------------------------------------
		if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
			terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
		}

		if (customer_checkTransactionResult(&transaction) == true) {
			ret = CUSTOMER_OK;
			return ret;
		}
		else {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	else {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	//printform_PrePrint_Failed(&transaction, 0);
	if (printform_PrintReceiptHeader(&transaction) == true) {
		printform_PrintTransactionFailed(&transaction);
	}
	return ret;
}
CustomerResult customer_subsidy_purchase(bool bWID, bool bPcPos) {
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction;
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	//----------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!bPcPos) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
			ret = false;
			goto cleanup;
		}
	}
	else {
		switch (nMerchantIndex) {
		case 1:
			//v2.2.29-PF990615
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			//strcpy(transaction.szTerminalID, terminalConfig.terminal1Id);
			//strcpy(transaction.szMerchantID, terminalConfig.merchant1Id);
			break;
		case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
			strcpy(transaction.terminalId, terminalConfig_getSubTerminalId(nMerchantIndex - 1));
			strcpy(transaction.merchantId, terminalConfig_getSubMerchantId(nMerchantIndex - 1));
			break;

		default:
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (cust_CheckTransLimit(&transaction) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!ui_GetAmount(transaction.amount, false)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		common_AddAmounts(transaction.amount, transaction.balance, amt);
	}
	else {
		strcpy(amt, transaction.amount);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	if (!cust_GetPin(false, amt)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
		||
		terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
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
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&transaction);
	}
	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&transaction);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoSubsidy);
	//cust_GenerateAndSetRRNForTransaction(&tran_info);//tran_GenerateAndSetRRN(&Tran_Gas_Info);
	
	transaction_send(&transaction, bConnect);
	customer_checkTransactionResult(&transaction);

#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	switch (project_subsidy_getStatus()) {
	case PROJECT_IS_ACTIVE:
	{
		TagCurrencyTypeAmount outputSubsidyDataArray[20] = { 0 };
		int outputSubsidyDataArrayLength = 0;
		tagCurrencyTypeAmount_parseHexStringToTagCurrencyTypeAmountArray(outputSubsidyDataArray, &outputSubsidyDataArrayLength, transaction.field63, "KH26");
		int i;
		for (i = 0; i < outputSubsidyDataArrayLength; i++) {
			char output[100 + 1] = { 0 };
			tagCurrencyTypeAmount_getTag(&outputSubsidyDataArray[i], output);
			communicationPort_usb_string_send("tag: ", output, "");
			tagCurrencyTypeAmount_getType(&outputSubsidyDataArray[i], output);
			communicationPort_usb_string_send("currency: ", output, "");
			tagCurrencyTypeAmount_getCurrency(&outputSubsidyDataArray[i], output);
			communicationPort_usb_string_send("type: ", output, "");
			tagCurrencyTypeAmount_getAmount(&outputSubsidyDataArray[i], output);
			communicationPort_usb_string_send("amount: ", output, "");
		}
	}
	break;
	}
#endif

	if (!transaction_isSuccessful(&transaction)) {
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i = 0;
			for (i = 0; i < 2; i++) {//v.j
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1, 0, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_FAIL;
	}
	else if (terminalConfig.reserved[17] == 0x01) {
		if (atoi(transaction.balance) > 0) {
			if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_BONUS_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
				printform_PrintBonus(&transaction);
			}
		}
	}



cleanup:
	net_disconnect();
	printform_PrePrint_Failed(&transaction, 0);
	return ret;
}
CustomerResult customer_termeCard_purchase(bool bWID, bool bPcPos) {
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction;
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();

	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!bPcPos) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
			ret = false;
			goto cleanup;
		}
	}
	else {
		switch (nMerchantIndex) {
		case 1:
			//v2.2.29-PF990615
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			//strcpy(transaction.szTerminalID, terminalConfig.terminal1Id);
			//strcpy(transaction.szMerchantID, terminalConfig.merchant1Id);
			break;
		case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
			strcpy(transaction.terminalId, terminalConfig_getSubTerminalId(nMerchantIndex - 1));
			strcpy(transaction.merchantId, terminalConfig_getSubMerchantId(nMerchantIndex - 1));
			break;

		default:
			if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------

	if (cust_CheckTransLimit(&transaction) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (bPcPos) {
		int amount_Len = 0;
		int len = 0;
		char szAmount[12 + 1] = { 0 };
		char trimAmount[12 + 1] = { 0 };
		int ret2;

		memset(szAmount, 0, sizeof(szAmount));

		strcpy(szAmount, "000000000000");
		strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);

		len = strlen(gsAuth_Data.Auth_AMOUNT);
		common_trimLeft(trimAmount, '0');

		//TODO: Added by Moslehi, (atoi(gsAuth_Data.Auth_AMOUNT) >= 500000000) is for amounts which
		//is larger than 500,000,000 rials from PCPOS
		if (strlen(trimAmount) <= 3 || (atoi(gsAuth_Data.Auth_AMOUNT) > 500000000)) {
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, NULL);
			keyboard_waitForPressingKey();
			ret = CUSTOMER_NOK;
			goto cleanup;
		}

		memset(transaction.amount, 0, sizeof(transaction.amount));
		memcpy(szAmount + (12 - len), gsAuth_Data.Auth_AMOUNT, len);
		memcpy(transaction.amount, szAmount, strlen(szAmount));

		memset(tmpAmt, 0, sizeof(tmpAmt));
		common_ThousandsGroup(trimAmount, tmpAmt);

		//v2.2.30-PF990624
		/*
		if((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		if(ret2 == true) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			if (ret2 == 1) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (ret2 == 1) {
					magneticCardReader_reset();
					ui_ShowSwipeMagnet();
					if (!magneticCardReader_read(customer_magneticCard_track2)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				}
			}
			else {
				if ((ret2 = ui_ConfirmAmount(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				strcpy(customer_magneticCard_track2, "0");
			}
		}
	}
	else {
		bool isMarket = false;
		if (bWID) {
			isMarket = false;
		}
		else {
			isMarket = true;
		}
		if (!ui_GetAmount(transaction.amount, isMarket)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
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
		if (bPcPos) {
			memcpy(transaction.saleId, gsAuth_Data.Auth_ID, strlen(gsAuth_Data.Auth_ID));
			if (!ui_ConfirmID(IDS_MENU2_CUSTOMER_SALEWID, transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			if (!ui_GetSaleID(transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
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
	if (bPcPos) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
			bConnect = net_connect();
			if (!bConnect) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&transaction);
	}
	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&transaction);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoTermeCardFinancial);
	if (!terminalConfig_printHasCondition(&transaction)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	//cust_GenerateAndSetRRNForTransaction(&tran_info);//tran_GenerateAndSetRRN(&Tran_Gas_Info);


	if (bPcPos) {//v2.2.30-PF990622
		if (!strcmp(gsAuth_Data.Auth_TYPE, "10")) {//Tashim
			terminalConfig_setSpecialTpduStatus(true);
			strcpy(transaction.field46, gsAuth_Data.Auth_ADD_DATA_1);
		}
	}

	if (terminalConfig.reserved[17] == true) {
		strcpy(transaction.balance, amtBalance);
	}

	transaction_send(&transaction, bConnect);

	if (bPcPos) {
		if (transaction.communicationError == 0) {
			merchant_SendPcPosResult(&transaction);
		}
	}

	customer_checkTransactionResult(&transaction);
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}


cleanup:
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	printform_PrePrint_Failed(&transaction, 0);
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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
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

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoTermeCardInquiry);
	//cust_GenerateAndSetRRNForTransaction(&transaction);

	transaction_send(&transaction, bConnect);
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction.amount: %s", transaction.amount);
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction.balance: %s", transaction.balance);


	customer_checkTransactionResult(&transaction);




	return customerResult;
cleanup:
	return customerResult;
}
CustomerResult customer_fuel_purchase(bool bWID, bool bPcPos) {
	CustomerResult ret = CUSTOMER_OK;
	Transaction tran_info;
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false)
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!bPcPos) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
			ret = false;
			goto cleanup;
		}
	}
	else {
		switch (nMerchantIndex) {
		case 1:
			//v2.2.29-PF990615
			if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			//strcpy(tran_info.szTerminalID, terminalConfig.terminal1Id);
			//strcpy(tran_info.szMerchantID, terminalConfig.merchant1Id);
			break;
		case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
			strcpy(tran_info.terminalId, terminalConfig_getSubTerminalId(nMerchantIndex - 1));
			strcpy(tran_info.merchantId, terminalConfig_getSubMerchantId(nMerchantIndex - 1));
			break;

		default:
			if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (cust_CheckTransLimit(&tran_info) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (bPcPos) {
		int amount_Len = 0;
		int len = 0;
		char szAmount[12 + 1] = { 0 };
		char trimAmount[12 + 1] = { 0 };
		int ret2;

		memset(szAmount, 0, sizeof(szAmount));

		strcpy(szAmount, "000000000000");
		strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);

		len = strlen(gsAuth_Data.Auth_AMOUNT);
		common_trimLeft(trimAmount, '0');

		//TODO: Added by Moslehi, (atoi(gsAuth_Data.Auth_AMOUNT) >= 500000000) is for amounts which
		//is larger than 500,000,000 rials from PCPOS
		if (strlen(trimAmount) <= 3 || (atoi(gsAuth_Data.Auth_AMOUNT) > 500000000)) {
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, NULL);
			keyboard_waitForPressingKey();
			ret = CUSTOMER_NOK;
			goto cleanup;
		}

		memset(tran_info.amount, 0, sizeof(tran_info.amount));
		memcpy(szAmount + (12 - len), gsAuth_Data.Auth_AMOUNT, len);
		memcpy(tran_info.amount, szAmount, strlen(szAmount));

		memset(tmpAmt, 0, sizeof(tmpAmt));
		common_ThousandsGroup(trimAmount, tmpAmt);

		//v2.2.30-PF990624
		/*
		if((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		if(ret2 == true) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			if (ret2 == 1) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (ret2 == 1) {
					magneticCardReader_reset();
					ui_ShowSwipeMagnet();
					if (!magneticCardReader_read(customer_magneticCard_track2)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				}
			}
			else {
				if ((ret2 = ui_ConfirmAmount(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				strcpy(customer_magneticCard_track2, "0");
			}
		}
	}
	else {
		bool isMarket = false;
		if (bWID) {
			isMarket = false;
		}
		else {
			isMarket = true;
		}
		if (!ui_GetAmount(tran_info.amount, isMarket)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		if (!ui_GetAmountBonus(tran_info.balance)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		strcpy(amtBalance, tran_info.balance);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (bWID) {
		if (bPcPos) {
			memcpy(tran_info.saleId, gsAuth_Data.Auth_ID, strlen(gsAuth_Data.Auth_ID));
			if (!ui_ConfirmID(IDS_MENU2_CUSTOMER_SALEWID, tran_info.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			if (!ui_GetSaleID(tran_info.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		common_AddAmounts(tran_info.amount, tran_info.balance, amt);
	}
	else {
		strcpy(amt, tran_info.amount);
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
	if (bPcPos) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
			bConnect = net_connect();
			if (!bConnect) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&tran_info);
	}
	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);




	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&tran_info, isoFuelFinancial);
	if (!terminalConfig_printHasCondition(&tran_info)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}

	//cust_GenerateAndSetRRNForTransaction(&tran_info);//tran_GenerateAndSetRRN(&Tran_Gas_Info);

	memset(tran_info.field48, 0, sizeof(tran_info.field48));
	strcpy(tran_info.field48, projectOfFuel.nozzleNumber);

	if (bPcPos) {//v2.2.30-PF990622
		if (!strcmp(gsAuth_Data.Auth_TYPE, "10")) {//Tashim
			terminalConfig_setSpecialTpduStatus(true);
			strcpy(tran_info.field46, gsAuth_Data.Auth_ADD_DATA_1);
		}
	}


	if (terminalConfig.reserved[17] == true) {
		strcpy(tran_info.balance, amtBalance);
	}

	transaction_send(&tran_info, bConnect);
	customer_checkTransactionResult(&tran_info);
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

cleanup:
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	printform_PrePrint_Failed(&tran_info, 0);
	return ret;
}
CustomerResult customer_fuel_tryPurchaseAgain(bool bWID, bool bPcPos) {
	CustomerResult ret = CUSTOMER_OK;
	char inputUserAmount[12 + 1] = { 0 };
	char inputUserReference[12 + 1] = { 0 };

	Transaction tran_info;
	char tempAmount[18 + 1] = { 0 };
	int bConnect = false;
	//=========================================================================
	Transaction selectedFuelTransaction;
	//===============================================================================================
	memset(&tran_info, 0, sizeof(tran_info));
	memset(&selectedFuelTransaction, 0, sizeof(selectedFuelTransaction));
	//================================================================================================
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		}
		break;
	}
	//================================================================================================
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	//====================================================================================
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//=========================================================================
	//merchant_getLastFuelTransaction(&lastIsacoTransaction);
	//=========================================================================
	bool result = terminal_showAllFuelTransactionsAndGetOne(&selectedFuelTransaction);


	switch (result) {
	case false:
		if (selectedFuelTransaction.cIsoMsgType == 0) {
			;//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);;
		}
		else {
			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_CANCEL_OPERATION, IDS_BY_USER);
		}
		goto cleanup;
	case true:
		if (selectedFuelTransaction.cIsoMsgType == 0) {

			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
			goto cleanup;
		}
		else {
			if (selectedFuelTransaction.cIsoMsgType == isoFuelFinancial) {
				//if (merchant_ShowLastTransactionSummaryAndGetConfirm(&selectedFuelTransaction)) {
					memset(&tran_info, NULL, sizeof(tran_info));
					memcpy(&tran_info, &selectedFuelTransaction, sizeof(selectedFuelTransaction));
				//}
				//else {
				//	goto cleanup;
				//}
			}
			else {

				uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
				goto cleanup;
			}
		}
		break;
	}





	//terminal_displayAllFuelTransactions();
	//=====================================================================================================================
	if (bPcPos == true) {
		//if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
		//	magneticCardReader_reset();
		//	ui_ShowSwipeMagnet();
		//	if (!magneticCardReader_read(customer_magneticCard_track2)) {
		//		ret = CUSTOMER_NOK;
		//		goto cleanup;
		//	}
		//}
		//else {
		//	if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
		//		magneticCardReader_reset();
		//		ui_ShowSwipeMagnet();
		//		if (!magneticCardReader_read(customer_magneticCard_track2)) {
		//			ret = CUSTOMER_NOK;
		//			goto cleanup;
		//		}
		//	}
		//	else {
		//		strcpy(customer_magneticCard_track2, "0");
		//	}
		//}
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		//customer_initializeTransaction(&tran_info, isoIsacoVerify);
		////cust_GenerateAndSetRRNForTransaction(&tran_info);

		//if (ui_getReferenceNumberForIsaco(tran_info.referenceNumber) == false) {
		//	ret = CUSTOMER_NOK;
		//	goto cleanup;
		//}
		//if (!ui_GetAmount(tran_info.amount, false)) {
		//	ret = CUSTOMER_NOK;
		//	goto cleanup;
		//}
		//
		//
		//
		////if ((ret = cust_isacoInquiry(&tran_info)) == CUSTOMER_OK) {
		////	char* p = tran_info.amount;
		////	int gifNo = 0;
		////	while (*p == '\0') {
		////		p++;
		////	}
		////	strcpy(inputUserAmount, *p ? p : "0");
		////
		////
		////
		////
		////	{
		////		char temporary[50 + 1];
		////		memset(temporary, 0, sizeof(temporary));
		////		{
		////			char input[50 + 1];
		////			char* output[50 + 1];
		////			memset(&input[0], 0, 50 + 1);
		////			memset(&output[0], 0, 50 + 1);
		////			strcpy(input, tran_info.field48);
		////			utility_parseStringByCharacter(input, "|", output);
		////			strcpy(tran_info.isaco.factorNumber, output[0]);
		////			strcat(tran_info.isaco.serviceCode, output[1]);
		////		}
		////	}
		////
		////
		////	strcpy(inputUserReference, tran_info.isaco.factorNumber);
		////	strcpy(inputUserAmount, tran_info.amount);
		////
		////
		////
		////	if (ui_showIsacoInquiryDetails(inputUserReference, inputUserAmount)) {
		////		if (!cust_GetPin(false, tran_info.amount)) {
		////			ret = CUSTOMER_NOK;
		////			goto cleanup;
		////		}
		////
		////		if (terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI) {
		////			bConnect = net_connect();
		////			if (!bConnect) {
		////				int result = -1;
		////				result = cust_ChangeAutoConnectionType(true, 3);
		////				if (result == -1) {
		////					ret = CUSTOMER_NOK;
		////					goto cleanup;
		////				}
		////			}
		////		}
		////
		////		printform_PrePrint(&tran_info);
		////		//v2.2.30-PF990625
		////		strcpy(tran_info.track2, customer_magneticCard_track2);
		////		strcpy(tran_info.encryptedPin1, customer_magneticCard_plainedTextPin1);
		////
		////
		////		tran_info.cIsoMsgType = isoIsacoFinancial;
		////		tran_info.traceNumber = ++terminalConfig.currentTraceNumber;
		////
		////
		////
		////		{
		////			char temporary[50 + 1];
		////			memset(temporary, 0, sizeof(temporary));
		////			{
		////				char input[50 + 1];
		////				char* output[50 + 1];
		////				memset(&input[0], 0, 50 + 1);
		////				memset(&output[0], 0, 50 + 1);
		////				strcpy(input, tran_info.field48);
		////				utility_parseStringByCharacter(input, "|", output);
		////				strcpy(tran_info.isaco.factorNumber, output[0]);
		////				strcat(tran_info.isaco.serviceCode, output[1]);
		////			}
		////		}
		////
		////
		////
		////
		////		// to save AuditNumber
		////		terminalConfig_saveFile();
		////
		////		transaction_send(&tran_info, bConnect);
		////		customer_checkTransactionResult(&tran_info);
		////
		////		screen_clear();
		////		gifNo = showMessageBox(IDS_NULL, IDS_CONNECTING_2PC, MB_PCPOS, BOTTOM, NULL);
		////		DelayMs(1000);
		////
		////		switch (deviceModel) {
		////		case DEVICE_MODEL_D210_COLOR:
		////		case DEVICE_MODEL_S910_COLOR:
		////		case DEVICE_MODEL_S80_COLOR:
		////		case DEVICE_MODEL_S90_COLOR:
		////		case DEVICE_MODEL_S58_COLOR:
		////			screen_color_gif_stop(gifNo);
		////			break;
		////		case DEVICE_MODEL_S80_MONO:
		////		case DEVICE_MODEL_S90_MONO:
		////		case DEVICE_MODEL_S910_MONO:
		////		case DEVICE_MODEL_S58_MONO:
		////			break;
		////		}
		////		if (ecr_Generate_Buffer_Send_Data(&tran_info) != SUCCESSFULL) {
		////			showMessageBox(IDS_UNSUCCESSFULL_2PC, 0, MB_ERROR, TOP, NULL);
		////		}
		////	}
		////}

	}
	else {
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		//customer_initializeTransaction(&tran_info, isoIsacoVerify);
		////cust_GenerateAndSetRRNForTransaction(&tran_info);
		//
		//memset(tran_info.isaco.factorNumber, NULL, sizeof(tran_info.isaco.factorNumber));
		//memset(tran_info.isaco.serviceCode, NULL, sizeof(tran_info.isaco.serviceCode));
		//
		//if (ui_getReferenceNumberForIsaco(tran_info.referenceNumber) == false) {
		//	ret = CUSTOMER_NOK;
		//	goto cleanup;
		//}
		//if (!ui_GetAmount(tran_info.amount, false)) {
		//	ret = CUSTOMER_NOK;
		//	goto cleanup;
		//}
		{
			////char* p = tran_info.amount;
			////while (*p == '\0') {
			////	p++;
			////}
			////strcpy(inputUserAmount, *p ? p : "0");
			////
			////{
			////	char temporary[50 + 1];
			////	memset(temporary, 0, sizeof(temporary));
			////	{
			////		char input[50 + 1];
			////		char* output[50 + 1];
			////		memset(&input[0], 0, 50 + 1);
			////		memset(&output[0], 0, 50 + 1);
			////		strcpy(input, tran_info.field48);
			////		utility_parseStringByCharacter(input, "|", output);
			////		strcpy(tran_info.isaco.factorNumber, output[0]);
			////		strcat(tran_info.isaco.serviceCode, output[1]);
			////	}
			////}
			////
			////
			////
			////strcpy(inputUserReference, tran_info.referenceNumber);
			////strcpy(inputUserAmount, tran_info.amount);
			////
			////if (ui_showIsacoInquiryDetails(inputUserReference, inputUserAmount)) {
			//if (!cust_GetPin(false, tran_info.amount)) {
			//	ret = CUSTOMER_NOK;
			//	goto cleanup;
			//}

			//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)
			bConnect = net_connect();
			if (!bConnect) {
				m_ForceDisconnect = true;
			}

			//printform_PrePrint(&tran_info);

			if (tran_info.cIsoMsgType == isoFuelFinancial) {
				tran_info.cIsoMsgType = isoFuelVerify;
			}

			transaction_send(&tran_info, bConnect);
			customer_checkTransactionResult(&tran_info);




			//}
		}
		//=====================================================================
	}
	//=============================================================================================================================
cleanup:
	net_disconnect();
	printform_PrePrint_Failed(&tran_info, 0);
	return ret;
	//=========================================================================
}
CustomerResult customer_noorInstitue_purchase(bool bWID, bool bPcPos) {//Tashim
	CustomerResult ret = CUSTOMER_OK;
	 Transaction tran_info;
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();

	//-----------------------------------------------------------------------------------------------------------------------------
	bool noorCardStatus = false;
	//--------------------------------------------------------------------------------------------------------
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
		break;
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		}
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!bPcPos) {
		if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
			ret = false;
			goto cleanup;
		}
	}
	else {
		switch (nMerchantIndex) {
		case 1:
			//v2.2.29-PF990615
			if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			//strcpy(transaction.szTerminalID, terminalConfig.terminal1Id);
			//strcpy(transaction.szMerchantID, terminalConfig.merchant1Id);
			break;
		case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
			strcpy(tran_info.terminalId, terminalConfig_getSubTerminalId(nMerchantIndex - 1));
			strcpy(tran_info.merchantId, terminalConfig_getSubMerchantId(nMerchantIndex - 1));
			break;

		default:
			if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
				ret = false;
				goto cleanup;
			}
			break;
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-------------------------------------------------------------------------
	if (bPcPos) {
		int amount_Len = 0;
		int len = 0;
		char szAmount[12 + 1] = { 0 };
		char trimAmount[12 + 1] = { 0 };
		int ret2;

		memset(szAmount, 0, sizeof(szAmount));

		strcpy(szAmount, "000000000000");
		strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);

		len = strlen(gsAuth_Data.Auth_AMOUNT);
		common_trimLeft(trimAmount, '0');

		//TODO: Added by Moslehi, (atoi(gsAuth_Data.Auth_AMOUNT) >= 500000000) is for amounts which
		//is larger than 500,000,000 rials from PCPOS
		if (strlen(trimAmount) <= 3 || (atoi(gsAuth_Data.Auth_AMOUNT) > 500000000)) {
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, NULL);
			keyboard_waitForPressingKey();
			ret = CUSTOMER_NOK;
			goto cleanup;
		}

		memset(tran_info.amount, 0, sizeof(tran_info.amount));
		memcpy(szAmount + (12 - len), gsAuth_Data.Auth_AMOUNT, len);
		memcpy(tran_info.amount, szAmount, strlen(szAmount));

		memset(tmpAmt, 0, sizeof(tmpAmt));
		common_ThousandsGroup(trimAmount, tmpAmt);

		//v2.2.30-PF990624
		/*
		if((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		if(ret2 == true) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			if (ret2 == 1) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (ret2 == 1) {
					magneticCardReader_reset();
					ui_ShowSwipeMagnet();
					if (!magneticCardReader_read(customer_magneticCard_track2)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				}
			}
			else {
				if ((ret2 = ui_ConfirmAmount(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				strcpy(customer_magneticCard_track2, "0");
			}
		}
	}
	else {
		bool isMarket = false;
		if (bWID) {
			isMarket = false;
		}
		else {
			isMarket = true;
		}
		if (!ui_GetAmount(tran_info.amount, isMarket)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}




	if (strlen(customer_magneticCard_track2) == 0) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}


	

	//-------------------------------------------------------------------------
	//If cust_Track2Data is for Noor institute, transaction must be like
	//Tashim, else transaction must be like purchase normal
	noorCardStatus = cust_isThisCardTrack2ForNoorInstitute(customer_magneticCard_track2);
	switch (noorCardStatus) {
	case true:
	{

		_nOriginalAmount = atoi(tran_info.amount);
		if (terminalConfig.sharings[_discountIndex - 1].uOverallDiscount > 0) {
			sprintf(tran_info.amount, "%012d", (int)(((double)(10000 - terminalConfig.sharings[_discountIndex - 1].uOverallDiscount) / 10000) * _nOriginalAmount));
		}
		//----------------------------------------------------------------------------------------------------------------
		if (terminalConfig.sharings[_discountIndex - 1].ubWSaleID) {
			if (!ui_GetSaleID(tran_info.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		//----------------------------------------------------------------------------------------------------
	}
	break;

	case false:
	{

	}
	break;
	
	}
	//===========================================================================













	if (terminalConfig.reserved[17] == 0x01) {
		if (!ui_GetAmountBonus(tran_info.balance)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		strcpy(amtBalance, tran_info.balance);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (bWID) {
		if (bPcPos) {
			memcpy(tran_info.saleId, gsAuth_Data.Auth_ID, strlen(gsAuth_Data.Auth_ID));
			if (!ui_ConfirmID(IDS_MENU2_CUSTOMER_SALEWID, tran_info.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			if (!ui_GetSaleID(tran_info.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		common_AddAmounts(tran_info.amount, tran_info.balance, amt);
	}
	else {
		strcpy(amt, tran_info.amount);
	}
	//----------------------------------------------------------------------------------------------------------------
	screen_clear();
	if (!cust_GetPin(false, tran_info.amount)) {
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
	if (bPcPos) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
			bConnect = net_connect();
			if (!bConnect) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&tran_info);
	}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&tran_info);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);	
	tran_info.testStatus = false;
	customer_initializeTransaction(&tran_info, bWID ? isoSalewID : isoSale);
	//cust_GenerateAndSetRRNForTransaction(&tran_info);//tran_GenerateAndSetRRN(&Tran_Gas_Info);

	if (!terminalConfig_printHasCondition(&tran_info)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}

	
	switch (noorCardStatus) {
	case true:
	{
		terminalConfig_setSpecialTpduStatus(true);
	}
	break;

	case false:
	{

		//This is must be deleted and commnetted, because sale and balance must be pass by kadamat tpdu
		terminalConfig_setSpecialTpduStatus(true);

	}
	break;

	}
	//----------------------------------------------------------------------------------------------------------------

	if (bPcPos) {//v2.2.30-PF990622
		if (!strcmp(gsAuth_Data.Auth_TYPE, "10")) {//Tashim
			terminalConfig_setSpecialTpduStatus(true);
			strcpy(tran_info.field46, gsAuth_Data.Auth_ADD_DATA_1);
		}
	}
	if (terminalConfig.reserved[17] == true) {
		strcpy(tran_info.balance, amtBalance);
	}
	transaction_send(&tran_info, bConnect);

	if (bPcPos) {
		if (tran_info.communicationError == 0) {
			merchant_SendPcPosResult(&tran_info);
		}
	}

	customer_checkTransactionResult(&tran_info);

	//if (!transaction_isSuccessful(&tran_info)) {
	//	if (terminal_checkIsThereAnyTransactionForSending()) {
	//		int i = 0;
	//		for (i = 0; i < 2; i++) {//v.j
	//			uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
	//			if (transaction_correctionOfFinancial_send(&tran_info, false, true)) {
	//				transaction_setOkLastTransaction();
	//				showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1, 0, MB_SUCCESSFULL, TOP, NULL);
	//			}
	//			else {
	//				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
	//				//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
	//				transactionReverseTimer.m_timeout = 3 MINUTES;
	//				timer_start(&transactionReverseTimer);
	//			}
	//		}
	//	}
	//	ret = CUSTOMER_FAIL;
	//}
	//else if (terminalConfig.reserved[17] == 0x01) {
	//	if (atoi(tran_info.balance) > 0) {
	//		if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_BONUS_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
	//			printform_PrintBonus(&tran_info);
	//		}
	//	}
	//}


	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

cleanup:
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	printform_PrePrint_Failed(&tran_info, 0);
	return ret;
}

CustomerResult customer_jahadKala_purchase(bool bWID, bool bPcPos) {//Tashim and multimerchant

#ifdef DEBUG_LEVEL_ON_CUSTOMER	
	communicationPort_usb_string_send("customer_jahadKala_purchase() 1", "", "");
	communicationPort_usb_int_sendAsDecimal("customer_jahadKala_purchase() 2, bWID: ", bWID, "");
	communicationPort_usb_int_sendAsDecimal("customer_jahadKala_purchase() 3, bPcPos: ", bPcPos, "");
	communicationPort_usb_string_send("customer_jahadKala_purchase() 4, track2: ", customer_magneticCard_track2, "");
	communicationPort_usb_string_send("customer_jahadKala_purchase() 5, terminalId: ", project_jahadKala_getTerminalId(customer_magneticCard_track2), "");
	communicationPort_usb_string_send("customer_jahadKala_purchase() 6, merchantId: ", project_jahadKala_getMerchantId(customer_magneticCard_track2), "");
#endif

	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();



	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = {0};
	char amt[12 + 1] = { 0 };
	char amtBalance[12 + 1] = { 0 };
	int bConnect = false;
	char tmpAmt[32] = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	bool jahadKalaCardStatus = false;
	//--------------------------------------------------------------------------------------------------------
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
		break;
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		}
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
			
	strcpy(transaction.terminalId, project_jahadKala_getTerminalId(customer_magneticCard_track2));
	strcpy(transaction.merchantId, project_jahadKala_getMerchantId(customer_magneticCard_track2));
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_jahadKala_purchase() 7, transaction.terminalId: ", transaction.terminalId, "");
	communicationPort_usb_string_send("customer_jahadKala_purchase() 8, transaction.merchantId: ", transaction.merchantId, "");
#endif
	//----------------------------------------------------------------------------------------------------

	//-----------------------------------------------------------------------------------------------------------------------------
	//if (!bPcPos) {
	//	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
	//		ret = false;
	//		goto cleanup;
	//	}
	//}
	//else {
	//	switch (nMerchantIndex) {
	//	case 1:
	//		//v2.2.29-PF990615
	//		if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
	//			ret = false;
	//			goto cleanup;
	//		}
	//		//strcpy(tran_info.szTerminalID, terminalConfig.terminal1Id);
	//		//strcpy(tran_info.szMerchantID, terminalConfig.merchant1Id);
	//		break;
	//	case 2:
	//		strcpy(tran_info.terminalId, terminalConfig.terminalBusinessId.subTerminalId[BUSINESS_ID_INDEX_OF_SUB_0]);
	//		strcpy(tran_info.merchantId, terminalConfig.merchantBusinessId.subMerchantId[BUSINESS_ID_INDEX_OF_SUB_0]);
	//		break;
	//	case 3:
	//		strcpy(tran_info.terminalId, terminalConfig.terminalBusinessId.subTerminalId[BUSINESS_ID_INDEX_OF_SUB_1]);
	//		strcpy(tran_info.merchantId, terminalConfig.merchantBusinessId.subMerchantId[BUSINESS_ID_INDEX_OF_SUB_1]);
	//		break;
	//	case 4:
	//		strcpy(tran_info.terminalId, terminalConfig.terminalBusinessId.subTerminalId[BUSINESS_ID_INDEX_OF_SUB_2]);
	//		strcpy(tran_info.merchantId, terminalConfig.merchantBusinessId.subMerchantId[BUSINESS_ID_INDEX_OF_SUB_2]);
	//		break;
	//	default:
	//		if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
	//			ret = false;
	//			goto cleanup;
	//		}
	//		break;
	//	}
	//}
	//----------------------------------------------------------------------------------------------------------------
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//-------------------------------------------------------------------------
	if (bPcPos) {
		int amount_Len = 0;
		int len = 0;
		char szAmount[12 + 1] = { 0 };
		char trimAmount[12 + 1] = { 0 };
		int ret2;

		memset(szAmount, 0, sizeof(szAmount));

		strcpy(szAmount, "000000000000");
		strcpy(trimAmount, gsAuth_Data.Auth_AMOUNT);

		len = strlen(gsAuth_Data.Auth_AMOUNT);
		common_trimLeft(trimAmount, '0');

		//TODO: Added by Moslehi, (atoi(gsAuth_Data.Auth_AMOUNT) >= 500000000) is for amounts which
		//is larger than 500,000,000 rials from PCPOS
		if (strlen(trimAmount) <= 3 || (atoi(gsAuth_Data.Auth_AMOUNT) > 500000000)) {
			showMessageBox(IDS_AMOUNT_INVALID, 0, MB_WARRNING, TOP, NULL);
			keyboard_waitForPressingKey();
			ret = CUSTOMER_NOK;
			goto cleanup;
		}

		memset(transaction.amount, 0, sizeof(transaction.amount));
		memcpy(szAmount + (12 - len), gsAuth_Data.Auth_AMOUNT, len);
		memcpy(transaction.amount, szAmount, strlen(szAmount));

		memset(tmpAmt, 0, sizeof(tmpAmt));
		common_ThousandsGroup(trimAmount, tmpAmt);

		//v2.2.30-PF990624
		/*
		if((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		if(ret2 == true) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
		}
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
			if (ret2 == 1) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				if ((ret2 = ui_ConfirmAmount2(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				if (ret2 == 1) {
					magneticCardReader_reset();
					ui_ShowSwipeMagnet();
					if (!magneticCardReader_read(customer_magneticCard_track2)) {
						ret = CUSTOMER_NOK;
						goto cleanup;
					}
				}
			}
			else {
				if ((ret2 = ui_ConfirmAmount(tmpAmt)) == false) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
				strcpy(customer_magneticCard_track2, "0");
			}
		}
	}
	else {
		bool isMarket = false;
		if (bWID) {
			isMarket = false;
		}
		else {
			isMarket = true;
		}
		if (!ui_GetAmount(transaction.amount, isMarket)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}




	if (strlen(customer_magneticCard_track2) == 0) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	strcpy(transaction.terminalId, project_jahadKala_getTerminalId(customer_magneticCard_track2));
	strcpy(transaction.merchantId, project_jahadKala_getMerchantId(customer_magneticCard_track2));
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_jahadKala_purchase() 9, transaction.terminalId: ", transaction.terminalId, "");
	communicationPort_usb_string_send("customer_jahadKala_purchase() 10, transaction.merchantId: ", transaction.merchantId, "");
#endif



	//-------------------------------------------------------------------------
	//If customer_magneticCard_track2 is for jahadKala institute, transaction must be trough submerchant, in other wise transaction must send
	//trough main merchant
	//notice this transaction is sharing in both state


	jahadKalaCardStatus = project_jahadKala_isThisCardTrack2(customer_magneticCard_track2);
	//----------------------------------------------------------------------------------------------------
	_nOriginalAmount = atoi(transaction.amount);
	if (terminalConfig.sharings[_discountIndex - 1].uOverallDiscount > 0) {
		sprintf(transaction.amount, "%012d", (int)(((double)(10000 - terminalConfig.sharings[_discountIndex - 1].uOverallDiscount) / 10000) * _nOriginalAmount));
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.sharings[_discountIndex - 1].ubWSaleID) {
		if (!ui_GetSaleID(transaction.saleId)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	//----------------------------------------------------------------------------------------------------
	if (terminalConfig.reserved[17] == 0x01) {
		if (!ui_GetAmountBonus(transaction.balance)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		strcpy(amtBalance, transaction.balance);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (bWID) {
		if (bPcPos) {
			memcpy(transaction.saleId, gsAuth_Data.Auth_ID, strlen(gsAuth_Data.Auth_ID));
			if (!ui_ConfirmID(IDS_MENU2_CUSTOMER_SALEWID, transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			if (!ui_GetSaleID(transaction.saleId)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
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
	if (!cust_GetPin(false, transaction.amount)) {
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
	if (bPcPos) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
			bConnect = net_connect();
			if (!bConnect) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&transaction);
	}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	transaction_saveInLastTransactionFile(&transaction);

	terminalConfig.reserved[9] = 0x00;
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	transaction.testStatus = false;
	customer_initializeTransaction(&transaction, bWID ? isoSalewID : isoSale);
	if (!terminalConfig_printHasCondition(&transaction)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}

	//cust_GenerateAndSetRRNForTransaction(&tran_info);//tran_GenerateAndSetRRN(&Tran_Gas_Info);
	//----------------------------------------------------------------------------------------------------------------
	terminalConfig_setSpecialTpduStatus(true);
	//----------------------------------------------------------------------------------------------------------------

	if (bPcPos)	{//v2.2.30-PF990622
		if (!strcmp(gsAuth_Data.Auth_TYPE, "10")) {//Tashim
			terminalConfig_setSpecialTpduStatus(true);
			strcpy(transaction.field46, gsAuth_Data.Auth_ADD_DATA_1);
		}
	}
	if (terminalConfig.reserved[17] == true) {
		strcpy(transaction.balance, amtBalance);
	}
	transaction_send(&transaction, bConnect);

	if (bPcPos) {
		if (transaction.communicationError == 0) {
			merchant_SendPcPosResult(&transaction);
		}
	}

	customer_checkTransactionResult(&transaction);

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("----------------------------------------------", "", "");
#endif

	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}



cleanup:
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	printform_PrePrint_Failed(&transaction, 0);
	return ret;
}
















CustomerResult customer_oil_getBalance(int oil_Type) {
	CustomerResult ret = CUSTOMER_OK;
	 Transaction tran_info;
	int bConnect = false;

	Tran_Oil_Info = (TRANSACTION_OIL_INFO *)malloc(sizeof(TRANSACTION_OIL_INFO));
	Tran_Oil_Info->oilType = 0;
	memset(Tran_Oil_Info->nOil, 0, sizeof(Tran_Oil_Info->nOil));
	memset(Tran_Oil_Info->szOilRrn, 0, sizeof(Tran_Oil_Info->szOilRrn));
	memset(Tran_Oil_Info->_F48, 0, sizeof(Tran_Oil_Info->_F48));

	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	



	//TODO: This if else expression is that oil transaction has no support for pinpad(either card swipe or get pin 1)
	//if (!cust_GetPin(false, 0)) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	//======================================================================================================
	//if (!cust_GetPin(false, tran_info.amount)) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	//TODO: Subject is that oil transaction has no support for pinpad(either card swipe or get pin 1)
	if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
		terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
		terminalConfig_saveFile();
		if (!cust_GetPin(false, 0)) {
			ret = CUSTOMER_NOK;
			terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
			terminalConfig_saveFile();
			goto cleanup;
		}
		terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
		terminalConfig_saveFile();
	}
	else {
		if (!cust_GetPin(false, 0)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	//======================================================================================================
	
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if(!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true , 3);
			if(result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}


	//strcpy(tran_info.szTerminalID, terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID, terminalConfig.merchant1Id);

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&tran_info, isoOilBalance);
	cust_GenerateAndSetRRNForTransactionGasAndOil(&tran_info, NULL, Tran_Oil_Info);
	//cust_MakeRRN(&tran_info, NULL, Tran_Oil_Info);

	Tran_Oil_Info->oilType =  oil_Type;
	transaction_send(&tran_info , bConnect);
	customer_checkTransactionResult(&tran_info);
    
cleanup:
	free(Tran_Oil_Info);
    return ret;
}
CustomerResult customer_oil_inquiery(int oil_Type) {
	CustomerResult ret = CUSTOMER_OK;
	 Transaction tran_info;
	int bConnect = false;

	Tran_Oil_Info = (TRANSACTION_OIL_INFO*)malloc(sizeof(TRANSACTION_OIL_INFO));
	Tran_Oil_Info->oilType = 0;
	memset(Tran_Oil_Info->nOil, 0, sizeof(Tran_Oil_Info->nOil));
	memset(Tran_Oil_Info->szOilRrn, 0, sizeof(Tran_Oil_Info->szOilRrn));
	memset(Tran_Oil_Info->_F48, 0, sizeof(Tran_Oil_Info->_F48));

	Tran_Gas_Info = (TRANSACTION_GAS_INFO*)malloc(sizeof(TRANSACTION_GAS_INFO));
	memset(Tran_Gas_Info, 0, sizeof(struct TRANSACTION_GAS_INFO));
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));

	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	
	if (!ui_GetRerefenceNumber(IDS_MENU_CUSTOMER_ESTELAM, Tran_Oil_Info->szOilRrn)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	
	//if (!cust_GetPin(false, 0)) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	//TODO: This if else expression is that oil transaction has no support for pinpad(either card swipe or get pin 1)
	//======================================================================================================
	//if (!cust_GetPin(false, tran_info.amount)) {
	//	ret = CUSTOMER_NOK;
	//	goto cleanup;
	//}
	//TODO: Subject is that oil transaction has no support for pinpad(either card swipe or get pin 1)
	if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
		terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
		terminalConfig_saveFile();
		if (!cust_GetPin(false,0)) {
			ret = CUSTOMER_NOK;
			terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
			terminalConfig_saveFile();
			goto cleanup;
		}
		terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
		terminalConfig_saveFile();
	}
	else {
		if (!cust_GetPin(false, 0)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	//======================================================================================================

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

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&tran_info, isoOilEstelam);

	//strcpy(tran_info.referenceNumber, Tran_Oil_Info->szOilRrn);

	Tran_Oil_Info->oilType = oil_Type;

	transaction_send(&tran_info, bConnect);
	//Parse Field48
	if (tran_info.communicationError == 0 && tran_info.actionCode == 0) {
		if (!parse_Oil_Estelam_F48(Tran_Oil_Info->_F48)) {
			displayBeepNotOk();
			ui_ShowCommunicationError(COMM_ERR_BADFORMAT, 0);
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	customer_checkTransactionResult(&tran_info);

cleanup:
	free(Tran_Oil_Info);
	free(Tran_Gas_Info);
	return ret;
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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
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

	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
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
	communicationPort_usb_string_send("customer_normalCharge() 1", "", "");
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
	communicationPort_usb_string_send("customer_normalCharge() 2, transaction.terminalId: ", transaction.terminalId, "");
	communicationPort_usb_string_send("customer_normalCharge() 2, transaction.merchantId: ", transaction.merchantId, "");
#endif
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_normalCharge() 3", "", "");
#endif

	if ((nNumber = ui_GetNumberofCharges()) == 0) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_int_sendAsDecimal("customer_normalCharge() 4, nNumber: ", nNumber, "");
#endif

	sprintf(sTemp, "%012d", nNumber * amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_normalCharge() 5, sTemp: ", sTemp, "");
#endif
	if (!cust_GetPin(false, sTemp)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_normalCharge() 6", "", "");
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
	communicationPort_usb_string_send("customer_normalCharge() 7", "", "");
#endif
	
	//printform_PrePrint(&transaction);

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_normalCharge() 8", "", "");
#endif
	for (i = 0; i < nNumber; i++) {
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_normalCharge() 9", "", "");
#endif
		customer_initializeTransaction(&transaction, isoNormalCharge);
		//cust_GenerateAndSetRRNForTransaction(&transaction);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_normalCharge() 10", "", "");
#endif
		transaction.OperatorType = type;
		transaction.ServiceType = SERVICE_TYPE_CHARGE;
		sprintf(transaction.amount, "%012d", amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_normalCharge() 11, transaction.amount: ", transaction.amount, "");
#endif
		sprintf(transaction.balance, "%012d", amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_normalCharge() 12, tran_info.balance: ", transaction.balance, "");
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
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
					if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
						transaction_setOkLastTransaction();
						showMessageBox(IDS_TRANSACTION_RESPONSE, IDS_MERCHANT_REVERSAL_SUCCESS1, MB_REVERSAL_SUCCESSFULL, TOP, NULL);
					} else {
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
						//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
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
	communicationPort_usb_string_send("customer_directCharge() 1", "", "");
	communicationPort_usb_string_send("customer_directCharge() ", i_Amount, "");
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
	communicationPort_usb_string_send("customer_directCharge() 2", "", "");
#endif
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x02)) {
		ret = false;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 3, transaction.terminalId: ", transaction.terminalId, "");
	communicationPort_usb_string_send("customer_directCharge() 4, transaction.merchantId: ", transaction.merchantId, "");
#endif
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 5", "", "");
#endif

	common_ConvertString2Amount(i_Amount, &amount);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 6", "", "");
#endif

	sprintf(sTemp, "%012d", amount);
	if (!cust_GetPin(false, sTemp)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 7", "", "");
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
	communicationPort_usb_string_send("customer_directCharge() 8", "", "");
#endif
	//printform_PrePrint(&transaction);
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);

	customer_initializeTransaction(&transaction, isoDirectCharge);
	//cust_GenerateAndSetRRNForTransaction(&transaction);

	memcpy(transaction.saleId, i_MobileNo, 11 + 1);

	transaction.OperatorType = o_OperatorType;
	transaction.ServiceType = SERVICE_TYPE_CHARGE;
	sprintf(transaction.amount, "%012d", amount);
	if (!transaction_send(&transaction, bConnect)) {
		//goto cleanup;
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_directCharge() 9", "", "");
#endif
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 10", "", "");
#endif

	bool customerResult = customer_checkTransactionResult(&transaction);

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 11", "", "");
#endif
	transaction_setOkLastTransaction();

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 12", "", "");
#endif
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult == true) {

#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_directCharge() 13", "", "");
#endif
		return ret;
	}
	else {

#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_directCharge() 14", "", "");
#endif
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 15", "", "");
#endif
	net_disconnect();

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 16", "", "");
#endif
	printform_PrePrint_Failed_Charge(&transaction);

#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_directCharge() 17", "", "");
#endif
	return ret;
}
CustomerResult customer_bill_inquiry(Transaction* pti) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_bill_inquiry() 1", "", "");
#endif

	int bConnect = false;
	int Counter = 0;;
FirstLine:
	//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)danger
	bConnect = net_connect();

	if (!bConnect) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_bill_inquiry() 2", "", "");
#endif
		m_ForceDisconnect = true;
		pti->communicationError = COMM_ERR_NOSERVER;
	}
	else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_bill_inquiry() 3", "", "");
#endif
		//net_send(pti);
		if (!net_send(pti)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_bill_inquiry() 4", "", "");
#endif
			if (pti->communicationError == COMM_ERR_SENDINGFAILED && Counter == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_bill_inquiry() 5", "", "");
#endif
				bConnect = false;
				Counter++;
				m_ForceDisconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (pti->communicationError == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_bill_inquiry() 6", "", "");
#endif				
				pti->communicationError = COMM_ERR_BADFORMAT;
			}
			m_ForceDisconnect = true;
			net_disconnect();
		}
	}
	if (transaction_isSuccessful(pti)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_bill_inquiry() 7", "", "");
#endif
		pti->actionCode = -1;
		return CUSTOMER_OK;
	}
	else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_bill_inquiry() 8", "", "");
#endif
		if (pti->communicationError) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_bill_inquiry() 9", "", "");
#endif
			ui_ShowCommunicationError(pti->communicationError, false);
		}
		else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			communicationPort_usb_string_send("customer_bill_inquiry() 10", "", "");
#endif
			if (pti->actionCode == 48) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_bill_inquiry() 11", "", "");
#endif
				customer_checkTransactionResult(pti);
			}
			else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
				communicationPort_usb_string_send("customer_bill_inquiry() 12", "", "");
#endif
				ui_ShowTransactionError2(pti, false);
			}
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_bill_inquiry() 13", "", "");
#endif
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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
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
	if (pcPos) {
		DEBUG("pcpos ");
		DEBUG(gsAuth_Data.Auth_BILL_ID);
		memcpy(BillID, gsAuth_Data.Auth_BILL_ID, strlen(gsAuth_Data.Auth_BILL_ID));
		DEBUG(BillID);

		if (!ui_ConfirmID(IDS_MENU_CUSTOMER_BILLPAYMENT_GHABZ, BillID)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		DEBUG(gsAuth_Data.Auth_PAY_ID);
		memcpy(BillAmount, gsAuth_Data.Auth_PAY_ID, strlen(gsAuth_Data.Auth_PAY_ID));
		DEBUG(BillAmount);

		if (!ui_ConfirmID(IDS_MENU_CUSTOMER_BILLPAYMENT_PARDAKHT, BillAmount)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		//v2.2.30-PF990624
		/*
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			magneticCardReader_reset();
			ui_ShowSwipeMagnet();
			if (!magneticCardReader_read(customer_magneticCard_track2)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
			else {
				strcpy(customer_magneticCard_track2, "0");
			}
		}

		transaction.ServiceType = SERVICE_TYPE_BILL_PAYMENT;

		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		customer_initializeTransaction(&transaction, isoBillPaymentInq);
		//cust_GenerateAndSetRRNForTransaction(&tran_info);

		strcpy(transaction.billId, BillID);
		strcpy(transaction.payId, BillAmount);

		if ((ret = customer_bill_inquiry(&transaction)) == CUSTOMER_OK) {
			char* p = transaction.amount;
			int gifNo = 0;
			while (*p == '\0') p++;
			strcpy(BillAmount, *p ? p : "0");
			if (ui_ShowBillDetails(BillID, BillAmount)) {
				if (!cust_GetPin(false, transaction.amount)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}

				if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
					|| 
					terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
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

				//printform_PrePrint(&transaction);
				//v2.2.30-PF990625
				strcpy(transaction.track2, customer_magneticCard_track2);
				strcpy(transaction.encryptedPin1, customer_magneticCard_plainedTextPin1);

				transaction.cIsoMsgType = isoBillPayment;
				transaction.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;


				terminalConfig_saveFile();

				transaction_send(&transaction, bConnect);
				customerResponse = customer_checkTransactionResult(&transaction);


				screen_clear();
				gifNo = showMessageBox(IDS_NULL, IDS_CONNECTING_2PC, MB_PCPOS, BOTTOM, NULL);
				DelayMs(1000);

				switch (screen_isColor()) {
				case true:
					screen_color_gif_stop(gifNo);
					break;
				case false:
					break;
				}
				if (ecr_Generate_Buffer_Send_Data(&transaction) != SUCCESSFULL) {
					showMessageBox(IDS_UNSUCCESSFULL_2PC, 0, MB_ERROR, TOP, NULL);
				}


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
		if (ui_GetBillID(BillID)) {
			if (ui_GetBillAmount(BillID, BillAmount)) {

				transaction.ServiceType = SERVICE_TYPE_BILL_PAYMENT;

				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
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
	if (pcPos) {
		bool CheckBillAmount = false;
		bool CheckBillID = false;
		memcpy(BillID, gsAuth_Data.Auth_BILL_ID, strlen(gsAuth_Data.Auth_BILL_ID));
			//if (CheckBillID = common_CheckBillID_new(BillID)) {
		//	ret = CUSTOMER_NOK;
		//	goto cleanup;			
		//}
		//if (CheckBillAmount = common_CheckBillAmount_new(BillID, BillAmount)) {
		//	ret = CUSTOMER_NOK;
		//	goto cleanup;
		//}

		if (!ui_ConfirmID(IDS_MENU_CUSTOMER_BILLPAYMENT_GHABZ, BillID)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		memcpy(BillAmount, gsAuth_Data.Auth_PAY_ID, strlen(gsAuth_Data.Auth_PAY_ID));
			if (!ui_ConfirmID(IDS_MENU_CUSTOMER_BILLPAYMENT_PARDAKHT, BillAmount)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}


		//v2.2.30-PF990624
		/*
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		*/
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			magneticCardReader_reset();
			ui_ShowSwipeMagnet();
			if (!magneticCardReader_read(customer_magneticCard_track2)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
			else {
				strcpy(customer_magneticCard_track2, "0");
			}
		}

		transaction.ServiceType = SERVICE_TYPE_BILL_PAYMENT;
		customer_initializeTransaction(&transaction, isoBillPaymentInq);
		//cust_GenerateAndSetRRNForTransaction(&tran_info);


		//billid and payid check

		
		strcpy(transaction.payId, BillAmount);
		BillCalcAmount(BillAmount, transaction.amount);
		strcpy(transaction.billId, BillID);
		/*strcpy(transaction.payId, BillAmount);*/

		//if ((ret = customer_bill_inquiry(&transaction)) == CUSTOMER_OK) {

		char* p = transaction.amount;
		int gifNo = 0;
		while (*p == '\0') p++;
		strcpy(BillAmount, *p ? p : "0");
		if (ui_ShowBillDetails(BillID, BillAmount)) {
			if (!cust_GetPin(false, transaction.amount)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		        uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
			if (customer_bill_inquiry(&transaction) == CUSTOMER_NOK) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}

			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
				||
				terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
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

			//printform_PrePrint(&transaction);
			//v2.2.30-PF990625
			strcpy(transaction.track2, customer_magneticCard_track2);
			strcpy(transaction.encryptedPin1, customer_magneticCard_plainedTextPin1);

			transaction.cIsoMsgType = isoBillPayment;
			transaction.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;


			terminalConfig_saveFile();

			transaction_send(&transaction, bConnect);
			customerResponse = customer_checkTransactionResult(&transaction);


			screen_clear();
			gifNo = showMessageBox(IDS_NULL, IDS_CONNECTING_2PC, MB_PCPOS, BOTTOM, NULL);
			DelayMs(1000);

			switch (screen_isColor()) {
			case true:
				screen_color_gif_stop(gifNo);
				break;
			case false:
				break;
			}
			if (ecr_Generate_Buffer_Send_Data(&transaction) != SUCCESSFULL) {
				showMessageBox(IDS_UNSUCCESSFULL_2PC, 0, MB_ERROR, TOP, NULL);
			}


			if (customerResponse == true) {
				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
				return ret;
			}
			else {
				goto cleanup;
			}
		}
		//}
	}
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
				//	screen_showStringOnCenter(2, stringsResource_getStringContent(IDS_TRAN_ERR_INAVALID_BILL_OR_PAY_ID));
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
				    uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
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
CustomerResult cust_isacoInquiry(Transaction* pti) {
	int bConnect = false;
	int Counter = 0;



FirstLine:
	//if(terminalConfig.connectionType == CONNECTION_TYPE_GPRS || terminalConfig.connectionType == CONNECTION_TYPE_WIFI)danger
	bConnect = net_connect();
	if (!bConnect) {


		m_ForceDisconnect = true;
		pti->communicationError = COMM_ERR_NOSERVER;
	}
	else {
		//net_send(pti);
		if (!net_send(pti)) {
			DEBUG("send failed");



			if (pti->communicationError == COMM_ERR_SENDINGFAILED && Counter == 0) {


				bConnect = false;
				Counter++;
				m_ForceDisconnect = true;
				net_disconnect();
				goto FirstLine;
			}
			if (pti->communicationError == 0) {


				pti->communicationError = COMM_ERR_BADFORMAT;
			}


			m_ForceDisconnect = true;
			net_disconnect();
		}
	}
	if (transaction_isSuccessful(pti)) {
		pti->actionCode = -1;
		return CUSTOMER_OK;
	}
	else {


		if (pti->communicationError) {
			ui_ShowCommunicationError(pti->communicationError, 0);
		}
		else {
			ui_ShowTransactionError2(pti, 0);
		}
	}


	return CUSTOMER_NOK;
}
CustomerResult cust_isacoFinancial(bool pcPos) {
	CustomerResult ret = CUSTOMER_OK;

	char isacoAmount[12 + 1] = { 0 };
	char isacoFactor[18 + 1] = { 0 };

	Transaction tran_info;
	char tempAmount[18 + 1] = { 0 };
	int bConnect = false;
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();
	//================================================================================================
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		}
		break;
	}
	//================================================================================================
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	//================================================================================================================
	if (pcPos) {
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			magneticCardReader_reset();
			ui_ShowSwipeMagnet();
			if (!magneticCardReader_read(customer_magneticCard_track2)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
			else {
				strcpy(customer_magneticCard_track2, "0");
			}
		}

		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		customer_initializeTransaction(&tran_info, isoIsacoInquiry);
		cust_GenerateAndSetRRNForTransaction(&tran_info);

		if ((ret = cust_isacoInquiry(&tran_info)) == CUSTOMER_OK) {
			char* p = tran_info.amount;
			int gifNo = 0;
			while (*p == '\0') {
				p++;
			}			
			strcpy(isacoAmount, *p ? p : "0");




			{
				char temporary[50 + 1];
				memset(temporary, 0, sizeof(temporary));
				{
					char input[50 + 1];
					char* output[50 + 1];
					memset(&input[0], 0, 50 + 1);
					memset(&output[0], 0, 50 + 1);
					strcpy(input, tran_info.field48);
					utility_parseStringByCharacter(input, "|", output);
					strcpy(tran_info.isaco.factorNumber, output[0]);
					strcat(tran_info.isaco.serviceCode, output[1]);
				}
			}


			strcpy(isacoFactor, tran_info.isaco.factorNumber);
			strcpy(isacoAmount, tran_info.amount);



			if (ui_showIsacoInquiryDetails(isacoFactor, isacoAmount)) {
				if (!cust_GetPin(false, tran_info.amount)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}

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

				//printform_PrePrint(&tran_info);
				//v2.2.30-PF990625
				strcpy(tran_info.track2, customer_magneticCard_track2);
				strcpy(tran_info.encryptedPin1, customer_magneticCard_plainedTextPin1);

				
				tran_info.cIsoMsgType = isoIsacoFinancial;
				tran_info.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
				if (!terminalConfig_printHasCondition(&tran_info)) {
					terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
				}

				


				{
					char temporary[50 + 1];
					memset(temporary, 0, sizeof(temporary));
					{
						char input[50 + 1];
						char* output[50 + 1];
						memset(&input[0], 0, 50 + 1);
						memset(&output[0], 0, 50 + 1);
						strcpy(input, tran_info.field48);
						utility_parseStringByCharacter(input, "|", output);
						strcpy(tran_info.isaco.factorNumber, output[0]);
						strcat(tran_info.isaco.serviceCode, output[1]);
					}
				}


				terminalConfig_saveFile();



				transaction_send(&tran_info, bConnect);
				customer_checkTransactionResult(&tran_info);

				screen_clear();
				gifNo = showMessageBox(IDS_NULL, IDS_CONNECTING_2PC, MB_PCPOS, BOTTOM, NULL);
				DelayMs(1000);

				
				display_gif_stop(gifNo);

				if (ecr_Generate_Buffer_Send_Data(&tran_info) != SUCCESSFULL) {
					showMessageBox(IDS_UNSUCCESSFULL_2PC, 0, MB_ERROR, TOP, NULL);
				}
			}
		}
	}
	else {




		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		customer_initializeTransaction(&tran_info, isoIsacoInquiry);
		cust_GenerateAndSetRRNForTransaction(&tran_info);



		if ((ret = cust_isacoInquiry(&tran_info)) == CUSTOMER_OK) {
			char* p = tran_info.amount;
			while (*p == '\0') {
				p++;
			}
			strcpy(isacoAmount, *p ? p : "0");

			{
				char temporary[50 + 1];
				memset(temporary, 0, sizeof(temporary));
				{
					char input[50 + 1];
					char* output[50 + 1];
					memset(&input[0], 0, 50 + 1);
					memset(&output[0], 0, 50 + 1);
					strcpy(input, tran_info.field48);
					utility_parseStringByCharacter(input, "|", output);
					strcpy(tran_info.isaco.factorNumber, output[0]);
					strcat(tran_info.isaco.serviceCode, output[1]);
				}
			}



			strcpy(isacoFactor, tran_info.isaco.factorNumber);
			strcpy(isacoAmount, tran_info.amount);

			if (ui_showIsacoInquiryDetails(isacoFactor, isacoAmount)) {
				if (!cust_GetPin(false, tran_info.amount)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}

				bConnect = net_connect();
				if (!bConnect) {
					m_ForceDisconnect = true;
				}

				//printform_PrePrint(&tran_info);

				//v2.2.30-PF990625
				strcpy(tran_info.track2, customer_magneticCard_track2);
				strcpy(tran_info.encryptedPin1, customer_magneticCard_plainedTextPin1);
				tran_info.cIsoMsgType = isoIsacoFinancial;
				tran_info.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
				if (!terminalConfig_printHasCondition(&tran_info)) {
					terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
				}

				terminalConfig_saveFile();

				transaction_send(&tran_info, bConnect);
				customer_checkTransactionResult(&tran_info);
			}
		}
	}
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}


cleanup:
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	printform_PrePrint_Failed(&tran_info, 0);
	return ret;
}
CustomerResult cust_isaco_getLastPurchaseTransaction(bool pcPos) {
	CustomerResult ret = CUSTOMER_OK;
	char inputUserAmount[12 + 1] = { 0 };
	char inputUserReference[12 + 1] = { 0 };

	Transaction tran_info;
	char tempAmount[18 + 1] = { 0 };
	int bConnect = false;
	//=========================================================================
	Transaction lastIsacoTransaction;
	//===============================================================================================
	memset(&tran_info, 0, sizeof(tran_info));
	memset(&lastIsacoTransaction, 0, sizeof(lastIsacoTransaction));
	//================================================================================================
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		}
		break;
	}
	//================================================================================================
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	//====================================================================================
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//=========================================================================
	transaction_getLastIsacoTransaction(&lastIsacoTransaction);
	//=========================================================================



	//=========================================================================
	if (lastIsacoTransaction.cIsoMsgType == 0) {
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto cleanup;
	}
	else {
		if (lastIsacoTransaction.cIsoMsgType == isoIsacoFinancial || lastIsacoTransaction.cIsoMsgType == isoIsacoVerify) {
			if (merchant_ShowLastTransactionSummaryAndGetConfirm(&lastIsacoTransaction)) {
				memset(&tran_info, NULL, sizeof(tran_info));
				memcpy(&tran_info, &lastIsacoTransaction, sizeof(lastIsacoTransaction));
			}
			else {
				goto cleanup;
			}
		}
		else {
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
			goto cleanup;
		}
	}
	//=====================================================================================================================
	if (pcPos == true) {
	}
	else {
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		bConnect = net_connect();
		if (!bConnect) {
			m_ForceDisconnect = true;
		}

		//printform_PrePrint(&tran_info);


		if (tran_info.cIsoMsgType == isoIsacoFinancial) {
			tran_info.cIsoMsgType = isoIsacoVerify;
		}
		transaction_send(&tran_info, bConnect);
		customer_checkTransactionResult(&tran_info);

	}
cleanup:
	net_disconnect();
	printform_PrePrint_Failed(&tran_info, 0);
	return ret;
	//=========================================================================
}
CustomerResult cust_isaco_getPurchaseInquiery(bool pcPos) {
	CustomerResult ret = CUSTOMER_OK;
	char inputUserAmount[12 + 1] = { 0 };
	char inputUserReference[12 + 1] = { 0 };

	Transaction tran_info;
	char tempAmount[18 + 1] = { 0 };
	int bConnect = false;
	//================================================================================================
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		}
		break;
	}
	//================================================================================================
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	//================================================================================================================
	if (pcPos) {
		if (terminalConfig.reserved[15] != SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
			magneticCardReader_reset();
			ui_ShowSwipeMagnet();
			if (!magneticCardReader_read(customer_magneticCard_track2)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		else {
			if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE) {//0) {
				magneticCardReader_reset();
				ui_ShowSwipeMagnet();
				if (!magneticCardReader_read(customer_magneticCard_track2)) {
					ret = CUSTOMER_NOK;
					goto cleanup;
				}
			}
			else {
				strcpy(customer_magneticCard_track2, "0");
			}
		}

	


		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		customer_initializeTransaction(&tran_info, isoIsacoVerify);
		//cust_GenerateAndSetRRNForTransaction(&tran_info);

		memset(tran_info.isaco.factorNumber, NULL, sizeof(tran_info.isaco.factorNumber));
		memset(tran_info.isaco.serviceCode, NULL, sizeof(tran_info.isaco.serviceCode));


		if (ui_getReferenceNumberForIsaco(tran_info.referenceNumber) == false) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}

	}
	else {
		uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
		customer_initializeTransaction(&tran_info, isoIsacoVerify);
		//cust_GenerateAndSetRRNForTransaction(&tran_info);


		memset(tran_info.isaco.factorNumber, NULL, sizeof(tran_info.isaco.factorNumber));
		memset(tran_info.isaco.serviceCode, NULL, sizeof(tran_info.isaco.serviceCode));


		if (ui_getReferenceNumberForIsaco(tran_info.referenceNumber) == false) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}





		if (!cust_GetPin(false, 0)) {
			//if (!cust_GetPin(false, tran_info.amount)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}


		bConnect = net_connect();
		if (!bConnect) {
			m_ForceDisconnect = true;
		}

		printform_PrePrint(&tran_info);


		//v2.2.30-PF990625
		strcpy(tran_info.track2, customer_magneticCard_track2);
		strcpy(tran_info.encryptedPin1, customer_magneticCard_plainedTextPin1);
		//tran_info.traceNumber = ++terminalConfig.transactionSetting.currentTraceNumber;
		tran_info.traceNumber = terminalConfig.transactionSetting.currentTraceNumber;


		terminalConfig_saveFile();










		transaction_send(&tran_info, bConnect);
		////tran_info.cIsoMsgType == isoIsacoFinancial;
		//terminal_confirmationOfFinancial_send(&tran_info);
		////tran_info.cIsoMsgType == isoIsacoVerify;


		customer_checkTransactionResult(&tran_info);






	}

cleanup:
	net_disconnect();

	printform_PrePrint_Failed(&tran_info, 0);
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
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		piccReader = true;
	}
	Timer timer;
	timer_start(timer_timer(&timer, 0, 15 SECONDS));
	//while (!magneticCardReader_isSwiped()) {// no swipe?
	while (MagSwiped() != 0) {// no swipe?
		if (keyboard_isPressedCancleKey()) {// if cancel is pressed just return
			result = -1;
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
			return result;
		}
		if (timer_isTimedOut(&timer)) {// if timeout's been reached return BUGGY
			result = -2;
			debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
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
				debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
				debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, "piccReader: %s", string_boolalpha(piccReader));
				//break;
				return result;
			}
		}
	}
	uint8_t uRet = MagRead(0, (unsigned char*)outputTrack2, 0);
	if (uRet == 0) {// ERROR reading card
		//any error handling
		result = -4;
		debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
		return result;
	}
	result = (uRet & 0x02) ? 0 : -3; // if Track2 data has been read successfully
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
	debug_sendToPort(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, NULL, "outputTrack2: %s", outputTrack2);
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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		break;
	}
	//----------------------------------------------------------------------------------------------------	
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 1", NULL);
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
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 5, ", "customer_magneticCard_track2: %s", customer_magneticCard_track2);
		if (transaction_isKahroba(&transaction)) {
			debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 6, ", NULL);
			transaction.kahroba.pinRequirement = true;
			status = true;
		}
	}
	if (!status) {
		screen_clear();
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 7", NULL);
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
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 8", NULL);
		//ret = CUSTOMER_NOK;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 9", NULL);
	////----------------------------------------------------------------------------------------------------	
	//switch (terminalConfig_getCustomerRecieptStatus()) {
	//case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
	//	if (!cust_CheckPrinterPaper()) {
	//		ret = CUSTOMER_NOK;
	//		goto cleanup;
	//	}
	//case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
	//	if (printer_isExsitPaper() == false)
	//		uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
	//	break;
	//}
	//----------------------------------------------------------------------------------------------------	
	if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 10", NULL);

		//ret = false;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, "customer_contactLessTransaction() 11", NULL);

	//----------------------------------------------------------------------------------------------------
	if (cust_CheckTransLimit(&transaction) == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 12", NULL);

		//ret = CUSTOMER_NOK;
		//goto cleanup;
		return (ret = CUSTOMER_NOK);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 13", NULL);
	//----------------------------------------------------------------------------------------------------
	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS
		||
		terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 14", NULL);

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
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 15", NULL);
	//----------------------------------------------------------------------------------------------------
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoEmvFinancial);
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 16", NULL);
	if (!terminalConfig_printHasCondition(&transaction)) {
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 17", NULL);
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 18", NULL);
	//----------------------------------------------------------------------------------------------------
	transaction_send(&transaction, bConnect);
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 19", NULL);
	bool customerResult = customer_checkTransactionResult(&transaction);
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 20", NULL);
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 21", NULL);
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 22", NULL);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (customerResult) {
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 23", NULL);
		return ret;
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 24", NULL);
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 25", NULL);
cleanup:
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 26", NULL);
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__,__func__, __LINE__, "customer_contactLessTransaction() 27", NULL);
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 28", NULL);
	net_disconnect();
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 29", NULL);
	printform_PrePrint_Failed(&transaction, 0);
	debug_sendToPort(DEBUG_LEVEL_ON_KAHROBA_VALUE, __FILE__, __func__, __LINE__, "customer_contactLessTransaction() 30", NULL);

	//if (printform_PrintReceiptHeader(&transaction) == true) {
	//	printform_PrintTransactionFailed(&transaction);
	//}
	return ret;
}


bool reciept_showSecondTransaction(Transaction* transaction, int nPrintNumber) {
	//#ifdef DEBUG_LEVEL_ON_CUSTOMER
	//	communicationPort_usb_string_send("reciept_showSecondTransaction() 1", "", "");
	//#endif
	//
	//	switch (transaction_getIsoMessageType(transaction) == isoBillPayment) {
	//	case true:
	//	{
	//#ifdef DEBUG_LEVEL_ON_CUSTOMER
	//		communicationPort_usb_string_send("reciept_showSecondTransaction() 2", "", "");
	//#endif
	//		if ((terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON)) {
	//#ifdef DEBUG_LEVEL_ON_CUSTOMER
	//			communicationPort_usb_string_send("reciept_showSecondTransaction() 3", "", "");
	//#endif
	//			if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
	//#ifdef DEBUG_LEVEL_ON_CUSTOMER
	//				communicationPort_usb_string_send("reciept_showSecondTransaction() 4", "", "");
	//#endif
	//				return reciept_paper_printTransaction(transaction, nPrintNumber);
	//			}
	//		}
	//	}
	//	break;
	//
	//	case false:
	//	{
	//#ifdef DEBUG_LEVEL_ON_CUSTOMER
	//		communicationPort_usb_string_send("reciept_showSecondTransaction() 5", "", "");
	//#endif
	//		if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON) {
	//#ifdef DEBUG_LEVEL_ON_CUSTOMER
	//			communicationPort_usb_string_send("reciept_showSecondTransaction() 6", "", "");
	//#endif
	//			if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
	//#ifdef DEBUG_LEVEL_ON_CUSTOMER
	//				communicationPort_usb_string_send("reciept_showSecondTransaction() 7", "", "");
	//#endif
	//				return reciept_paper_printTransaction(transaction, nPrintNumber);
	//			}
	//		}
	//	}
	//	break;
	//	}
	//#ifdef DEBUG_LEVEL_ON_CUSTOMER
	//	communicationPort_usb_string_send("reciept_showSecondTransaction() 8", "", "");
	//#endif
	//	return true;




	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	switch (transaction->cIsoMsgType) {
	case isoBillPayment:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		if ((terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON)) {
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
			return reciept_paper_printTransaction(transaction, nPrintNumber);
			//}
		}
	}
	break;
	case isoDirectCharge:
	case isoNormalCharge:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return true;
	}
	break;
	default:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON) {
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//if (uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
			return reciept_paper_printTransaction(transaction, nPrintNumber);
			//}
		}
	}
	break;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	return true;
}

void reciept_printAfterTimeout(Transaction* transaction) {
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
	{
		if (terminalConfig_printHasCondition(transaction)) {
			if (printer_isExsitPaper() == false) {
				uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
				if (printer_isExsitPaper() == true) {
					//=====================================================================================
					uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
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
				uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
			if (printer_isExsitPaper() == true) {
				//=====================================================================================
				uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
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
			uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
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
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction->cIsoMsgType: %d", transaction->cIsoMsgType);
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
	case isoIsacoVerify:	
		bRevVer = true;
		//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);	
	break;

	default:
		//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRevVer = false;
	break;
	}
	//================================================================================================
	if (bRevVer) {
		if (transaction_isSuccessful(transaction)) {
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			showMessageBox(IDS_TRANSACTION_SUCCESSFULL, 0, MB_SUCCESSFULL, TOP, NULL);
			transaction_setOkLastTransaction();
			//---------------------------------------------------------------------------------------------------------------------
			switch (transaction->cIsoMsgType) {
			case isoIsacoVerify:
			case isoFuelVerify:
				goto continue0220Transaction;
			}
			//---------------------------------------------------------------------------------------------------------------------
		}
		else {
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

			displayBeepNotOk();
			//showMessageBox(0, IDS_TRAN_ERR_UNSUCESSFULL_OPERATION, MB_ERROR, TOP, NULL);
			showMessageBox(0, IDS_TRAN_ERR_UNSUCESSFULL_OPERATION, MB_ERROR, TOP, DIALOG_SHOW_NO_SLEEP);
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

			PortSends(PINPAD, sendBuff, (unsigned short)strlen(sendBuff));
			PortClose(PINPAD);
		}
	}
	break;
	}
	//=============================================================================================================================
continue0220Transaction:
	switch (transaction_isSuccessful(transaction)) {
	case true:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, "transaction is successful", NULL);
		//-------------------------------------------------------------------------------------------------------------------------

		//if (transactionTruthStatus == true || (lpTran->cIsoMsgType == isoIsacoVerify&&lpTran->actionCode == 0)) {
		BeepF(4, 200);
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
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			break;
			//---------------------------------------------------------------------------------------------------------------------
		default:
		{
			//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (_CharityParentIndex == 1) {
				//debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				showMessageBox(IDS_TRANSACTION_SUCCESSFULL_NIKOOKARI, 0, MB_SUCCESSFULL, TOP, NULL);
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
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//-----------------------------------------------------------------------------------------------------
						if (transaction->cIsoMsgType != isoEmvFinancial) {
							reciept_demo_showTransaction(transaction);
						}
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
						//					uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
						//					if (printer_isExsitPaper() == true) {
						//						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//						//=====================================================================================
						//						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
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
						//					uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
						//					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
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
						//				uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
						//				if (printer_isExsitPaper() == true) {
						//					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//					//=====================================================================================
						//					uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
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
						//				uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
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
								debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, "waiting to enter key", NULL);
								timer_createDelay(100);
								continue;
							}


							if (terminalConfig_printHasCondition(transaction) && (keyPressedByUser == KBD_ENTER)) {
								debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
								switch (printer_isExsitPaper()) {
								case true:
									debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
									//====================================================================
									uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
									reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
									//=========================================================================================
									transaction_sendConfirmationAfterReciept(transaction);
									debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
									//=========================================================================================
									if (!transaction->testStatus) {
										debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
										reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
									}
									//=========================================================================================
									debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, "terminal_checkIsThereAnyTransactionForSending(): %s", string_boolalpha(terminal_checkIsThereAnyTransactionForSending()));
									//=========================================================================================
									return true;
									break;
								case false:
									debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
									uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
									if (printer_isExsitPaper() == true) {
										//=====================================================================================
										uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
										debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
										//====================================================================
										reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
										//=====================================================================================
										transaction_sendConfirmationAfterReciept(transaction);
										//=====================================================================================										
										if (!transaction->testStatus) {
											debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
											reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
										}
										//=====================================================================================
										debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
								debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
								reciept_printAfterTimeout(transaction);
								break;
							default:
								debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
								break;
							}
						}
						//=========================================================================================================
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//=========================================================================================================
						transaction_sendConfirmationAfterReciept(transaction);
						//=========================================================================================================
						screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
						//=========================================================================================================
						prePrintFlag = false; //fixed: print without amount
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

						return true;
					}
					break;
					case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
					{
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						showMessageBox(IDS_TRANSACTION_SUCCESSFULL, 0, MB_SUCCESSFULL, TOP, NULL);
						switch (printer_isExsitPaper()) {
						case true:
						{
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							//=========================================================================================
							uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
							//=========================================================================================
							reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							//=========================================================================================
							transaction_sendConfirmationAfterReciept(transaction);
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							//=====================================================================================================
							uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
							if (printer_isExsitPaper() == true) {
								debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
								//=====================================================================================
								uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
								//=====================================================================================
								reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
								//=====================================================================================
								transaction_sendConfirmationAfterReciept(transaction);
								//=====================================================================================
								if (!transaction->testStatus) {
									reciept_showSecondTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
								}
								//=====================================================================================
								debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
					showMessageBox(IDS_TRANSACTION_SUCCESSFULL, 0, MB_SUCCESSFULL, TOP, NULL);
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			////lpTran->nPrintType = PRINT_TYPE_FULL;
			switch (terminalConfig_getCustomerRecieptStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
			{
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
				//-----------------------------------------------------------------------------------------------------------------
				if (transaction->cIsoMsgType == isoIsacoVerify) {
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					return true;
				}
				//-----------------------------------------------------------------------------------------------------------------
				transaction_sendConfirmationAfterReciept(transaction);
				//-----------------------------------------------------------------------------------------------------------------
				if (terminalConfig_getMerchantRecieptStatus() && transaction_isFinancialType(transaction)) {
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (printer_isExsitPaper() == false) {
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
					if (printer_isExsitPaper() == true) {
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						//=========================================================================================================
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
						//=========================================================================================================
						reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
						//=========================================================================================================
						transaction_sendConfirmationAfterReciept(transaction);
						//=========================================================================================================
						switch (terminalConfig_getMerchantRecieptStatus()) {
						case SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON:
							reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							break;
						}
						return true;
					}
				}
				else {
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
					reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
					//=============================================================================================================
					transaction_sendConfirmationAfterReciept(transaction);
					//=============================================================================================================
					switch (transaction_isFinancialType(transaction)) {
					case true:
						switch (terminalConfig_getMerchantRecieptStatus()) {
						case SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON:
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							reciept_paper_printTransaction(transaction, RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED);
							break;
						}
						break;
					case false:
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
		break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	break;
	//=============================================================================================================================
	case false:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, "transaction is not successful", NULL);
		bool bPrint = false;
		bool customerResponse = false;
		displayBeepNotOk();
		//screen_clear();
		//showMessageBox(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION , 0 ,MB_ERROR , TOP, DIALOG_SHOW_SLEEP);
		//-------------------------------------------------------------------------------------------------------------------------
		switch (transaction->cIsoMsgType) {
		case isoIsacoFinancial:
		case isoIsacoVerify:
			transaction_saveIsacoTransaction(transaction);
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
	
		switch (transaction_shouldItBeReversed(transaction)) {
		case true:
			switch (transaction->cIsoMsgType) {
			case isoFuelStationInquiryTheLast10Transactions:
			case isoFuelVerify:
				bPrint = false;
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				break;
			default:
				bPrint = true;
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				break;
			}
			break;
		case false:
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (transaction->cIsoMsgType != isoOilSale
				&&
				transaction->cIsoMsgType != isoGasSale
				&&
				transaction->cIsoMsgType != isoIsacoFinancial
				//Added by Moslehi for isoFuel must not be saved in last transaction
				&&
				transaction->cIsoMsgType != isoFuelFinancial
				&&
				transaction->cIsoMsgType != isoFuelVerify
				) {
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				transaction_setOkLastTransaction();
			}
			break;
		}
		//-------------------------------------------------------------------------------------------------------------------------
		if (transaction->communicationError) {
			switch (transaction->cIsoMsgType) {
			case isoFuelStationInquiryTheLast10Transactions:
			case isoFuelVerify:
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//customerResponse = ui_ShowCommunicationError(transaction->communicationError, false);
				customerResponse = ui_showCommunicationErrorWithTimeout(transaction->communicationError, false, 2 SECONDS);
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				bPrint = bPrint || customerResponse;				
				return true;
			break;

			default:
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//customerResponse = ui_ShowCommunicationError(transaction->communicationError, true);
				customerResponse = ui_showCommunicationErrorWithTimeout(transaction->communicationError, true, 2 SECONDS);
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
			case isoFuelStationInquiryTheLast10Transactions:
			case isoFuelVerify:
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//ui_ShowTransactionError2(transaction, false);
				ui_showTransactionErrorWithTimeout(transaction, false, 2 SECONDS);
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				bPrint = false;
				return true;
			break;
			default:
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//customerResponse = ui_ShowTransactionError2(transaction, true);
				customerResponse = ui_showTransactionErrorWithTimeout(transaction, true, 2 SECONDS);
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (bPrint) {
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				printform_PrePrint_Failed_QR(transaction);
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			break;

		default:
			if (bPrint) {
				debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

				//if (printer_isExsitPaper() == false) {
				//	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//	uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
				//	if (printer_isExsitPaper() == true) {
				//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//		uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
				//		if (printform_PrintReceiptHeader(transaction) == true) {
				//			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//			printform_PrintTransactionFailed(transaction);
				//		}
				//	}
				//}
				//else {
				//	switch (transaction->cIsoMsgType) {
				//	case isoFuelStationInquiryTheLast10Transactions:
				//	case isoFuelVerify:
				//	{
				//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//		return true;
				//	}
				//	break;
				//	default:
				//	{
				//		uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
				//		debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//		if (printform_PrintReceiptHeader(transaction) == true) {
				//			debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				//			printform_PrintTransactionFailed(transaction);
				//		}
				//	}
				//	break;
				//	}
				//}

				switch (printer_isExsitPaper()) {
				case true:
					switch (transaction->cIsoMsgType) {
					case isoFuelStationInquiryTheLast10Transactions:
					case isoFuelVerify:
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						return true;
						break;
					default:
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						if (printform_PrintReceiptHeader(transaction) == true) {
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							printform_PrintTransactionFailed(transaction);
						}
						break;
					}
					break;
				case false:
					
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
					debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					if (printer_isExsitPaper()) {
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_PRINTING_RECIEPT_FOR_CUSTOMER);
						debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						if (printform_PrintReceiptHeader(transaction)) {
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
							printform_PrintTransactionFailed(transaction);
							debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
	debug_sendToPort(DEBUG_LEVEL_ON_CUSTOMER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	return true;
}
//This is main function
CustomerResult cust_Tashim_1(void) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_doSharing() 1", "", "");
#endif
	CustomerResult ret = CUSTOMER_OK;
    Transaction tran_info;
	int bConnect = false;
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();

	//----------------------------------------------------------------------------------------------------------------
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
		break;
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		}
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x00)) {
		ret = false;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!ui_GetAmount(tran_info.amount, true)) {//if (!ui_GetAmount(tran_info.Amount, false)) {
        ret = CUSTOMER_NOK;
		goto cleanup;
    }
	//----------------------------------------------------------------------------------------------------------------
	//DEBUG_INTEGER_RS232("_nOriginalAmount1: ", _nOriginalAmount);
	//DEBUG_INTEGER_RS232("uOverallDiscount1: ", terminalConfig.sharings[_discountIndex - 1].uOverallDiscount);
	//DEBUG_INTEGER_RS232("_discountIndex: ", _discountIndex);

	_nOriginalAmount = atoi(tran_info.amount);
	if (terminalConfig.sharings[_discountIndex - 1].uOverallDiscount > 0) {
		sprintf(tran_info.amount, "%012d", (int)(((double)(10000 - terminalConfig.sharings[_discountIndex - 1].uOverallDiscount) / 10000)*_nOriginalAmount));
	}
	//DEBUG_INTEGER_RS232("_nOriginalAmount2: ", _nOriginalAmount);
	//DEBUG_INTEGER_RS232("uOverallDiscount2: ", terminalConfig.sharings[_discountIndex - 1].uOverallDiscount);
	//DEBUG_INTEGER_RS232("_discountIndex: ", _discountIndex);
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.sharings[_discountIndex - 1].ubWSaleID) {
		if (!ui_GetSaleID(tran_info.saleId)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!cust_GetPin(false, tran_info.amount)) {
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
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//fixing successful print without amount
	//	printform_PrePrint(&tran_info);
	}
	//----------------------------------------------------------------------------------------------------------------
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	
	customer_initializeTransaction(&tran_info, isoSale);
	if (!terminalConfig_printHasCondition(&tran_info)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}

	//cust_GenerateAndSetRRNForTransaction(&tran_info);

	terminalConfig_setSpecialTpduStatus(true);
	transaction_send(&tran_info, bConnect);

	customer_checkTransactionResult(&tran_info);

	if (!transaction_isSuccessful(&tran_info)) {
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i = 0;
			for (i = 0; i < 2; i++) {//v.j
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&tran_info, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(IDS_TRANSACTION_RESPONSE, IDS_MERCHANT_REVERSAL_SUCCESS1, MB_REVERSAL_SUCCESSFULL, TOP, NULL);
				} else {
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_NOK;
	}
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}


cleanup:
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

	net_disconnect();
	printform_PrePrint_Failed(&tran_info, 0);
    return ret;
}

CustomerResult customer_doSharing(void) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_doSharing() 1", "", "");
	communicationPort_usb_string_send("customer_doSharing() 2, track2: ", customer_magneticCard_track2, "");
	communicationPort_usb_string_send("customer_doSharing() 3, terminalId: ", project_jahadKala_getTerminalId(customer_magneticCard_track2), "");
	communicationPort_usb_string_send("customer_doSharing() 4, merchantId: ", project_jahadKala_getMerchantId(customer_magneticCard_track2), "");
#endif
	CustomerResult ret = CUSTOMER_OK;
	Transaction transaction = {0};
	int bConnect = false;
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();
	//----------------------------------------------------------------------------------------------------------------
	transaction_reset(&transaction);
	terminal_getDateTime(&transaction.gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&transaction.solarDateTime, &transaction.gregorianDateTime);
	//----------------------------------------------------------------------------------------------------------------
	bool jahadKalaCardStatus = false;
	//----------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getCustomerRecieptStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING:
		if (!cust_CheckPrinterPaper()) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
		break;
	case SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING:
		if (printer_isExsitPaper() == false) {
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		}
		break;
	}

	//----------------------------------------------------------------------------------------------------------------
	if (project_jahadKala_isActive() == true) {

		strcpy(transaction.terminalId, project_jahadKala_getTerminalId(customer_magneticCard_track2));
		strcpy(transaction.merchantId, project_jahadKala_getMerchantId(customer_magneticCard_track2));
	}
	else {
		if (!ui_getMerchantIdAndTerminalIdFromUser(transaction.terminalId, transaction.merchantId, 0x00)) {
			ret = false;
			goto cleanup;
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("customer_doSharing() 5, transaction.terminalId: ", transaction.terminalId, "");
	communicationPort_usb_string_send("customer_doSharing() 6, transaction.merchantId: ", transaction.merchantId, "");
#endif
	//----------------------------------------------------------------------------------------------------------------
	if (!cust_CheckTransLimit(&transaction)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!ui_GetAmount(transaction.amount, true)) {//if (!ui_GetAmount(tran_info.Amount, false)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	//----------------------------------------------------------------------------------------------------------------
	if (project_jahadKala_isActive() == true) {
		if (strlen(customer_magneticCard_track2) == 0) {
			magneticCardReader_reset();
			ui_ShowSwipeMagnet();
			if (!magneticCardReader_read(customer_magneticCard_track2)) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
		strcpy(transaction.terminalId, project_jahadKala_getTerminalId(customer_magneticCard_track2));
		strcpy(transaction.merchantId, project_jahadKala_getMerchantId(customer_magneticCard_track2));
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		communicationPort_usb_string_send("customer_doSharing() 4, transaction.terminalId: ", transaction.terminalId, "");
		communicationPort_usb_string_send("customer_doSharing() 5, transaction.merchantId: ", transaction.merchantId, "");
#endif
	}
	//----------------------------------------------------------------------------------------------------------------


	//----------------------------------------------------------------------------------------------------------------
	//DEBUG_INTEGER_RS232("_nOriginalAmount1: ", _nOriginalAmount);
	//DEBUG_INTEGER_RS232("uOverallDiscount1: ", terminalConfig.sharings[_discountIndex - 1].uOverallDiscount);
	//DEBUG_INTEGER_RS232("_DiscountIndex1: ", _discountIndex);

	_nOriginalAmount = atoi(transaction.amount);
	if (terminalConfig.sharings[_discountIndex - 1].uOverallDiscount > 0) {
		sprintf(transaction.amount, "%012d", (int)(((double)(10000 - terminalConfig.sharings[_discountIndex - 1].uOverallDiscount) / 10000) * _nOriginalAmount));
	}
	//DEBUG_INTEGER_RS232("_nOriginalAmount2: ", _nOriginalAmount);
	//DEBUG_INTEGER_RS232("uOverallDiscount2: ", terminalConfig.sharings[_discountIndex - 1].uOverallDiscount);
	//DEBUG_INTEGER_RS232("_discountIndex: ", _discountIndex);
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig.sharings[_discountIndex - 1].ubWSaleID) {
		if (!ui_GetSaleID(transaction.saleId)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (!cust_GetPin(false, transaction.amount)) {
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
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//fixing successful print without amount
	//	printform_PrePrint(&transaction);
	}
	//----------------------------------------------------------------------------------------------------------------
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&transaction, isoSale);
	if (!terminalConfig_printHasCondition(&transaction)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}

	//cust_GenerateAndSetRRNForTransaction(&tran_info);

	
	
	terminalConfig_setSpecialTpduStatus(true);
	transaction_send(&transaction, bConnect);
	customer_checkTransactionResult(&transaction);
	if (!transaction_isSuccessful(&transaction)) {
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i = 0;
			for (i = 0; i < 1; i++) {//v.j
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(IDS_TRANSACTION_RESPONSE, IDS_MERCHANT_REVERSAL_SUCCESS1, MB_REVERSAL_SUCCESSFULL, TOP, NULL);
				}
				else {
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_NOK;
	};
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

cleanup:
	if (!terminalConfig_printHasCondition(&transaction) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	net_disconnect();
	printform_PrePrint_Failed(&transaction, 0);
	return ret;
}
CustomerResult cust_Nikookari(void) {
	CustomerResult ret = CUSTOMER_OK;
     Transaction tran_info;
	int bConnect = false;
	unsigned char CustomerRecieptStatus = 0;
	CustomerRecieptStatus = terminalConfig_getCustomerRecieptStatus();



	if (!cust_CheckPrinterPaper()) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}
	if (!ui_getMerchantIdAndTerminalIdFromUser(tran_info.terminalId, tran_info.merchantId, 0x03)) {
		ret = false;
		goto cleanup;
	}
	if (!cust_CheckTransLimit(&tran_info)) {
		ret = CUSTOMER_NOK;
		goto cleanup;
	}

	if (atoi(projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szDefAmount) > 0) {
		strcpy(tran_info.amount, projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].szDefAmount);
	} else {
		if (!ui_GetAmount(tran_info.amount, false)) {
			ret = CUSTOMER_NOK;
			goto cleanup;
		}
	}

	if (!cust_GetPin(false, tran_info.amount)) {
        ret = CUSTOMER_NOK;
		goto cleanup;
    }

	//strcpy(tran_info.szTerminalID,charity[_CharityParentIndex - 1].c[_CharityIndex - 1].szTerminalID);
	//strcpy(tran_info.szMerchantID,charity[_CharityParentIndex - 1].c[_CharityIndex - 1].szMerchantID);
	transaction_saveInLastTransactionFile(&tran_info);

	terminalConfig.reserved[9] = 0x01;
	terminalConfig.reserved[8] = _CharityParentIndex;
	terminalConfig.reserved[7] = _CharityIndex;


	terminalConfig_saveFile();


	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS || terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		bConnect = net_connect();
		if(!bConnect) {
			int result = -1;
			result = cust_ChangeAutoConnectionType(true , 3);
			if(result == -1) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//fixing successful print without amount
	//	printform_PrePrint(&tran_info);
	}
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
	customer_initializeTransaction(&tran_info, isoSale);
	if (!terminalConfig_printHasCondition(&tran_info)) {
		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	}

	//cust_GenerateAndSetRRNForTransaction(&tran_info);

	transaction_send(&tran_info,bConnect);

	customer_checkTransactionResult(&tran_info);
	if (!transaction_isSuccessful(&tran_info)) {
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i = 0;
			for (i = 0; i < 2; i++) {//v.j
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&tran_info, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(IDS_TRANSACTION_RESPONSE, IDS_MERCHANT_REVERSAL_SUCCESS1, MB_REVERSAL_SUCCESSFULL, TOP, NULL);
				} else {					
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					//uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
					timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
					timer_start(&transactionReverseTimer);
				}
			}
		}
		ret = CUSTOMER_NOK;
	}
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}

cleanup:
	if (!terminalConfig_printHasCondition(&tran_info) /*|| terminalConfig_printHasCondition(&transaction) == 2*/) {
		terminalConfig_setCustomerRecieptStatus(CustomerRecieptStatus);
	}
	net_disconnect();
	printform_PrePrint_Failed(&tran_info, 0);
    return ret;
}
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
		MenuFunction ret = MF_EXIT;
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
				if (ret == MF_EXIT)
					goto GoBack;
				break;

			case KBD_KEY2:
				ret = menu_RepTransScroll_Charge(szTerminalID);
				if (ret == MF_EXIT)
					goto GoBack;
				break;

			case KBD_KEY3:
				ret = menu_RepTransScroll_Bill(szTerminalID);
				if (ret == MF_EXIT)
					goto GoBack;
				break;

			case KBD_KEY4:
				ret = menu_RepTransScroll_All(szTerminalID);
				if (ret == MF_EXIT)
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
MenuFunction menu_RepTransScroll_Sale(const char* szTerminalID) {
	if (!_Rep_Trans_Scroll_SaleCount) {
		showMessageBox(IDS_RESPONSE_CODE_TRANSACTION_NOT_FOUND_25_, 0, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MF_EXIT);
	}
    menu_RepTransScroll('S', _Rep_Trans_Scroll_SaleCount, szTerminalID) ;//Sale
	screen_clear() ;
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MF_EXIT) ;
}
MenuFunction menu_RepTransScroll_Charge(const char* szTerminalID) {
	if (!_Rep_Trans_Scroll_ChargeCount) {
		showMessageBox(IDS_RESPONSE_CODE_TRANSACTION_NOT_FOUND_25_, 0, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MF_EXIT);
	}
	menu_RepTransScroll('C', _Rep_Trans_Scroll_ChargeCount, szTerminalID) ;//Charge
	screen_clear() ;
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MF_EXIT) ;
}
MenuFunction menu_RepTransScroll_Bill(const char* szTerminalID) {
	if (!_Rep_Trans_Scroll_BillCount) {
		showMessageBox(IDS_RESPONSE_CODE_TRANSACTION_NOT_FOUND_25_, 0, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MF_EXIT);
	}
    menu_RepTransScroll('B', _Rep_Trans_Scroll_BillCount, szTerminalID) ;//Bill
	screen_clear() ;
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1) ;
	return(MF_EXIT) ;
}
MenuFunction menu_RepTransScroll_All(const char* szTerminalID) {
	if (!_Rep_Trans_Scroll_AllCount) {
		showMessageBox(IDS_RESPONSE_CODE_TRANSACTION_NOT_FOUND_25_, 0, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		screen_clear();
		return(MF_EXIT);
	}
	menu_RepTransScroll('A', _Rep_Trans_Scroll_AllCount, szTerminalID);//All
	screen_clear();
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLUE));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, 1);
	return (MF_EXIT);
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return;
	}

	if (!fileManagement_seekInFile(fileManagement, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(fileManagement, -nLenghtTran, FILE_SEEK_FROM_CURRENT)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
		case isoIsacoFinancial:
		case isoSubsidy:
		{
			if (_Transkind == 'S' || _Transkind == 'A') {
				memset(_szTempTitle, 0, sizeof(_szTempTitle));
				if (_Transkind == 'S') {
					strcpy(_szTempTitle, "\xa2\xfe\xa4\xa1\x20\xa9\xf7\xee\x90\xa4\x97\x20\x96\x91\xfe\x8e\xa5\x9b");
				}
				if (_Transkind == 'A') {
					strcpy(_szTempTitle, "\x28\xa2\xfe\xa4\xa1\x29\x91\xfb\x20\xa9\xf7\xee\x90\xa4\x97\x20\x96\x91\xfe\x8e\xa5\x9b");
				}
				fontManagement_arabic_convertStringToPaxPS(_szTempTitle, strlen(_szTempTitle), 1);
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
					strcpy(_szTempTitle, "\xa6\xa4\x91\xaa\x20\xa9\xf7\xee\x90\xa4\x97\x20\x96\x91\xfe\x8e\xa5\x9b");
				}
				if (_Transkind == 'A') {
					strcpy(_szTempTitle, "\x28\xa6\xa4\x91\xaa\x29\x91\xfb\x20\xa9\xf7\xee\x90\xa4\x97\x20\x96\x91\xfe\x8e\xa5\x9b");
				}
				fontManagement_arabic_convertStringToPaxPS(_szTempTitle, strlen(_szTempTitle), 1);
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
					strcpy(_szTempTitle, "\xad\x93\xec\x20\xa9\xf7\xee\x90\xa4\x97\x20\x96\x91\xfe\x8e\xa5\x9b");
				}
				if (_Transkind == 'A') {
					strcpy(_szTempTitle, "\x28\xad\x93\xec\x29\x91\xfb\x20\xa9\xf7\xee\x90\xa4\x97\x20\x96\x91\xfe\x8e\xa5\x9b");
				}
				fontManagement_arabic_convertStringToPaxPS(_szTempTitle, strlen(_szTempTitle), 1);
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
				strcpy(_szTempTitle, "\x28\x96\xa1\xf8\xa8\x29\x91\xfb\x20\xa9\xf7\xee\x90\xa4\x97\x20\x96\x91\xfe\x8e\xa5\x9b");
				fontManagement_arabic_convertStringToPaxPS(_szTempTitle, strlen(_szTempTitle), 1);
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
				printform_PrintReportDateHeader2(&tran_info, IDS_SHOW_TRANSACTIONS);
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
	strcpy(_szTemp1, "\x3a\xfd\xa4\xfe\xf0\xfe\x95");
	fontManagement_arabic_convertStringToPaxPS(_szTemp1, strlen(_szTemp1), 1);
	sprintf(_szTemp1, "%s %d", _szTemp1, tran_info->traceNumber);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,320 - screen_arabicFont_getStringWidth((unsigned char*)_szTemp1) - 6, 1 * screen_getRowHeight() + 1);

	memset(_szTemp1, 0, sizeof(_szTemp1));
	sprintf(_szTemp1, "(%d / %d)", _TransCount, _Counter);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,6, 1 * screen_getRowHeight() + 1);
					  
	memset(_szTemp1, 0, sizeof(_szTemp1));
	strcpy(_szTemp1, "\x3a\xf6\x91\xf5\xa5");
	fontManagement_arabic_convertStringToPaxPS(_szTemp1, strlen(_szTemp1), 1);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,320 - screen_arabicFont_getStringWidth((unsigned char*)_szTemp1) - 6, 2 * screen_getRowHeight() - 5);

	memset(_szTemp1, 0, sizeof(_szTemp1));
	sprintf(_szTemp1, "%2.2d:%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", tran_info->gregorianDateTime.hour, tran_info->gregorianDateTime.minutes, tran_info->gregorianDateTime.seconds, tran_info->solarDateTime.day, tran_info->solarDateTime.month, tran_info->solarDateTime.year);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,6, 2 * screen_getRowHeight() - 5);
                      
	memset(_szTemp1, 0, sizeof(_szTemp1));
	strcpy(_szTemp1, stringsResource_getCardIssuerBankStringContent(tran_info->track2));
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,320 - screen_arabicFont_getStringWidth((unsigned char*)_szTemp1) - 6, 3 * screen_getRowHeight() - 12);
	memset(_szTemp1, 0, sizeof(_szTemp1));
	strncat(_szTemp1, tran_info->track2 + 12, 4);
	strcat(_szTemp1, " ** ");
	strncat(_szTemp1, tran_info->track2, 6) ;
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)_szTemp1,6, 3 * screen_getRowHeight() - 12);

	memset(_szTemp1, 0, sizeof(_szTemp1));
	strcpy(_szTemp1, "\x3a\x28\xf1\x91\xfe\xa4\x29\xe6\xf3\x93\xf5");
	fontManagement_arabic_convertStringToPaxPS(_szTemp1, strlen(_szTemp1), 1);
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		return false;
	}

	nLenghtTran = sizeof(Transaction);

	pFs = fileManagement_openFile((char *)terminalConfig_getAllTransactionsFileName(szTerminalID));
	if (!pFs) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		ret = false;
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, 0, FILE_SEEK_FROM_END)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
		ret = false;
		goto Cleanup;
	}

	if (!fileManagement_seekInFile(pFs, -nLenghtTran, FILE_SEEK_FROM_CURRENT)) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
		case isoIsacoFinancial:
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
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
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
void parse_Gas_Movaze(char* data, int len, GAS_MOVAZE* out) {
	char temp[20];
	char* ptr = data;
	int t = 0;
	data[len] = '|';

	memset(out, 0, sizeof(out));
	ptr += read_delimilator(ptr, temp, '|', 0) + 1;
	out->count = atoi(temp);

	for (; t < out->count && t < GAS_MOVAZE_MAX; ++t) {
		ptr += read_delimilator(ptr, out->items[t].name, '*', 0) + 1;
		ptr += read_delimilator(ptr, out->items[t].id, '|', 0) + 1;
	}
}
void parse_Gas_Silandr(char* data, int len, GAS_SILANDR * out) {
	char temp[20];
	char* ptr = data;
	int t = 0;
	data[len] = '|';

	memset(out, 0, sizeof(out));
	ptr += read_delimilator(ptr, temp, '|', 0) + 1;
	out->count = atoi(temp);

	for (; t < out->count && t < GAS_SILANDR_MAX; ++t) {
		ptr += read_delimilator(ptr, out->items[t].kg, '*', 0) + 1;
		ptr += read_delimilator(ptr, out->items[t].id, '*', 0) + 1;
		ptr += read_delimilator(ptr, out->items[t].amount, '|', 0) + 1;
	}

}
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

ConnectionConfig getConnectionConfig() {

	ConnectionConfig connectionConfig;

	switch (terminalConfig_getConnectionType()) {
	case CONNECTION_TYPE_GPRS:
	{
		strcpy(connectionConfig.netSetting.gprs.hostIP, terminalConfig.netSetting.gprs.hostIP);
		connectionConfig.netSetting.gprs.hostPort = terminalConfig.netSetting.gprs.hostPort;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		strcpy(connectionConfig.netSetting.hdlc.telephoneNumber1, terminalConfig.netSetting.hdlc.telephoneNumber1);
		strcpy(connectionConfig.netSetting.hdlc.telephoneNumber2, terminalConfig.netSetting.hdlc.telephoneNumber2);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		strcpy(connectionConfig.netSetting.lan.hostIP, terminalConfig.netSetting.lan.hostIP);
		connectionConfig.netSetting.lan.hostPort = terminalConfig.netSetting.lan.hostPort;
	}
	break;
	case CONNECTION_TYPE_WIFI:
	{
		strcpy(connectionConfig.netSetting.wifi.localIP, terminalConfig.netSetting.wifi.localIP);
		connectionConfig.netSetting.wifi.localPort = terminalConfig.netSetting.wifi.localPort;
	}
	break;
	default:
		break;
	}
	strcpy(connectionConfig.saleAndBalancetpdu, getSaleAndBalanceTpdu());
	return connectionConfig;
}
void setConnectionConfig(ConnectionConfig connectionConfig) {

	switch (terminalConfig_getConnectionType())
	{
	case CONNECTION_TYPE_GPRS:
	case CONNECTION_TYPE_WIFI:
	{
		strcpy(terminalConfig.netSetting.gprs.hostIP, connectionConfig.netSetting.gprs.hostIP);
		terminalConfig.netSetting.gprs.hostPort = connectionConfig.netSetting.gprs.hostPort;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, connectionConfig.netSetting.hdlc.telephoneNumber1);
		strcpy(terminalConfig.netSetting.hdlc.telephoneNumber2, connectionConfig.netSetting.hdlc.telephoneNumber2);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		strcpy(terminalConfig.netSetting.lan.hostIP, connectionConfig.netSetting.lan.hostIP);
		terminalConfig.netSetting.lan.hostPort = connectionConfig.netSetting.lan.hostPort;
	}
	break;
	//case CONNECTION_TYPE_WIFI:
	//{
	//	strcpy(terminalConfig.netSetting.wifi.localIP, connectionConfig.netSetting.wifi.localIP);
	//	terminalConfig.netSetting.wifi.localPort = connectionConfig.netSetting.wifi.localPort;
	//}
	//break;
	default:{}
		break;
	}
	setSaleAndBalanceTpdu(connectionConfig.saleAndBalancetpdu);
}

TestUnitConfig getDefaultConfig()  {

	TestUnitConfig defualtConfig;
	strcpy(defualtConfig.terminalId, terminalConfig_getMainTerminalId());
	strcpy(defualtConfig.merchantId, terminalConfig_getMainMerchantId());
	strcpy(defualtConfig.merchantName, terminalConfig_getMainMerchantName());
	strcpy(defualtConfig.merchantPhoneNumber, terminalConfig_getMainMerchantPhoneNumber());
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

	stringsResource_getStringContent(IDS_TEST_UNIT_PURCHASE);

	strcpy(testUnitConfig.amount,"1000" );
	strcpy(testUnitConfig.terminalId, "05488808");
	strcpy(testUnitConfig.merchantId, "000000000762836");
	strcpy(testUnitConfig.merchantName, "\x96\x90\xa4\xfe\xf5\xe3\x97\x20\xf8\x20\xfd\xa4\x90\xa2\xfa\xf0\xf7");//IDS_TEST_UNIT_PURCHASE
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
	GetTermInfo(terminalInformation);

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
	//	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_DIALING_DATA1, IDS_COM_DIALING_DATA2);
	//	while (modemChk == 0x0a) {
	//		modemChk = ModemCheck();
	////	communicationPort_usb_integer_sendAsHexaDecimal("modemchk: ", modemChk, "");
	//	}
	//	screen_clear();
	//}
	if (!net_preconnect(true)) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
			showMessageBox(IDS_MENU2_CAN_NOT_CONNECT, 0, MB_WARRNING, TOP, NULL);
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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
		}
		net_postDisconnect();
		return false;
	}
	else {
		return true;
	}
}
CustomerResult testUnit_purchase(bool bWID, bool bPcPos) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER	
	communicationPort_usb_string_send("testUnit_purchase() 1", "", "");
	communicationPort_usb_int_sendAsDecimal("testUnit_purchase() 2, bWID: ", bWID, "");
	communicationPort_usb_int_sendAsDecimal("testUnit_purchase() 3, bPcPos: ", bPcPos, "");
#endif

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
			uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_THERE_IS_NO_PAPER, IDS_INSERT_THE_ROLL_OF_PAPER);
		break;
	}
	//----------------------------------------------------------------------------------------------------------------
#ifdef DEBUG_LEVEL_ON_CUSTOMER	

	communicationPort_usb_string_send("testUnit_purchase() 4, transaction.terminalId: ", transaction.terminalId, "");
	communicationPort_usb_string_send("testUnit_purchase() 5, transaction.merchantId: ", transaction.merchantId, "");

#endif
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
		showMessageBox(IDS_INVALID_SALEID, 0, MB_WARRNING, TOP, NULL);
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
	if (bPcPos) {
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC
			||
			terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {

			bConnect = net_connect();
			if (!bConnect) {
				ret = CUSTOMER_NOK;
				goto cleanup;
			}
		}
	}
	//----------------------------------------------------------------------------------------------------------------
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {//if (terminalConfig.reserved[18] == 0x00) {
	//	printform_PrePrint(&transaction);
	}

	//strcpy(tran_info.szTerminalID,terminalConfig.terminal1Id);
	//strcpy(tran_info.szMerchantID,terminalConfig.merchant1Id);
	//transaction_saveInLastTransactionFile(&transaction);


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_DOING_TRANSACTION_1, IDS_DOING_TRANSACTION_2);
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
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_DOING1, IDS_MERCHANT_REVERSAL_DOING2);
				if (transaction_correctionOfFinancial_send(&transaction, false, true)) {
					transaction_setOkLastTransaction();
					showMessageBox(IDS_MERCHANT_REVERSAL_SUCCESS1, 0, MB_SUCCESSFULL, TOP, NULL);
				}
				else {
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_MERCHANT_REVERSAL_NOT_DONE, IDS_RESPONSE_CODE_TRANSACTION_NOT_DONE_SUCCESSFUL_93_90_2);
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MERCHANT_REVERSAL_NOT_DONE);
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


