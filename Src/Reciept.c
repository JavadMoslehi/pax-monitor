#include "../Inc/Reciept.h"
//=============================================================================================================
#include "../Inc/ECR.h"
#include <arabic_farsi_api.h>
//#include "../Inc/cnv_chr.h"
#include "../Inc/FontManagement.h"




int prePrintFlag = false;
bool repscroll_HeaderMustPrint = false ;
extern bool i_ECR_Falg;

extern TAuth_Data gsAuth_Data;

void reciept_paper_printSignalStrength() {
	unsigned char signal = 5;
	//int wifiSignal;
	char Result[64];

	strcpy(Result, stringsResource_getStringContent(IDS_CONNECTION_STRENGTH));
	switch (terminalConfig_getConnectionType())
	{
	case CONNECTION_TYPE_GPRS:

		WlGetSignal(&signal);
		switch (signal)
		{
		case 0x00:
			strcat(Result, "5");
			printer_PrintLine(Result, 'C');
			break;
		case 0x01:
			strcat(Result, "4");
			printer_PrintLine(Result, 'C');
			break;
		case 0x02:
			strcat(Result,"3");
			printer_PrintLine(Result, 'C');
			break;
		case 0x03:
			strcat(Result,"2");
			printer_PrintLine(Result, 'C');
			break;
		case 0x04:
			strcat(Result, "1");
			printer_PrintLine(Result, 'C');
			break;
		case 0x05:
			strcat(Result, "0");
			printer_PrintLine(Result, 'C');
			break;
		default:
			break;
		}
		break;

	//case CONNECTION_TYPE_WIFI:
	//	wifiSignal=WifiCheck(NULL);
	//	switch (wifiSignal)
	//	{
	//	case 1:
	//		strcat(Result, "1");
	//		printer_PrintLine(Result, 'C');
	//		break;
	//	case 2:
	//		strcat(Result, "2");
	//		printer_PrintLine(Result, 'C');
	//		break;
	//	case 3:
	//		strcat(Result, "3");
	//		printer_PrintLine(Result, 'C');
	//		break;
	//	default:
	//		break;
	//	}

	//	break;
	default:
		break;
	}


}
void reciept_paper_printBatteryStatus(void){

	char BatteryLevel[64];
	unsigned char batteryStatus;

	strcpy(BatteryLevel, stringsResource_getStringContent(IDS_BATTERY_LEVEL));
	batteryStatus = BatteryCheck();
	switch (batteryStatus)
	{
	case 0:
		strcat(BatteryLevel, stringsResource_getStringContent(IDS_ERR1_LOW_BATTERY1));
		strcat(BatteryLevel, stringsResource_getStringContent(IDS_ERR1_LOW_BATTERY2));
		printer_PrintLine(BatteryLevel, 'C');
		break;
	case 1:
		strcat(BatteryLevel, "%25");
		printer_PrintLine(BatteryLevel, 'C');
		break;
	case 2:
		strcat(BatteryLevel, "%50");
		printer_PrintLine(BatteryLevel, 'C');
		break;
	case 3:
		strcat(BatteryLevel, "%75");
		printer_PrintLine(BatteryLevel, 'C');
		break;
	case 4:
	case 6:
		strcat(BatteryLevel, "%100");
		printer_PrintLine(BatteryLevel, 'C');
		break;
	case 5:
		strcat(BatteryLevel, stringsResource_getStringContent(IDS_BATTERY_IS_CHARGING));
		printer_PrintLine(BatteryLevel, 'C');
		break;
	default:
		break;
	}


}
void reciept_paper_printConnectionType(void) {
	char conectionType[128];

	strcpy(conectionType, stringsResource_getStringContent(IDS_CONNECT_WITH));
	switch (terminalConfig_getConnectionType())
	{
	case CONNECTION_TYPE_GPRS:

		strcat(conectionType, stringsResource_getStringContent(IDS_MENU2_CONNECTION_TYPE_GPRS));
		printer_PrintLine(conectionType, 'C');
		break;
	case CONNECTION_TYPE_HDLC:
		strcat(conectionType, stringsResource_getStringContent(IDS_MENU2_CONNECTION_TYPE_MODEM));
		printer_PrintLine(conectionType, 'C');
		break;
	case CONNECTION_TYPE_LAN:
		strcat(conectionType, stringsResource_getStringContent(IDS_MENU2_CONNECTION_TYPE_LAN));
		//strcat(conectionType, stringsResource_getStringContent(IDS_MENU2_CONNECTION_TYPE_LAN2));
		printer_PrintLine(conectionType, 'C');
		break;
	case CONNECTION_TYPE_WIFI:
		strcat(conectionType, stringsResource_getStringContent(IDS_MENU2_CONNECTION_TYPE_WIFI));
		printer_PrintLine(conectionType, 'C');
		break;
	default:
		break;
	}
}
void reciept_paper_printPinRequirement(Transaction*thisTransaction) {
	uint8_t buffer[128] = { 0 };
	if (transaction_isKahroba(thisTransaction)) {
		strcpy(buffer, stringsResource_getStringContent(IDS_TRANSACTION));
		strcat(buffer, " ");
		strcat(buffer, stringsResource_getStringContent(IDS_CONTACTLESS));
		strcat(buffer, " ");
		if (transaction_kahroba_getPinRequirement(thisTransaction)) {
		strcat(buffer, stringsResource_getStringContent(IDS_WITH_PIN));
		}
		else {
			strcat(buffer, stringsResource_getStringContent(IDS_WITHOUT_PIN));
		}
	}
	else {
		strcpy(buffer, stringsResource_getStringContent(IDS_TRANSACTION));
		strcat(buffer, " ");
		strcat(buffer, stringsResource_getStringContent(IDS_MAGNETIC));
		strcat(buffer, " ");
			strcat(buffer, stringsResource_getStringContent(IDS_WITH_PIN));
	}


	
	printer_PrintLine(buffer, 'C');
}

void reciept_paper_printPiccStatus(int PiccStatus) {
	char PiccResult[64];
	
	strcpy(PiccResult, stringsResource_getStringContent(IDS_PICC_TEST));
	switch (PiccStatus)
	{
	case PICC_OK:
		strcat(PiccResult, stringsResource_getStringContent(IDS_PICC_DETECTED));
		printer_PrintLine(PiccResult, 'C');
		break;
	case PICC_NOT_OK:
		strcat(PiccResult, stringsResource_getStringContent(IDS_PICC_NOT_DETECTED));
		printer_PrintLine(PiccResult, 'C');
		break;
	case PICC_CANCELED:
		strcat(PiccResult, stringsResource_getStringContent(IDS_PICC_CANCELED));
		printer_PrintLine(PiccResult, 'C');
		break;
	case PICC_NOT_EXIST:
		strcat(PiccResult, stringsResource_getStringContent(IDS_PICC_NOT_EXIST));
		printer_PrintLine(PiccResult, 'C');
		break;
	default:
		break;
	}
}

int print_InitFont(void) {
	int id = -1;

	id = ArFontOpen((uchar*)"PRNFONT.FONT");
	fontManagement_arabic_selectPrinterFont(id, 1);
	printer_arabic_setLeftIndent(0);
	printer_arabic_setRightIndent(0);
	printer_arabic_setFontWidth(0);
	printer_arabic_setFontHeight(0);
	printer_arabic_setLineSpacing(0);;
	screen_arabicFont_setAlign(1);

	return 1;
}

bool printform_printForce(bool bUI, bool bFeed) {
	int bRet = false;
	unsigned char result = 0;
	print_InitFont();
	while (!bRet) {
		if (bUI) {
			ui_ShowPickYourReceiptUp();
		}
		if (bFeed) {
			printer_feedPaper();
			bFeed = false;
		}
		bRet = printer_flush(&result);
		if (!bRet) {
			switch (result) {
			case 0x02:
				if (!uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_OUTOFPAPER, IDS_TRYAGAIN)) {
					PrnInit();
					return bRet;
				}
				break;
			case 0x08:
				if (!uiShowDialog(DIALOG_PLS_WAIT, 2, IDS_PRINTER_IS_OVERHEATED, IDS_PLEASE_WAIT)) {
					PrnInit();
					return bRet;
				}
				break;
			default:
				if (!uiShowDialog(DIALOG_CANCEL_OK, 2, IDS_PRINT_HAS_ERROR, IDS_TRYAGAIN)) {
					PrnInit();
					return bRet;
				}
				break;
			}
		}
	}
	PrnInit();
	return bRet;
}
void reciept_paper_printFactorNumberAndServiceCode(const Transaction* pti) {
	char buffer[100];
	int err = 0;

	memset(buffer, 0, sizeof(buffer));
	if (strlen(pti->isaco.factorNumber) > 0 && strlen(pti->isaco.serviceCode)) {
		sprintf(buffer, "%s/%s", pti->isaco.factorNumber, pti->isaco.serviceCode);
		printform_PrintField(IDS_FACTOR_NUMBER_SLASH_SERVICE_CODE, buffer);
	}
}
void reciept_paper_printSubsidyAmount( Transaction* thisTransaction) {
	unsigned long long totalAmountPayment = string_convertStringAsDecimalBaseToUnsignedLongLong(thisTransaction->amount);
	unsigned long long sayeCreditAmountPayment = 0;
	unsigned long long discountAmount = 0;
	unsigned long long customerAmountPayment = 0;
	//=============================================================================================================
	TagCurrencyTypeAmount outputSubsidyDataArray[20] = { 0 };
	int outputSubsidyDataArrayLength = 0;
	tagCurrencyTypeAmount_parseHexStringToTagCurrencyTypeAmountArray(outputSubsidyDataArray, &outputSubsidyDataArrayLength, thisTransaction->field63,"KH26");
	int i;
	for (i = 0; i < outputSubsidyDataArrayLength; i++) {
		char tag[4 + 1] = { 0 };
		char amount[12 + 1] = { 0 };
		tagCurrencyTypeAmount_getTag(&outputSubsidyDataArray[i], tag);
		//=========================================================================================================================
		if (string_compare(tag, "0043") == 0) {
	tagCurrencyTypeAmount_getAmount(&outputSubsidyDataArray[i], amount);
			sayeCreditAmountPayment = string_convertStringAsDecimalBaseToUnsignedLongLong(amount);
			break;
		}
		//=========================================================================================================================
		if (string_compare(tag, "0044") == 0) {
			tagCurrencyTypeAmount_getAmount(&outputSubsidyDataArray[i], amount);
			discountAmount = string_convertStringAsDecimalBaseToUnsignedLongLong(amount);
			break;
		}
		//=========================================================================================================================
	}
	//=============================================================================================================
	customerAmountPayment = totalAmountPayment - sayeCreditAmountPayment;
	//=============================================================================================================
	char stringOfTotalAmountPayment[12 + 1] = { 0 };
	char stringOfSayeCreditAmountPayment[12 + 1] = { 0 };
	char stringOfDiscountAmount[12 + 1] = { 0 };
	char stringOfCustomerAmountPayment[12 + 1] = { 0 };
	//=============================================================================================================
	unsignedLongLong_convertToDecimalString(stringOfTotalAmountPayment, totalAmountPayment);
	unsignedLongLong_convertToDecimalString(stringOfSayeCreditAmountPayment, sayeCreditAmountPayment);
	unsignedLongLong_convertToDecimalString(stringOfDiscountAmount, discountAmount);
	unsignedLongLong_convertToDecimalString(stringOfCustomerAmountPayment, customerAmountPayment);
	//=============================================================================================================
	terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF);
	//=============================================================================================================
	printform_PrintAmount(IDS_TOTAL_AMOUNT, stringOfTotalAmountPayment, 1);
	printform_PrintAmount(IDS_DEDUCTION_FROM_SUBSIDY_CREDIT, stringOfSayeCreditAmountPayment, 1);
	if (discountAmount != 0) {
		printform_PrintAmount(IDS_DISCOUNT, stringOfDiscountAmount, 1);
	}
	printform_PrintAmount(IDS_YOUR_PAYMENT, stringOfCustomerAmountPayment, 1);
	//=============================================================================================================
	terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);
	//=============================================================================================================
}
void reciept_paper_printKishLoverSecondMarketAmount( Transaction* thisTransaction) {
	terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF);
	//=============================================================================================================
	bool customerCreditStatus = false;
	char customerCreditAmount[12 + 1] = { 0 };
	pv_readParam3(thisTransaction->field48, 4, customerCreditAmount, '|');
	
	if (strcmp(customerCreditAmount, "0") == 0) {
		customerCreditStatus = false;
	}
	else {
		customerCreditStatus = true;
	}
	
	//=============================================================================================================
	char deductedAmount[12 + 1] = { 0 };
	pv_readParam3(thisTransaction->field48, 6, deductedAmount, '|');
	//=============================================================================================================
	char usedCredit[12 + 1] = { 0 };
	pv_readParam3(thisTransaction->field48, 7, usedCredit, '|');
	unsigned long long usedCreditValue = string_convertStringAsDecimalBaseToUnsignedLongLong(usedCredit);
	//=============================================================================================================
	char remainingCredit[12 + 1] = { 0 };
	pv_readParam3(thisTransaction->field48, 8, remainingCredit, '|');
	//=============================================================================================================
	char totalAmount[12 + 1] = { 0 };
	if (usedCreditValue != 0) {
		common_AddAmounts(deductedAmount, usedCredit, totalAmount);
	}
	unsigned long long totalAmountValue = string_convertStringAsDecimalBaseToUnsignedLongLong(totalAmount);

	//=============================================================================================================
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("deductedAmount: ", deductedAmount, "");
	communicationPort_usb_string_send("usedCredit: ", usedCredit, "");
	communicationPort_usb_string_send("remainingCredit: ", remainingCredit, "");
	communicationPort_usb_string_send("totalAmount: ", totalAmount, "");
#endif
	//=============================================================================================================

	//=============================================================================================================
	if (customerCreditStatus == true) {
		if (totalAmountValue!=0) {
			printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, totalAmount, 1);
		}
		if (strcmp(deductedAmount, "0") != 0) {
			printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, deductedAmount, 1);
		}
		if (strcmp(usedCredit, "0") != 0) {
			printform_PrintAmount(IDS_USED_CREDIT, usedCredit, 1);
		}
		if (strcmp(remainingCredit, "0") != 0) {
			printform_PrintAmount(IDS_REMAINING_CREDIT, remainingCredit, 1);
		}
	}
	else {
		if (strcmp(deductedAmount, "0") != 0) {
			printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, deductedAmount, 1);
		}
	}
	//=============================================================================================================
	terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);

}
void reciept_paper_printAmountOfBalanceInquiryWithField63( Transaction* thisTransaction) {
	unsigned char highlightStatus;
	unsigned long long realBalance = string_convertStringAsDecimalBaseToUnsignedLongLong(thisTransaction->amount);
	unsigned long long accessableBalance = 0;
	//=============================================================================================================
	TagCurrencyTypeAmount tagCurrencyTypeAmountArray[20] = { 0 };
	int outputTagCurrencyTypeAmountArrayLength = 0;
	tagCurrencyTypeAmount_parseHexStringToTagCurrencyTypeAmountArray(tagCurrencyTypeAmountArray, &outputTagCurrencyTypeAmountArrayLength,thisTransaction->field63,"KH26");
	int i;
	for (i = 0; i < outputTagCurrencyTypeAmountArrayLength; i++) {
		char tag[4 + 1] = { 0 };
		char amount[12 + 1] = { 0 };
		DEBUG(tag);
		DEBUG(amount);
		tagCurrencyTypeAmount_getTag(&tagCurrencyTypeAmountArray[i], tag);
		//=========================================================================================================================
		if (string_compare(tag, "0002") == 0) {
			tagCurrencyTypeAmount_getAmount(&tagCurrencyTypeAmountArray[i], amount);
			accessableBalance = string_convertStringAsDecimalBaseToUnsignedLongLong(amount);
		}
		//=========================================================================================================================
		if (string_compare(tag, "0001") == 0) {
			tagCurrencyTypeAmount_getAmount(&tagCurrencyTypeAmountArray[i], amount);
			realBalance = string_convertStringAsDecimalBaseToUnsignedLongLong(amount);
		}
		//=========================================================================================================================
	}
	if (realBalance == 0 || accessableBalance == 0) {
		printform_PrintAmount(IDS_PRINT_BALANCE, thisTransaction->balance, 2);
	}
	else {


		//=============================================================================================================================
		char stringOfRealBalance[12 + 1] = { 0 };
		char stringOfAccessableBalance[12 + 1] = { 0 };
		//=============================================================================================================================
		unsignedLongLong_convertToDecimalString(stringOfRealBalance, realBalance);
		unsignedLongLong_convertToDecimalString(stringOfAccessableBalance, accessableBalance);
		//=============================================================================================================================
		highlightStatus = terminalConfig_getPaperRecieptHighLightStatus();
		terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);
		//=============================================================================================================================


		printform_PrintAmount(IDS_REAL_BALANCE, stringOfRealBalance, 1);
		printform_PrintAmount(IDS_ACCESSABLE_BALANCE, stringOfAccessableBalance, 1);

		//=============================================================================================================================
		terminalConfig_setPaperRecieptHighLightStatus(highlightStatus);
		//=============================================================================================================================
	}
}
void reciept_paper_printRrnAndTraceNumber(const Transaction* pti) {
	char buffer[100] = { 0 };
	//int err = pti->CommunicationError;
	int err = 0;

	if (strlen(pti->referenceNumber) > 0) {
		int i = 0;
		char refTemp[13] = { 0 };
		strcpy(refTemp, pti->referenceNumber);
		while (refTemp[i] == '0') {
			i++;
			if (i == strlen(refTemp) || i == 13) {
				err = -1;
				break;
			}
		}
	}
	else
		err = -1;

	if (err != 0) {
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "%d", pti->traceNumber);
		printform_PrintField(IDS_MENU_TRACE, buffer);
	}
	else {
		if (terminalConfig.twoLineStatus == 0x00) {
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "%d / %s", pti->traceNumber, pti->referenceNumber);
			printform_PrintField(IDS_TRACE_NUMBER, buffer);
		}
		else if (terminalConfig.twoLineStatus == 0x01) {
			printform_PrintField(IDS_MENU_REFNO, (char *)pti->referenceNumber);
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "%d", pti->traceNumber);
			printform_PrintField(IDS_MENU_TRACE, buffer);
		}
	}
}
void printform_printCurrentDateTime() {
	char buffer[256];
	char szTime[64];
	char szDate[64];
	int len;
	int len2;
	int len3;


	//char buffTime[32];
	//char buffDate[128];
	//char tmp[3] = { 0 };



	DateTime gregorianDateTime;
	DateTime persianDateTime;

	

	memset(&gregorianDateTime, 0, sizeof(gregorianDateTime));
	memset(&persianDateTime, 0, sizeof(persianDateTime));

	terminal_getDateTime(&gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&persianDateTime, &gregorianDateTime);
	//sprintf(buffDate, "%2.2d/%2.2d/%4.4d", persianDateTime.Day, persianDateTime.Month, persianDateTime.Year);
	//sprintf(buffTime, "%2.2d:%2.2d", gregorianDateTime.Hour, gregorianDateTime.Minute);

	//sprintf(szTime, "%2.2d:%2.2d", gregorianDateTime.hour, gregorianDateTime.minutes);
	sprintf(szTime, "%2.2d:%2.2d:%2.2d", gregorianDateTime.hour, gregorianDateTime.minutes, gregorianDateTime.seconds);
	sprintf(szDate, "%2.2d/%2.2d/%4.4d", persianDateTime.day, persianDateTime.month, persianDateTime.year);
	len =  printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szDate);
	len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szTime);
	len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)"\x20");

	strcpy(buffer, szDate);
	while (len + len2 + len3 < 380) {
		strcat(buffer, "\x20");
		len += len3;
	}
	strcat(buffer, szTime);

	printer_PrintLine(buffer, 'C');
}
void reciept_paper_printDateTime(const Transaction* pti) {
	char buffer[256];
	char time[64];
	char date[64];
	int len1;
	int len2;
	int len3;

	sprintf(time, "%2.2d:%2.2d:%2.2d", pti->gregorianDateTime.hour, pti->gregorianDateTime.minutes, pti->gregorianDateTime.seconds);
	sprintf(date, "%2.2d/%2.2d/%4.4d", pti->solarDateTime.day, pti->solarDateTime.month, pti->solarDateTime.year);
	len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)date);
	len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)time);
	len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)"\x20");

	strcpy(buffer, date);
	while (len1 + len2 + len3 < 380) {
		strcat(buffer, "\x20");
		len1 += len3;
	}
	strcat(buffer, time);
	printer_PrintLine(buffer, 'C');
}
void printform_PrintCurrentDateTime(void) {
	char buffer[256];
	char szTime[64];
	char szDate[64];
	int len1;
	int len2;
	int len3;



	DateTime gregorianDataTime;
	DateTime solarDateTime;

	terminal_getDateTime(&gregorianDataTime);
	dateTime_convertDateFromGregorianToPersian(&solarDateTime, &gregorianDataTime);

	sprintf(szTime, "%2.2d:%2.2d:%2.2d", gregorianDataTime.hour, gregorianDataTime.minutes, gregorianDataTime.seconds);
	sprintf(szDate, "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year);
	len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szDate);
	len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szTime);
	len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)"\x20");

	strcpy(buffer, szDate);
	while (len1 + len2 + len3 < 380) {
		strcat(buffer, "\x20");
		len1 += len3;
	}
	strcat(buffer, szTime);

	printer_PrintLine(buffer, 'C');
}
void printform_PrintLineResource(int szText, char Align) {
	printer_PrintLine(stringsResource_getStringContent(szText), Align);
}
void printform_PrintSolidLine(void) {
	char szLine[50];
	memset(szLine, '-', 50);
	szLine[printer_getLengthWidth()] = '\0';
	printer_PrintLine(szLine, 'C');
}
void printform_PrintField2(int nFieldName, char *szData) {
    char szText[50] = {0};
    char szSpace[50] = {0};
    int nFieldNameLength, nDataLength;
    char *szFieldName = nFieldName != -1 ? stringsResource_getStringContent(nFieldName) : "";
    char cColon = nFieldName == -1 ? ' ' : ':';
    nFieldNameLength = strlen(szFieldName);
	nDataLength = strlen(szData);
    if ((nFieldNameLength + nDataLength + 1) > printer_getLengthWidth()) {
        printform_PrintField(nFieldName, "");
        printform_PrintField(-1, szData);
    } else if ((nFieldNameLength + nDataLength + 1) == printer_getLengthWidth()) {
		sprintf(szText, "%s%c%s", szFieldName, cColon, szData);
        printer_PrintLine(szText, 'R');
	} else {
        memset(szSpace, ' ', printer_getLengthWidth() - (nFieldNameLength + nDataLength + 1));
        sprintf(szText, "%s%c%s%s", szFieldName, cColon, szSpace, szData);
        printer_PrintLine(szText, 'R');
    }
}
void printform_PrintField(int nFieldName, char *szData) {
    char szText[256] = {0};
	char buffer[64];
    int nFieldNameLength, nDataLength, nSpaceLen;

	char *szFieldName = nFieldName != -1 ? stringsResource_getStringContent(nFieldName) : "";

	sprintf(buffer, "%s:", szFieldName);
	nFieldNameLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)buffer);
	nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)szData);
	nSpaceLen = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)"\x20");

	strcpy(szText, buffer);

	while (nFieldNameLength + nDataLength + nSpaceLen < 380) {
		strcat(szText, "\x20");
		nFieldNameLength += nSpaceLen;
	}
	strcat(szText, szData);

	printer_PrintLine(szText, 'R');
}
void printform_PrintFieldReverse(int nFieldName, char *szData) {
	char szText[256] = { 0 };
	char buffer[64];
	int nFieldNameLength, nDataLength, nSpaceLen;

	char *szFieldName = nFieldName != -1 ? stringsResource_getStringContent(nFieldName) : "";

	sprintf(buffer, "%s:", szFieldName);
	nFieldNameLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)buffer);
	nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)szData);
	nSpaceLen = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)"\x20");

	strcpy(szText, buffer);

	while (nFieldNameLength + nDataLength + nSpaceLen < 370) {
		strcat(szText, "\x20");
		nFieldNameLength += nSpaceLen;
	}
	strcat(szText, szData);

	printer_PrintLineRev(szText);
}
void strPadWithSpace(char* io_lpszText, WORD i_wLen) {
	char tmp[32] = { 0 };
	int len = strlen(io_lpszText);
	if ((len >= i_wLen) || (i_wLen == 0))
		return;
	memset(tmp, ' ', i_wLen);
	memcpy(tmp + (i_wLen - len), io_lpszText, len);
	tmp[i_wLen] = 0;
	strcpy(io_lpszText, tmp);
}
void printform_PrintHeader(const char* szTerminalID) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("printform_PrintHeader()", "", "");
#endif
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };

	int nField = -1;


	switch ((terminalConfig_getSubLengthBusinessId() > 0)) {
	case true:
	{
		//if (strcmp(terminalConfig.terminal1Id, szTerminalID)
		//	&&
		//	strcmp(terminalConfig.voucherId, szTerminalID)) {
		//	strcpy(buffer, terminalConfig.merchant1Name);
		//	fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		//	printer_PrintLine(buffer, 'C');
		//}


		strcpy(tmp2, terminalConfig_getMerchantName(szTerminalID));
		strTrimSpace(tmp2);
		fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);
		if (*terminalConfig_getMerchantPhoneNumber(szTerminalID)) {
			strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(szTerminalID));
			strTrimSpace(tmp1);
			fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);
			if ((strlen(tmp2) + strlen(tmp1)) < 30) {
				sprintf(buffer, "%s-%s", tmp2, tmp1);
			}
			else {
				sprintf(buffer, "%s", tmp2);
				//sprintf(buffer, "%s-%s", tmp2  + (30 - strlen(tmp1) - strlen("-")), tmp1);
			}
		}
		else {
			//sprintf(buffer, "%s", tmp2);

			char temporary[100] = { 0 };
			
			strcpy(temporary, terminalConfig_getMainMerchantPhoneNumber());
			strTrimSpace(temporary);
			fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);




			if ((strlen(tmp2) + strlen(temporary)) < 30) {
				sprintf(buffer, "%s-%s", tmp2, temporary);
			}
			else {
				sprintf(buffer, "%s", tmp2);
				//sprintf(buffer, "%s-%s", tmp2  + (30 - strlen(tmp1) - strlen("-")), tmp1);
			}
		}
		//=========================================================================================================================
		printer_PrintLine(buffer, 'C');
		//=========================================================================================================================
		if (*terminalConfig_getMerchantPhoneNumber(szTerminalID)) {
			if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
				strcpy(buffer, terminalConfig_getMerchantPhoneNumber(szTerminalID));
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
				nField = IDS_PRINT_MERCHANT_PHONE;
			}
		}
		else if (*terminalConfig_getMerchantPostalCode(szTerminalID)) {
			strcpy(buffer, terminalConfig_getMerchantPostalCode(szTerminalID));
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
			nField = IDS_PRINT_MERCHANT_ZIP;
		}
		//else if (*terminalConfig_getMerchantAdderss(szTerminalID)) {
		//	strcpy(buffer, terminalConfig_getMerchantAdderss(szTerminalID));
		//	fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		//	nField = IDS_PRINT_MERCHANT_ADDRESS;
		//}
		if (nField != -1) {
			printform_PrintField(nField, buffer);
		}
	}
	break;
	case false:
	{
		if (strcmp(terminalConfig_getMainTerminalId(), szTerminalID)
			&&
			strcmp(terminalConfig_getChargeTerminalId(), szTerminalID)) {
			strcpy(buffer, terminalConfig_getMainMerchantName());
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
			printer_PrintLine(buffer, 'C');
		}

		strcpy(tmp2, terminalConfig_getMerchantName(szTerminalID));
		strTrimSpace(tmp2);
		fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

		if (*terminalConfig_getMerchantPhoneNumber(szTerminalID)) {
			strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(szTerminalID));
			strTrimSpace(tmp1);
			fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);
			if ((strlen(tmp2) + strlen(tmp1)) < 30) {
				sprintf(buffer, "%s-%s", tmp2, tmp1);
			}
			else {
				sprintf(buffer, "%s", tmp2);
			}
		}
		else {
			sprintf(buffer, "%s", tmp2);
		}

		//strcpy(tmp1, terminalConfig.merchant1TelePhoneNumber);
		//strTrimSpace(tmp1);
		//fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

		//=========================================================================================================================
		printer_PrintLine(buffer, 'C');
		//=========================================================================================================================
		if (*terminalConfig_getMerchantPhoneNumber(szTerminalID)) {
			if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
				strcpy(buffer, terminalConfig_getMerchantPhoneNumber(szTerminalID));
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
				nField = IDS_PRINT_MERCHANT_PHONE;
			}
		}
		else if (*terminalConfig_getMerchantPostalCode(szTerminalID)) {
			strcpy(buffer, terminalConfig_getMerchantPostalCode(szTerminalID));
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
			nField = IDS_PRINT_MERCHANT_ZIP;
		}
		else if (*terminalConfig_getMerchantAdderss(szTerminalID)) {
			strcpy(buffer, terminalConfig_getMerchantAdderss(szTerminalID));
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
			nField = IDS_PRINT_MERCHANT_ADDRESS;
		}
		if (nField != -1) {
			printform_PrintField(nField, buffer);
		}
	}
	break;
	}
}

