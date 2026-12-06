#include "../Inc/Common.h"
#include "../Inc/Reciept.h"
#include "pal/pal_system.h"
#include "pal/pal_keyboard.h"
#include "hps/hps_mempool.h"
//=============================================================================================================
#include <arabic_farsi_api.h>
//#include "../Inc/cnv_chr.h"
#include "../Inc/FontManagement.h"




int prePrintFlag = false;
bool repscroll_HeaderMustPrint = false ;
void reciept_paper_printSignalStrength() {
	unsigned char signal = 5;
	//int wifiSignal;
	char Result[64];

	strcpy(Result, TR_CP1256("شارژ باتری تکمیل است", "Connection Strength"));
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

	strcpy(BatteryLevel, TR_CP1256("تست کارت غیر تماسی: ", "Battery Level"));
	batteryStatus = pal_system_battery_level();
	switch (batteryStatus)
	{
	case 0:
		strcat(BatteryLevel, TR_CP1256("دستگاه فاقدپیکربندی است", "Err1 Low Battery"));
		strcat(BatteryLevel, TR_CP1256("باتری پایانه ", "Err1 Low Battery"));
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
		strcat(BatteryLevel, TR_CP1256("درصد باتری: ", "Battery Is Charging"));
		printer_PrintLine(BatteryLevel, 'C');
		break;
	default:
		break;
	}


}
void reciept_paper_printConnectionType(void) {
	char conectionType[128];

	strcpy(conectionType, TR_CP1256("شناسه غیرمجاز", "Connect With"));
	switch (terminalConfig_getConnectionType())
	{
	case CONNECTION_TYPE_GPRS:

		strcat(conectionType, TR_CP1256("تلفن", "Connection Type GPRS"));
		printer_PrintLine(conectionType, 'C');
		break;
	case CONNECTION_TYPE_HDLC:
		strcat(conectionType, TR_CP1256("نوع اتصال", "Connection Type Modem"));
		printer_PrintLine(conectionType, 'C');
		break;
	case CONNECTION_TYPE_LAN:
		strcat(conectionType, TR_CP1256("جی پی آر اس", "Connection Type LAN"));
		//strcat(conectionType, TR_CP1256("ارتباط از طریق ", "Connection Type LAN"));
		printer_PrintLine(conectionType, 'C');
		break;
	case CONNECTION_TYPE_WIFI:
		strcat(conectionType, TR_CP1256("شناسه اشتباه است", "Connection Type WiFi"));
		printer_PrintLine(conectionType, 'C');
		break;
	default:
		break;
	}
}
void reciept_paper_printPinRequirement(Transaction*thisTransaction) {
	uint8_t buffer[128] = { 0 };
	if (transaction_isKahroba(thisTransaction)) {
		strcpy(buffer, TR_CP1256("تنظیمات مخفی", "Transaction"));
		strcat(buffer, " ");
		strcat(buffer, TR_CP1256("تراکنش", "Contactless"));
		strcat(buffer, " ");
		if (transaction_kahroba_getPinRequirement(thisTransaction)) {
		strcat(buffer, TR_CP1256("بدون رمز", "With PIN"));
		}
		else {
			strcat(buffer, TR_CP1256("کیوآر", "Without PIN"));
		}
	}
	else {
		strcpy(buffer, TR_CP1256("تنظیمات مخفی", "Transaction"));
		strcat(buffer, " ");
		strcat(buffer, TR_CP1256("تماسی", "Magnetic"));
		strcat(buffer, " ");
			strcat(buffer, TR_CP1256("بدون رمز", "With PIN"));
	}


	
	printer_PrintLine(buffer, 'C');
}

void reciept_paper_printPiccStatus(int PiccStatus) {
	char PiccResult[64];
	
	strcpy(PiccResult, TR_CP1256("شناسایی ناموفق", "Picc Test"));
	switch (PiccStatus)
	{
	case PICC_OK:
		strcat(PiccResult, TR_CP1256("فاقد ماژول غیر تماسی", "Picc Detected"));
		printer_PrintLine(PiccResult, 'C');
		break;
	case PICC_NOT_OK:
		strcat(PiccResult, TR_CP1256("لغو توسط کاربر", "Picc Not Detected"));
		printer_PrintLine(PiccResult, 'C');
		break;
	case PICC_CANCELED:
		strcat(PiccResult, TR_CP1256("شناسایی موفق", "Picc Canceled"));
		printer_PrintLine(PiccResult, 'C');
		break;
	case PICC_NOT_EXIST:
		strcat(PiccResult, TR_CP1256(" کارت خود را مقابل دستگاه بگیرید", "Picc Not Exist"));
		printer_PrintLine(PiccResult, 'C');
		break;
	default:
		break;
	}
}

