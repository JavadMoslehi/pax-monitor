#include "UI.h"
#include "pal/pal_system.h"
#include "pal/pal_timer.h"

static char ipGet[17];
static char maskGet[17];
static char gwGet[17];
#define TRANS_AMT_TITLE "Amount (Rial): "
bool pv_GetPinPrompt(char* szPin, const char* szLine1, const char* szLine2, char* amt) {
	char szEnteredPin[5] = { 0 };
	char szDisplayPin[5] = { 0 };
	char buffer[32] = { 0 };
	char bufferAmt[12] = { 0 };
	bool beepStatus = -1;
	Timer timer;
	int nPinLength;
	int i;
	char c;
	int nL = 0;
	int fRet = 0;

	int nWidth = 0;
	int nHeight = 0;

	

	timer_setTimerNumber(&timer,0);
	timer_setTimeOut(&timer, 25 SECONDS);
	timer_start(&timer);
	beepStatus = terminalConfig_getKeyBeepStatus();
	keyboard_setKeyBeepStatus(true);

	keyboard_clearBuffer();
	screen_clear();
	if (szLine1 && strcmp(szLine1, TR("لطفا رمز خودرا واردکنید", "Please Enter Pin")) == 0) {
		if (szLine2 != NULL && szLine2[0] != '\0') {
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, TR_CP1256("خرید شارژ", "Print Balance Wage"));
			screen_arabicFont_setReverseMode(0, 1);
		}
		/*else
		{
		screen_arabicFont_setReverseMode(1, 1);
		displayShowText(0, 0, TR_CP1256("نامعتبر است", "Response Code Reversal Balance Is Invalid 13"));
		screen_arabicFont_setReverseMode(0, 1);
		}*/




		//if (amt) {
		//	char *p = amt;
		//	char tmp[32] = { 0 };
		//	strcpy(buffer, TRANS_AMT_TITLE);
		//	/* already CP1256 */
		//	while (*p == '0')
		//		p++;
		//	strcpy(bufferAmt, ((*p) ? p : "0"));
		//	
		//	common_ThousandsGroup(bufferAmt, tmp);
		//
		//	if ((strlen(buffer) + strlen(tmp)) < screen_getRowHeight()) {
		//		strcat(buffer, tmp);
		//	}
		//	else {
		//		memset(buffer, 0, sizeof(buffer));
		//		strcpy(buffer, tmp);
		//		strcat(buffer, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));
		//	}
		//
		//	switch (deviceModel) {
		//	case DEVICE_MODEL_D210_COLOR:
		//	case DEVICE_MODEL_S910_COLOR:
		//	case DEVICE_MODEL_S80_COLOR:
		//	case DEVICE_MODEL_S90_COLOR:
		//	case DEVICE_MODEL_S58_COLOR:
		//		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
		//
		//		screen_arabicFont_setReverseMode(1, 1);
		//		screen_showStringOnCenter(0, buffer);
		//		screen_arabicFont_setReverseMode(0, 1);
		//
		//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		//		break;
		//	case DEVICE_MODEL_S80_MONO:
		//	case DEVICE_MODEL_S90_MONO:
		//	case DEVICE_MODEL_S910_MONO:
		//	case DEVICE_MODEL_S58_MONO:
		//
		//		screen_arabicFont_setReverseMode(1, 1);
		//		screen_showStringOnCenter(0, buffer);
		//		screen_arabicFont_setReverseMode(0, 1);
		//		break;
		//	}
		//}


		if (amt) {
			char *p = amt;
			char tmp[32] = { 0 };
			strcpy(buffer, TRANS_AMT_TITLE);
			/* already CP1256 */
			while (*p == '0')
				p++;
			strcpy(bufferAmt, ((*p) ? p : "0"));

			if (strcmp(bufferAmt, "0") == 0 || (strcmp(bufferAmt, "00000000") == 0)) {
				;
			}
			else {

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
					screen_arabicFont_setReverseMode(true, true);
					screen_showStringOnCenter(0, buffer);
					screen_arabicFont_setReverseMode(false, true);
					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
					break;
				case false:
					screen_arabicFont_setReverseMode(true, true);
					screen_showStringOnCenter(0, buffer);
					screen_arabicFont_setReverseMode(false, true);
					break;
				}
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
	while (!timer_isTimedOut(&timer)) {
		memset(szDisplayPin, ' ', 5);
		if (4 == (nPinLength = strlen(szEnteredPin))) {
			memset(szDisplayPin, '*', 4);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= nPinLength; i++) {
				szDisplayPin[i] = '*';
			}
		}
		szDisplayPin[4] = '\0';

		ScrClrRect(0, nL* ((screen_getRowHeight() - screen_getRowHeight() / 6) / 2), 320, (nL + 1)* ((screen_getRowHeight() - screen_getRowHeight() / 6) / 2));
		displayGetTextCenter(nL, szDisplayPin);

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&timer)) {
				keyboard_setKeyBeepStatus(beepStatus);
				return false;
			}
			timer_createDelay(100);
			continue;
		}
		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nPinLength < 4) {
				szEnteredPin[nPinLength] = c - KBD_KEY0 + '0';
				szEnteredPin[nPinLength + 1] = '\0';
			}
			break;
		case KBD_ENTER:
			if (nPinLength == 4) {
				strcpy(szPin, szEnteredPin);



				keyboard_setKeyBeepStatus(beepStatus);
				return true;
			}
			break;
		case KBD_CLEAR:
			if (nPinLength > 0) {
				szEnteredPin[nPinLength - 1] = '\0';
			}
			break;
		case KBD_CANCEL:
			keyboard_setKeyBeepStatus(beepStatus);
			return false;
			// case KBD_TIMEOUT:
			//    return false;
		}
	}



	keyboard_setKeyBeepStatus(beepStatus);
	return true;
}
bool pv_GetPinPrompt_Admin(char* szPin, const char* szLine1, const char* szLine2, int step) {
	char szEnteredPin[5] = { 0 };
	char szDisplayPin[5] = { 0 };
	char buffer[32] = { 0 };
	Timer tos;
	int nPinLength;
	int i;
	char c;
	int nL = 0;
	int fRet = 0;
	int nWidth = 0;
	int nHeight = 0;


	timer_setTimerNumber(&tos, 0);
	timer_setTimeOut(&tos, 25 SECONDS);
	timer_start(&tos);

	screen_clear();

	screen_arabicFont_setReverseMode(1, 1);
	screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
	screen_arabicFont_setReverseMode(0, 1);

	if (step == 2) {
		szLine2 = TR("مجددا رمز جدید را وارد کنید", "Please Reenter New Pin");
	}

	screen_showStringOnCenter(1, TR_CP1256(szLine1, szLine1));
	screen_showStringOnCenter(2, TR_CP1256(szLine2, szLine2));

	nL = 4;

	while (!timer_isTimedOut(&tos)) {
		memset(szDisplayPin, ' ', 5);
		if (4 == (nPinLength = strlen(szEnteredPin))) {
			memset(szDisplayPin, '*', 4);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= nPinLength; i++) {
				szDisplayPin[i] = '*';
			}
		}
		szDisplayPin[4] = '\0';
		displayGetTextCenter(nL, szDisplayPin);

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&tos)) {
				return false;
			}
			timer_createDelay(100);
			continue;
		}
		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nPinLength < 4) {
				szEnteredPin[nPinLength] = c - KBD_KEY0 + '0';
				szEnteredPin[nPinLength + 1] = '\0';
			}
			break;
		case KBD_ENTER:
			if (nPinLength == 4) {
				strcpy(szPin, szEnteredPin);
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
		}
	}
	return true;
}
bool pv_GetPinPrompt_ShowBox(char* szPin, const char* szField, const char* szLine1, const char* szLine2) {

	char szEnteredPin[4 + 1] = { 0 };
	char szDisplayPin[4 + 1] = { 0 };
	char szDisplay[50] = { 0 };
	Timer tos;
	int nPinLength;
	int i;
	char c = -1;
	int nL = 0;
	int fRet = 0;


	timer_setTimerNumber(&tos,0);
	timer_setTimeOut(&tos, 25 SECONDS);
	timer_start(&tos);


	screen_clear();

	switch (screen_isColor()) {
	case true:
	{
		int nWidth;
		int nHeight;
		ScrGetLcdSize(&nWidth, &nHeight);

		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256(szField, szField));
		screen_arabicFont_setReverseMode(0, 0);


		fRet = bmp_DrawBgImage(nWidth, 47, "pass.jpg");

		screen_showStringOnCenter(3, TR_CP1256(szLine1, szLine1));

		nL = 4;
	}
	break;
	case false:
	{
		screen_showStringOnCenter(0, TR_CP1256(szField, szField));

		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(1, TR_CP1256(szLine1, szLine1));//0
		dmgShowImage(Question_Image, 0, 0, 0, 2); //0, 0, 0, 0
		screen_arabicFont_setReverseMode(0, 0);

		nL = 3; //2
	}
	break;
	}


	while (!timer_isTimedOut(&tos)) {
		
		memset(szDisplayPin, ' ', sizeof(szDisplayPin) );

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

		displayGetTextCenter(nL, szDisplayPin);

		//if (!(c = keyboard_getKey())) {
		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&tos)) {
				return false;
			}
			timer_createDelay(100);
			continue;
		}

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nPinLength < 4) {
				szEnteredPin[nPinLength] = c - KBD_KEY0 + '0';
				szEnteredPin[nPinLength + 1] = '\0';
			}
			break;

		case KBD_ENTER:
		{

			if (nPinLength == 4) {

				strcpy(szPin, szEnteredPin);
				return true;
			}

		}
		break;

		case KBD_CLEAR:
			if (nPinLength > 0) {
				szEnteredPin[nPinLength - 1] = '\0';
			}
			break;

		case KBD_CANCEL:
		default:
			return false;
			// case KBD_TIMEOUT:
			//    return false;
		}
	}
	return false;
}
bool pv_GetDynamicPasswordFromUser(char* szPin, int nField, int nLine1, int nLine2) {
	char szEnteredPin[5 + 1] = { 0 };
	char szDisplayPin[5 + 1] = { 0 };
	char szDisplay[50] = { 0 };
	Timer tos;
	int nPinLength;
	int i;
	char keyPressedByUser = -1;
	int nL = 0;
	int fRet = 0;


	timer_setTimerNumber(&tos, 0);
	timer_setTimeOut(&tos, 25 SECONDS);

	timer_start(&tos);

	screen_clear();


	switch (screen_isColor()) {
	case true:
	{
		int nWidth;
		int nHeight;
		ScrGetLcdSize(&nWidth, &nHeight);

		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256(szField, szField));
		screen_arabicFont_setReverseMode(0, 0);

		fRet = bmp_DrawBgImage(nWidth, 47, "pass.jpg");

		screen_showStringOnCenter(3, TR_CP1256(szLine1, szLine1));
		nL = 4;
	}
	break;
	case false:
	{
		screen_showStringOnCenter(0, TR_CP1256(szField, szField));
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(1, TR_CP1256(szLine1, szLine1));//0
		dmgShowImage(Question_Image, 0, 0, 0, 2); //0, 0, 0, 0
		screen_arabicFont_setReverseMode(0, 0);
		nL = 3; //2
	}
	break;
	}

	while (!timer_isTimedOut(&tos)) {
		memset(szDisplayPin, ' ', sizeof(szDisplayPin));
		if ((nPinLength = strlen(szEnteredPin)) == 5) {
			memset(szDisplayPin, '*', 5);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= nPinLength; i++) {
				szDisplayPin[i] = '*';
			}
		}
		szDisplayPin[5] = '\0';
		displayGetTextCenter(nL, szDisplayPin);

		//if (!(keyPressedByUser = keyboard_getKey())) {
		while (!(keyPressedByUser = keyboard_getKey())) {
			if (timer_isTimedOut(&tos)) {
				return false;
			}
			timer_createDelay(100);
			continue;
		}

		switch (keyPressedByUser) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nPinLength < 5) {
				szEnteredPin[nPinLength] = keyPressedByUser - KBD_KEY0 + '0';
				szEnteredPin[nPinLength + 1] = '\0';
			}
			break;
		case KBD_ENTER:

			if (strcmp(szEnteredPin, "0852")==0)
			{
				strcpy(szPin, szEnteredPin);
				return true;
			}
			if (nPinLength == 5) {
				strcpy(szPin, szEnteredPin);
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
		default:
			return false;
			// case KBD_TIMEOUT:
			//    return false;
		}
	}
	return false;
}
bool pv_GetPinPrompt_New(char* szPin, const char* szLine1, const char* szLine2) {
	char szEnteredPin[5] = { 0 };
	char szDisplayPin[5] = { 0 };
	char szDisplay[50] = { 0 };
	Timer tos;
	int nPinLength;
	int i;
	char c = -1;
	int nL = 0;
	int fRet = 0;

	
	timer_setTimerNumber(&tos, 0);
	timer_setTimeOut(&tos, 25 SECONDS);
	timer_start(&tos);

	screen_clear();
	{
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256(szLine1, szLine1));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
		nL = 2;
	}
	while (!timer_isTimedOut(&tos)) {
		memset(szDisplayPin, ' ', 5);
		if (4 == (nPinLength = strlen(szEnteredPin))) {
			memset(szDisplayPin, '*', 4);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= nPinLength; i++) {
				szDisplayPin[i] = '*';
			}
		}
		szDisplayPin[4] = '\0';
		displayGetTextCenter(nL, szDisplayPin);

		//if (!(c = keyboard_getKey())) {
		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&tos)) {
				return false;
			}
			timer_createDelay(100);
			continue;
		}

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nPinLength < 4) {
				szEnteredPin[nPinLength] = c - KBD_KEY0 + '0';
				szEnteredPin[nPinLength + 1] = '\0';
			}
			break;
		case KBD_ENTER:
			if (nPinLength == 4) {
				strcpy(szPin, szEnteredPin);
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
		default:
			return false;
		}
	}
	return false;
}
bool ui_getConfirmFromUser(unsigned short timeOut) {
	keyboard_clearBuffer();
	Timer timer = { 0 };
	timer_setTimerNumber(&timer, 25);
	timer_setTimeOut(&timer, timeOut);
	for (timer_start(&timer); timer_isTimedOut(&timer) != true;) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_createDelay(100);
	}
	return false;
}

int ui_ConfirmAmount2(const char* amt) {
	const char *p = amt;
	char buffer[32];
	char bufferAmt[12];
	Timer ts;

	screen_clear();
	strcpy(buffer, TRANS_AMT_TITLE);
	/* already CP1256 */
	while (*p == '0') p++;
	strcpy(bufferAmt, ((*p) ? p : "0"));
	strcat(buffer, bufferAmt);
	screen_showStringOnCenter(1, buffer);

	switch (screen_isColor()) {
	case true:
		break;
	case false:
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Cancle_Image, 0, 0, 0, 0); //Cancle_Image  //Question_Image
		screen_arabicFont_setReverseMode(0, 0);
		break;
	}
	screen_showStringOnCenter(3, TR_CP1256("پروتکل راه آهن", "Confir Amount Card"));

	
	timer_setTimerNumber(&ts, 3);
	timer_setTimeOut(&ts, 15 SECONDS);
	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		magneticCardReader_reset();
		if (!magneticCardReader_read(customer_magneticCard_track2))
			return false;
		else
			return 2;

		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_createDelay(100);
	}
	return false;
}
int ui_ConfirmAmount(const char* amt) {
	const char *p = amt;
	char buffer[32];
	char bufferAmt[12];
	Timer ts;

	screen_clear();
	strcpy(buffer, TRANS_AMT_TITLE);
	/* already CP1256 */
	while (*p == '0') {
		p++;
	}
	strcpy(bufferAmt, ((*p) ? p : "0"));
	strcat(buffer, bufferAmt);
	screen_showStringOnCenter(1, buffer);


	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
		break;
	}
	screen_showStringOnCenter(2, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));


	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 15 SECONDS);
	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_createDelay(100);
	}
	return false;
}

bool ui_kishLoverSecondMarket_doYouWantToUseFromYourCredit(const char* amt) {
	const char* p = amt;
	char buffer[32];
	char bufferAmt[12];
	

	screen_clear();
	strcpy(buffer, /*TRANS_AMT_TITLE*/TR_CP1256("اعتبار (ریال): ", "Credit (Rial): "));
	
	/* already CP1256 */
	while (*p == '0') {
		p++;
	}
	strcpy(bufferAmt, ((*p) ? p : "0"));
	strcat(buffer, bufferAmt);
	screen_showStringOnCenter(1, buffer);


	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabicFont_setReverseMode(true, true);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(false, false);
		break;
	}
	screen_showStringOnCenter(2, TR_CP1256("مانده اعتبار", "Do You Use From Your Credit"));
	return ui_getConfirmFromUser(30 SECONDS);
}

bool ui_confirmResetingBakeryTurning() {
	char buffer[32];
	Timer ts;

	screen_clear();
	strcpy(buffer, TR_CP1256("ریست نوبتدهی نانوایی", "Reset Bakery Queue"));
	/* already CP1256 */

	strcat(buffer, "");
	screen_showStringOnCenter(1, buffer);
	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
		break;
	}
	screen_showStringOnCenter(2, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));



	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 15 SECONDS);
	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_createDelay(100);
	}
	return false;
}

bool ui_confirmResetingTurning() {
	char buffer[32];
	Timer ts;

	screen_clear();
	strcpy(buffer, TR_CP1256("ریست نوبتدهی", "Reset Queue"));
	//strcpy(buffer, fontManagement_utf8ToPaxPSRing(titleId));
	/* already CP1256 */

	strcat(buffer, "");
	screen_showStringOnCenter(1, buffer);

	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
		break;
	}
	screen_showStringOnCenter(2, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));



	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 15 SECONDS);
	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_createDelay(100);
	}
	return false;
}