void printer_PrintTransactionTitle(char* szText) {
	switch (terminalConfig_getPaperRecieptHighLightStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_PrintLineRev(szText);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printer_PrintLine(szText, 'C');
		break;
	}
}
void reciept_paper_printTerminalId(Transaction* pti) {
	char szTermId[64] = { 0 };
	char szTemp[64] = { 0 };
	short nShift = pti->nShift;

	if (pti)
		strcpy(szTermId, pti->terminalId);
	else
		strcpy(szTermId, terminalConfig_getMainTerminalId());

	strcpy(szTemp, szTermId);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	if (terminalConfig_getShiftPrintingStatus() == true) {
		char buffer[64] = { 0 };
		if (!nShift) {
			//if (0 == terminalConfig_getMerchantCurrentShift(szTermId)->shiftNumber)
			//	merchant_LoadCurrentShift(szTermId);
			nShift = terminalConfig_getMerchantCurrentShift(szTermId)->shiftNumber;
		}
		if (terminalConfig_getShiftStatus() == true) {
			sprintf(buffer, "%s/%d", szTemp, nShift);
		}
		printform_PrintField(IDS_TERMINAL_SHIFT_ID, buffer);
	}
	else
		printform_PrintField(IDS_TERMINAL_ID, szTemp);
}
void reciept_paper_printTerminalIdAndDateTime_1(Transaction* transaction) {
	DateTime gregorianDateTime = { 0 };
	DateTime solarDateTime = { 0 };
	(transaction == NULL) ? (terminal_getDateTime(&gregorianDateTime), dateTime_convertDateFromGregorianToPersian(&solarDateTime, &gregorianDateTime)) : (false);
	//================================================================================================================
	char temporary[100 + 1] = { 0 };
	//================================================================================================================
	char terminalId[64];
	memset(terminalId, NULL, sizeof(terminalId));
	(transaction == NULL) ? (strcpy(terminalId, terminalConfig_getMainTerminalId())) : (strcpy(terminalId, transaction->terminalId));
	strcpy(temporary, terminalId);
	fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
	//================================================================================================================
	char time[64] = { 0 };
	memset(time, NULL, sizeof(time));
	switch (terminalConfig_getShiftPrintingStatus()) {
	case true:
		(transaction == NULL) ?
			(sprintf(time, "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes))
			:
			(sprintf(time, "%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes))
			;
		break;
	case false:
		(transaction == NULL) 
			?
			(sprintf(time, "%2.2d:%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes, solarDateTime.seconds))
			:
			(sprintf(time, "%2.2d:%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes, transaction->solarDateTime.seconds));
		
		break;
	}
	//===========================================================================================================================================
	char date[64] = { 0 };
	memset(date, NULL, sizeof(date));
	(transaction == NULL) 
		?
		(sprintf(date, "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year))
		:
		(sprintf(date, "%2.2d/%2.2d/%4.4d", transaction->solarDateTime.day, transaction->solarDateTime.month, transaction->solarDateTime.year));
	;
	//================================================================================================================

	//================================================================================================================
	if (terminalConfig_getShiftPrintingStatus()==true) {
		char buffer[64] = { 0 };
		//-------------------------------------------print terminlId---------------------------------------------------
		memset(buffer, NULL, sizeof(buffer));
		short nShift = (transaction == NULL) ? (0) : (transaction->nShift);
		if (!nShift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			nShift = terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber;
		}
		if (terminalConfig_getShiftStatus() == true) {
			sprintf(buffer, "%s/%d", temporary, nShift);
		}
		printform_PrintField(IDS_TERMINAL_SHIFT_ID, buffer);
		//-------------------------------------------print dateTime----------------------------------------------------
		memset(buffer, NULL, sizeof(buffer));
		int len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)date);
		int len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)time);
		int len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)"\x20");

		strcpy(buffer, date);
		while (len1 + len2 + len3 < 380) {
			strcat(buffer, "\x20");
			len1 += len3;
		}
		strcat(buffer, time);

		printer_PrintLine(buffer, 'C');
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		char buffer[64];
		memset(buffer, NULL, sizeof(buffer));
		sprintf(buffer, "%s-%s-%s", time, date, terminalId);//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		printform_PrintField(IDS_TERMINAL_ID_DATE_TIME, buffer);
	}
}
void reciept_paper_printTerminalIdAndDateTime(Transaction* transaction) {
	DateTime gregorianDateTime = { 0 };
	DateTime solarDateTime = { 0 };
	(transaction == NULL) ? (terminal_getDateTime(&gregorianDateTime), dateTime_convertDateFromGregorianToPersian(&solarDateTime, &gregorianDateTime)) : (false);
	//================================================================================================================
	char temporary[100 + 1] = { 0 };
	//================================================================================================================
	char terminalId[64];
	memset(terminalId, NULL, sizeof(terminalId));
	(transaction == NULL) ? (strcpy(terminalId, terminalConfig_getMainTerminalId())) : (strcpy(terminalId, transaction->terminalId));
	strcpy(temporary, terminalId);
	fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
	//================================================================================================================
	char time[64] = { 0 };
	memset(time, NULL, sizeof(time));
	switch (terminalConfig_getShiftPrintingStatus()) {
	case true:
		(transaction == NULL) ?
			(sprintf(time, "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes))
			:
			(sprintf(time, "%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes))
			;
		break;
	case false:
		(transaction == NULL) 
			?
			//(sprintf(time, "%2.2d:%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes, solarDateTime.seconds))
			(sprintf(time, "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes))
			:
			//(sprintf(time, "%2.2d:%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes, transaction->solarDateTime.seconds));
			(sprintf(time, "%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes));
		
		break;
	}
	//===========================================================================================================================================
	char date[64] = { 0 };
	memset(date, NULL, sizeof(date));
	(transaction == NULL) 
		?
		(sprintf(date, "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year))
		:
		(sprintf(date, "%2.2d/%2.2d/%4.4d", transaction->solarDateTime.day, transaction->solarDateTime.month, transaction->solarDateTime.year));
	;
	//================================================================================================================

	//================================================================================================================
	if (terminalConfig_getShiftPrintingStatus()==true) {
		char buffer[64] = { 0 };
		//-------------------------------------------print terminlId---------------------------------------------------
		memset(buffer, NULL, sizeof(buffer));
		short nShift = transaction->nShift;
		if (!nShift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			nShift = terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber;
		}
		if (terminalConfig_getShiftStatus() == true) {
			sprintf(buffer, "%s/%d", temporary, nShift);
		}
		printform_PrintField(IDS_TERMINAL_SHIFT_ID, buffer);
		//-------------------------------------------print dateTime----------------------------------------------------
		reciept_paper_printDateTime(transaction);
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		char buffer[64];
		memset(buffer, NULL, sizeof(buffer));
		sprintf(buffer, "%s/%s-%s", terminalId, time, date );//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		printform_PrintField(IDS_TERMINAL_ID_DATE_TIME, buffer);
	}
}
//This is better
void reciept_paper_printMerchantId(Transaction* transaction) {
	char merchantId[64] = { 0 };
	char temporary[64] = { 0 };
	short nShift = transaction->nShift;

	if (transaction != NULL)
		strcpy(merchantId, transaction->merchantId);
	else
		strcpy(merchantId, terminalConfig_getMainMerchantId());

	strcpy(temporary, merchantId);
	fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
	if (terminalConfig_getShiftPrintingStatus()==true) {
		char buffer[64] = { 0 };
		if (!nShift) {
			//if (0 == terminalConfig_getMerchantCurrentShift(merchantId)->shiftNumber)
			//	merchant_LoadCurrentShift(merchantId);
			nShift = terminalConfig_getMerchantCurrentShift(merchantId)->shiftNumber;
		}
		sprintf(buffer, "%s/%d", temporary, nShift);
		printform_PrintField(IDS_MERCHANT_ID_SHIFT, buffer);
	}
	else {
		printform_PrintField(IDS_MERCHANT_ID, temporary);
	}
}

//This is main function for voucher id in isoNormalCharge
void reciept_paper_printVoucherId(Transaction* transaction) {
	char szTemp[64] = { 0 };

	strcpy(szTemp, terminalConfig_getChargeTerminalId());
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	if (terminalConfig_getShiftPrintingStatus()==true) {
		char buffer[64] = { 0 };
		if (!transaction->nShift) {
			//if (0 == terminalConfig_getMerchantCurrentShift(terminalConfig_getChargeTerminalId())->shiftNumber)
			//	merchant_LoadCurrentShift(terminalConfig_getChargeTerminalId());
			transaction->nShift = terminalConfig_getMerchantCurrentShift(terminalConfig_getChargeTerminalId())->shiftNumber;
		}
		if (terminalConfig_getShiftStatus() == true) {
			sprintf(buffer, "%s/%d", szTemp, transaction->nShift);
		}
		printform_PrintField(IDS_TERMINAL_SHIFT_ID, buffer);
	}
	else {
		printform_PrintField(IDS_TERMINAL_ID, szTemp);
	}
}
void reciept_paper_printVoucherIdAndDateTime(Transaction* thisTransaction) {
	char temporary[100 + 1] = { 0 };	
	//=============================================================================================================================
	char terminalId[64] = { 0 };
	memset(terminalId, NULL, sizeof(terminalId));
	strcpy(terminalId, terminalConfig_getChargeTerminalId());
	strcpy(temporary, terminalId);
	fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
	//=============================================================================================================================
	char time[64] = { 0 };
	char date[64] = { 0 };
	memset(time, NULL, sizeof(time));
	if (terminalConfig_getShiftPrintingStatus() == true) {
		sprintf(time, "%2.2d:%2.2d", thisTransaction->solarDateTime.hour, thisTransaction->solarDateTime.minutes);
	}
	else {
		//sprintf(time, "%2.2d:%2.2d:%2.2d", thisTransaction->solarDateTime.hour, thisTransaction->solarDateTime.minutes, thisTransaction->solarDateTime.seconds);
		sprintf(time, "%2.2d:%2.2d", thisTransaction->solarDateTime.hour, thisTransaction->solarDateTime.minutes);
	}
	memset(date, NULL, sizeof(date));
	sprintf(date, "%2.2d/%2.2d/%4.4d", thisTransaction->solarDateTime.day, thisTransaction->solarDateTime.month, thisTransaction->solarDateTime.year);
	//=============================================================================================================================
	if (terminalConfig_getShiftPrintingStatus() == true) {
		char buffer[64] = { 0 };
		//-------------------------------------------print terminlId---------------------------------------------------
		memset(buffer, NULL, sizeof(buffer));
		short nShift = thisTransaction->nShift;


		if (!nShift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			nShift/*thisTransaction->nShift*/ = terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber;
		}
		if (terminalConfig_getShiftStatus() == true) {
			sprintf(buffer, "%s/%d", temporary, nShift);
		}
		printform_PrintField(IDS_TERMINAL_SHIFT_ID, buffer);
		//-------------------------------------------print dateTime----------------------------------------------------------------
		reciept_paper_printDateTime(thisTransaction);
		//-------------------------------------------------------------------------------------------------------------------------
	}
	else {
		char buffer[64];
		memset(buffer, NULL, sizeof(buffer));
		sprintf(buffer, "%s-%s-%s", time, date, terminalId);//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		printform_PrintField(IDS_TERMINAL_ID_DATE_TIME, buffer);
	}
}
void reciept_paper_printCardNumber(Transaction *transaction) {
	char szTemp[17] = { 0 };
	char szTemp2[255 + 1] = { 0 };
	int len;
	int len2;
	int len3;
	
	if (transaction_isKahroba(transaction) && transaction->cIsoMsgType == isoEmvFinancial) {

		//strncat(szTemp, transaction->kahroba.last4DigitsOfPan, strlen(transaction->kahroba.last4DigitsOfPan));
		strncat(szTemp, transaction_kahroba_getLast4DigitsOfPan(transaction), 4);
		strcat(szTemp, " ** ");
		strncat(szTemp, transaction_kahroba_getBin(transaction), 6);


		//strcpy(szTemp2,stringsResource_getStringContent(IDS_CARDNUMBER));
		strcpy(szTemp2, stringsResource_getCardIssuerBankStringContent(transaction_kahroba_getBin(transaction)));
	}
	else {
		//6395991062245534
		strncat(szTemp, transaction->track2 + 12, 4);
		strcat(szTemp, " ** ");
		strncat(szTemp, transaction->track2, 6);


		strcpy(szTemp2, stringsResource_getCardIssuerBankStringContent(transaction->track2));
	}
	len = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szTemp);
	len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szTemp2);
	len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)"\x20");

	while (len + len2 + len3 < 380) {
		strcat(szTemp2, "\x20");
		len2 += len3;
	}
	strcat(szTemp2, szTemp);
	printer_PrintLine(szTemp2, 'r');
}
void reciept_paper_printStringOfCardNumber(char* szTrack2Data) {
	char szTemp[17] = { 0 };
	char szTemp2[255 + 1] = { 0 };
	int len;
	int len2;
	int len3;

	//6395991062245534
	strncat(szTemp, szTrack2Data + 12, 4);
	strcat(szTemp, " ** ");
	strncat(szTemp, szTrack2Data, 6);

	strcpy(szTemp2, stringsResource_getCardIssuerBankStringContent(szTrack2Data));
	len = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szTemp);
	len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szTemp2);
	len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)"\x20");

	while (len + len2 + len3 < 380) {
		strcat(szTemp2, "\x20");
		len2 += len3;
	}
	strcat(szTemp2, szTemp);
	printer_PrintLine(szTemp2, 'r');
}

void printform_PrintAmount(int nFieldName, char* amount, int bRev) {
	char szTemp[24 + 1] = { 0 };
	char szThousandsNumber[40] = { 0 };
	int len, len2, len3;
	char* p = amount;
	while (*p == '0') p++;
	strcpy(szTemp, *p ? p : "0");

	if ((bRev == 1) && (project_subsidy_getStatus() == PROJECT_IS_ACTIVE)) {
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);
	}
	else {
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD);
	}
	common_ThousandsGroup(szTemp, szThousandsNumber);

	len = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szThousandsNumber);
	len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)stringsResource_getStringContent(nFieldName));
	len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)"\x20");

	if (len + len2 + len3 > 380) {
		switch (bRev) {
		case 1:
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);//index 4:font size 48 - index 5:font size 36
			break;
		case 0:
		case 2:
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);//index 4:font size 48 - index 5:font size 36*/
			break;
		}
	}



	
	switch (terminalConfig_getPaperRecieptHighLightStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printform_PrintFieldReverse(nFieldName, szThousandsNumber);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printform_PrintField(nFieldName, szThousandsNumber);
		break;
	}
	
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
}
void printform_PrintVolum(int nFieldName, char* amount, int bRev) {
	char szTemp[25] = { 0 };

	char* p = amount;
	while (*p == '0') p++;
	strcpy(szTemp, *p ? p : "0");

	if (bRev == 1)
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle,FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD);//index 4:font size 48 - index 5:font size 36
	else if (bRev == 0 || bRev == 2)
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle,FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);//index 4:font size 48 - index 5:font size 36


	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S910_MONO:
	//{
	//	int Battery_check = 0;
	//	Battery_check = BatteryCheck();
	//	if (Battery_check < 2)
	//		bRev = false;
	//}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		break;
	}
	
	////TODO: This if-else expression has been commented by Moslehi for deleting highlighting amount line
	//if (bRev)
	//	printform_PrintFieldReverse(nFieldName, szTemp);
	//else
	//	printform_PrintField(nFieldName, szTemp);
	

	switch (terminalConfig_getPaperRecieptHighLightStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printform_PrintFieldReverse(nFieldName, szTemp);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printform_PrintField(nFieldName, szTemp);
		break;
	}
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
}
bool reciept_paper_printTransaction(Transaction* transaction, int nPrintNumber) {
	debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, "transaction->cIsoMsgType: %hhd, nPrintNumber: %d", transaction->cIsoMsgType, nPrintNumber);
	bool bRes = false;
	if (transaction->cIsoMsgType != isoSalewID) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		transaction->testStatus = false;
	}

	switch (transaction->cIsoMsgType) {
	case isoBalanceInquiry:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		reciept_paper_printAccountBalance(transaction);
		break;
		//case isoBalanceInquiry:
	case isoOilBalance:
	case isoOilEstelam:
	case isoTermeCardInquiry:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = printform_PrintBalance(transaction);
		break;
	case isoSale:
	case isoEmvFinancial:
	case isoSubsidy:
	case isoSalewID:
	case isoOilSale:
	case isoGasSale:
	case isoTermeCardFinancial:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
		if (transaction->actionCode == 0 && !transaction->communicationError) {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			bRes = printform_PrintPurchase_successful(transaction, nPrintNumber);
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			bRes = printform_PrintPurchase(transaction, nPrintNumber);
		}
		break;

	case isoFuelFinancial:
	case isoFuelVerify:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = printform_printFuel(transaction, nPrintNumber);
		break;

	case isoIsacoInquiry:
	case isoIsacoFinancial:
	case isoIsacoVerify:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = printform_printIsacoPurchase(transaction, nPrintNumber);
		break;

	case isoParmissSale:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = printform_PrintPurchaseParmiss(transaction, nPrintNumber);
		break;

	case isoNormalCharge:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = reciept_paper_printNormalCharge(transaction, nPrintNumber);
		break;

	case isoDirectCharge:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = reciept_paper_printDirectCharge(transaction, nPrintNumber);
		break;

	case isoBillPayment:
	case isoBillPaymentInq:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = printform_PrintBillpayment(transaction, nPrintNumber);

		//		if (bRes && terminalConfig_getBillRecieptStatus() && (transaction_isSuccessful(transaction)/*transaction->actionCode == 0*/)) {
		//#ifdef DEBUG_LEVEL_ON_PRINTER
		//			communicationPort_usb_string_send("reciept_paper_printTransaction() 13", "", "");
		//#endif
		//
		//			if (terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON) {
		//#ifdef DEBUG_LEVEL_ON_PRINTER
		//				communicationPort_usb_string_send("reciept_paper_printTransaction() 14", "", "");
		//#endif
		//				timer_setTimeOut(&menuTimer, 5 SECONDS);
		//			}
		//
		//			if (uiShowDialog(
		//				//terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK,
		//				terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK,
		//				2,
		//				IDS_PRINT_STORE_RECEIPT_1, 
		//				IDS_PRINT_STORE_RECEIPT_2)
		//				) {
		//#ifdef DEBUG_LEVEL_ON_PRINTER
		//				communicationPort_usb_string_send("reciept_paper_printTransaction() 15", "", "");
		//#endif
		//				transaction->nPrintType = PRINT_TYPE_FULL;
		//				timer_setTimeOut(&menuTimer, 15 SECONDS);
		//				//bRes = printform_PrintBillpayment(transaction, 0x01);
		//				bRes = printform_PrintBillpayment(transaction, nPrintNumber);
		//			}
		//#ifdef DEBUG_LEVEL_ON_PRINTER
		//			communicationPort_usb_string_send("reciept_paper_printTransaction() 16", "", "");
		//#endif
		//			timer_setTimeOut(&menuTimer, 15 SECONDS);
		//		}
		break;
		/*BUGGY*/

	case isoReversal:
		//case isoReversalCharge:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = printform_PrintReversal(transaction);
		break;

	default:
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bRes = false;
		break;
	}
	if (pv_IsPrintingRemnent(transaction) && transaction->bSecondaryPrint == false) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		merchant_SaveSecondaryReceipt(transaction);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, "bRes: %hhd", bRes);
	return bRes;
}
bool printform_PrintPurchaseParmiss( Transaction* pTranInfo, int nPrintNumber) {
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	char buffer[64];
	bool ret = false;
	bool bNoAsk = false;

	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		goto skipCust;
	}
	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING || RECIEPT_PAPER_IS_FOR_CUSTOMER) {
		bNoAsk = true;
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	}

	printform_PrintHeader(pTranInfo->terminalId);
	for (; nPrintNumber < 2; nPrintNumber++) {
		if (pv_IsPrintingHeader(pTranInfo)) {
			//if (nPrintNumber == 1)

			strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_PARMISS));
			strcat(buffer, " - ");
			strcat(buffer, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_CUSTOMER_RECEIPT : IDS_STORE_RECEIPT));
			//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
			
			//////TODO: Added by Moslehi for deleting highlighting
			////printer_PrintLineRev(buffer);
			//printer_PrintLine(buffer, 'C');
			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_PrintLineRev(buffer);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_PrintLine(buffer, 'C');
				break;
				
			}

			//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);


			reciept_paper_printTerminalId(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(IDS_POS_ID, pTranInfo->posId);
			}
			//reciept_paper_printMerchantId(pTranInfo);
			reciept_paper_printCardNumber(pTranInfo);

			//if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID))
			printform_PrintField(IDS_ENTER_FACTOR_NO, pTranInfo->FactorNo);
			printform_PrintField(IDS_ENTER_CUSTOMER_NO, pTranInfo->CustomerId);
			printform_PrintField(IDS_ENTER_USER_ID, pTranInfo->UserId);

			reciept_paper_printRrnAndTraceNumber(pTranInfo);
			reciept_paper_printDateTime(pTranInfo);
			//printform_PrintResponseCode(pTranInfo);
		}
		if (pv_IsPrintingRemnent(pTranInfo)) {
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);

				if (amtDis > 0) {
					char sAmtDis[13];
					sprintf(sAmtDis, "%012d", _nOriginalAmount);

					printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
					sprintf(sAmtDis, "%012d", amtDis);

					printform_PrintAmount(IDS_PRINT_DISCOUNT_AMT, sAmtDis, 0);
				}
			}

			if ((nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) && _discountIndex > 0 && _nMerchantAmt > 0) {
				char szAmt[13];
				if (_nMerchantAmt > 0) {
					char sAmtDis[12 + 1];

					if (atoi(pTranInfo->amount) == _nOriginalAmount) {
						sprintf(sAmtDis, "%012d", _nOriginalAmount);

						printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
					}
					sprintf(sAmtDis, "%012d", _nMerchantAmt);

					printform_PrintAmount(IDS_PRINT_SHARE_AMOUNT, sAmtDis, 0);
				}
				sprintf(szAmt, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, szAmt, 1);
			}
			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[13];
				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, amt, 1);
			}
			else {
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
			}
			printform_PrintResponseCode(pTranInfo);
			printform_printBrandFooter();

		}
		else {
			printform_PrintResponseCode(pTranInfo);
			return true;
			//return printform_printForce(false,false);
		}
		printform_printForce(false, false);

		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			return true;
		}
		else {
		skipCust:
			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk)
				return true;//goto sendtrans;
			if (terminalConfig_getMerchantRecieptStatus()) {
				timer_setTimeOut(&menuTimer, 5 SECONDS);
			}
			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
				pTranInfo->nPrintType = PRINT_TYPE_FULL;
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				ret = false;
			}
			else {
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				return true;
			}
		}
	}
	return ret;
}
bool printform_printFuel(Transaction* pTranInfo, int nPrintNumber) {


	//int nPrintNumber = CUSTOMER_PRINT;
	char buffer[64];
	bool ret = false;
	bool bNoAsk = false;

	if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING)
			printform_PrintHeader(pTranInfo->terminalId);
	}

	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		goto skipCust;
	}
	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		bNoAsk = true;
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	}

	for (; nPrintNumber < 2; nPrintNumber++) {
		if (pv_IsPrintingHeader(pTranInfo)) {
			if (nPrintNumber == 1)
				printform_PrintHeader(pTranInfo->terminalId);

			if (_CharityIndex > 0 && _CharityParentIndex > 0) {
				char buf[64] = { 0 };
				strcpy(buf, (char *)projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].uName);
				fontManagement_arabic_convertStringToPaxPS(buf, -1, 1);
				strcpy(buffer, buf);
			}
			else {
				if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale || pTranInfo->cIsoMsgType == isoFuelFinancial)
					strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
				else if (pTranInfo->cIsoMsgType == isoFuelVerify)
					strcpy(buffer, stringsResource_getStringContent(IDS_INQUUERY_FUEL));
				else
				{
					if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
						strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
					}
					else {
						strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
					}
				}
			}
			strcat(buffer, " - ");
			strcat(buffer, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_CUSTOMER_RECEIPT : IDS_STORE_RECEIPT));
			//////TODO: These line has been commented by Moslehi for deleting highlighting
			////printer_PrintLineRev(buffer);
			//printer_PrintLine(buffer, 'c');
			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_PrintLineRev(buffer);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_PrintLine(buffer, 'c');
				break;
			}
			//========================================================================================================
			reciept_paper_printTerminalId(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(IDS_POS_ID, pTranInfo->posId);
			}
			//reciept_paper_printMerchantId(pTranInfo);
			//========================================================================================================
			reciept_paper_printCardNumber(pTranInfo);
			//========================================================================================================
			if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST && projectOfPurchaseWithId.type == 2) {
				;
			}
			else {
				if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
					int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
					if (nDataLength > 377) {
						char szData[64] = { 0 };
						strncpy(szData, pTranInfo->saleId, 15);
						printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);
						strcpy(szData, pTranInfo->saleId + 15);
						printer_PrintLine(szData, 'l');
					}
					else {
						printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
					}
				}
			}
			//=======================================================================================

			reciept_paper_printRrnAndTraceNumber(pTranInfo);

			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
				int oilType = 0;
				char szText[128] = { 0 };
				char szTemp[20] = { 0 };

				if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
					oilType = GetNameOilTran(Tran_Gas_Info->oilType);
					if (Tran_Gas_Info->nGasSaleType == 1) {		//cylinder
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_SILANDR));
						strcat(szText, "\x20\x20");
						sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
						strcat(szText, szTemp);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
					}
					else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
					}
				}
				else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
					oilType = GetNameOilTran(Tran_Oil_Info->oilType);
					strcpy(szText, Tran_Oil_Info->nOil);
					strcat(szText, "\x20\x20");
					strcat(szText, stringsResource_getStringContent(IDS_LITER));
				}
				strcat(szText, "\x20\x20");
				strcat(szText, stringsResource_getStringContent(oilType));

				if (pTranInfo->cIsoMsgType == isoOilSale) {
					if (strlen(pTranInfo->balance) > 0) {
						strcat(szText, "\x20");
						strcat(szText, "-");
						strcat(szText, stringsResource_getStringContent(IDS_REPORTS_OIL_REMAINING));
						strcat(szText, "\x20");
						strcat(szText, pTranInfo->balance);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(IDS_LITER));
					}
				}

				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
				printer_PrintLine(szText, 'c');
				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
			}
			reciept_paper_printDateTime(pTranInfo);
			//printform_PrintResponseCode(pTranInfo);
		}
		if (pv_IsPrintingRemnent(pTranInfo)) {
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);

				if (amtDis > 0) {
					char sAmtDis[13];
					sprintf(sAmtDis, "%012d", _nOriginalAmount);

					printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
					sprintf(sAmtDis, "%012d", amtDis);

					printform_PrintAmount(IDS_PRINT_DISCOUNT_AMT, sAmtDis, 0);
				}
			}

			if ((nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) && _discountIndex > 0 && _nMerchantAmt > 0) {
				char szAmt[13];
				if (_nMerchantAmt > 0) {
					char sAmtDis[13];

					if (atoi(pTranInfo->amount) == _nOriginalAmount) {
						sprintf(sAmtDis, "%012d", _nOriginalAmount);

						printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
					}
					sprintf(sAmtDis, "%012d", _nMerchantAmt);

					printform_PrintAmount(IDS_PRINT_SHARE_AMOUNT, sAmtDis, 0);
				}
				sprintf(szAmt, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, szAmt, 1);
			}
			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[13];
				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, amt, 1);
			}
			else {
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
			}
			printform_PrintResponseCode(pTranInfo);
			if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
				if (terminalConfig.receiptSignStatus == 1) {
					int i = 0;
					strcpy(buffer, stringsResource_getStringContent(IDS_MENU2_RECEIPT_SIGN));
					printer_PrintLine(buffer, 'C');
					if (terminalConfig.ReceiptSignLines == 4) {
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 8) {
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 12) {
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
				}
			}

			printform_printBrandFooter();

		}
		else {
			printform_PrintResponseCode(pTranInfo);
			return true;
			//return printform_printForce(false,false);
		}
		printform_printForce(false, false);

		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			return true;
		}
		else {
		skipCust:
			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk)
				return true;
			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON)
				timer_setTimeOut(&menuTimer, 5 SECONDS);
			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
				pTranInfo->nPrintType = PRINT_TYPE_FULL;
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				ret = false;
			}
			else {
				//sendtrans:
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				return true;
			}
		}
	}
	return ret;
}
//This is main function
//bool printform_PrintPurchase_1(Transaction* pTranInfo, int nPrintNumber) {
//	//int nPrintNumber = CUSTOMER_PRINT;
//	char buffer[64];
//	bool ret = false;
//	bool bNoAsk = false;
//
//	if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
//		if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING)
//			printform_PrintHeader(pTranInfo->terminalId);
//	}
//
//	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
//		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
//		goto skipCust;
//	}
//	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
//		bNoAsk = true;
//		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
//	}
//
//	for (; nPrintNumber < 2; nPrintNumber++) {
//		if (pv_IsPrintingHeader(pTranInfo)) {
//			if (nPrintNumber == 1)
//				printform_PrintHeader(pTranInfo->terminalId);
//
//			if (_CharityIndex > 0 && _CharityParentIndex > 0) {
//				char buf[64] = { 0 };
//				strcpy(buf, (char *)projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].uName);
//				fontManagement_arabic_convertStringToPaxPS(buf, -1, 1);
//				strcpy(buffer, buf);
//			}
//			else {
//				if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
//					strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
//				}
//				else if (pTranInfo->cIsoMsgType == isoTermeCardFinancial) {
//					strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_TERME));
//				}
//				else {
//					if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
//						strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
//					}
//					else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//						strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
//					}
//					else {
//						strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
//					}
//				}
//			}
//			strcat(buffer, " - ");
//			strcat(buffer, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_CUSTOMER_RECEIPT : IDS_STORE_RECEIPT));
//			//////TODO: These line has been commented by Moslehi for deleting highlighting
//			////printer_PrintLineRev(buffer);
//			//printer_PrintLine(buffer, 'c');
//			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
//			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
//				printer_PrintLineRev(buffer);
//				break;
//			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
//				printer_PrintLine(buffer, 'c');
//				break;
//			}
//			//=====================================================================================================================
//			reciept_paper_printTerminalId(pTranInfo); 
//			//reciept_paper_printTerminalIdAndDateTime(pTranInfo);
//			//=====================================================================================================================
//			//reciept_paper_printMerchantId(pTranInfo);
//			//=====================================================================================================================
//			reciept_paper_printCardNumber(pTranInfo);			
//			//=====================================================================================================================
//			if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST && projectOfPurchaseWithId.type == 2) {
//				;
//			}
//			else {if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
//					int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)pTranInfo->saleId);
//					if (nDataLength > 377) {
//						char szData[64] = { 0 };
//						strncpy(szData, pTranInfo->saleId, 15);
//						printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);
//
//						strcpy(szData, pTranInfo->saleId + 15);
//						printer_PrintLine(szData, 'l');
//					}
//					else {
//							printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
//					}
//				}
//			}
//			//=====================================================================================================================
//			reciept_paper_printRrnAndTraceNumber(pTranInfo);
//			//=====================================================================================================================
//			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
//				int oilType = 0;
//				char szText[128] = { 0 };
//				char szTemp[20] = { 0 };
//
//				if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
//					oilType = GetNameOilTran(Tran_Gas_Info->oilType);
//					if (Tran_Gas_Info->nGasSaleType == 1) {		//cylinder
//						strcpy(szText, Tran_Gas_Info->nOil);
//						strcat(szText, "\x20");
//						strcat(szText, stringsResource_getStringContent(ID_SILANDR));
//						strcat(szText, "\x20\x20");
//						sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
//						strcat(szText, szTemp);
//						strcat(szText, "\x20");
//						strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
//					}
//					else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
//						strcpy(szText, Tran_Gas_Info->nOil);
//						strcat(szText, "\x20");
//						strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
//					}
//				}
//				else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
//					oilType = GetNameOilTran(Tran_Oil_Info->oilType);
//					strcpy(szText, Tran_Oil_Info->nOil);
//					strcat(szText, "\x20\x20");
//					strcat(szText, stringsResource_getStringContent(IDS_LITER));
//				}
//				strcat(szText, "\x20\x20");
//				strcat(szText, stringsResource_getStringContent(oilType));
//
//				if (pTranInfo->cIsoMsgType == isoOilSale) {
//					if (strlen(pTranInfo->balance) > 0) {
//						strcat(szText, "\x20");
//						strcat(szText, "-");
//						strcat(szText, stringsResource_getStringContent(IDS_REPORTS_OIL_REMAINING));
//						strcat(szText, "\x20");
//						strcat(szText, pTranInfo->balance);
//						strcat(szText, "\x20");
//						strcat(szText, stringsResource_getStringContent(IDS_LITER));
//					}
//				}
//
//				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
//				printer_PrintLine(szText, 'c');
//				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
//			}
//			//=====================================================================================================================
//			reciept_paper_printDateTime(pTranInfo);
//			//=====================================================================================================================
//			//printform_PrintResponseCode(pTranInfo);
//			//=====================================================================================================================
//		}
//		if (pv_IsPrintingRemnent(pTranInfo)) {
//			//=====================================================================================================================
//			if (_discountIndex > 0 && _nOriginalAmount > 0) {
//				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);
//
//				if (amtDis > 0) {
//					char sAmtDis[13];
//					sprintf(sAmtDis, "%012d", _nOriginalAmount);
//
//					printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
//					sprintf(sAmtDis, "%012d", amtDis);
//
//					printform_PrintAmount(IDS_PRINT_DISCOUNT_AMT, sAmtDis, 0);
//				}
//			}
//			//=====================================================================================================================
//			if ((nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) && _discountIndex > 0 && _nMerchantAmt > 0) {
//				char szAmt[13];
//				if (_nMerchantAmt > 0) {
//					char sAmtDis[13];
//
//					if (atoi(pTranInfo->amount) == _nOriginalAmount) {
//						sprintf(sAmtDis, "%012d", _nOriginalAmount);
//						printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
//					}
//					sprintf(sAmtDis, "%012d", _nMerchantAmt);
//
//					printform_PrintAmount(IDS_PRINT_SHARE_AMOUNT, sAmtDis, 0);
//				}
//				sprintf(szAmt, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
//				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, szAmt, 1);
//			}
//			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
//				char amt[12 + 1];
//				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
//				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, amt, 1);
//			}
//			else {
//				if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//					reciept_paper_printSubsidyAmount(pTranInfo);
//				}
//				else {
//					printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
//				}
//			}
//			//=====================================================================================================================
//			printform_PrintResponseCode(pTranInfo);
//			//=====================================================================================================================
//			if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
//				if (terminalConfig.receiptSignStatus == 1) {
//					int i = 0;
//					strcpy(buffer, stringsResource_getStringContent(IDS_MENU2_RECEIPT_SIGN));
//					printer_PrintLine(buffer, 'C');
//					if (terminalConfig.ReceiptSignLines == 4) {
//						printer_feedPaper();
//						printer_feedPaper();
//					}
//					else if (terminalConfig.ReceiptSignLines == 8) {
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//					}
//					else if (terminalConfig.ReceiptSignLines == 12) {
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//					}
//				}
//			}
//			//=====================================================================================================================
//			printform_printBrandFooter();
//			//=====================================================================================================================
//		}
//		else {
//			printform_PrintResponseCode(pTranInfo);
//			return true;
//			//return printform_printForce(false,false);
//		}
//		//=========================================================================================================================
//		printform_printForce(false, false);
//		//=========================================================================================================================
//		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
//			return true;
//		}
//		else {
//		skipCust:
//			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk)
//				return true;
//			if (terminalConfig_getMerchantRecieptStatus())
//				timer_setTimeOut(&menuTimer, 5 SECONDS);
//			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
//				pTranInfo->nPrintType = PRINT_TYPE_FULL;
//				timer_setTimeOut(&menuTimer, 15 SECONDS);
//				ret = false;
//			}
//			else {
//			//sendtrans:
//				timer_setTimeOut(&menuTimer, 15 SECONDS);
//				return true;
//			}
//		}
//	}
//	return ret;
//}
void reciept_printTransTypeAndOwnerAndResult(Transaction* pTranInfo ,int nPrintNumber) {
	char buffer[64];
	char result[256] = { 0 };
	if (_CharityIndex > 0 && _CharityParentIndex > 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		char buf[64] = { 0 };
		strcpy(buf, (char*)projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].uName);
		fontManagement_arabic_convertStringToPaxPS(buf, -1, 1);
		strcpy(buffer, buf);
	}
	else {
		if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
			strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
		else if (pTranInfo->cIsoMsgType == isoTermeCardFinancial) {
			strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_TERME));
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		}
		else {
			//if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
			//	strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
			//}
			//else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
			//	strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
			//}
			//else {
			//	strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
			//}
			if ((pTranInfo->cIsoMsgType == isoSale)
				&&
				(projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)) {
				strcpy(buffer, stringsResource_getStringContent(IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			else if (
				(project_subsidy_getStatus() == PROJECT_IS_ACTIVE)
				&&
				((pTranInfo->cIsoMsgType == isoSale) || (pTranInfo->cIsoMsgType == isoSubsidy))) {
				strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
			}
			else if (pTranInfo->cIsoMsgType == isoEmvFinancial) {
				strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_WITH_EMV));
			}
			else if (
				((project_kishLoverFirstMarket_isActive() == true) && (pTranInfo->cIsoMsgType == isoKishLoverFirstMarketFinancial))
				||
				((project_kishLoverSecondMarket_isActive() == true) && (pTranInfo->cIsoMsgType == isoKishLoverSecondMarketFinancial))
				) {
				strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
			}
			else if (pTranInfo->cIsoMsgType == isoSalewID && pTranInfo->testStatus == true) {
				strcpy(buffer, stringsResource_getStringContent(IDS_TEST_UNIT_PURCHASE));
			}
			else {
				strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
			}

		}
	}



	if (pTranInfo->testStatus == false) {
		if(nPrintNumber!=-2){
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("printform_PrintPurchase() 17", "", "");
#endif
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_CUSTOMER_RECEIPT : IDS_STORE_RECEIPT));
		}
		else {
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
		}
	}

		char value[32] = { 0 };
		sprintf(value, "-%s", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		strcat(buffer, value);
		sprintf(result, "*%s*", buffer);

		printer_PrintLine(result, 'c');
}
//This is test function for shortenning recipt in 4 main operations(purchase, balance, billpayment, charge)
bool printform_PrintPurchase_successful(Transaction* pTranInfo, int nPrintNumber) {
	debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, "pTranInfo->cIsoMsgType: %hhd, nPrintNumber: % d", pTranInfo->cIsoMsgType, nPrintNumber);
		//=============================================================================================================================
	char buffer[64];
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	bool ret = false;
	bool bNoAsk = false;
	//=============================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//=============================================================================================================================
	if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
		printform_PrintHeader(pTranInfo->terminalId);
		//}
	}
	//=============================================================================================================================
	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		goto skipCust;
	}
	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		bNoAsk = true;
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	
	//=============================================================================================================================
	for (; nPrintNumber < 2; nPrintNumber++) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		//=========================================================================================================================
		if (pv_IsPrintingHeader(pTranInfo)) {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (nPrintNumber == 1) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				printform_PrintHeader(pTranInfo->terminalId);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
//			if (_CharityIndex > 0 && _CharityParentIndex > 0) {
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//				char buf[64] = { 0 };
//				strcpy(buf, (char*)projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].uName);
//				fontManagement_arabic_convertStringToPaxPS(buf, -1, 1);
//				strcpy(buffer, buf);
//			}
//			else {
//				if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
//					strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//				}
//				else if (pTranInfo->cIsoMsgType == isoTermeCardFinancial) {
//					strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_TERME));
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//				}
//				else {
//					//if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
//					//	strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
//					//}
//					//else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//					//	strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
//					//}
//					//else {
//					//	strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
//					//}
//					if ((pTranInfo->cIsoMsgType == isoSale)
//						&&
//						(projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)) {
//						strcpy(buffer, stringsResource_getStringContent(IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//					}
//					else if (
//						(project_subsidy_getStatus() == PROJECT_IS_ACTIVE)
//						&&
//						((pTranInfo->cIsoMsgType == isoSale) || (pTranInfo->cIsoMsgType == isoSubsidy))) {
//						strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
//					}
//					else if (pTranInfo->cIsoMsgType == isoEmvFinancial) {
//						strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_WITH_EMV));
//					}
//					else if (
//						((project_kishLoverFirstMarket_isActive() == true) && (pTranInfo->cIsoMsgType == isoKishLoverFirstMarketFinancial))
//						||
//						((project_kishLoverSecondMarket_isActive() == true) && (pTranInfo->cIsoMsgType == isoKishLoverSecondMarketFinancial))
//						) {
//						strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
//					}
//					else if (pTranInfo->cIsoMsgType == isoSalewID && pTranInfo->testStatus==true){
//						strcpy(buffer, stringsResource_getStringContent(IDS_TEST_UNIT_PURCHASE));
//					}
//					else {
//						strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
//					}
//
//				}
//			}
//			if (pTranInfo->testStatus == false) {
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//				strcat(buffer, " - ");
//				strcat(buffer, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_CUSTOMER_RECEIPT : IDS_STORE_RECEIPT));
//			}
//				switch (terminalConfig_getPaperRecieptHighLightStatus()) {
//				case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
//					printer_PrintLineRev(buffer);
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//					break;
//				case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
//					printer_PrintLine(buffer, 'c');
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//					break;
//				}
//			
//
//			
			//=====================================================================================================================

//			if (pTranInfo->cIsoMsgType != isoSale) {
//				reciept_paper_printTerminalId(pTranInfo);
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//			}
//			else {
//				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
//				reciept_paper_printTerminalIdAndDateTime(pTranInfo);
//				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//			}
            reciept_paper_printTerminalIdAndDateTime(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (strlen(pTranInfo->posId) != 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				printform_PrintField(IDS_POS_ID, pTranInfo->posId);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			//reciept_paper_printTerminalId(pTranInfo);			


			//reciept_paper_printMerchantId(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			reciept_paper_printCardNumber(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

			//=====================================================================================================================
			if (pTranInfo->testStatus) {
				if (pTranInfo->cIsoMsgType == isoSalewID){
					//|| ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
					int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
					if (nDataLength > 377) {
						char szData[64] = { 0 };
						strncpy(szData, pTranInfo->saleId, 15);
						printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);

						strcpy(szData, pTranInfo->saleId + 15);
						printer_PrintLine(szData, 'l');
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					}
					else {
						printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					}
				}
			
			}
			else {
				if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST && projectOfPurchaseWithId.type == 2) {
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				else {
					if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
						int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
						if (nDataLength > 377) {
							char szData[64] = { 0 };
							strncpy(szData, pTranInfo->saleId, 15);
							printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);

							strcpy(szData, pTranInfo->saleId + 15);
							printer_PrintLine(szData, 'l');
							debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);						
						}
						else {
							printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
							debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						}
					}
				}
			}
			//=====================================================================================================================
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			reciept_paper_printRrnAndTraceNumber(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//=====================================================================================================================
			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				int oilType = 0;
				char szText[128] = { 0 };
				char szTemp[20] = { 0 };

				if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
					oilType = GetNameOilTran(Tran_Gas_Info->oilType);
					if (Tran_Gas_Info->nGasSaleType == 1) {		//cylinder
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_SILANDR));
						strcat(szText, "\x20\x20");
						sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
						strcat(szText, szTemp);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
					}
					else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
					}
				}
				else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
					oilType = GetNameOilTran(Tran_Oil_Info->oilType);
					strcpy(szText, Tran_Oil_Info->nOil);
					strcat(szText, "\x20\x20");
					strcat(szText, stringsResource_getStringContent(IDS_LITER));
				}
				strcat(szText, "\x20\x20");
				strcat(szText, stringsResource_getStringContent(oilType));

				if (pTranInfo->cIsoMsgType == isoOilSale) {
					if (strlen(pTranInfo->balance) > 0) {
						strcat(szText, "\x20");
						strcat(szText, "-");
						strcat(szText, stringsResource_getStringContent(IDS_REPORTS_OIL_REMAINING));
						strcat(szText, "\x20");
						strcat(szText, pTranInfo->balance);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(IDS_LITER));
					}
				}

				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
				printer_PrintLine(szText, 'c');
				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
			}
			//=====================================================================================================================