int print_InitFont(void) {
	uint32_t id = font_open_file("PRNFONT.FONT");
	if (id != (uint32_t)AR_OPENFILE_ERROR && id != (uint32_t)AR_PARA_ERROR) {
		font_select_raw(FONT_TARGET_PRINTER, id, FONT_SIZE_08);
	} else if (g_printer_font_handle != 0u) {
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
	}
	printer_arabicFont_initialize();
	printer_arabic_setAlign(AR_ALIGN_CENTER);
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
				if (!uiShowDialog(DIALOG_CANCEL_OK, 2, TR("کارمزد: 0441 ریال", "Out of Paper"), TR("کاغذ تمام شد", "Try Again"))) {
					PrnInit();
					return bRet;
				}
				break;
			case 0x08:
				if (!uiShowDialog(DIALOG_PLS_WAIT, 2, TR("چاپ با مشکل مواجه شده است.", "Printer Is Printer Overheated"), TR("در حال بارگذاری ...", "Please Wait"))) {
					PrnInit();
					return bRet;
				}
				break;
			default:
				if (!uiShowDialog(DIALOG_CANCEL_OK, 2, TR("اخذ رسید با کلید تایید", "Print Has Error"), TR("کاغذ تمام شد", "Try Again"))) {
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
		printform_PrintField(TR("تغییر بستر ارتباطی", "Trace"), buffer);
	}
	else {
		if (terminalConfig.twoLineStatus == 0x00) {
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "%d / %s", pti->traceNumber, pti->referenceNumber);
			printform_PrintField(TR("تراکنش موفق", "Trace Number"), buffer);
		}
		else if (terminalConfig.twoLineStatus == 0x01) {
			printform_PrintField(TR("شماره پیگیری", "Refno"), (char *)pti->referenceNumber);
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "%d", pti->traceNumber);
			printform_PrintField(TR("تغییر بستر ارتباطی", "Trace"), buffer);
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
void printform_PrintLineResource(const char* szTextUtf8, char Align) {
	char cpBuf[128] = { 0 };
	if (!szTextUtf8 || szTextUtf8[0] == ' ') return;
	fontManagement_utf8ToPaxPS(szTextUtf8, cpBuf, sizeof(cpBuf));
	printer_PrintLine(cpBuf, Align);
}
void printform_PrintSolidLine(void) {
	char szLine[50];
	memset(szLine, '-', 50);
	szLine[printer_getLengthWidth()] = '\0';
	printer_PrintLine(szLine, 'C');
}
void printform_PrintField2(const char* szFieldNameUtf8, char *szData) {
    char szText[50] = {0};
    char szSpace[50] = {0};
    int nFieldNameLength, nDataLength;
    char cpField[96] = { 0 };
    const char *szFieldName = "";
    char cColon = (szFieldNameUtf8 == NULL || szFieldNameUtf8[0] == ' ') ? ' ' : ':';
    if (szFieldNameUtf8 && szFieldNameUtf8[0] != ' ') { fontManagement_utf8ToPaxPS(szFieldNameUtf8, cpField, sizeof(cpField)); szFieldName = cpField; }
    nFieldNameLength = strlen(szFieldName);
	nDataLength = strlen(szData);
    if ((nFieldNameLength + nDataLength + 1) > printer_getLengthWidth()) {
        printform_PrintField(szFieldNameUtf8, "");
        printform_PrintField(NULL, szData);
    } else if ((nFieldNameLength + nDataLength + 1) == printer_getLengthWidth()) {
		sprintf(szText, "%s%c%s", szFieldName, cColon, szData);
        printer_PrintLine(szText, 'R');
	} else {
        memset(szSpace, ' ', printer_getLengthWidth() - (nFieldNameLength + nDataLength + 1));
        sprintf(szText, "%s%c%s%s", szFieldName, cColon, szSpace, szData);
        printer_PrintLine(szText, 'R');
    }
}
void printform_PrintField(const char* szFieldNameUtf8, char *szData) {
    char szText[256] = {0};
	char buffer[64];
    int nFieldNameLength, nDataLength, nSpaceLen;

	char cpField[96] = { 0 };
	const char *szFieldName = "";
	if (szFieldNameUtf8 && szFieldNameUtf8[0] != '\0') { fontManagement_utf8ToPaxPS(szFieldNameUtf8, cpField, sizeof(cpField)); szFieldName = cpField; }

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
void printform_PrintFieldReverse(const char* szFieldNameUtf8, char *szData) {
	char szText[256] = { 0 };
	char buffer[64];
	int nFieldNameLength, nDataLength, nSpaceLen;

	char cpField[96] = { 0 };
	const char *szFieldName = "";
	if (szFieldNameUtf8 && szFieldNameUtf8[0] != '\0') { fontManagement_utf8ToPaxPS(szFieldNameUtf8, cpField, sizeof(cpField)); szFieldName = cpField; }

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
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintHeader()");
#endif
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };

	const char* szFieldUtf8 = NULL;


	switch ((terminalConfig_getSubLengthBusinessId() > 0)) {
	case true:
	{
		//if (strcmp(terminalConfig.terminal1Id, szTerminalID)
		//	&&
		//	strcmp(terminalConfig.voucherId, szTerminalID)) {
		//	strcpy(buffer, terminalConfig.merchant1Name);
		//	/* already CP1256 */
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
				/* already CP1256 */
				szFieldUtf8 = TR("تلفن پذیرنده", "Merchant Phone");
			}
		}
		else if (*terminalConfig_getMerchantPostalCode(szTerminalID)) {
			strcpy(buffer, terminalConfig_getMerchantPostalCode(szTerminalID));
			/* already CP1256 */
			szFieldUtf8 = TR("کدپستی", "Postal Code");
		}
		//else if (*terminalConfig_getMerchantAdderss(szTerminalID)) {
		//	strcpy(buffer, terminalConfig_getMerchantAdderss(szTerminalID));
		//	/* already CP1256 */
		//	szFieldUtf8 = TR("آدرس", "Address");
		//}
		if (szFieldUtf8 != NULL) {
		printform_PrintField(szFieldUtf8, buffer);
	}
	}
	break;
	case false:
	{
		if (strcmp(terminalConfig_getMainTerminalId(), szTerminalID)
			&&
			strcmp(terminalConfig_getChargeTerminalId(), szTerminalID)) {
			strcpy(buffer, terminalConfig_getMainMerchantName());
			/* already CP1256 */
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
				/* already CP1256 */
				szFieldUtf8 = TR("تلفن پذیرنده", "Merchant Phone");
			}
		}
		else if (*terminalConfig_getMerchantPostalCode(szTerminalID)) {
			strcpy(buffer, terminalConfig_getMerchantPostalCode(szTerminalID));
			/* already CP1256 */
			szFieldUtf8 = TR("کدپستی", "Postal Code");
		}
		else if (*terminalConfig_getMerchantAdderss(szTerminalID)) {
			strcpy(buffer, terminalConfig_getMerchantAdderss(szTerminalID));
			/* already CP1256 */
			szFieldUtf8 = TR("آدرس", "Address");
		}
		if (szFieldUtf8 != NULL) {
		printform_PrintField(szFieldUtf8, buffer);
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
		printform_PrintField(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
	}
	else
		printform_PrintField(TR("شماره پذیرنده", "Terminal"), szTemp);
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
		printform_PrintField(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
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
		printform_PrintField(TR("پذیرنده/شیفت", "Terminal Date Time"), buffer);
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
		printform_PrintField(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
		//-------------------------------------------print dateTime----------------------------------------------------
		reciept_paper_printDateTime(transaction);
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		char buffer[64];
		memset(buffer, NULL, sizeof(buffer));
		sprintf(buffer, "%s/%s-%s", terminalId, time, date );//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		printform_PrintField(TR("پذیرنده/شیفت", "Terminal Date Time"), buffer);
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
		printform_PrintField(TR("ش.پرداخت", "Merchant Shift"), buffer);
	}
	else {
		printform_PrintField(TR("تراکنش", "Merchant"), temporary);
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
		printform_PrintField(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
	}
	else {
		printform_PrintField(TR("شماره پذیرنده", "Terminal"), szTemp);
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
		printform_PrintField(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
		//-------------------------------------------print dateTime----------------------------------------------------------------
		reciept_paper_printDateTime(thisTransaction);
		//-------------------------------------------------------------------------------------------------------------------------
	}
	else {
		char buffer[64];
		memset(buffer, NULL, sizeof(buffer));
		sprintf(buffer, "%s-%s-%s", time, date, terminalId);//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		printform_PrintField(TR("پذیرنده/شیفت", "Terminal Date Time"), buffer);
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


		//strcpy(szTemp2,TR_CP1256("کارت اعتباری ایران کیش", "Card Number"));
		strcpy(szTemp2, card_getIssuerBankNameCp1256(transaction_kahroba_getBin(transaction)));
	}
	else {
		//6395991062245534
		strncat(szTemp, transaction->track2 + 12, 4);
		strcat(szTemp, " ** ");
		strncat(szTemp, transaction->track2, 6);


		strcpy(szTemp2, card_getIssuerBankNameCp1256(transaction->track2));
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

	strcpy(szTemp2, card_getIssuerBankNameCp1256(szTrack2Data));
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

void printform_PrintAmount(const char* szFieldNameUtf8, char* amount, int bRev) {
	char szTemp[24 + 1] = { 0 };
	char szThousandsNumber[40] = { 0 };
	int len, len2, len3;
	char* p = amount;
	while (*p == '0') p++;
	strcpy(szTemp, *p ? p : "0");

	if (0) {}
	else {
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD);
	}
	common_ThousandsGroup(szTemp, szThousandsNumber);

	len = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)szThousandsNumber);
	char cpFieldAmt[96] = { 0 };
	if (szFieldNameUtf8 && szFieldNameUtf8[0] != '\0') { fontManagement_utf8ToPaxPS(szFieldNameUtf8, cpFieldAmt, sizeof(cpFieldAmt)); }
	len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)cpFieldAmt);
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
		printform_PrintFieldReverse(szFieldNameUtf8, szThousandsNumber);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printform_PrintField(szFieldNameUtf8, szThousandsNumber);
		break;
	}
	
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
}
void printform_PrintVolum(const char* szFieldNameUtf8, char* amount, int bRev) {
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
	LOG_DBG(LOG_MOD_PRINTER, "transaction->cIsoMsgType: %hhd, nPrintNumber: %d", transaction->cIsoMsgType, nPrintNumber);
	bool bRes = false;
	if (transaction->cIsoMsgType != isoSalewID) {
		LOG_MARK(LOG_MOD_PRINTER);
		transaction->testStatus = false;
	}

	switch (transaction->cIsoMsgType) {
	case isoBalanceInquiry:
		LOG_MARK(LOG_MOD_PRINTER);
		reciept_paper_printAccountBalance(transaction);
		break;
		//case isoBalanceInquiry:
	case isoOilBalance:
	case isoOilEstelam:
	case isoTermeCardInquiry:
		LOG_MARK(LOG_MOD_PRINTER);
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
			LOG_MARK(LOG_MOD_PRINTER);
			bRes = printform_PrintPurchase_successful(transaction, nPrintNumber);
		}
		else {
			LOG_MARK(LOG_MOD_PRINTER);
			bRes = printform_PrintPurchase(transaction, nPrintNumber);
		}
		break;

	case isoParmissSale:
		LOG_MARK(LOG_MOD_PRINTER);
		bRes = false;
		break;

	case isoNormalCharge:
		LOG_MARK(LOG_MOD_PRINTER);
		bRes = reciept_paper_printNormalCharge(transaction, nPrintNumber);
		break;

	case isoDirectCharge:
		LOG_MARK(LOG_MOD_PRINTER);
		bRes = reciept_paper_printDirectCharge(transaction, nPrintNumber);
		break;

	case isoBillPayment:
	case isoBillPaymentInq:
		LOG_MARK(LOG_MOD_PRINTER);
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
		//				2, //				TR("محل امضای مشتری", "Print Merchant Receipt"), //				TR("آیا رسید فروشگاه", "Print Merchant Receipt"))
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
		LOG_MARK(LOG_MOD_PRINTER);
		bRes = printform_PrintReversal(transaction);
		break;

	default:
		LOG_MARK(LOG_MOD_PRINTER);
		bRes = false;
		break;
	}
	if (pv_IsPrintingRemnent(transaction) && transaction->bSecondaryPrint == false) {
		LOG_MARK(LOG_MOD_PRINTER);
		merchant_SaveSecondaryReceipt(transaction);
	}
	LOG_DBG(LOG_MOD_PRINTER, "bRes: %hhd", bRes);
	return bRes;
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
//					strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
//				}
//				else if (pTranInfo->cIsoMsgType == isoTermeCardFinancial) {
//					strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
//				}
//				else {
//					if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
//						strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
//					}
//					else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//						strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
//					}
//					else {
//						strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
//					}
//				}
//			}
//			strcat(buffer, " - ");
//			strcat(buffer, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("مبلغ(ریال)", "Customer Receipt") : TR("رسید مشتری", "Merchant Receipt")));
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
//						printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);
//
//						strcpy(szData, pTranInfo->saleId + 15);
//						printer_PrintLine(szData, 'l');
//					}
//					else {
//							printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
//					}
//				}
//			}
//			//=====================================================================================================================
//			reciept_paper_printRrnAndTraceNumber(pTranInfo);
//			//=====================================================================================================================
//			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
//				const char* oilType = NULL;
//				char szText[128] = { 0 };
//				char szTemp[20] = { 0 };
//
//				if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
//					oilType = GetNameOilTran(Tran_Gas_Info->oilType);
//					if (Tran_Gas_Info->nGasSaleType == 1) {		//cylinder
//						strcpy(szText, Tran_Gas_Info->nOil);
//						strcat(szText, "\x20");
//						strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
//						strcat(szText, "\x20\x20");
//						sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
//						strcat(szText, szTemp);
//						strcat(szText, "\x20");
//						strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
//					}
//					else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
//						strcpy(szText, Tran_Gas_Info->nOil);
//						strcat(szText, "\x20");
//						strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
//					}
//				}
//				else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
//					oilType = GetNameOilTran(Tran_Oil_Info->oilType);
//					strcpy(szText, Tran_Oil_Info->nOil);
//					strcat(szText, "\x20\x20");
//					strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
//				}
//				strcat(szText, "\x20\x20");
//				strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));
//
//				if (pTranInfo->cIsoMsgType == isoOilSale) {
//					if (strlen(pTranInfo->balance) > 0) {
//						strcat(szText, "\x20");
//						strcat(szText, "-");
//						strcat(szText, TR_CP1256("پایانه/شیفت", "Reports Oil Remaining"));
//						strcat(szText, "\x20");
//						strcat(szText, pTranInfo->balance);
//						strcat(szText, "\x20");
//						strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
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
//					printform_PrintAmount(TR("تنظیم بادریت", "Print Total Amount"), sAmtDis, 0);
//					sprintf(sAmtDis, "%012d", amtDis);
//
//					printform_PrintAmount(TR("تنظیمات تسهیم", "Print Discount Amt"), sAmtDis, 0);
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
//						printform_PrintAmount(TR("تنظیم بادریت", "Print Total Amount"), sAmtDis, 0);
//					}
//					sprintf(sAmtDis, "%012d", _nMerchantAmt);
//
//					printform_PrintAmount(TR("مبلغ کل(ریال)", "Print Share Amount"), sAmtDis, 0);
//				}
//				sprintf(szAmt, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
//				printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), szAmt, 1);
//			}
//			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
//				char amt[12 + 1];
//				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
//				printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), amt, 1);
//			}
//			else {
//				if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//					reciept_paper_printSubsidyAmount(pTranInfo);
//				}
//				else {
//					printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
//				}
//			}
//			//=====================================================================================================================
//			printform_PrintResponseCode(pTranInfo);
//			//=====================================================================================================================
//			if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
//				if (terminalConfig.receiptSignStatus == 1) {
//					int i = 0;
//					strcpy(buffer, TR_CP1256("نوع پروتکل به", "Receipt Sign"));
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
//			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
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
	if (0) {}
	else {
		if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
			strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
			LOG_MARK(LOG_MOD_PRINTER);
		}
		else if (pTranInfo->cIsoMsgType == isoTermeCardFinancial) {
			strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
			LOG_MARK(LOG_MOD_PRINTER);
		}
		else {
			//if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
			//	strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
			//}
			//else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
			//	strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
			//}
			//else {
			//	strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			//}
			if (0) {}
			else if (0) {}
			else if (pTranInfo->cIsoMsgType == isoEmvFinancial) {
				strcpy(buffer, TR_CP1256("ارتباط با مرکز مقدور نمیباشد", "Purchase With Emv"));
			}
			else if (0) {}
			else if (pTranInfo->cIsoMsgType == isoSalewID && pTranInfo->testStatus == true) {
				strcpy(buffer, TR_CP1256("خرید جهاد کالا", "Test Unit Purchase"));
			}
			else {
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			}

		}
	}



	if (pTranInfo->testStatus == false) {
		if(nPrintNumber!=-2){
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintPurchase() 17");
#endif
		strcat(buffer, " - ");
		strcat(buffer, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("مبلغ(ریال)", "Customer Receipt") : TR("رسید مشتری", "Merchant Receipt")));
		}
		else {
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
		}
	}

		char value[32] = { 0 };
		sprintf(value, "-%s", TR_CP1256("صادرکننده", "Transaction Successful"));
		strcat(buffer, value);
		sprintf(result, "*%s*", buffer);

		printer_PrintLine(result, 'c');
}
//This is test function for shortenning recipt in 4 main operations(purchase, balance, billpayment, charge)
bool printform_PrintPurchase_successful(Transaction* pTranInfo, int nPrintNumber) {
	LOG_DBG(LOG_MOD_PRINTER, "pTranInfo->cIsoMsgType: %hhd, nPrintNumber: % d", pTranInfo->cIsoMsgType, nPrintNumber);
		//=============================================================================================================================
	char buffer[64];
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	bool ret = false;
	bool bNoAsk = false;
	//=============================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//=============================================================================================================================
	if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		LOG_MARK(LOG_MOD_PRINTER);
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
		printform_PrintHeader(pTranInfo->terminalId);
		//}
	}
	//=============================================================================================================================
	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		LOG_MARK(LOG_MOD_PRINTER);
		goto skipCust;
	}
	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		bNoAsk = true;
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		LOG_MARK(LOG_MOD_PRINTER);
	}
	
	//=============================================================================================================================
	for (; nPrintNumber < 2; nPrintNumber++) {
		LOG_MARK(LOG_MOD_PRINTER);
		//=========================================================================================================================
		if (pv_IsPrintingHeader(pTranInfo)) {
			LOG_MARK(LOG_MOD_PRINTER);
			if (nPrintNumber == 1) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_PrintHeader(pTranInfo->terminalId);
				LOG_MARK(LOG_MOD_PRINTER);
			}


            reciept_paper_printTerminalIdAndDateTime(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			if (strlen(pTranInfo->posId) != 0) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			//reciept_paper_printTerminalId(pTranInfo);			


			//reciept_paper_printMerchantId(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_printCardNumber(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);

			//=====================================================================================================================
			if (pTranInfo->testStatus) {
				if (pTranInfo->cIsoMsgType == isoSalewID){
					//|| ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
					int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
					if (nDataLength > 377) {
						char szData[64] = { 0 };
						strncpy(szData, pTranInfo->saleId, 15);
						printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);

						strcpy(szData, pTranInfo->saleId + 15);
						printer_PrintLine(szData, 'l');
						LOG_MARK(LOG_MOD_PRINTER);
					}
					else {
						printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
						LOG_MARK(LOG_MOD_PRINTER);
					}
				}
			
			}
			else {
				if (0) {}
				else {
					if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
						int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
						if (nDataLength > 377) {
							char szData[64] = { 0 };
							strncpy(szData, pTranInfo->saleId, 15);
							printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);

							strcpy(szData, pTranInfo->saleId + 15);
							printer_PrintLine(szData, 'l');
							LOG_MARK(LOG_MOD_PRINTER);						
						}
						else {
							printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
							LOG_MARK(LOG_MOD_PRINTER);
						}
					}
				}
			}
			//=====================================================================================================================
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_printRrnAndTraceNumber(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
				LOG_MARK(LOG_MOD_PRINTER);
				const char* oilType = NULL;
				char szText[128] = { 0 };
				char szTemp[20] = { 0 };

				if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
					oilType = GetNameOilTran(Tran_Gas_Info->oilType);
					if (Tran_Gas_Info->nGasSaleType == 1) {		//cylinder
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
						strcat(szText, "\x20\x20");
						sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
						strcat(szText, szTemp);
						strcat(szText, "\x20");
						strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
					}
					else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
					}
				}
				else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
					oilType = GetNameOilTran(Tran_Oil_Info->oilType);
					strcpy(szText, Tran_Oil_Info->nOil);
					strcat(szText, "\x20\x20");
					strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
				}
				strcat(szText, "\x20\x20");
				strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));

				if (pTranInfo->cIsoMsgType == isoOilSale) {
					if (strlen(pTranInfo->balance) > 0) {
						strcat(szText, "\x20");
						strcat(szText, "-");
						strcat(szText, TR_CP1256("پایانه/شیفت", "Reports Oil Remaining"));
						strcat(szText, "\x20");
						strcat(szText, pTranInfo->balance);
						strcat(szText, "\x20");
						strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
					}
				}

				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
				printer_PrintLine(szText, 'c');
				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
			}
			//=====================================================================================================================



		}
		//=========================================================================================================================
		if (pv_IsPrintingRemnent(pTranInfo)) {
			//=====================================================================================================================
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_printTransTypeAndOwnerAndResult(pTranInfo, nPrintNumber);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);
				LOG_MARK(LOG_MOD_PRINTER);
				if (amtDis > 0) {
					char sAmtDis[12 + 1] = { 0 };
					sprintf(sAmtDis, "%012d", _nOriginalAmount);

					printform_PrintAmount(TR("تنظیم بادریت", "Print Total Amount"), sAmtDis, 0);
					sprintf(sAmtDis, "%012d", amtDis);

					printform_PrintAmount(TR("تنظیمات تسهیم", "Print Discount Amt"), sAmtDis, 0);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			if (0) {}
			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[12 + 1];
				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), amt, 1);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				if (0) {}
				else if (0) {}
				else if (0) {}
				else {
					printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			//=====================================================================================================================
			if (transaction_isKahroba(pTranInfo) && pTranInfo->cIsoMsgType == isoEmvFinancial) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_PrintField(TR("کریپتوگرام", "Kahroba Application Label"), pTranInfo->kahroba.applicationLable);
				printform_PrintField(TR("کد کارتخوان", "Kahroba Application"), pTranInfo->kahroba.applicationId);
				printform_PrintField(TR("شناسه برنامه", "Kahroba Cryptogram"), pTranInfo->kahroba.applicationCryptogram);
				reciept_paper_printPinRequirement(pTranInfo);
				LOG_MARK(LOG_MOD_PRINTER);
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
				LOG_MARK(LOG_MOD_PRINTER);
				if (terminalConfig.receiptSignStatus == 1) {
					LOG_MARK(LOG_MOD_PRINTER);
					int i = 0;
					strcpy(buffer, TR_CP1256("نوع پروتکل به", "Receipt Sign"));
					printer_PrintLine(buffer, 'C');
					if (terminalConfig.ReceiptSignLines == 4) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 8) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 12) {
						LOG_MARK(LOG_MOD_PRINTER);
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
			LOG_MARK(LOG_MOD_PRINTER);
			printform_PrintResponseCode(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			return true;
			//return printform_printForce(false,false);
		}
		//=========================================================================================================================
		printform_printForce(false, false);
		//=========================================================================================================================
		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			LOG_MARK(LOG_MOD_PRINTER);
			return true;
		}
		else {
		skipCust:
			LOG_MARK(LOG_MOD_PRINTER);
			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk) {
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
			if (terminalConfig_getMerchantRecieptStatus()) {
				timer_setTimeOut(&menuTimer, 5 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
				pTranInfo->nPrintType = PRINT_TYPE_FULL;
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				ret = false;
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				//sendtrans:
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
		}
		//=========================================================================================================================
	}
	LOG_MARK(LOG_MOD_PRINTER);
	return ret;
}
bool printform_PrintPurchase(Transaction* pTranInfo, int nPrintNumber) {
		LOG_DBG(LOG_MOD_PRINTER, "pTranInfo->cIsoMsgType: %hhd, nPrintNumber: %d", pTranInfo->cIsoMsgType, nPrintNumber);
			//=============================================================================================================================
	char buffer[64];
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	bool ret = false;
	bool bNoAsk = false;
	//=============================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//=============================================================================================================================
	if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		LOG_MARK(LOG_MOD_PRINTER);
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
			printform_PrintHeader(pTranInfo->terminalId);
		//}
	}
	//=============================================================================================================================
	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		LOG_MARK(LOG_MOD_PRINTER);
		goto skipCust;
	}
	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		bNoAsk = true;
		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		LOG_MARK(LOG_MOD_PRINTER);
	}

	//=============================================================================================================================
	for (; nPrintNumber < 2; nPrintNumber++) {
		LOG_MARK(LOG_MOD_PRINTER);
		//=========================================================================================================================
		if (pv_IsPrintingHeader(pTranInfo)) {
			LOG_MARK(LOG_MOD_PRINTER);
			if (nPrintNumber == 1) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_PrintHeader(pTranInfo->terminalId);
			}
			if (0) {}
			else {
				if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
					strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
					LOG_MARK(LOG_MOD_PRINTER);
				}
				else if (pTranInfo->cIsoMsgType == isoTermeCardFinancial) {
					strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
					LOG_MARK(LOG_MOD_PRINTER);
				}
				else {
					//if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
					//	strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
					//}
					//else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
					//	strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
					//}
					//else {
					//	strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
					//}
					if (0) {}
					else if (0) {}
					else if (pTranInfo->cIsoMsgType == isoEmvFinancial) {
						strcpy(buffer, TR_CP1256("ارتباط با مرکز مقدور نمیباشد", "Purchase With Emv"));
					}
					else if (0) {}
					else if (pTranInfo->cIsoMsgType == isoSalewID && pTranInfo->testStatus == true) {
						strcpy(buffer, TR_CP1256("خرید جهاد کالا", "Test Unit Purchase"));
					}
					else {
						strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
					}

				}
			}
			if (pTranInfo->testStatus == false) {
				LOG_MARK(LOG_MOD_PRINTER);
				strcat(buffer, " - ");
				strcat(buffer, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("مبلغ(ریال)", "Customer Receipt") : TR("رسید مشتری", "Merchant Receipt")));
			}
			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_PrintLineRev(buffer);
				LOG_MARK(LOG_MOD_PRINTER);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_PrintLine(buffer, 'c');
				LOG_MARK(LOG_MOD_PRINTER);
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
				printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
			}


			//reciept_paper_printMerchantId(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_printCardNumber(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (pTranInfo->testStatus) {
				if (pTranInfo->cIsoMsgType == isoSalewID) {
					//|| ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
					int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
					if (nDataLength > 377) {
						char szData[64] = { 0 };
						strncpy(szData, pTranInfo->saleId, 15);
						printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);

						strcpy(szData, pTranInfo->saleId + 15);
						printer_PrintLine(szData, 'l');
						LOG_MARK(LOG_MOD_PRINTER);
					}
					else {
						printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
						LOG_MARK(LOG_MOD_PRINTER);
					}
				}

			}
			else {
				if (0) {}
				else {
					if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
						int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
						if (nDataLength > 377) {
							char szData[64] = { 0 };
							strncpy(szData, pTranInfo->saleId, 15);
							printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);

							strcpy(szData, pTranInfo->saleId + 15);
							printer_PrintLine(szData, 'l');
							LOG_MARK(LOG_MOD_PRINTER);
						}
						else {
							printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
							LOG_MARK(LOG_MOD_PRINTER);
						}
					}
				}
			}
			//=====================================================================================================================
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_printRrnAndTraceNumber(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
				LOG_MARK(LOG_MOD_PRINTER);
				const char* oilType = NULL;
				char szText[128] = { 0 };
				char szTemp[20] = { 0 };

				if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
					oilType = GetNameOilTran(Tran_Gas_Info->oilType);
					if (Tran_Gas_Info->nGasSaleType == 1) {		//cylinder
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
						strcat(szText, "\x20\x20");
						sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
						strcat(szText, szTemp);
						strcat(szText, "\x20");
						strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
					}
					else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
						strcpy(szText, Tran_Gas_Info->nOil);
						strcat(szText, "\x20");
						strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
					}
				}
				else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
					oilType = GetNameOilTran(Tran_Oil_Info->oilType);
					strcpy(szText, Tran_Oil_Info->nOil);
					strcat(szText, "\x20\x20");
					strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
				}
				strcat(szText, "\x20\x20");
				strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));

				if (pTranInfo->cIsoMsgType == isoOilSale) {
					if (strlen(pTranInfo->balance) > 0) {
						strcat(szText, "\x20");
						strcat(szText, "-");
						strcat(szText, TR_CP1256("پایانه/شیفت", "Reports Oil Remaining"));
						strcat(szText, "\x20");
						strcat(szText, pTranInfo->balance);
						strcat(szText, "\x20");
						strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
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
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);
				LOG_MARK(LOG_MOD_PRINTER);
				if (amtDis > 0) {
					char sAmtDis[12 + 1] = { 0 };
					sprintf(sAmtDis, "%012d", _nOriginalAmount);

					printform_PrintAmount(TR("تنظیم بادریت", "Print Total Amount"), sAmtDis, 0);
					sprintf(sAmtDis, "%012d", amtDis);

					printform_PrintAmount(TR("تنظیمات تسهیم", "Print Discount Amt"), sAmtDis, 0);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			//=====================================================================================================================
			if (0) {}
			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[12 + 1];
				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), amt, 1);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				if (0) {}
				else if (0) {}
				else if (0) {}
				else {
					printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			//=====================================================================================================================
			if (transaction_isKahroba(pTranInfo) && pTranInfo->cIsoMsgType == isoEmvFinancial) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_PrintField(TR("کریپتوگرام", "Kahroba Application Label"), pTranInfo->kahroba.applicationLable);
				printform_PrintField(TR("کد کارتخوان", "Kahroba Application"), pTranInfo->kahroba.applicationId);
				printform_PrintField(TR("شناسه برنامه", "Kahroba Cryptogram"), pTranInfo->kahroba.applicationCryptogram);
				reciept_paper_printPinRequirement(pTranInfo);
				LOG_MARK(LOG_MOD_PRINTER);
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
				LOG_MARK(LOG_MOD_PRINTER);
				if (terminalConfig.receiptSignStatus == 1) {
					LOG_MARK(LOG_MOD_PRINTER);
					int i = 0;
					strcpy(buffer, TR_CP1256("نوع پروتکل به", "Receipt Sign"));
					printer_PrintLine(buffer, 'C');
					if (terminalConfig.ReceiptSignLines == 4) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 8) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
						printer_feedPaper();
					}
					else if (terminalConfig.ReceiptSignLines == 12) {
						LOG_MARK(LOG_MOD_PRINTER);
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
			LOG_MARK(LOG_MOD_PRINTER);
			printform_PrintResponseCode(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			return true;
			//return printform_printForce(false,false);
		}
		//=========================================================================================================================
		printform_printForce(false, false);
		//=========================================================================================================================
		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			LOG_MARK(LOG_MOD_PRINTER);
			return true;
		}
		else {
		skipCust:
			LOG_MARK(LOG_MOD_PRINTER);
			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk) {
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
			if (terminalConfig_getMerchantRecieptStatus()) {
				timer_setTimeOut(&menuTimer, 5 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
				pTranInfo->nPrintType = PRINT_TYPE_FULL;
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				ret = false;
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				//sendtrans:
				timer_setTimeOut(&menuTimer, 15 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
		}
		//=========================================================================================================================
	}
	LOG_MARK(LOG_MOD_PRINTER);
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
		strcpy(snBuff, TR_CP1256("نوبت شما", "Your Turn"));
		/* already CP1256 */
		sprintf(buffer, "%s:  %d", snBuff, terminalConfig.businessSetting.turningRatingsSetting.currentTurn);
		//==================================================================================================

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 5);
		//strcpy(snBuff, TR_CP1256("نوبت شما", "Your Turn"));
		///* already CP1256 */
		//sprintf(buffer, "%s:  %d", TR_CP1256("نوبت شما", "Your Turn"), algorithmTypeForBakery.currentTurn);

		//==================================================================================================
		printer_PrintLineRev(buffer);
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	}
	break;

	case false:
		break;
	}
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