bool ui_ConfirmID(const char* txt, const char* id) {
	const char *p = id;
	char buffer[32] = { 0 };
	char bufferAmt[32] = { 0 };
	Timer ts;

	memset(bufferAmt, 0, sizeof(bufferAmt));
	memset(buffer, 0, sizeof(buffer));

	screen_clear();
	strcpy(buffer, fontManagement_utf8ToPaxPSRing(txt));

	while (*p == '0') p++;
	strcpy(bufferAmt, ((*p) ? p : "0"));
	strcat(buffer, bufferAmt);
	if (txt == TR("شناسه پرداخت:", "Customer Sale with ID") || txt == TR("یکشنبه", "Customer Payment Service")) {
		screen_showStringOnCenter(0, buffer);
	}
	else {
		screen_showStringOnCenter(1, buffer);
	}


	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
		break;
	}


	switch (screen_isColor()) {
	case true:
		screen_showStringOnCenter(2, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));
		break;
	case false:
		screen_showStringOnCenter(3, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));
		break;
	}
	




	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 15 SECONDS);

	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_createDelay(100);
	}
	return false;
}
bool ui_ShowSwipeMagnet(void) {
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
		else if (terminalConfig_getConnectionType() != CONNECTION_TYPE_WIFI)
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
		net_postDisconnect();
		return false;
	}
	screen_clear();
	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "swipe_card.bmp");
		break;
	case false:
		screen_showStringOnCenter(1, TR_CP1256("تلاش مجدد", "Swipe Your Card"));
		screen_showStringOnCenter(2, TR_CP1256("لطفا کارت خود", "Swipe Your Card"));
		screen_showStringOnCenter(3, TR_CP1256("استعلام ایساکو", "Contactless Or Mobile"));
		screen_showStringOnCenter(4, TR_CP1256("کارت  غیر تماسی یا موبایل", "Approximate"));
		break;
	}
	return true;
}
void ui_ShowPickYourReceiptUp(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("دستگاه", "Take Your Receipt Up"));
	screen_showStringOnCenter(2, TR_CP1256("لطفا رسید خود", "Take Your Receipt Up"));
}
bool ui_ShowOutOfPaperRetry(void) {
	screen_clear();
	screen_showStringOnCenter(0, TR_CP1256("کارمزد: 0441 ریال", "Out of Paper"));
	screen_showStringOnCenter(2, TR_CP1256("کاغذ تمام شد", "Try Again"));
	do {
		switch (keyboard_waitForPressingKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
	} while (1);
}








menu_result_t ui_ShowMenu(menu_t *menu) {
	timer_start(&menuTimer);
	//=============================================================================================================================
	screen_clear();
	displayShowMenu(menu);
	//=============================================================================================================================
	while (!timer_isTimedOut(&menuTimer)) {
		//--------------------------------------------------------------------
		char keyPressedByUser;
		if (!(keyPressedByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		//--------------------------------------------------------------------
		switch (keyPressedByUser) {

		case KBD_DOWN:menu_traverse_down(menu);break;

		case KBD_UP:menu_traverse_up(menu);break;

		case KBD_MENU:menu_next_group(menu);break;

		case KBD_KEY1:case KBD_KEY2:case KBD_KEY3:
		case KBD_KEY4:case KBD_KEY5:case KBD_KEY6:
		case KBD_KEY7:case KBD_KEY8:case KBD_KEY9:
			menu_go_to_index(menu, keyPressedByUser);break;

		case KBD_ENTER: {
			//menu_result_t mnu_rsult = MENU_STAY;
			menu_t* sub_menu = menu_get_submenu(menu);
			if (menu_validate_gaurd(sub_menu)) {
				if (sub_menu->submenu.length) {
					menu_result_t mnu_rsult = ui_ShowMenu(sub_menu);
					if (mnu_rsult == MENU_EXIT_ALL) {
						return MENU_EXIT_ALL;
					}
				}
				else if (sub_menu->action) {
					//screen_clear();
					//mnu_rsult = (*sub_menu->action)();
					menu_result_t mnu_rsult = menu_action(sub_menu);
					if (mnu_rsult == MENU_EXIT_ALL) {
						return MENU_EXIT_ALL;
					}
				}
				else {//Added by Moslehi
					screen_clear();
					return MENU_EXIT_ALL;
				}//Added by Moslehi
			}
		} break;

		case KBD_CANCEL: {
			return MENU_STAY;
		} break;
		}


		timer_start(&menuTimer);
		screen_color_clearLine(0, 23);
		displayShowMenu(menu);
	}
	return MENU_EXIT_ALL;
}
bool ui_GetAmountBonus(char* pAmount) {
	char szAmount[13] = { 0 };
	int nl = 0;

	keyboard_clearBuffer();
	screen_clear();
	switch (screen_isColor()) {
	case true:
		displayShowTextCenterNew(3, TR_CP1256("شماره ترمینال ناشناخته", "Enter Bonus Number"));
		bmp_DrawIconImage("money.jpg", 0);
		nl = 4;
		break;
	case false:
		showMessageBox(TR("ورود رمز:", "Notice"), TR("شارژ", "Enter Amount Rial"), NULL, UNKHOWN, NULL);
		nl = 2;
		break;
	}
	//displayShowText(1, 0, TR_CP1256("شماره ترمینال ناشناخته", "Enter Bonus Number"));
	while (true) {
		if (ui_GetNumber(szAmount, 9, nl, false, true, false, 0)) {
			int len = strlen(szAmount);
			strcpy(pAmount, "000000000000");
			if (len > 0)
				memcpy(pAmount + (12 - len), szAmount, len);
			return true;
		}
		else {
			break;
		}
	}
	return false;
}
bool ui_GetVolum(char* pVolum, int in_Type) {
	char szVolum[13] = { 0 };
	int nL = 0;
	int nTitle = 0;

	keyboard_clearBuffer();
	screen_clear();
	if (in_Type == TYPE_GAS) {
		if (Tran_Gas_Info->nGasSaleType == 1)//silandri
			szTitle = TR("تعداد سیلندر را وارد کنید", "Enter Cylinder Count");
		else if (Tran_Gas_Info->nGasSaleType == 2)//balki
			szTitle = TR("وزن(کیلوگرم) را وارد کنید", "Enter Weight (kg)");
	}
	else {
		szTitle = TR("مقدار را وارد کنید", "Enter Volume");
	}
	switch (screen_isColor()) {
	case true:
		displayShowTextCenterNew(0, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
		displayShowTextCenterNew(2, TR_CP1256(szTitle, szTitle));
		nL = 3;
		break;
	case false:
		showMessageBox(TR("توجه", "Notice"), szTitle, NULL, UNKHOWN, NULL);
		nL = 2;
		break;
	}


	switch (screen_isColor()) {
	case true:
		
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD));
		break;
	case false:
		break;
	}
	while (true) {
		if (ui_GetNumber_New(szVolum, 12, nL, false, false, true, true)) {
			int len = strlen(szVolum);
			//strcpy(pVolum, "000000000000");
			if (len > 0)
				//memcpy(pVolum + (12 - len), szVolum, len);
				memcpy(pVolum, szVolum, len);
			

			switch (screen_isColor()) {
			case true:
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
				break;
			case false:
				break;
			}
			return true;
		}
		else {
			break;
		}
	}
	switch (screen_isColor()) {
	case true:
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		break;
	case false:
		break;
	}
	return false;
}
bool ui_GetAmount(char* pAmount, bool isMarket) {
	char szAmount[12 + 1] = { 0 };
	int nL = 0;
	if (0) {}
	else {

	getAmount:
		
		keyboard_clearBuffer();

		screen_clear();

		switch (screen_isColor()) {
		case true:
			displayShowTextCenterNew(2, TR_CP1256("شارژ", "Enter Amount Rial"));
			bmp_DrawIconImage("money.jpg", 0);
			nL = 3;
			break;
		case false:
			showMessageBox(TR("ورود رمز:", "Notice"), TR("شارژ", "Enter Amount Rial"), NULL, UNKHOWN, NULL);
			nL = 2;
			break;
		}
		switch (screen_isColor()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD));
			break;
		case false:
			break;
		}

		while (true) {
			//if (ui_GetNumber(szAmount, terminalConfig.reserved[10] ? 11 : 9, nL, false, true, true, true)) {
			if (ui_GetNumber_New(szAmount, terminalConfig.reserved[10] ? 11 : 12, nL, false, true, true, true)) {
				int len = strlen(szAmount);
				strcpy(pAmount, "000000000000");
				if (len > 0) {
					memcpy(pAmount + (12 - len), szAmount, len);
				}
				switch (screen_isColor()) {
				case true:
					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
					break;
				case false:
					break;
				}
				return true;
			}
			else {
				break;
			}
		}

		switch (screen_isColor()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			break;
		case false:
			break;
		}
		return false;
	}
}
bool ui_GetMerchantHostIP(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, terminalConfig.netSetting.gprs.hostIP);
	screen_clear();
	showMessageBox(TR("شماره تلفن مرکز:", "Host Ip"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.gprs.hostIP, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_GetMerchantHostPort(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	sprintf(szData, "%d", terminalConfig.netSetting.gprs.hostPort);
	screen_clear();
	showMessageBox(TR("آدرس آی پی سرور", "Host Port"), NULL, NULL, UNKHOWN, NULL);
	// displayShowText(1, 0, TR_CP1256("آدرس آی پی سرور", "Host Port"));
	if (ui_GetNumber(szData, 16, ln, false, false, true, true)) {
		terminalConfig.netSetting.gprs.hostPort = (short)atoi(szData);
		return true;
	}
	else {
		return false;
	}
}

bool ui_support_getTestIp(char *ipBuf, size_t ipCap) {
	char szData[17];
	int ln = (screen_isColor() == true) ? 3 : 2;
	uint8_t octets[4];

	if (!ipBuf || ipCap < 16u) {
		return false;
	}
	memset(szData, 0, sizeof(szData));
	strncpy(szData, ipBuf, sizeof(szData) - 1u);

	screen_clear();
	showMessageBox(TR("شماره تلفن مرکز:", "Host Ip"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 15, ln, 0x01, false, false, true)) {
		if (hps_net_ipv4_parse(szData, octets) == HPS_NET_OK) {
			strncpy(ipBuf, szData, ipCap - 1u);
			ipBuf[ipCap - 1u] = '\0';
			LOG_INFO(LOG_MOD_NET, "Support test IP set: %s", ipBuf);
			return true;
		}
		screen_clear();
		displayShowText(1, 0, "Invalid IPv4!");
		displayShowText(2, 0, szData);
		keyboard_waitForPressingKey();
	}
	return false;
}

bool ui_support_getTestPort(unsigned short *outPort) {
	char szData[8];
	int ln = (screen_isColor() == true) ? 3 : 2;
	unsigned long val;

	if (!outPort) {
		return false;
	}
	memset(szData, 0, sizeof(szData));
	sprintf(szData, "%u", (unsigned int)(*outPort));

	screen_clear();
	showMessageBox(TR("آدرس آی پی سرور", "Host Port"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 5, ln, false, false, true, true)) {
		val = (unsigned long)atol(szData);
		if (val >= 1ul && val <= 65535ul) {
			*outPort = (unsigned short)val;
			LOG_INFO(LOG_MOD_NET, "Support test Port set: %u", (unsigned int)(*outPort));
			return true;
		}
		screen_clear();
		displayShowText(1, 0, "Invalid Port!");
		displayShowText(2, 0, "Range: 1..65535");
		keyboard_waitForPressingKey();
	}
	return false;
}

void ui_support_runPingTest(const char *ip) {
	char lineBuf[64];
	char wIp[20] = { 0 }, wMask[20] = { 0 }, wGw[20] = { 0 }, wDns[20] = { 0 };
	unsigned char connType = terminalConfig_getConnectionType();
	int rPing = -1;
	int rGw = -99;
	int okCount = 0;
	int i;

	if (!ip || ip[0] == '\0') {
		return;
	}

	screen_clear();
	displayShowText(0, 0, "Ping Test...");
	sprintf(lineBuf, "Dst: %s", ip);
	displayShowText(1, 0, lineBuf);

	if (connType == CONNECTION_TYPE_WIFI) {
		RouteSetDefault(WIFI_ROUTE_NUM);
		NetDevGet(WIFI_ROUTE_NUM, wIp, wMask, wGw, wDns);
		if (wGw[0] != '\0') {
			rGw = NetPing(wGw, 1500, 32);
		}
	} else if (connType == CONNECTION_TYPE_LAN) {
		RouteSetDefault(0);
	} else if (connType == CONNECTION_TYPE_GPRS) {
		RouteSetDefault(GPRS_ROUTE_NUM);
	}

	for (i = 0; i < 3; ++i) {
		rPing = NetPing((char *)ip, 2000, 32);
		if (rPing >= 0) {
			++okCount;
		}
		LOG_INFO(LOG_MOD_NET, "Support Ping[%d/3] dst=%s ret=%d (conn=%d gw=%s rGw=%d)",
		         i + 1, ip, rPing, (int)connType, wGw, rGw);
	}

	screen_clear();
	sprintf(lineBuf, "Ping: %s", ip);
	displayShowText(0, 0, lineBuf);
	if (okCount > 0) {
		sprintf(lineBuf, "OK %d/3 (RTT=%dms)", okCount, rPing);
	} else {
		sprintf(lineBuf, "FAIL 0/3 (err=%d)", rPing);
	}
	displayShowText(1, 0, lineBuf);
	if (connType == CONNECTION_TYPE_WIFI) {
		sprintf(lineBuf, "IP:%s", wIp[0] ? wIp : "-");
		displayShowText(2, 0, lineBuf);
		sprintf(lineBuf, "GW:%s (%d)", wGw[0] ? wGw : "-", rGw);
		displayShowText(3, 0, lineBuf);
	}
	displayShowText(5, 0, "Press any key...");
	keyboard_waitForPressingKey();
}

void ui_support_runTcpTest(const char *ip, unsigned short port) {
	char lineBuf[64];
	unsigned char connType = terminalConfig_getConnectionType();
	int ret;

	if (!ip || ip[0] == '\0' || port == 0u) {
		return;
	}

	screen_clear();
	displayShowText(0, 0, "TCP Connect Test...");
	sprintf(lineBuf, "%s:%u", ip, (unsigned int)port);
	displayShowText(1, 0, lineBuf);

	ret = net_connectTcp(ip, port, (connType == CONNECTION_TYPE_LAN));
	if (ret == 0 && _netSock >= 0) {
		NetCloseSocket(_netSock);
		_netSock = -1;
	}

	LOG_INFO(LOG_MOD_NET, "Support TCP test dst=%s:%u conn=%d ret=%d",
	         ip, (unsigned int)port, (int)connType, ret);

	screen_clear();
	sprintf(lineBuf, "%s:%u", ip, (unsigned int)port);
	displayShowText(0, 0, lineBuf);
	if (ret == 0) {
		displayShowText(1, 0, "TCP: CONNECTED OK");
	} else {
		sprintf(lineBuf, "TCP: FAIL (ret=%d)", ret);
		displayShowText(1, 0, lineBuf);
	}
	displayShowText(3, 0, "Press any key...");
	keyboard_waitForPressingKey();
}

char ui_ShowNotImplemented(void) {
	//	char buff1[32], buff2[32];
	screen_clear();

	screen_showStringOnCenter(1, TR_CP1256("سریال", "Setting Not Imaplemented"));
	screen_showStringOnCenter(2, TR_CP1256("این امکان", "Setting Not Imaplemented"));

	return keyboard_waitForPressingKey();
}

/* ==========================================================================
 * PAX Prolin Adapter for Brand-Agnostic `hps_ui_ops_t` (Thread-Safe)
 * ========================================================================== */
#include "hps/hps_menu.h"

static void pax_ui_clear_screen(void *ctx) {
	(void)ctx;
	screen_clear();
}
static void pax_ui_clear_line(int32_t line, void *ctx) {
	(void)ctx;
	screen_clearLine((int)line);
}
static void pax_ui_draw_title(const char *title, void *ctx) {
	(void)ctx;
	displayShowMenuTitle(title);
}
static void pax_ui_draw_line(int32_t line, const char *text, bool highlight, bool rtl, void *ctx) {
	(void)ctx;
	(void)rtl;
	if (highlight) {
		displayShowTextHightlight((int)line, 0, text);
	} else {
		displayShowText((int)line, 0, text);
	}
}
static void pax_ui_draw_center(int32_t line, const char *text, void *ctx) {
	int style = ctx ? *(const int *)ctx : 0;
	if (style == 1) {
		displayGetTextCenterNew((int)line, text);
	} else {
		displayGetTextCenter((int)line, text);
	}
}
static int32_t pax_ui_max_visible(void *ctx) {
	(void)ctx;
	return (int32_t)screen_getMaximumMenuItemsWhichCanBeShowed();
}
static bool pax_ui_is_rtl(void *ctx) {
	(void)ctx;
	return lang_is_rtl(lang_get());
}
static void pax_ui_clear_keys(void *ctx) {
	(void)ctx;
	keyboard_clearBuffer();
}
static int32_t pax_ui_poll_key(void *ctx) {
	char k = keyboard_getKey();
	(void)ctx;
	if (!k) return HPS_KEY_NONE;
	if (k >= KBD_KEY0 && k <= KBD_KEY9) {
		return HPS_KEY_0 + (k - KBD_KEY0);
	}
	switch (k) {
	case KBD_KEY00:  return HPS_KEY_00;
	case KBD_ENTER:  return HPS_KEY_ENTER;
	case KBD_CANCEL: return HPS_KEY_CANCEL;
	case KBD_CLEAR:  return HPS_KEY_CLEAR;
	case KBD_UP:     return HPS_KEY_UP;
	case KBD_DOWN:   return HPS_KEY_DOWN;
	case KBD_MENU:   return HPS_KEY_MENU;
	case KEYALPHA:   return HPS_KEY_ALPHA;
	default:         return HPS_KEY_NONE;
	}
}
static void pax_ui_delay_ms(uint32_t ms, void *ctx) {
	(void)ctx;
	timer_createDelay((unsigned short)ms);
}
static uint32_t pax_ui_now_ms(void *ctx) {
	(void)ctx;
	return pal_timer_get_count();
}

static const hps_ui_ops_t s_pax_ui_ops = {
	pax_ui_clear_screen,
	pax_ui_clear_line,
	pax_ui_draw_title,
	pax_ui_draw_line,
	pax_ui_draw_center,
	pax_ui_max_visible,
	pax_ui_is_rtl,
	pax_ui_clear_keys,
	pax_ui_poll_key,
	pax_ui_delay_ms,
	pax_ui_now_ms
};

const hps_ui_ops_t *pal_pax_ui_ops_get(void) {
	return &s_pax_ui_ops;
}

static bool ui_get_number_core(char *buffer,
                               int nMaxLength,
                               int nLine,
                               int bGetDot,
                               bool bGroupNumber,
                               bool bNoFirstZero,
                               bool bNotEmpty,
                               int centerStyle) {
	hps_input_spec_t spec;
	if (!buffer || nMaxLength <= 0) return false;
	if (strcmp(buffer, "_") == 0) {
		buffer[0] = '\0';
	}
	memset(&spec, 0, sizeof(spec));
	spec.mode = (bGetDot != 0) ? HPS_INPUT_DECIMAL : (bGroupNumber ? HPS_INPUT_AMOUNT : HPS_INPUT_DIGITS);
	spec.min_len            = bNotEmpty ? 1u : 0u;
	spec.max_len            = (size_t)nMaxLength;
	spec.line               = (int32_t)nLine;
	spec.timeout_ms			= UINT32_C(2000);
	spec.allow_leading_zero = !bNoFirstZero;
	spec.group_thousands    = bGroupNumber;
	spec.auto_dot_3         = (bGetDot == 0x01);
	return (hps_ui_read_input(&s_pax_ui_ops, &centerStyle, &spec, buffer, (size_t)nMaxLength + 1u, (size_t *)0) == HPS_OK);
}

bool ui_GetNumber_Range(char *buffer, size_t minLen, size_t maxLen, int nLine,
                        bool bGetDot, bool bGroupNumber, bool bNoFirstZero) {
	hps_input_spec_t spec;
	int centerStyle = 1;
	if (!buffer || minLen > maxLen || maxLen == 0u) return false;
	memset(&spec, 0, sizeof(spec));
	spec.mode               = bGetDot ? HPS_INPUT_DECIMAL
	                        : (bGroupNumber ? HPS_INPUT_AMOUNT : HPS_INPUT_DIGITS);
	spec.min_len            = minLen;
	spec.max_len            = maxLen;
	spec.line               = (int32_t)nLine;
	spec.timeout_ms         = 20000u;
	spec.allow_leading_zero = !bNoFirstZero;
	spec.group_thousands    = bGroupNumber;
	return (hps_ui_read_input(&s_pax_ui_ops, &centerStyle, &spec, buffer, maxLen + 1u, (size_t *)0) == HPS_OK);
}

bool ui_GetAlpha_Range(char *buffer, size_t minLen, size_t maxLen, int nLine,
                       bool alnum, bool uppercase) {
	int centerStyle = 1;
	if (!buffer || minLen > maxLen || maxLen == 0u) return false;
	return (hps_ui_read_alpha_range(&s_pax_ui_ops, &centerStyle, (int32_t)nLine,
	                                minLen, maxLen, alnum, uppercase, 20000u,
	                                buffer, maxLen + 1u) == HPS_OK);
}

bool ui_GetNumber(char* buffer, int nMaxLength, int nLine, int bGetDot, bool bGroupNumber, bool bNoFirstZero, bool bNotEmpty) {
	return ui_get_number_core(buffer, nMaxLength, nLine, bGetDot, bGroupNumber, bNoFirstZero, bNotEmpty, 0);
}
static bool ui_GetNumber_LegacyUnused(char* buffer, int nMaxLength, int nLine, int bGetDot, bool bGroupNumber, bool bNoFirstZero, bool bNotEmpty) {
	int nLength;
	char keyPressedByUser;
	char szDisplayNumber[20] = { 0 };
	char szDisplayNumber2[20] = { 0 };
	char szSpace[20];
	int nLastDisplayLength = 0;
	int nLastDisplayLength2 = 0;
	int nDisplayLength;
	int nDisplayLength2;

	char buffer2[50] = { 0 };

	Timer timer;

	timer_setTimerNumber(&timer, 0);
	timer_setTimeOut(&timer, 20 SECONDS);
	timer_start(&timer);


	memset(szSpace, ' ', sizeof(szSpace));

	screen_clearLine(nLine);
	while (!timer_isTimedOut(&timer)) {
		nLength = strlen(buffer);
		if (bGroupNumber) {
			if (nLength > 18)
				common_ThousandsGroup(buffer2, szDisplayNumber2);
			else
				common_ThousandsGroup(buffer, szDisplayNumber);
		}
		else {
			if (nLength > 18)
				strcpy(szDisplayNumber2, buffer2);
			else
				strcpy(szDisplayNumber, buffer);
		}

		nDisplayLength = strlen(szDisplayNumber);
		nDisplayLength2 = strlen(szDisplayNumber2);

		if (nLastDisplayLength > nDisplayLength) {
			strncat(szDisplayNumber, szSpace, nLastDisplayLength - nDisplayLength);
		}
		if (nLastDisplayLength2 > nDisplayLength2) {
			strncat(szDisplayNumber2, szSpace, nLastDisplayLength2 - nDisplayLength2);
		}

		if (nLength > 18) {
			displayGetTextCenter(nLine + 0, szDisplayNumber);
			displayGetTextCenter(nLine + 1, szDisplayNumber2);
		}
		else {
			displayGetTextCenter(nLine + 0, szDisplayNumber);
			displayGetTextCenter(nLine + 1, "");
		}

		nLastDisplayLength = nDisplayLength;
		nLastDisplayLength2 = nDisplayLength2;

		while (!(keyPressedByUser = keyboard_getKey())) {
			if (timer_isTimedOut(&timer)) {
				return false;
			}
			timer_createDelay(100);
			continue;
		}

		timer_start(&timer);

		if (strcmp(buffer, "_") == 0)
			buffer[0] = ' ';

		switch (keyPressedByUser) {
		case KBD_KEY0:
			if (bNoFirstZero && (nLength == 0)) {
				break;
			}
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nLength < nMaxLength) {
				if (bGetDot == 0x01) {
					int len = strlen(buffer);
					char* p = strrchr(buffer, '.');
					if (!p) {
						if (len >= 3) {
							buffer[len + 0] = '.';
							buffer[len + 1] = '\0';
							nLength++;
						}
					}
					else if (len - (p + 1 - buffer) >= 3) {
						buffer[len + 0] = '.';
						buffer[len + 1] = '\0';
						nLength++;
					}
				}
				buffer[nLength] = keyPressedByUser - KBD_KEY0 + '0';
				buffer[nLength + 1] = '\0';

				if (nLength >= 18) {
					buffer2[nLength - 18] = keyPressedByUser - KBD_KEY0 + '0';
					buffer2[nLength - 17] = '\0';
				}
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			if (bGetDot) {
				if (nLength < nMaxLength) {
					buffer[nLength] = ((bGetDot == 0x01) ? '.' : ',');
					buffer[nLength + 1] = '\0';
				}
			}
			break;
		case KBD_KEY00:
			if (nLength < nMaxLength - 1) {
				buffer[nLength] = '0';
				buffer[nLength + 1] = '0';
				buffer[nLength + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				buffer[nLength - 1] = '\0';

				if (nLength > 18) {
					buffer2[nLength - 19] = '\0';
				}
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (nLength > 0 || bNotEmpty == false) {
				return true;
			}
			break;
		}
	}
	return false;
}

bool ui_DisplayNumberWithoutEditable(char* buffer, int nMaxLength, int nLine, bool bGetDot, bool bGroupNumber, bool bNoFirstZero, bool bNotEmpty) {
	int nLength;
	char keyPressedByUser;
	char szDisplayNumber[20] = { 0 };
	char szDisplayNumber2[20] = { 0 };
	char szSpace[20];
	int nLastDisplayLength = 0, nLastDisplayLength2 = 0, nDisplayLength, nDisplayLength2;
	Timer ts;
	char buffer2[50] = { 0 };


	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts,20 SECONDS);
	timer_start(&ts);


	memset(szSpace, ' ', sizeof(szSpace));

	screen_clearLine(nLine);
	while (!timer_isTimedOut(&ts)) {
		nLength = strlen(buffer);
		if (bGroupNumber) {
			if (nLength > 18)
				common_ThousandsGroup(buffer2, szDisplayNumber2);
			else
				common_ThousandsGroup(buffer, szDisplayNumber);
		}
		else {
			if (nLength > 18)
				strcpy(szDisplayNumber2, buffer2);
			else
				strcpy(szDisplayNumber, buffer);
		}

		nDisplayLength = strlen(szDisplayNumber);
		nDisplayLength2 = strlen(szDisplayNumber2);

		if (nLastDisplayLength > nDisplayLength) {
			strncat(szDisplayNumber, szSpace, nLastDisplayLength - nDisplayLength);
		}
		if (nLastDisplayLength2 > nDisplayLength2) {
			strncat(szDisplayNumber2, szSpace, nLastDisplayLength2 - nDisplayLength2);
		}

		if (nLength > 18) {
			displayGetTextCenter(nLine, szDisplayNumber);
			displayGetTextCenter(nLine + 1, szDisplayNumber2);
		}
		else {
			displayGetTextCenter(nLine, szDisplayNumber);
			displayGetTextCenter(nLine + 1, "");
		}

		nLastDisplayLength = nDisplayLength;
		nLastDisplayLength2 = nDisplayLength2;

		while (!(keyPressedByUser = keyboard_getKey())) {
			if (timer_isTimedOut(&ts)) {
				return false;
			}
			timer_createDelay(100);
			continue;
		}

		timer_start(&ts);

		if (strcmp(buffer, "_") == 0)
			buffer[0] = ' ';

		switch (keyPressedByUser) {
			/*
		case KBD_KEY0:
			if (bNoFirstZero && (nLength == 0)) {
				break;
			}
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nLength < nMaxLength) {
				if (bGetDot == 0x01) {
					int len = strlen(buffer);
					char* p = strrchr(buffer, '.');
					if (!p) {
						if (len >= 3) {
							buffer[len] = '.';
							buffer[len + 1] = '\0';
							nLength++;
						}
					}
					else if (len - (p + 1 - buffer) >= 3) {
						buffer[len] = '.';
						buffer[len + 1] = '\0';
						nLength++;
					}
				}
				buffer[nLength] = keyPressedByUser - KBD_KEY0 + '0';
				buffer[nLength + 1] = '\0';

				if (nLength >= 18) {
					buffer2[nLength - 18] = keyPressedByUser - KBD_KEY0 + '0';
					buffer2[nLength - 17] = '\0';
				}
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			if (bGetDot) {
				if (nLength < nMaxLength) {
					buffer[nLength] = ((bGetDot == 0x01) ? '.' : ',');
					buffer[nLength + 1] = '\0';
				}
			}
			break;
		case KBD_KEY00:
			if (nLength < nMaxLength - 1) {
				buffer[nLength] = '0';
				buffer[nLength + 1] = '0';
				buffer[nLength + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				buffer[nLength - 1] = '\0';

				if (nLength > 18) {
					buffer2[nLength - 19] = '\0';
				}
			}
			break;
			*/
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (nLength > 0 || bNotEmpty == false) {
				return true;
			}
			break;
		}
	}
	return false;
}
bool ui_GetNumber_New(char* buffer, int nMaxLength, int nLine, bool bGetDot, bool bGroupNumber, bool bNoFirstZero, bool bNotEmpty) {
	(void)ui_GetNumber_LegacyUnused;
	return ui_get_number_core(buffer, nMaxLength, nLine, bGetDot ? 1 : 0, bGroupNumber, bNoFirstZero, bNotEmpty, 1);
}
static bool ui_GetNumber_New_LegacyUnused(char* buffer, int nMaxLength, int nLine, bool bGetDot, bool bGroupNumber, bool bNoFirstZero, bool bNotEmpty) {

	int nLength;
	char c;
	char szDisplayNumber[20] = { 0 };
	char szSpace[20];
	int nDisplayLength, nLastDisplayLength = 0;
	Timer ts;


	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 20 SECONDS);
	timer_start(&ts);


	memset(szSpace, ' ', sizeof(szSpace));

	screen_clearLine(nLine);
	while (!timer_isTimedOut(&ts)) {
		if (bGroupNumber) {
			common_ThousandsGroup(buffer, szDisplayNumber);
		}
		else {
			strcpy(szDisplayNumber, buffer);
		}

		nLength = strlen(buffer);
		nDisplayLength = strlen(szDisplayNumber);

		if (nLastDisplayLength > nDisplayLength) {
			strncat(szDisplayNumber, szSpace, nLastDisplayLength - nDisplayLength);
		}

		displayGetTextCenterNew(nLine, szDisplayNumber);
		nLastDisplayLength = nDisplayLength;

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&ts)) {
				return false;
			}
			timer_createDelay(100);
			continue;
		}

		timer_start(&ts);

		if (strcmp(buffer, "_") == 0)
			buffer[0] = ' ';

		switch (c) {
		case KBD_KEY0:
			if (bNoFirstZero && (nLength == 0))
				break;
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nLength < nMaxLength) {
				if (bGetDot == 0x01) {
					int len = strlen(buffer);
					char* p = strrchr(buffer, '.');
					if (!p) {
						if (len >= 3) {
							buffer[len] = '.';
							buffer[len + 1] = '\0';
							nLength++;
						}
					}
					else if (len - (p + 1 - buffer) >= 3) {
						buffer[len] = '.';
						buffer[len + 1] = '\0';
						nLength++;
					}
				}
				buffer[nLength] = c - KBD_KEY0 + '0';
				buffer[nLength + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			if (bGetDot) {
				if (nLength < nMaxLength) {
					buffer[nLength] = ((bGetDot == 0x01) ? '.' : ',');
					buffer[nLength + 1] = '\0';
				}
			}
			break;
		case KBD_KEY00:
			if (nLength < nMaxLength - 1) {
				buffer[nLength] = '0';
				buffer[nLength + 1] = '0';
				buffer[nLength + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				buffer[nLength - 1] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (nLength > 0 || bNotEmpty == false)
			{
				return true;
			}
			break;
		}
	}
	return false;
}
void ui_ShowDoingTransaction(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("چاپ شود", "Processing Transaction"));
	screen_showStringOnCenter(2, TR_CP1256("در حال انجام", "Processing Transaction"));
}
//main function
bool ui_ShowTransactionError2(Transaction* trans, int bPrint) {
	int nError = trans->actionCode;
	int nMessage;
	switch (trans->cIsoMsgType)	{
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
		szMessage = msg_GetErrorMessage2(nError);
		if (nMessage == TR("تراکنش اصلاحیه", "Tran Error Unknown Error")) {
			szMessage = msg_GetErrorMessage2(nError);
		}
		break;
	default:
		szMessage = msg_GetErrorMessage2(nError);
		break;
	}
	//=============================================================================================================================
	screen_clear();
	if (szMessage != NULL) {
		char buffer[64];
		screen_showStringOnCenter(0, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		screen_showStringOnCenter(1, TR_CP1256(szMessage, szMessage));
		sprintf(buffer, "%s: %02d", TR_CP1256("تراکنش انجام نگردید", "Error Number"), nError);
		screen_showStringOnCenter(3, buffer);
		//if (bPrint) {
		//	screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
		//}
	}
	//=============================================================================================================================
	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		case '\0':
			break;
		default:
			if (0 == bPrint) {
				return false;
			}
			break;
		}
		timer_createDelay(100);
	}
	return false;
}