//			if (pTranInfo->cIsoMsgType != isoSale) {
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//				reciept_paper_printDateTime(pTranInfo);
//			}
//			else {
//				;//if isoSale exists, datetime has been printed in terminal id line
//
//			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
//
//			}
			//reciept_paper_printDateTime(pTranInfo);
		}
		//=========================================================================================================================
		if (pv_IsPrintingRemnent(pTranInfo)) {
			//=====================================================================================================================
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			reciept_printTransTypeAndOwnerAndResult(pTranInfo, nPrintNumber);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//=====================================================================================================================
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (amtDis > 0) {
					char sAmtDis[12 + 1] = { 0 };
					sprintf(sAmtDis, "%012d", _nOriginalAmount);

					printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
					sprintf(sAmtDis, "%012d", amtDis);

					printform_PrintAmount(IDS_PRINT_DISCOUNT_AMT, sAmtDis, 0);
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
			}
			if ((nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT)
				&&
				(((_discountIndex > 0) && (_nMerchantAmt > 0)) && (!project_jahadKala_isActive()))) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				char amount[12 + 1];
				if (_nMerchantAmt > 0) {
					char amountDiscount[12 + 1];

					if (atoi(pTranInfo->amount) == _nOriginalAmount) {
						sprintf(amountDiscount, "%012d", _nOriginalAmount);
						printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, amountDiscount, 0);
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					}
					sprintf(amountDiscount, "%012d", _nMerchantAmt);
					printform_PrintAmount(IDS_PRINT_SHARE_AMOUNT, amountDiscount, 0);
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				sprintf(amount, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, amount, 1);
			}
			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[12 + 1];
				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, amt, 1);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			else {
				if (pTranInfo->cIsoMsgType == isoSubsidy && (project_subsidy_getStatus() == PROJECT_IS_ACTIVE)) {
					reciept_paper_printSubsidyAmount(pTranInfo);
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				else if ((pTranInfo->cIsoMsgType == isoKishLoverFirstMarketFinancial) && (project_kishLoverFirstMarket_isActive() == true)) {
					printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
				}
				else if ((pTranInfo->cIsoMsgType == isoKishLoverSecondMarketFinancial) && (project_kishLoverSecondMarket_isActive() == true)) {
					reciept_paper_printKishLoverSecondMarketAmount(pTranInfo);
				}
				else {
					printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
			}
			//=====================================================================================================================
			if (transaction_isKahroba(pTranInfo) && pTranInfo->cIsoMsgType == isoEmvFinancial) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				printform_PrintField(IDS_KAHROBA_APPLICATION_LABEL, pTranInfo->kahroba.applicationLable);
				printform_PrintField(IDS_KAHROBA_APPLICATION_ID, pTranInfo->kahroba.applicationId);
				printform_PrintField(IDS_KAHROBA_CRYPTOGRAM, pTranInfo->kahroba.applicationCryptogram);
				reciept_paper_printPinRequirement(pTranInfo);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			//=====================================================================================================================
			if (pTranInfo->testStatus) {
				printer_feedPaper();
				reciept_paper_printSignalStrength();
				switch (deviceModel) {
				case DEVICE_MODEL_S80_COLOR:
				case DEVICE_MODEL_S80_MONO:
				case DEVICE_MODEL_S58_COLOR:
				case DEVICE_MODEL_S58_MONO:
				case DEVICE_MODEL_S80_MONO_GPRS:
				case DEVICE_MODEL_S80_COLOR_GPRS:
					break;
				default:
					reciept_paper_printBatteryStatus();

				}
				reciept_paper_printPiccStatus(pTranInfo->piccStatus);

				reciept_paper_printConnectionType();

				printer_arabic_setReverseModePrinting(1, 1);
				printer_PrintLine("  ", 'L');
				printer_PrintLine("  ", 'L');
				printer_arabic_setReverseModePrinting(0, 0);
			}
			//=====================================================================================================================
			if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (terminalConfig.receiptSignStatus == 1) {
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					int i = 0;
					strcpy(buffer, stringsResource_getStringContent(IDS_MENU2_RECEIPT_SIGN));
					printer_PrintLine(buffer, 'C');
					if (terminalConfig.ReceiptSignLines == 4) {
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 8) {
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 12) {
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
				}
			}
			//=====================================================================================================================
			printform_printBrandFooter();
			//=====================================================================================================================
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			printform_PrintResponseCode(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return true;
			//return printform_printForce(false,false);
		}
		//=========================================================================================================================
		printform_printForce(false, false);
		//=========================================================================================================================
		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return true;
		}
		else {
		skipCust:
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return true;
			}
			if (terminalConfig_getMerchantRecieptStatus()) {
				timer_setTimeOut(&menuTimer, 5 SECONDS);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
				pTranInfo->nPrintType = PRINT_TYPE_FULL;
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				ret = false;
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			else {
				//sendtrans:
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return true;
			}
		}
		//=========================================================================================================================
	}
	debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	return ret;
}
bool printform_PrintPurchase(Transaction* pTranInfo, int nPrintNumber) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, "pTranInfo->cIsoMsgType: %hhd, nPrintNumber: %d", pTranInfo->cIsoMsgType, nPrintNumber);
			//=============================================================================================================================
	char buffer[64];
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	bool ret = false;
	bool bNoAsk = false;
	//=============================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//=============================================================================================================================
	if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
			printform_PrintHeader(pTranInfo->terminalId);
		//}
	}
	//=============================================================================================================================
	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		goto skipCust;
	}
	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		bNoAsk = true;
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}

	//=============================================================================================================================
	for (; nPrintNumber < 2; nPrintNumber++) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		//=========================================================================================================================
		if (pv_IsPrintingHeader(pTranInfo)) {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (nPrintNumber == 1) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				printform_PrintHeader(pTranInfo->terminalId);
			}
			if (_CharityIndex > 0 && _CharityParentIndex > 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				char buf[64] = { 0 };
				strcpy(buf, (char*)projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].uName);
				fontManagement_arabic_convertStringToPaxPS(buf, -1, 1);
				strcpy(buffer, buf);
			}
			else {
				if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
					strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				else if (pTranInfo->cIsoMsgType == isoTermeCardFinancial) {
					strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_TERME));
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				else {
					//if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
					//	strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
					//}
					//else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
					//	strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
					//}
					//else {
					//	strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
					//}
					if ((pTranInfo->cIsoMsgType == isoSale)
						&&
						(projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)) {
						strcpy(buffer, stringsResource_getStringContent(IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					}
					else if (
						(project_subsidy_getStatus() == PROJECT_IS_ACTIVE)
						&&
						((pTranInfo->cIsoMsgType == isoSale) || (pTranInfo->cIsoMsgType == isoSubsidy))) {
						strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
					}
					else if (pTranInfo->cIsoMsgType == isoEmvFinancial) {
						strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_WITH_EMV));
					}
					else if (
						((project_kishLoverFirstMarket_isActive() == true) && (pTranInfo->cIsoMsgType == isoKishLoverFirstMarketFinancial))
						||
						((project_kishLoverSecondMarket_isActive() == true) && (pTranInfo->cIsoMsgType == isoKishLoverSecondMarketFinancial))
						) {
						strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
					}
					else if (pTranInfo->cIsoMsgType == isoSalewID && pTranInfo->testStatus == true) {
						strcpy(buffer, stringsResource_getStringContent(IDS_TEST_UNIT_PURCHASE));
					}
					else {
						strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
					}

				}
			}
			if (pTranInfo->testStatus == false) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				strcat(buffer, " - ");
				strcat(buffer, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_CUSTOMER_RECEIPT : IDS_STORE_RECEIPT));
			}
			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_PrintLineRev(buffer);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_PrintLine(buffer, 'c');
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				break;
			}

			//=====================================================================================================================

//			if (pTranInfo->cIsoMsgType != isoSale) {
//				reciept_paper_printTerminalId(pTranInfo);
//#ifdef DEBUG_LEVEL_ON_PRINTER
//				communicationPort_usb_string_send("printform_PrintPurchase() 20", "", "");
//#endif
//			}
//			else {
//				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
//				reciept_paper_printTerminalIdAndDateTime(pTranInfo);
//				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
//#ifdef DEBUG_LEVEL_ON_PRINTER
//				communicationPort_usb_string_send("printform_PrintPurchase() 21", "", "");
//#endif
//			}
			reciept_paper_printTerminalId(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(IDS_POS_ID, pTranInfo->posId);
			}


			//reciept_paper_printMerchantId(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			reciept_paper_printCardNumber(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//=====================================================================================================================
			if (pTranInfo->testStatus) {
				if (pTranInfo->cIsoMsgType == isoSalewID) {
					//|| ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
					int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
					if (nDataLength > 377) {
						char szData[64] = { 0 };
						strncpy(szData, pTranInfo->saleId, 15);
						printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);

						strcpy(szData, pTranInfo->saleId + 15);
						printer_PrintLine(szData, 'l');
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					}
					else {
						printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					}
				}

			}
			else {
				if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST && projectOfPurchaseWithId.type == 2) {
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				else {
					if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
						int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
						if (nDataLength > 377) {
							char szData[64] = { 0 };
							strncpy(szData, pTranInfo->saleId, 15);
							printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);

							strcpy(szData, pTranInfo->saleId + 15);
							printer_PrintLine(szData, 'l');
							debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						}
						else {
							printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
							debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						}
					}
				}
			}
			//=====================================================================================================================
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			reciept_paper_printRrnAndTraceNumber(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//=====================================================================================================================
			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				int oilType = 0;
				char szText[128] = { 0 };
				char szTemp[20] = { 0 };

				if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
					oilType = GetNameOilTran(Tran_Gas_Info->oilType);
					if (Tran_Gas_Info->nGasSaleType == 1) {		//cylinder
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_SILANDR));
						strcat(szText, "\x20\x20");
						sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
						strcat(szText, szTemp);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
					}
					else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
					}
				}
				else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
					oilType = GetNameOilTran(Tran_Oil_Info->oilType);
					strcpy(szText, Tran_Oil_Info->nOil);
					strcat(szText, "\x20\x20");
					strcat(szText, stringsResource_getStringContent(IDS_LITER));
				}
				strcat(szText, "\x20\x20");
				strcat(szText, stringsResource_getStringContent(oilType));

				if (pTranInfo->cIsoMsgType == isoOilSale) {
					if (strlen(pTranInfo->balance) > 0) {
						strcat(szText, "\x20");
						strcat(szText, "-");
						strcat(szText, stringsResource_getStringContent(IDS_REPORTS_OIL_REMAINING));
						strcat(szText, "\x20");
						strcat(szText, pTranInfo->balance);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(IDS_LITER));
					}
				}

				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
				printer_PrintLine(szText, 'c');
				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
			}
			//=====================================================================================================================

//			if (pTranInfo->cIsoMsgType != isoSale) {
//#ifdef DEBUG_LEVEL_ON_PRINTER
//				communicationPort_usb_string_send("printform_PrintPurchase() 26", "", "");
//#endif
//				reciept_paper_printDateTime(pTranInfo);
//			}
//			else {
//				;//if isoSale exists, datetime has been printed in terminal id line
//
//#ifdef DEBUG_LEVEL_ON_PRINTER
//				communicationPort_usb_string_send("printform_PrintPurchase() 27", "", "");
//#endif
//
//			}
			reciept_paper_printDateTime(pTranInfo);
		}
		//=========================================================================================================================
		if (pv_IsPrintingRemnent(pTranInfo)) {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			//=====================================================================================================================
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (amtDis > 0) {
					char sAmtDis[12 + 1] = { 0 };
					sprintf(sAmtDis, "%012d", _nOriginalAmount);

					printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
					sprintf(sAmtDis, "%012d", amtDis);

					printform_PrintAmount(IDS_PRINT_DISCOUNT_AMT, sAmtDis, 0);
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
			}
			//=====================================================================================================================
			if ((nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT)
				&&
				(((_discountIndex > 0) && (_nMerchantAmt > 0)) && (!project_jahadKala_isActive()))) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				char amount[12 + 1];
				if (_nMerchantAmt > 0) {
					char amountDiscount[12 + 1];

					if (atoi(pTranInfo->amount) == _nOriginalAmount) {
						sprintf(amountDiscount, "%012d", _nOriginalAmount);
						printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, amountDiscount, 0);
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					}
					sprintf(amountDiscount, "%012d", _nMerchantAmt);
					printform_PrintAmount(IDS_PRINT_SHARE_AMOUNT, amountDiscount, 0);
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				sprintf(amount, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, amount, 1);
			}
			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[12 + 1];
				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, amt, 1);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			else {
				if (pTranInfo->cIsoMsgType == isoSubsidy && (project_subsidy_getStatus() == PROJECT_IS_ACTIVE)) {
					reciept_paper_printSubsidyAmount(pTranInfo);
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
				else if ((pTranInfo->cIsoMsgType == isoKishLoverFirstMarketFinancial) && (project_kishLoverFirstMarket_isActive() == true)) {
					printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
				}
				else if ((pTranInfo->cIsoMsgType == isoKishLoverSecondMarketFinancial) && (project_kishLoverSecondMarket_isActive() == true)) {
					reciept_paper_printKishLoverSecondMarketAmount(pTranInfo);
				}
				else {
					printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				}
			}
			//=====================================================================================================================
			if (transaction_isKahroba(pTranInfo) && pTranInfo->cIsoMsgType == isoEmvFinancial) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				printform_PrintField(IDS_KAHROBA_APPLICATION_LABEL, pTranInfo->kahroba.applicationLable);
				printform_PrintField(IDS_KAHROBA_APPLICATION_ID, pTranInfo->kahroba.applicationId);
				printform_PrintField(IDS_KAHROBA_CRYPTOGRAM, pTranInfo->kahroba.applicationCryptogram);
				reciept_paper_printPinRequirement(pTranInfo);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			//=====================================================================================================================
			printform_PrintResponseCode(pTranInfo);
			//=====================================================================================================================
			if (pTranInfo->testStatus) {
				printer_feedPaper();
				reciept_paper_printSignalStrength();
				switch (deviceModel) {
				case DEVICE_MODEL_S80_COLOR:
				case DEVICE_MODEL_S80_MONO:
				case DEVICE_MODEL_S80_MONO_GPRS:
				case DEVICE_MODEL_S80_COLOR_GPRS:
				case DEVICE_MODEL_S58_COLOR:
				case DEVICE_MODEL_S58_MONO:
					break;
				default:
					reciept_paper_printBatteryStatus();

				}
				reciept_paper_printPiccStatus(pTranInfo->piccStatus);

				reciept_paper_printConnectionType();

				printer_arabic_setReverseModePrinting(1, 1);
				printer_PrintLine("  ", 'L');
				printer_PrintLine("  ", 'L');
				printer_arabic_setReverseModePrinting(0, 0);
			}
			//=====================================================================================================================
			if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				if (terminalConfig.receiptSignStatus == 1) {
					debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
					int i = 0;
					strcpy(buffer, stringsResource_getStringContent(IDS_MENU2_RECEIPT_SIGN));
					printer_PrintLine(buffer, 'C');
					if (terminalConfig.ReceiptSignLines == 4) {
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 8) {
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 12) {
						debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
				}
			}
			//=====================================================================================================================
			printform_printBrandFooter();
			//=====================================================================================================================
		}
		else {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			printform_PrintResponseCode(pTranInfo);
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return true;
			//return printform_printForce(false,false);
		}
		//=========================================================================================================================
		printform_printForce(false, false);
		//=========================================================================================================================
		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return true;
		}
		else {
		skipCust:
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk) {
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return true;
			}
			if (terminalConfig_getMerchantRecieptStatus()) {
				timer_setTimeOut(&menuTimer, 5 SECONDS);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
				pTranInfo->nPrintType = PRINT_TYPE_FULL;
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				ret = false;
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			}
			else {
				//sendtrans:
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				return true;
			}
		}
		//=========================================================================================================================
	}
	debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	return ret;
}
bool printForm_bakery_printHeader() {
	return true;
}
bool printForm_bakery_printBody() {
	return true;
}
bool printForm_bakery_printFooter() {
	return true;
}
void printform_printBakaryCustomerCurrentTurn() {
	switch (projectOfBakery.status) {
	case ALGORITHM_TYPE_IS_EXIST:
	{
		char buffer[64];
		char snBuff[32];
		memset(buffer, 0, 64);
		memset(snBuff, 0, 32);


		//===================================================================================================
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		strcpy(snBuff, "\x91\xf5\xaa\x20\x96\x93\xf8\xf7");
		fontManagement_arabic_convertStringToPaxPS(snBuff, -1, 1);
		sprintf(buffer, "%s:  %d", snBuff, projectOfBakery.currentTurn);
		//==================================================================================================

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 5);
		//strcpy(snBuff, "\x91\xf5\xaa\x20\x96\x93\xf8\xf7");
		//fontManagement_arabic_convertStringToPaxPS(snBuff, -1, 1);
		//sprintf(buffer, "%s:  %d", "\x91\xf5\xaa\x20\x96\x93\xf8\xf7", algorithmTypeForBakery.currentTurn);

		//==================================================================================================




		//printer_PrintLine(buffer, 'c');
		printer_PrintLineRev(buffer);



		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	}
	break;

	case ALGORITHM_TYPE_IS_NOT_EXIST:
		break;
	}
}
void printform_printTurningCustomerCurrentTurn() {
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
	{
		char buffer[64];
		char snBuff[32];
		memset(buffer, 0, 64);
		memset(snBuff, 0, 32);


		//===================================================================================================
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		strcpy(snBuff, "\x91\xf5\xaa\x20\x96\x93\xf8\xf7");
		fontManagement_arabic_convertStringToPaxPS(snBuff, -1, 1);
		sprintf(buffer, "%s:  %d", snBuff, terminalConfig.businessSetting.turningRatingsSetting.currentTurn);
		//==================================================================================================

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 5);
		//strcpy(snBuff, "\x91\xf5\xaa\x20\x96\x93\xf8\xf7");
		//fontManagement_arabic_convertStringToPaxPS(snBuff, -1, 1);
		//sprintf(buffer, "%s:  %d", "\x91\xf5\xaa\x20\x96\x93\xf8\xf7", algorithmTypeForBakery.currentTurn);

		//==================================================================================================
		printer_PrintLineRev(buffer);
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	}
	break;

	case false:
		break;
	}
}
bool printform_printCurrentTurnOfBakery( Transaction* pTranInfo, int nPrintNumber) {
	printform_PrintHeader(terminalConfig_getMainTerminalId());
	PrnStr("\n");
	printform_printBakaryCustomerCurrentTurn();
	PrnStr("\n\n");
	printform_printCurrentDateTime();
	PrnStr("\n");

	projectOfBakery.printingTurnStatus = true;
	printform_printBrandFooter();
	projectOfBakery.printingTurnStatus = false;
	return true;
}
bool printform_printCurrentTurnOfBusinessTurning(Transaction* pTranInfo, int nPrintNumber) {
	printform_PrintHeader(terminalConfig_getMainTerminalId());
	PrnStr("\n");
	printform_printTurningCustomerCurrentTurn();
	PrnStr("\n\n");
	printform_printCurrentDateTime();
	PrnStr("\n");
	terminalConfig.businessSetting.turningRatingsSetting.printingTurnStatus = true;
	printform_printBrandFooter();
	terminalConfig.businessSetting.turningRatingsSetting.printingTurnStatus = false;
		return true;
}
bool printform_printIsacoPurchase(Transaction* pTranInfo, int nPrintNumber) {
	//int nPrintNumber = CUSTOMER_PRINT;
	char buffer[64];
	bool ret = false;
	bool bNoAsk = false;

	if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
			printform_PrintHeader(pTranInfo->terminalId);
		//}
	}

	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		goto skipCust;
	}
	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		bNoAsk = true;
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	}

	for (; nPrintNumber < 2; nPrintNumber++) {
		if (pv_IsPrintingHeader(pTranInfo)) {
			if (nPrintNumber == 1)
				printform_PrintHeader(pTranInfo->terminalId);

			if (_CharityIndex > 0 && _CharityParentIndex > 0) {
				char buf[64] = { 0 };
				strcpy(buf, (char *)projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].uName);
				fontManagement_arabic_convertStringToPaxPS(buf, -1, 1);
				strcpy(buffer, buf);
			}
			else {
				if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
					strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
				}
				else {
					if (pTranInfo->cIsoMsgType == isoIsacoVerify) {
						strcpy(buffer, stringsResource_getStringContent(IDS_ISACO_SALE_INQUIERY));
					}
					else {
						strcpy(buffer, stringsResource_getStringContent(IDS_SALE_ISACO));
					}
				}
			}
			strcat(buffer, " - ");
			strcat(buffer, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_CUSTOMER_RECEIPT : IDS_STORE_RECEIPT));
			//////TODO: These line has been commented by Moslehi for deleting highlighting
			////printer_PrintLineRev(buffer);
			//printer_PrintLine(buffer, 'c');
			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_PrintLineRev(buffer);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_PrintLine(buffer, 'c');
				break;
			}


			reciept_paper_printTerminalId(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(IDS_POS_ID, pTranInfo->posId);
			}
			//reciept_paper_printMerchantId(pTranInfo);
			reciept_paper_printCardNumber(pTranInfo);



			if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
				int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
				if (nDataLength > 377) {
					char szData[64] = { 0 };
					strncpy(szData, pTranInfo->saleId, 15);
					printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);
					strcpy(szData, pTranInfo->saleId + 15);
					printer_PrintLine(szData, 'l');
				}
				else
					printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
			}

			reciept_paper_printRrnAndTraceNumber(pTranInfo);

			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
				int oilType = 0;
				char szText[128] = { 0 };
				char szTemp[20] = { 0 };

				if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
					oilType = GetNameOilTran(Tran_Gas_Info->oilType);
					if (Tran_Gas_Info->nGasSaleType == 1) {		//cylinder
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_SILANDR));
						strcat(szText, "\x20\x20");
						sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
						strcat(szText, szTemp);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
					}
					else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
					}
				}
				else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
					oilType = GetNameOilTran(Tran_Oil_Info->oilType);
					strcpy(szText, Tran_Oil_Info->nOil);
					strcat(szText, "\x20\x20");
					strcat(szText, stringsResource_getStringContent(IDS_LITER));
				}
				strcat(szText, "\x20\x20");
				strcat(szText, stringsResource_getStringContent(oilType));

				if (pTranInfo->cIsoMsgType == isoOilSale) {
					if (strlen(pTranInfo->balance) > 0) {
						strcat(szText, "\x20");
						strcat(szText, "-");
						strcat(szText, stringsResource_getStringContent(IDS_REPORTS_OIL_REMAINING));
						strcat(szText, "\x20");
						strcat(szText, pTranInfo->balance);
						strcat(szText, "\x20");
						strcat(szText, stringsResource_getStringContent(IDS_LITER));
					}
				}

				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
				printer_PrintLine(szText, 'c');
				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
			}
			reciept_paper_printDateTime(pTranInfo);
			//printform_PrintResponseCode(pTranInfo);
		}

		//============================================================================================
		if (pTranInfo->cIsoMsgType == isoIsacoFinancial || pTranInfo->cIsoMsgType == isoIsacoVerify) {
			reciept_paper_printFactorNumberAndServiceCode(pTranInfo);
		}
		//============================================================================================

		if (pv_IsPrintingRemnent(pTranInfo)) {
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);

				if (amtDis > 0) {
					char sAmtDis[13];
					sprintf(sAmtDis, "%012d", _nOriginalAmount);

					printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
					sprintf(sAmtDis, "%012d", amtDis);

					printform_PrintAmount(IDS_PRINT_DISCOUNT_AMT, sAmtDis, 0);
				}
			}

			if ((nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) && (_discountIndex > 0) && (_nMerchantAmt > 0)) {
				char szAmt[13];
				if (_nMerchantAmt > 0) {
					char sAmtDis[13];

					if (atoi(pTranInfo->amount) == _nOriginalAmount) {
						sprintf(sAmtDis, "%012d", _nOriginalAmount);

						printform_PrintAmount(IDS_PRINT_WHOLE_AMOUNT, sAmtDis, 0);
					}
					sprintf(sAmtDis, "%012d", _nMerchantAmt);

					printform_PrintAmount(IDS_PRINT_SHARE_AMOUNT, sAmtDis, 0);
				}
				sprintf(szAmt, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, szAmt, 1);
			}
			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[12 + 1];
				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, amt, 1);
			}
			else {
				printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
			}
			printform_PrintResponseCode(pTranInfo);
			if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
				if (terminalConfig.receiptSignStatus == 1) {
					int i = 0;
					strcpy(buffer, stringsResource_getStringContent(IDS_MENU2_RECEIPT_SIGN));
					printer_PrintLine(buffer, 'C');
					if (terminalConfig.ReceiptSignLines == 4) {
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 8) {
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 12) {
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
				}
			}
			
			

			switch (pTranInfo->cIsoMsgType) {
			case isoIsacoInquiry:
			case isoIsacoFinancial:
			case isoIsacoVerify:
				printer_printSpecialServicesLogo();
				break;
			}

			printform_printBrandFooter();

		}
		else {
			printform_PrintResponseCode(pTranInfo);
			return true;
			//return printform_printForce(false,false);
		}
		printform_printForce(false, false);

		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			return true;
		}
		else {
		skipCust:
			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk)
				return true;
			if (terminalConfig_getMerchantRecieptStatus())
				timer_setTimeOut(&menuTimer, 5 SECONDS);
			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, IDS_PRINT_STORE_RECEIPT_1, IDS_PRINT_STORE_RECEIPT_2)) {
				pTranInfo->nPrintType = PRINT_TYPE_FULL;
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				ret = false;
			}
			else {
			//sendtrans:
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				return true;
			}
		}
	}
	return ret;
}