void reciept_billPaymentType(char* billID, char* outputBillType) {

	char szBillId[128];
	char serviceCode;

	strcpy(szBillId, billID);

	serviceCode = szBillId[strlen(szBillId) - 2];

	switch (serviceCode)
	{
	case WATER_BILLS_ID: // water
		strcpy(outputBillType, TR_CP1256("بدون سیگنال", "Water Bills"));
		break;
	case ELECT_BILLS_ID:// electricity
		strcpy(outputBillType, TR_CP1256("قبض آب", "Electricity Bills"));

		break;
	case GAS_BILLS_ID:// gas
		strcpy(outputBillType, TR_CP1256("قبض جریمه", "Gas Bills"));

		break;
	case PHONE_BILLS_ID://phone	
		strcpy(outputBillType, TR_CP1256("قبض برق", "Phone Bills"));

		break;
	case MOBILE_BILLS_ID:// mobile
		strcpy(outputBillType, TR_CP1256("قبض تلفن", "Mobile Bills"));

		break;
	case SHAHR_BILLS_ID://SHAHRDARI	
		strcpy(outputBillType, TR_CP1256("قبض موبایل ", "Municipality Bills"));
		break;
		//case '8':
		//case '9':
	default:
		break;
	}
}
bool printform_PrintBillpayment(Transaction* transaction, char bStore) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 1"); 
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 2, bStore: %d", (int)(bStore));
#endif
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);
	
	char billType[32] = { 0 };
	char buffer[64] = { 0 };
	printform_PrintHeader(transaction->terminalId);
	if (pv_IsPrintingHeader(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 4");
#endif
		reciept_billPaymentType(transaction->billId, billType);
		strcpy(buffer, billType);
		strcat(buffer, " - ");
		switch (bStore) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 5");
#endif
			strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
			break;
		case RECIEPT_PAPER_FOR_AGAIN:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 6");
#endif
			strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 7");
#endif
			strcat(buffer, TR_CP1256("رسید مشتری", "Merchant Receipt"));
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
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->posId);
		}
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTerminalIdAndDateTime(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

		//reciept_paper_printMerchantId(transaction);
		printform_PrintField(TR("شماره خطا", "Print Billid"), transaction->billId);
		printform_PrintField(TR("شماره تلفن پشتیبانی", "Print Billamount"), transaction->payId);
		reciept_paper_printCardNumber(transaction);
		reciept_paper_printRrnAndTraceNumber(transaction);
		reciept_paper_printDateTime(transaction);

	}
	if (pv_IsPrintingRemnent(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 8");
#endif
		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 1);

		
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTitleAndResponseCode(transaction, bStore);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_PrintResponseCode(transaction);
		printform_printBrandFooter();
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		return printform_printForce(pv_IsPrintingRemnent(transaction), false);
	}
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 9");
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
	strcpy(szTemp, card_getIssuerBankNameCp1256(szBin));
	sprintf(szTemp2, "%s:", TR_CP1256("لطفا منتظر بمانید", "Card Issuer"));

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


		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 1);


		switch (nPrintNumber) {
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			break;
		default:
			printform_PrintField(TR("مبلغ شارژ (ریال)", "Print Charge Code"), transaction->chargeCode);
			break;
		}

		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
        printform_PrintField(TR("رمز شارژ", "Print Charge Serial"), transaction->serialCode);
		
		switch (transaction->OperatorType) {
		case OPERATOR_MTN:
			printer_PrintLine(TR_CP1256("نحوه شارژ:   #رمز#*041*", "Print Charge Code Irancell"), 'C');
			break;
		case OPERATOR_MCI:
			printer_PrintLine(TR_CP1256("رایتل", "Print Charge Code Hamrah Avval"), 'C');
			break;
		case OPERATOR_RTL:
			printer_PrintLine(TR_CP1256("نحوه شارژ:   #رمز*141*", "Print Charge Code Rightel"), 'C');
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
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printDirectCharge() 1");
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
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->posId);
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
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printDirectCharge() 2");
#endif
	}
	if (pv_IsPrintingRemnent(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printDirectCharge() 3");
#endif
		memset(mobileNumber, 0, sizeof(mobileNumber));
		memcpy(mobileNumber, transaction->saleId, 11);
		printform_PrintField(TR("خرید شارژ مستقیم", "Charge Mobile No"), mobileNumber);

		memset(buffer, 0, sizeof(buffer));
		strcpy(buffer, TR_CP1256("شماره موبایل", "Direct Charge Type"));
		switch (transaction->OperatorType) {
		case OPERATOR_MTN:
			strcat(buffer, TR_CP1256("معمولی", "Charge Direct Wonderful"));
			break;
		case OPERATOR_MCI:
			strcat(buffer, TR_CP1256("نوع شارژمستقیم", "Charge Direct Normal"));
			break;
		case OPERATOR_RTL:
			strcat(buffer, TR_CP1256("شماره نادرست می باشد.", "Charge Direct Sensational"));
			break;
		}
		printer_PrintLine(buffer, 'C');

		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 1);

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
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printDirectCharge() 4");
#endif
	return printform_printForce(false, false);
}
//This is test  function for get balance
bool reciept_paper_printAccountBalance(Transaction* pTranInfo) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 1");
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 2, transaction->cIsoMsgType: %d", (int)(pTranInfo->cIsoMsgType));
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 3, transaction->actionCode: %d", (int)(pTranInfo->actionCode));
#endif



	//----------------------------------------------------------------------------------------------------------------
	if (pv_IsPrintingHeader(pTranInfo)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 3");
#endif
		printform_PrintHeader(pTranInfo->terminalId);


		//switch (pTranInfo->cIsoMsgType)	{
		//case isoOilBalance:
		//	strcpy(buffer, TR_CP1256("خرید سوخت", "Customer Oil Balance"));
		//	break;
		//case isoOilEstelam:
		//	strcpy(buffer, TR_CP1256("استعلام خرید", "Customer Oil Estelam"));
		//	break;
		//case isoTermeCardInquiry:
		//	strcpy(buffer, TR_CP1256("خرید(ترمه)", "Balance Terme"));
		//	break;
		//default:
		//	strcpy(buffer, TR_CP1256("شماره پایانه", "Customer Balance"));
		//	break;
		//}
		//
		//strcat(buffer, " - ");
		//strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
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
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 4");
#endif
			reciept_paper_printTerminalId(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
			}
		}
		else {
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 5");
#endif
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_printTerminalIdAndDateTime(pTranInfo);
			if (strlen(pTranInfo->posId) != 0) {
				printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
			}
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		}
		//reciept_paper_printTerminalId(pTranInfo);
		

		//reciept_paper_printMerchantId(pTranInfo);

		reciept_paper_printCardNumber(pTranInfo);

		reciept_paper_printRrnAndTraceNumber(pTranInfo);

		if (pTranInfo->cIsoMsgType != isoBalanceInquiry) {
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 6");
#endif
			reciept_paper_printDateTime(pTranInfo);
		}
		else {
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 7");
#endif
		}
		
		//reciept_paper_printDateTime(pTranInfo);
		////printform_PrintResponseCode(pTranInfo);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (pv_IsPrintingRemnent(pTranInfo)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 8");