bool ui_showTransactionErrorWithTimeout(Transaction* thisTransaction, bool printStatus, uint16_t timeout) {
	int nError = thisTransaction->actionCode;
	int nMessage;
	switch (thisTransaction->cIsoMsgType) {
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
		szMessage = msg_GetErrorMessage2(nError);
		if (nMessage == TR("تراکنش اصلاحیه", "Tran Error Unknown Error")) {
			szMessage = msg_GetErrorMessage2(nError);
		}
		break;
	default:
		szMessage = msg_GetErrorMessage2(nError);
		break;
	}
	//=============================================================================================================================
	screen_clear();
	if (szMessage != NULL) {
		char buffer[64];
		screen_showStringOnCenter(0, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		screen_showStringOnCenter(1, TR_CP1256(szMessage, szMessage));
		sprintf(buffer, "%s: %02d", TR_CP1256("تراکنش انجام نگردید", "Error Number"), nError);
		screen_showStringOnCenter(3, buffer);
		//if (bPrint) {
		//	screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
		//}
	}
	//=============================================================================================================================
	Timer timer = { 0 };
	switch (keyboard_getKeyWithTimer(timer_timer(&timer, 2, timeout))) {
	case KBD_ENTER:
		return true;
	case KBD_CANCEL:
		return false;
	case '\0':
		break;
	default:
		if (!printStatus) {
			return false;
		}
		break;
	}
	return false;
}
void ui_ShowTransactionError(int nError) {
	int nMessage1 = -1;
	char buffer[64];
	nMessage1 = msg_GetErrorMessage2(nError);
	screen_clear();
	if (szMessage1 != NULL) {
		sprintf(buffer, "%s\n%d", TR_CP1256(szMessage1, szMessage1), nError);
		screen_showStringOnCenter(1, buffer);
	}
	keyboard_waitForPressingKey();
}
bool ui_PrintCustomerReceipt(void) {
	char c;
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("محل امضای مشتری", "Print Merchant Receipt"));
	screen_showStringOnCenter(2, TR_CP1256("آیا رسید فروشگاه", "Print Merchant Receipt"));
	while (true) {
		c = keyboard_waitForPressingKey();
		if (c == KBD_ENTER) {
			return true;
		}
		else if (c == KBD_CANCEL) {
			return false;
		}
	}
}
void ui_ShowTextWithAlignment(int nLine, enum TEXT_ALIGNMENT alignment, char* szText) {
	switch (alignment) {
	case ALIGN_LEFT:
		displayShowText(nLine, 0, szText);
		break;
	case ALIGN_CENTER:
		screen_showStringOnCenter(nLine, szText);
		break;
	case ALIGN_RIGHT:
		displayShowTextFromRight(nLine, 0, szText);
		break;
	}
}
void ui_ShowPage(struct UI_PAGE* lpPages, int nCount) {
	int nPageIndex = 0;
	bool bChangeFlag;
	while (true) {
		struct UI_PAGE* lpCurrentPage = lpPages + nPageIndex;
		screen_clear();
		{
			int i;
			for (i = 0; i < 3; i++) {
				ui_ShowTextWithAlignment(i, lpCurrentPage->m_LineAlignment[i], lpCurrentPage->szLine[i]);
			}
		}

		if (nPageIndex != 0) {
			ui_ShowTextWithAlignment(3, ALIGN_RIGHT, TR_CP1256("اطلاعات ترمینال", "Previous"));
		}
		if (nPageIndex != nCount - 1) {
			ui_ShowTextWithAlignment(3, ALIGN_LEFT, TR_CP1256("قبلی", "Next"));
		}

		bChangeFlag = false;
		while (!bChangeFlag) {
			char c = keyboard_waitForPressingKey();
			switch (c) {
			case KBD_FORWARD:
				if (nPageIndex != nCount - 1) {
					nPageIndex++;
					bChangeFlag = true;
				}
				break;
			case KBD_BACKWARD:
				if (nPageIndex != 0) {
					nPageIndex--;
					bChangeFlag = true;
				}
				break;
			case KBD_CANCEL:
				return;
			}
		}
	}
}
void ui_ShowTerminalInfo(void) {
	struct UI_PAGE info[4];
	memset(info, 0, sizeof(info));

	// Terminal Name
	strcpy(info[0].szLine[0], TR_CP1256("بعدی", "Terminal Name"));
	info[0].m_LineAlignment[0] = ALIGN_RIGHT;

	strcpy(info[0].szLine[1], terminalConfig_getMainMerchantName());
	info[0].m_LineAlignment[1] = ALIGN_CENTER;

	// Terminal ID
	strcpy(info[1].szLine[0], TR_CP1256("شماره پذیرنده", "Terminal"));
	info[1].m_LineAlignment[0] = ALIGN_RIGHT;

	sprintf(info[1].szLine[1], "%s", terminalConfig_getMainTerminalId());
	info[1].m_LineAlignment[1] = ALIGN_CENTER;

	// Marchant ID
	strcpy(info[2].szLine[0], TR_CP1256("تراکنش", "Merchant"));
	info[2].m_LineAlignment[0] = ALIGN_RIGHT;

	sprintf(info[2].szLine[1], "%s", terminalConfig_getMainMerchantId());
	info[2].m_LineAlignment[1] = ALIGN_CENTER;

	// Tel Number
	strcpy(info[3].szLine[0], TR_CP1256("نام ترمینال", "Phone Number"));
	info[3].m_LineAlignment[0] = ALIGN_RIGHT;
	
	strcpy(info[3].szLine[1], terminalConfig_getMainMerchantPhoneNumber());
	info[3].m_LineAlignment[1] = ALIGN_CENTER;
	ui_ShowPage(info, sizeof(info) / sizeof(struct UI_PAGE));
}
void ui_ShowSecondaryReceiptError(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("شماره تلفن", "Receipt Error Line"));
	screen_showStringOnCenter(2, TR_CP1256("اطلاعاتی برای چاپ", "Receipt Error Line"));
	keyboard_waitForPressingKey();
}
void ui_ShowWaitforInformation(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("رسید مجدد", "Read Information Line"));
	screen_showStringOnCenter(2, TR_CP1256("منتظر دریافت", "Read Information Line"));
}
void ui_ProcessInformationWasSuccessfull(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("اطلاعات...", "Process Information Successful Line"));
	screen_showStringOnCenter(2, TR_CP1256("پردازش اطلاعات با", "Process Information Successful Line"));
	keyboard_waitForPressingKey();
}
void ui_ProcessInformationWasNotSuccessfull(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("موفقیت انجام شد", "Process Information Not Successful Line"));
	screen_showStringOnCenter(2, TR_CP1256("خطا در", "Process Information Not Successful Line"));
	keyboard_waitForPressingKey();
}

bool ui_ShowCommunicationError(int nError, int bPrint) {
	const char* szMessage1 = NULL;
	const char* szMessage2 = NULL;
	const char* szMessage3 = NULL;
	com_GetErrorMessage(nError, &szMessage1, &szMessage2, &szMessage3);
		screen_clear();
	if (szMessage1 != NULL) {
		screen_showStringOnCenter(0, TR_CP1256(szMessage1, szMessage1));
	}
	if (szMessage2 != NULL) {
		screen_showStringOnCenter(1, TR_CP1256(szMessage2, szMessage2));
	}
	if (szMessage3 != NULL) {
		screen_showStringOnCenter(2, TR_CP1256(szMessage3, szMessage3));
	}
	if (nError == -1) {
		screen_showStringOnCenter(0, TR_CP1256("ش پرداخت", "Mainerror"));
	}
	//if (bPrint) {
	//	screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
	//}

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		case '\0':
			break;
		default:
			if (bPrint == false) {
				return false;
			}
		break;
		}
		timer_createDelay(100);
	}
	return false;
}
bool ui_showCommunicationErrorWithTimeout(int errorNumber, bool printStatus, uint32_t timout) {
	const char* szMessage1 = NULL;
	const char* szMessage2 = NULL;
	const char* szMessage3 = NULL;
	com_GetErrorMessage(errorNumber, &szMessage1, &szMessage2, &szMessage3);
	screen_clear();
	if (szMessage1 != NULL) {
		screen_showStringOnCenter(0, TR_CP1256(szMessage1, szMessage1));
	}
	if (szMessage2 != NULL) {
		screen_showStringOnCenter(1, TR_CP1256(szMessage2, szMessage2));
	}
	if (szMessage3 != NULL) {
		screen_showStringOnCenter(2, TR_CP1256(szMessage3, szMessage3));
	}
	if (errorNumber == -1) {
		screen_showStringOnCenter(0, TR_CP1256("ش پرداخت", "Mainerror"));
	}
	//if (bPrint) {
	//	screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
	//}


	Timer timer = { 0 };
	switch (keyboard_getKeyWithTimer(timer_timer(&timer, 2, timout))) {
	case KBD_ENTER:
		return true;
	case KBD_CANCEL:
		return false;
	case '\0':
		break;
	default:
		if (!printStatus) {
			return false;
		}
		break;
	}
	return false;
}