void reciept_billPaymentType(char* billID, char* outputBillType) {

	char szBillId[128];
	char serviceCode;

	strcpy(szBillId, billID);

	serviceCode = szBillId[strlen(szBillId) - 2];

	switch (serviceCode)
	{
	case WATER_BILLS_ID: // water
		strcpy(outputBillType, stringsResource_getStringContent(IDS_WATER_BILLS_ID));
		break;
	case ELECT_BILLS_ID:// electricity
		strcpy(outputBillType, stringsResource_getStringContent(IDS_ELECT_BILLS_ID));

		break;
	case GAS_BILLS_ID:// gas
		strcpy(outputBillType, stringsResource_getStringContent(IDS_GAS_BILLS_ID));

		break;
	case PHONE_BILLS_ID://phone	
		strcpy(outputBillType, stringsResource_getStringContent(IDS_PHONE_BILLS_ID));

		break;
	case MOBILE_BILLS_ID:// mobile
		strcpy(outputBillType, stringsResource_getStringContent(IDS_MOBILE_BILLS_ID));

		break;
	case SHAHR_BILLS_ID://SHAHRDARI	
		strcpy(outputBillType, stringsResource_getStringContent(IDS_SHAHR_BILLS_ID));
		break;
		//case '8':
		//case '9':
	default:
		break;
	}
}
bool printform_PrintBillpayment(Transaction* transaction, char bStore) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("printform_PrintBillpayment() 1", "", ""); 
	communicationPort_usb_int_sendAsDecimal("printform_PrintBillpayment() 2, bStore: ", bStore, "");
#endif
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);
	
	char billType[32] = { 0 };
	char buffer[64] = { 0 };
	printform_PrintHeader(transaction->terminalId);
	if (pv_IsPrintingHeader(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("printform_PrintBillpayment() 4", "", "");
#endif
		reciept_billPaymentType(transaction->billId, billType);
		strcpy(buffer, billType);
		strcat(buffer, " - ");
		switch (bStore) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("printform_PrintBillpayment() 5", "", "");
#endif
			strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_RECEIPT));
			break;
		case RECIEPT_PAPER_FOR_AGAIN:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("printform_PrintBillpayment() 6", "", "");
#endif
			strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("printform_PrintBillpayment() 7", "", "");
#endif
			strcat(buffer, stringsResource_getStringContent(IDS_STORE_RECEIPT));
			break;
		}
		

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		
		////TODO: This line has been commented by Moslehi for deleting highlighting
		////printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'c');
		switch (terminalConfig_getPaperRecieptHighLightStatus()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_PrintLineRev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_PrintLine(buffer, 'c');
			break;
		}

		
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(IDS_POS_ID, transaction->posId);
		}
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTerminalIdAndDateTime(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

		//reciept_paper_printMerchantId(transaction);
		printform_PrintField(IDS_PRINT_BILLID, transaction->billId);
		printform_PrintField(IDS_PRINT_BILLAMOUNT, transaction->payId);
		reciept_paper_printCardNumber(transaction);
		reciept_paper_printRrnAndTraceNumber(transaction);
		reciept_paper_printDateTime(transaction);

	}
	if (pv_IsPrintingRemnent(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("printform_PrintBillpayment() 8", "", "");
#endif
		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, transaction->amount, 1);

		
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTitleAndResponseCode(transaction, bStore);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_PrintResponseCode(transaction);
		printform_printBrandFooter();
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		return printform_printForce(pv_IsPrintingRemnent(transaction), false);
	}
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("printform_PrintBillpayment() 9", "", "");
#endif
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//reciept_paper_printTitleAndResponseCode(transaction, bStore);
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	printform_PrintResponseCode(transaction);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	return printform_printForce(false, false);
}
void printform_PrintIssuerName(const char* szBin) {
	char szTemp[64], szTemp2[256];
	int len, len2, len3;
	strcpy(szTemp, stringsResource_getCardIssuerBankStringContent(szBin));
	sprintf(szTemp2, "%s:", stringsResource_getStringContent(IDS_CARD_ISSUER));

	len = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)szTemp);
	len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)szTemp2);
	len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)"\x20");

	while (len + len2 + len3 < 380) {
		strcat(szTemp2, "\x20");
		len2 += len3;
	}
	strcat(szTemp2, szTemp);
	printer_PrintLine(szTemp2, 'r');
}
bool reciept_paper_printNormalCharge(Transaction* transaction, int nPrintNumber) {

	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);
		printform_PrintHeader(transaction->terminalId);
    if (pv_IsPrintingHeader(transaction)){
		reciept_paper_printTitleOfChargeType(transaction, nPrintNumber);
		//if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		//}
		reciept_paper_printVoucherId(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printVoucherIdAndDateTime(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printAmountAndOperator(transaction);
		reciept_paper_printCardNumber(transaction);
		reciept_paper_printRrnAndTraceNumber(transaction);
		reciept_paper_printDateTime(transaction);
		//printform_PrintResponseCode(pTranInfo);
    }
    if (pv_IsPrintingRemnent(transaction)) {
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD);


		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, transaction->amount, 1);


		switch (nPrintNumber) {
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			break;
		default:
			printform_PrintField(IDS_PRINT_CHARGE_CODE, transaction->chargeCode);
			break;
		}

		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
        printform_PrintField(IDS_PRINT_CHARGE_SERIAL, transaction->serialCode);
		
		switch (transaction->OperatorType) {
		case OPERATOR_MTN:
			printer_PrintLine(stringsResource_getStringContent(IDS_PRINT_CHARGE_CODE_IRANCELL), 'C');
			break;
		case OPERATOR_MCI:
			printer_PrintLine(stringsResource_getStringContent(IDS_PRINT_CHARGE_CODE_HAMRAH_AVVAL), 'C');
			break;
		case OPERATOR_RTL:
			printer_PrintLine(stringsResource_getStringContent(IDS_PRINT_CHARGE_CODE_RIGHTEL), 'C');
			break;
		}

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTitleAndResponseCode(transaction, nPrintNumber);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_PrintResponseCode(transaction);
		printform_printBrandFooter();
		return printform_printForce(pv_IsPrintingRemnent(transaction), false);
    }
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//reciept_paper_printTitleAndResponseCode(transaction, nPrintNumber);
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	printform_PrintResponseCode(transaction);
    return printform_printForce(false,false);
}

bool reciept_paper_printDirectCharge(Transaction* transaction, int nPrintNumber) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("reciept_paper_printDirectCharge() 1", "", "");
#endif

	char buffer[64] = { 0 };
	char mobileNumber[11 + 1] = { 0 };
	printform_PrintHeader(transaction->terminalId);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);
	if (pv_IsPrintingHeader(transaction)) {

		//if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		//}
		reciept_paper_printTitleOfChargeType(transaction, nPrintNumber);
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(IDS_POS_ID, transaction->posId);
		}
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTerminalIdAndDateTime(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//reciept_paper_printMerchantId(transaction);
		reciept_paper_printCardNumber(transaction);
		reciept_paper_printRrnAndTraceNumber(transaction);
		reciept_paper_printDateTime(transaction);
		////printform_PrintResponseCode(transaction);
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("reciept_paper_printDirectCharge() 2", "", "");
#endif
	}
	if (pv_IsPrintingRemnent(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("reciept_paper_printDirectCharge() 3", "", "");
#endif
		memset(mobileNumber, 0, sizeof(mobileNumber));
		memcpy(mobileNumber, transaction->saleId, 11);
		printform_PrintField(IDS_CHARGE_MOBILE_NO_2, mobileNumber);

		memset(buffer, 0, sizeof(buffer));
		strcpy(buffer, stringsResource_getStringContent(IDS_DIRECT_CHARGE_TYPE_2));
		switch (transaction->OperatorType) {
		case OPERATOR_MTN:
			strcat(buffer, stringsResource_getStringContent(IDS_CHARGE_DIRECT_WONDERFUL));
			break;
		case OPERATOR_MCI:
			strcat(buffer, stringsResource_getStringContent(IDS_CHARGE_DIRECT_NORMAL));
			break;
		case OPERATOR_RTL:
			strcat(buffer, stringsResource_getStringContent(IDS_CHARGE_DIRECT_SENSATIONAL));
			break;
		}
		printer_PrintLine(buffer, 'C');

		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, transaction->amount, 1);

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTitleAndResponseCode(transaction,nPrintNumber);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_PrintResponseCode(transaction);
		printform_printBrandFooter();
		return printform_printForce(pv_IsPrintingRemnent(transaction), false);
	}
	
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//reciept_paper_printTitleAndResponseCode(transaction, nPrintNumber);
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	
	printform_PrintResponseCode(transaction);
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("reciept_paper_printDirectCharge() 4", "", "");
#endif
	return printform_printForce(false, false);
}
//This is test  function for get balance
bool reciept_paper_printAccountBalance(Transaction* pTranInfo) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("reciept_paper_printAccountBalance() 1", "", "");
	communicationPort_usb_int_sendAsDecimal("reciept_paper_printAccountBalance() 2, transaction->cIsoMsgType: ", pTranInfo->cIsoMsgType, "");
	communicationPort_usb_int_sendAsDecimal("reciept_paper_printAccountBalance() 3, transaction->actionCode: ", pTranInfo->actionCode, "");
#endif



	//----------------------------------------------------------------------------------------------------------------
	if (pv_IsPrintingHeader(pTranInfo)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("reciept_paper_printAccountBalance() 3", "", "");
#endif
		printform_PrintHeader(pTranInfo->terminalId);


		//switch (pTranInfo->cIsoMsgType)	{
		//case isoOilBalance:
		//	strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_OIL_BALANCE));
		//	break;
		//case isoOilEstelam:
		//	strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_OIL_ESTELAM));
		//	break;
		//case isoTermeCardInquiry:
		//	strcpy(buffer, stringsResource_getStringContent(IDS_BALANCE_TERME));
		//	break;
		//default:
		//	strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_BALANCE));
		//	break;
		//}
		//
		//strcat(buffer, " - ");
		//strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_RECEIPT));
		////fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		//
		////////TODO: This below line has been commented by Moslehi for deleting highlighting amount line
		//////printer_PrintLineRev(buffer);
		////printer_PrintLine(buffer, 'c');
		//switch (terminalConfig_getPaperRecieptHighLightStatus()) {
		//case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		//	printer_PrintLineRev(buffer);
		//	break;
		//case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		//	printer_PrintLine(buffer, 'c');
		//	break;
		//}

		
		
		if (pTranInfo->cIsoMsgType != isoBalanceInquiry) {
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 4", "", "");
#endif
			reciept_paper_printTerminalId(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(IDS_POS_ID, pTranInfo->posId);
			}
		}
		else {
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 5", "", "");
#endif
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_printTerminalIdAndDateTime(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(IDS_POS_ID, pTranInfo->posId);
			}
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		}
		//reciept_paper_printTerminalId(pTranInfo);
		

		//reciept_paper_printMerchantId(pTranInfo);

		reciept_paper_printCardNumber(pTranInfo);

		reciept_paper_printRrnAndTraceNumber(pTranInfo);

		if (pTranInfo->cIsoMsgType != isoBalanceInquiry) {
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 6", "", "");
#endif
			reciept_paper_printDateTime(pTranInfo);
		}
		else {
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 7", "", "");
#endif
		}
		
		//reciept_paper_printDateTime(pTranInfo);
		////printform_PrintResponseCode(pTranInfo);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (pv_IsPrintingRemnent(pTranInfo)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("reciept_paper_printAccountBalance() 8", "", "");
#endif
		switch (pTranInfo->cIsoMsgType) {
		case isoBalanceInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 9", "", "");
#endif
			//printform_PrintAmount(IDS_PRINT_BALANCE, pTranInfo->balance, 2);
			reciept_paper_printAmountOfBalanceInquiryWithField63(pTranInfo);
			break;
		case isoTermeCardInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 10", "", "");
#endif
			printform_PrintAmount(IDS_PRINT_BALANCE, pTranInfo->balance, 2);
			break;
		case isoOilBalance:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 11", "", "");
#endif
			printform_PrintVolum(IDS_PRINT_BALANCE_VOLUM, pTranInfo->balance, 2);
			break;
		case isoOilEstelam:
		{
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 12", "", "");
#endif
			int oilType = 0;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (Tran_Gas_Info->nGasSaleType != 0) {//Gas 
				oilType = GetNameOilTran(Tran_Gas_Info->oilType);
				if (Tran_Gas_Info->nGasSaleType == 1) {//cylinder
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_SILANDR));
					strcat(szText, "\x20\x20");
					sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					strcat(szText, szTemp);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
				}
				else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
				}
			}
			else {//Oil			
				oilType = GetNameOilTran(Tran_Oil_Info->oilType);
				strcpy(szText, Tran_Oil_Info->nOil);
				strcat(szText, "\x20");
				strcat(szText, stringsResource_getStringContent(IDS_LITER));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, stringsResource_getStringContent(oilType));

			//if(printer_arabic_getStringWidthBasedOnCurrentPrinterFont(szText) < 380)
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);

			//////TODO: These lines has been commented by Moslehi for deleting highlighting amount line
			////printer_PrintLineRev(szText);
			//printer_PrintLine(szText, 'C');
			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_PrintLineRev(szText);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_PrintLine(szText, 'C');
				break;
			}


			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		}
		break;
		}
		//=========================================================================================================================
		switch (pTranInfo->cIsoMsgType) {
		case isoBalanceInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 13", "", "");
#endif
			

			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);


			break;
		default:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 14", "", "");
#endif
			printform_PrintResponseCode(pTranInfo);
			break;
		}
		//printform_PrintResponseCode(pTranInfo);
		 
		//=========================================================================================================================
		switch (pTranInfo->cIsoMsgType) {
		case isoBalanceInquiry:
		case isoTermeCardInquiry:
			printer_PrintLine(stringsResource_getStringContent(IDS_PRINT_BALANCE_WAGE), 'C');
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 15", "", "");
#endif
			break;
		}//=========================================================================================================================
		printform_printBrandFooter();
		//=========================================================================================================================
		return printform_printForce(false, false);
	}
	else {
		//printform_PrintResponseCode(pTranInfo);
		switch (pTranInfo->cIsoMsgType) {
		case isoBalanceInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 16", "", "");
#endif
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

			break;
		default:
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printAccountBalance() 17", "", "");
#endif
			printform_PrintResponseCode(pTranInfo);
			break;
		}


		//return true;
	}

	return printform_printForce(false, false);
}
//This is mainfunction for shortenning reciept paper

void setOilBalanceTitle(char* buffer) {
	switch (Tran_Oil_Info->oilType)
	{
	case OILTYPE_GASOLINE:	
		sprintf(buffer, "%s", stringsResource_getStringContent(IDS_BALANCE_GASOLINE));
		break;
	case OILTYPE_FAMWHITEOIL:
		sprintf(buffer, "%s", stringsResource_getStringContent(IDS_BALANCE_FAMWHITEOIL));
		break;
	case OILTYPE_GASOIL:	
		sprintf(buffer, "%s",stringsResource_getStringContent(IDS_BALANCE_GASOIL));
		break;
	case OILTYPE_FUELOIL:	
		sprintf(buffer, "%s", stringsResource_getStringContent(IDS_BALANCE_FUELOIL));
		break;
	case OILTYPE_WHITEOIL:	
		sprintf(buffer, "%s",stringsResource_getStringContent(IDS_BALANCE_WHITEOIL));
		break;
	case OILTYPE_FAMLIQGAS:		
		sprintf(buffer, "%s ", stringsResource_getStringContent(IDS_BALANCE_FAMLIQGAS));
		break;
	case OILTYPE_LIQGAS	:	
		sprintf(buffer, "%s ", stringsResource_getStringContent(IDS_BALANCE_LIQGAS));
		break;
	case OIL_TYPE_NON_SUBSIDIZED_LIQUEFIED_GAS:
		sprintf(buffer, "%s",stringsResource_getStringContent(IDS_BALANCE_NON_SUBSIDIZED_LIQUEFIED_GAS));
		break;
	case OIL_TYPE_AUTOMATIVE_LIQUID_GAS	:	
		sprintf(buffer, "%s",stringsResource_getStringContent(IDS_BALANCE_AUTOMOBILE_LIQUID_GAS));
		break;
	default:
		strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_OIL_BALANCE));
		break;
	}
	
}

bool printform_PrintBalance(Transaction* pTranInfo) {
	debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, "printform_PrintBalance() 1, ", "pTranInfo->cIsoMsgType: %hhd", pTranInfo->cIsoMsgType);

	printform_PrintHeader(pTranInfo->terminalId);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	char buffer[64];
	char tmp[32];
	//----------------------------------------------------------------------------------------------------------------
	if (pv_IsPrintingHeader(pTranInfo)) {
		debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, "printform_PrintBalance() 2", NULL);
		switch (pTranInfo->cIsoMsgType) {
		case isoOilBalance:
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, "printform_PrintBalance() 3", NULL);
			setOilBalanceTitle(buffer);
			break;
		case isoOilEstelam:
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, "printform_PrintBalance() 4", NULL);
			strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_OIL_ESTELAM));
			break;
		case isoTermeCardInquiry:
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, "printform_PrintBalance() 5", NULL);
			strcpy(buffer, stringsResource_getStringContent(IDS_BALANCE_TERME));
			break;
		default:
			debug_sendToPort(DEBUG_LEVEL_ON_PRINTER_VALUE, __FILE__, __func__, __LINE__, "printform_PrintBalance() 6", NULL);
			strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_BALANCE));
			break;
		}

		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_RECEIPT));
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);


		switch (terminalConfig_getPaperRecieptHighLightStatus()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_PrintLineRev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_PrintLine(buffer, 'c');
			break;
		}



		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}


		//reciept_paper_printMerchantId(pTranInfo);

		reciept_paper_printCardNumber(pTranInfo);

		reciept_paper_printRrnAndTraceNumber(pTranInfo);

		reciept_paper_printDateTime(pTranInfo);
		//printform_PrintResponseCode(pTranInfo);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (pv_IsPrintingRemnent(pTranInfo)) {
		switch (pTranInfo->cIsoMsgType) {
		case isoBalanceInquiry:
		case isoTermeCardInquiry:
			printform_PrintAmount(IDS_PRINT_BALANCE, pTranInfo->balance, 2);
			break;
		case isoOilBalance:
			printform_PrintVolum(IDS_PRINT_BALANCE_VOLUM, pTranInfo->balance, 2);
			break;
		case isoOilEstelam:
		{
			int oilType = 0;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (Tran_Gas_Info->nGasSaleType != 0) {//Gas 
				oilType = GetNameOilTran(Tran_Gas_Info->oilType);
				if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_SILADR) {//cylinder
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_SILANDR));
					strcat(szText, "\x20\x20");
					sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					strcat(szText, szTemp);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
				}
				else if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_BULK) {//Bulk
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
				}
			}
			else {//Oil			
				oilType = GetNameOilTran(Tran_Oil_Info->oilType);
				strcpy(szText, Tran_Oil_Info->nOil);
				strcat(szText, "\x20");
				strcat(szText, stringsResource_getStringContent(IDS_LITER));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, stringsResource_getStringContent(oilType));

			//if(printer_arabic_getStringWidthBasedOnCurrentPrinterFont(szText) < 380)
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);

			//////TODO: These lines has been commented by Moslehi for deleting highlighting amount line
			////printer_PrintLineRev(szText);
			//printer_PrintLine(szText, 'C');
			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_PrintLineRev(szText);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_PrintLine(szText, 'C');
				break;
			}


			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		}
		break;
		}
		printform_PrintResponseCode(pTranInfo);

		switch (pTranInfo->cIsoMsgType) {
		case isoBalanceInquiry:
		case isoTermeCardInquiry:
			printer_PrintLine(stringsResource_getStringContent(IDS_PRINT_BALANCE_WAGE), 'C');
			break;
		}
		printform_printBrandFooter();
		return printform_printForce(false, false);
	}
	else {
		printform_PrintResponseCode(pTranInfo);
		return true;
	}

	return printform_printForce(false, false);
}
void reciept_paper_printTitleOfChargeType(Transaction* transaction, int bSec) {
	char buffer[64] = { 0 };
	//=============================================================================================================================
	if (transaction->cIsoMsgType == isoDirectCharge) {
		strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_MOBILE_DIRECT_CHARGE));
	}
	else {
		strcpy(buffer, stringsResource_getStringContent(IDS_PRINT_CHARGE_PURCHASE));
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (bSec) {
	case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
	case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_RECEIPT));
		break;
	case RECIEPT_PAPER_FOR_AGAIN:
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
		break;
	case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
	case RECIEPT_PAPER_IS_FOR_MERCHANT:
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_STORE_RECEIPT));
		break;
	}
	//if (bSec) {
	//	strcat(buffer, " - ");
	//	strcat(buffer, stringsResource_getStringContent((bSec == 1) ? IDS_PRINT_SECONDARY_RECEIPT : IDS_CUSTOMER_RECEIPT));
	//}
	//-----------------------------------------------------------------------------------------------------------------------------
	
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
	
	//////TODO: These lines has been commented by Moslehi for deleting highlighting 
	////printer_PrintLineRev(buffer);
	//printer_PrintLine(buffer, 'c');
	switch (terminalConfig_getPaperRecieptHighLightStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_PrintLineRev(buffer);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printer_PrintLine(buffer, 'c');
		break;
	}
	//=============================================================================================================================
	
	// printer_PrintLine(buffer, 'C');
	 //fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
}

void reciept_paper_printAmountAndOperator(Transaction* pTranInfo) {
	char buffer[64];
	char buffAmt[16];
	char buffAmt2[16];
	int nMessageID = 0;
	char* p = pTranInfo->balance;

	switch (pTranInfo->OperatorType) {
	case OPERATOR_MTN:
		nMessageID = IDS_PRINT_CHARGE_IRANCELL;
		break;
	case OPERATOR_MCI:
		nMessageID = IDS_PRINT_CHARGE_HAMRAH_AVVAL;
		break;
	default:
		nMessageID = IDS_PRINT_CHARGE_RIGHTEL;
		break;
	}

	while (*p == '0') p++;
	strcpy(buffAmt, *p ? p : "0");

	common_ThousandsGroup(buffAmt, buffAmt2);
	sprintf(buffer, "%s %s", buffAmt2, stringsResource_getStringContent(IDS_CUSTOMER_BILLPAYMENT_RIAL));
	{
		int nFieldNameLength;
		int nDataLength;
		int nSpaceLen;
		char *szFieldName = stringsResource_getStringContent(nMessageID);
		char szTemp[256];

		nFieldNameLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)szFieldName);
		nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)buffer);
		nSpaceLen = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)"\x20");

		strcpy(szTemp, buffer);

		while (nFieldNameLength + nDataLength + nSpaceLen < 380) {
			strcat(szTemp, "\x20");
			nFieldNameLength += nSpaceLen;
		}
		strcat(szTemp, szFieldName);

		printer_PrintLine(szTemp, 'R');
	}
}
void printform_PrintFactorNumber(int FactorNumber) {
	char szTemp[25] = { 0 };
	sprintf(szTemp, "%d", FactorNumber);
	printform_PrintField(IDS_FACTOR_NUMBER, szTemp);
}
bool printform_PrintPeymentReversal( Transaction* lpTran) {
	if (pv_IsPrintingRemnent(lpTran)) {
		memset(m_PrintText, NULL, sizeof(m_PrintText));

		printform_PrintHeader(lpTran->terminalId);

		printform_PrintLineResource(IDS_PRINT_CUSTORMER_PEYMENT_REFOUND, 'C');

		printform_PrintLineResource(IDS_CUSTOMER_RECEIPT, 'C');

		//printform_PrintSolidLine();

		reciept_paper_printDateTime(lpTran);

		//printform_PrintSolidLine();

		reciept_paper_printCardNumber(lpTran);

		//reciept_paper_printMerchantId(lpTran);

		reciept_paper_printTerminalId(lpTran);

		if (strlen(lpTran->posId) != 0) {
			printform_PrintField(IDS_POS_ID, lpTran->posId);
		}

		printform_PrintFactorNumber(lpTran->traceNumber);

		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, lpTran->amount, 0);

		printform_PrintLineResource(IDS_PRINT_REVERSAL_SUCCESS, 'C');

		//printform_PrintSolidLine();

		printform_PrintLineResource(IDS_PRINT_THANKS, 'C');

		return printform_printForce(true, true);
	}
	else {
		return true;
	}
}

bool printform_PrintCreditReversal( Transaction* lpTran) {
	if (pv_IsPrintingRemnent(lpTran)) {
		memset(m_PrintText, NULL, sizeof(m_PrintText));

		printform_PrintHeader(lpTran->terminalId);

		printform_PrintLineResource(IDS_PRINT_CUSTORMER_CREDIT_REFOUND, 'C');

		printform_PrintLineResource(IDS_CUSTOMER_RECEIPT, 'C');

		//printform_PrintSolidLine();

		reciept_paper_printDateTime(lpTran);

		//printform_PrintSolidLine();

		reciept_paper_printCardNumber(lpTran);

		//reciept_paper_printMerchantId(lpTran);

		reciept_paper_printTerminalId(lpTran);

		if (strlen(lpTran->posId) != 0) {
			printform_PrintField(IDS_POS_ID, lpTran->posId);
		}

		printform_PrintFactorNumber(lpTran->traceNumber);

		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, lpTran->amount, 0);

		printform_PrintLineResource(IDS_PRINT_REVERSAL_SUCCESS, 'C');

		//printform_PrintSolidLine();

		printform_PrintLineResource(IDS_PRINT_THANKS, 'C');

		return printform_printForce(true, true);
	}
	else {
		return true;
	}
}

bool printform_PrintReversal(Transaction* lpTran) {
	if (pv_IsPrintingRemnent(lpTran)) {
		memset(m_PrintText, NULL, sizeof(m_PrintText));

		printform_PrintHeader(lpTran->terminalId);

		printform_PrintLineResource(IDS_MERCHANT_REVERSAL_SUCCESS1, 'C');

		printform_PrintLineResource(IDS_CUSTOMER_RECEIPT, 'C');

		////printform_PrintSolidLine();

		reciept_paper_printDateTime(lpTran);

		////printform_PrintSolidLine();

		reciept_paper_printCardNumber(lpTran);

		reciept_paper_printTerminalId(lpTran);

		if (strlen(lpTran->posId) != 0) {
			printform_PrintField(IDS_POS_ID, lpTran->posId);
		}


		//reciept_paper_printMerchantId(lpTran);
		printform_PrintFactorNumber(lpTran->traceNumber);

		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, lpTran->amount, 1);

		printform_PrintLineResource(IDS_PRINT_REVERSAL_SUCCESS, 'C');

		//printform_PrintSolidLine();

		printform_PrintLineResource(IDS_PRINT_THANKS, 'C');

		return printform_printForce(true, true);
	}
	else {
		return true;
	}
}