#endif
		switch (pTranInfo->cIsoMsgType) {
		case isoBalanceInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 9");
#endif
			printform_PrintAmount(TR("با تشکر", "Print Balance"), pTranInfo->balance, 2);
			break;
		case isoTermeCardInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 10");
#endif
			printform_PrintAmount(TR("با تشکر", "Print Balance"), pTranInfo->balance, 2);
			break;
		case isoOilBalance:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 11");
#endif
			printform_PrintVolum(TR("موجودی (کیلوگرم):", "Print Balance Volum"), pTranInfo->balance, 2);
			break;
		case isoOilEstelam:
		{
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 12");
#endif
			const char* oilType = NULL;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (Tran_Gas_Info->nGasSaleType != 0) {//Gas 
				oilType = GetNameOilTran(Tran_Gas_Info->oilType);
				if (Tran_Gas_Info->nGasSaleType == 1) {//cylinder
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(szText, "\x20\x20");
					sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					strcat(szText, szTemp);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
				else if (Tran_Gas_Info->nGasSaleType == 2) {//Bulk
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else {//Oil			
				oilType = GetNameOilTran(Tran_Oil_Info->oilType);
				strcpy(szText, Tran_Oil_Info->nOil);
				strcat(szText, "\x20");
				strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));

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
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 13");
#endif
			

			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);


			break;
		default:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 14");
#endif
			printform_PrintResponseCode(pTranInfo);
			break;
		}
		//printform_PrintResponseCode(pTranInfo);
		 
		//=========================================================================================================================
		switch (pTranInfo->cIsoMsgType) {
		case isoBalanceInquiry:
		case isoTermeCardInquiry:
			printer_PrintLine(TR_CP1256("خرید شارژ", "Print Balance Wage"), 'C');
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 15");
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
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 16");
#endif
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

			break;
		default:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 17");
#endif
			printform_PrintResponseCode(pTranInfo);
			break;
		}


		//return true;
	}

	return printform_printForce(false, false);
}
//This is mainfunction for shortenning reciept paper