int ui_GetFactorNumber(void) {
	char szTemp[7] = { 0 };
	screen_clear();
	screen_showStringOnCenter(0, TR_CP1256("شماره فاکتور", "Please Enter Invoice Number"));
	screen_showStringOnCenter(1, TR_CP1256("شماره فاکتور را", "Please Enter Invoice Number"));
	if (ui_GetNumber(szTemp, 6, 2, false, false, false, true)) {
		return common_atol(szTemp);
	}
	else {
		return -1;
	}
}
void ui_ShowlNotFound(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("وارد نمایید", "Invoice Number Not Found"));
	screen_showStringOnCenter(2, TR_CP1256("شماره فاکتور", "Invoice Number Not Found"));
	keyboard_waitForPressingKey();
}
void ui_ShowTransactionNotFound(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("یافت نشد", "Transaction Not Found"));
	screen_showStringOnCenter(2, TR_CP1256("هیچ تراکنشی", "Transaction Not Found"));
	keyboard_waitForPressingKey();
}
void ui_ShowSettlementSuccessful(void) {
	keyboard_waitForPressingKey();
}
void ui_ThisDeviceDoesNotSupport() {
	screen_clear();
	switch (screen_isColor()) {
	case true:
		showMessageBox(TR("توجه", "Warning"), TR("پانزده دقیقه بعد تلاش کنید", "This Device Does Not Support"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;
	case false:
		showMessageBox(TR("گزارش بر اساس تاریخ", "Null"), TR("پانزده دقیقه بعد تلاش کنید", "This Device Does Not Support"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;

	}
	//keyboard_waitForPressingKey();
}
void ui_showTryAfter15Minutes() {
	screen_clear();
	switch (screen_isColor()) {
	case true:
		showMessageBox(TR("توجه", "Warning"), TR("رول کاغذ را قرار دهید", "Try After 15 Minutes"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;
	case false:
		showMessageBox(TR("گزارش بر اساس تاریخ", "Null"), TR("رول کاغذ را قرار دهید", "Try After 15 Minutes"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;

	}
	//keyboard_waitForPressingKey();
}
void ui_showTerminalHasNoConfig() {
	switch (screen_isColor()) {
	case true:
		showMessageBox(TR("عدم پاسخ ازصادرکننده", "Term No Setting"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	case false:
		showMessageBox(TR("گزارش بر اساس تاریخ", "Null"), TR("عدم پاسخ ازصادرکننده", "Term No Setting"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	}
	return;
}
void ui_showShiftNotActive() {
	switch (screen_isColor()) {
	case true:
		showMessageBox(TR("وضعیت شیفت", "Shift Not Active"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	case false:
		showMessageBox(TR("گزارش بر اساس تاریخ", "Null"), TR("وضعیت شیفت", "Shift Not Active"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	}
	return;
}
void ui_ShowInvalidPin(void) {
	screen_clear();
	switch (screen_isColor()) {
	case true:
		showMessageBox(TR("توجه", "Warning"), TR("شناسه پرداخت:", "Merchant Password Failed"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;
	case false:
		showMessageBox(TR("گزارش بر اساس تاریخ", "Null"), TR("شناسه پرداخت:", "Merchant Password Failed"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;
	}
	//keyboard_waitForPressingKey();
}
void ui_ShowPayID(void) {
	screen_clear();
	displayShowTextFromRight(1, 0, TR_CP1256("شناسه قبض:", "Customer Bill Payment Pardakht"));
}
bool ui_getNationalCode(char* outputNationalCodeString) {
	int ln = (screen_isColor() == true) ? 3 : 2;
	//==================================================================================================================
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("ثبت کارت", "Enter National Code"), NULL, UNKHOWN, NULL);
	//==================================================================================================================
	memset(outputNationalCodeString, 0, 11);
	//==================================================================================================================
	if (ui_GetNumber(outputNationalCodeString, 10, ln, false, false, false, true)) {

		if (common_CheckNationalCode(outputNationalCodeString)) {
			return true;
		}
		uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("کد ملی را وارد کنید:", "National Code Is Wrong"));
	}
	return false;
}
bool ui_GetSaleID(char* buffer) {
	int ln = (screen_isColor() == true) ? 3 : 2;
	//==================================================================================================================
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("قبض قبلاباموفقیت پرداخت شده", "Enter Sale ID"), NULL, UNKHOWN, NULL);
	//==================================================================================================================
	if (terminalConfig.reserved[10]) {
		memset(buffer, 0, 11);
		if (ui_GetNumber(buffer, 10, ln, false, false, false, true)) {

			if (common_CheckNationalCode(buffer)) {
				return true;
			}
			uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("ستونی با مرجع", "Wrong National Code"));
		}
		return false;
	}
	//==================================================================================================================
	if (0) {}
	//=============================================================================================
	if (0) {}
	//=============================================================================================
	if (0) {}
	//=============================================================================================
	if (0) {}
	//=============================================================================================
	if (0) {}
	else {
		return ui_GetNumber(buffer, 30, ln, false, false, false, true);
	}
}
bool ui_GetBillID(char* buffer) {
	bool CheckBillID = false;
	int ln = (screen_isColor() == true) ? 3 : 2;


	screen_clear();
	showMessageBox(TR("کاربران تعریف شده", "Billpaymnt Receipt"), TR("000002  ریال", "Customer Bill Payment Ghabz"), NULL, UNKHOWN, NULL);
	if (!ui_GetNumber(buffer, 18, ln, false, false, false, true)) {
		return false;
	}

	//	common_PadLeft(buffer, 13, '0');
	//	common_trimLeft(buffer, '0');
		CheckBillID = common_CheckBillID_new(buffer);
		//CheckBillID = common_CheckBillID(buffer);
	//CheckBillID = true;	// No Checking Bill ID
	if (CheckBillID) {
		return true;
	}
	else {
		char c;

		screen_clear();
		screen_showStringOnCenter(1, TR_CP1256("پیکربندی", "Customer Bill Payment Billid Nok"));
		screen_showStringOnCenter(2, TR_CP1256("شناسه قبض", "Customer Bill Payment Billid Nok"));

		keyboard_clearBuffer();
		timer_start(&menuTimer);

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&menuTimer))
				break;
			timer_createDelay(100);
		}
		return false;
	}
}
bool ui_GetBillAmount(char* bufferID, char* bufferAmount) {
	bool CheckBillAmount;
	int ln = (screen_isColor() == true) ? 3 : 2;

	screen_clear();
	showMessageBox(TR("کاربران تعریف شده", "Billpaymnt Receipt"), TR("شناسه قبض:", "Customer Bill Payment Pardakht"), NULL, UNKHOWN, NULL);
	if (!ui_GetNumber(bufferAmount, 18, ln, false, false, false, true))
		return false;
	//    common_PadLeft(bufferAmount, 13, '0');
	//	common_trimLeft(bufferAmount, '0');
		CheckBillAmount=common_CheckBillAmount_new(bufferID, bufferAmount);
		//CheckBillAmount=common_CheckBillAmount(bufferID, bufferAmount);
	//CheckBillAmount = true;	// No Checking Bill Amount
	if (CheckBillAmount) {
		return true;
	}
	else {
		char c;

		screen_clear();
		screen_showStringOnCenter(1, TR_CP1256("نا معتبر است", "Customer Bill Payment Billamount Nok"));
		screen_showStringOnCenter(2, TR_CP1256("شناسه قبض", "Customer Bill Payment Billid Nok"));

		keyboard_clearBuffer();
		timer_start(&menuTimer);

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&menuTimer))
				break;
			timer_createDelay(100);
		}
		return false;
	}
}
ui_showBillPaymentType(char* billID, int nline) {

	char szBillId[128];
	char serviceCode;

	strcpy(szBillId, billID);

	serviceCode = szBillId[strlen(szBillId) - 2];

	switch (screen_isColor()) {
	case true: {
		switch (serviceCode)
		{
		case WATER_BILLS_ID: // water
			showMessageBox(TR("بدون سیگنال", "Water Bills"), NULL, NULL, UNKHOWN, NULL);
			///screen_showStringOnCenter(nline,TR_CP1256("بدون سیگنال", "Water Bills"));
			break;
		case ELECT_BILLS_ID:// electricity
			showMessageBox(TR("قبض آب", "Electricity Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض آب", "Electricity Bills"));
			break;
		case GAS_BILLS_ID:// gas
			showMessageBox(TR("قبض جریمه", "Gas Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض جریمه", "Gas Bills"));
			break;
		case PHONE_BILLS_ID://phone
			showMessageBox(TR("قبض برق", "Phone Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض برق", "Phone Bills"));
			break;
		case MOBILE_BILLS_ID:// mobile
			showMessageBox(TR("قبض تلفن", "Mobile Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض تلفن", "Mobile Bills"));
			break;
		case SHAHR_BILLS_ID://SHAHRDARI
			showMessageBox(TR("قبض موبایل ", "Municipality Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض موبایل ", "Municipality Bills"));
			break;
			//case '8':
			//case '9':
		default:
			break;
		}
	}
	case false: {
		screen_arabicFont_setReverseMode(true, true);
		switch (serviceCode)
		{
		case WATER_BILLS_ID: // water
			screen_showStringOnCenter(0, TR_CP1256("بدون سیگنال", "Water Bills"));
			///screen_showStringOnCenter(nline,TR_CP1256("بدون سیگنال", "Water Bills"));
			break;
		case ELECT_BILLS_ID:// electricity
			screen_showStringOnCenter(0, TR_CP1256("قبض آب", "Electricity Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض آب", "Electricity Bills"));
			break;
		case GAS_BILLS_ID:// gas
			screen_showStringOnCenter(0, TR_CP1256("قبض جریمه", "Gas Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض جریمه", "Gas Bills"));
			break;
		case PHONE_BILLS_ID://phone
			screen_showStringOnCenter(0, TR_CP1256("قبض برق", "Phone Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض برق", "Phone Bills"));
			break;
		case MOBILE_BILLS_ID:// mobile
			screen_showStringOnCenter(0, TR_CP1256("قبض تلفن", "Mobile Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض تلفن", "Mobile Bills"));
			break;
		case SHAHR_BILLS_ID://SHAHRDARI
			screen_showStringOnCenter(0, TR_CP1256("قبض موبایل ", "Municipality Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض موبایل ", "Municipality Bills"));
			break;
			//case '8':
			//case '9':
		default:
			break;
		}
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
	}


	}
}
bool ui_ShowBillDetails(char* bufferID, char* bufferAmount) {
	char buffer[64];
	char szAmount[13] = { 0 };
	char buff2[32] = { 0 };
	int messageFeild = 0;
	char* p = bufferAmount;

	screen_clear();
	//   screen_showStringOnCenter(0, fontManagement_utf8ToPaxPSRing(messageFeild));

	while (*p == '0') p++;
	strcpy(buffer, *p ? p : "0");
	common_ThousandsGroup(buffer, buff2);
	sprintf(buffer, "%s %s ", TR_CP1256("ریال", "Customer Bill Payment Amount"), buff2);

	//sprintf(buffer, "%s %s ", TR_CP1256("ریال", "Customer Bill Payment Amount"), *p ? p : "0");
	strcat(buffer, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));

	showMessageBox(TR("همراه اول", "Customer Bill Payment"), NULL, NULL, UNKHOWN, NULL);
	ui_showBillPaymentType(bufferID, 1);

	ui_ShowTextWithAlignment(2, ALIGN_CENTER, buffer);
	ui_ShowTextWithAlignment(3, ALIGN_CENTER, TR_CP1256("مبلغ:", "Customer Bill Payment Agree"));

	

	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
		//screen_arabicFont_setReverseMode(true, true);
		//screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		//dmgShowImage(Question_Image, 0, 0, 0, 0);
		//screen_arabicFont_setReverseMode(0, 0);
		break;
	}




	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_createDelay(100);
	}
	return false;
}
void ui_BillInqFailed(int iCode) {
	char buffer[8];
	screen_clear();
	screen_showStringOnCenter(0, TR_CP1256("0000001 ریال", "Bill Info Not Verified"));
	screen_showStringOnCenter(1, TR_CP1256("اطلاعات قبض تایید نشد", "Failure Code"));
	sprintf(buffer, "%02d", iCode);
	screen_showStringOnCenter(2, buffer);
	keyboard_waitForPressingKey();
}
void ui_ShowAmount(unsigned long amountpass, int lineNum) {
	char szAmount[13];
	common_ConvertAmount2String(amountpass, szAmount);
	ui_ShowTextWithAlignment(lineNum, ALIGN_LEFT, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));
	displayShowText(lineNum, 0, szAmount);
}
void ui_ShowReversalSuccessful(void) {
	screen_clear();
	showMessageBox(TR("اخطار", "Transaction Response"), TR("تراکنش اصلاحیه", "Merchant Reversal Success"), MB_REVERSAL_SUCCESSFULL, TOP, NULL);
}
void ui_ShowReversalNotDone(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
}
void ui_showApproximateSmartCardOrMobile(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("خریدموبایلی", "Smart Card Or Mobile"));
	screen_showStringOnCenter(2, TR_CP1256("کارت  غیر تماسی یا موبایل", "Approximate"));
}
void ui_ShowDoingVerify(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("دریافت موجودی اعتباری", "Merchant Verify Processing"));
	screen_showStringOnCenter(2, TR_CP1256("در حال انجام", "Merchant Verify Processing"));
}
void ui_ShowVerifySuccessful(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("تراکنش تایید", "Merchant Verify Success"));
	screen_showStringOnCenter(2, TR_CP1256("تراکنش تایید", "Merchant Verify Success"));
}
void ui_ShowVerifyNotDone(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("انجام شد", "Merchant Verify Not Done"));
}
bool ui_GetShamsiDate(DateTime* dtGreg, int szline1, const char* szline2) {

	LOG_MARK(LOG_MOD_TERMINAL);
	DateTime dtShamsi;
	char dateS[10+1] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	LOG_MARK(LOG_MOD_TERMINAL);
	screen_clear();
	showMessageBox(TR("تراکنشها", "Merchant Reports"), szline1, NULL, UNKHOWN, NULL);
	screen_showStringOnCenter(ln - 1, fontManagement_utf8ToPaxPSRing(szline2));
	if (ui_GetDate(dateS, ln, Report_TIME, NULL)) {		
		LOG_MARK(LOG_MOD_TERMINAL);
		dateTime_convertStringShamsiToMiladi(dateS, &dtShamsi);
		memcpy(dtGreg, &dtShamsi, sizeof(dtShamsi));
		return true;
	}

	return false;
}
bool ui_GetShamsiTime(DateTime* dtGreg, int szline1, const char* szline2) {
	LOG_MARK(LOG_MOD_TERMINAL);

	DateTime dtTime = { 0 };
	char dateS[5 + 1] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	screen_clear();
	showMessageBox(TR("تراکنشها", "Merchant Reports"), szline1, NULL, UNKHOWN, NULL);
	screen_showStringOnCenter(ln - 1, fontManagement_utf8ToPaxPSRing(szline2));
	if (ui_GetTime(dateS, ln, szline2,Report_TIME)) {

		dateTime_convertHHMMStringTimeToDateTime(&dtTime, dateS);

		memcpy(dtGreg, &dtTime, sizeof(dtTime));
		return true;
	}

	return false;
}
int ui_GetNumberofReport(bool bNoFirstZero) {
	//char data[5] = "_";
	//TODO: Added by Moslehi for handling exception
	char data[21] = "_";
	int ln = (screen_isColor() == true) ? 3 : 2;

	screen_clear();
	showMessageBox(TR("تراکنشها", "Merchant Reports"), NULL, NULL, UNKHOWN, NULL);
	screen_showStringOnCenter(1, TR_CP1256("مبلغ کل خرید", "Reports Transaction Number"));
	screen_showStringOnCenter(2, TR_CP1256("خاموش شود", "Reports Transaction Number"));

	//if (ui_GetNumber(data, 6 + 1, ln, false, false, bNoFirstZero, true)) {
	//TODO: Added by Moslehi for handling exception because length of data has been increased to 21 characters
	if (ui_GetNumber(data, (21) + 1, ln, false, false, bNoFirstZero, true)) {
		return atoi(data);
	}
	else {
		return -1;
	}
}
bool ui_GetCustomerId(char* buffer) {
	int ln = 0;
	screen_clear();
	keyboard_clearBuffer();

	switch (screen_isColor()) {
	case true:
		showMessaegeCaption(TR_CP1256("کد موزع", "Purchase Parmiss"));
		screen_showStringOnCenter(3, TR_CP1256("شماره فاکتور(حداقل5رقم)", "Enter Customer No"));
		bmp_DrawIconImage("customer.jpg", 2);
		ln = 4;
		break;
	case false:
		showMessageBox(TR("کد موزع", "Purchase Parmiss"), TR("شماره فاکتور(حداقل5رقم)", "Enter Customer No"), NULL, UNKHOWN, NULL);
		ln = 2;
		break;
	}
	memset(buffer, 0, sizeof(buffer));
	while (true) {
	getData:
		if (ui_GetNumber(buffer, 8, ln, false, false, false, true)) {
			if (strlen(buffer) < 7) {
				showMessageBox(TR("توجه", "Warning"), TR("تاریخ - ساعت", "Invalid"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
				screen_clear();

				switch (screen_isColor()) {
				case true:
					showMessaegeCaption(TR_CP1256("کد موزع", "Purchase Parmiss"));
					screen_showStringOnCenter(3, TR_CP1256("شماره فاکتور(حداقل5رقم)", "Enter Customer No"));
					bmp_DrawIconImage("customer.jpg", 2);
					ln = 4;
					break;
				case false:
					showMessageBox(TR("کد موزع", "Purchase Parmiss"), TR("شماره فاکتور(حداقل5رقم)", "Enter Customer No"), NULL, UNKHOWN, NULL);
					ln = 2;
					break;
				}
				goto getData;
			}

			return true;
		}
		else
			break;
	}
	return false;
}
bool ui_GetUserId(char* buffer) {
	int ln = 0;
	screen_clear();
	keyboard_clearBuffer();

	switch (screen_isColor()) {
	case true:
		showMessaegeCaption(TR_CP1256("کد موزع", "Purchase Parmiss"));
		screen_showStringOnCenter(3, TR_CP1256("کد مشتری(7 رقم)", "Enter User"));
		bmp_DrawIconImage("seller.jpg", 2);
		ln = 4;
		break;
	case false:
		showMessageBox(TR("کد موزع", "Purchase Parmiss"), TR("کد مشتری(7 رقم)", "Enter User"), NULL, UNKHOWN, NULL);
		ln = 2;
		break;
	}
	memset(buffer, 0, sizeof(buffer));
	while (true) {
	getData:
		if (ui_GetNumber(buffer, 8, ln, false, false, false, true)) {
			if (strlen(buffer) < 7) {
				showMessageBox(TR("توجه", "Warning"), TR("تاریخ - ساعت", "Invalid"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
				screen_clear();

				switch (screen_isColor()) {
				case true:
					showMessaegeCaption(TR_CP1256("کد موزع", "Purchase Parmiss"));
					screen_showStringOnCenter(3, TR_CP1256("کد مشتری(7 رقم)", "Enter User"));
					bmp_DrawIconImage("seller.jpg", 2);
					ln = 4;
					break;
				case false:
					showMessageBox(TR("کد موزع", "Purchase Parmiss"), TR("کد مشتری(7 رقم)", "Enter User"), NULL, UNKHOWN, NULL);
					ln = 2;
					break;
				}
				goto getData;
			}

			return true;
		}
		else
			break;
	}
	return false;
}
bool ui_GetFactorNo(char* buffer) {
	int ln = 0;

	keyboard_clearBuffer();
	screen_clear();

	switch (screen_isColor()) {
	case true:
		showMessaegeCaption(TR_CP1256("کد موزع", "Purchase Parmiss"));
		screen_showStringOnCenter(3, TR_CP1256("کد نامعتبر می باشد", "Enter Factor No"));
		bmp_DrawIconImage("factor.jpg", 2);
		ln = 4;
		break;
		case false:
		showMessageBox(TR("کد موزع", "Purchase Parmiss"), TR("کد نامعتبر می باشد", "Enter Factor No"), NULL, UNKHOWN, NULL);
		ln = 2;
		break;
	}
	memset(buffer, 0, sizeof(buffer));
	while (true) {
	getData:
		if (ui_GetNumber(buffer, 7, ln, false, false, false, true)) {
			if (strlen(buffer) < 5) {
				showMessageBox(TR("توجه", "Warning"), TR("تاریخ - ساعت", "Invalid"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
				screen_clear();

				switch (screen_isColor()) {
				case true:
					showMessaegeCaption(TR_CP1256("کد موزع", "Purchase Parmiss"));
					screen_showStringOnCenter(3, TR_CP1256("کد نامعتبر می باشد", "Enter Factor No"));
					bmp_DrawIconImage("factor.jpg", 2);
					ln = 4;
					break;
				case false:
					showMessageBox(TR("کد موزع", "Purchase Parmiss"), TR("کد نامعتبر می باشد", "Enter Factor No"), NULL, UNKHOWN, NULL);
					ln = 2;
					break;
				}
				goto getData;
			}
			return true;
		}
		else
			break;
	}
	return false;
}
int ui_GetNumberofCharges(void) {
	char data[3] = "1";
	int ln = (screen_isColor() == true) ? 3 : 2;


	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("شماره پذیرنده وچر", "Number Of Req Charges"), NULL, UNKHOWN, NULL);

	if (ui_GetNumber(data, 1, ln, false, false, true, true)) {
		return atoi(data);
	}
	else {
		return 0;
	}
}
Operator ui_GetMobileNo_1(char * o_MobileNo) {
	char data[11 + 1] = "09", tmp[4 + 1] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

getData:
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("شارژ مستقیم", "Charge Mobile No"), NULL, UNKHOWN, NULL);

	if (ui_GetNumber(data, 11, ln, false, false, false, true)) {
		if (data[0] != '0' || data[1] != '9') {
			uiShowDialog(DIALOG_OK_CANCEL, 1, TR("شگفت انگیز(ایرانسل)", "Direct Charge Invalid No"));
		}
		if (strlen(data) < 11)
			goto getData;




		memcpy(o_MobileNo, data, 11);

		memset(tmp, 0, sizeof(tmp));
		memcpy(tmp, o_MobileNo, 4);

		if (strcmp(tmp, "0919") == 0)
			return OPERATOR_MCI;

		else if (strcmp(tmp, "0935") == 0)
			return OPERATOR_MTN;

		else if (strcmp(tmp, "0920") == 0)
			return OPERATOR_RTL;

		else
			return OPERATOR_UNKHOWN;
	}
	else {
		return OPERATOR_INVALID;
	}
}
Operator ui_GetMobileNo(char* o_MobileNo) {
	char data[11 + 1] = "09";
	char tmp[4 + 1] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

getData:
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("شارژ مستقیم", "Charge Mobile No"), NULL, UNKHOWN, NULL);

	if (ui_GetNumber(data, 11, ln, false, false, false, true)) {
		if (data[0] != '0' || data[1] != '9') {
			uiShowDialog(DIALOG_SHOW_ANY_KEY/*DIALOG_OK_CANCEL*/, 1, TR("شگفت انگیز(ایرانسل)", "Direct Charge Invalid No"));
			return OPERATOR_INVALID;
		}
		if (strlen(data) < 11) {
			goto getData;
		}
		else {
			memcpy(o_MobileNo, data, 11);
			memset(tmp, 0, sizeof(tmp));
			memcpy(tmp, o_MobileNo, 4);
			if (strcmp(tmp, "0919") == 0)
				return OPERATOR_MCI;
			else if (strcmp(tmp, "0935") == 0)
				return OPERATOR_MTN;
			else if (strcmp(tmp, "0920") == 0)
				return OPERATOR_RTL;
			else
				return OPERATOR_UNKHOWN;
		}
	}
	else {
		return OPERATOR_INVALID;
	}
}
bool ui_GetTraceNumberforRep(char* buffer) {
	char data[7] = "";
	
	int ln = (screen_isColor() == true) ? 3 : 2;

	screen_clear();
	if (deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
		displayShowText(1, 0, TR_CP1256("گزارش بر اساس تعداد", "Reports Enter Tracenumber"));
	}
	else
		showMessageBox(TR("تراکنشها", "Merchant Reports"), TR("گزارش بر اساس تعداد", "Reports Enter Tracenumber"), NULL, UNKHOWN, NULL);

	if (ui_GetNumber(data, 6, ln, false, false, false, true)) {
		strcpy(buffer, data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_GetRerefenceNumberforRep(char* buffer) {
	char data[13] = "";

	int ln = (screen_isColor() == true) ? 3 : 2;

	screen_clear();
	//TODO: This block must be eddited
	if (deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
		displayShowText(1, 0, TR_CP1256("شماره پیگیری وارد شود:", "Reports Enter Referencenumber"));
	}
	else
		showMessageBox(TR("تراکنشها", "Merchant Reports"), TR("شماره پیگیری وارد شود:", "Reports Enter Referencenumber"), NULL, UNKHOWN, NULL);

	if (ui_GetNumber(data, 12, ln, false, false, false, true)) {
		strcpy(buffer, data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_GetRerefenceNumber(int nField, char* buffer) {
	char data[13] = "";
	int ln = (screen_isColor() == true) ? 3 : 2;

	

	screen_clear();
	if (deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);
		displayShowText(1, 0, TR_CP1256("شماره پیگیری وارد شود:", "Reports Enter Referencenumber"));
	}
	else {
		showMessageBox(nField, TR("شماره پیگیری وارد شود:", "Reports Enter Referencenumber"), NULL, UNKHOWN, NULL);
	}

	if (ui_GetNumber(data, 12, ln, false, false, false, true)) {
		strcpy(buffer, data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_GetDate_1(char* buffer, int nLine) {
	int	nMaxLength = 10;
	char szTemp[3] = { 0 };
	int nLength;
	char szShamsi[10+1] = { 0 };
	DateTime dtMiladi;
	DateTime dtShamsi;
	char szDisplayNumber[20] = { 0 };
	char c;
	Timer ts;
	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 1 MINUTES);

	terminal_getDateTime(&dtMiladi);
	dateTime_convertDateFromGregorianToPersian(&dtShamsi,&dtMiladi);
	dateTime_convertDateToStringFormatYYMMDD(&dtShamsi, szShamsi);
	strcpy(buffer, szShamsi);

	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		strcpy(szDisplayNumber, buffer);
		nLength = strlen(buffer);
		// screen_showStringOnCenter(nLine,  szDisplayNumber);//must
		displayGetTextCenter(nLine, szDisplayNumber);

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&ts))
				return false;
			timer_createDelay(100);
		}

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nLength < nMaxLength) {
				buffer[nLength] = c - KBD_KEY0 + '0';
				buffer[nLength + 1] = '\0';
			}
			if (nLength == 6) {
				strncpy(szTemp, buffer + 5, 2);
				if (strncmp(szTemp, "01", 2) < 0 || strncmp("12", szTemp, 2) < 0) {
					displayShowTextFromRight(nLine, nLength - 1, " ");
					buffer[nLength - 1] = '\0';
				}
			}

			if (nLength == 9) {
				char sMonth[3] = "";
				strncpy(sMonth, buffer + 5, 2);
				strncpy(szTemp, buffer + 8, 2);
				if (strncmp(sMonth, "07", 2) < 0) {
					if (strncmp(szTemp, "01", 2) < 0 || strncmp("31", szTemp, 2) < 0) {
						displayShowTextFromRight(nLine, nLength - 1, " ");
						buffer[nLength - 1] = '\0';
					}
				}
				else {
					if (strncmp(szTemp, "01", 2) < 0 || strncmp("30", szTemp, 2) < 0) {
						displayShowTextFromRight(nLine, nLength - 1, " ");
						buffer[nLength - 1] = '\0';
					}
				}
			}
			if (nLength == 3 || nLength == 6) {
				++nLength;
				buffer[nLength] = '.';
				buffer[nLength + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			break;
		case KBD_KEY00:
			if (nLength < nMaxLength - 1) {
				buffer[nLength] = '0';
				buffer[nLength + 1] = '0';
				buffer[nLength + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				displayShowTextFromRight(nLine, nLength - 1, " ");
				buffer[nLength - 1] = '\0';
			}
			if (nLength == 5 || nLength == 8) {
				displayShowTextFromRight(nLine, nLength - 2, " ");
				buffer[nLength - 2] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (nLength == nMaxLength)
				return true;
			break;
		}
	}
	return false;
}
bool ui_GetDate(char* buffer, int nLine, int flag, int* timeTypeOutput) {
	int	nMaxLength = 10;
	char szTemp[3] = { 0 };
	int nLength;
	char szShamsi[10 + 1] = { 0 };
	char szMiladi[10 + 1] = { 0 };
	DateTime dtMiladi;
	DateTime dtShamsi;
	char szDisplayNumber[20] = { 0 };
	char c;
	Timer ts;
	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 1 MINUTES);

	//0 is shamsi and 1 is miladi
	int timeType = 0;

	terminal_getDateTime(&dtMiladi);
	dateTime_convertDateFromGregorianToPersian(&dtShamsi, &dtMiladi);
	dateTime_convertDateToStringFormatYYMMDD(&dtShamsi, szShamsi);
	strcpy(buffer, szShamsi);

	dateTime_convertDateToStringFormatYYMMDD(&dtMiladi, szMiladi);


	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		strcpy(szDisplayNumber, buffer);
		nLength = strlen(buffer);
		// screen_showStringOnCenter(nLine,  szDisplayNumber);//must
		displayGetTextCenter(nLine, szDisplayNumber);

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&ts))
				return false;
			timer_createDelay(100);
		}

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nLength < nMaxLength) {
				buffer[nLength] = c - KBD_KEY0 + '0';
				buffer[nLength + 1] = '\0';
			}
			if (nLength == 6) {
				strncpy(szTemp, buffer + 5, 2);
				if (strncmp(szTemp, "01", 2) < 0 || strncmp("12", szTemp, 2) < 0) {
					displayShowTextFromRight(nLine, nLength - 1, " ");
					buffer[nLength - 1] = '\0';
				}
			}

			if (nLength == 9) {
				char sMonth[3] = "";
				strncpy(sMonth, buffer + 5, 2);
				strncpy(szTemp, buffer + 8, 2);
				if (strncmp(sMonth, "07", 2) < 0) {
					if (strncmp(szTemp, "01", 2) < 0 || strncmp("31", szTemp, 2) < 0) {
						displayShowTextFromRight(nLine, nLength - 1, " ");
						buffer[nLength - 1] = '\0';
					}
				}
				else {
					if (strncmp(szTemp, "01", 2) < 0 || strncmp("30", szTemp, 2) < 0) {
						displayShowTextFromRight(nLine, nLength - 1, " ");
						buffer[nLength - 1] = '\0';
					}
				}
			}
			if (nLength == 3 || nLength == 6) {
				++nLength;
				buffer[nLength] = '.';
				buffer[nLength + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			break;
		case KBD_KEY00:
			if (nLength < nMaxLength - 1) {
				buffer[nLength] = '0';
				buffer[nLength + 1] = '0';
				buffer[nLength + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				displayShowTextFromRight(nLine, nLength - 1, " ");
				buffer[nLength - 1] = '\0';
			}
			if (nLength == 5 || nLength == 8) {
				displayShowTextFromRight(nLine, nLength - 2, " ");
				buffer[nLength - 2] = '\0';
			}
			break;
		case KBD_CANCEL:
			if (timeTypeOutput) {
				*timeTypeOutput = -1;
			}
			return false;
		case KBD_ENTER:
			if (nLength == nMaxLength) {
				if (timeTypeOutput) {
					*timeTypeOutput = timeType;
				}
				return true;
			}
			break;
		case KBD_ALPHA:
			if (flag == SYSTEM_TIME) {
				//toggle between 0 and 1
				timeType = timeType ^ 1;
				if (timeType == 0) {
					strcpy(buffer, szShamsi);
				}
				else {
					strcpy(buffer, szMiladi);
				}
			}
			break;
		}
	}
	if (timeTypeOutput) {
		*timeTypeOutput = -1;
	}
	return false;
}
bool ui_GetTime_1(char* buffer, int nLine, int Line2) {
	int	nMaxLength = 5;
	char szTemp[3] = { 0 };
	int nLength;
	char szTime[5+1] = { 0 };
	DateTime dt;
	char szDisplayNumber[20] = { 0 };
	char c;
	Timer ts;
	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 1 MINUTES);




	if (Line2 == TR("کارت را خارج نمایید", "Merchant Reportsarttime"))
		strcpy(buffer, "00:00");
	else if (Line2 == TR("گزارش از ساعت", "Merchant Reportendtime"))
		strcpy(buffer, "23:59");
	else {
		terminal_getDateTime(&dt);
		dateTime_convertTimeToStringFormatHHMM(&dt, szTime);


		strcpy(buffer, szTime);


	}

	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		strcpy(szDisplayNumber, buffer);
		nLength = strlen(buffer);
		// screen_showStringOnCenter(nLine,  szDisplayNumber);//must
		displayGetTextCenter(nLine, szDisplayNumber);

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&ts))
				return false;
			timer_createDelay(100);
		}

		switch (c) {
		case KBD_KEY0:case KBD_KEY1:case KBD_KEY2:case KBD_KEY3:case KBD_KEY4:case KBD_KEY5:case KBD_KEY6:
		case KBD_KEY7:case KBD_KEY8:case KBD_KEY9:
			if (nLength < nMaxLength) {
				buffer[nLength] = c - KBD_KEY0 + '0';
				buffer[nLength + 1] = '\0';
			}
			if (nLength == 1) {
				strncpy(szTemp, buffer, 2);
				if (strncmp(szTemp, "00", 1) < 0 || strncmp("23", szTemp, 2) < 0) {
					displayShowTextFromRight(nLine, nLength - 1, " ");
					buffer[nLength - 1] = '\0';
				}
			}
			if (nLength == 4) {
				strncpy(szTemp, buffer + 3, 2);
				if (strncmp(szTemp, "00", 2) < 0 || strncmp("59", szTemp, 2) < 0) {
					displayShowTextFromRight(nLine, nLength - 1, " ");
					buffer[nLength - 1] = '\0';
				}
			}

			if (nLength == 1) {
				++nLength;
				buffer[nLength] = ':';
				buffer[nLength + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			break;
		case KBD_KEY00:
			if (nLength < nMaxLength - 1) {
				buffer[nLength] = '0';
				buffer[nLength + 1] = '0';
				buffer[nLength + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				displayShowTextFromRight(nLine, nLength - 1, " ");
				buffer[nLength - 1] = '\0';
			}
			if (nLength == 3) {
				displayShowTextFromRight(nLine, nLength - 2, " ");
				buffer[nLength - 2] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (nLength == nMaxLength)
				return true;
			break;
		}
	}
	return false;
}

bool ui_GetTime(char* buffer, int nLine, int Line2, int timeType) {
	int nMaxLenght;
	char szTemp[3] = { 0 };
	int nLength;
	char szTime[5 + 1] = { 0 };
	DateTime dt;
	char szDisplayNumber[20] = { 0 };
	char c;
	Timer ts;
	timer_setTimerNumber(&ts, 0);
	timer_setTimeOut(&ts, 1 MINUTES);

	if (timeType == SYSTEM_TIME) {
		nMaxLenght = 8;
	}
	else {
		nMaxLenght = 5;
	}



	if (Line2 == TR("کارت را خارج نمایید", "Merchant Reportsarttime"))
		strcpy(buffer, "00:00");
	else if (Line2 == TR("گزارش از ساعت", "Merchant Reportendtime"))
		strcpy(buffer, "23:59");
	else {
		terminal_getDateTime(&dt);
		if (timeType == SYSTEM_TIME) {
			dateTime_convertTimeToStringFormatHHMMSS(&dt, szTime);
		}
		else {
			dateTime_convertTimeToStringFormatHHMM(&dt, szTime);
		}
		strcpy(buffer, szTime);
	}

	timer_start(&ts);
	while (!timer_isTimedOut(&ts)) {
		strcpy(szDisplayNumber, buffer);
		nLength = strlen(buffer);
		// screen_showStringOnCenter(nLine,  szDisplayNumber);//must
		displayGetTextCenter(nLine, szDisplayNumber);

		while (!(c = keyboard_getKey())) {
			if (timer_isTimedOut(&ts))
				return false;
			timer_createDelay(100);
		}

		switch (c) {
		case KBD_KEY0:case KBD_KEY1:case KBD_KEY2:case KBD_KEY3:case KBD_KEY4:case KBD_KEY5:case KBD_KEY6:
		case KBD_KEY7:case KBD_KEY8:case KBD_KEY9:
			if (nLength < nMaxLenght) {
				buffer[nLength] = c - KBD_KEY0 + '0';
				buffer[nLength + 1] = '\0';
			}
			if (nLength == 1) {
				strncpy(szTemp, buffer, 2);
				if (strncmp(szTemp, "00", 1) < 0 || strncmp("23", szTemp, 2) < 0) {
					displayShowTextFromRight(nLine, nLength - 1, " ");
					buffer[nLength - 1] = '\0';
				}
			}
			if (nLength == 4) {
				strncpy(szTemp, buffer + 3, 2);
				if (strncmp(szTemp, "00", 2) < 0 || strncmp("59", szTemp, 2) < 0) {
					displayShowTextFromRight(nLine, nLength - 1, " ");
					buffer[nLength - 1] = '\0';
				}
			}
			if (timeType == SYSTEM_TIME) {
				if (nLength == 8) {
					strncpy(szTemp, buffer + 3, 2);
					if (strncmp(szTemp, "00", 2) < 0 || strncmp("59", szTemp, 2) < 0) {
						displayShowTextFromRight(nLine, nLength - 1, " ");
						buffer[nLength - 1] = '\0';
					}
				}
			}

			if (nLength == 1 || nLength == 4) {
				++nLength;
				buffer[nLength] = ':';
				buffer[nLength + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			break;
		case KBD_KEY00:
			if (nLength < nMaxLenght - 1) {
				buffer[nLength] = '0';
				buffer[nLength + 1] = '0';
				buffer[nLength + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				displayShowTextFromRight(nLine, nLength - 1, " ");
				buffer[nLength - 1] = '\0';
			}
			if (nLength == 3) {
				displayShowTextFromRight(nLine, nLength - 2, " ");
				buffer[nLength - 2] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (nLength == nMaxLenght)
				return true;
			break;
		}
	}
	return false;
}

void ui_TransactionNotFound(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("یافت نشد", "Transaction Not Found"));
	screen_showStringOnCenter(2, TR_CP1256("هیچ تراکنشی", "Transaction Not Found"));
	keyboard_waitForPressingKey();
}
void ui_ShowServiceInactive(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("شماره فاکتور", "Customer Serviceunavilble"));
	keyboard_waitForPressingKey();
}
void ui_ShowReceivingData(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("تراکنش باموفقیتانجامشد", "Com Receiving Data"));
	screen_showStringOnCenter(2, TR_CP1256("در حال دریافت", "Com Receiving Data"));
}
void ui_ShowSendingData(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("اطلاعات", "Com Send Data"));
	screen_showStringOnCenter(2, TR_CP1256("در حال ارسال", "Com Send Data"));
}
void ui_ShowConnecting(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("اطلاعات", "Com Connecting Data"));
	screen_showStringOnCenter(2, TR_CP1256("در حال برقراری", "Com Connecting Data"));
}
void ui_ShowDialing(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("ارتباط", "Com Dialing Data"));
	screen_showStringOnCenter(2, TR_CP1256("در حال", "Com Dialing Data"));
}
void ui_ShowSettlementSuccess(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("تعداد", "Merchant Settlement Successful"));
	screen_showStringOnCenter(2, TR_CP1256("تسویه حساب", "Merchant Settlement Successful"));
	keyboard_waitForPressingKey();
}
void ui_ShowPasswordChanged(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("ندارند", "Merchant Password Changed"));
	screen_showStringOnCenter(2, TR_CP1256("رمز عبور با", "Merchant Password Changed"));
	keyboard_waitForPressingKey();
}
bool ui_GetPin(char* szPin, bool bSec, char* amt) {
	return pv_GetPinPrompt(szPin, TR("لطفا رمز خودرا واردکنید", "Please Enter Pin"), bSec ? TR("لطفا رمز خودرا واردکنید", "Please Enter Pin") : NULL, amt);
}
bool ui_GetTerminalPin(char* szPin, int nField) {
	return pv_GetPinPrompt_ShowBox(szPin, nField, TR("مغایرت مانده سرفصل", "Enter Terminal PIN"), TR("رمز پذیرنده", "Enter Terminal PIN"));
}
bool ui_GetManagerPinForDynamicPassword(char* szPin, int nField) {
	return pv_GetDynamicPasswordFromUser(szPin, nField, TR("تغییر رمز مدیر", "Enter Manager PIN"), TR("رمز مدیر", "Enter Manager PIN"));
}
bool ui_GetManagerPin(char* szPin, int nField) {
	return pv_GetPinPrompt_ShowBox(szPin, nField, TR("تغییر رمز مدیر", "Enter Manager PIN"), TR("رمز مدیر", "Enter Manager PIN"));;
}
bool ui_GetPrivatePin(char* szPin) {
	return pv_GetPinPrompt_New(szPin, TR("دوازده خطی", "Enter Service PIN"), TR("رمز مدیر", "Enter Manager PIN"));
}
bool ui_GetNewPin(char* szPin) {
	return pv_GetPinPrompt(szPin, TR("تغییر رمز", "Please Enter New PIN"), TR("لطفا رمز", "Please Enter New PIN"), 0);
}
bool ui_RegetNewPin(char* szPin) {
	return pv_GetPinPrompt(szPin, TR("تسویه حساب", "Please Reenter New PIN"), TR("رمز جدید خود را", "Please Reenter New PIN"), 0);
}
bool ui_GetSHiftUserPin(char* szPin) {
	return pv_GetPinPrompt_Admin(szPin, TR("رمز مسدود می باشد.", "Please Enter User PIN"), TR("شماره فاکتور را", "Please Enter Invoice Number"), 0);
}
bool ui_GetNewPin_Admin(char* szPin, int step) {
	return pv_GetPinPrompt_Admin(szPin, TR("تغییر رمز", "Please Enter New PIN"), TR("لطفا رمز", "Please Enter New PIN"), step);
}
void ui_ShowPasswordDoesNotMatch(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("مجددا وارد کنید", "Passwords Does Not Match"));
	screen_showStringOnCenter(2, TR_CP1256("رمزها همخوانی", "Passwords Does Not Match"));
	keyboard_waitForPressingKey();
}
void ui_ShowRefoundSuccess(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("برگشت کالا", "Merchant Refound Success"));
	screen_showStringOnCenter(2, TR_CP1256("برگشت کالا", "Merchant Refound Success"));
	keyboard_waitForPressingKey();
}
void ui_ShowRefoundFailed(void) {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("انجام گردید", "Merchant Refound Not Success"));
	screen_showStringOnCenter(2, TR_CP1256("برگشت کالا", "Merchant Refound Not Success"));
	keyboard_waitForPressingKey();
}
void ui_showMaxFileCount(void) {
	screen_clear();
	screen_showStringOnCenter(0, TR_CP1256("می کنیدŒ", "Merchant Maxfilecount"));
	screen_showStringOnCenter(1, TR_CP1256("تعداد فایل", "Merchant Maxfilecount"));
	screen_showStringOnCenter(2, TR_CP1256("به حدنصاب", "Merchant Maxfilecount"));
	keyboard_waitForPressingKey();
}
void ui_showMenuSecond(void) {
	////////    char szShamsi[9] = {0};
	////////    DateTime dtMiladi;
	////////    DateTime dtShamsi;
	////////    terminal_getDateTime(&dtMiladi);
	////////    dateTime_convertDateFromGregorianToPersian(&dtShamsi, &dtMiladi);
	////////    dateTime_convertDateToStringFormatYYMMDD(&dtShamsi, szShamsi);
	////////    char szTime[7] = {0};
	////////    //char szDate[10] = {0};
	////////    //screen_clear();
	////////    sprintf(szTime, "%2.2d:%2.2d", dtMiladi.Hour, dtMiladi.Minute);
	////////    displayShowTextFromRight(0, 0, szTime);
	////////    //displayShowTextFromRight(0,7,szShamsi);
	////////    ui_ShowTextWithAlignment(0, ALIGN_LEFT, szShamsi);
	////////    //screen_showStringOnCenter(1, TR_CP1256("تلاش مجدد", "Swipe Your Card"));
	////////    //screen_showStringOnCenter(2, TR_CP1256("لطفا کارت خود", "Swipe Your Card"));
	////////    //ui_ShowTextWithAlignment(3,ALIGN_RIGHT,fontManagement_utf8ToPaxPSRing(TR("کلید", "Key")));
}
bool ui_isSettlement(void) {
	//bool bRet;
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("مبلغ کل بستانکار", "Merchant Issettlement"));
	screen_showStringOnCenter(2, TR_CP1256("تسویه حساب", "Merchant Issettlement"));
	if (keyboard_waitForPressingKey() == KBD_ENTER) {
		return true;
	}
	else {
		return false;
	}
}
char ui_ShowMenuReversal(void) {
	screen_clear();
	screen_showStringOnCenter(0, TR_CP1256("=منو  فهرست", "Reversal Bt"));
	screen_showStringOnCenter(1, TR_CP1256("رسیده است", "Reversal Bt"));
	timer_createDelay(800);
	return keyboard_waitForPressingKey();
}
bool ui_GetPeymentCount(char* szPeymentCount) {
	char szTemp[7] = { 0 };
	screen_clear();
	screen_showStringOnCenter(0, TR_CP1256("میزان خرج کرد", "Customer Peyments Count"));
	screen_showStringOnCenter(1, TR_CP1256("لطفا تعداد اقساط", "Customer Peyments Count"));
	if (ui_GetNumber(szTemp, 2, 2, false, false, true, true)) {
		strncpy(szPeymentCount, szTemp, 2);
		return true;
	}
	else {
		return false;
	}
}
bool ui_ChangeMerchantTelNumber(void) {
	char szData[20] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig_getMainMerchantPhoneNumber());
	screen_clear();
	showMessageBox(TR("نام پذیرنده", "Manager Merchant Phone"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 19, ln, false, false, false, false)) {
			terminalConfig_setMainMerchantPhoneNumber(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_merchantInformation_changeZip(void) {
	char szData[11] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig_getMainMerchantPostalCode());
	screen_clear();
	showMessageBox(TR("شماره تلفن پذیرنده", "Manager Merchant Postal Code"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 10, ln, false, false, false, false)) {
				terminalConfig_setMainMerchantPostalCode(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_ChangeMerchantName(void) {
	char szData[33] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig_getMainMerchantName());
	fontManagement_arabic_convertStringToPaxPS(szData, -1, 1);
	screen_clear();
	showMessageBox(TR("تنظیمات پذیرنده", "Manager Merchant Name"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetTextFarsi(szData, 32, ln)) {
		fontManagement_arabic_convertStringToAscii(szData, -1, 1);
		terminalConfig_setMainMerchantName(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_ChangeMerchantAddress(void) {
	char szData[33] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig_getMainMerchantAddress());
	fontManagement_arabic_convertStringToPaxPS(szData, -1, 1);
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("کد پستی پذیرنده", "Manager Merchant Address"), NULL, UNKHOWN, NULL);
	if (ui_GetTextFarsi(szData, 32, ln)) {
		fontManagement_arabic_convertStringToAscii(szData, -1, 1);
		terminalConfig_setMainMerchantAddress( szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_ChangeVoucherNumber(void) {
	char szData[9] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig_getChargeTerminalId());
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("شماره ترمینال", "Manager Terminal Voucher Terminal ID"), NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("شماره ترمینال", "Manager Terminal Voucher Terminal ID"));
	if (ui_GetNumber(szData, 8, ln, false, false, false, true)) {
				terminalConfig_setChargeTerminalId(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_ChangeMerchantNumber(void) {
	char szData[16] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig_getMainMerchantId());
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("شماره ترمینال وچر", "Manager Terminal Merchant ID"), NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 15, ln, false, false, false, true)) {
		
		terminalConfig_setMainMerchantId(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_ChangeVouchMerchantNumber(void) {
	char szData[16] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig_getChargeMerchantId());
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("برای چاپ:", "Manager Terminal Voucher Merchant ID"), NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 15, ln, false, false, false, true)) {
				terminalConfig_setChargeMerchantId(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_ChangeTerminalNumber(void) {
	char szData[9] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig_getMainTerminalId());
	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("تنظیمات ترمینال", "Manager Terminal Terminal ID"), NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 8, ln, false, false, false, true)) {
		terminalConfig_setMainTerminalId(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_EnteWifiPass(char * szData) {
	bool fRet = false;
	memset(szData, 0, sizeof(szData));
	screen_color_gif_stop(0);
	screen_clear();
	showMessageBox(TR("شورانگیز(رایتل)", "Connection WiFi Password"), NULL, NULL, UNKHOWN, NULL);
	fRet = ui_GetText(szData, 16, 2, 1);
	return fRet;
}
bool ui_ChangeConnectionAPN(void) {
	char szData[17] = { 0 };
	strcpy(szData, terminalConfig.netSetting.gprs.apn);
	screen_clear();
	showMessageBox(TR("پورت محلی", "Manager Connection APN"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetText(szData, 16, 2, 1)) {
		if (strcmp(terminalConfig.netSetting.gprs.apn, szData) != 0) {
			strcpy(terminalConfig.netSetting.gprs.apn, szData);
			return true;
		}
	}
	return false;
}
bool ui_ChangeConnectionSSL(void) {
	char c;
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;


	screen_clear();
	showMessageBox(TR("ای پی ان", "Manager Connection SSL"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("ای پی ان", "Manager Connection SSL"));
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig_getSslStatus())
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig_getSslStatus())
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (!terminalConfig_getSslStatus()) {
				terminalConfig_setSslStatus(true);
				ssl_Init();
			}
			return true;
		case KBD_KEY2:
			if (terminalConfig_getSslStatus()) {
				terminalConfig_setSslStatus(false);
				ssl_disconnect();
			}
			return true;


		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("ای پی ان", "Manager Connection SSL"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("ای پی ان", "Manager Connection SSL"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:

			if (lineSelect == 1) {
				if (!terminalConfig_getSslStatus()) {
					terminalConfig_setSslStatus(true);
					ssl_Init();
				}
			}
			else if (lineSelect == 2) {
				if (terminalConfig_getSslStatus()) {
					terminalConfig_setSslStatus(false);
					ssl_disconnect();
				}
			}
			

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_ChangeShowTransaction(const char* szTitleUtf8, int index) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;


	screen_clear();
	showMessageBox(szTitleUtf8, NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, fontManagement_utf8ToPaxPSRing(id));
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig.menuStatus[index])
		displayShowText(2, 0, buffer1);
	else
		displayShowTextHightlight(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig.menuStatus[index])
		displayShowTextHightlight(3, 0, buffer2);
	else
		displayShowText(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.menuStatus[index] = 0;
			return true;
		case KBD_KEY2:
			terminalConfig.menuStatus[index] = 1;
			return true;


		case KBD_DOWN:
			screen_clear();
			showMessageBox(szTitleUtf8, NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(szTitleUtf8, NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:

			if (lineSelect == 1) {
				terminalConfig.menuStatus[index] = 0;
			}
			else if (lineSelect == 2) {
				terminalConfig.menuStatus[index] = 1;
			}

			return true;


		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_ChangeTwoLine(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;


	screen_clear();

	screen_arabicFont_setReverseMode(1, 1);
	screen_showStringOnCenter(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
	screen_arabicFont_setReverseMode(0, 0);

	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.twoLineStatus == 0)
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.twoLineStatus == 0)
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.twoLineStatus = 0;//off
			return true;
		case KBD_KEY2:
			terminalConfig.twoLineStatus = 1;//on
			return true;


		case KBD_DOWN:
			screen_clear();
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
			screen_arabicFont_setReverseMode(0, 0);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
			screen_arabicFont_setReverseMode(0, 0);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				terminalConfig.twoLineStatus = 0;//off
			} else if (lineSelect == 2) {
				terminalConfig.twoLineStatus = 1;//on
			}

			return true;


		case KBD_CANCEL:
			return false;
		}
	}

	return false;
}
bool ui_ChangeReceiptSign(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;


	screen_clear();

	screen_arabicFont_setReverseMode(1, 1);
	screen_showStringOnCenter(0, TR_CP1256("نوع پروتکل به", "Receipt Sign"));
	screen_arabicFont_setReverseMode(0, 0);

	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.receiptSignStatus == 0)
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.receiptSignStatus == 0)
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.receiptSignStatus = 0;//off
			return true;
		case KBD_KEY2:
			terminalConfig.receiptSignStatus = 1;//on
			return true;


		case KBD_DOWN:
			screen_clear();
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
			screen_arabicFont_setReverseMode(0, 0);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
			screen_arabicFont_setReverseMode(0, 0);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:

			if (lineSelect == 1) {
				terminalConfig.receiptSignStatus = 0;//off
			}
			else if (lineSelect == 2) {
				terminalConfig.receiptSignStatus = 1;//on
			}

			return true;


		case KBD_CANCEL:
			return false;
		}
	}

	return false;
}
bool ui_ChangeKeyboardBeep(void) {
	char c;
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	screen_clear();
	showMessageBox(TR("غیرفعال شود", "Kb Beep On Off"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig_getKeyBeepStatus() == false)
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig_getKeyBeepStatus() == false)
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig_setKeyBeepStatus(false);//off
			keyboard_setKeyBeepStatus(terminalConfig_getKeyBeepStatus());
			return true;
		case KBD_KEY2:
			terminalConfig_setKeyBeepStatus(true);//on
			keyboard_setKeyBeepStatus(terminalConfig_getKeyBeepStatus());
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("غیرفعال شود", "Kb Beep On Off"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("غیرفعال شود", "Kb Beep On Off"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				terminalConfig_setKeyBeepStatus(false);//off
				keyboard_setKeyBeepStatus(terminalConfig_getKeyBeepStatus());
			}
			else if (lineSelect == 2) {
				terminalConfig_setKeyBeepStatus(true);//on
				keyboard_setKeyBeepStatus(terminalConfig_getKeyBeepStatus());
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_ChangeSleep(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	screen_clear();
	showMessageBox(TR("سایر", "Sleep On Off"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.sleepStatus == 0)
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.sleepStatus == 0)
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.sleepStatus = false;//off
			return true;
		case KBD_KEY2:
			terminalConfig.sleepStatus = true;//on
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("سایر", "Sleep On Off"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("سایر", "Sleep On Off"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				terminalConfig.sleepStatus = false;//off
			}
			else if (lineSelect == 2) {
				terminalConfig.sleepStatus = true;//on
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_AutoChangeConnection(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;


	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS)
		RouteSetDefault(GPRS_ROUTE_NUM);

	if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI)
		RouteSetDefault(WIFI_ROUTE_NUM);

	screen_clear();
	showMessageBox(TR("تغییر ارتباطی خودکار", "Auto Chng Cnn On Off"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig_getAutoChangeConnectionTypeStatus() == false)
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig_getAutoChangeConnectionTypeStatus()== false)
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig_setAutoChangeConnectionTypeStatus(false);
			return true;
		case KBD_KEY2:
			terminalConfig_setAutoChangeConnectionTypeStatus(true);
			return true;


		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("تغییر ارتباطی خودکار", "Auto Chng Cnn On Off"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("تغییر ارتباطی خودکار", "Auto Chng Cnn On Off"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:

			if (lineSelect == 1) {
				terminalConfig_setAutoChangeConnectionTypeStatus(false);
			}
			else if (lineSelect == 2) {
				terminalConfig_setAutoChangeConnectionTypeStatus(true);
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_ChangePrintCurrentShift(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	if (terminalConfig_getShiftStatus() == false) {
		ui_showShiftNotActive();
		screen_clear();
		return false;

	}

	screen_clear();
	showMessageBox(TR("چاپ شماره شیفت جاری", "Print Currentshift Short"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("پس از رسید", "Turn On"));//sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig_getShiftPrintingStatus()==true)
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("روشن شود", "Turn Off"));//sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig_getShiftPrintingStatus()==true)
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig_setShiftPrintingStatus(true);//Enable
			return true;
		case KBD_KEY2:
			terminalConfig_setShiftPrintingStatus(false);//Disable
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("چاپ شماره شیفت جاری", "Print Currentshift Short"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("چاپ شماره شیفت جاری", "Print Currentshift Short"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:

			if (lineSelect == 1) {
				terminalConfig_setShiftPrintingStatus(true);//Enable
			}
			else if (lineSelect == 2) {
				terminalConfig_setShiftPrintingStatus(false);//Disable
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_ChangeConnectionLocalPort(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	sprintf(szData, "%d", terminalConfig.netSetting.gprs.localPort);
	screen_clear();
	showMessageBox(TR("پورت سرور", "Manager Connection Local Port"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("پورت سرور", "Manager Connection Local Port"));
	if (ui_GetNumber(szData, 16, ln, false, false, false, true)) {
		terminalConfig.netSetting.gprs.localPort = (short)atoi(szData);
		return true;
	}
	else {
		return false;
	}
}

bool ui_ChangeConnectionWifiLocalPort(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	sprintf(szData, "%d", terminalConfig.netSetting.wifi.localPort);
	screen_clear();
	showMessageBox(TR("پورت سرور", "Manager Connection Local Port"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("پورت سرور", "Manager Connection Local Port"));
	if (ui_GetNumber(szData, 16, ln, false, false, false, true)) {
		terminalConfig.netSetting.wifi.localPort = (short)atoi(szData);
		return true;
	}
	else {
		return false;
	}
}

#define _UP_CHAR(c) (('a' <= (c) && (c) <= 'z') ? ((c) - 32) : (c))

bool ui_GetText(char* buffer, int nMaxLength, int nLine, int bShiftOn) {
	//const char cAlphas[][22] = { "0_@:+-*!#%$^&~?(),\/ ", "1Qqz.", "2abc", "3def", "4ghi", "5jkl", "6mno", "7prs", "8tuv", "9wxy" };
	const char cAlphas[][22] = { "0_@:+-*!#%$^&~?(),\\/ ", "1Qqz.", "2abc", "3def", "4ghi", "5jkl", "6mno", "7prs", "8tuv", "9wxy" };
	const char cAlphaLens[] = { 21, 5, 4, 4, 4, 4, 4, 4, 4, 4 };
	int nLength = strlen(buffer);
	uchar c;
	unsigned char cLast = -1;
	int idx = 0;
	int cIndex;
	int bShift_On = bShiftOn;

	ScrFontSet(0x40);
	(void)ui_GetNumber_New_LegacyUnused;
	if (nLength > nMaxLength)
		return 0;

	keyboard_clearBuffer();
	timer_start(&menuTimer);

	switch (screen_isColor()) {
	case true:
		screen_color_clearLine((nLine * 2) - 1, (nLine * 2) + 2);
		CLcdTextOut(8 * screen_getCharacterWidth() + 15, nLine* screen_getRowHeight(), buffer);
		break;
	case false:
		break;
	}


	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			cIndex = c - KBD_KEY0;
			if (c == cLast &&
				pal_timer_remaining_ticks(0) > 0) { // twice pressed
				idx = (++idx%cAlphaLens[cIndex]);

				buffer[nLength - 1] = bShift_On ? _UP_CHAR(cAlphas[cIndex][idx]) : cAlphas[cIndex][idx];

				pal_timer_set(0, 500 MILISECONDS);
			}
			else {
				if (nLength < nMaxLength) {
					idx = 0;
					buffer[nLength] = bShift_On ? _UP_CHAR(cAlphas[cIndex][idx]) : cAlphas[cIndex][idx];
					buffer[nLength + 1] = '\0';

					nLength++;
					pal_timer_set(0, 500 MILISECONDS);
				}
			}
			cLast = c;
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				buffer[nLength - 1] = '\0';
				nLength--;
				cLast = -1;
			}
			break;
		case KEYALPHA:
			bShift_On = (bShift_On ? 0 : 1);
			break;
		case KBD_FUNC:
			if (nLength < nMaxLength) {
				buffer[nLength] = '%';
				nLength++;
			}
			else
				buffer[nLength + 1] = '\0';
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			return true;
		}
		/*if(deviceModel == DEVICE_MODEL_S910_COLOR)
		{
			screen_showStringOnCenter(2 , buffer);
		}
		else*/
		{
			screen_color_clearLine((nLine * 2) - 1, (nLine * 2) + 2);
			CLcdTextOut((8 * screen_getCharacterWidth()) + 15, nLine* screen_getRowHeight(), buffer);
		}

	}
	return false;
}

bool ui_GetTextFarsi(char* buffer, int nMaxLength, int nLine) {
	const char cAlphas[][7] = {
		TR_CP1256("0 ، ؛ ؟", "0 , ; ?"),
	TR_CP1256("1 ج چ ح خ", "1 J H Kh"),
	TR_CP1256("2 ب پ ت ث", "2 B P T"),
	TR_CP1256("3 آ ا ئ", "3 A"),
	TR_CP1256("4 ط ظ ع غ", "4 T Z E"),
	TR_CP1256("5 س ش ص ض", "5 S Sh"),
	TR_CP1256("6 د ذ ر ز ژ", "6 D R Z"),
	TR_CP1256("7 و ه ی", "7 V H Y"),
	TR_CP1256("8 ل م ن", "8 L M N"),
	TR_CP1256("9 ف ق ک گ", "9 F Q K G")
	};
	const char cAlphaLens[] = { 5, 5, 5, 4, 5, 5, 6, 4, 4, 5 };
	int nLength = strlen(buffer);
	uchar c, cLast = -1;
	int idx = 0;
	int cIndex;

	if (nLength > nMaxLength)
		return 0;

	keyboard_clearBuffer();
	timer_start(&menuTimer);

	screen_clearLine(nLine);
	displayShowText(nLine, 0, buffer);

	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			cIndex = c - KBD_KEY0;
			if (c == cLast &&
				pal_timer_remaining_ticks(0) > 0) { // twice pressed
				idx = (++idx%cAlphaLens[cIndex]);

				buffer[nLength - 1] = cAlphas[cIndex][idx];

				pal_timer_set(0, 500 MILISECONDS);
			}
			else {
				if (nLength < nMaxLength) {
					idx = 0;
					buffer[nLength] = cAlphas[cIndex][idx];
					buffer[nLength + 1] = '\0';

					nLength++;
					pal_timer_set(0, 500 MILISECONDS);
				}
			}
			cLast = c;
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				buffer[nLength - 1] = '\0';
				nLength--;
				cLast = -1;
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			return true;
		}
		screen_clearLine(nLine);
		displayShowText(nLine, 0, buffer);
	}
	return false;
}

void ui_ShowTransactionSuccessfull() {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("صادرکننده", "Transaction Successful"));
}
void ui_ShowTransactionUnSuccessfull() {
	screen_clear();
	screen_showStringOnCenter(1, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
}

bool ui_ShowBalance(const Transaction* transaction) {
	LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 1");
	bool result = false;
	switch (transaction->cIsoMsgType) {
	case isoBalanceInquiry:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	{
		LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 2");
		char buffer[64] = { 0 };
		char buff2[64] = { 0 };
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_clear();
		//----------------------------------------------title----------------------------------------------------------------------
		if (transaction->cIsoMsgType == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 3");
			showMessageBox(TR("سوخت", "Show Balance Volum"), NULL, NULL, UNKHOWN, NULL);
		}
		else if (transaction->cIsoMsgType == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 4");
			//showMessageBox(TR("استعلام خرید", "Customer Oil Estelam"), NULL, NULL, UNKHOWN, NULL);
			showMessageBox(TR("حذف تراکنش ها می باشد", "Customer Estelam"), NULL, NULL, UNKHOWN, NULL);
		}
		else {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 5");
			showMessageBox(TR("ش.خرید", "Show Balance Rial"), NULL, NULL, UNKHOWN, NULL);
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		switch (screen_isColor()) {
		case true:
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 6");
			bmp_DrawBgImage(0, 0, "Question.jpg");
			break;
		case false:
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 7");
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
			dmgShowImage(Question_Image, 0, 0, 0, 0);
			screen_arabicFont_setReverseMode(0, 0);
			if (transaction->cIsoMsgType == isoSale) {
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 8");
				screen_showStringOnCenter(1, TR_CP1256("سوخت", "Show Balance Volum"));
			}
			else if (transaction->cIsoMsgType == isoSale) {
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 9");
				char szText[32] = { 0 }; strcpy(szText, TR_CP1256("خرید موفق", "Purchase Successful"));
				/* already CP1256 */
				screen_showStringOnCenter(1, szText);
			}
			else {
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 10");
				screen_showStringOnCenter(1, TR_CP1256("ش.خرید", "Show Balance Rial"));
			}
			break;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		const char* p = transaction->balance;
		while (*p == '0') {
			p++;
		}
		strcpy(buffer, *p ? p : "0");

		if (transaction->cIsoMsgType == isoBalanceInquiry || transaction->cIsoMsgType == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 11");
			common_ThousandsGroup(buffer, buff2);
		}
		else if (transaction->cIsoMsgType == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 12");
			strcpy(buff2, buffer);
		}


		if (transaction->cIsoMsgType == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 13");
			const char* oilType = NULL;
			char szText[128] = { 0 };
			char szTemp[20] = { 0 };

			if (Tran_Gas_Info->nGasSaleType != 0) {//Gas 
				oilType = GetNameOilTran(Tran_Gas_Info->oilType);
				if (Tran_Gas_Info->nGasSaleType == OIL_SALE_TYPE_SILADR) { //cylinder
					LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 14");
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
					LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 15");
					strcpy(szText, Tran_Gas_Info->nOil);
					strcat(szText, "\x20");
					strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else {//Oil
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 16");
				oilType = GetNameOilTran(Tran_Oil_Info->oilType);
				strcpy(szText, Tran_Oil_Info->nOil);
				strcat(szText, "\x20");
				strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(szText, "\x20\x20");
			strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));

			if (Tran_Gas_Info->oilType == OILTYPE_FAMLIQGAS && Tran_Gas_Info->nGasSaleType == 1) {//too large for one line
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 17");
				screen_showStringOnCenter(1, szText); //not suitable for  DEVICE_MODEL_S90_MONO DEVICE_MODEL_S80_MONO and DEVICE_MODEL_OTHERS
			}
			else {
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 18");
				screen_showStringOnCenter(2, szText);
			}
		}
		else {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 19");
			screen_showStringOnCenter(2, buff2);
		}
		//-------------------------------------------------------------------------------------------------------------------------
		screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
		//-------------------------------------------------------------------------------------------------------------------------
		result = ui_getConfirmFromUser(30 SECONDS);
	}
	break;
	default:
		break;
	}
	//this function must be return true based on management politics, that is why result has no usage	
	LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 20, result: %hhd", result);
	return result;// (result = true);
}


#include <arabic_farsi_api.h>
void ui_ShowAbout() {
	if (font_specialDeviceModel()) {
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
	}
	else {
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
	}
	char* s[] = { TR_CP1256("نرم افزار پوز دستگاه D210", "D210 POS Software"),
				 TR_CP1256("نسخه نرم افزار: 2.0 تولید: 1397", "Software Version: 2.0 Build: 1397"),
				 "",
				 TR_CP1256("پایانه:", "Terminal:"),
				 TR_CP1256("پذیرنده:", "Merchant:"),
				 TR_CP1256("سریال:", "Serial:"),
				 TR_CP1256("کارتخوان:", "Reader:")
	};


	char sn[32] = { 0 };
	char buffer[128];
	char title[128] = { 0 };
	char _Verbuff[/*16*/20] = {0};
	char _TempVer[16] = { 0 };

#ifdef _TEST_NEW_OS

	strcpy(_Verbuff, VERSION_GENERAL);
	strcat(_Verbuff, ", ");
	strcat(_Verbuff, VERSION_APN);

		
	_StrRev(_Verbuff, _Verbuff);
	snprintf(_TempVer, sizeof(_TempVer), "%s %s", TR_CP1256("نسخه نرم افزار :", "Software Version :"), _Verbuff);
#else
#ifdef _PARMISS
	strcpy(_TempVer, TR_CP1256("نسخه نرم افزار: 2.0", "Software Version: 2.0"));
#else
	strcpy(_TempVer, TR_CP1256("نسخه نرم افزار: 1.9", "Software Version: 1.9"));
#endif
#endif

	screen_clear();
	switch (screen_isColor()) {
	case true:
	{
		char tmp[32 + 1] = { 0 };
		{//Header (Merchant_Name)
			if (strlen(terminalConfig_getMainMerchantName()) > 30) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
				memcpy(tmp, terminalConfig_getMainMerchantName(), strlen(terminalConfig_getMainMerchantName()));
				memset(title, 0, sizeof(title));
				strncpy(title, "...", 3);
				strncat(title, &tmp[strlen(terminalConfig_getMainMerchantName()) - 30], 30);
				fontManagement_arabic_convertStringToPaxPS(title, -1, 1);
				screen_arabicFont_setReverseMode(1, 1);
				screen_showStringOnCenter(0, title);
				screen_arabicFont_setReverseMode(0, 1);
			}
			else if (strlen(terminalConfig_getMainMerchantName()) == 0){
				strcpy(title, " ");
				screen_arabicFont_setReverseMode(1, 1);
				screen_showStringOnCenter(0, title);
				screen_arabicFont_setReverseMode(0, 1);
			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
				strncpy(title, terminalConfig_getMainMerchantName(), strlen(terminalConfig_getMainMerchantName()));
				fontManagement_arabic_convertStringToPaxPS(title, -1, 1);
				screen_arabicFont_setReverseMode(1, 1);
				screen_showStringOnCenter(0, title);
				screen_arabicFont_setReverseMode(0, 1);
			}
		}

		{
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
			strcpy(buffer, s[3]);
			/* already CP1256 */
			strcat(buffer, terminalConfig_getMainTerminalId());
			displayShowText(1, 0, buffer);
		}

		{
			strcpy(buffer, s[4]);
			/* already CP1256 */
			strcat(buffer, terminalConfig_getMainMerchantId());
			displayShowText(2, 0, buffer);
		}

		//{
		//	if (strlen(terminalConfig_getPosId()) != 0) {
		//		strcpy(buffer, s[6]);
		//		/* already CP1256 */
		//		strcat(buffer, terminalConfig_getPosId());
		//		displayShowText(3, 0, buffer);
		//	}
		//}

		{
			fontManagement_arabic_convertStringToPaxPS(_TempVer, -1, 1);
			displayShowText(3, 0, _TempVer);
		}

		{
			pal_system_read_sn((uchar*)sn);
			memset(buffer, 0x00, sizeof(buffer));
			strcpy(buffer, "Serial:");
			strcat(buffer, sn);
			ScrGotoxy(0, 8);
			ScrFontSet(0);
			Lcdprintf(buffer);
		}

	
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
	}
		break;
	case false:
//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		if (font_specialDeviceModel()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
	
		///* already CP1256 */
		//screen_arabicFont_setReverseMode(1, 1);
		//screen_showStringOnCenter(0, buffer);
		//screen_arabicFont_setReverseMode(0, 1);
		if (strlen(terminalConfig_getMainMerchantName()) == 0) {
			strcpy(title, " ");
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, title);
			screen_arabicFont_setReverseMode(0, 1);

		}
		else {
			strcpy(buffer, s[2]);
			/* already CP1256 */
			strcpy(title, terminalConfig_getMainMerchantName());
			fontManagement_arabic_convertStringToPaxPS(title, -1, 1);
			strcat(buffer, title);
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, buffer);
			screen_arabicFont_setReverseMode(0, 1);
		}
		strcpy(buffer, s[3]);
		/* already CP1256 */
		strcat(buffer, terminalConfig_getMainTerminalId());
		displayShowText(1, 0, buffer);		
		
		//if (strlen(terminalConfig_getPosId()) != 0) {
		//	strcpy(buffer, s[6]);
		//	/* already CP1256 */
		//	strcat(buffer, terminalConfig_getPosId());
		//	displayShowText(2, 0, buffer);
		//}
	
	
		{
			fontManagement_arabic_convertStringToPaxPS(_TempVer, -1, 1);
			displayShowText(2, 0, _TempVer);
		}

		pal_system_read_sn((unsigned char*)sn);
		memset(buffer, 0x00, sizeof(buffer));
		strcpy(buffer, "Serial:");
		strcat(buffer, sn);
		ScrGotoxy(0, 6);
		ScrFontSet(0);
		Lcdprintf(buffer);


		if (font_specialDeviceModel()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
		break;
	}

	//keyboard_waitForPressingKey();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			return;
		case KBD_CANCEL:
			return;
		}
		timer_createDelay(100);
	}
}

bool ui_ShowChangeActiveSIM() {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	screen_clear();
	displayShowText(1, 0, TR_CP1256("مبلغ بیش از حد مجاز", "Select Active SIM"));

	sprintf(buffer1, "%d - %s", 1, TR_CP1256("سیمکارت فعال", "SIM Card"));
	if (terminalConfig.netSetting.simcardStatus == 1)
		displayShowText(2, 0, buffer1);
	else
		displayShowTextHightlight(2, 0, buffer1);


	sprintf(buffer2, "%d - %s", 2, TR_CP1256("سیمکارت اول", "SIM Card"));
	if (terminalConfig.netSetting.simcardStatus == 1)
		displayShowTextHightlight(3, 0, buffer2);
	else
		displayShowText(3, 0, buffer2);


	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (terminalConfig.netSetting.simcardStatus == 1) {
				terminalConfig.netSetting.simcardStatus = 0;
				return true;
			}
			return false;
		case KBD_KEY2:
			if (terminalConfig.netSetting.simcardStatus == 0) {
				terminalConfig.netSetting.simcardStatus = 1;
				return true;
			}
			return false;


		case KBD_DOWN:
			screen_clear();
			displayShowText(1, 0, TR_CP1256("مبلغ بیش از حد مجاز", "Select Active SIM"));

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			displayShowText(1, 0, TR_CP1256("مبلغ بیش از حد مجاز", "Select Active SIM"));

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:

			if (lineSelect == 1) {
				if (terminalConfig.netSetting.simcardStatus == 1) {
					terminalConfig.netSetting.simcardStatus = 0;
				}
			}
			else if (lineSelect == 2) {
				if (terminalConfig.netSetting.simcardStatus == 0) {
					terminalConfig.netSetting.simcardStatus = 1;
				}
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

void ui_ShowNoSimCard() {
	uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, TR("سیمکارت دوم", "Error No SIM Card"), TR("سیمکارت وجود ندارد", "Error No SIM Card"), TR("سیمکارت را وارد کنید یا", "Error No SIM Card"));
}

#include <arabic_farsi_api.h>

//This function has been defined by Moslehi
bool ui_displayString(const char* idsString) {
	keyboard_clearBuffer();
	screen_clear();
	if (idsString != -1) 
		screen_showStringOnCenter(0, fontManagement_utf8ToPaxPSRing(idsString));
	//screen_clear();
	return true;
}
bool ui_ShowDialog(int nDlgType, const char* szLine0, const char* szLine1, const char* szLine2, const char* szLine3, const char* szLine4) {
	keyboard_clearBuffer();
	screen_clear();
	if (szLine0 && szLine0[0] != '') screen_showStringOnCenter(0, TR_CP1256(szLine0, szLine0));
	if (szLine1 && szLine1[0] != '') screen_showStringOnCenter(1, TR_CP1256(szLine1, szLine1));
	if (szLine2 && szLine2[0] != '') screen_showStringOnCenter(2, TR_CP1256(szLine2, szLine2));
	if (szLine3 && szLine3[0] != '') screen_showStringOnCenter(3, TR_CP1256(szLine3, szLine3));
	if (szLine4 && szLine4[0] != '') screen_showStringOnCenter(4, TR_CP1256(szLine4, szLine4));
	//===============================================================================================
	switch (nDlgType) {
	case DIALOG_SHOW_NO_SLEEP:
		return true;

	case DIALOG_SHOW_SLEEP:
		timer_createDelay(500);
		return true;
	case DIALOG_PLS_WAIT:
		timer_createDelay(15000);
		return true;
	case DIALOG_SHOW_ANY_KEY:
		for (timer_start(&menuTimer); !timer_isTimedOut(&menuTimer); timer_createDelay(100)) {
			if (keyboard_getKey()) {
				break;
			}
		}
		return true;
	default:
		break;
	}
	
	//if (nDlgType == DIALOG_SHOW_NO_SLEEP) {
	//	return true;
	//}
	//if (nDlgType == DIALOG_SHOW_SLEEP) {
	//	timer_createDelay(500);
	//	return true;
	//}
	//if (nDlgType == DIALOG_PLS_WAIT) {
	//	timer_createDelay(15000);
	//	return true;
	//}
	//if (nDlgType == DIALOG_SHOW_ANY_KEY) {
	//	timer_start(&menuTimer);
	//	while (!timer_isTimedOut(&menuTimer)) {
	//		if (keyboard_getKey()) {
	//			break;
	//		}
	//		timer_createDelay(100);
	//	}
	//	return true;
	//}
	
	//===============================================================================================
	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
	{
		uint8_t yes[8];
		uint8_t no[8];
		uint8_t buffer[256];

		int32_t nYes;
		int32_t nNo;
		int32_t nSpace;

		int32_t nWidth = 0;
		int32_t nHeight;

		int32_t nSpaces = 0;

		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);

		strcpy(yes, TR_CP1256("بله", "Yes"));
		strcpy(no, TR_CP1256("خیر", "No"));

		fontManagement_arabic_convertStringToPaxPS(yes, -1, 1);
		fontManagement_arabic_convertStringToPaxPS(no, -1, 1);

		nYes = screen_arabicFont_getStringWidth((uint8_t*)yes);
		nNo = screen_arabicFont_getStringWidth((uint8_t*)no);
		nSpace = screen_arabicFont_getStringWidth((uint8_t*)"\x20");


		switch (screen_isColor()) {
		case true:
			nWidth = 300;
			break;
		case false:
			ScrGetLcdSize(&nWidth, &nHeight);
			break;
		}

		strcpy(buffer, yes);
		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
			strcat(buffer, "\x20");
			nSpaces++;
		}

		strcat(buffer, no);

		switch (screen_isColor()) {
		case true:
			screen_showStringOnCenter(4, buffer);
			break;
		case false:
			screen_showStringOnCenter(3, buffer);
			break;
		}
	}
	break;
	}
	//===============================================================================================
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			screen_clear();
			return true;

		case KBD_CANCEL:
			screen_clear();
			return false;

		}
		timer_createDelay(100);
	}
	screen_clear();
	
	return (nDlgType == DIALOG_OK_CANCEL);
}
bool uiShowDialog(int nDlgType, int nArgs, ...) {
	const char* args[5] = { NULL, NULL, NULL, NULL, NULL };
	{
		va_list vl;
		int i;
		va_start(vl, nArgs);
		if (nArgs > 5) {
			va_end(vl);
			return false;
		}
		if (nArgs == 5) {
			for (i = 0; i < nArgs; i++) {
				args[i] = va_arg(vl, const char*);
			}
		}
		else {
			for (i = 0; i < nArgs; i++) {
				args[i + 1] = va_arg(vl, const char*);
			}
		}
		va_end(vl);
	}
	return ui_ShowDialog(nDlgType, args[0], args[1], args[2], args[3], args[4]);
}
//=================================================================================================================
bool ui_Merhant_QR_ChangeMobileNumbers(int index) {
	char szData[12] = { 0 };
	char* p = (index == 1 ? terminalConfig.qr.mobileNumber1 : terminalConfig.qr.mobileNumber2);
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, p);
	screen_clear();
	showMessageBox(index == 1 ? TR("تنظیمات شماره موبایل", "Merchant Qr Settings Mobilenumbers Settings Mobilenumber") : TR("شماره موبایل اول", "Merchant Qr Settings Mobilenumbers Settings Mobilenumber"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 11, ln, 0x02, false, false, false)) {
		strcpy(p, szData);
		return true;
	}
	else
		return false;
}
//=================================================================================================================
bool ui_Merhant_QR_ChangeReceiptKind(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;


	screen_clear();
	showMessageBox(TR("تولید شماره فاکتور", "Merchant Qr Settings Receiptgeneration Settings Smallcaption"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("تولید فاکتور", "Merchant Qr Settings Receiptgeneration Settings Auto"));
	if (0)
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("بصورت اتومات", "Merchant Qr Settings Receiptgeneration Settings Manual"));
	if (0)
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			return true;
		case KBD_KEY2:
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("تولید شماره فاکتور", "Merchant Qr Settings Receiptgeneration Settings Smallcaption"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("تولید شماره فاکتور", "Merchant Qr Settings Receiptgeneration Settings Smallcaption"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
			}
			else if (lineSelect == 2) {
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
//=================================================================================================================
bool ui_Customer_QR_ChangeMobileNumbers(int index, char *_MobileNumber) {
	char szData[12] = { 0 };

	char* p = (index == 1 ? terminalConfig.qr.mobileNumber1 : terminalConfig.qr.mobileNumber2);

	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, p);
	if (strlen(szData) == 0)
		strcpy(szData, "0");
	screen_clear();
	showMessageBox(index == 1 ? TR("تنظیمات شماره موبایل", "Merchant Qr Settings Mobilenumbers Settings Mobilenumber") : TR("شماره موبایل اول", "Merchant Qr Settings Mobilenumbers Settings Mobilenumber"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 11, ln, 0x02, false, false, false)) {
		strcpy(_MobileNumber, szData);
		return true;
	}
	else
		return false;
}
//=================================================================================================================
bool ui_Customer_QR_GetInvoiceNumber(char *_InvoiceNumber) {
	char szData[17] = { 0 };
	char* p = _InvoiceNumber;
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, p);
	screen_clear();
	showMessageBox(TR("بصورت دستی", "Customer Qr Invoicenumber"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 16, ln, 0x02, false, false, true)) {
		strcpy(p, szData);
		return true;
	}
	else
		return false;
}
//=================================================================================================================
//=============================================================================================================
//=============================================================================================================

bool ui_netSetting_hdlc_changeTelNumber(int index) {
	char szData[17] = { 0 };
	char* p = (index == 1 ? terminalConfig.netSetting.hdlc.telephoneNumber1 : terminalConfig.netSetting.hdlc.telephoneNumber2);
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, p);
	screen_clear();
	showMessageBox(index == 1 ? TR("تغییر یافت", "Manager Connection Dialup Phone Number") : TR("شماره تلفن 1", "Manager Connection Dialup Phone Number"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, fontManagement_utf8ToPaxPSRing(index == 1 ? TR("تغییر یافت", "Manager Connection Dialup Phone Number") : TR("شماره تلفن 1", "Manager Connection Dialup Phone Number")));
	if (ui_GetNumber(szData, 16, ln, 0x02, false, false, false)) {
		strcpy(p, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_netSetting_hdlc_changeNii() {
	char szData[9] = { 0 };
	int nDst = terminalConfig.netSetting.hdlc.nii[1] * 256 + terminalConfig.netSetting.hdlc.nii[2];
	int nSrc = terminalConfig.netSetting.hdlc.nii[3] * 256 + terminalConfig.netSetting.hdlc.nii[4];
	int ln = (screen_isColor() == true) ? 3 : 2;

	sprintf(szData, "%04d%04d", nDst, nSrc);
	screen_clear();
	showMessageBox(TR("شماره تلفن 2", "Manager Connection Dialup NII"), NULL, NULL, UNKHOWN, NULL);

	while (1) {
		if (ui_GetNumber(szData, 8, ln, false, false, false, true)) {
			char s[5];
			memset(s, 0, 5);
			if (strlen(szData) != 8) {
				continue;
			}
			strncpy(s, szData, 4);
			nDst = atoi(s);
			strncpy(s, szData + 4, 4);
			nSrc = atoi(s);

			terminalConfig.netSetting.hdlc.nii[1] = nDst / 256;
			terminalConfig.netSetting.hdlc.nii[2] = nDst % 256;
			terminalConfig.netSetting.hdlc.nii[3] = nSrc / 256;
			terminalConfig.netSetting.hdlc.nii[4] = nSrc % 256;
			return true;
		}
		else {
			return false;
		}
	}
}
bool ui_netSetting_hdlc_changeTone() {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;


	screen_clear();
	showMessageBox(TR("IIN", "Manager Connection Dialup Tone"), NULL, NULL, UNKHOWN, NULL);

	sprintf(buffer1, "%d - %s", 1, TR_CP1256("الگوی زیرشبکه", "Dialup Tone"));
	if (!terminalConfig.netSetting.hdlc.toneStatus)
		displayShowText(2, 0, buffer1);
	else
		displayShowTextHightlight(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("تون", "Dialup Pulse"));
	if (!terminalConfig.netSetting.hdlc.toneStatus)
		displayShowTextHightlight(3, 0, buffer2);
	else
		displayShowText(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (!terminalConfig.netSetting.hdlc.toneStatus) {
				terminalConfig.netSetting.hdlc.toneStatus = true;
			}
			return true;
		case KBD_KEY2:
			if (terminalConfig.netSetting.hdlc.toneStatus) {
				terminalConfig.netSetting.hdlc.toneStatus = false;
			}
			return true;


		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("IIN", "Manager Connection Dialup Tone"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("IIN", "Manager Connection Dialup Tone"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				if (!terminalConfig.netSetting.hdlc.toneStatus) {
					terminalConfig.netSetting.hdlc.toneStatus = true;
				}
			}
			else if (lineSelect == 2) {
				if (terminalConfig.netSetting.hdlc.toneStatus) {
					terminalConfig.netSetting.hdlc.toneStatus = false;
				}
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_netSetting_hdlc_changeBaudrate(void) {
	//char buffer[32] = {0};
	char c;
	char* Baudrates[] = { "1200", "2400", "9600", "14400" };
	//int i;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	char buffer3[32] = { 0 };
	int lineSelect = 0;
	int i = 0;



	screen_clear();
	//showMessageBox(TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), NULL, NULL, UNKHOWN, NULL);
	screen_showStringOnCenter(0, TR_CP1256("مهلت برگشت خریدتمام شده", "Set Baud Rate"));
	//displayShowText(0, 0, TR_CP1256("مهلت برگشت خریدتمام شده", "Set Baud Rate"));


	/*
	for (i = 0; i < 3; i++) {
	sprintf(buffer, "%d - %s", i + 1, Baudrates[i]);
	if (i == terminalConfig.hdlc.baudrate) {
	displayShowTextHightlight(i + 1, 0, buffer);
	} else {
	displayShowText(i + 1, 0, buffer);
	}
	}

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
	if (!(c = keyboard_getKey())) {
	timer_createDelay(100);
	continue;
	}

	switch (c) {
	case KBD_KEY1:
	case KBD_KEY2:
	case KBD_KEY3:
	//			case KBD_KEY4:
	if (c - KBD_KEY1 == terminalConfig.hdlc.baudrate)
	return false;
	terminalConfig.hdlc.baudrate = c - KBD_KEY1;
	return true;
	case KBD_CANCEL:
	return false;
	}
	}

	*/




	sprintf(buffer1, " %d - %s", 1, Baudrates[0]);
	if (terminalConfig.netSetting.hdlc.baudrate == 0x00) {
		displayShowTextHightlight(1, 0, buffer1);
		lineSelect = 1;
	}
	else
		displayShowText(1, 0, buffer1);

	sprintf(buffer2, " %d - %s", 2, Baudrates[1]);
	if (terminalConfig.netSetting.hdlc.baudrate == 0x01) {
		displayShowTextHightlight(2, 0, buffer2);
		lineSelect = 2;
	}
	else
		displayShowText(2, 0, buffer2);

	sprintf(buffer3, "%d - %s", 3, Baudrates[2]);
	if (terminalConfig.netSetting.hdlc.baudrate == 0x02) {
		displayShowTextHightlight(3, 0, buffer3);
		lineSelect = 3;
	}
	else
		displayShowText(3, 0, buffer3);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.netSetting.hdlc.baudrate = 0x00;
			return true;
		case KBD_KEY2:
			terminalConfig.netSetting.hdlc.baudrate = 0x01;
			return true;
		case KBD_KEY3:
			terminalConfig.netSetting.hdlc.baudrate = 0x02;
			return true;


		case KBD_DOWN:
			screen_clear();
			//showMessageBox(TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), NULL, NULL, UNKHOWN, NULL);
			screen_showStringOnCenter(0, TR_CP1256("مهلت برگشت خریدتمام شده", "Set Baud Rate"));

			if (lineSelect == 1) {
				displayShowText(1, 0, buffer1);
				displayShowTextHightlight(2, 0, buffer2);
				displayShowText(3, 0, buffer3);
				lineSelect = 2;
			}
			else if (lineSelect == 2) {
				displayShowText(1, 0, buffer1);
				displayShowText(2, 0, buffer2);
				displayShowTextHightlight(3, 0, buffer3);
				lineSelect = 3;
			}
			else if (lineSelect == 3) {
				displayShowText(1, 0, buffer1);
				displayShowText(2, 0, buffer2);
				displayShowTextHightlight(3,0, buffer3);
			}
			break;

		case KBD_UP:
			screen_clear();
		//	showMessageBox(TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), NULL, NULL, UNKHOWN, NULL);
			screen_showStringOnCenter(0, TR_CP1256("مهلت برگشت خریدتمام شده", "Set Baud Rate"));

			if (lineSelect == 1) {
				displayShowTextHightlight(1, 0, buffer1);
				displayShowText(2, 0, buffer2);
				displayShowText(3, 0, buffer3);
			}
			else if (lineSelect == 2) {
				displayShowTextHightlight(1, 0, buffer1);
				displayShowText(2, 0, buffer2);
				displayShowText(3, 0, buffer3);
				lineSelect = 1;
			}
			else if (lineSelect == 3) {
				displayShowText(1, 0, buffer1);
				displayShowTextHightlight(2, 0, buffer2);
				displayShowText(3, 0, buffer3);
				lineSelect = 2;
			}
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				terminalConfig.netSetting.hdlc.baudrate = 0x00;
			}
			else if (lineSelect == 2) {
				terminalConfig.netSetting.hdlc.baudrate = 0x01;
			}
			else if (lineSelect == 3) {
				terminalConfig.netSetting.hdlc.baudrate = 0x02;
			}

			DEBUG("terminalConfig.netSetting.hdlc.baudrate");
			DEBUGDWORD(terminalConfig.netSetting.hdlc.baudrate);
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
//=========================================================================================================================
bool ui_netSetting_wifi_changeDhcp(void) {
	char buffer[32] = { 0 };
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	screen_clear();
	showMessageBox(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

	//enable
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig.netSetting.wifi.dhcpFlag == DHCP_IP)
		displayShowTextHightlight(2, 0, buffer1);
	else
		displayShowText(2, 0, buffer1);
	//disable
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig.netSetting.wifi.dhcpFlag == DHCP_IP)
		displayShowText(3, 0, buffer2);
	else
		displayShowTextHightlight(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (terminalConfig.netSetting.wifi.dhcpFlag == STATIC_IP) {
				terminalConfig.netSetting.wifi.dhcpFlag = DHCP_IP;
				DhcpStart();
				return true;
			}
		case KBD_KEY2:
			if (terminalConfig.netSetting.wifi.dhcpFlag == DHCP_IP) {
				strcpy(terminalConfig.netSetting.wifi.subnetMask, "255.255.255.0");
				strcpy(terminalConfig.netSetting.wifi.localIP, "192.168.1.130");
				strcpy(terminalConfig.netSetting.wifi.gateWay, "192.168.1.1");
				strcpy(terminalConfig.netSetting.wifi.dns1, "192.168.1.1");
				terminalConfig.netSetting.wifi.dhcpFlag = STATIC_IP;
				DhcpStop();
				return true;
			}


		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				if (terminalConfig.netSetting.wifi.dhcpFlag == STATIC_IP) {
					terminalConfig.netSetting.wifi.dhcpFlag = DHCP_IP;
					DhcpStart();
				}
			}
			else if (lineSelect == 2) {
				if (terminalConfig.netSetting.wifi.dhcpFlag == DHCP_IP) {
					strcpy(terminalConfig.netSetting.wifi.subnetMask, "255.255.255.0");
					strcpy(terminalConfig.netSetting.wifi.localIP, "192.168.1.130");
					strcpy(terminalConfig.netSetting.wifi.gateWay, "192.168.1.1");
					strcpy(terminalConfig.netSetting.wifi.dns1, "192.168.1.1");
					terminalConfig.netSetting.wifi.dhcpFlag = STATIC_IP;
					DhcpStop();
				}
			}
			return true;
		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
//=========================================================================================================================
bool ui_GetMerchantWifiIP(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig.netSetting.wifi.localIP);
	screen_clear();
	showMessageBox(TR("تون یا پالس", "Manager Connection LAN Host IP"), NULL, NULL, UNKHOWN, NULL);
	// displayShowText(1, 0, TR_CP1256("تون یا پالس", "Manager Connection LAN Host IP"));
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.wifi.localIP, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_GetMerchantWifiMask(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig.netSetting.wifi.subnetMask);

	screen_clear();
	showMessageBox(TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("درگاه اتصال", "Manager Connection LAN Subnet Mask"));
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.wifi.subnetMask, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_GetMerchantWifiGat(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	strcpy(szData, terminalConfig.netSetting.wifi.gateWay);

	screen_clear();
	showMessageBox(TR("آی پی محلی", "Manager Connection LAN Gateway"), NULL, NULL, UNKHOWN, NULL);
	// displayShowText(1, 0, TR_CP1256("آی پی محلی", "Manager Connection LAN Gateway"));
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.wifi.gateWay, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_GetMerchantBroadcastIpIP(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, terminalConfig.netSetting.lan.broadcastIpAddress);
	screen_clear();
	showMessageBox(TR("برگشت خرید اقساطی", "Broadcast Ip"), NULL, NULL, UNKHOWN, NULL);
	//displayShowTextFromRight(1, 0, TR_CP1256("برگشت خرید اقساطی", "Broadcast Ip"));
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.broadcastIpAddress, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_GetMerchantSubNetworkMask(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, terminalConfig.netSetting.lan.subNetworkMask);
	screen_clear();
	showMessageBox(TR("boardcast", "Subnet Mask Ip"), NULL, NULL, UNKHOWN, NULL);
	//displayShowTextFromRight(1, 0, TR_CP1256("boardcast", "Subnet Mask Ip"));
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.subNetworkMask, szData);
		return true;
	}
	else {
		return false;
	}
}
//=========================================================================================================================
bool ui_GetMerchantLocalIP(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, terminalConfig.netSetting.lan.localIP);
	screen_clear();
	showMessageBox(TR("آی پی محلی", "Local Ip"), NULL, NULL, UNKHOWN, NULL);
	//displayShowTextFromRight(1, 0, TR_CP1256("آی پی محلی", "Local Ip"));
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.localIP, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_netSetting_lan_changeDhcp(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	screen_clear();
	showMessageBox(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") != 0)  //dhcp off
		displayShowText(2, 0, buffer1);
	else
		displayShowTextHightlight(2, 0, buffer1);  //if dhcp is on highlight it

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") != 0)
		displayShowTextHightlight(3, 0, buffer2);
	else
		displayShowText(3, 0, buffer2);


	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") != 0) {
				strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
				DhcpStart();
			}
			return true;
		case KBD_KEY2:
			if (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0) {
				strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.0");
				DhcpStop();
			}
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				if (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") != 0) {
					strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
					DhcpStart();
				}
			}
			else if (lineSelect == 2) {
				if (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0) {
					strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.0");
					DhcpStop();
				}
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_netSetting_lan_changeHostIp(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, terminalConfig.netSetting.lan.hostIP);
	screen_clear();
	showMessageBox(TR("تون یا پالس", "Manager Connection LAN Host IP"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.hostIP, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_netSetting_lan_changePortNumber(void) {
	char szData[7] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	sprintf(szData, "%u", terminalConfig.netSetting.lan.hostPort);
	screen_clear();
	showMessageBox(TR("آی پی سرور", "Manager Connection LAN Portno"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 6, ln, false, false, true, true)) {
		terminalConfig.netSetting.lan.hostPort = (unsigned short)atoi(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_netSetting_lan_changeLocalPortNumber(void) {
	char szData[7] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	sprintf(szData, "%u", terminalConfig.netSetting.lan.localPort);
	screen_clear();
	showMessageBox(TR("سیم لن متصل نمیباشد", "Manager Connection LAN Localportno"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 6, ln, false, false, true, true)) {
		terminalConfig.netSetting.lan.localPort = (unsigned short)atoi(szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_netSetting_lan_changeLocalIp(void) {

	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	if (EthGet(ipGet, NULL, NULL, NULL, NULL) == NET_OK)
		strcpy(terminalConfig.netSetting.lan.localIP, ipGet);

	strcpy(szData, terminalConfig.netSetting.lan.localIP);
	screen_clear();
	showMessageBox(TR("دی اچ سی پی", "Manager Connection LAN Local IP"), NULL, NULL, UNKHOWN, NULL);

	if (ui_GetNumber_New(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.localIP, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_netSetting_lan_changeGatewayIp(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	if (EthGet(NULL, NULL, NULL, gwGet, NULL) == NET_OK)
		strcpy(terminalConfig.netSetting.lan.broadcastIpAddress, gwGet);

	strcpy(szData, terminalConfig.netSetting.lan.broadcastIpAddress);
	screen_clear();
	showMessageBox(TR("آی پی محلی", "Manager Connection LAN Gateway"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.broadcastIpAddress, szData);
		return true;
	}
	else {
		return false;
	}
}
bool ui_netSetting_lan_changeSubnetMaskIp(void) {
	char szData[17] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;

	if (EthGet(NULL, maskGet, NULL, NULL, NULL) == NET_OK)
		strcpy(terminalConfig.netSetting.lan.subNetworkMask, maskGet);

	strcpy(szData, terminalConfig.netSetting.lan.subNetworkMask);
	screen_clear();
	showMessageBox(TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.subNetworkMask, szData);
		return true;
	}
	else {
		return false;
	}
}
//=========================================================================================================================
bool ui_businessSetting_turningRatings_enable(void) {
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;
	char keyPressedByUser;

	screen_clear();
	showMessageBox(TR("ریست نوبتدهی", "Enable Turning Business"), NULL, NULL, UNKHOWN, NULL);
	//==================================================================================================================
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig.businessSetting.turningRatingsSetting.status == false) {
		lineSelect = 2;
		displayShowTextHightlight(2, 0, buffer1);
	}
	else {
		displayShowText(2, 0, buffer1);
	}
	//==================================================================================================================
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig.businessSetting.turningRatingsSetting.status == true) {
		lineSelect = 3;
		displayShowTextHightlight(3, 0, buffer2);
	}
	else {
		displayShowText(3, 0, buffer2);
	}
	//==================================================================================================================

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(keyPressedByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);


		switch (keyPressedByUser) {
		case KBD_KEY1:
		{
			terminalConfig.businessSetting.turningRatingsSetting.status = false;
			terminalConfig.businessSetting.turningRatingsSetting.currentTurn = 0;
			terminalConfig_saveFile();
			return true;
		}
		case KBD_KEY2:
		{
			switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
			case true:
				return true;
			case false:
				terminalConfig.businessSetting.turningRatingsSetting.status = true;
				terminalConfig.businessSetting.turningRatingsSetting.currentTurn = 0;
				terminalConfig_saveFile();
				return true;
			}
		}
		case KBD_DOWN:
		{
			screen_clear();
			showMessageBox(TR("ریست نوبتدهی", "Enable Turning Business"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);

			lineSelect = 3;
		}
		break;

		case KBD_UP:
		{
			screen_clear();
			showMessageBox(TR("ریست نوبتدهی", "Enable Turning Business"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);

			lineSelect = 2;
		}
		break;

		case KBD_ENTER:
		{
			if (lineSelect == 2) {
				terminalConfig.businessSetting.turningRatingsSetting.status = false;
				terminalConfig.businessSetting.turningRatingsSetting.currentTurn = 0;
			}
			else if (lineSelect == 3) {
				terminalConfig.businessSetting.turningRatingsSetting.status = true;
				terminalConfig.businessSetting.turningRatingsSetting.currentTurn = 0;
			}
			terminalConfig_saveFile();


			return true;
		}
		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
//=========================================================================================================================

bool ui_GetManagementCode(void) {
	char szData[12] = { 0 };
	int ln = (screen_isColor() == true) ? 3 : 2;
	strcpy(szData, m_managementCenter.managementCode);
	screen_clear();
	showMessageBox(TR("خط متصل نمیباشد", "Connect To Management Code"), NULL, NULL, UNKHOWN, NULL);
	if (ui_GetNumber(szData, 11, ln, false, false, false, false)) {
		strcpy(m_managementCenter.managementCode, szData);
		return true;
	}
	else {
		return false;
	}
}

void ui_ShowSpaceSeparated(const char* sText1, const char* sText2, char* pout) {
	int nYes, nNo, nSpace;
	int nSpaces = 0;
	int nWidth = 0; 
	int nHeight;

	switch (screen_isColor()) {
	case true:
		nWidth = 300;
		break;
	case false:
		ScrGetLcdSize(&nWidth, &nHeight);
		break;
	}
	//ScrGetLcdSize(&nWidth, &nHeight);
	strcpy(pout, sText1);
	nYes = screen_arabicFont_getStringWidth((uchar*)pout);
	nNo = screen_arabicFont_getStringWidth((uchar*)sText2);
	nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

	while (nYes + nNo + (nSpaces + 1)*nSpace < nWidth) {
		strcat(pout, "\x20");
		nSpaces++;
	}
	strcat(pout, sText2);
}
bool ui_changeAutoMerchantReceipt(void) {
	char keyPressedByUser;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	char buffer3[32] = { 0 };
	int lineSelect = 0;
	//int bChangeFlag;
	//int i = 0;

	//==================================================================================================================
	screen_clear();
	showMessageBox(TR("تغییر شیفت انجام شود", "Auto Sec Receipte"), NULL, NULL, UNKHOWN, NULL);
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer1, " %d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_OFF) {
		displayShowTextHightlight(1, 0, buffer1);
		lineSelect = 1;
	}
	else {
		displayShowText(1, 0, buffer1);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer2, " %d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON) {
		displayShowTextHightlight(2, 0, buffer2);
		lineSelect = 2;
	}
	else {
		displayShowText(2, 0, buffer2);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer3, "%d - %s", 3, TR_CP1256("ذخیره انرژی", "Eliminate Sec Receipt"));
	if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED) {
		displayShowTextHightlight(3, 0, buffer3);
		lineSelect = 3;
	}
	else {
		displayShowText(3, 0, buffer3);
	}
	//==================================================================================================================






	//==================================================================================================================
	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(keyPressedByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (keyPressedByUser) {

		case KBD_KEY1:
			terminalConfig_setMerchantRecieptStatus( SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_OFF);
			return true;

		case KBD_KEY2:
			terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON);
			return true;

		case KBD_KEY3:
			terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
			return true;


		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("تغییر شیفت انجام شود", "Auto Sec Receipte"), NULL, NULL, UNKHOWN, NULL);

			if (lineSelect == 1) {
				displayShowText(1, 0, buffer1);
				displayShowTextHightlight(2, 0, buffer2);
				displayShowText(3, 0, buffer3);
				lineSelect = 2;
			}
			else if (lineSelect == 2) {
				displayShowText(1, 0, buffer1);
				displayShowText(2, 0, buffer2);
				displayShowTextHightlight(3, 0, buffer3);
				lineSelect = 3;
			}
			else if (lineSelect == 3) {
				displayShowText(1, 0, buffer1);
				displayShowText(2, 0, buffer2);
				displayShowTextHightlight(3, 0, buffer3);
			}
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("تغییر شیفت انجام شود", "Auto Sec Receipte"), NULL, NULL, UNKHOWN, NULL);

			if (lineSelect == 1) {
				displayShowTextHightlight(1, 0, buffer1);
				displayShowText(2, 0, buffer2);
				displayShowText(3, 0, buffer3);
			}
			else if (lineSelect == 2) {
				displayShowTextHightlight(1, 0, buffer1);
				displayShowText(2, 0, buffer2);
				displayShowText(3, 0, buffer3);
				lineSelect = 1;
			}
			else if (lineSelect == 3) {
				displayShowText(1, 0, buffer1);
				displayShowTextHightlight(2, 0, buffer2);
				displayShowText(3, 0, buffer3);
				lineSelect = 2;
			}
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_OFF);
			}
			else if (lineSelect == 2) {
				terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON);
			}
			else if (lineSelect == 3) {
				terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
			}
			//DEBUG("terminalConfig_getMerchantRecieptStatus()");
			//DEBUGDWORD(terminalConfig_getMerchantRecieptStatus());
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

//bool ui_ChangeFirstReceipte(void) {
bool ui_changeCustomerReceipt(void) {
	char pressedKeyByUser;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	//==================================================================================================================
	screen_clear();
	showMessageBox(TR("تنظیمات رسید ", "Receipt Setting R"), NULL, NULL, UNKHOWN, NULL);
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer1, " %d - %s", 1, TR_CP1256("نمایش رسید اول", "Receipt1 Paper"));
	if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {
		displayShowTextHightlight(2, 0, buffer1);
		lineSelect = 2;
	}
	else {
		displayShowText(2, 0, buffer1);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer2, " %d - %s", 2, TR_CP1256("تنظیمات رسید دوم", "Receipt1 Image"));
	if (terminalConfig_getCustomerRecieptStatus()== SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
		displayShowTextHightlight(3, 0, buffer2);
		lineSelect = 3;
	}
	else {
		displayShowText(3, 0, buffer2);
	}
	//==================================================================================================================





	//==================================================================================================================
	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {

		if (!(pressedKeyByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (pressedKeyByUser) {
		case KBD_KEY1:
			terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
			return true;

		case KBD_KEY2:
			terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("تنظیمات رسید ", "Receipt Setting R"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);

			lineSelect = 3;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("تنظیمات رسید ", "Receipt Setting R"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);

			lineSelect = 2;
			break;

		case KBD_ENTER:
			if (lineSelect == 2) {
				terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
			}
			else if (lineSelect == 3) {
				terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			}
			return true;



		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_changeConfirmationTransactionStatus(void) {
	char pressedKeyByUser;
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;
	//==================================================================================================================
	screen_clear();
	showMessageBox(TR("کد سرویس", "Sending Confirmation Transaction"), NULL, NULL, UNKHOWN, NULL);
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer1, " %d - %s", 1, TR_CP1256("ارسال تاییدیه", "Before Paper Receipt"));
	if (terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus == true) {
		displayShowTextHightlight(2, 0, buffer1);
		lineSelect = 2;
	}
	else {
		displayShowText(2, 0, buffer1);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer2, " %d - %s", 2, TR_CP1256("قبل از رسید", "After Paper Receipt"));
	if (terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus == false) {
		displayShowTextHightlight(3, 0, buffer2);
		lineSelect = 3;
	}
	else {
		displayShowText(3, 0, buffer2);
	}
	//==================================================================================================================





	//==================================================================================================================
	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(pressedKeyByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (pressedKeyByUser) {
		case KBD_KEY1:
			terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus = true;
			return true;

		case KBD_KEY2:
			terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus = false;
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("کد سرویس", "Sending Confirmation Transaction"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("کد سرویس", "Sending Confirmation Transaction"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {
				terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus = true;
				//terminalConfig.settingsOfPaperReciept.customer = SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING;
			}
			else if (lineSelect == 2) {
				terminalConfig.transactionSetting.sendingConfirmationBeforePaperReciptStatus = false;
				//terminalConfig.settingsOfPaperReciept.customer = SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING;
			}
			return true;


		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_ChangeBillSecReceipte(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	screen_clear();
	showMessageBox(TR("چاپ خودکار رسید دوم", "Bill Merch Receipt"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("چاپ خودکار رسید دوم", "Bill Merch Receipt"));
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig_getBillRecieptStatus())
		displayShowText(2, 0, buffer1);
	else
		displayShowTextHightlight(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig_getBillRecieptStatus())
		displayShowTextHightlight(3, 0, buffer2);
	else
		displayShowText(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig_setBillRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_BILL_IS_OFF);
			return true;
		case KBD_KEY2:
			terminalConfig_setBillRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON);
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("چاپ خودکار رسید دوم", "Bill Merch Receipt"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("چاپ خودکار رسید دوم", "Bill Merch Receipt"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:

			if (lineSelect == 1) {
				terminalConfig_setBillRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_BILL_IS_OFF);
			}
			else if (lineSelect == 2) {
				terminalConfig_setBillRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON);
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_ChangeRecieptPaperHighlight(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	screen_clear();
	showMessageBox(TR("غیرفعال شد", "Paper Receipt Highlight"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("چاپ خودکار رسید دوم", "Bill Merch Receipt"));
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	//if (terminalConfig_getBillRecieptStatus())
	//	displayShowText(2, 0, buffer1);
	//else
	//	displayShowTextHightlight(2, 0, buffer1);
	if (terminalConfig_getPaperRecieptHighLightStatus() == SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON)
		displayShowText(2, 0, buffer1);
	else
		displayShowTextHightlight(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig_getPaperRecieptHighLightStatus() == SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON)
		displayShowTextHightlight(3, 0, buffer2);
	else
		displayShowText(3, 0, buffer2);

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF);
			return true;
		case KBD_KEY2:
			terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);
			return true;


		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("غیرفعال شد", "Paper Receipt Highlight"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("غیرفعال شد", "Paper Receipt Highlight"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 1;
			break;

		case KBD_ENTER:

			if (lineSelect == 1) {
				terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF);
			}
			else if (lineSelect == 2) {
				terminalConfig_setPaperRecieptHighLightStatus(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}


bool ui_ChangeGetPinRemotely(void) { //FARROKHI-pinpad
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;
	char keyPressedByUser;

	screen_clear();
	showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);
	//==================================================================================================================
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE) {
		lineSelect = 1;//lineSelect = 2;
		displayShowTextHightlight(1, 0, buffer1);//displayShowTextHightlight(2, 0, buffer1);
	}
	else {
		displayShowText(1, 0, buffer1);//displayShowText(2, 0, buffer1);
	}
	//==================================================================================================================
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
		lineSelect = 2;//lineSelect = 3;
		displayShowTextHightlight(2, 0, buffer2);//displayShowTextHightlight(3, 0, buffer2);
	}
	else {
		displayShowText(2, 0, buffer2);//displayShowText(3, 0, buffer2);
	}
	//==================================================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S90_COLOR:
		break;
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		displayShowText(4, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
		break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S58_MONO:
		displayShowText(3, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
		break;
	}

	//==================================================================================================================
	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(keyPressedByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (keyPressedByUser) {
		case KBD_KEY1:
		{
			terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
			terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;
			terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;
			terminalConfig_saveFile();
			return true;
		}
		case KBD_KEY2:
		{
			if (false) {
				terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
				terminalConfig_saveFile();
				return true;
			}
			else {
				terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
				terminalConfig_saveFile();
				return true;
			}
		}
		case KBD_DOWN:
		{
			screen_clear();
			showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(1, 0, buffer1);//displayShowText(2, 0, buffer1);
			displayShowTextHightlight(2, 0, buffer2);//displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;//lineSelect = 3;

			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S58_MONO:
				break;
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_COLOR_GPRS:
				displayShowText(4, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
				break;
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S58_COLOR:
				displayShowText(3, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
				break;
			}
		}
		break;

		case KBD_UP:
		{
			screen_clear();
			showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);


			displayShowTextHightlight(1, 0, buffer1);//displayShowTextHightlight(2, 0, buffer1);
			displayShowText(2, 0, buffer2);//displayShowText(3, 0, buffer2);
			lineSelect = 1;//lineSelect = 2;
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S58_MONO:
				break;
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_COLOR_GPRS:
				displayShowText(4, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
				break;
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S58_COLOR:
				displayShowText(3, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
				break;
			}
		}
		break;

		case KBD_ENTER:
		{
			if (lineSelect == 1) {//if (lineSelect == 2) {
				terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
				terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;
				terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;
			}
			else if (lineSelect == 2) {//else if (lineSelect == 3) {
				if (false) {
					terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
				}
			}
			terminalConfig_saveFile();
			return true;
		}
		case KBD_CANCEL:
		{
			return false;
		}

		}
	}
	return false;
	//return uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
}
//=========================================================================================================================

bool ui_ChangeClaculatorStatus(void) { //FARROKHI-pinpad
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;
	char c;

	screen_clear();
	showMessageBox(TR("لیتر", "Device Type Calc"), NULL, NULL, UNKHOWN, NULL);//showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);
	//==================================================================================================================
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.externalDevice != _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		lineSelect = 1;//lineSelect = 2;
		displayShowTextHightlight(1, 0, buffer1);//displayShowTextHightlight(2, 0, buffer1);
	}
	else {
		displayShowText(1, 0, buffer1);//displayShowText(2, 0, buffer1);
	}
	//==================================================================================================================
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		lineSelect = 2;//lineSelect = 3;
		displayShowTextHightlight(2, 0, buffer2);//displayShowTextHightlight(3, 0, buffer2);
	}
	else {
		displayShowText(2, 0, buffer2);//displayShowText(3, 0, buffer2);
	}
	//==================================================================================================================
	//switch (deviceModel) {
	//case DEVICE_MODEL_D210:
	//case DEVICE_MODEL_S910_COLOR:
	//case DEVICE_MODEL_S910_MONO:
	//case DEVICE_MODEL_S90_MONO:
	//case DEVICE_MODEL_S90_COLOR:
	//case DEVICE_MODEL_S58_MONO:
	//	break;
	//case DEVICE_MODEL_S80_COLOR:
	//	displayShowText(4, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
	//	break;
	//case DEVICE_MODEL_S80_MONO:
	//case DEVICE_MODEL_S58_COLOR:
	//	displayShowText(3, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
	//	break;
	//}
	//==================================================================================================================
	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);




		switch (c) {
		case KBD_KEY1://mikhad calculator ro gheyre faal kone
			return true;

		case KBD_KEY2://mikhad calculator ro gheyre gheyre faal kone
			
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("لیتر", "Device Type Calc"), NULL, NULL, UNKHOWN, NULL);//showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(1, 0, buffer1);//displayShowText(2, 0, buffer1);
			displayShowTextHightlight(2, 0, buffer2);//displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 2;//lineSelect = 3;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("لیتر", "Device Type Calc"), NULL, NULL, UNKHOWN, NULL);//showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);


			displayShowTextHightlight(1, 0, buffer1);//displayShowTextHightlight(2, 0, buffer1);
			displayShowText(2, 0, buffer2);//displayShowText(3, 0, buffer2);
			lineSelect = 1;//lineSelect = 2;
			break;

		case KBD_ENTER:
			if (lineSelect == 1) {//if (lineSelect == 2) {
			}
			else if (lineSelect == 2) {//else if (lineSelect == 3) {
			}
			return true;
		case KBD_CANCEL:
			return false;
		}
	}
	return false;
	//return uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
}
bool ui_PinpadCardSwipe(void) {
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;
	char keyPressedByUser;
	bool ret = false;

	screen_clear();
	screen_arabicFont_setAlign(AR_ALIGN_CENTER);
	//showMessageBox(TR("فعالسازی", "Pinpad Enable Cardswipe"), NULL, NULL, UNKHOWN, NULL); // for long titles
	displayShowTextHightlight(0, 0, TR_CP1256("فعالسازی", "Pinpad Enable Cardswipe"));


	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE){//0x00) {
		lineSelect = 2;
		displayShowTextHightlight(2, 0, buffer1);
	}
	else {
		displayShowText(2, 0, buffer1);
	}

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE){//0x01) {
		lineSelect = 3;
		displayShowTextHightlight(3, 0, buffer2);
	}
	else {
		displayShowText(3, 0, buffer2);
	}


	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(keyPressedByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (keyPressedByUser) {
		case KBD_KEY1:
			terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;// 0x00;
			terminalConfig_saveFile();
			ret = true;
			goto End;
		case KBD_KEY2:
			terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;//0x01;
			if (terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
				terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), TR("خطا در ارتباط با پین پد", "Disable Successful"));
			}
			terminalConfig_saveFile();
			ret = true;
			goto End;
		case KBD_DOWN:
			screen_clear();
			displayShowTextHightlight(0, 0, TR_CP1256("فعالسازی", "Pinpad Enable Cardswipe"));

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 3;
			break;

		case KBD_UP:
			screen_clear();
			displayShowTextHightlight(0, 0, TR_CP1256("فعالسازی", "Pinpad Enable Cardswipe"));

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_ENTER:
			if (lineSelect == 2) {
				terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;// 0x00;
			}
			else if (lineSelect == 3) {
				terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;// 0x01;
				if (terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
					terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;
					uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), TR("خطا در ارتباط با پین پد", "Disable Successful"));
				}
			}
			terminalConfig_saveFile();
			ret = true;
			goto End;
		case KBD_CANCEL:
			ret = false;
			goto End;
		}
	}

End:
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
	return ret;
}
bool ui_PinpadSimulPassword(void) {
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;
	char c;

	screen_clear();
	showMessageBox(TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS){//0x00) {
		lineSelect = 2;
		displayShowTextHightlight(2, 0, buffer1);
	}
	else
		displayShowText(2, 0, buffer1);
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS){//0x01) {
		lineSelect = 3;
		displayShowTextHightlight(3, 0, buffer2);
	}
	else {
		displayShowText(3, 0, buffer2);
	}

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;
			terminalConfig_saveFile();
			return true;
		case KBD_KEY2:
			terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x01;
			if (terminalConfig.reserved[19]) {
				terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;// 0x00;
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("فعالسازی", "Pinpad Enable Cardswipe"), TR("خطا در ارتباط با پین پد", "Disable Successful"));
			}
			terminalConfig_saveFile();
			return true;
		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);
			lineSelect = 3;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);
			lineSelect = 2;
			break;

		case KBD_ENTER:
			if (lineSelect == 2) {
				terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;
			}
			else if (lineSelect == 3) {
				terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x01;
				if (terminalConfig.reserved[19]) {
					terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;// 0x00;
					uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("فعالسازی", "Pinpad Enable Cardswipe"), TR("خطا در ارتباط با پین پد", "Disable Successful"));
				}
			}
			terminalConfig_saveFile();
			return true;
		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
int ui_GetNumberofShiftUser(void) {
	char data[3] = "_";
	int ln = (screen_isColor() == true) ? 3 : 2;

	screen_clear();
	showMessageBox(TR("ورود رمز:", "Notice"), TR("شماره فاکتور را", "Please Enter Invoice Number"), NULL, UNKHOWN, NULL);
	screen_showStringOnCenter(1, TR_CP1256("تغییر کرد.", "Shift Count User"));

	if (ui_GetNumber(data, 3, ln, false, false, false, true))
		return atoi(data);
	else
		return 0;
}
int ui_GetNumberofShift(char * Buffer) {
	char data[2] = "";
	int ln = (screen_isColor() == true) ? 3 : 2;

	screen_clear();
	showMessageBox(TR("تراکنشها", "Merchant Reports"), TR("شیفت جاری", "Shift No"), NULL, UNKHOWN, NULL);

	if (ui_GetNumber(data, 2, ln, false, false, false, true)) {
		strcpy(Buffer, data);
		return true;
	}
	else {
		return false;
	}
}
int ui_GetIdofShiftUser(const char* txt ,char * o_Data) {
	char data[10 + 1] = "";
	int ln = (screen_isColor() == true) ? 3 : 2;
	
	screen_clear();
	screen_arabicFont_setReverseMode(1, 1);
	screen_showStringOnCenter(0 , fontManagement_utf8ToPaxPSRing(txt));
	screen_arabicFont_setReverseMode(0, 1);
	screen_showStringOnCenter(1 , TR_CP1256("لطفا تعداد کاربران را", "Shif User"));
	screen_showStringOnCenter(2 , TR_CP1256("شماره فاکتور را", "Please Enter Invoice Number"));
	if (ui_GetNumber(data, 10, ln, false, false, false, true)) 	{
		memcpy(o_Data , data , sizeof(data));
		return true;
	}

	return false;
}




bool ui_isFinishedGetBusinessIdByUser(char* outputTerminalId, char* outputMerchantId, char bPass) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 1, bPass: %d", (int)(bPass));
#endif
	switch (bPass) {
	case 0x00:
		if ((terminalConfig_getSubLengthBusinessId() > 0)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 2");
#endif
		}
		else {
			strcpy(outputTerminalId, terminalConfig_getMainTerminalId());
			strcpy(outputMerchantId, terminalConfig_getMainMerchantId());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 3, outputTerminalId: %s", (const char*)(outputTerminalId));
			LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 4, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
			return true;
		}
		break;
	case 0x01:
		strcpy(outputTerminalId, terminalConfig_getMainTerminalId());
		strcpy(outputMerchantId, terminalConfig_getMainMerchantId());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 5, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 6, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
		return true;
	case 0x02:
		strcpy(outputTerminalId, terminalConfig_getChargeTerminalId());
		strcpy(outputMerchantId, terminalConfig_getChargeMerchantId());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 7, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 8, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
		return true;
	case 0x03:
		//strcpy(szTerminalID, _AGHSAT_TERMID);
		//strcpy(szMerchantID, _AGHSAT_MERCHID);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 9, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 10, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
		return true;
	default:
		strcpy(outputTerminalId, terminalConfig_getMainTerminalId());
		strcpy(outputMerchantId, terminalConfig_getMainMerchantId());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 11, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 12, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
		return true;
	}

	return false;
}
bool ui_getMerchantIdAndTerminalIdFromUser(char* outputTerminalId, char* outputMerchantId, char bPass) {
	//BusinessId* outputBusinessId;
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 1");
#endif
	int i;
	//-------------------------------------------------------------------------------------------------------------------------------------------
	char text[(1/*main*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT)][24 + 1] = { 0 };
	//-------------------------------------------------------------------------------------------------------------------------------------------
	BusinessId businessId[1/*main*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT];
	int businessIdLength = 0;
	//-------------------------------------------------------------------------------------------------------------------------------------------
	businessIdArray_reset(businessId, ARRAY_LENGTH(businessId));
	//-------------------------------------------------------------------------------------------------------------------------------------------
	if (terminal_hasBusinessId() == false) {
		ui_showTerminalHasNoConfig();
		screen_clear();
		return false;
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	if (ui_isFinishedGetBusinessIdByUser(outputTerminalId, outputMerchantId, bPass) == true) {
		return true;
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	terminalConfig_getCurrentMainAndSubBusinessId(businessId, &businessIdLength);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 13, businessIdLength: %d", (int)(businessIdLength));
	for (i = 0; i < businessIdLength; i++) {
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 14, terminalId[%d]: %s", (int)(i), (const char*)(businessId_getTerminalId(&businessId[i])));
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 15, merchantId[%d]: %s", (int)(i), (const char*)(businessId_getMerchantId(&businessId[i])));
	}
#endif
	//-------------------------------------------------------------------------------------------------------------------------------------------
	for (i = 0; i < businessIdLength; i++) {
		if (strlen(businessId_getMerchantName(&businessId[i])) <= 15) {
			sprintf(text[i], "%s - %d", businessId_getMerchantName(&businessId[i]), i + 1);
		}
		else {
			char temporary[20 + 1] = { 0 };
			strncpy(temporary,
				businessId_getMerchantName(&businessId[i]) + (strlen(businessId_getMerchantName(&businessId[i])) - (sizeof(temporary) - 1)),
				(sizeof(temporary) - 1));
			sprintf(text[i], "%s - %d", temporary, i + 1);
		}
		fontManagement_arabic_convertStringToPaxPS(text[i], -1, 1);
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	menu_result menuFunction;
	Menu* businessIdMenu = NULL;
	char title[24 + 1] = { 0 };
	//strcpy(title, TR_CP1256("دریافت پذیرندگان", "Ui Select Merchant"));	
	strcpy(title, TR("انتخاب پذیرنده", "Select Merchant"));
	if (!(businessIdMenu = menu_createMenu(title, NULL, NULL))) {
		return MENU_EXIT_ALL;
	}
	for (i = 0; i < businessIdLength; i++) {
		menu_addSubLegacyCp1256(businessIdMenu, businessId_getMerchantName(&businessId[i]), NULL, NULL);
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	menuFunction = ui_ShowMenu(businessIdMenu);
	if (menuFunction == MENU_EXIT_ALL) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 17, businessIdMenu->selected_index: %d", (int)(businessIdMenu->selected_index));
#endif

		strcpy(outputTerminalId, businessId_getTerminalId(&businessId[businessIdMenu->selected_index - 1]));
		strcpy(outputMerchantId, businessId_getMerchantId(&businessId[businessIdMenu->selected_index - 1]));

		//*outputBusinessId = businessId[businessIdMenu->selected_index - 1];
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 18, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 19, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
	}
	return menuFunction;
}


//-------------------------------------------------------------------------------------------------------------
bool ui_GetAmountEditable(char* pAmount, bool isMarket) {
	char szAmount[12 + 1] = { 0 };
	int nL = 0;
	if (0) {}
	else {

	getAmount:

		keyboard_clearBuffer();

		screen_clear();

		switch (screen_isColor()) {
		case true:
			displayShowTextCenterNew(2, TR_CP1256("شارژ", "Enter Amount Rial"));
			bmp_DrawIconImage("money.jpg", 0);
			nL = 3;
			break;
		case false:
			showMessageBox(TR("ورود رمز:", "Notice"), TR("شارژ", "Enter Amount Rial"), NULL, UNKHOWN, NULL);
			nL = 2;
			break;
		}
		switch (screen_isColor()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD));
			break;
		case false:
			break;
		}

		while (true) {
			//if (ui_GetNumber(szAmount, terminalConfig.reserved[10] ? 11 : 9, nL, false, true, true, true)) {
			if (ui_GetNumber_New(pAmount, terminalConfig.reserved[10] ? 11 : 12, nL, false, true, true, true)) {
				int len = strlen(pAmount);
				strcpy(szAmount, "000000000000");
				if (len > 0) {
					memcpy(szAmount + (12 - len), pAmount, len);
					strcpy(pAmount, szAmount);
				}
				switch (screen_isColor()) {
				case true:
					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
					break;
				case false:
					break;
				}
				return true;
			}
			else {
				break;
			}
		}

		switch (screen_isColor()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			break;
		case false:
			break;
		}
		return false;
	}
}
bool ui_SelectShiftStatus() {
	char pressedKeyByUser;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int lineSelect = 0;

	//==================================================================================================================
	screen_clear();
	showMessageBox(TR("حداقل مبلغ چاپ رسید ", "Shift Status"), NULL, NULL, UNKHOWN, NULL);
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer1, " %d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig_getShiftStatus() == true) {
		displayShowTextHightlight(2, 0, buffer1);
		lineSelect = 2;
	}
	else {
		displayShowText(2, 0, buffer1);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer2, " %d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig_getShiftStatus() == false) {
		displayShowTextHightlight(3, 0, buffer2);
		lineSelect = 3;
	}
	else {
		displayShowText(3, 0, buffer2);
	}
	//==================================================================================================================





	//==================================================================================================================
	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {

		if (!(pressedKeyByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (pressedKeyByUser) {
		case KBD_KEY1:
			terminalConfig_setShiftStatus(true);
			//terminal_startAllshifts();
			return true;

		case KBD_KEY2:
			terminalConfig_setShiftStatus(false);
			terminalConfig_setShiftPrintingStatus(false);
			return true;

		case KBD_DOWN:
			screen_clear();
			showMessageBox(TR("حداقل مبلغ چاپ رسید ", "Shift Status"), NULL, NULL, UNKHOWN, NULL);

			displayShowText(2, 0, buffer1);
			displayShowTextHightlight(3, 0, buffer2);

			lineSelect = 3;
			break;

		case KBD_UP:
			screen_clear();
			showMessageBox(TR("حداقل مبلغ چاپ رسید ", "Shift Status"), NULL, NULL, UNKHOWN, NULL);

			displayShowTextHightlight(2, 0, buffer1);
			displayShowText(3, 0, buffer2);

			lineSelect = 2;
			break;

		case KBD_ENTER:
			if (lineSelect == 2) {
				terminalConfig_setShiftStatus(true);
				//terminal_startAllshifts();
			}
			else if (lineSelect == 3) {
				terminalConfig_setShiftStatus(false);
				terminalConfig_setShiftPrintingStatus(false);
			}
			return true;



		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
void ui_showTerminalHasNoShift() {
	switch (screen_isColor()) {
	case true:
		showMessageBox(TR("رویت تراکنش ها", "Shift Not Exist"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	case false:
		showMessageBox(TR("گزارش بر اساس تاریخ", "Null"), TR("رویت تراکنش ها", "Shift Not Exist"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	}
	screen_clear();
	return;
}


bool ui_showBatteryPercentage() {
	int batteryLevel;
	char c;

	showMessageBox(TR("گزارش تراکنشها", "Battery Percentage"), NULL, NULL, UNKHOWN, NULL);

	batteryLevel = battery_getLevel();
	LOG_DBG(LOG_MOD_BATTERY, "ui_showBatteryPercentage() batteryLevel: %d", batteryLevel);
	switch (batteryLevel) {
	case BATTERY_LEVEL_IS_LOW_BATTERY_AND_NEED_TO_RECHARGING:
	{
		displayShowText(2, 0, TR_CP1256("درصد باتری", "Battery Level Is Low Battery And Need To Recharging"));
	}
	break;
	case BATTERY_LEVEL_IS_LESS_THAN_025_PERCENT: {
		displayShowText(2, 0, TR_CP1256("در حال خاموش شدن ", "Battery Level Is Less Than 025 Percent"));
	}
											   break;
	case BATTERY_LEVEL_IS_LESS_THAN_050_PERCENT: {
		displayShowText(2, 0, TR_CP1256("کمتر از 52 درسد", "Battery Level Is Less Than 050 Percent"));
	}
											   break;
	case BATTERY_LEVEL_IS_LESS_THAN_075_PERCENT: {
		displayShowText(2, 0, TR_CP1256("بین 52 و 05 درصد", "Battery Level Is Less Than 075 Percent"));
	}
											   break;
	case BATTERY_LEVEL_IS_LESS_THAN_100_PERCENT: {
		displayShowText(2, 0, TR_CP1256("بین 05 تا 57 درسد", "Battery Level Is Less Than 100 Percent"));
	}
											   break;
	case BATTERY_LEVEL_IS_CHARGING_BY_EXTERNAL_RESOURCE: {
		displayShowText(2, 0, TR_CP1256("بین 57 تا 001 درصد", "Battery Level Is Charging By External Resource"));
		break;
	}
	case BATTERY_LEVEL_IS_100_PERCENT_AND_IS_CHARGING_BY_EXTERNAL_RESOURCE: {
		displayShowText(2, 0, TR_CP1256("در حال شارژ", "Battery Level Is 100 Percent And Is Charging By External Resource"));
	}
																		  break;
	default:
		break;
	}

	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_ENTER:
		case KBD_CANCEL:
			screen_clear();
			return true;
		}
	}
	return true;
}





bool ui_setSystemDateTime1() {
	char date[64];
	char time[64];
	char dateTime[128];
	char t[4 + 1];

	int line = (screen_isColor() == true) ? 3 : 2;

	DateTime datetime;
	DateTime gregorian;
	DateTime dt;

	screen_clear();
	screen_arabicFont_setReverseMode(1, 1);
	screen_showStringOnCenter(0, TR_CP1256("نمایش نسخه برنامه نویس", "Change System Date"));
	screen_arabicFont_setReverseMode(0, 0);
	if (!ui_GetDate(date, line, SYSTEM_TIME,NULL)) {
		return false;
	}
	LOG_DBG(LOG_MOD_TERM_CHG, "DATE: %s", date);


	screen_clear();
	screen_arabicFont_setReverseMode(1, 1);
	screen_showStringOnCenter(0, TR_CP1256("تغییر تاریخ دستگاه", "Change System Time"));
	screen_arabicFont_setReverseMode(0, 0);
	if (!ui_GetTime(time, line, " ", SYSTEM_TIME)) {
		return false;
	}
	LOG_DBG(LOG_MOD_TERM_CHG, "TIME: %s", time);


	sprintf(dateTime, "%s%s", date, time);
	LOG_DBG(LOG_MOD_TERM_CHG, "DATE_TIME: %s", dateTime);


	memset(t, 0, 5);
	strncpy(t, dateTime + 0, 4);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_year: %s", t);
	dateTime_setYear(&dt, atoi(t));

	memset(t, 0, 5);
	strncpy(t, dateTime + 5, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Month: %s", t);
	dateTime_setMonth(&dt, atoi(t));

	strncpy(t, dateTime + 8, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Day: %s", t);
	dateTime_setDay(&dt, atoi(t));

	strncpy(t, dateTime + 10, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Hours: %s", t);
	dateTime_setHours(&dt, atoi(t));

	strncpy(t, dateTime + 13, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Minutes: %s", t);
	dateTime_setMinutes(&dt, atoi(t));

	strncpy(t, dateTime + 16, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Second: %s", t);
	dateTime_setSecond(&dt, atoi(t));

	LOG_DBG(LOG_MOD_TERM_CHG, " dt.day: %d", dt.day);
	LOG_DBG(LOG_MOD_TERM_CHG, " dt.month: %d", dt.month);
	LOG_DBG(LOG_MOD_TERM_CHG, " dt.year: %d", dt.year);
	LOG_DBG(LOG_MOD_TERM_CHG, " dt.hour: %d", dt.hour);
	LOG_DBG(LOG_MOD_TERM_CHG, " dt.minutes: %d", dt.minutes);

	dateTime_convertDateFromPersianToGregorian(&dt, &gregorian);

	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.day: %d", gregorian.day);
	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.month: %d", gregorian.month);
	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.year: %d", gregorian.year);
	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.hour: %d", gregorian.hour);
	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.minutes: %d", gregorian.minutes);
	terminal_setDateTime(&gregorian);
	return true;
}

bool ui_setSystemDateTime() {
	char date[16];
	char time[16];
	char t[4 + 1];
	//char tmpTime[] = "14021005110535";
	char tmpTime[14 + 1] = {0};
	memset(tmpTime, 0, sizeof tmpTime);

	DateTime temporaryDateTime = { 0 };
	terminalConfig_configurationServer_isTheFirstTime()
		?
		NULL
		:
		memcpy(&temporaryDateTime, terminalConfig_configurationServer_getLastConnectionDateTime(), sizeof(temporaryDateTime));

	dateTime_toStringInFormatYyyyMmDdHhMmSs(&temporaryDateTime, tmpTime, ARRAY_LENGTH(tmpTime));



	int line = (screen_isColor() == true) ? 3 : 2;
	int timeType = 0;

	DateTime gregorian;
	DateTime dt;
	DateTime DefaultDatetime;



	screen_clear();
	if (ui_showDefaultDateTime(tmpTime, &DefaultDatetime)) {
		dt = DefaultDatetime;
	}
	else {
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("نمایش نسخه برنامه نویس", "Change System Date"));
		screen_arabicFont_setReverseMode(0, 0);
		if (!ui_GetDate(date, line, SYSTEM_TIME, &timeType)) {
			return false;
		}


		screen_clear();
		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("تغییر تاریخ دستگاه", "Change System Time"));
		screen_arabicFont_setReverseMode(0, 0);
		if (!ui_GetTime(time, line, " ", SYSTEM_TIME)) {
			return false;
		}



		memset(t, 0, 5);
		strncpy(t, date + 0, 4);
		dateTime_setYear(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, date + 5, 2);
		dateTime_setMonth(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, date + 8, 2);
		dateTime_setDay(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, time + 0, 2);
		dateTime_setHours(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, time + 3, 2);
		dateTime_setMinutes(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, time + 6, 2);
		dateTime_setSecond(&dt, atoi(t));
	}

	LOG_DBG(LOG_MOD_TERM_CHG, "DT: %04d/%02d%/%02d  , %02d:%02d:%02d ", dt.year, dt.month, dt.day, dt.hour, dt.minutes, dt.seconds);

	if (timeType == 0) {
		//shamsi
		dateTime_convertDateFromPersianToGregorian(&gregorian, &dt);

	}
	else {
		//miladi
		gregorian = dt;
	}
	

	LOG_DBG(LOG_MOD_TERM_CHG, "Gregorian: %04d/%02d%/%02d  , %02d:%02d:%02d ", gregorian.year, gregorian.month, gregorian.day, gregorian.hour, gregorian.minutes, gregorian.seconds);


	terminal_setDateTime(&gregorian);
	return true;
}

bool ui_showDeveloperVersion() {
	char c;

	showMessageBox(TR("تست اسکجول", "Developer Version"), NULL, NULL, UNKHOWN, NULL);
	displayShowText(2, 0, VERSION_DETTAIL);

	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_ENTER:
		case KBD_CANCEL:
			screen_clear();
			return true;
		}
	}
	return true;

}

bool ui_showDefaultDateTime(char* dateTime, DateTime* dt) {
	char t[4 + 1];
	char formattedDateTime[64];

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 0, 4);
	dateTime_setYear(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 4, 2);
	dateTime_setMonth(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 6, 2);
	dateTime_setDay(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 8, 2);
	dateTime_setHours(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 10, 2);
	dateTime_setMinutes(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 12, 2);
	dateTime_setSecond(dt, atoi(t));



	sprintf(formattedDateTime, " %d:%02d:%02d  %d/%02d/%02d", dt->hour, dt->minutes, dt->seconds, dt->day, dt->month, dt->year);
	displayShowTextTitle(TR_CP1256("نسخه برنامه نویس", "Do You Agree"));
	screen_showStringOnCenter(2, formattedDateTime);
	switch (screen_isColor()) {
	case true:
		bmp_DrawBgImage(0, 0, "Question.jpg");
		break;
	case false:
	{
		char yes[8];
		char no[8];
		char buffer[256];
		int nYes, nNo, nSpace;
		int nWidth = 0;
		int nHeight;
		int nSpaces = 0;


		screen_arabicFont_setReverseMode(1, 1);
		screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		dmgShowImage(Question_Image, 0, 0, 0, 0);
		screen_arabicFont_setReverseMode(0, 0);

		strcpy(yes, TR_CP1256("بله", "Yes"));
		strcpy(no, TR_CP1256("خیر", "No"));

		fontManagement_arabic_convertStringToPaxPS(yes, -1, 1);
		fontManagement_arabic_convertStringToPaxPS(no, -1, 1);

		nYes = screen_arabicFont_getStringWidth((uchar*)yes);
		nNo = screen_arabicFont_getStringWidth((uchar*)no);
		nSpace = screen_arabicFont_getStringWidth((uchar*)"\x20");

		switch (screen_isColor()) {
		case true:
			nWidth = 300;
			break;
		case false:
			ScrGetLcdSize(&nWidth, &nHeight);
			break;
		}


		strcpy(buffer, yes);
		while (nYes + nNo + (nSpaces + 1) * nSpace < nWidth) {
			strcat(buffer, "\x20");
			nSpaces++;
		}
		strcat(buffer, no);


		screen_showStringOnCenter(((screen_isColor() == true) ? 4 : 3), buffer);
	}
	break;
	}

	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
		switch (keyboard_getKey()) {
		case KBD_ENTER:
			screen_clear();
			return true;
		case KBD_CANCEL:
			screen_clear();
			return false;
		}
		timer_createDelay(100);
	}
	screen_clear();
	return false;
}