void printform_PrintSerialandVersion() {
	char buffer[64];
	char snBuff[32];
	char posId[32];
	memset(buffer, 0, sizeof(buffer));
	memset(snBuff, 0, sizeof(snBuff));
	ReadSN((unsigned char*)snBuff);
	sprintf(buffer, "SN: %s, VER: %s", snBuff, VERSION_GENERAL);
	printer_PrintLine(buffer, 'c');



	//=============================================================================================================================
	if (terminalConfig.businessSetting.turningRatingsSetting.status == true
		&&
		terminalConfig.businessSetting.turningRatingsSetting.printingTurnStatus == true) {
		printer_PrintLine("\n\n", 'c');
	}
	//=============================================================================================================================
	if (projectOfBakery.status == ALGORITHM_TYPE_IS_EXIST
		&&
		projectOfBakery.printingTurnStatus == true) {
		printer_PrintLine("\n\n", 'c');
	}
	//=============================================================================================================================
}
bool printform_PrintTransactionFailed(Transaction* transaction) {
	debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	switch (transaction->cIsoMsgType) {
	case isoDirectCharge:
	{
		if (transaction->actionCode == 91) {
			debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			printform_Print72Hours(transaction);
		}
	}
		break;
	case isoIsacoFinancial:
	case isoIsacoVerify:
	case isoFuelFinancial:
	case isoFuelVerify:
	{
		//case isoTermeCardFinancial:
		debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
		break;
	default:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		if (transaction_shouldItBeReversed(transaction)) {
			debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			printform_Print72Hours(transaction);
		}
	}
	break;
	}

	debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	switch (transaction->cIsoMsgType) {
	case isoIsacoInquiry:
	case isoIsacoFinancial:
	case isoIsacoVerify:
	{
		debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		printer_printSpecialServicesLogo();
	}
		break;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

	if (transaction->testStatus) {
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printer_feedPaper();
		reciept_paper_printSignalStrength();
		switch (deviceModel) {
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			break;
		default:
			reciept_paper_printBatteryStatus();

		}
		reciept_paper_printPiccStatus(transaction->piccStatus);

		reciept_paper_printConnectionType();

		printer_arabic_setReverseModePrinting(1, 1);
		printer_PrintLine("  ", 'L');
		printer_PrintLine("  ", 'L');
		printer_arabic_setReverseModePrinting(0, 0);
    }
	debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
    printform_printBrandFooter();
	debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	return printform_printForce(false, false);
}
int reciept_titleAndResponseCode_getStringOfUnsuccessfullTransaction(char* outputString, int outputStringTotalLength, Transaction* inputTransaction, int nPrintNumber) {
	switch (inputTransaction->cIsoMsgType) {
	case isoSale:
		string_copy(outputString, outputStringTotalLength, "***");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
		string_concatenate(outputString, outputStringTotalLength, "***");
		break;


	case isoBalanceInquiry:
		string_copy(outputString, outputStringTotalLength, "***");
		string_concatenate(outputString,outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER_BALANCE));
		string_concatenate(outputString,outputStringTotalLength, "-");
		string_concatenate(outputString,outputStringTotalLength, stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
		string_concatenate(outputString,outputStringTotalLength, "***");
		break;

	case isoBillPayment:
	case isoBillPaymentInq:
		if (inputTransaction->cIsoMsgType == isoBillPaymentInq && inputTransaction->actionCode == 48) {
			//string_copy(value, ARRAY_LENGTH(value), "*");
			//string_concatenate(value, ARRAY_LENGTH(value), stringsResource_getStringContent(IDS_BILLPAYMNT_RECEIPT));
			//string_concatenate(value, ARRAY_LENGTH(value), "\x28");
			//string_concatenate(value, ARRAY_LENGTH(value), stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
			//string_concatenate(value, ARRAY_LENGTH(value), "\x29");
			//string_concatenate(value, ARRAY_LENGTH(value), stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
			//string_concatenate(value, ARRAY_LENGTH(value), "*");
		}
		else {
			string_copy(outputString, outputStringTotalLength, "*");
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_BILLPAYMNT_RECEIPT));
			string_concatenate(outputString, outputStringTotalLength, "\x28");
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
			string_concatenate(outputString, outputStringTotalLength, "\x29");
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
			string_concatenate(outputString, outputStringTotalLength, "*");
		}
		break;

	case isoNormalCharge:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_PRINT_CHARGE_PURCHASE));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		switch (nPrintNumber) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_TERMINAL));
			break;
		}
		//string_concatenate(value, ARRAY_LENGTH(value), stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
		string_concatenate(outputString, outputStringTotalLength, "**");
		break;

	case isoDirectCharge:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER_MOBILE_DIRECT_CHARGE));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		switch (nPrintNumber) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_TERMINAL));
			break;
		}
		//string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
		string_concatenate(outputString, outputStringTotalLength, "**");

		break;
	}
	return 0;
}
int reciept_titleAndResponseCode_getStringOfSuccessfullTransaction(char* outputString, int outputStringTotalLength, Transaction* inputTransaction, int nPrintNumber) {
	switch (inputTransaction->cIsoMsgType) {
	case isoSale:
		string_copy(outputString, outputStringTotalLength, "***");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		string_concatenate(outputString, outputStringTotalLength, "***");
		break;
	case isoBalanceInquiry:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER_BALANCE));
		string_concatenate(outputString, outputStringTotalLength, "-");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		string_concatenate(outputString, outputStringTotalLength, "**");
		break;
	case isoBillPayment:
	case isoBillPaymentInq:
		string_copy(outputString, outputStringTotalLength, "*");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_BILLPAYMNT_RECEIPT));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		string_concatenate(outputString, outputStringTotalLength, "*");
		break;
	case isoNormalCharge:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_PRINT_CHARGE_PURCHASE));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		switch (nPrintNumber) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_TERMINAL));
			break;
		}
		//string_concatenate(value, outputStringTotalLength, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		string_concatenate(outputString, outputStringTotalLength, "**");
		break;
	case isoDirectCharge:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER_MOBILE_DIRECT_CHARGE));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		switch (nPrintNumber) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_CUSTOMER));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
			string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_MENU_TERMINAL));
			break;
		}
		//string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		string_concatenate(outputString, outputStringTotalLength, "**");


		break;
	}
	return 0;
}
void reciept_paper_printTitleAndResponseCode(Transaction* transaction, int nPrintNumber) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_int_sendAsDecimal("reciept_paper_printTitleAndResponseCode() 1: nPrintNumber: ", nPrintNumber, "");
	communicationPort_usb_int_sendAsDecimal("reciept_paper_printTitleAndResponseCode() 2: transaction->cIsoMsgType: ", transaction->cIsoMsgType, "");
#endif

	char unSucceful[128] = { 0 };
	char value[64] = { 0 };

	//Changed CommunicationError & ActionCode check orders
	if (transaction->communicationError) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 3", "", "");
#endif
		//=========================================================================================================================
		reciept_titleAndResponseCode_getStringOfUnsuccessfullTransaction(value, ARRAY_LENGTH(value), transaction, nPrintNumber);
		//=========================================================================================================================
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printer_PrintLine(value, 'c');
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//=========================================================================================================================
		switch (transaction->cIsoMsgType) {
		case isoBillPayment:
		case isoNormalCharge:
		case isoDirectCharge:
		{
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 4", "", "");
#endif
			if (transaction->communicationError) {
#ifdef DEBUG_LEVEL_ON_PRINTER
				communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 5", "", "");
#endif
				if (transaction->communicationError == COMM_ERR_RECEIVETIMEOUT || transaction->communicationError == COMM_ERR_RECEIVEERROR) {
#ifdef DEBUG_LEVEL_ON_PRINTER
					communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 6", "", "");
#endif
					char buffer[256] = { 0 };
					//sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
					//printer_PrintLine(buffer, 'c');
					
					if (transaction->cIsoMsgType == isoDirectCharge || transaction->cIsoMsgType == isoBillPayment) {
#ifdef DEBUG_LEVEL_ON_PRINTER
						communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 7", "", "");
#endif
						;
					}
					else {
#ifdef DEBUG_LEVEL_ON_PRINTER
						communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 8", "", "");
#endif
						memset(buffer, 0, sizeof(buffer));
						strcpy(buffer, "\x2e\xa2\xfe\x8e\x91\xf5\xa4\xea\x20\xf1\xac\x91\x9f\x20\xa7\x91\xf5\x97\x20\x88\x88\x86\x81\x20\xf6\xea\xf3\x97\x20\xf9\xa4\x91\xf5\xaa\x20\x91\x93\x20\x91\xea\xaf\xf3\x20\xfd\xa4\xfe\xf0\xfe\x95\x20\x96\xfa\x9b\x20\x96\xa4\xf8\xac\xf7\xfe\x90\x20\xa4\xfe\xe8\xa4\xa2\x20\xa2\xaa\x20\xa2\xfb\x90\xf8\xa1\x20\x96\xa2\xf8\xe4\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xf9\x93\x20\x96\xe4\x91\xa8\x20\x82\x87\xe9\xa4\xe0\x20\xa4\xf8\xee\xa3\xf5\x20\xe6\xf3\x93\xf5\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xa5\x90\x20\xf9\x9b\xf8\xa4\xa8\xee\x20\x96\xa4\xf8\xac\xa4\xa2");
						fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
						printer_PrintLine(buffer, 'c');
					}
				}
				else {
#ifdef DEBUG_LEVEL_ON_PRINTER
					communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 9", "", "");
#endif
					//sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_CONNECTIN));
					//printer_PrintLine(buffer, 'c');
				}
			}
			else {
#ifdef DEBUG_LEVEL_ON_PRINTER
				communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 10", "", "");
#endif
				printform_PrintResponseCode(transaction);
			}
		}
		break;
		//=========================================================================================================================
		default:
		{
#ifdef DEBUG_LEVEL_ON_PRINTER
			communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 11", "", "");
#endif
			{
				int nMessage[3];
				char messageText[128] = { 0 };
				int i;
				for (i = 0; i < 3; i++) {
					nMessage[i] = -1;
				}
#ifdef DEBUG_LEVEL_ON_PRINTER
				communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 12", "", "");
				communicationPort_usb_int_sendAsDecimal("reciept_paper_printTitleAndResponseCode(): 3 10, transaction->communicationError ", transaction->communicationError, "");
#endif
				//-----------------------------------------------------------------------------------------------------------------
				if ((transaction->cIsoMsgType == isoSale) && (transaction->communicationError == COMM_ERR_RECEIVETIMEOUT || transaction->communicationError == COMM_ERR_RECEIVEERROR)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
					communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 13", "", "");
#endif
				}
				else {
#ifdef DEBUG_LEVEL_ON_PRINTER
					communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 14", "", "");
#endif
					com_GetErrorMessage(transaction->communicationError, &nMessage[0], &nMessage[1], &nMessage[2]);

				}
				//-----------------------------------------------------------------------------------------------------------------
				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
				for (i = 0; i < 3; i++) {
					if (nMessage[i] != -1) {
						//sprintf(messageText, "***%s***", stringsResource_getStringContent(nMessage[i]));
						sprintf(messageText, "***%s***", stringsResource_getStringContent(nMessage[i]));

						sprintf(unSucceful, "*%s*", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
						printer_PrintLine(unSucceful, 'c');
						printer_PrintLine(messageText, 'c');
					}
				}
				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
				//---------------------------------------------------------------------------------------------------------------------
			}


		}
		break;
		}
		//=========================================================================================================================
	}
	else if (transaction->actionCode == 0) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 15", "", "");
#endif
		
		reciept_titleAndResponseCode_getStringOfSuccessfullTransaction(value, ARRAY_LENGTH(value), transaction, nPrintNumber);
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printer_PrintLine(value, 'c');
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//=========================================================================================================================
		{
			char buffer[256];
			char buffer_hex[128] = { 0 };
			int i = 0;
			for (i = 0; i < atoi(gsAuth_Data.Auth_ADD_COUNT); i++) {
				if (strlen(gsAuth_Data.Auth_ADD_DATA[i]) != 0) {
					memset(buffer, 0, sizeof(buffer));
					memset(buffer_hex, 0, sizeof(buffer_hex));

					strcpy(buffer, gsAuth_Data.Auth_ADD_DATA[i]);
					Hexstring_to_Hex(buffer, buffer_hex);
					strTrimSpace(buffer_hex);
					fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
					printer_PrintLine(buffer_hex, 'c');
				}
			}
		}
		//=========================================================================================================================

		/*if(bAddData){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			strcpy(buffer, gsAuth_Data.Auth_ADD_DATA_1);
			//strTrimSpace(buffer);
			Hexstring_to_Hex(buffer , buffer_hex);
			strTrimSpace(buffer_hex);//
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}
		if(bAddData_2){
		if(strlen(gsAuth_Data.Auth_ADD_DATA_1) != 0){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			strcpy(buffer, lpTran->addData_2);
			Hexstring_to_Hex(buffer , buffer_hex);
			//strTrimSpace(buffer_hex);
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}
		if(bAddData_3){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			strcpy(buffer, lpTran->addData_3);
			Hexstring_to_Hex(buffer , buffer_hex);
			//strTrimSpace(buffer_hex);
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}*/
	}
	else {
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 16", "", "");
#endif
		//=========================================================================================================================
		reciept_titleAndResponseCode_getStringOfUnsuccessfullTransaction(value, ARRAY_LENGTH(value), transaction, nPrintNumber);
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printer_PrintLine(value, 'c');
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//=========================================================================================================================
		
		int nMessage = -1;
		switch (transaction->cIsoMsgType)
		{
		case isoOilInq:
		case isoOilBalance:
		case isoOilSale:
		case isoOilEstelam:
		case isoGasMenu:
		case isoGasSale:

			if ((nMessage = msg_GetErrorMessage_Fuel(transaction->actionCode)) != -1) {
				if (nMessage != IDS_TRAN_ERR_UNKNOWN_ERR) {
					sprintf(value, "*%s %d*", stringsResource_getStringContent(nMessage), transaction->actionCode);
				}
				else {
					nMessage = msg_GetErrorMessage2(transaction->actionCode);
					if (transaction->actionCode == 48) {
						sprintf(value, "*%s %d*", stringsResource_getStringContent(nMessage), transaction->actionCode);
					}
					else {
						sprintf(value, "***%s %d***", stringsResource_getStringContent(nMessage), transaction->actionCode);
					}
				}
			}
			break;
		default:
			if ((nMessage = msg_GetErrorMessage2(transaction->actionCode)) != -1) {
				if (transaction->actionCode == 48) {
					sprintf(value, "*%s %d*", stringsResource_getStringContent(nMessage), transaction->actionCode);
				}
				else {
					sprintf(value, "***%s %d***", stringsResource_getStringContent(nMessage), transaction->actionCode);
				}
			}
		}
		sprintf(unSucceful, "*%s*", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
		printer_PrintLine(unSucceful, 'c');
		printer_PrintLine(value, 'c');


		{
			if (transaction->cIsoMsgType == isoBillPaymentInq && transaction->actionCode == 48) {
#ifdef DEBUG_LEVEL_ON_PRINTER
				communicationPort_usb_string_send("reciept_paper_printTitleAndResponseCode(): 18", "", "");
#endif
				string_copy(value, ARRAY_LENGTH(value), "*");
				string_concatenate(value, ARRAY_LENGTH(value), stringsResource_getStringContent(IDS_BILLPAYMNT_RECEIPT));
				string_concatenate(value, ARRAY_LENGTH(value), "\x28");
				string_concatenate(value, ARRAY_LENGTH(value), stringsResource_getStringContent(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? IDS_MENU_CUSTOMER : IDS_MENU_TERMINAL));
				string_concatenate(value, ARRAY_LENGTH(value), "\x29");
				string_concatenate(value, ARRAY_LENGTH(value), stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
				string_concatenate(value, ARRAY_LENGTH(value), "*");
				printer_PrintLine(value, 'c');
			}
		}
	}
	memset((unsigned char*)&gsAuth_Data, 0, sizeof(TAuth_Data));
}
void printform_PrintResponseCode(Transaction* transaction) {

	char buffer[256];
	char buffer_hex[128] = { 0 };
	char unSuccesful[128] = { 0 };

	//Changed CommunicationError & ActionCode check orders
	if (transaction->communicationError) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("printform_PrintResponseCode() 1", "", "");
#endif

		int nMessage[3];
		char messageText[128] = { 0 };
		int i;
		for (i = 0; i < 3; i++) {
			nMessage[i] = -1;
		}
		//=========================================================================================================================
		com_GetErrorMessage(transaction->communicationError, &nMessage[0], &nMessage[1], &nMessage[2]);
		//=========================================================================================================================

		for (i = 0; i < 3; i++) {
			if (nMessage[i] != -1) {
				memset(messageText, 0, sizeof(messageText));
				if (nMessage[i] != IDS_TRAN_ERR_UNSUCESSFULL_OPERATION) {
					sprintf(unSuccesful, "*%s*", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
				    printer_PrintLine(unSuccesful, 'c');
				}

				sprintf(messageText, "***%s***", stringsResource_getStringContent(nMessage[i]));
				printer_PrintLine(messageText, 'c');

			}
		}
		
		//=========================================================================================================================
	}
	else if (transaction->actionCode == 0) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("printform_PrintResponseCode() 2", "", "");
#endif
		char value[32] = { 0 };
		sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		printer_PrintLine(value, 'c'); 

		{
			int i = 0;
			for (i = 0; i < atoi(gsAuth_Data.Auth_ADD_COUNT); i++) {
				if (strlen(gsAuth_Data.Auth_ADD_DATA[i]) != 0) {
					memset(buffer, 0, sizeof(buffer));
					memset(buffer_hex, 0, sizeof(buffer_hex));

					strcpy(buffer, gsAuth_Data.Auth_ADD_DATA[i]);
					Hexstring_to_Hex(buffer, buffer_hex);
					strTrimSpace(buffer_hex);
					fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
					printer_PrintLine(buffer_hex, 'c');
				}
			}
		}


		/*if(bAddData){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			strcpy(buffer, gsAuth_Data.Auth_ADD_DATA_1);
			//strTrimSpace(buffer);
			Hexstring_to_Hex(buffer , buffer_hex);
			strTrimSpace(buffer_hex);//
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}
		if(bAddData_2){
		if(strlen(gsAuth_Data.Auth_ADD_DATA_1) != 0){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			strcpy(buffer, lpTran->addData_2);
			Hexstring_to_Hex(buffer , buffer_hex);
			//strTrimSpace(buffer_hex);
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}
		if(bAddData_3){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			strcpy(buffer, lpTran->addData_3);
			Hexstring_to_Hex(buffer , buffer_hex);
			//strTrimSpace(buffer_hex);
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}*/

	}
	else{
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("printform_PrintResponseCode() 3", "", "");
#endif
		char buffer[64] = { 0 };
		int nMessage = -1;

		switch (transaction->cIsoMsgType)
		{
		case isoOilInq:
		case isoOilBalance:
		case isoOilSale:
		case isoOilEstelam:
		case isoGasMenu:
		case isoGasSale:
			
			if ((nMessage = msg_GetErrorMessage_Fuel(transaction->actionCode)) != -1) {
				if (nMessage != IDS_TRAN_ERR_UNKNOWN_ERR) {
					sprintf(buffer, "*%s %d*", stringsResource_getStringContent(nMessage), transaction->actionCode);
				}
				else {
					nMessage = msg_GetErrorMessage2(transaction->actionCode);
					if (transaction->actionCode == 48) {
						sprintf(buffer, "*%s %d*", stringsResource_getStringContent(nMessage), transaction->actionCode);
					}
					else {
						sprintf(buffer, "***%s %d***", stringsResource_getStringContent(nMessage), transaction->actionCode);
					}
				}
			}
			break;
		default:
		if ((nMessage = msg_GetErrorMessage2(transaction->actionCode)) != -1) {
			if (transaction->actionCode == 48) {
				sprintf(buffer, "*%s %d*", stringsResource_getStringContent(nMessage), transaction->actionCode);
			}
			else {
				sprintf(buffer, "***%s %d***", stringsResource_getStringContent(nMessage), transaction->actionCode);				
			}
		}
		}
		sprintf(unSuccesful, "*%s*", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
		printer_PrintLine(unSuccesful, 'c');
		printer_PrintLine(buffer, 'c');



		////If the billInquiry response is 48, there is no requirement for printing this below line
		//{
		//	if (transaction->cIsoMsgType == isoBillPaymentInq && transaction->actionCode == 48) {
		//		char value[32] = { 0 };
		//		sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		//		printer_PrintLine(value, 'c');
		//	}
		//}
	}
	memset((unsigned char*)&gsAuth_Data, 0, sizeof(TAuth_Data));
}

bool printform_PrintReceiptHeader(Transaction* lpTran) {
	debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

	lpTran->nPrintType = PRINT_TYPE_HEADER;	
	return reciept_paper_printTransaction(lpTran, RECIEPT_PAPER_IS_FOR_CUSTOMER);
}

bool printform_PrintReceiptRemnent(Transaction* lpTran) {
	lpTran->nPrintType = PRINT_TYPE_REMNENT;
	return reciept_paper_printTransaction(lpTran, RECIEPT_PAPER_IS_FOR_CUSTOMER);
}

bool pv_IsPrintingHeader(Transaction* transaction) {
	return ((transaction->nPrintType & PRINT_TYPE_HEADER) == PRINT_TYPE_HEADER);
}
bool pv_IsPrintingRemnent(Transaction* transaction) {
	return ((transaction->nPrintType & PRINT_TYPE_REMNENT) == PRINT_TYPE_REMNENT);
}
void printform_PrintSettlementHeader(Transaction* transaction) {
	printform_PrintHeader(transaction->terminalId);
	printform_PrintLineResource(IDS_SETTLEMENT, 'C');
	//reciept_paper_printMerchantId(transaction);
	reciept_paper_printTerminalId(transaction);
	if (strlen(transaction->posId) != 0) {
		printform_PrintField(IDS_POS_ID, transaction->posId);
	}
}

void printform_PrintPrintSettlemnet( Transaction* transaction) {
	if (transaction->bIsReversal == false) {
		printform_PrintLineResource(common_GetResValue(transaction->processCode), 'C');
		reciept_paper_printDateTime(transaction);
		if (transaction->processCode == 0) {
			printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, transaction->amount, 0);
		}
	}
}

void printform_PrintSettlementHeader2( Transaction* Tran_info) {
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };
	int nField = -1;




	if (strcmp(terminalConfig_getMainTerminalId(), Tran_info->terminalId) && strcmp(terminalConfig_getChargeTerminalId(), Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMainMerchantName());
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		printer_PrintLine(buffer, 'C');
	}

	strcpy(tmp2, terminalConfig_getMerchantName(Tran_info->terminalId));
	strTrimSpace(tmp2);
	fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

	if (*terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId)) {
		strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId));
		strTrimSpace(tmp1);
		fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

		if ((strlen(tmp2) + strlen(tmp1)) < 30)
			sprintf(buffer, "%s-%s", tmp2, tmp1);
		else
			sprintf(buffer, "%s", tmp2);
	}
	else
		sprintf(buffer, "%s", tmp2);
	printer_PrintLine(buffer, 'C');

	if (*terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId)) {
		if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
			strcpy(buffer, terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId));
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
			nField = IDS_PRINT_MERCHANT_PHONE;
		}
	}
	else if (*terminalConfig_getMerchantPostalCode(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantPostalCode(Tran_info->terminalId));
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
		nField = IDS_PRINT_MERCHANT_ZIP;
	}
	else if (*terminalConfig_getMerchantAdderss(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantAdderss(Tran_info->terminalId));
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		nField = IDS_PRINT_MERCHANT_ADDRESS;
	}
	if (nField != -1)
		printform_PrintField(nField, buffer);

	printform_PrintLineResource(IDS_SETTLEMENT, 'C');
	//reciept_paper_printMerchantId(Tran_info);
}

void printform_PrintPrintSettlemnet2(Transaction* transaction) {
	char buffer[32];
	switch (transaction->cIsoMsgType) {
	case isoSale:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
		//printer_PrintLineRev(stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
		////printer_PrintLine(stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE), 'C');
		printer_PrintTransactionTitle(stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(IDS_POS_ID, transaction->posId);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoIsacoFinancial:
		printer_PrintTransactionTitle(stringsResource_getStringContent(IDS_SALE_ISACO));
		reciept_paper_printTerminalId(transaction);
		//reciept_paper_printMerchantId(tran_info);
		break;

	case isoOilSale:
	case isoGasSale:
		//printer_PrintLineRev(stringsResource_getStringContent(IDS_MENU_OIL_SALE));
		////printer_PrintLine(stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE), 'C');
		printer_PrintTransactionTitle(stringsResource_getStringContent(IDS_MENU_OIL_SALE));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(IDS_POS_ID, transaction->posId);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoSalewID:
		//printer_PrintLineRev(stringsResource_getStringContent(IDS_MENU2_CUSTOMER_SALEWID));
		////printer_PrintLine(stringsResource_getStringContent(IDS_MENU2_CUSTOMER_SALEWID), 'C');
		if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)
			printer_PrintTransactionTitle(stringsResource_getStringContent(IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
		else
			printer_PrintTransactionTitle(stringsResource_getStringContent(IDS_MENU2_CUSTOMER_SALEWID));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(IDS_POS_ID, transaction->posId);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoParmissSale:
		//printer_PrintLineRev(stringsResource_getStringContent(IDS_PURCHASE_PARMISS));
		////printer_PrintLine(stringsResource_getStringContent(IDS_PURCHASE_PARMISS), 'C');
		printer_PrintTransactionTitle(stringsResource_getStringContent(IDS_PURCHASE_PARMISS));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(IDS_POS_ID, transaction->posId);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoNormalCharge:
		reciept_paper_printTitleOfChargeType(transaction, -1);
		reciept_paper_printVoucherId(transaction);
		//reciept_paper_printMerchantId(transaction);
		break;
	case isoDirectCharge:
		reciept_paper_printTitleOfChargeType(transaction, -1);
		reciept_paper_printTerminalId(transaction);
		//reciept_paper_printMerchantId(transaction);
		break;
	case isoBillPayment:
		//printer_PrintLineRev(stringsResource_getStringContent(IDS_MENU_CUSTOMER_BILLPAYMENT));
		////printer_PrintLine(stringsResource_getStringContent(IDS_MENU_CUSTOMER_BILLPAYMENT), 'C');
		printer_PrintTransactionTitle(stringsResource_getStringContent(IDS_MENU_CUSTOMER_BILLPAYMENT));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(IDS_POS_ID, transaction->posId);
		}
		//reciept_paper_printMerchantId(transaction);
		break;
	}
	//------------------------------------------------------------------------------------------------------------------
	reciept_paper_printDateTime(transaction);
	//------------------------------------------------------------------------------------------------------------------
	reciept_paper_printCardNumber(transaction);
	//------------------------------------------------------------------------------------------------------------------
	if (transaction->cIsoMsgType == isoSalewID) {
		//TODO: For Zanjan saleWId, saleId must not be displayed
		if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST) {
			;
		}
		else {

			int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((uchar*)transaction->saleId);
			if (nDataLength > 377) {
				char szData[64] = { 0 };
				strncpy(szData, transaction->saleId, 15);
				printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);
				strcpy(szData, transaction->saleId + 15);
				printer_PrintLine(szData, 'l');
			}
			else {
				printform_PrintField(IDS_PRINT_SALEID_NUMBER, transaction->saleId);
			}
		}
	}
	else if (transaction->cIsoMsgType == isoParmissSale) {
		printform_PrintField(IDS_ENTER_FACTOR_NO, transaction->FactorNo);
		printform_PrintField(IDS_ENTER_CUSTOMER_NO, transaction->CustomerId);
		printform_PrintField(IDS_ENTER_USER_ID, transaction->UserId);
	}
	//------------------------------------------------------------------------------------------------------------------
	memset(buffer, 0, sizeof(buffer));
	sprintf(buffer, "%d / %s", transaction->traceNumber, transaction->referenceNumber);
	printform_PrintField(IDS_TRACE_NUMBER, buffer);
	//------------------------------------------------------------------------------------------------------------------
	if (transaction->cIsoMsgType == isoOilSale || transaction->cIsoMsgType == isoGasSale) {
		int oilType = 0;
		char szText[128] = { 0 };
		char szTemp[20] = { 0 };

		if (transaction->cIsoMsgType == isoGasSale) {//Gas 
			oilType = GetNameOilTran(atoi(transaction->szPeymentCount));
			if (atoi(transaction->billId) == 1) {//cylinder
				strcpy(szText, transaction->saleId);
				strcat(szText, "\x20");
				strcat(szText, stringsResource_getStringContent(ID_SILANDR));
				strcat(szText, "\x20\x20");
				//sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
				//strcat(szText, szTemp);
				strcat(szText, transaction->payId);
				strcat(szText, "\x20");
				strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
			}
			else if (atoi(transaction->billId) == 2) {//Bulk
				strcpy(szText, transaction->saleId);
				strcat(szText, "\x20");
				strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
			}
		}
		else if (transaction->cIsoMsgType == isoOilSale) {//Oil
			oilType = GetNameOilTran(atoi(transaction->szPeymentCount));
			strcpy(szText, transaction->saleId);
			strcat(szText, "\x20\x20");
			strcat(szText, stringsResource_getStringContent(IDS_LITER));
		}
		strcat(szText, "\x20\x20\x20\x20");
		strcat(szText, stringsResource_getStringContent(oilType));

		printer_PrintLine(szText, 'c');
	}
	//------------------------------------------------------------------------------------------------------------------
	switch (transaction->cIsoMsgType) {
	case isoNormalCharge:
		printform_PrintField(IDS_PRINT_CHARGE_SERIAL, transaction->serialCode);
		break;
	case isoDirectCharge:
	{
		char tmpValue[12] = { 0 };
		memcpy(tmpValue, transaction->saleId, 11);
		printform_PrintField(IDS_CHARGE_MOBILE_NO_2, tmpValue);
	}
	break;
	case isoBillPayment:
		printform_PrintField(IDS_PRINT_BILLID, transaction->billId);
		printform_PrintField(IDS_PRINT_BILLAMOUNT, transaction->payId);
		break;
	}
	////------------------------------------------------------------------------------------------------------------------
	
	//printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, transaction->amount, 0);
	switch (transaction->cIsoMsgType) {
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
		reciept_paper_printKishLoverSecondMarketAmount(transaction);
		break;
	default:
		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, transaction->amount, 0);
		break;
	}
}
void pv_printSerialNumber(void) {
	char szTemp[15];
	char szTemp2[13];
	//strcpy(szTemp, "12345");
	terminalConfig_getSerialNumber(szTemp);
	common_trimLeft(szTemp, '0');
	strncpy(szTemp2, szTemp, 10);
	printform_PrintField(IDS_PRINT_SERIAL, szTemp2);
}