bool printform_PrintBalance(Transaction* pTranInfo) {
	LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 1, pTranInfo->cIsoMsgType: %hhd", pTranInfo->cIsoMsgType);

	printform_PrintHeader(pTranInfo->terminalId);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	char buffer[64];
	char tmp[32];
	//----------------------------------------------------------------------------------------------------------------
	if (pv_IsPrintingHeader(pTranInfo)) {
		LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 2");
		switch (pTranInfo->cIsoMsgType) {
		case isoOilBalance:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 3");
			break;
		case isoOilEstelam:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 4");
			strcpy(buffer, TR_CP1256("استعلام خرید", "Customer Oil Estelam"));
			break;
		case isoTermeCardInquiry:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 5");
			strcpy(buffer, TR_CP1256("خرید(ترمه)", "Balance Terme"));
			break;
		default:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 6");
			strcpy(buffer, TR_CP1256("شماره پایانه", "Customer Balance"));
			break;
		}

		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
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
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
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
			printform_PrintAmount(TR("با تشکر", "Print Balance"), pTranInfo->balance, 2);
			break;
		case isoOilBalance:
			printform_PrintVolum(TR("موجودی (کیلوگرم):", "Print Balance Volum"), pTranInfo->balance, 2);
			break;
		case isoOilEstelam:
		{
			const char* oilType = NULL;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (Tran_Gas_Info->nGasSaleType != 0) {//Gas 
				oilType = GetNameOilTran(Tran_Gas_Info->oilType);
				if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_SILADR) {//cylinder
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(szText, "\x20\x20");
					sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					strcat(szText, szTemp);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
				else if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_BULK) {//Bulk
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else {//Oil			
				oilType = GetNameOilTran(Tran_Oil_Info->oilType);
				strcpy(szText, Tran_Oil_Info->nOil);
				strcat(szText, "\x20");
				strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));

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
			printer_PrintLine(TR_CP1256("خرید شارژ", "Print Balance Wage"), 'C');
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
		strcpy(buffer, TR_CP1256("نوع گزارش", "Customer Mobile Direct Charge"));
	}
	else {
		strcpy(buffer, TR_CP1256("نحوه شارژ:   #رمز*141*", "Print Charge Purchase"));
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (bSec) {
	case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
	case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
		break;
	case RECIEPT_PAPER_FOR_AGAIN:
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
		break;
	case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
	case RECIEPT_PAPER_IS_FOR_MERCHANT:
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("رسید مشتری", "Merchant Receipt"));
		break;
	}
	//if (bSec) {
	//	strcat(buffer, " - ");
	//	strcat(buffer, fontManagement_utf8ToPaxPSRing((bSec == 1) ? TR("وجود ندارد", "Print Secondary Receipt") : TR("مبلغ(ریال)", "Customer Receipt")));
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
		nMessageID = TR("همراه اول", "Print Charge Irancell");
		break;
	case OPERATOR_MCI:
		nMessageID = TR("نوع شارژ", "Print Charge Hamrah Avval");
		break;
	default:
		nMessageID = TR("ایرانسل", "Print Charge Rightel");
		break;
	}

	while (*p == '0') p++;
	strcpy(buffAmt, *p ? p : "0");

	common_ThousandsGroup(buffAmt, buffAmt2);
	sprintf(buffer, "%s %s", buffAmt2, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));
	{
		int nFieldNameLength;
		int nDataLength;
		int nSpaceLen;
		char *szFieldName = fontManagement_utf8ToPaxPSRing(szMessageUtf8);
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
	printform_PrintField(TR("چاپ ریز گردش ها", "Factor Number"), szTemp);
}
bool printform_PrintPeymentReversal( Transaction* lpTran) {
	if (pv_IsPrintingRemnent(lpTran)) {
		memset(m_PrintText, NULL, sizeof(m_PrintText));

		printform_PrintHeader(lpTran->terminalId);

		printform_PrintLineResource(TR("برگشت خرید اعتباری", "Print Custormer Peyment Refound"), 'C');

		printform_PrintLineResource(TR("مبلغ(ریال)", "Customer Receipt"), 'C');

		//printform_PrintSolidLine();

		reciept_paper_printDateTime(lpTran);

		//printform_PrintSolidLine();

		reciept_paper_printCardNumber(lpTran);

		//reciept_paper_printMerchantId(lpTran);

		reciept_paper_printTerminalId(lpTran);

		if (strlen(lpTran->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), lpTran->posId);
		}

		printform_PrintFactorNumber(lpTran->traceNumber);

		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), lpTran->amount, 0);

		printform_PrintLineResource(TR("شناسه قبض", "Print Reversal Success"), 'C');

		//printform_PrintSolidLine();

		printform_PrintLineResource(TR("دریافت موجودی", "Print Thank You"), 'C');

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

		printform_PrintLineResource(TR("به پایان رسیده", "Print Custormer Credit Refound"), 'C');

		printform_PrintLineResource(TR("مبلغ(ریال)", "Customer Receipt"), 'C');

		//printform_PrintSolidLine();

		reciept_paper_printDateTime(lpTran);

		//printform_PrintSolidLine();

		reciept_paper_printCardNumber(lpTran);

		//reciept_paper_printMerchantId(lpTran);

		reciept_paper_printTerminalId(lpTran);

		if (strlen(lpTran->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), lpTran->posId);
		}

		printform_PrintFactorNumber(lpTran->traceNumber);

		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), lpTran->amount, 0);

		printform_PrintLineResource(TR("شناسه قبض", "Print Reversal Success"), 'C');

		//printform_PrintSolidLine();

		printform_PrintLineResource(TR("دریافت موجودی", "Print Thank You"), 'C');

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

		printform_PrintLineResource(TR("تراکنش اصلاحیه", "Merchant Reversal Success"), 'C');

		printform_PrintLineResource(TR("مبلغ(ریال)", "Customer Receipt"), 'C');

		////printform_PrintSolidLine();

		reciept_paper_printDateTime(lpTran);

		////printform_PrintSolidLine();

		reciept_paper_printCardNumber(lpTran);

		reciept_paper_printTerminalId(lpTran);

		if (strlen(lpTran->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), lpTran->posId);
		}


		//reciept_paper_printMerchantId(lpTran);
		printform_PrintFactorNumber(lpTran->traceNumber);

		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), lpTran->amount, 1);

		printform_PrintLineResource(TR("شناسه قبض", "Print Reversal Success"), 'C');

		//printform_PrintSolidLine();

		printform_PrintLineResource(TR("دریافت موجودی", "Print Thank You"), 'C');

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
	pal_system_read_sn((unsigned char*)snBuff);
	sprintf(buffer, "SN: %s, VER: %s", snBuff, VERSION_GENERAL);
	printer_PrintLine(buffer, 'c');



	//=============================================================================================================================
	if (terminalConfig.businessSetting.turningRatingsSetting.status == true
		&&
		terminalConfig.businessSetting.turningRatingsSetting.printingTurnStatus == true) {
		printer_PrintLine("\n\n", 'c');
	}
	//=============================================================================================================================
	if (0) {}
	//=============================================================================================================================
}
bool printform_PrintTransactionFailed(Transaction* transaction) {
	LOG_MARK(LOG_MOD_RECEIPT);
	switch (transaction->cIsoMsgType) {
	case isoDirectCharge:
	{
		if (transaction->actionCode == 91) {
			LOG_MARK(LOG_MOD_RECEIPT);
			printform_Print72Hours(transaction);
		}
	}
		break;
	default:
	{
		LOG_MARK(LOG_MOD_RECEIPT);
		if (transaction_shouldItBeReversed(transaction)) {
			LOG_MARK(LOG_MOD_RECEIPT);
			printform_Print72Hours(transaction);
		}
	}
	break;
	}

	LOG_MARK(LOG_MOD_RECEIPT);
	switch (transaction->cIsoMsgType) {
}
	LOG_MARK(LOG_MOD_RECEIPT);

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
	LOG_MARK(LOG_MOD_RECEIPT);
    printform_printBrandFooter();
	LOG_MARK(LOG_MOD_RECEIPT);
	return printform_printForce(false, false);
}
int reciept_titleAndResponseCode_getStringOfUnsuccessfullTransaction(char* outputString, int outputStringTotalLength, Transaction* inputTransaction, int nPrintNumber) {
	switch (inputTransaction->cIsoMsgType) {
	case isoSale:
		string_copy(outputString, outputStringTotalLength, "***");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("مشتری", "Customer Purchase"));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		string_concatenate(outputString, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		string_concatenate(outputString, outputStringTotalLength, "***");
		break;


	case isoBalanceInquiry:
		string_copy(outputString, outputStringTotalLength, "***");
		string_concatenate(outputString,outputStringTotalLength, TR_CP1256("شماره پایانه", "Customer Balance"));
		string_concatenate(outputString,outputStringTotalLength, "-");
		string_concatenate(outputString,outputStringTotalLength, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		string_concatenate(outputString,outputStringTotalLength, "***");
		break;

	case isoBillPayment:
	case isoBillPaymentInq:
		if (inputTransaction->cIsoMsgType == isoBillPaymentInq && inputTransaction->actionCode == 48) {
			//string_copy(value, ARRAY_LENGTH(value), "*");
			//string_concatenate(value, ARRAY_LENGTH(value), TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
			//string_concatenate(value, ARRAY_LENGTH(value), "\x28");
			//string_concatenate(value, ARRAY_LENGTH(value), fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
			//string_concatenate(value, ARRAY_LENGTH(value), "\x29");
			//string_concatenate(value, ARRAY_LENGTH(value), TR_CP1256("صادرکننده", "Transaction Successful"));
			//string_concatenate(value, ARRAY_LENGTH(value), "*");
		}
		else {
			string_copy(outputString, outputStringTotalLength, "*");
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
			string_concatenate(outputString, outputStringTotalLength, "\x28");
			string_concatenate(outputString, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
			string_concatenate(outputString, outputStringTotalLength, "\x29");
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
			string_concatenate(outputString, outputStringTotalLength, "*");
		}
		break;

	case isoNormalCharge:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("نحوه شارژ:   #رمز*141*", "Print Charge Purchase"));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		switch (nPrintNumber) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("منو", "Customer"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("را بردارید", "Terminal"));
			break;
		}
		//string_concatenate(value, ARRAY_LENGTH(value), fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		string_concatenate(outputString, outputStringTotalLength, "**");
		break;

	case isoDirectCharge:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("نوع گزارش", "Customer Mobile Direct Charge"));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		switch (nPrintNumber) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("منو", "Customer"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("را بردارید", "Terminal"));
			break;
		}
		//string_concatenate(outputString, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		string_concatenate(outputString, outputStringTotalLength, "**");

		break;
	}
	return 0;
}
int reciept_titleAndResponseCode_getStringOfSuccessfullTransaction(char* outputString, int outputStringTotalLength, Transaction* inputTransaction, int nPrintNumber) {
	switch (inputTransaction->cIsoMsgType) {
	case isoSale:
		string_copy(outputString, outputStringTotalLength, "***");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("مشتری", "Customer Purchase"));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		string_concatenate(outputString, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(outputString, outputStringTotalLength, "***");
		break;
	case isoBalanceInquiry:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("شماره پایانه", "Customer Balance"));
		string_concatenate(outputString, outputStringTotalLength, "-");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(outputString, outputStringTotalLength, "**");
		break;
	case isoBillPayment:
	case isoBillPaymentInq:
		string_copy(outputString, outputStringTotalLength, "*");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		string_concatenate(outputString, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(outputString, outputStringTotalLength, "*");
		break;
	case isoNormalCharge:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("نحوه شارژ:   #رمز*141*", "Print Charge Purchase"));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		switch (nPrintNumber) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("منو", "Customer"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("را بردارید", "Terminal"));
			break;
		}
		//string_concatenate(value, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(outputString, outputStringTotalLength, "**");
		break;
	case isoDirectCharge:
		string_copy(outputString, outputStringTotalLength, "**");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("نوع گزارش", "Customer Mobile Direct Charge"));
		string_concatenate(outputString, outputStringTotalLength, "\x28");
		switch (nPrintNumber) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("منو", "Customer"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
			string_concatenate(outputString, outputStringTotalLength, TR_CP1256("را بردارید", "Terminal"));
			break;
		}
		//string_concatenate(outputString, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(outputString, outputStringTotalLength, "\x29");
		string_concatenate(outputString, outputStringTotalLength, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(outputString, outputStringTotalLength, "**");


		break;
	}
	return 0;
}
void reciept_paper_printTitleAndResponseCode(Transaction* transaction, int nPrintNumber) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode() 1: nPrintNumber: %d", (int)(nPrintNumber));
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode() 2: transaction->cIsoMsgType: %d", (int)(transaction->cIsoMsgType));
#endif

	char unSucceful[128] = { 0 };
	char value[64] = { 0 };

	//Changed CommunicationError & ActionCode check orders
	if (transaction->communicationError) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 3");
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
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 4");
#endif
			if (transaction->communicationError) {
#ifdef DEBUG_LEVEL_ON_PRINTER
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 5");
#endif
				if (transaction->communicationError == COMM_ERR_RECEIVETIMEOUT || transaction->communicationError == COMM_ERR_RECEIVEERROR) {
#ifdef DEBUG_LEVEL_ON_PRINTER
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 6");
#endif
					char buffer[256] = { 0 };
					//sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
					//printer_PrintLine(buffer, 'c');
					
					if (transaction->cIsoMsgType == isoDirectCharge || transaction->cIsoMsgType == isoBillPayment) {
#ifdef DEBUG_LEVEL_ON_PRINTER
						LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 7");
#endif
						;
					}
					else {
#ifdef DEBUG_LEVEL_ON_PRINTER
						LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 8");
#endif
						memset(buffer, 0, sizeof(buffer));
						strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
						/* already CP1256 */
						printer_PrintLine(buffer, 'c');
					}
				}
				else {
#ifdef DEBUG_LEVEL_ON_PRINTER
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 9");
#endif
					//sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
					//printer_PrintLine(buffer, 'c');
				}
			}
			else {
#ifdef DEBUG_LEVEL_ON_PRINTER
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 10");
#endif
				printform_PrintResponseCode(transaction);
			}
		}
		break;
		//=========================================================================================================================
		default:
		{
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 11");
#endif
			{
				int nMessage[3];
				char messageText[128] = { 0 };
				int i;
				for (i = 0; i < 3; i++) {
					nMessage[i] = -1;
				}
#ifdef DEBUG_LEVEL_ON_PRINTER
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 12");
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 3 10, transaction->communicationError %d", (int)(transaction->communicationError));
#endif
				//-----------------------------------------------------------------------------------------------------------------
				if ((transaction->cIsoMsgType == isoSale) && (transaction->communicationError == COMM_ERR_RECEIVETIMEOUT || transaction->communicationError == COMM_ERR_RECEIVEERROR)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 13");
#endif
				}
				else {
#ifdef DEBUG_LEVEL_ON_PRINTER
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 14");
#endif
					com_GetErrorMessage(transaction->communicationError, &szNetMsg[0], &szNetMsg[1], &szNetMsg[2]);

				}
				//-----------------------------------------------------------------------------------------------------------------
				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
				for (i = 0; i < 3; i++) {
					if (nMessage[i] != -1) {
						//sprintf(messageText, "***%s***", fontManagement_utf8ToPaxPSRing(nMessage[i]));
						sprintf(messageText, "***%s***", fontManagement_utf8ToPaxPSRing(nMessage[i]));

						sprintf(unSucceful, "*%s*", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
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
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 15");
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

		}
		//=========================================================================================================================

		/*if(bAddData){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			//strTrimSpace(buffer);
			Hexstring_to_Hex(buffer , buffer_hex);
			strTrimSpace(buffer_hex);//
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}
		if(bAddData_2){
		if (0) {}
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
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 16");
#endif
		//=========================================================================================================================
		reciept_titleAndResponseCode_getStringOfUnsuccessfullTransaction(value, ARRAY_LENGTH(value), transaction, nPrintNumber);
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printer_PrintLine(value, 'c');
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//=========================================================================================================================
		
		const char* szErrorMsg = NULL;

		sprintf(unSucceful, "*%s*", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		printer_PrintLine(unSucceful, 'c');
		printer_PrintLine(value, 'c');


		{
			if (transaction->cIsoMsgType == isoBillPaymentInq && transaction->actionCode == 48) {
#ifdef DEBUG_LEVEL_ON_PRINTER
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 18");
#endif
				string_copy(value, ARRAY_LENGTH(value), "*");
				string_concatenate(value, ARRAY_LENGTH(value), TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
				string_concatenate(value, ARRAY_LENGTH(value), "\x28");
				string_concatenate(value, ARRAY_LENGTH(value), fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
				string_concatenate(value, ARRAY_LENGTH(value), "\x29");
				string_concatenate(value, ARRAY_LENGTH(value), TR_CP1256("صادرکننده", "Transaction Successful"));
				string_concatenate(value, ARRAY_LENGTH(value), "*");
				printer_PrintLine(value, 'c');
			}
		}
	}
}
void printform_PrintResponseCode(Transaction* transaction) {

	char buffer[256];
	char buffer_hex[128] = { 0 };
	char unSuccesful[128] = { 0 };

	//Changed CommunicationError & ActionCode check orders
	if (transaction->communicationError) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 1");
#endif

		int nMessage[3];
		char messageText[128] = { 0 };
		int i;
		for (i = 0; i < 3; i++) {
			nMessage[i] = -1;
		}
		//=========================================================================================================================
		com_GetErrorMessage(transaction->communicationError, &szNetMsg[0], &szNetMsg[1], &szNetMsg[2]);
		//=========================================================================================================================

		for (i = 0; i < 3; i++) {
			if (nMessage[i] != -1) {
				memset(messageText, 0, sizeof(messageText));
				if (nMessage[i] != TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation")) {
					sprintf(unSuccesful, "*%s*", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
				    printer_PrintLine(unSuccesful, 'c');
				}

				sprintf(messageText, "***%s***", fontManagement_utf8ToPaxPSRing(nMessage[i]));
				printer_PrintLine(messageText, 'c');

			}
		}
		
		//=========================================================================================================================
	}
	else if (transaction->actionCode == 0) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 2");
#endif
		char value[32] = { 0 };
		sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
		printer_PrintLine(value, 'c'); 

		{
			int i = 0;

		}


		/*if(bAddData){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			//strTrimSpace(buffer);
			Hexstring_to_Hex(buffer , buffer_hex);
			strTrimSpace(buffer_hex);//
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}
		if(bAddData_2){
		if (0) {}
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
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 3");
#endif
		char buffer[64] = { 0 };
		const char* szErrorMsg = NULL;

		switch (transaction->cIsoMsgType)
		{
		case isoOilInq:
		case isoOilBalance:
		case isoOilSale:
		case isoOilEstelam:
		case isoGasMenu:
		case isoGasSale:
			break;
		default:
		if ((szErrorMsg = msg_GetErrorMessage2(transaction->actionCode)) != NULL) {
			if (transaction->actionCode == 48) {
				sprintf(buffer, "*%s %d*", TR_CP1256(szErrorMsg, szErrorMsg), transaction->actionCode);
			}
			else {
				sprintf(buffer, "***%s %d***", TR_CP1256(szErrorMsg, szErrorMsg), transaction->actionCode);				
			}
		}
		}
		sprintf(unSuccesful, "*%s*", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		printer_PrintLine(unSuccesful, 'c');
		printer_PrintLine(buffer, 'c');



		////If the billInquiry response is 48, there is no requirement for printing this below line
		//{
		//	if (transaction->cIsoMsgType == isoBillPaymentInq && transaction->actionCode == 48) {
		//		char value[32] = { 0 };
		//		sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
		//		printer_PrintLine(value, 'c');
		//	}
		//}
	}
}

bool printform_PrintReceiptHeader(Transaction* lpTran) {
	LOG_MARK(LOG_MOD_RECEIPT);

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
	printform_PrintLineResource(TR("خود را وارد کنید", "Settlement"), 'C');
	//reciept_paper_printMerchantId(transaction);
	reciept_paper_printTerminalId(transaction);
	if (strlen(transaction->posId) != 0) {
		printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->posId);
	}
}

void printform_PrintPrintSettlemnet( Transaction* transaction) {
	if (transaction->bIsReversal == false) {
		printform_PrintLineResource(common_GetResValue(transaction->processCode), 'C');
		reciept_paper_printDateTime(transaction);
		if (transaction->processCode == 0) {
			printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 0);
		}
	}
}

void printform_PrintSettlementHeader2( Transaction* Tran_info) {
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };
	const char* szFieldUtf8 = NULL;




	if (strcmp(terminalConfig_getMainTerminalId(), Tran_info->terminalId) && strcmp(terminalConfig_getChargeTerminalId(), Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMainMerchantName());
		/* already CP1256 */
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
			/* already CP1256 */
			szFieldUtf8 = TR("تلفن پذیرنده", "Merchant Phone");
		}
	}
	else if (*terminalConfig_getMerchantPostalCode(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantPostalCode(Tran_info->terminalId));
		/* already CP1256 */
		szFieldUtf8 = TR("کدپستی", "Postal Code");
	}
	else if (*terminalConfig_getMerchantAdderss(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantAdderss(Tran_info->terminalId));
		/* already CP1256 */
		szFieldUtf8 = TR("آدرس", "Address");
	}
	if (nField != -1)
		printform_PrintField(nField, buffer);

	printform_PrintLineResource(TR("خود را وارد کنید", "Settlement"), 'C');
	//reciept_paper_printMerchantId(Tran_info);
}

void printform_PrintPrintSettlemnet2(Transaction* transaction) {
	char buffer[32];
	switch (transaction->cIsoMsgType) {
	case isoSale:
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
		//printer_PrintLineRev(TR_CP1256("مشتری", "Customer Purchase"));
		////printer_PrintLine(TR_CP1256("مشتری", "Customer Purchase"), 'C');
		printer_PrintTransactionTitle(TR_CP1256("مشتری", "Customer Purchase"));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->posId);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoOilSale:
	case isoGasSale:
		//printer_PrintLineRev(TR_CP1256("گاز مایع خانوار", "Oil Sale"));
		////printer_PrintLine(TR_CP1256("مشتری", "Customer Purchase"), 'C');
		printer_PrintTransactionTitle(TR_CP1256("گاز مایع خانوار", "Oil Sale"));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->posId);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoSalewID:
		//printer_PrintLineRev(TR_CP1256("شناسه پرداخت:", "Customer Sale with ID"));
		////printer_PrintLine(TR_CP1256("شناسه پرداخت:", "Customer Sale with ID"), 'C');
		if (0)
			printer_PrintTransactionTitle(TR_CP1256("یکشنبه", "Customer Payment Service"));
		else
			printer_PrintTransactionTitle(TR_CP1256("شناسه پرداخت:", "Customer Sale with ID"));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->posId);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoParmissSale:
		//printer_PrintLineRev(TR_CP1256("کد موزع", "Purchase Parmiss"));
		////printer_PrintLine(TR_CP1256("کد موزع", "Purchase Parmiss"), 'C');
		printer_PrintTransactionTitle(TR_CP1256("کد موزع", "Purchase Parmiss"));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->posId);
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
		//printer_PrintLineRev(TR_CP1256("همراه اول", "Customer Bill Payment"));
		////printer_PrintLine(TR_CP1256("همراه اول", "Customer Bill Payment"), 'C');
		printer_PrintTransactionTitle(TR_CP1256("همراه اول", "Customer Bill Payment"));
		reciept_paper_printTerminalId(transaction);
		if (strlen(transaction->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->posId);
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
		if (0) {}
		else {

			int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((uchar*)transaction->saleId);
			if (nDataLength > 377) {
				char szData[64] = { 0 };
				strncpy(szData, transaction->saleId, 15);
				printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);
				strcpy(szData, transaction->saleId + 15);
				printer_PrintLine(szData, 'l');
			}
			else {
				printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), transaction->saleId);
			}
		}
	}
	else if (transaction->cIsoMsgType == isoParmissSale) {
		printform_PrintField(TR("سرویس پرداخت", "Enter Factor No"), transaction->FactorNo);
		printform_PrintField(TR("شماره فاکتور", "Enter Customer No"), transaction->CustomerId);
		printform_PrintField(TR("کد مشتری", "Enter User"), transaction->UserId);
	}
	//------------------------------------------------------------------------------------------------------------------
	memset(buffer, 0, sizeof(buffer));
	sprintf(buffer, "%d / %s", transaction->traceNumber, transaction->referenceNumber);
	printform_PrintField(TR("تراکنش موفق", "Trace Number"), buffer);
	//------------------------------------------------------------------------------------------------------------------
	if (transaction->cIsoMsgType == isoOilSale || transaction->cIsoMsgType == isoGasSale) {
		const char* oilType = NULL;
		char szText[128] = { 0 };
		char szTemp[20] = { 0 };

		if (transaction->cIsoMsgType == isoGasSale) {//Gas 
			oilType = GetNameOilTran(atoi(transaction->szPeymentCount));
			if (atoi(transaction->billId) == 1) {//cylinder
				strcpy(szText, transaction->saleId);
				strcat(szText, "\x20");
				strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
				strcat(szText, "\x20\x20");
				//sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
				//strcat(szText, szTemp);
				strcat(szText, transaction->payId);
				strcat(szText, "\x20");
				strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
			}
			else if (atoi(transaction->billId) == 2) {//Bulk
				strcpy(szText, transaction->saleId);
				strcat(szText, "\x20");
				strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
			}
		}
		else if (transaction->cIsoMsgType == isoOilSale) {//Oil
			oilType = GetNameOilTran(atoi(transaction->szPeymentCount));
			strcpy(szText, transaction->saleId);
			strcat(szText, "\x20\x20");
			strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
		}
		strcat(szText, "\x20\x20\x20\x20");
		strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));

		printer_PrintLine(szText, 'c');
	}
	//------------------------------------------------------------------------------------------------------------------
	switch (transaction->cIsoMsgType) {
	case isoNormalCharge:
		printform_PrintField(TR("رمز شارژ", "Print Charge Serial"), transaction->serialCode);
		break;
	case isoDirectCharge:
	{
		char tmpValue[12] = { 0 };
		memcpy(tmpValue, transaction->saleId, 11);
		printform_PrintField(TR("خرید شارژ مستقیم", "Charge Mobile No"), tmpValue);
	}
	break;
	case isoBillPayment:
		printform_PrintField(TR("شماره خطا", "Print Billid"), transaction->billId);
		printform_PrintField(TR("شماره تلفن پشتیبانی", "Print Billamount"), transaction->payId);
		break;
	}
	////------------------------------------------------------------------------------------------------------------------
	
	//printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 0);
	switch (transaction->cIsoMsgType) {
	case isoKishLoverFirstMarketFinancial:
	case isoKishLoverSecondMarketFinancial:
		break;
	default:
		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 0);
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
	printform_PrintField(TR("تسویه حساب انجام گردید", "Print Serial"), szTemp2);
}