void printform_PrintReportDateHeader( Transaction* Tran_info) {
	printform_PrintHeader(Tran_info->terminalId);
	printform_PrintLineResource(IDS_MERCHANT_REPORTDATE, 'C');
	//reciept_paper_printMerchantId(Tran_info);
	reciept_paper_printTerminalId(Tran_info);
	if (strlen(Tran_info->posId) != 0) {
		printform_PrintField(IDS_POS_ID, Tran_info->posId);
	}
}
//bug
void printform_PrintReportDateHeader2_1( Transaction* Tran_info, int nTitle) {
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };

	int nField = -1;


	if (strcmp(terminalConfig_getMainTerminalId(), Tran_info->terminalId) && strcmp(terminalConfig_getChargeTerminalId(), Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMainMerchantName());
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		printer_PrintLine(buffer, 'C');
	}

	strcpy(tmp2, terminalConfig_getMerchantName(Tran_info->terminalId));
	strTrimSpace(tmp2);
	fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

	if (*terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId)) {
		strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId));
		strTrimSpace(tmp1);
		fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

		if ((strlen(tmp2) + strlen(tmp1)) < 30)
			sprintf(buffer, "%s-%s", tmp2, tmp1);
		else
			sprintf(buffer, "%s", tmp2);
	}
	else {
		sprintf(buffer, "%s", tmp2);
	}
	printer_PrintLine(buffer, 'C');

	
	if (*terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId)) {
		if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
			strcpy(buffer, terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId));
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
			nField = IDS_PRINT_MERCHANT_PHONE;
		}
	}
	else if (*terminalConfig_getMerchantPostalCode(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantPostalCode(Tran_info->terminalId));
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
		nField = IDS_PRINT_MERCHANT_ZIP;
	}
	else if (*terminalConfig_getMerchantAdderss(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantAdderss(Tran_info->terminalId));
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		nField = IDS_PRINT_MERCHANT_ADDRESS;
	}
	
	if (nField != -1) {
		printform_PrintField(nField, buffer);
	}
	


	if (nTitle == IDS_MERCHANT_REPORTTOTALLY) {
		reciept_paper_printTerminalId(Tran_info);//TODO: Added by Moslehi
		if (strlen(Tran_info->posId) != 0) {
			printform_PrintField(IDS_POS_ID, Tran_info->posId);
		}
		//reciept_paper_printMerchantId(Tran_info);		
		printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(nTitle, 'C');
		printer_arabic_setReverseModePrinting(0, 0);
		//printform_PrintCurrentDateTime();
		return;
	}
	if (nTitle == IDS_MERCHANT_REPORTDATETIME || nTitle == IDS_MERCHANT_REPORTDATE) {
		reciept_paper_printTerminalId(Tran_info);//TODO: Added by Moslehi
		if (strlen(Tran_info->posId) != 0) {
			printform_PrintField(IDS_POS_ID, Tran_info->posId);
		}
		//reciept_paper_printMerchantId(Tran_info);	
		printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(nTitle, 'C');
		printer_arabic_setReverseModePrinting(0, 0);
		return;
	}
	
	if (nTitle == IDS_PRINT_COLUMN_REPORT_HEADER
		||
		nTitle == IDS_MENU2_REPORTS_TRANSACTIONS_ALL
		||
		nTitle == IDS_MERCHANT_REPORTTOTALLY_CURRENTDATE
		||
		nTitle == IDS_PRINT_COLUMN_REPORT_HEADER_REF
		||
		nTitle == IDS_PRINT_CHANGE_SHIFT_REPORT_HEADER
		||
		nTitle == IDS_MERCHANT_SHIFT_NUMB_REPORT
		||
		nTitle == IDS_MERCHANT_CURRENT_SHIFT_REPORT) {
		reciept_paper_printTerminalId(Tran_info);
		if (strlen(Tran_info->posId) != 0) {
			printform_PrintField(IDS_POS_ID, Tran_info->posId);
		}
	}
	//reciept_paper_printMerchantId(Tran_info);
	printer_arabic_setReverseModePrinting(1, 1);
	printform_PrintLineResource(nTitle, 'C');
	printer_arabic_setReverseModePrinting(0, 0);
}
void printform_PrintReportDateHeader2(Transaction* Tran_info, int nTitle) {
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };

	int nField = -1;


	if (strcmp(terminalConfig_getMainTerminalId(), Tran_info->terminalId) && strcmp(terminalConfig_getChargeTerminalId(), Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMainMerchantName());
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		printer_PrintLine(buffer, 'C');
	}

	strcpy(tmp2, terminalConfig_getMerchantName(Tran_info->terminalId));
	strTrimSpace(tmp2);
	fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

	if (*terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId)) {
		strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId));
		strTrimSpace(tmp1);
		fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

		if ((strlen(tmp2) + strlen(tmp1)) < 30)
			sprintf(buffer, "%s-%s", tmp2, tmp1);
		else
			sprintf(buffer, "%s", tmp2);
	}
	else {
		sprintf(buffer, "%s", tmp2);
	}
	printer_PrintLine(buffer, 'C');


	if (*terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId)) {
		if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
			strcpy(buffer, terminalConfig_getMerchantPhoneNumber(Tran_info->terminalId));
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
			nField = IDS_PRINT_MERCHANT_PHONE;
		}
	}
	else if (*terminalConfig_getMerchantPostalCode(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantPostalCode(Tran_info->terminalId));
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
		nField = IDS_PRINT_MERCHANT_ZIP;
	}
	else if (*terminalConfig_getMerchantAdderss(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantAdderss(Tran_info->terminalId));
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		nField = IDS_PRINT_MERCHANT_ADDRESS;
	}

	if (nField != -1) {
		printform_PrintField(nField, buffer);
	}



	if (nTitle == IDS_MERCHANT_REPORTTOTALLY) {
		reciept_paper_printTerminalId(Tran_info);//TODO: Added by Moslehi
		if (strlen(terminalConfig_getPosId()) != 0) {
			printform_PrintField(IDS_POS_ID, terminalConfig_getPosId());
		}
		//reciept_paper_printMerchantId(Tran_info);		
		printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(nTitle, 'C');
		printer_arabic_setReverseModePrinting(0, 0);
		//printform_PrintCurrentDateTime();
		return;
	}
	if (nTitle == IDS_MERCHANT_REPORTDATETIME || nTitle == IDS_MERCHANT_REPORTDATE) {
		reciept_paper_printTerminalId(Tran_info);//TODO: Added by Moslehi
		if (strlen(terminalConfig_getPosId()) != 0) {
			printform_PrintField(IDS_POS_ID, terminalConfig_getPosId());
		}
		//reciept_paper_printMerchantId(Tran_info);	
		printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(nTitle, 'C');
		printer_arabic_setReverseModePrinting(0, 0);
		return;
	}

	if (nTitle == IDS_PRINT_COLUMN_REPORT_HEADER
		||
		nTitle == IDS_MENU2_REPORTS_TRANSACTIONS_ALL
		||
		nTitle == IDS_MERCHANT_REPORTTOTALLY_CURRENTDATE
		||
		nTitle == IDS_PRINT_COLUMN_REPORT_HEADER_REF
		||
		nTitle == IDS_PRINT_CHANGE_SHIFT_REPORT_HEADER
		||
		nTitle == IDS_MERCHANT_SHIFT_NUMB_REPORT
		||
		nTitle == IDS_MERCHANT_CURRENT_SHIFT_REPORT
		||
		nTitle == IDS_MERCHANT_SHIFT_REPORT) {
		reciept_paper_printTerminalId(Tran_info);
		if (strlen(terminalConfig_getPosId()) != 0) {
			printform_PrintField(IDS_POS_ID, terminalConfig_getPosId());
		}
	}
	//reciept_paper_printMerchantId(Tran_info);
	printer_arabic_setReverseModePrinting(1, 1);
	printform_PrintLineResource(nTitle, 'C');
	printer_arabic_setReverseModePrinting(0, 0);
}
void printform_printAdvertisingText() {
	//	if (*m_managementCenter.advertisingText) {
	//#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	//		communicationPort_usb_string_send("printform_printBrandFooter() m_managementCenter.advertisingText: ", m_managementCenter.advertisingText, "");
	//#endif
	//
	//		char buffer[192];
	//		char* p2;
	//		char* p = m_managementCenter.advertisingText;
	//		int c = 0;
	//
	//		while (c++ < 5) {
	//			memset(buffer, 0, 128);
	//			p2 = strchr(p, '|');//0x7C: '|'
	//			if (p2) {
	//				strncpy(buffer, p, (int)(p2 - p));
	//			}
	//			else {
	//				strcpy(buffer, p);
	//			}
	//
	//			p = buffer;
	//			while (isspace(*p) && *p != '\0') p++;
	//			if (*p) {
	//				fontManagement_arabic_convertStringToPaxPS(p, -1, 1);
	//				printer_PrintLine(p, 'c');
	//			}
	//
	//			if ((p = p2) == 0) {
	//				break;
	//			}
	//			p++;
	//		}
	//	}
	if (*terminalConfig.advertisingText) {
		char buffer[192];
		char* p2;
		char* p = terminalConfig.advertisingText;
		int c = 0;
		//We dont print the (5th) section because its dedicated to the print minimum amount.
		while (c++ < 4) {
			memset(buffer, 0, 128);
			p2 = strchr(p, '|');//0x7C: '|'
			if (p2) {
				strncpy(buffer, p, (int)(p2 - p));
			}
			else {
				strcpy(buffer, p);
			}
			p = buffer;
			while (isspace(*p) && *p != '\0') {
				p++;
			}
			if (*p) {
				fontManagement_arabic_convertStringToPaxPS(p, -1, 1);
				if (*p) {//V2.3.61
					printer_PrintLine(p, 'c');
				}
			}
			if ((p = p2) == 0) {
				break;
			}
			p++;
		}
	}
}
void printform_printBrandFooter() {
	printform_printAdvertisingText();
	printform_PrintSerialandVersion();
	printer_printShaparakLogo(false);
	prePrintFlag = false;
	printer_printShaparakLogo(true);
	printform_printForce(false, false);
}




void reciept_paper_printTransactionAgain(Transaction* pTranInfo) {
	char buffer[64];

	switch (pTranInfo->cIsoMsgType) {

	case isoNormalCharge:
	case isoDirectCharge:
	{
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_PrintHeader(pTranInfo->terminalId);
		reciept_paper_printTitleOfChargeType(pTranInfo, 2);
		//printform_PrintResponseCode(pTranInfo);
		if (pTranInfo->cIsoMsgType == isoNormalCharge) {
			reciept_paper_printVoucherId(pTranInfo);
		}
		else if (pTranInfo->cIsoMsgType == isoDirectCharge) {
			reciept_paper_printTerminalId(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(IDS_POS_ID, pTranInfo->posId);
			}
		}

		//reciept_paper_printMerchantId(pTranInfo);

		reciept_paper_printCardNumber(pTranInfo);

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);

		if (pTranInfo->cIsoMsgType == isoDirectCharge) {
			char buffer[64];
			char szMob[11 + 1] = { 0 };
			memset(szMob, 0, sizeof(szMob));
			memcpy(szMob, pTranInfo->saleId, 11);
			printform_PrintField(IDS_CHARGE_MOBILE_NO_2, szMob);

			memset(buffer, 0, sizeof(buffer));
			strcpy(buffer, stringsResource_getStringContent(IDS_DIRECT_CHARGE_TYPE_2));
			switch (pTranInfo->OperatorType) {
			case OPERATOR_MTN:
				strcat(buffer, stringsResource_getStringContent(IDS_CHARGE_DIRECT_WONDERFUL));
				break;
			case OPERATOR_MCI:
				strcat(buffer, stringsResource_getStringContent(IDS_CHARGE_DIRECT_NORMAL));
				break;
			case OPERATOR_RTL:
				strcat(buffer, stringsResource_getStringContent(IDS_CHARGE_DIRECT_SENSATIONAL));
				break;
			}
			printer_PrintLine(buffer, 'C');
		}
		if (pTranInfo->cIsoMsgType == isoNormalCharge) {
			printform_PrintField(IDS_PRINT_CHARGE_SERIAL, pTranInfo->serialCode);
		}
		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		printform_PrintResponseCode(pTranInfo);
		printform_printBrandFooter();
		printform_printForce(false, false);
	}
	break;
	case isoSale:
	case isoSalewID:
	case isoParmissSale:
	case isoSubsidy:
	case isoOilSale:
	case isoGasSale:
	{
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printform_PrintHeader(pTranInfo->terminalId);
		//if (pTranInfo->cIsoMsgType == isoParmissSale) {
		//	strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_PARMISS));
		//}
		//else if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
		//	strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
		//}
		//else {
		//	if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
		//		strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
		//	}
		//	else {
		//		strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
		//	}
		//}
		//strcat(buffer, " - ");
		//strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
		//printer_PrintLineRev(buffer);
		
		//printer_PrintLine(buffer, 'C');
		//reciept_paper_printTerminalId(pTranInfo);
		reciept_paper_printTerminalIdAndDateTime(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);

		if (pTranInfo->cIsoMsgType == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST) {

			}
			else {
				int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
				if (nDataLength > 377) {
					char szData[64] = { 0 };
					strncpy(szData, pTranInfo->saleId, 15);
					printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);
					strcpy(szData, pTranInfo->saleId + 15);
					printer_PrintLine(szData, 'l');
				}
				else {
					printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
				}

			}

		}
		else if (pTranInfo->cIsoMsgType == isoParmissSale) {
			printform_PrintField(IDS_ENTER_FACTOR_NO, pTranInfo->FactorNo);
			printform_PrintField(IDS_ENTER_CUSTOMER_NO, pTranInfo->CustomerId);
			printform_PrintField(IDS_ENTER_USER_ID, pTranInfo->UserId);
		}

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		//reciept_paper_printDateTime(pTranInfo);
		reciept_printTransTypeAndOwnerAndResult(pTranInfo,-2);
		if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
			int oilType = 0;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				if (atoi(pTranInfo->billId) == 1) {	//cylinder
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_SILANDR));
					strcat(szText, "\x20\x20");
					//sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					//strcat(szText, szTemp);
					strcat(szText, pTranInfo->payId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
				}
				else if (atoi(pTranInfo->billId) == 2) { //Bulk
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
				}
			}
			else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				strcpy(szText, pTranInfo->saleId);
				strcat(szText, "\x20\x20");
				strcat(szText, stringsResource_getStringContent(IDS_LITER));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, stringsResource_getStringContent(oilType));

			printer_PrintLine(szText, 'c');
		}

		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		//{
		//	char value[32] = { 0 };
		//	sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		//	printer_PrintLine(value, 'c');
		//}

		printform_printBrandFooter();
		printform_printForce(false, false);
	}
	break;

	case isoBillPayment:
	{
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_PrintHeader(pTranInfo->terminalId);
		strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_BILLPAYMENT));
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
		printer_PrintLine(buffer, 'C');
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		printform_PrintField(IDS_PRINT_BILLID, pTranInfo->billId);
		printform_PrintField(IDS_PRINT_BILLAMOUNT, pTranInfo->payId);
		reciept_paper_printCardNumber(pTranInfo);

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);
		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
			printer_PrintLine(value, 'c');
		}
		printform_printBrandFooter();
		printform_printForce(false, false);
	}
	break;

	case isoIsacoFinancial:
		//this case has been added by Moslehi for getting report from 0220 successfull isoIsacoVerify
	case isoIsacoVerify:
	{
		printform_PrintHeader(pTranInfo->terminalId);
		strcpy(buffer, stringsResource_getStringContent(IDS_SALE_ISACO));
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
		printer_PrintLine(buffer, 'C');
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		printform_PrintField(IDS_ISACO_FACTOR_NUMBER, pTranInfo->isaco.factorNumber);
		printform_PrintField(IDS_ISACO_SERVICE_CODE, pTranInfo->isaco.serviceCode);
		reciept_paper_printCardNumber(pTranInfo);

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);
		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
			printer_PrintLine(value, 'c');
		}
		printform_printBrandFooter();
		printform_printForce(false, false);
	}
	break;

	case isoFuelFinancial:
	{
		printform_PrintHeader(pTranInfo->terminalId);

		switch (pTranInfo->cIsoMsgType) {
		case isoParmissSale:
			strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_PARMISS));
			break;
		case isoOilSale:
		case isoGasSale:
		case isoFuelFinancial:
			strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
			break;
		case isoFuelVerify:
			strcpy(buffer, stringsResource_getStringContent(IDS_INQUUERY_FUEL));
			break;
		default:
			if (projectOfPurchaseWithId.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)
				strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
			else
				strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
			break;
		}
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
		//////TODO: These line has been commented by Moslehi for deleting highlighting
		////printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'c');
		switch (terminalConfig_getPaperRecieptHighLightStatus()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_PrintLineRev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_PrintLine(buffer, 'c');
			break;
		}
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);


		if (pTranInfo->cIsoMsgType == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST) {

			}
			else {
				int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
				if (nDataLength > 377) {
					char szData[64] = { 0 };
					strncpy(szData, pTranInfo->saleId, 15);
					printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);
					strcpy(szData, pTranInfo->saleId + 15);
					printer_PrintLine(szData, 'l');
				}
				else {
					printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
				}

			}

		}
		else if (pTranInfo->cIsoMsgType == isoParmissSale) {
			printform_PrintField(IDS_ENTER_FACTOR_NO, pTranInfo->FactorNo);
			printform_PrintField(IDS_ENTER_CUSTOMER_NO, pTranInfo->CustomerId);
			printform_PrintField(IDS_ENTER_USER_ID, pTranInfo->UserId);
		}

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);

		if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
			int oilType = 0;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				if (atoi(pTranInfo->billId) == 1) {	//cylinder
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_SILANDR));
					strcat(szText, "\x20\x20");
					//sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					//strcat(szText, szTemp);
					strcat(szText, pTranInfo->payId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
				}
				else if (atoi(pTranInfo->billId) == 2) { //Bulk
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
				}
			}
			else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				strcpy(szText, pTranInfo->saleId);
				strcat(szText, "\x20\x20");
				strcat(szText, stringsResource_getStringContent(IDS_LITER));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, stringsResource_getStringContent(oilType));

			printer_PrintLine(szText, 'c');
		}

		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
			printer_PrintLine(value, 'c');
		}

		printform_printBrandFooter();
		printform_printForce(false, false);
	}
	break;

	case isoTermeCardFinancial:
	{
		printform_PrintHeader(pTranInfo->terminalId);

		switch (pTranInfo->cIsoMsgType) {
		case isoParmissSale:
			strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_PARMISS));
			break;
		case isoOilSale:
		case isoGasSale:
		case isoFuelFinancial:
			strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
			break;
		case isoFuelVerify:
			strcpy(buffer, stringsResource_getStringContent(IDS_INQUUERY_FUEL));
			break;
		case isoTermeCardFinancial:
			strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_TERME));
			break;
		default:
			if (projectOfPurchaseWithId.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)
				strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
			else
				strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
			break;
		}
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
		//////TODO: These line has been commented by Moslehi for deleting highlighting
		////printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'c');
		switch (terminalConfig_getPaperRecieptHighLightStatus()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_PrintLineRev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_PrintLine(buffer, 'c');
			break;
		}
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);


		if (pTranInfo->cIsoMsgType == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST) {

			}
			else {
				int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
				if (nDataLength > 377) {
					char szData[64] = { 0 };
					strncpy(szData, pTranInfo->saleId, 15);
					printform_PrintField(IDS_PRINT_SALEID_NUMBER, szData);
					strcpy(szData, pTranInfo->saleId + 15);
					printer_PrintLine(szData, 'l');
				}
				else {
					printform_PrintField(IDS_PRINT_SALEID_NUMBER, pTranInfo->saleId);
				}

			}

		}
		else if (pTranInfo->cIsoMsgType == isoParmissSale) {
			printform_PrintField(IDS_ENTER_FACTOR_NO, pTranInfo->FactorNo);
			printform_PrintField(IDS_ENTER_CUSTOMER_NO, pTranInfo->CustomerId);
			printform_PrintField(IDS_ENTER_USER_ID, pTranInfo->UserId);
		}

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);

		if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
			int oilType = 0;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				if (atoi(pTranInfo->billId) == 1) {	//cylinder
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_SILANDR));
					strcat(szText, "\x20\x20");
					//sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					//strcat(szText, szTemp);
					strcat(szText, pTranInfo->payId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_GAS_KILOGRAMI));
				}
				else if (atoi(pTranInfo->billId) == 2) { //Bulk
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, stringsResource_getStringContent(ID_KILOGRAM));
				}
			}
			else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				strcpy(szText, pTranInfo->saleId);
				strcat(szText, "\x20\x20");
				strcat(szText, stringsResource_getStringContent(IDS_LITER));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, stringsResource_getStringContent(oilType));

			printer_PrintLine(szText, 'c');
		}

		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
			printer_PrintLine(value, 'c');
		}

		printform_printBrandFooter();
		printform_printForce(false, false);
	}
	break;

	case isoEmvFinancial:
	{
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printform_PrintHeader(pTranInfo->terminalId);
		reciept_paper_printTerminalIdAndDateTime(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);



		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		//reciept_paper_printDateTime(pTranInfo);
		reciept_printTransTypeAndOwnerAndResult(pTranInfo, -2);

		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		//{
		//	char value[32] = { 0 };
		//	sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		//	printer_PrintLine(value, 'c');
		//}

		printform_printBrandFooter();
		printform_printForce(false, false);
	}
		break;
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
	{
		printform_PrintHeader(pTranInfo->terminalId);

		switch (pTranInfo->cIsoMsgType) {
		case isoParmissSale:
			strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_PARMISS));
			break;
		case isoOilSale:
		case isoGasSale:
		case isoFuelFinancial:
			strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
			break;
		case isoFuelVerify:
			strcpy(buffer, stringsResource_getStringContent(IDS_INQUUERY_FUEL));
			break;
		case isoTermeCardFinancial:
			strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_TERME));
			break;
		case isoKishLoverFirstMarketFinancial:
		case isoKishLoverSecondMarketFinancial:
			strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
			break;
		default:
			if (projectOfPurchaseWithId.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)
				strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
			else
				strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_SALEWID));
			break;
		}
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_PRINT_SECONDARY_RECEIPT));
		//////TODO: These line has been commented by Moslehi for deleting highlighting
		////printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'c');
		switch (terminalConfig_getPaperRecieptHighLightStatus()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_PrintLineRev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_PrintLine(buffer, 'c');
			break;
		}
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);
		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);
		if (pTranInfo->cIsoMsgType == isoKishLoverFirstMarketFinancial) {
			printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		}
		else if (pTranInfo->cIsoMsgType == isoKishLoverSecondMarketFinancial) {
			reciept_paper_printKishLoverSecondMarketAmount(pTranInfo);
		}
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
			printer_PrintLine(value, 'c');
		}


		printform_printBrandFooter();
		printform_printForce(false, false);
	}
		break;
	}
}
void printform_Print72Hours(Transaction* transaction) {
	char buffer[256];
	memset(buffer, 0, sizeof(buffer));
	strcpy(buffer, "\x2e\xa2\xfe\x8e\x91\xf5\xa4\xea\x20\xf1\xac\x91\x9f\x20\xa7\x91\xf5\x97\x20\x88\x88\x86\x81\x20\xf6\xea\xf3\x97\x20\xf9\xa4\x91\xf5\xaa\x20\x91\x93\x20\x91\xea\xaf\xf3\x20\xfd\xa4\xfe\xf0\xfe\x95\x20\x96\xfa\x9b\x20\x96\xa4\xf8\xac\xf7\xfe\x90\x20\xa4\xfe\xe8\xa4\xa2\x20\xa2\xaa\x20\xa2\xfb\x90\xf8\xa1\x20\x96\xa2\xf8\xe4\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xf9\x93\x20\x96\xe4\x91\xa8\x20\x82\x87\xe9\xa4\xe0\x20\xa4\xf8\xee\xa3\xf5\x20\xe6\xf3\x93\xf5\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xa5\x90\x20\xf9\x9b\xf8\xa4\xa8\xee\x20\x96\xa4\xf8\xac\xa4\xa2");
	fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);

	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);

	switch (transaction->cIsoMsgType) {
	case isoIsacoFinancial:
	case isoIsacoVerify:

	case isoFuelFinancial:
	case isoFuelVerify:

	case isoTermeCardFinancial:
		break;
	default:
		printer_PrintLine(buffer, 'c');
		break;
	}

	//=============================================================================================================================
	switch (transaction->cIsoMsgType) {
	case isoOilSale:
	case isoGasSale:
		strcpy(buffer, "\xa2\xfe\xfe\x91\xf5\xa4\xea\x20\xf1\xac\x91\x9f\x20\xf6\x91\xf7\xfe\xf5\xaf\x90\x20\xa2\xf8\xa1\x20\xa2\xfe\xa4\xa1\x20\xa5\x90\x20\x96\xa1\xf8\xa8\x20\xa2\xfe\xa4\xa1\x20\xf4\x90\xf1\xe3\x97\xa8\x90\x20\xeb\xfe\xa4\xaf\x20\xa5\x90\x20\xa2\xfe\xa8\xa4\x20\x20\xfd\xf8\xa4\x20\xa4\x93\x20\xf9\xa2\xaa\x20\x94\x91\x9d\x20\xe2\x9b\xa4\xf5\x20\xa2\xee\x20\xa5\x90\x20\xf9\xa2\x91\xea\x97\xa8\x90\x20\x91\x93\x20\xa2\xfe\xf7\x90\xf8\x97\x20\xfc\xf5\x20\xf6\xfe\xf7\x9d\xf5\xfb");
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
		printer_PrintLine(buffer, 'c');
		break;
	}
	//=============================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
}
void printform_PrintTransCol(Transaction* pTranInfo) {
	char buffer[256];

	if (!pTranInfo) {
		char sTemp1[16], sTemp2[16], sTemp3[16], sSpace[200];
		int len1, len2, len3, len4;
		strcpy(sTemp1, "\x28\xf1\x91\xfe\xa4\x29\xe6\xf3\x93\xf5");
		fontManagement_arabic_convertStringToPaxPS(sTemp1, -1, 1);
		strcpy(sTemp2, "\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x96\xe4\x91\xa8");
		fontManagement_arabic_convertStringToPaxPS(sTemp2, -1, 1);
		strcpy(sTemp3, "\xfd\xa4\xfe\xf0\xfe\x95");
		fontManagement_arabic_convertStringToPaxPS(sTemp3, -1, 1);
		strcpy(sSpace, " ");

		len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp1);
		len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp2);
		len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp3);
		len4 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);
		while (len1 + len2 + len3 + len4 * 2 < 380) {
			strcat(sSpace, " ");
			len4 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);
		}

		sprintf(buffer, "\x28\xf1\x91\xfe\xa4\x29\xe6\xf3\x93\xf5%s\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x96\xe4\x91\xa8%s\xfd\xa4\xfe\xf0\xfe\x95", sSpace, sSpace);
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
	}
	else {
		char sAmt[32];
		char sSpace[200];
		char sTemp[64];
		int len1, len2, len3;
		char* p = pTranInfo->amount;

		while (*p == '0') p++;
		strcpy(sTemp, (*p) ? p : "0");
		common_ThousandsGroup(sTemp, sAmt);
		sprintf(sTemp, "%06d\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20%02d:%02d", pTranInfo->traceNumber, pTranInfo->gregorianDateTime.hour, pTranInfo->gregorianDateTime.minutes);
		strcpy(sSpace, " ");

		len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp);
		len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sAmt);
		len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);

		while (len1 + len2 + len3 < 380) {
			strcat(sSpace, " ");
			len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);
		}
		sprintf(buffer, "%s%s%s", sTemp, sSpace, sAmt);
	}
	printer_PrintLine(buffer, 'C');
}
void printform_PrintTransColReference( Transaction* pTranInfo) {
	char buffer[256];

	if (!pTranInfo) {
		char sTemp1[16], sTemp2[16], sTemp3[16], sSpace[200];
		int len1, len2, len3, len4;
		strcpy(sTemp1, "\x28\xf1\x91\xfe\xa4\x29\xe6\xf3\x93\xf5");
		fontManagement_arabic_convertStringToPaxPS(sTemp1, -1, 1);
		strcpy(sTemp2, "\x20\x20\x20\x20\x20\x20\x96\xe4\x91\xa8\x20\x20\x20\x20");
		fontManagement_arabic_convertStringToPaxPS(sTemp2, -1, 1);
		strcpy(sTemp3, "\xe2\x9b\xa4\xf5");
		fontManagement_arabic_convertStringToPaxPS(sTemp3, -1, 1);
		strcpy(sSpace, " ");

		len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp1);
		len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp2);
		len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp3);
		len4 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);

		while (len1 + len2 + len3 + len4 * 2 < 380) {
			strcat(sSpace, " ");
			len4 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((uchar*)sSpace);
		}

		sprintf(buffer, "\x28\xf1\x91\xfe\xa4\x29\xe6\xf3\x93\xf5%s\x20\x20\x96\xe4\x91\xa8\x20\x20%s\x20\x20\x20\xe2\x9b\xa4\xf5", sSpace, sSpace);
		fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
	}
	else {
		char sAmt[32];
		char sSpace[200];
		char sTemp[64];
		int len1, len2, len3;
		char* p = pTranInfo->amount;

		while (*p == '0') p++;
		strcpy(sTemp, (*p) ? p : "0");
		common_ThousandsGroup(sTemp, sAmt);
		sprintf(sTemp, "%s\x20\x20\x20\x20\x20\x20%02d:%02d", pTranInfo->referenceNumber, pTranInfo->gregorianDateTime.hour, pTranInfo->gregorianDateTime.minutes);
		strcpy(sSpace, " ");

		len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp);
		len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sAmt);
		len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);

		while (len1 + len2 + len3 < 380) { //380 
			strcat(sSpace, " ");
			len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);
		}
		sprintf(buffer, "%s%s%s", sTemp, sSpace, sAmt);
	}
	printer_PrintLine(buffer, 'C');
}
void printform_PrintMerchantsReport(bool bUpdated, char* i_Merchant, char* i_TermId) {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "i_Merchant: %s", i_Merchant);
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "i_TermId: %s", i_TermId);

	char bBuff[256];
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };
	Transaction ti;
	//-----------------------------------------------------------------------------------------------------------------------------
	 terminal_getDateTime(&ti.gregorianDateTime);
	 dateTime_convertDateFromGregorianToPersian(&ti.solarDateTime, &ti.gregorianDateTime);

	strcpy(tmp2, terminalConfig_getMerchantName(terminalConfig_getMainTerminalId()));
	strTrimSpace(tmp2);
	fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

	strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
	strTrimSpace(tmp1);
	fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

	if ((strlen(tmp2) + strlen(tmp1)) < 30) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		sprintf(bBuff, "%s-%s", tmp2, tmp1);
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		sprintf(bBuff, "%s", tmp2);
	}
	printer_PrintLine(bBuff, 'C');
	//-----------------------------------------------------------------------------------------------------------------------------
	if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
			printform_PrintField(IDS_PRINT_MERCHANT_PHONE, bBuff);
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getPaperRecieptHighLightStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(IDS_MENU2_CHANGE_MERCHANT, 'C');
		printer_arabic_setReverseModePrinting(0, 0);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		//printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(IDS_MENU2_CHANGE_MERCHANT, 'C');
		//printer_arabic_setReverseModePrinting(0, 0);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (bUpdated) {
		if (strlen(i_Merchant) == 0) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		}
		else {
			if (strlen(i_Merchant) <= 0) {
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

				strcpy(i_Merchant, "----------------");
			}
			strcpy(bBuff, i_Merchant);
			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
			printform_PrintField(IDS_OLD_MERCHANT_ID, bBuff);
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		}
		//-------------------------------------------------------------------------------------------------------------------------
		if (strlen(i_TermId) == 0) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		}
		else {
			if (strlen(i_TermId) <= 0) {
				strcpy(i_TermId, "----------------");
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

			}
			strcpy(bBuff, i_TermId);
			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
			printform_PrintField(IDS_OLD_TERMINAL_ID, bBuff);
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	printform_PrintField(IDS_MERCHANT_ID, terminalConfig_getMainMerchantId());
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig_getMainMerchantId(): %s", terminalConfig_getMainMerchantId());
	//-----------------------------------------------------------------------------------------------------------------------------
	printform_PrintField(IDS_TERMINAL_ID, terminalConfig_getMainTerminalId());
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__,NULL, "terminalConfig_getMainTerminalId(): %s", terminalConfig_getMainTerminalId());
	//-----------------------------------------------------------------------------------------------------------------------------
	if (strlen(terminalConfig_getPosId()) != 0) {
		printform_PrintField(IDS_POS_ID, terminalConfig_getPosId());
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_printDateTime(&ti);
	//-----------------------------------------------------------------------------------------------------------------------------
	//printform_PrintSolidLine();
	//-----------------------------------------------------------------------------------------------------------------------------
	int i;
	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
		if (terminalConfig_getSubTerminalId(i)) {
			strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(i)));
			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 1);
			printer_PrintLine(bBuff, 'C');

			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(i))) {
				strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(i)));
				fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
				printform_PrintField(IDS_PRINT_MERCHANT_PHONE, bBuff);
			}
			printform_PrintField(IDS_MERCHANT_ID, terminalConfig_getSubMerchantId(i));
			printform_PrintField(IDS_TERMINAL_ID, terminalConfig_getSubTerminalId(i));
		}

	}



	//if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)) {
	//	strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)));
	//	fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 1);
	//	printer_PrintLine(bBuff, 'C');
	//
	//	if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0))) {
	//		strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)));
	//		fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
	//		printform_PrintField(IDS_PRINT_MERCHANT_PHONE, bBuff);
	//	}
	//	printform_PrintField(IDS_MERCHANT_ID, terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_0));
	//	printform_PrintField(IDS_TERMINAL_ID, terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0));
	//	//printform_PrintSolidLine();
	//	
	//	if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)) {
	//		strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)));
	//		fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 1);
	//		printer_PrintLine(bBuff, 'C');
	//
	//		if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1))) {
	//			strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)));
	//			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
	//			printform_PrintField(IDS_PRINT_MERCHANT_PHONE, bBuff);
	//		}
	//		printform_PrintField(IDS_MERCHANT_ID, terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_1));
	//		printform_PrintField(IDS_TERMINAL_ID, terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1));
	//		//printform_PrintSolidLine();
	//
	//		if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)) {
	//
	//			strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)));
	//			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 1);
	//			printer_PrintLine(bBuff, 'C');
	//
	//			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2))) {
	//				strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)));
	//				fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
	//				printform_PrintField(IDS_PRINT_MERCHANT_PHONE, bBuff);
	//			}
	//			printform_PrintField(IDS_MERCHANT_ID, terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_2));
	//			printform_PrintField(IDS_TERMINAL_ID, terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2));
	//		}
	//	}
	//}
	
	//=============================================================================================================================
	printform_printBrandFooter();
	//=============================================================================================================================
	printform_printForce(0, 0);
	//=============================================================================================================================
}
bool printform_PrintBonus(Transaction* pTranInfo) {
	if (pv_IsPrintingHeader(pTranInfo)) {
		printform_PrintHeader(pTranInfo->terminalId);
		char buffer[64];
		strcpy(buffer, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_BONUS));
		printer_PrintLine(buffer, 'C');
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		reciept_paper_printCardNumber(pTranInfo);
		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);
		debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	}
	if (pv_IsPrintingRemnent(pTranInfo)) {
		char value[32] = { 0 };
		sprintf(value, "***%s***", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		printer_PrintLine(value, 'c');
		//TODO: Added by Moslehi
		printform_PrintAmount(IDS_PRINT_BONUS_AMOUNT, pTranInfo->balance, 0);//printform_PrintAmount(IDS_PRINT_BONUS_AMOUNT, pTranInfo->Balance, 1);
		printform_printBrandFooter();
		debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return printform_printForce(false, false);
	}
	debug_sendToPort(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	return printform_printForce(false, false);
}
void pv_PrintDateTimeShift(const Shift* pti, int bStart) {
	char buffer[256];
    char szTime[64], szDate[64];

	if (bStart) {
		DateTime dt;
		sprintf(szTime, "%2.2d:%2.2d", pti->startGregorianDateTime.hour, pti->startGregorianDateTime.minutes);
		dateTime_convertDateFromGregorianToPersian(&dt,&pti->startGregorianDateTime);
		sprintf(szDate, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);
	} else {
		DateTime dt;
		sprintf(szTime, "%2.2d:%2.2d", pti->endGregorianDateTime.hour, pti->endGregorianDateTime.minutes);
		dateTime_convertDateFromGregorianToPersian(&dt,&pti->endGregorianDateTime);
		sprintf(szDate, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);
	}

	strcpy(buffer, szTime);
	strcat(buffer, "\x20\x20\x20");
	strcat(buffer, szDate);

    printform_PrintField(bStart ? IDS_SHIFT_DATE_START : IDS_SHIFT_DATE_END, buffer);
}
void printform_PrintShift(Shift* shift,  Shift* currSH) {
	char buffer[32], user[32] = { 0 };

	sprintf(buffer, "\xaa\xf5\x91\xa4\xf9\x20\xaa\xfe\xea\x96\x3a %u", shift->shiftNumber);
	fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
	printer_PrintLine(buffer, 'C');

	pv_PrintDateTimeShift(shift, 1);
	if (shift->shiftNumber != currSH->shiftNumber)
		pv_PrintDateTimeShift(shift, 0);

	sprintf(buffer, "%u", shift->numberOfTotalTransactions);
	printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, buffer, 0);
	if (shift->numberOfPurchaseTransactions) {
		sprintf(buffer, "%u", shift->numberOfPurchaseTransactions);
		printform_PrintAmount(IDS_REPORTS_ALL_SALES, buffer, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, shift->amountOfPurchaseTransactions, 0);
	}
	if (shift->numberOfFuelTransactions) {
		sprintf(buffer, "%u", shift->numberOfFuelTransactions);
		printform_PrintAmount(IDS_REPORTS_ALL_OIL, buffer, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_OILSALE_AMOUNTS, shift->amountOfFuelTransactions, 0);
	}
	if (shift->numberOfChargeTransactions) {
		sprintf(buffer, "%u", shift->numberOfChargeTransactions);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, buffer, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_CHARGE_AMOUNTS, shift->amountOfChargeTransactions, 0);
	}
	if (shift->numberOfBillTransactions) {
		sprintf(buffer, "%u", shift->numberOfBillTransactions);
		printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, buffer, 0);
		printform_PrintAmount(IDS_REPORTS_ALL_BILL_AMOUNTS, shift->amountOfBillTransactions, 0);
	}
}
void printform_PrePrint(Transaction* lpTran) {
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	printform_PrintHeader(lpTran->terminalId);
	printform_printForce(false, false);
	prePrintFlag = true;
}
void printform_PrePrint_Failed_QR( Transaction* pTranInfo) {
	char szTemp[64] = { 0 };
	char buffer[64];

	strcpy(buffer, stringsResource_getStringContent(IDS_PRINT_QR_GENERATE_FAIL));
	printer_PrintLineRev(buffer);

	strcpy(szTemp, pTranInfo->terminalId);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(IDS_TERMINAL_ID, szTemp);
	//reciept_paper_printMerchantId(pTranInfo);
	reciept_paper_printRrnAndTraceNumber(pTranInfo);
	printform_PrintField(IDS_FACTOR_NUMBER, Tran_QR_Info->QR_InvoiceNumber);

	if (pTranInfo->communicationError) {
		sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_CONNECTIN));
		printer_PrintLine(buffer, 'c');
	}
	else
		printform_PrintResponseCode(pTranInfo);


	printform_printBrandFooter();
	printform_printForce(false, false);
}
void printform_PrePrint_Failed_parmiss( Transaction* pTranInfo) {
	char szTemp[64] = { 0 };
	char buffer[64];

	if (!prePrintFlag)
		return;

	strcpy(buffer, stringsResource_getStringContent(IDS_PURCHASE_PARMISS));

	strcat(buffer, " - ");
	strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_RECEIPT));
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
	printer_PrintLineRev(buffer);
	printer_PrintLine(buffer, 'C');
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);

	strcpy(szTemp, pTranInfo->terminalId);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(IDS_TERMINAL_ID, szTemp);

	reciept_paper_printCardNumber(pTranInfo);

	printform_PrintField(IDS_ENTER_FACTOR_NO, pTranInfo->FactorNo);
	printform_PrintField(IDS_ENTER_CUSTOMER_NO, pTranInfo->CustomerId);
	printform_PrintField(IDS_ENTER_USER_ID, pTranInfo->UserId);

	reciept_paper_printRrnAndTraceNumber(pTranInfo);
	reciept_paper_printDateTime(pTranInfo);

	if (pTranInfo->actionCode == 0) {
		printform_PrintResponseCode(pTranInfo);
	}
	else {
		if (pTranInfo->communicationError) {
			sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_CONNECTIN));
			printer_PrintLine(buffer, 'c');
		}
		else
			printform_PrintResponseCode(pTranInfo);
	}

	if (i_ECR_Falg) {
		BYTE o_ErrorNo[4] = { 0 };
		strcpy((char *)o_ErrorNo, "-1");
		ecr_SendError(o_ErrorNo);
	}

	printform_printBrandFooter();
	printform_printForce(false, false);
}
void printform_PrePrint_Failed(Transaction* pTranInfo, int nShift) { //Check for printing without amount bug
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("printform_PrePrint_Failed() 1", "", "");
	communicationPort_usb_int_sendAsDecimal("printform_PrePrint_Failed() 2, pTranInfo->cIsoMsgType", pTranInfo->cIsoMsgType, "");
	communicationPort_usb_int_sendAsDecimal("printform_PrePrint_Failed() 3, nShift: ", nShift, "");
#endif

	char szTemp[64] = { 0 };

	char buffer[64] = { 0 };

	
	if (!prePrintFlag)
		return;

	////-----------------------------------------------------------------------------------------------------------------------------
	//switch (pTranInfo->cIsoMsgType) {
	//case isoSale:
	//case isoBalanceInquiry:
	//case isoBillPayment:
	//case isoNormalCharge:
	//case isoDirectCharge:
	//	reciept_paper_printTerminalIdAndDateTime(pTranInfo);
	//	break;
	//default:
	//	reciept_paper_printDateTime(pTranInfo);
	//	break;
	//}
	reciept_paper_printTerminalId(pTranInfo);
	if (strlen(pTranInfo->posId) != 0) {
		printform_PrintField(IDS_POS_ID, pTranInfo->posId);
	}
	////-----------------------------------------------------------------------------------------------------------------------------
	//switch (pTranInfo->cIsoMsgType) {
	//case isoSale:
	//	break;
	//case isoBalanceInquiry:
	//	break;
	//case isoBillPayment:
	//	printform_PrintField(IDS_PRINT_BILLID, pTranInfo->billId);
	//	printform_PrintField(IDS_PRINT_BILLAMOUNT, pTranInfo->payId);
	//	break;
	//case isoNormalCharge:
	//	break;
	//case isoDirectCharge:
	//	break;
	//default:
	//	break;
	//}
	////-----------------------------------------------------------------------------------------------------------------------------

	if (pTranInfo->cIsoMsgType == isoBillPayment) {
		strcpy(buffer, stringsResource_getStringContent(IDS_BILLPAYMNT_RECEIPT));
		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_RECEIPT));
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'C');
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);

		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		printform_PrintField(IDS_PRINT_BILLID, pTranInfo->billId);
		printform_PrintField(IDS_PRINT_BILLAMOUNT, pTranInfo->payId);
	}
	else {
		if (_CharityIndex > 0 && _CharityParentIndex > 0) {
			char buf[64] = { 0 };
			strcpy(buf, (char *)projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].uName);
			fontManagement_arabic_convertStringToPaxPS(buf, -1, 1);
			strcpy(buffer, buf);
		}
		else {
			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
				strcpy(buffer, stringsResource_getStringContent(IDS_MENU_OIL_SALE));
			}
			else if (pTranInfo->cIsoMsgType == isoIsacoFinancial) {
				strcpy(buffer, stringsResource_getStringContent(IDS_SALE_ISACO));
			}
			else if (pTranInfo->cIsoMsgType == isoIsacoVerify) {
				strcpy(buffer, stringsResource_getStringContent(IDS_ISACO_SALE_INQUIERY));
			}
			else {
				if (projectOfPurchaseWithId.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE)
					strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSale ? IDS_MENU_CUSTOMER_PURCHASE : IDS_MENU2_CUSTOMER_PAYMENT_SERVICE));
				else
					strcpy(buffer, stringsResource_getStringContent(pTranInfo->cIsoMsgType == isoSalewID ? IDS_MENU2_CUSTOMER_SALEWID : IDS_MENU_CUSTOMER_PURCHASE));
			}
		}

		strcat(buffer, " - ");
		strcat(buffer, stringsResource_getStringContent(IDS_CUSTOMER_RECEIPT));
		////fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		//printer_PrintLineRev(buffer);
		////printer_PrintLine(buffer, 'C');
		////fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);

		switch (terminalConfig_getPaperRecieptHighLightStatus()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_PrintLineRev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_PrintLine(buffer, 'c');
			break;
		}



		strcpy(szTemp, pTranInfo->terminalId);
		fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
		if (terminalConfig_getShiftPrintingStatus() == true) {
			char buffer[64] = { 0 };
			if (!nShift) {
				//if (0 == terminalConfig_getMerchantCurrentShift(pTranInfo->terminalId)->shiftNumber)
				//	merchant_LoadCurrentShift(pTranInfo->terminalId);
				nShift = terminalConfig_getMerchantCurrentShift(pTranInfo->terminalId)->shiftNumber;
			}
			sprintf(buffer, "%s/%02d", szTemp, nShift); //%d //temp 
			printform_PrintField(IDS_TERMINAL_SHIFT_ID, buffer);
		}
		else {
			printform_PrintField(IDS_TERMINAL_ID, szTemp);
		}


	}
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_printCardNumber(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_printRrnAndTraceNumber(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	//reciept_paper_printDateTime(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (pTranInfo->cIsoMsgType == isoIsacoFinancial || pTranInfo->cIsoMsgType == isoIsacoVerify) {
		reciept_paper_printFactorNumberAndServiceCode(pTranInfo);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	
	//switch (pTranInfo->cIsoMsgType) {
	//case isoSale:
	//case isoBalanceInquiry:
	//case isoBillPayment:
	//case isoNormalCharge:
	//case isoDirectCharge:
	//	reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
	//	break;
	//
	//default:
	//{
	//	if (pTranInfo->actionCode == 0) {
	//		printform_PrintResponseCode(pTranInfo);
	//	}
	//	else {
	//		if (pTranInfo->communicationError) {
	//			if (pTranInfo->communicationError == COMM_ERR_RECEIVETIMEOUT || pTranInfo->communicationError == COMM_ERR_RECEIVEERROR) {
	//				char buffer[256] = { 0 };
	//				sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
	//				printer_PrintLine(buffer, 'c');
	//
	//				if (pTranInfo->cIsoMsgType != isoBillPayment && pTranInfo->cIsoMsgType != isoBillPaymentInq) {
	//					memset(buffer, 0x00, sizeof(buffer));
	//
	//					strcpy(buffer, "\x2e\xa2\xfe\x8e\x91\xf5\xa4\xea\x20\xf1\xac\x91\x9f\x20\xa7\x91\xf5\x97\x20\x88\x88\x86\x81\x20\xf6\xea\xf3\x97\x20\xf9\xa4\x91\xf5\xaa\x20\x91\x93\x20\x91\xea\xaf\xf3\x20\xfd\xa4\xfe\xf0\xfe\x95\x20\x96\xfa\x9b\x20\x96\xa4\xf8\xac\xf7\xfe\x90\x20\xa4\xfe\xe8\xa4\xa2\x20\xa2\xaa\x20\xa2\xfb\x90\xf8\xa1\x20\x96\xa2\xf8\xe4\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xf9\x93\x20\x96\xe4\x91\xa8\x20\x82\x87\xe9\xa4\xe0\x20\xa4\xf8\xee\xa3\xf5\x20\xe6\xf3\x93\xf5\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xa5\x90\x20\xf9\x9b\xf8\xa4\xa8\xee\x20\x96\xa4\xf8\xac\xa4\xa2");
	//					fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
	//					printer_PrintLine(buffer, 'c');
	//				}
	//			}
	//			else {
	//				sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_CONNECTIN));
	//				printer_PrintLine(buffer, 'c');
	//			}
	//		}
	//		else {
	//			printform_PrintResponseCode(pTranInfo);
	//		}
	//	}
	//	//sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_CONNECTIN));
	//	//printer_PrintLine(buffer, 'c');
	//}
	//break;
	//}
	
	if (pTranInfo->actionCode == 0) {
		printform_PrintResponseCode(pTranInfo);
	}
	else {
		if (pTranInfo->communicationError) {
			if (pTranInfo->communicationError == COMM_ERR_RECEIVETIMEOUT || pTranInfo->communicationError == COMM_ERR_RECEIVEERROR) {
				char buffer[256] = { 0 };
				sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
				printer_PrintLine(buffer, 'c');
	
				if (pTranInfo->cIsoMsgType != isoBillPayment &&  pTranInfo->cIsoMsgType != isoBillPaymentInq) {
					memset(buffer, 0x00, sizeof(buffer));
	
					strcpy(buffer, "\x2e\xa2\xfe\x8e\x91\xf5\xa4\xea\x20\xf1\xac\x91\x9f\x20\xa7\x91\xf5\x97\x20\x88\x88\x86\x81\x20\xf6\xea\xf3\x97\x20\xf9\xa4\x91\xf5\xaa\x20\x91\x93\x20\x91\xea\xaf\xf3\x20\xfd\xa4\xfe\xf0\xfe\x95\x20\x96\xfa\x9b\x20\x96\xa4\xf8\xac\xf7\xfe\x90\x20\xa4\xfe\xe8\xa4\xa2\x20\xa2\xaa\x20\xa2\xfb\x90\xf8\xa1\x20\x96\xa2\xf8\xe4\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xf9\x93\x20\x96\xe4\x91\xa8\x20\x82\x87\xe9\xa4\xe0\x20\xa4\xf8\xee\xa3\xf5\x20\xe6\xf3\x93\xf5\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xa5\x90\x20\xf9\x9b\xf8\xa4\xa8\xee\x20\x96\xa4\xf8\xac\xa4\xa2");
					fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
					printer_PrintLine(buffer, 'c');
				}
			}
			else {
				sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_CONNECTIN));
				printer_PrintLine(buffer, 'c');
			}
		}
		else {
			printform_PrintResponseCode(pTranInfo);
		}
	}
	sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_CONNECTIN));
	printer_PrintLine(buffer, 'c');
	
	//-----------------------------------------------------------------------------------------------------------------------------
	if (i_ECR_Falg) {
		unsigned char o_ErrorNo[4] = { 0 };
		strcpy((char *)o_ErrorNo, "-1");
		ecr_SendError(o_ErrorNo);
	}


	switch (pTranInfo->cIsoMsgType) {
	case isoIsacoInquiry:
	case isoIsacoFinancial:
	case isoIsacoVerify:
		printer_printSpecialServicesLogo();
		break;
	}


	printform_printBrandFooter();
	printform_printForce(false, false);
}
void printform_PrePrint_Failed_Charge(Transaction* pTranInfo) {

#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("printform_PrePrint_Failed_Charge() 1", "", "");
#endif
	char buffer[64] = { 0 };

	if (!prePrintFlag)
		return;

#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("printform_PrePrint_Failed_Charge() 2", "", "");
#endif
	reciept_paper_printTitleOfChargeType(pTranInfo, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("printform_PrePrint_Failed_Charge() 3", "", "");
#endif

	switch (pTranInfo->cIsoMsgType)	{
	case isoNormalCharge:
		reciept_paper_printVoucherId(pTranInfo);
		//reciept_paper_printVoucherIdAndDateTime(pTranInfo);
		break;
	case isoDirectCharge:
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}
		//reciept_paper_printTerminalIdAndDateTime(pTranInfo);
		break;
	}



	reciept_paper_printAmountAndOperator(pTranInfo);

	reciept_paper_printCardNumber(pTranInfo);

	reciept_paper_printRrnAndTraceNumber(pTranInfo);
	reciept_paper_printDateTime(pTranInfo);

	//reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);

	if (pTranInfo->actionCode == 0) {
		printform_PrintResponseCode(pTranInfo);
	}
	else {
		if (pTranInfo->communicationError) {
			if (pTranInfo->communicationError == COMM_ERR_RECEIVETIMEOUT || pTranInfo->communicationError == COMM_ERR_RECEIVEERROR) {
				char buffer[256] = { 0 };
				sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
				printer_PrintLine(buffer, 'c');

				memset(buffer,0, sizeof(buffer));
				strcpy(buffer, "\x2e\xa2\xfe\x8e\x91\xf5\xa4\xea\x20\xf1\xac\x91\x9f\x20\xa7\x91\xf5\x97\x20\x88\x88\x86\x81\x20\xf6\xea\xf3\x97\x20\xf9\xa4\x91\xf5\xaa\x20\x91\x93\x20\x91\xea\xaf\xf3\x20\xfd\xa4\xfe\xf0\xfe\x95\x20\x96\xfa\x9b\x20\x96\xa4\xf8\xac\xf7\xfe\x90\x20\xa4\xfe\xe8\xa4\xa2\x20\xa2\xaa\x20\xa2\xfb\x90\xf8\xa1\x20\x96\xa2\xf8\xe4\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xf9\x93\x20\x96\xe4\x91\xa8\x20\x82\x87\xe9\xa4\xe0\x20\xa4\xf8\xee\xa3\xf5\x20\xe6\xf3\x93\xf5\x20\x91\xf5\xaa\x20\x92\x91\xa8\x9f\x20\xa5\x90\x20\xf9\x9b\xf8\xa4\xa8\xee\x20\x96\xa4\xf8\xac\xa4\xa2");
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
				printer_PrintLine(buffer, 'c');
				
			}
			else {
				sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_CONNECTIN));
				printer_PrintLine(buffer, 'c');
			}
		}
		else {
			printform_PrintResponseCode(pTranInfo);
		}
	}

	if (i_ECR_Falg) {
		unsigned char o_ErrorNo[4] = { 0 };
		strcpy((char*)o_ErrorNo, "-1");
		ecr_SendError(o_ErrorNo);
	}
	printform_printBrandFooter();
	printform_printForce(false, false);
}
void printform_ChangeMerchant(Transaction* pTranInfo, char* i_Merchant, char* i_TermId) {
	char szTemp[64] = { 0 };
	char buffer[64];

	printform_PrintHeader(pTranInfo->terminalId);

	sprintf(buffer, "%s", stringsResource_getStringContent(IDS_MENU2_CHANGE_MERCHANT));
	printer_arabic_setReverseModePrinting(1, 1);
	printer_PrintLine(buffer, 'c');
	printer_arabic_setReverseModePrinting(0, 0);

	if (strlen(i_Merchant) <= 0)
		strcpy(i_Merchant, "----------------");
	strcpy(szTemp, i_Merchant);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(IDS_OLD_MERCHANT_ID, szTemp);

	if (strlen(i_TermId) <= 0)
		strcpy(i_TermId, "----------------");
	strcpy(szTemp, i_TermId);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(IDS_OLD_TERMINAL_ID, szTemp);

	if (pTranInfo->actionCode == 0) {
		strcpy(szTemp, terminalConfig_getMainMerchantId());
		fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
		printform_PrintField(IDS_NEW_MERCHANT_ID, szTemp);

		strcpy(szTemp, terminalConfig_getMainTerminalId());
		fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
		printform_PrintField(IDS_NEW_TERMINAL_ID, szTemp);
		printform_PrintCurrentDateTime();
		printform_PrintResponseCode(pTranInfo);
	}
	else {
		printform_PrintCurrentDateTime();
		if (pTranInfo->communicationError) {
			sprintf(buffer, "***%s***", stringsResource_getStringContent(IDS_TRAN_ERR_UNSUCESSFULL_OPERATION));
			printer_PrintLine(buffer, 'c');
		}
		else
			printform_PrintResponseCode(pTranInfo);
	}

	printform_printBrandFooter();
	printform_printForce(false, false);
}
//======================================================================================
void printform_DateTimeTerminal( Transaction* pTranInfo) {
	//printform_DateTimeTerminal....	
	char szTemp[64] = { 0 };
	char szTerminalID_Trimed[9] = { 0 };

	strcpy(szTerminalID_Trimed, pTranInfo->terminalId);
	//common_trimLeft(szTerminalID_Trimed, '0') ;

	sprintf(szTemp, "%s/%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", szTerminalID_Trimed, pTranInfo->gregorianDateTime.hour, pTranInfo->gregorianDateTime.minutes,
		pTranInfo->solarDateTime.day, pTranInfo->solarDateTime.month, pTranInfo->solarDateTime.year);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(IDS_PRINT_DATE_TIME_TERMINALID, szTemp);
}
//=========================================================================================================================
int printform_QRGenerate( Transaction* pTranInfo) {
	//printform_QRGenerate....
	BITMAP_T _ptBitmap;
	ST_LCD_INFO _lcdinfo;
	int QR_Width = 0, QR_Height = 0;
	char szTemp[64];
	unsigned char _KeyPressed = 0xFF;
	int ret = 0;

	memset(&_ptBitmap, 0, sizeof(BITMAP_T));
	memset(&_lcdinfo, 0, sizeof(ST_LCD_INFO));

	if (deviceModel != DEVICE_MODEL_S80_MONO && deviceModel != DEVICE_MODEL_S80_MONO_GPRS) {
		CLcdGetInfo(&_lcdinfo);

		_ptBitmap.data = (unsigned char *)malloc(_lcdinfo.width * _lcdinfo.height * sizeof(int));
		_ptBitmap.size = _lcdinfo.width * _lcdinfo.height * sizeof(int);

		ret = GetQRCode(Tran_QR_Info->_F61, strlen(Tran_QR_Info->_F61), 4, 0, &_ptBitmap) == 0 ? 1 : 0;
		if (ret) {//OK Generate QR
			
			
			//if (deviceModel == DEVICE_MODEL_D210 || deviceModel == DEVICE_MODEL_S910_COLOR || deviceModel == DEVICE_MODEL_S80_COLOR) {
			//	screen_clear();
			//	CLcdBgDrawImg(0, 0, "Print_Cancel.jpg");
			//}
			switch (screen_isColor()) {
			case true:
				screen_clear();
				CLcdBgDrawImg(0, 0, "Print_Cancel.jpg");
				break;
			case false:
				break;
			}




			QR_Width = _ptBitmap.width;
			QR_Height = _ptBitmap.height;
			ret = DrawBarcode((_lcdinfo.width - QR_Width) / 2, 5, &_ptBitmap) == 0 ? 1 : 0;
		}
		free(_ptBitmap.data);
	}

	if (!ret) {
		showMessageBox(IDS_QR_GENERATE_FAIL, 0, MB_ERROR, TOP, DIALOG_SHOW_ANY_KEY);
		return(0);
	}

	_KeyPressed = getkey();

	if (_KeyPressed == KEYCANCEL)
		return(1);

	if (_KeyPressed == KEYENTER) {
		printform_PrintHeader(pTranInfo->terminalId);
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(IDS_POS_ID, pTranInfo->posId);
		}

		reciept_paper_printDateTime(pTranInfo);

		memset(szTemp, 0, sizeof(szTemp));
		sprintf(szTemp, "*** %s ***", stringsResource_getStringContent(IDS_PRINT_QR_GENERATE_OK));
		printer_PrintLine(szTemp, 'C');

		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, pTranInfo->amount, 1);
		// fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);

		 //printform_PrintSolidLine() ;

		printform_PrintField(IDS_FACTOR_NUMBER, Tran_QR_Info->QR_InvoiceNumber);

		printer_feedPrintingPaper(8);
		printer_setLeftBoundaryCharacter((380 - 210) / 2);
		ret = PrnQRCode(Tran_QR_Info->_F61, strlen(Tran_QR_Info->_F61), 4, 4) == 0 ? 1 : 0;
		printer_setLeftBoundaryCharacter(0);
		printer_feedPrintingPaper(8);

		//printform_PrintSolidLine() ;

		printer_feedPrintingPaper(3);

		printform_printBrandFooter();

		if (ret)
			ret = printform_printForce(false, false);
	}
	return(ret);
}
//=========================================================================================================================
void printform_QR_LastInquiry(char *_TerminalID, DateTime *_sDate, char *_Pan, char *_RRN, char *_TraceNumber, char *_Amount, char *_InvoiceNumber) {
	//printform_QR_LastInquiry....
	int ret = 0;
	char szTemp[64];
	char szTerminalID_Trimed[9] = { 0 };
	char szTraceNumber_Trimed[7] = { 0 };

	strcpy(szTerminalID_Trimed, _TerminalID);
	common_trimLeft(szTerminalID_Trimed, '0');

	strcpy(szTraceNumber_Trimed, _TraceNumber);
	common_trimLeft(szTraceNumber_Trimed, '0');

	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

	printform_PrintHeader(_TerminalID);

	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%s/%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", szTerminalID_Trimed, _sDate->hour, _sDate->minutes, _sDate->day, _sDate->month, _sDate->year);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(IDS_PRINT_DATE_TIME_TERMINALID, szTemp);

	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

	reciept_paper_printStringOfCardNumber(_Pan);

	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%s / %s", szTraceNumber_Trimed, _RRN);
	printform_PrintField(IDS_TRACE_NUMBER, szTemp);

	if (strlen(_InvoiceNumber) > 0)
		printform_PrintField(IDS_FACTOR_NUMBER, _InvoiceNumber);

	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "*** %s ***", stringsResource_getStringContent(IDS_PRINT_QR_SALE_OK));
	printer_PrintLine(szTemp, 'C');

	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
	printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, _Amount, 1);
	// fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);

	printer_feedPrintingPaper(3);

	printform_printBrandFooter();

	printform_printForce(false, false);
}
void printform_QrRecords(QrRecords inputQrRecords, char *_InvoiceNumber) {

#ifdef DEBUG_LEVEL_ON_PRINTER
	communicationPort_usb_string_send("Entrance to printform_QrRecords() ", "", "");
	communicationPort_usb_string_send("inputQrRecords.terminalId: ", inputQrRecords.terminalId, "");
	communicationPort_usb_string_send("inputQrRecords.amount: ", inputQrRecords.amount, "");
	communicationPort_usb_string_send("inputQrRecords.traceNumber: ", inputQrRecords.traceNumber, "");
	communicationPort_usb_string_send("inputQrRecords.referenceNumber: ", inputQrRecords.referenceNumber, "");
	communicationPort_usb_string_send("inputQrRecords.pan: ", inputQrRecords.pan, "");
	communicationPort_usb_string_send("inputQrRecords.dateTime: ", inputQrRecords.dateTime, "");
	communicationPort_usb_string_send("inputQrRecords.paymentType: ", inputQrRecords.paymentType, "");
#endif 

	int ret = 0;
	char szTemp[64];
	char szTerminalID_Trimed[8 + 1] = { 0 };
	char szTraceNumber_Trimed[6 + 1] = { 0 };
	////========================================================================================================


	////strcpy(szTerminalID_Trimed, _TerminalID);
	//strcpy(szTerminalID_Trimed, inputQrRecords.terminalId);
	//common_trimLeft(szTerminalID_Trimed, '0');
	////========================================================================================================


	////strcpy(szTraceNumber_Trimed, _TraceNumber);
	//strcpy(szTraceNumber_Trimed, inputQrRecords.traceNumber);
	//common_trimLeft(szTraceNumber_Trimed, '0');
	//========================================================================================================


	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	//========================================================================================================


	{
		char buffer[256] = { 0 };
		char tmp1[100] = { 0 };
		char tmp2[100] = { 0 };

		int nField = -1;


		switch ((terminalConfig_getSubLengthBusinessId() > 0)) {
		case true:
		{
			strcpy(tmp2, terminalConfig_getMerchantName(terminalConfig_getMainTerminalId()));
			strTrimSpace(tmp2);
			fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);



			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {

				strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
				strTrimSpace(tmp1);
				fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

				if ((strlen(tmp2) + strlen(tmp1)) < 30) {
					sprintf(buffer, "%s-%s", tmp2, tmp1);
				}
				else {
					sprintf(buffer, "%s", tmp2);
				}
			}
			else {

				char temporary[100] = { 0 };
				strcpy(temporary, terminalConfig_getMainMerchantPhoneNumber());
				strTrimSpace(temporary);
				fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);




				if ((strlen(tmp2) + strlen(temporary)) < 30) {

					sprintf(buffer, "%s-%s", tmp2, temporary);
				}
				else {
					sprintf(buffer, "%s", tmp2);
				}
			}
			//===============================================================================================
			printer_PrintLine(buffer, 'C');
			//===============================================================================================
			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {
				if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
					strcpy(buffer, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
					fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
					nField = IDS_PRINT_MERCHANT_PHONE;
				}
			}
			else if (*terminalConfig_getMerchantPostalCode(terminalConfig_getMainTerminalId())) {
				strcpy(buffer, terminalConfig_getMerchantPostalCode(terminalConfig_getMainTerminalId()));
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
				nField = IDS_PRINT_MERCHANT_ZIP;
			}
			if (nField != -1) {
				printform_PrintField(nField, buffer);
			}
		}
		break;

		case false:
		{
			strcpy(buffer, terminalConfig_getMainMerchantName());
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
			printer_PrintLine(buffer, 'C');

			strcpy(tmp2, terminalConfig_getMerchantName(terminalConfig_getMainTerminalId()));
			strTrimSpace(tmp2);
			fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {
				strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
				strTrimSpace(tmp1);
				fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

				if ((strlen(tmp2) + strlen(tmp1)) < 30) {
					sprintf(buffer, "%s-%s", tmp2, tmp1);
				}
				else {
					sprintf(buffer, "%s", tmp2);
				}
			}
			else {
				sprintf(buffer, "%s", tmp2);
			}
			//===============================================================================================
			printer_PrintLine(buffer, 'C');
			//===============================================================================================
			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {
				if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
					strcpy(buffer, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
					fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
					nField = IDS_PRINT_MERCHANT_PHONE;
				}
			}
			else if (*terminalConfig_getMerchantPostalCode(terminalConfig_getMainTerminalId())) {
				strcpy(buffer, terminalConfig_getMerchantPostalCode(terminalConfig_getMainTerminalId()));
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
				nField = IDS_PRINT_MERCHANT_ZIP;
			}
			else if (*terminalConfig_getMerchantAdderss(terminalConfig_getMainTerminalId())) {
				strcpy(buffer, terminalConfig_getMerchantAdderss(terminalConfig_getMainTerminalId()));
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
				nField = IDS_PRINT_MERCHANT_ADDRESS;
			}
			if (nField != -1) {
				printform_PrintField(nField, buffer);
			}
		}
		break;
		}
	}
	//========================================================================================================


	{
		//print TerminalId
		char szTermId[64] = { 0 };
		char szTemp[64] = { 0 };
		strcpy(szTermId, inputQrRecords.terminalId);
		strcpy(szTemp, szTermId);
		fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
		printform_PrintField(IDS_TERMINAL_ID, szTemp);
	}

	//========================================================================================================


	reciept_paper_printStringOfCardNumber(inputQrRecords.pan);

	//========================================================================================================


	//========================================================================================================
	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%s/%s", inputQrRecords.traceNumber, inputQrRecords.referenceNumber);
	printform_PrintField(IDS_TRACE_NUMBER, szTemp);
	//========================================================================================================


		DateTime gregorianDateTime;
		DateTime solarDateTime;
		
	
		{
			char year[4 + 1] = { 0 };
			char month[2 + 1] = { 0 };
			char day[2 + 1] = { 0 };
			char hour[2 + 1] = { 0 };
			char minute[2 + 1] = { 0 };
			char second[2 + 1] = { 0 };
			strcpy(year, common_SubString(year, inputQrRecords.dateTime, 0, 4));
			strcpy(month, common_SubString(month, inputQrRecords.dateTime, 4, 2));
			strcpy(day, common_SubString(day, inputQrRecords.dateTime, 6, 2));
			strcpy(hour, common_SubString(hour, inputQrRecords.dateTime, 8, 2));
			strcpy(minute, common_SubString(minute, inputQrRecords.dateTime, 10, 2));
			strcpy(second, common_SubString(second, inputQrRecords.dateTime, 12, 2));
		
			gregorianDateTime.year = (short int)atoi(year);
			gregorianDateTime.month = (char)atoi(month);
			gregorianDateTime.day = (char)atoi(day);
			gregorianDateTime.hour = (char)atoi(hour);
			gregorianDateTime.minutes = (char)atoi(minute);
			gregorianDateTime.seconds = (char)atoi(second);
		}
		dateTime_convertDateFromGregorianToPersian(&solarDateTime,&gregorianDateTime);



		char buffer[256] = { 0 };
		char szTime[64] = { 0 };
		char szDate[64] = { 0 };
		int len;
		int len2;
		int len3;

		sprintf(szTime, "%2.2d:%2.2d", gregorianDateTime.hour, gregorianDateTime.minutes);
		sprintf(szDate, "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year);
		len = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szDate);
		len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szTime);
		len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)"\x20");

		strcpy(buffer, szDate);
		while (len + len2 + len3 < 380) {
			strcat(buffer, "\x20");
			len += len3;
		}
		strcat(buffer, szTime);

		printer_PrintLine(buffer, 'C');

	//=========================================================================================================

	//========================================================================================================
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	//========================================================================================================



	//=========================================================================================================

	//print response ?

	//========================================================================================================
	if (strlen(_InvoiceNumber) > 0)
		printform_PrintField(IDS_FACTOR_NUMBER, _InvoiceNumber);
	//========================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
	printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, inputQrRecords.amount, 1);
	// fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
	//========================================================================================================
	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "*** %s ***", stringsResource_getStringContent(IDS_PRINT_QR_SALE_OK));
	printer_PrintLine(szTemp, 'C');
	//========================================================================================================
	printer_feedPrintingPaper(3);
	//========================================================================================================
	printform_printBrandFooter();
	//========================================================================================================
	printform_printForce(false, false);
	//========================================================================================================
}
//=========================================================================================================================
void printform_printFuelStationRecord(FuelStationRecord *inputFuelStationRecord) {

	int ret = 0;
	char szTemp[64];
	char szTerminalID_Trimed[8 + 1] = { 0 };
	char szTraceNumber_Trimed[6 + 1] = { 0 };
	//=====================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	//========================================================================================================
	{
		char buffer[256] = { 0 };
		char tmp1[100] = { 0 };
		char tmp2[100] = { 0 };

		int nField = -1;


		switch ((terminalConfig_getSubLengthBusinessId() > 0)) {
		case true:
		{
			strcpy(tmp2, terminalConfig_getMerchantName(terminalConfig_getMainTerminalId()));
			strTrimSpace(tmp2);
			fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {

				strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
				strTrimSpace(tmp1);
				fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

				if ((strlen(tmp2) + strlen(tmp1)) < 30) {
					sprintf(buffer, "%s-%s", tmp2, tmp1);
				}
				else {
					sprintf(buffer, "%s", tmp2);
				}
			}
			else {

				char temporary[100] = { 0 };
				strcpy(temporary, terminalConfig_getMainMerchantPhoneNumber());
				strTrimSpace(temporary);
				fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
				
				if ((strlen(tmp2) + strlen(temporary)) < 30) {
					sprintf(buffer, "%s-%s", tmp2, temporary);
				}
				else {
					sprintf(buffer, "%s", tmp2);
				}
			}
			//===============================================================================================
			printer_PrintLine(buffer, 'C');
			//===============================================================================================
			
			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {
				if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
					strcpy(buffer, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
					fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
					nField = IDS_PRINT_MERCHANT_PHONE;
				}
			}
			else if (*terminalConfig_getMerchantPostalCode(terminalConfig_getMainTerminalId())) {
				strcpy(buffer, terminalConfig_getMerchantPostalCode(terminalConfig_getMainTerminalId()));
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
				nField = IDS_PRINT_MERCHANT_ZIP;
			}
			if (nField != -1) {
				printform_PrintField(nField, buffer);
			}
		}
		break;

		case false:
		{
			strcpy(buffer, terminalConfig_getMainMerchantName());
			fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
			printer_PrintLine(buffer, 'C');

			strcpy(tmp2, terminalConfig_getMerchantName(terminalConfig_getMainTerminalId()));
			strTrimSpace(tmp2);
			fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {
				strcpy(tmp1, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
				strTrimSpace(tmp1);
				fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

				if ((strlen(tmp2) + strlen(tmp1)) < 30) {
					sprintf(buffer, "%s-%s", tmp2, tmp1);
				}
				else {
					sprintf(buffer, "%s", tmp2);
				}
			}
			else {
				sprintf(buffer, "%s", tmp2);
			}
			//===============================================================================================
			printer_PrintLine(buffer, 'C');
			//===============================================================================================
			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {
				if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
					strcpy(buffer, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
					fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
					nField = IDS_PRINT_MERCHANT_PHONE;
				}
			}
			else if (*terminalConfig_getMerchantPostalCode(terminalConfig_getMainTerminalId())) {
				strcpy(buffer, terminalConfig_getMerchantPostalCode(terminalConfig_getMainTerminalId()));
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 0);
				nField = IDS_PRINT_MERCHANT_ZIP;
			}
			else if (*terminalConfig_getMerchantAdderss(terminalConfig_getMainTerminalId())) {
				strcpy(buffer, terminalConfig_getMerchantAdderss(terminalConfig_getMainTerminalId()));
				fontManagement_arabic_convertStringToPaxPS(buffer, -1, 1);
				nField = IDS_PRINT_MERCHANT_ADDRESS;
			}
			if (nField != -1) {
				printform_PrintField(nField, buffer);
			}
		}
		break;
		}
	}
	//========================================================================================================
	printform_PrintLineResource(IDS_REPORT_10_LAST_TRANSACTION_OF_PETROL_STATION, 'C');
	//========================================================================================================
	if (strlen(terminalConfig.businessSetting.fuelStationSetting.nozzleNumber) > 0) {
		printform_PrintField(IDS_NAZEL_NUMBER, terminalConfig.businessSetting.fuelStationSetting.nozzleNumber);
	}
	//=====================================================================================================================
	{
		{
			//print TerminalId
			char szTermId[64] = { 0 };
			char szTemp[64] = { 0 };
			strcpy(szTermId, inputFuelStationRecord->terminalId);
			strcpy(szTemp, szTermId);
			fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
			printform_PrintField(IDS_TERMINAL_ID, szTemp);
		}
		//========================================================================================================
		{
			reciept_paper_printStringOfCardNumber(inputFuelStationRecord->pan);
		}
		//========================================================================================================
		{
			memset(szTemp, 0, sizeof(szTemp));
			sprintf(szTemp, "%s/%s", inputFuelStationRecord->traceNumber, inputFuelStationRecord->referenceNumber);
			printform_PrintField(IDS_TRACE_NUMBER, szTemp);
		}
		//========================================================================================================
		{
			DateTime gregorianDateTime;
			DateTime solarDateTime;
			{
				char year[4 + 1] = { 0 };
				char month[2 + 1] = { 0 };
				char day[2 + 1] = { 0 };
				char hour[2 + 1] = { 0 };
				char minute[2 + 1] = { 0 };
				char second[2 + 1] = { 0 };
				strcpy(year, common_SubString(year, inputFuelStationRecord->dateTime, 0, 4));
				strcpy(month, common_SubString(month, inputFuelStationRecord->dateTime, 4, 2));
				strcpy(day, common_SubString(day, inputFuelStationRecord->dateTime, 6, 2));
				strcpy(hour, common_SubString(hour, inputFuelStationRecord->dateTime, 8, 2));
				strcpy(minute, common_SubString(minute, inputFuelStationRecord->dateTime, 10, 2));
				strcpy(second, common_SubString(second, inputFuelStationRecord->dateTime, 12, 2));

				gregorianDateTime.year = (short int)atoi(year);
				gregorianDateTime.month = (char)atoi(month);
				gregorianDateTime.day = (char)atoi(day);
				gregorianDateTime.hour = (char)atoi(hour);
				gregorianDateTime.minutes = (char)atoi(minute);
				gregorianDateTime.seconds = (char)atoi(second);
			}

			dateTime_convertDateFromGregorianToPersian(&solarDateTime,&gregorianDateTime);

			char buffer[256] = { 0 };
			char szTime[64] = { 0 };
			char szDate[64] = { 0 };
			int len1;
			int len2;
			int len3;

			sprintf(szTime, "%2.2d:%2.2d", gregorianDateTime.hour, gregorianDateTime.minutes);
			sprintf(szDate, "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year);
			len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szDate);
			len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szTime);
			len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)"\x20");

			strcpy(buffer, szDate);
			while (len1 + len2 + len3 < 380) {
				strcat(buffer, "\x20");
				len1 += len3;
			}
			strcat(buffer, szTime);

			printer_PrintLine(buffer, 'C');
		}
		//=========================================================================================================
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//========================================================================================================
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
		printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, inputFuelStationRecord->amount, 1);
	}
	//========================================================================================================
	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "*** %s ***", stringsResource_getStringContent(IDS_PRINT_PETROL_STATION_OK));
	printer_PrintLine(szTemp, 'C');
	//========================================================================================================
	printer_feedPrintingPaper(3);
	//========================================================================================================
	printform_printBrandFooter();
	//========================================================================================================
	printform_printForce(false, false);
	//========================================================================================================
}
//=========================================================================================================================
void printform_Sukht_LastInquiry(char *_TerminalID, DateTime *_sDate, char *_Pan, char *_RRN, char *_TraceNumber, char *_Amount, char *_NazelNumber) {




	//printform_QR_LastInquiry....
	int ret = 0;
	char szTemp[64];
	char szTerminalID_Trimed[9] = { 0 };
	char szTraceNumber_Trimed[7] = { 0 };

	strcpy(szTerminalID_Trimed, _TerminalID);
	common_trimLeft(szTerminalID_Trimed, '0');

	strcpy(szTraceNumber_Trimed, _TraceNumber);
	common_trimLeft(szTraceNumber_Trimed, '0');

	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

	printform_PrintHeader(_TerminalID);


	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%s/%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", szTerminalID_Trimed, _sDate->hour, _sDate->minutes, _sDate->day, _sDate->month, _sDate->year);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(IDS_PRINT_DATE_TIME_TERMINALID, szTemp);


	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

	reciept_paper_printStringOfCardNumber(_Pan);


	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%s / %s", szTraceNumber_Trimed, _RRN);
	printform_PrintField(IDS_TRACE_NUMBER, szTemp);


	if (strlen(_NazelNumber) > 0) {

		printform_PrintField(IDS_NAZEL_NUMBER, _NazelNumber);
	}

	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "*** %s ***", stringsResource_getStringContent(IDS_PRINT_QR_SALE_OK));
	printer_PrintLine(szTemp, 'C');



	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
	printform_PrintAmount(IDS_PRINT_AMOUNT_RIAL, _Amount, 1);
	// fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);


	printer_feedPrintingPaper(3);


	printform_printBrandFooter();



	printform_printForce(false, false);



}
//=========================================================================================================================
void Print_RepScrollTransDetails(Transaction* tran_info) {
	//Print_RepScrollTransDetails ...

	printform_PrintPrintSettlemnet2(tran_info);

	//TODO: Added by Moslehi
	printform_printBrandFooter();

	//TODO: These following lines has been commented by Moslehi
	//printform_printForce(false, false);
	//repscroll_HeaderMustPrint = true;
}
//=================================================================================================================================