void printform_PrintReportDateHeader( Transaction* Tran_info) {
	printform_PrintHeader(Tran_info->terminalId);
	printform_PrintLineResource(TR("گزارش تا تاریخ", "Merchant Reportdate"), 'C');
	//reciept_paper_printMerchantId(Tran_info);
	reciept_paper_printTerminalId(Tran_info);
	if (strlen(Tran_info->posId) != 0) {
		printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), Tran_info->posId);
	}
}
//bug
void printform_PrintReportDateHeader2_1( Transaction* Tran_info, const char* szTitleUtf8) {
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };

	const char* szFieldUtf8 = NULL;


	if (strcmp(terminalConfig_getMainTerminalId(), Tran_info->terminalId) && strcmp(terminalConfig_getChargeTerminalId(), Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMainMerchantName());
		/* already CP1256 */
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
			/* already CP1256 */
			szFieldUtf8 = TR("تلفن پذیرنده", "Merchant Phone");
		}
	}
	else if (*terminalConfig_getMerchantPostalCode(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantPostalCode(Tran_info->terminalId));
		/* already CP1256 */
		szFieldUtf8 = TR("کدپستی", "Postal Code");
	}
	else if (*terminalConfig_getMerchantAdderss(Tran_info->terminalId)) {
		strcpy(buffer, terminalConfig_getMerchantAdderss(Tran_info->terminalId));
		/* already CP1256 */
		szFieldUtf8 = TR("آدرس", "Address");
	}
	
	if (szFieldUtf8 != NULL) {
		printform_PrintField(szFieldUtf8, buffer);
	}
	


	if (szTitleUtf8 && strcmp(szTitleUtf8, TR("گزارش جامع", "Merchant Summary Report")) == 0) {
		reciept_paper_printTerminalId(Tran_info);//TODO: Added by Moslehi
		if (strlen(Tran_info->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), Tran_info->posId);
		}
		//reciept_paper_printMerchantId(Tran_info);		
		printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(szTitleUtf8, 'C');
		printer_arabic_setReverseModePrinting(0, 0);
		//printform_PrintCurrentDateTime();
		return;
	}
	if (szTitleUtf8 && (strcmp(szTitleUtf8, TR("گزارش بر اساس تاریخ و ساعت", "Report by Date & Time")) == 0 || strcmp(szTitleUtf8, TR("گزارش بر اساس تاریخ", "Report by Date")) == 0)) {
		reciept_paper_printTerminalId(Tran_info);//TODO: Added by Moslehi
		if (strlen(Tran_info->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), Tran_info->posId);
		}
		//reciept_paper_printMerchantId(Tran_info);	
		printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(szTitleUtf8, 'C');
		printer_arabic_setReverseModePrinting(0, 0);
		return;
	}
	
	if (szTitleUtf8 != NULL) {
		reciept_paper_printTerminalId(Tran_info);
		if (strlen(terminalConfig_getPosId()) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), terminalConfig_getPosId());
		}
	}
	//reciept_paper_printMerchantId(Tran_info);
	printer_arabic_setReverseModePrinting(1, 1);
	printform_PrintLineResource(szTitleUtf8, 'C');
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
				printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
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
			printform_PrintField(TR("خرید شارژ مستقیم", "Charge Mobile No"), szMob);

			memset(buffer, 0, sizeof(buffer));
			strcpy(buffer, TR_CP1256("شماره موبایل", "Direct Charge Type"));
			switch (pTranInfo->OperatorType) {
			case OPERATOR_MTN:
				strcat(buffer, TR_CP1256("معمولی", "Charge Direct Wonderful"));
				break;
			case OPERATOR_MCI:
				strcat(buffer, TR_CP1256("نوع شارژمستقیم", "Charge Direct Normal"));
				break;
			case OPERATOR_RTL:
				strcat(buffer, TR_CP1256("شماره نادرست می باشد.", "Charge Direct Sensational"));
				break;
			}
			printer_PrintLine(buffer, 'C');
		}
		if (pTranInfo->cIsoMsgType == isoNormalCharge) {
			printform_PrintField(TR("رمز شارژ", "Print Charge Serial"), pTranInfo->serialCode);
		}
		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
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
		//	strcpy(buffer, TR_CP1256("کد موزع", "Purchase Parmiss"));
		//}
		//else if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
		//	strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
		//}
		//else {
		//	if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
		//		strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
		//	}
		//	else {
		//		strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
		//	}
		//}
		//strcat(buffer, " - ");
		//strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
		//printer_PrintLineRev(buffer);
		
		//printer_PrintLine(buffer, 'C');
		//reciept_paper_printTerminalId(pTranInfo);
		reciept_paper_printTerminalIdAndDateTime(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);

		if (pTranInfo->cIsoMsgType == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			if (0) {}
			else {
				int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
				if (nDataLength > 377) {
					char szData[64] = { 0 };
					strncpy(szData, pTranInfo->saleId, 15);
					printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);
					strcpy(szData, pTranInfo->saleId + 15);
					printer_PrintLine(szData, 'l');
				}
				else {
					printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
				}

			}

		}
		else if (pTranInfo->cIsoMsgType == isoParmissSale) {
			printform_PrintField(TR("سرویس پرداخت", "Enter Factor No"), pTranInfo->FactorNo);
			printform_PrintField(TR("شماره فاکتور", "Enter Customer No"), pTranInfo->CustomerId);
			printform_PrintField(TR("کد مشتری", "Enter User"), pTranInfo->UserId);
		}

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		//reciept_paper_printDateTime(pTranInfo);
		reciept_printTransTypeAndOwnerAndResult(pTranInfo,-2);
		if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
			const char* oilType = NULL;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				if (atoi(pTranInfo->billId) == 1) {	//cylinder
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(szText, "\x20\x20");
					//sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					//strcat(szText, szTemp);
					strcat(szText, pTranInfo->payId);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
				else if (atoi(pTranInfo->billId) == 2) { //Bulk
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				strcpy(szText, pTranInfo->saleId);
				strcat(szText, "\x20\x20");
				strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));

			printer_PrintLine(szText, 'c');
		}

		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		//{
		//	char value[32] = { 0 };
		//	sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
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
		strcpy(buffer, TR_CP1256("همراه اول", "Customer Bill Payment"));
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
		printer_PrintLine(buffer, 'C');
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		printform_PrintField(TR("شماره خطا", "Print Billid"), pTranInfo->billId);
		printform_PrintField(TR("شماره تلفن پشتیبانی", "Print Billamount"), pTranInfo->payId);
		reciept_paper_printCardNumber(pTranInfo);

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);
		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
			printer_PrintLine(value, 'c');
		}
		printform_printBrandFooter();
		printform_printForce(false, false);
	}
	break;

		//this case has been added by Moslehi for getting report from 0220 successfull (-999)
	case isoTermeCardFinancial:
	{
		printform_PrintHeader(pTranInfo->terminalId);

		switch (pTranInfo->cIsoMsgType) {
		case isoParmissSale:
			strcpy(buffer, TR_CP1256("کد موزع", "Purchase Parmiss"));
			break;
		case isoOilSale:
		case isoGasSale:
		case isoTermeCardFinancial:
			strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
			break;
		default:
			if (0)
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
			else
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			break;
		}
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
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
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);


		if (pTranInfo->cIsoMsgType == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			if (0) {}
			else {
				int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)pTranInfo->saleId);
				if (nDataLength > 377) {
					char szData[64] = { 0 };
					strncpy(szData, pTranInfo->saleId, 15);
					printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);
					strcpy(szData, pTranInfo->saleId + 15);
					printer_PrintLine(szData, 'l');
				}
				else {
					printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
				}

			}

		}
		else if (pTranInfo->cIsoMsgType == isoParmissSale) {
			printform_PrintField(TR("سرویس پرداخت", "Enter Factor No"), pTranInfo->FactorNo);
			printform_PrintField(TR("شماره فاکتور", "Enter Customer No"), pTranInfo->CustomerId);
			printform_PrintField(TR("کد مشتری", "Enter User"), pTranInfo->UserId);
		}

		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);

		if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
			const char* oilType = NULL;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (pTranInfo->cIsoMsgType == isoGasSale) {//Gas 
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				if (atoi(pTranInfo->billId) == 1) {	//cylinder
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(szText, "\x20\x20");
					//sprintf(szTemp, "%d", Tran_Gas_Info->nGasSlandrKG);
					//strcat(szText, szTemp);
					strcat(szText, pTranInfo->payId);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
				else if (atoi(pTranInfo->billId) == 2) { //Bulk
					strcpy(szText, pTranInfo->saleId);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else if (pTranInfo->cIsoMsgType == isoOilSale) {//Oil
				oilType = GetNameOilTran(atoi(pTranInfo->szPeymentCount));
				strcpy(szText, pTranInfo->saleId);
				strcat(szText, "\x20\x20");
				strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(szText, "\x20\x20\x20\x20");
			strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));

			printer_PrintLine(szText, 'c');
		}

		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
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
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);



		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		//reciept_paper_printDateTime(pTranInfo);
		reciept_printTransTypeAndOwnerAndResult(pTranInfo, -2);

		printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		//{
		//	char value[32] = { 0 };
		//	sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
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
			strcpy(buffer, TR_CP1256("کد موزع", "Purchase Parmiss"));
			break;
		case isoOilSale:
		case isoGasSale:
		case isoTermeCardFinancial:
			strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
			break;
		case isoKishLoverFirstMarketFinancial:
		case isoKishLoverSecondMarketFinancial:
			strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
			break;
		default:
			if (0)
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
			else
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			break;
		}
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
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
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_printCardNumber(pTranInfo);
		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);
		if (pTranInfo->cIsoMsgType == isoKishLoverFirstMarketFinancial) {
			printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		}
		else if (pTranInfo->cIsoMsgType == isoKishLoverSecondMarketFinancial) {
		}
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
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
	strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
	/* already CP1256 */

	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);

	switch (transaction->cIsoMsgType) {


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
		strcpy(buffer, TR_CP1256("همچنین می توانید با استفاده از کد مرجع چاپ شده بر روی رسید از طریق استعلام خرید سوخت از خرید خود اطمینان حاصل فرمایید", "You may verify your fuel purchase using the printed reference number."));
		/* already CP1256 */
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
		strcpy(sTemp1, TR_CP1256("مبلغ(ریال)", "Amount(Rial)"));
		/* already CP1256 */
		strcpy(sTemp2, TR_CP1256("ساعت          ", "Time          "));
		/* already CP1256 */
		strcpy(sTemp3, TR_CP1256("پیگیری", "Trace"));
		/* already CP1256 */
		strcpy(sSpace, " ");

		len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp1);
		len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp2);
		len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp3);
		len4 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);
		while (len1 + len2 + len3 + len4 * 2 < 380) {
			strcat(sSpace, " ");
			len4 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);
		}

		snprintf(buffer, sizeof(buffer), "%s%s%s%s%s", sTemp1, sSpace, sTemp2, sSpace, sTemp3);
		/* already CP1256 */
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
		strcpy(sTemp1, TR_CP1256("مبلغ(ریال)", "Amount(Rial)"));
		/* already CP1256 */
		strcpy(sTemp2, TR_CP1256("    ساعت      ", "    Time      "));
		/* already CP1256 */
		strcpy(sTemp3, TR_CP1256("مرجع", "Ref"));
		/* already CP1256 */
		strcpy(sSpace, " ");

		len1 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp1);
		len2 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp2);
		len3 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sTemp3);
		len4 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char*)sSpace);

		while (len1 + len2 + len3 + len4 * 2 < 380) {
			strcat(sSpace, " ");
			len4 = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((uchar*)sSpace);
		}

		snprintf(buffer, sizeof(buffer), "%s%s%s%s%s", sTemp1, sSpace, sTemp2, sSpace, sTemp3);
		/* already CP1256 */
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
	LOG_DBG(LOG_MOD_TERM_CHG, "i_Merchant: %s", i_Merchant);
	LOG_DBG(LOG_MOD_TERM_CHG, "i_TermId: %s", i_TermId);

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
		LOG_MARK(LOG_MOD_TERM_CHG);
		sprintf(bBuff, "%s-%s", tmp2, tmp1);
	}
	else {
		LOG_MARK(LOG_MOD_TERM_CHG);
		sprintf(bBuff, "%s", tmp2);
	}
	printer_PrintLine(bBuff, 'C');
	//-----------------------------------------------------------------------------------------------------------------------------
	if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId())) {
		LOG_MARK(LOG_MOD_TERM_CHG);

		if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
			LOG_MARK(LOG_MOD_TERM_CHG);
			strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getMainTerminalId()));
			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
			printform_PrintField(TR("چاپ شود", "Print Merchant Phone"), bBuff);
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminalConfig_getPaperRecieptHighLightStatus()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(TR("تنظیمات اولیه", "Change Merchant"), 'C');
		printer_arabic_setReverseModePrinting(0, 0);
		LOG_MARK(LOG_MOD_TERM_CHG);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		//printer_arabic_setReverseModePrinting(1, 1);
		printform_PrintLineResource(TR("تنظیمات اولیه", "Change Merchant"), 'C');
		//printer_arabic_setReverseModePrinting(0, 0);
		LOG_MARK(LOG_MOD_TERM_CHG);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (bUpdated) {
		if (strlen(i_Merchant) == 0) {
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		else {
			if (strlen(i_Merchant) <= 0) {
				LOG_MARK(LOG_MOD_TERM_CHG);

				strcpy(i_Merchant, "----------------");
			}
			strcpy(bBuff, i_Merchant);
			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
			printform_PrintField(TR("مغایرت شماره پایانه", "Old Merchant"), bBuff);
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		//-------------------------------------------------------------------------------------------------------------------------
		if (strlen(i_TermId) == 0) {
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		else {
			if (strlen(i_TermId) <= 0) {
				strcpy(i_TermId, "----------------");
				LOG_MARK(LOG_MOD_TERM_CHG);

			}
			strcpy(bBuff, i_TermId);
			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
			printform_PrintField(TR("پذیرنده قبلی", "Old Terminal"), bBuff);
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	printform_PrintField(TR("تراکنش", "Merchant"), terminalConfig_getMainMerchantId());
	LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getMainMerchantId(): %s", terminalConfig_getMainMerchantId());
	//-----------------------------------------------------------------------------------------------------------------------------
	printform_PrintField(TR("شماره پذیرنده", "Terminal"), terminalConfig_getMainTerminalId());
	LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getMainTerminalId(): %s", terminalConfig_getMainTerminalId());
	//-----------------------------------------------------------------------------------------------------------------------------
	if (strlen(terminalConfig_getPosId()) != 0) {
		printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), terminalConfig_getPosId());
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
				printform_PrintField(TR("چاپ شود", "Print Merchant Phone"), bBuff);
			}
			printform_PrintField(TR("تراکنش", "Merchant"), terminalConfig_getSubMerchantId(i));
			printform_PrintField(TR("شماره پذیرنده", "Terminal"), terminalConfig_getSubTerminalId(i));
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
	//		printform_PrintField(TR("چاپ شود", "Print Merchant Phone"), bBuff);
	//	}
	//	printform_PrintField(TR("تراکنش", "Merchant"), terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_0));
	//	printform_PrintField(TR("شماره پذیرنده", "Terminal"), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0));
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
	//			printform_PrintField(TR("چاپ شود", "Print Merchant Phone"), bBuff);
	//		}
	//		printform_PrintField(TR("تراکنش", "Merchant"), terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_1));
	//		printform_PrintField(TR("شماره پذیرنده", "Terminal"), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1));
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
	//				printform_PrintField(TR("چاپ شود", "Print Merchant Phone"), bBuff);
	//			}
	//			printform_PrintField(TR("تراکنش", "Merchant"), terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_2));
	//			printform_PrintField(TR("شماره پذیرنده", "Terminal"), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2));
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
		strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ انعام (ریال):", "Customer Bonus"));
		printer_PrintLine(buffer, 'C');
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
		}
		reciept_paper_printCardNumber(pTranInfo);
		reciept_paper_printRrnAndTraceNumber(pTranInfo);
		reciept_paper_printDateTime(pTranInfo);
		LOG_MARK(LOG_MOD_RECEIPT);
	}
	if (pv_IsPrintingRemnent(pTranInfo)) {
		char value[32] = { 0 };
		sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
		printer_PrintLine(value, 'c');
		//TODO: Added by Moslehi
		printform_PrintAmount(TR("رسید انعام", "Print Bonus Amount"), pTranInfo->balance, 0);//printform_PrintAmount(TR("رسید انعام", "Print Bonus Amount"), pTranInfo->Balance, 1);
		printform_printBrandFooter();
		LOG_MARK(LOG_MOD_RECEIPT);
		return printform_printForce(false, false);
	}
	LOG_MARK(LOG_MOD_RECEIPT);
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

    printform_PrintField(bStart ? TR("تعداد کل شیفتها", "Shift Date Start") : TR("شروع", "Shift Date End"), buffer);
}
void printform_PrintShift(Shift* shift,  Shift* currSH) {
	char buffer[32], user[32] = { 0 };

	snprintf(buffer, sizeof(buffer), "%s %u", TR_CP1256("شماره شیفت:", "Shift Number:"), shift->shiftNumber);
	/* already CP1256 */
	printer_PrintLine(buffer, 'C');

	pv_PrintDateTimeShift(shift, 1);
	if (shift->shiftNumber != currSH->shiftNumber)
		pv_PrintDateTimeShift(shift, 0);

	sprintf(buffer, "%u", shift->numberOfTotalTransactions);
	printform_PrintAmount(TR("جستجو با شماره مرجع", "Reports All Transactions"), buffer, 0);
	if (shift->numberOfPurchaseTransactions) {
		sprintf(buffer, "%u", shift->numberOfPurchaseTransactions);
		printform_PrintAmount(TR("تعداد کل تراکنشها", "Reports All Sales"), buffer, 0);
		printform_PrintAmount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), shift->amountOfPurchaseTransactions, 0);
	}
	if (0) {}
	if (shift->numberOfChargeTransactions) {
		sprintf(buffer, "%u", shift->numberOfChargeTransactions);
		printform_PrintAmount(TR("تراکنشهای خرید", "Reports All Charges"), buffer, 0);
		printform_PrintAmount(TR("مبلغ کل قبض", "Reports All Charge Amounts"), shift->amountOfChargeTransactions, 0);
	}
	if (shift->numberOfBillTransactions) {
		sprintf(buffer, "%u", shift->numberOfBillTransactions);
		printform_PrintAmount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), buffer, 0);
		printform_PrintAmount(TR("گزارش شیفتها", "Reports All Bill Amounts"), shift->amountOfBillTransactions, 0);
	}
}
void printform_PrePrint(Transaction* lpTran) {
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	printform_PrintHeader(lpTran->terminalId);
	printform_printForce(false, false);
	prePrintFlag = true;
}
void printform_PrePrint_Failed(Transaction* pTranInfo, int nShift) { //Check for printing without amount bug
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 1");
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 2, pTranInfo->cIsoMsgType%d", (int)(pTranInfo->cIsoMsgType));
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 3, nShift: %d", (int)(nShift));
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
		printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
	}
	////-----------------------------------------------------------------------------------------------------------------------------
	//switch (pTranInfo->cIsoMsgType) {
	//case isoSale:
	//	break;
	//case isoBalanceInquiry:
	//	break;
	//case isoBillPayment:
	//	printform_PrintField(TR("شماره خطا", "Print Billid"), pTranInfo->billId);
	//	printform_PrintField(TR("شماره تلفن پشتیبانی", "Print Billamount"), pTranInfo->payId);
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
		strcpy(buffer, TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'C');
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);

		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
		}
		printform_PrintField(TR("شماره خطا", "Print Billid"), pTranInfo->billId);
		printform_PrintField(TR("شماره تلفن پشتیبانی", "Print Billamount"), pTranInfo->payId);
	}
	else {
		if (0) {}
		else {
			if (pTranInfo->cIsoMsgType == isoOilSale || pTranInfo->cIsoMsgType == isoGasSale) {
				strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
			}
			else if (pTranInfo->cIsoMsgType == (-999)) {
				strcpy(buffer, TR_CP1256("ش.فاکتور/کدسرویس", "Sale Isaco"));
			}
			else if (pTranInfo->cIsoMsgType == (-999)) {
				strcpy(buffer, TR_CP1256("آخرین تراکنش ایساکو", "Isaco Sale Inquiery"));
			}
			else {
				if (0)
					strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
				else
					strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSalewID ? TR("شناسه پرداخت:", "Customer Sale with ID") : TR("مشتری", "Customer Purchase")));
			}
		}

		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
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
			printform_PrintField(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
		}
		else {
			printform_PrintField(TR("شماره پذیرنده", "Terminal"), szTemp);
		}


	}
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_printCardNumber(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_printRrnAndTraceNumber(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	//reciept_paper_printDateTime(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (pTranInfo->cIsoMsgType == (-999) || pTranInfo->cIsoMsgType == (-999)) {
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
	//				sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
	//				printer_PrintLine(buffer, 'c');
	//
	//				if (pTranInfo->cIsoMsgType != isoBillPayment && pTranInfo->cIsoMsgType != isoBillPaymentInq) {
	//					memset(buffer, 0x00, sizeof(buffer));
	//
	//					strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
	//					/* already CP1256 */
	//					printer_PrintLine(buffer, 'c');
	//				}
	//			}
	//			else {
	//				sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
	//				printer_PrintLine(buffer, 'c');
	//			}
	//		}
	//		else {
	//			printform_PrintResponseCode(pTranInfo);
	//		}
	//	}
	//	//sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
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
				sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
				printer_PrintLine(buffer, 'c');
	
				if (pTranInfo->cIsoMsgType != isoBillPayment &&  pTranInfo->cIsoMsgType != isoBillPaymentInq) {
					memset(buffer, 0x00, sizeof(buffer));
	
					strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
					/* already CP1256 */
					printer_PrintLine(buffer, 'c');
				}
			}
			else {
				sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
				printer_PrintLine(buffer, 'c');
			}
		}
		else {
			printform_PrintResponseCode(pTranInfo);
		}
	}
	sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
	printer_PrintLine(buffer, 'c');
	
	//-----------------------------------------------------------------------------------------------------------------------------
	if (0) {}


	switch (pTranInfo->cIsoMsgType) {
}


	printform_printBrandFooter();
	printform_printForce(false, false);
}
void printform_PrePrint_Failed_Charge(Transaction* pTranInfo) {

#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 1");
#endif
	char buffer[64] = { 0 };

	if (!prePrintFlag)
		return;

#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 2");
#endif
	reciept_paper_printTitleOfChargeType(pTranInfo, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 3");
#endif

	switch (pTranInfo->cIsoMsgType)	{
	case isoNormalCharge:
		reciept_paper_printVoucherId(pTranInfo);
		//reciept_paper_printVoucherIdAndDateTime(pTranInfo);
		break;
	case isoDirectCharge:
		reciept_paper_printTerminalId(pTranInfo);
		if (strlen(pTranInfo->posId) != 0) {
			printform_PrintField(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->posId);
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
				sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
				printer_PrintLine(buffer, 'c');

				memset(buffer,0, sizeof(buffer));
				strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
				/* already CP1256 */
				printer_PrintLine(buffer, 'c');
				
			}
			else {
				sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
				printer_PrintLine(buffer, 'c');
			}
		}
		else {
			printform_PrintResponseCode(pTranInfo);
		}
	}

	if (0) {}
	printform_printBrandFooter();
	printform_printForce(false, false);
}
void printform_ChangeMerchant(Transaction* pTranInfo, char* i_Merchant, char* i_TermId) {
	char szTemp[64] = { 0 };
	char buffer[64];

	printform_PrintHeader(pTranInfo->terminalId);

	sprintf(buffer, "%s", TR_CP1256("تنظیمات اولیه", "Change Merchant"));
	printer_arabic_setReverseModePrinting(1, 1);
	printer_PrintLine(buffer, 'c');
	printer_arabic_setReverseModePrinting(0, 0);

	if (strlen(i_Merchant) <= 0)
		strcpy(i_Merchant, "----------------");
	strcpy(szTemp, i_Merchant);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(TR("مغایرت شماره پایانه", "Old Merchant"), szTemp);

	if (strlen(i_TermId) <= 0)
		strcpy(i_TermId, "----------------");
	strcpy(szTemp, i_TermId);
	fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
	printform_PrintField(TR("پذیرنده قبلی", "Old Terminal"), szTemp);

	if (pTranInfo->actionCode == 0) {
		strcpy(szTemp, terminalConfig_getMainMerchantId());
		fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
		printform_PrintField(TR("پایانه قبلی", "New Merchant"), szTemp);

		strcpy(szTemp, terminalConfig_getMainTerminalId());
		fontManagement_arabic_convertStringToPaxPS(szTemp, -1, 0);
		printform_PrintField(TR("پذیرنده جدید", "New Terminal"), szTemp);
		printform_PrintCurrentDateTime();
		printform_PrintResponseCode(pTranInfo);
	}
	else {
		printform_PrintCurrentDateTime();
		if (pTranInfo->communicationError) {
			sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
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
	printform_PrintField(TR(" تولید کیوآر - ناموفق ", "Print Date Time Terminalid"), szTemp);
}
//=========================================================================================================================
//=========================================================================================================================
//=========================================================================================================================
//=========================================================================================================================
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
	sprintf(sTmp, "**%s**", TR_CP1256("صادرکننده", "Transaction Successful"));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD);
	screen_showStringOnCenter(0, sTmp);
	//-----------------------------------------------------------------------------------------------------------------------------
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
	//-----------------------------------------------------------------------------------------------------------------------------
	{//traceNumber
		sprintf(tmpValue, "%d", transaction->traceNumber);
		strcpy(sTmp, TR_CP1256("ش پیگیری", "Trace No"));
		/* already CP1256 */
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
		strcpy(sTmp, TR_CP1256("مرجع", "Reference"));
		/* already CP1256 */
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
		strcpy(sTmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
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
		strcpy(tmpValue, TR_CP1256("(مغایرت)درز همکد", "(Mismatch)"));
		/* already CP1256 */
		strcpy(sTmp, TR_CP1256("رسید تایید", "Confirm Receipt"));
		/* already CP1256 */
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
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_demo_showTransaction 1");
#endif
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
		memset(sTmp, 0, sizeof(sTmp));
		sprintf(sTmp, "**%s**", TR_CP1256("صادرکننده", "Transaction Successful"));
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD);
		screen_showStringOnCenter(0, sTmp);
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//traceNumber
			sprintf(tmpValue, "%d", transaction->traceNumber);
			strcpy(sTmp, TR_CP1256("ش پیگیری", "Trace No"));
			/* already CP1256 */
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
			strcpy(sTmp, TR_CP1256("مرجع", "Reference"));
			/* already CP1256 */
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
			strcpy(sTmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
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
			strcpy(tmpValue, TR_CP1256("(مغایرت)درز همکد", "(Mismatch)"));
			/* already CP1256 */
			strcpy(sTmp, TR_CP1256("رسید تایید", "Confirm Receipt"));
			/* already CP1256 */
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
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_demo_showTransaction 2");
#endif

		//-----------------------------------------------------------------------------------------------------------------------------
		//screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		//bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
		memset(sTmp, 0, sizeof(sTmp));
		sprintf(sTmp, "**%s**", TR_CP1256("صادرکننده", "Transaction Successful"));
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT);
		
		screen_showStringOnCenter(0, sTmp);
		
		timer_createDelay(1000);
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//traceNumber
			sprintf(tmpValue, "%d", transaction->traceNumber);
			strcpy(sTmp, TR_CP1256("ش پیگیری", "Trace No"));
			/* already CP1256 */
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
			strcpy(sTmp, TR_CP1256("مرجع", "Reference"));
			/* already CP1256 */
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
			strcpy(sTmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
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
			strcpy(tmpValue, TR_CP1256("(مغایرت)درز همکد", "(Mismatch)"));
			/* already CP1256 */
			strcpy(sTmp, TR_CP1256("رسید تایید", "Confirm Receipt"));
			/* already CP1256 */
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

void getTransTypeToPrint(Transaction *pTranInfo, char *output) {
	if (!output) return;
	output[0] = '\0';
	if (!pTranInfo) return;

	switch (pTranInfo->cIsoMsgType) {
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
	case isoBillPayment:
	case isoBillPaymentInq:
		strncpy(output, TR_CP1256("شارژ", "Repscroll Selecttranskind Bill"), 63u);
		output[63] = '\0';
		break;
	case isoNormalCharge:
	case isoDirectCharge:
		strncpy(output, TR_CP1256("شماره موبایل", "Direct Charge Type"), 63u);
		output[63] = '\0';
		break;
	default:
		output[0] = '\0';
		break;
	}
}

static void reciept_demo_drawKeyValueLine(int line, const char *labelPaxPS, const char *valueStr, int maxWidth) {
	int wLabel;
	int wValue;
	int wSpace;
	int spaces = 0;
	char lineBuf[128] = { 0 };

	if (!labelPaxPS || !valueStr) return;

	strncpy(lineBuf, labelPaxPS, sizeof(lineBuf) - 1u);
	lineBuf[sizeof(lineBuf) - 1u] = '\0';

	wLabel = screen_arabicFont_getStringWidth((unsigned char *)lineBuf);
	wValue = screen_arabicFont_getStringWidth((unsigned char *)valueStr);
	wSpace = screen_arabicFont_getStringWidth((unsigned char *)" ");

	while (wSpace > 0 && (wLabel + wValue + ((spaces + 1) * wSpace) < maxWidth) && (strlen(lineBuf) + strlen(valueStr) + 2u < sizeof(lineBuf))) {
		strcat(lineBuf, " ");
		spaces++;
	}
	if (strlen(lineBuf) + strlen(valueStr) + 1u < sizeof(lineBuf)) {
		strcat(lineBuf, valueStr);
	}
	screen_showStringOnCenter(line, lineBuf);
}

void reciept_demo_showTransaction(Transaction *transaction) {
	char tmpValue[48] = { 0 };
	char szTemp[32] = { 0 };
	char sTmp[128] = { 0 };
	char szThousandsNumber[40] = { 0 };
	char transType[64] = { 0 };
	char labelBuf[48] = { 0 };
	int nWidth = 300;
	int nHeight = 0;
	int line = 1;
	bool isColor = (screen_isColor() != 0);

	LOG_MARK(LOG_MOD_DEMO_RCPT);
	if (!transaction) return;

	screen_clear();

	if (isColor) {
		nWidth = 300;
		bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
	} else {
		ScrGetLcdSize(&nWidth, &nHeight);
		if (nWidth <= 0) nWidth = 128;
		font_select(FONT_TARGET_DISPLAY, font_specialDeviceModel() ? FONT_SIZE_16 : FONT_SIZE_08);
	}

	getTransTypeToPrint(transaction, transType);

	if (transType[0] == '\0') {
		snprintf(sTmp, sizeof(sTmp), "**%s**", TR_CP1256("صادرکننده", "Transaction Successful"));
	} else {
		snprintf(sTmp, sizeof(sTmp), "*%s-%s*", TR_CP1256("صادرکننده", "Transaction Successful"), transType);
	}

	if (isColor) {
		font_select_raw(FONT_TARGET_DISPLAY, g_display_font_handle, FONT_SIZE_32_BOLD);
	}
	screen_showStringOnCenter(0, sTmp);

	if (isColor) {
		font_select_raw(FONT_TARGET_DISPLAY, g_display_font_handle, FONT_SIZE_24_BOLD);
	}

	/* 1) Terminal ID */
	snprintf(tmpValue, sizeof(tmpValue), "%s", transaction->terminalId);
	strcpy(labelBuf, TR_CP1256("پایانه", "Terminal"));
	/* already CP1256 */
	reciept_demo_drawKeyValueLine(line++, labelBuf, tmpValue, nWidth);

	/* 2) RRN (if available) */
	if (transaction->referenceNumber[0] != '\0') {
		snprintf(tmpValue, sizeof(tmpValue), "%s", transaction->referenceNumber);
		strcpy(labelBuf, TR_CP1256("مرجع", "Reference"));
		/* already CP1256 */
		reciept_demo_drawKeyValueLine(line++, labelBuf, tmpValue, nWidth);
	}

	/* 3) Amount */
	{
		const char *p = transaction->amount;
		while (*p == '0') {
			p++;
		}
		if (isColor) {
			font_select(FONT_TARGET_DISPLAY, font_specialDeviceModel() ? FONT_SIZE_16 : FONT_SIZE_08);
		}
		strncpy(szTemp, *p ? p : "0", sizeof(szTemp) - 1u);
		szTemp[sizeof(szTemp) - 1u] = '\0';
		common_ThousandsGroup(szTemp, szThousandsNumber);
		snprintf(tmpValue, sizeof(tmpValue), "%s", szThousandsNumber);
		strncpy(labelBuf, TR_CP1256("شماره مرجع", "Print Amount Rial"), sizeof(labelBuf) - 1u);
		labelBuf[sizeof(labelBuf) - 1u] = '\0';
		reciept_demo_drawKeyValueLine(line++, labelBuf, tmpValue, nWidth);
	}

	/* 4) Footer prompt */
	if (terminalConfig_printHasCondition(transaction)) {
		if (isColor) {
			screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_BLACK));
			font_select(FONT_TARGET_DISPLAY, FONT_SIZE_12);
		}
		screen_showStringOnCenter(line++, TR_CP1256("مبلغ کمتر از حد مجاز", "Get Receipt With Enter Key"));
	} else {
		if (isColor) {
			screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW));
			font_select(FONT_TARGET_DISPLAY, FONT_SIZE_12);
		}
		screen_showStringOnCenter(line++, TR_CP1256("دمای پرینتر بالا است.", "Demo Transaction Context"));
	}

	font_select_raw(FONT_TARGET_DISPLAY, g_display_font_handle, FONT_SIZE_08);
	LOG_MARK(LOG_MOD_DEMO_RCPT);
}

//===================================================================================================================================