//This is main function
void reciept_demo_showTransaction_1(Transaction* transaction) {
	int nYes;
	int nNo;
	int nSpace;
	int nSpaces = 0;
	char tmpValue[16] = { 0 };
	char szTemp[25] = { 0 };
	char sTmp[50] = { 0 };
	int nWidth = 300;
	int line = 1;
	char szThousandsNumber[40] = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	//-----------------------------------------------------------------------------------------------------------------------------
	bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
	memset(sTmp, 0, sizeof(sTmp));
	sprintf(sTmp, "**%s**", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD);
	screen_showStringOnCenter(0, sTmp);
	//-----------------------------------------------------------------------------------------------------------------------------
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
	//-----------------------------------------------------------------------------------------------------------------------------
	{//traceNumber
		sprintf(tmpValue, "%d", transaction->traceNumber);
		strcpy(sTmp, "\xa9\x20\x95\xfe\xf0\xfe\xa4\xfd");
		fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
		nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
		nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
		nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
			strcat(sTmp, "\x20");
			nSpaces++;
		}
		strcat(sTmp, tmpValue);
		screen_showStringOnCenter(line, sTmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{//rrn
		nSpaces = 0;
		memset(tmpValue, 0, sizeof(tmpValue));
		memset(sTmp, 0, sizeof(sTmp));

		memcpy(tmpValue, transaction->referenceNumber, strlen(transaction->referenceNumber));
		strcpy(sTmp, "\xf5\xa4\x9b\xe2");
		fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
		nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
		nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
		nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
			strcat(sTmp, "\x20");
			nSpaces++;
		}
		strcat(sTmp, tmpValue);

		screen_showStringOnCenter(line, sTmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{//amount
		char* p = transaction->amount;
		while (*p == '0') {
			p++;
		}
		nSpaces = 0;
		memset(tmpValue, 0, sizeof(tmpValue));
		memset(sTmp, 0, sizeof(sTmp));

		if (font_specialDeviceModel()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}

		strcpy(szTemp, *p ? p : "0");
		common_ThousandsGroup(szTemp, szThousandsNumber);
		strcpy(tmpValue, szThousandsNumber);
		strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_AMOUNT_RIAL));
		nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
		nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
		nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
			strcat(sTmp, "\x20");
			nSpaces++;
		}
		strcat(sTmp, tmpValue);

		screen_showStringOnCenter(line, sTmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{//ask question
		screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW));
		nSpaces = 0;
		memset(tmpValue, 0, sizeof(tmpValue));
		memset(sTmp, 0, sizeof(sTmp));

		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
		strcpy(tmpValue, "\xa2\xee\xf5\xf9\x20\xa5\xa4\xa2\x29\x97\xac\x9f\xfe\x9e\x28");
		fontManagement_arabic_convertStringToPaxPS(tmpValue, -1, 0);
		strcpy(sTmp, "\xa2\xa4\xfe\x91\xea\x96\x20\xa4\xa8\xfe\xa2");
		fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
		nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
		nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
		nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
			strcat(sTmp, "\x20");
			nSpaces++;
		}
		strcat(sTmp, tmpValue);

		screen_showStringOnCenter(line, sTmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT);
	//-----------------------------------------------------------------------------------------------------------------------------


}
//This is test function
void reciept_demo_showTransaction_2(Transaction* transaction) {

	int nYes;
	int nNo;
	int nSpace;
	int nSpaces = 0;
	char tmpValue[16] = { 0 };
	char szTemp[25] = { 0 };
	char sTmp[50] = { 0 };
	int nWidth = 300;
	int line = 1;
	char szThousandsNumber[40] = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (screen_isColor()) {
	case true:
	{
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("reciept_demo_showTransaction 1", "", "");
#endif
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
		memset(sTmp, 0, sizeof(sTmp));
		sprintf(sTmp, "**%s**", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD);
		screen_showStringOnCenter(0, sTmp);
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//traceNumber
			sprintf(tmpValue, "%d", transaction->traceNumber);
			strcpy(sTmp, "\xa9\x20\x95\xfe\xf0\xfe\xa4\xfd");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);
			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//rrn
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			memcpy(tmpValue, transaction->referenceNumber, strlen(transaction->referenceNumber));
			strcpy(sTmp, "\xf5\xa4\x9b\xe2");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//amount
			char* p = transaction->amount;
			while (*p == '0') {
				p++;
			}
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));

			strcpy(szTemp, *p ? p : "0");
			common_ThousandsGroup(szTemp, szThousandsNumber);
			strcpy(tmpValue, szThousandsNumber);
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_AMOUNT_RIAL));
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//ask question
			screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW));
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
			strcpy(tmpValue, "\xa2\xee\xf5\xf9\x20\xa5\xa4\xa2\x29\x97\xac\x9f\xfe\x9e\x28");
			fontManagement_arabic_convertStringToPaxPS(tmpValue, -1, 0);
			strcpy(sTmp, "\xa2\xa4\xfe\x91\xea\x96\x20\xa4\xa8\xfe\xa2");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT);
		//-----------------------------------------------------------------------------------------------------------------------------
	}
	break;
	case false:
	{
#ifdef DEBUG_LEVEL_ON_PRINTER
		communicationPort_usb_string_send("reciept_demo_showTransaction 2", "", "");
#endif

		//-----------------------------------------------------------------------------------------------------------------------------
		//screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		//bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
		memset(sTmp, 0, sizeof(sTmp));
		sprintf(sTmp, "**%s**", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT);
		
		screen_showStringOnCenter(0, sTmp);
		
		timer_createDelay(1000);
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//traceNumber
			sprintf(tmpValue, "%d", transaction->traceNumber);
			strcpy(sTmp, "\xa9\x20\x95\xfe\xf0\xfe\xa4\xfd");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);
			screen_showStringOnCenter(line, sTmp);
			line++;
		}

		timer_createDelay(1000);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//rrn
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			memcpy(tmpValue, transaction->referenceNumber, strlen(transaction->referenceNumber));
			strcpy(sTmp, "\xf5\xa4\x9b\xe2");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//amount
			char* p = transaction->amount;
			while (*p == '0') {
				p++;
			}
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));

			strcpy(szTemp, *p ? p : "0");
			common_ThousandsGroup(szTemp, szThousandsNumber);
			strcpy(tmpValue, szThousandsNumber);
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_AMOUNT_RIAL));
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//ask question
			//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW));
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
			strcpy(tmpValue, "\xa2\xee\xf5\xf9\x20\xa5\xa4\xa2\x29\x97\xac\x9f\xfe\x9e\x28");
			fontManagement_arabic_convertStringToPaxPS(tmpValue, -1, 0);
			strcpy(sTmp, "\xa2\xa4\xfe\x91\xea\x96\x20\xa4\xa8\xfe\xa2");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT);
		//-----------------------------------------------------------------------------------------------------------------------------

	}
	break;
	}

}

void getTransTypeToPrint(Transaction* pTranInfo,char* output) {

	switch (pTranInfo->cIsoMsgType)
	{
	case isoSale:
	case isoEmvFinancial:
	case isoSubsidy:
	case isoSalewID:
	case isoOilSale:
	case isoGasSale:
	case isoTermeCardFinancial:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
	case isoParmissSale:
	case isoFuelFinancial:
	case isoIsacoFinancial:
	{
		strcpy(output, stringsResource_getStringContent(IDS_MENU_CUSTOMER_PURCHASE));
	}
	break;
	case isoBillPayment:
	case isoBillPaymentInq:
	{
		strcpy(output, stringsResource_getStringContent(IDS_REPSCROLL_SELECTTRANSKIND_BILL));
	}
	break;
	case isoNormalCharge:
	case isoDirectCharge:
	{
		strcpy(output, stringsResource_getStringContent(IDS_DIRECT_CHARGE_TYPE_2));
	}
	break;
	default:
		memset(output, 0, sizeof(output));
		break;
	}
}

void reciept_demo_showTransaction(Transaction* transaction) {

	debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	int nYes;
	int nNo;
	int nSpace;
	int nSpaces = 0;
	char tmpValue[32] = { 0 };
	char szTemp[25] = { 0 };
	char sTmp[128] = { 0 };
	int nWidth = 300;
	int nHeight = 0;
	int line = 1;
	char szThousandsNumber[40] = { 0 };
	char transType[64] = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (screen_isColor()) {
	case true:
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		break;
	case false:
		if (font_specialDeviceModel()) {
			//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		}
		else {
			//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
		//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (screen_isColor()) {
	case true:
		nWidth = 300;
		break;
	case false:
		ScrGetLcdSize(&nWidth, &nHeight);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------


	getTransTypeToPrint(transaction,transType);
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (screen_isColor()) {
	case true:
	{
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
		memset(sTmp, 0, sizeof(sTmp));
		if (strlen(transType) == 0) {
			sprintf(sTmp, "**%s**", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		}
		else {
			sprintf(sTmp, "*%s-%s*", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL), transType);
		}
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD);
		screen_showStringOnCenter(0, sTmp);
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		{//TerminalId
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));
			sprintf(tmpValue, "%s", transaction->terminalId);
			strcpy(sTmp, "\x95\x91\xfe\x91\xf7\xf9");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");



			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");

				nSpaces++;
			}
			strcat(sTmp, tmpValue);
			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		//{//PosId
		//	if (strlen(transaction->posId) != 0) {
		//		nSpaces = 0;
		//		memset(tmpValue, 0, sizeof(tmpValue));
		//		memset(sTmp, 0, sizeof(sTmp));
		//		sprintf(tmpValue, "%s", transaction->posId);
		//		strcpy(sTmp, "\xee\xa2\x20\xee\x91\xa4\x97\xa1\xf8\x90\xf6");
		//		fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
		//		nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
		//		nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
		//		nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
		// 
		//		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
		//			strcat(sTmp, "\x20");
		// 
		//			nSpaces++;
		//		}
		//		strcat(sTmp, tmpValue);
		//		screen_showStringOnCenter(line, sTmp);
		//		line++;
		//	}
		//}
		//-----------------------------------------------------------------------------------------------------------------------------
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		{//rrn
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			memcpy(tmpValue, transaction->referenceNumber, strlen(transaction->referenceNumber));
			strcpy(sTmp, "\xf5\xa4\x9b\xe2");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		{//amount
			char* p = transaction->amount;
			while (*p == '0') {
				p++;
			}
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			if (font_specialDeviceModel()) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			}

			strcpy(szTemp, *p ? p : "0");
			common_ThousandsGroup(szTemp, szThousandsNumber);
			strcpy(tmpValue, szThousandsNumber);
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_AMOUNT_RIAL));
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//ask question
			if (terminalConfig_printHasCondition(transaction)) {
				//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

				screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLACK));
				//nSpaces = 0;
				//memset(tmpValue, 0, sizeof(tmpValue));
				//memset(sTmp, 0, sizeof(sTmp));

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
				//strcpy(tmpValue, "\xa2\xee\xf5\xf9\x20\xa5\xa4\xa2\x29\x97\xac\x9f\xfe\x9e\x28");
				//fontManagement_arabic_convertStringToPaxPS(tmpValue, -1, 0);
				//strcpy(sTmp, "\xa2\xa4\xfe\x91\xea\x96\x20\xa4\xa8\xfe\xa2");
				//fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
				//nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
				//nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
				//nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
				//while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				//	strcat(sTmp, "\x20");
				//	nSpaces++;
				//}
				//strcat(sTmp, tmpValue);

				screen_showStringOnCenter(line, stringsResource_getStringContent(IDS_GET_RECIEPT_WITH_ENTER_KEY));
				line++;
				//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

			}
			else {
				//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

				screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW));
				//nSpaces = 0;
				//memset(tmpValue, 0, sizeof(tmpValue));
				//memset(sTmp, 0, sizeof(sTmp));

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
				//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_40_DOTS_HEIGHT_BOLD));
				//strcpy(tmpValue, "\xa2\xee\xf5\xf9\x20\xa5\xa4\xa2\x29\x97\xac\x9f\xfe\x9e\x28");
				//fontManagement_arabic_convertStringToPaxPS(tmpValue, -1, 0);
				//strcpy(sTmp, "\xa2\xa4\xfe\x91\xea\x96\x20\xa4\xa8\xfe\xa2");
				//fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
				//nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
				//nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
				//nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
				//while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				//	strcat(sTmp, "\x20");
				//	nSpaces++;
				//}
				//strcat(sTmp, tmpValue);

				screen_showStringOnCenter(line, stringsResource_getStringContent(IDS_DEMO_TRANSACTION_CONTEXT));
				line++;
				//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

			}
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT);
		//-----------------------------------------------------------------------------------------------------------------------------
	}
	break;
	case false:
	{
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);


		////-----------------------------------------------------------------------------------------------------------------------------
		////screen_clear();
		////-----------------------------------------------------------------------------------------------------------------------------
		////bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		////-----------------------------------------------------------------------------------------------------------------------------
		////screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
		memset(sTmp, 0, sizeof(sTmp));
		if (strlen(transType) == 0) {
			sprintf(sTmp, "**%s**", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL));
		}
		else {
			sprintf(sTmp, "*%s-%s*", stringsResource_getStringContent(IDS_TRANSACTION_SUCCESSFULL), transType);
		}
		////fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT);
		screen_showStringOnCenter(0, sTmp);
		////-----------------------------------------------------------------------------------------------------------------------------
		////fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
		////-----------------------------------------------------------------------------------------------------------------------------
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		{//TerminalId
			sprintf(tmpValue, "%s", transaction->terminalId);
			strcpy(sTmp, "\x95\x91\xfe\x91\xf7\xf9");
			fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");

			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);
			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		//
		//	while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
		//		strcat(sTmp, "\x20");
		//		nSpaces++;
		//	}
		//	strcat(sTmp, tmpValue);
		//
		//	screen_showStringOnCenter(line, sTmp);
		//	line++;
		//}
		//-----------------------------------------------------------------------------------------------------------------------------
		//debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

		{//amount
			char* p = transaction->amount;
			while (*p == '0') {
				p++;
			}
			nSpaces = 0;
			memset(tmpValue, 0, sizeof(tmpValue));
			memset(sTmp, 0, sizeof(sTmp));

			////fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));

			strcpy(szTemp, *p ? p : "0");
			common_ThousandsGroup(szTemp, szThousandsNumber);
			strcpy(tmpValue, szThousandsNumber);
			strcpy(sTmp, stringsResource_getStringContent(IDS_PRINT_AMOUNT_RIAL));
			nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
			nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
			nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");


			while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				strcat(sTmp, "\x20");
				nSpaces++;
			}
			strcat(sTmp, tmpValue);

			screen_showStringOnCenter(line, sTmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//ask question
			if (terminalConfig_printHasCondition(transaction)) {
				screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLACK));
				//nSpaces = 0;
				//memset(tmpValue, 0, sizeof(tmpValue));
				//memset(sTmp, 0, sizeof(sTmp));

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
				//strcpy(tmpValue, "\xa2\xee\xf5\xf9\x20\xa5\xa4\xa2\x29\x97\xac\x9f\xfe\x9e\x28");
				//fontManagement_arabic_convertStringToPaxPS(tmpValue, -1, 0);
				//strcpy(sTmp, "\xa2\xa4\xfe\x91\xea\x96\x20\xa4\xa8\xfe\xa2");
				//fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
				//nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
				//nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
				//nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
				//while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				//	strcat(sTmp, "\x20");
				//	nSpaces++;
				//}
				//strcat(sTmp, tmpValue);

				screen_showStringOnCenter(line, stringsResource_getStringContent(IDS_GET_RECIEPT_WITH_ENTER_KEY));
				line++;
			}
			else {

				screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW));
				//nSpaces = 0;
				//memset(tmpValue, 0, sizeof(tmpValue));
				//memset(sTmp, 0, sizeof(sTmp));

				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
				//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_40_DOTS_HEIGHT_BOLD));
				//strcpy(tmpValue, "\xa2\xee\xf5\xf9\x20\xa5\xa4\xa2\x29\x97\xac\x9f\xfe\x9e\x28");
				//fontManagement_arabic_convertStringToPaxPS(tmpValue, -1, 0);
				//strcpy(sTmp, "\xa2\xa4\xfe\x91\xea\x96\x20\xa4\xa8\xfe\xa2");
				//fontManagement_arabic_convertStringToPaxPS(sTmp, -1, 0);
				//nYes = screen_arabicFont_getStringWidth((unsigned char*)sTmp);
				//nNo = screen_arabicFont_getStringWidth((unsigned char*)tmpValue);
				//nSpace = screen_arabicFont_getStringWidth((unsigned char*)"\x20");
				//while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
				//	strcat(sTmp, "\x20");
				//	nSpaces++;
				//}
				//strcat(sTmp, tmpValue);

				screen_showStringOnCenter(line, stringsResource_getStringContent(IDS_DEMO_TRANSACTION_CONTEXT));
				communicationPort_usb_int_sendAsDecimal("Context_Size: ", screen_arabicFont_getStringWidth((unsigned char*)stringsResource_getStringContent(IDS_DEMO_TRANSACTION_CONTEXT)), "");
				communicationPort_usb_int_sendAsDecimal("nWidth: ", nWidth, "");
				
				line++;
			}
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		//-----------------------------------------------------------------------------------------------------------------------------

	}
	break;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_DEMO_RECIEPT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);

}


//===================================================================================================================================

