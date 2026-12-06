#include "../Inc/Utility.h"
#include <Common.h>
//==================================================================================================

unsigned char sRev1[] = {
0x03,
0x00,0x18, 
   0xfe,0xff,0x07,0x03,0x03,0x03,0x03,0x03,0x83,0xc3,0xc3,0xc0,0xe0,0xe0,0xe0,0xe0,
   0xfe,0xfe,0xfc,0xf8,0xf0,0xe0,0xc0,0x80,
0x00,0x18, 
   0xff,0xff,0x00,0x00,0x00,0x18,0x0e,0x0f,0x07,0x07,0x03,0x03,0x03,0x03,0x03,0x03,
   0x3b,0x3f,0x1f,0x0f,0xc7,0xc3,0x01,0x00,
0x00,0x18, 
   0x1f,0x3f,0x3c,0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
   0x30,0x30,0x30,0x38,0x3f,0x3f,0x00,0x00 
};
unsigned char sSuccess[] = {
0x05,
0x00,0x26,
   0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0xc0,0xe0,0xe0,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x26,
   0x00,0x00,0xfe,0xff,0x03,0x03,0x03,0x83,0x83,0x83,0x03,0x03,0x03,0x03,0x03,0x03,
   0x03,0x83,0xc0,0xf0,0xf8,0xfc,0x7e,0x1f,0x0f,0xe7,0xf3,0x01,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x26,
   0x00,0x00,0xff,0xff,0x00,0x00,0x00,0x07,0x0f,0x1f,0x3f,0xfe,0xfc,0xf8,0xe0,0xf8,
   0xfe,0xff,0x7f,0x1f,0x07,0x01,0x00,0x00,0x00,0xff,0xff,0x00,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x26,
   0x00,0x00,0xff,0xff,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x81,0x9f,0x9f,0x9f,0x9f,
   0x87,0x81,0x80,0x80,0x80,0x80,0x80,0x80,0xc0,0xff,0x7f,0x00,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x26,
   0x00,0x00,0x00,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
   0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00
};

unsigned char sConnect[] = {
	0x02,
	0x00,0x14, 
	0x00,0x00,0x00,0x00,0xfe,0x82,0x82,0x82,0x82,0x82,0x82,0x82,0x82,0x82,0xfe,0x00,
	0x00,0x00,0x00,0x00,
	0x00,0x14, 
	0x00,0x00,0x30,0x30,0x30,0x30,0x00,0x78,0x7b,0x7b,0x7b,0x78,0x00,0x30,0x30,0x30,
	0x30,0x00,0x00,0x00 
};
unsigned char sSafFull_Image[] = {
	0x02,
	0x00,0x0f, 
	0x00,0x00,0x00,0x00,0x20,0x30,0xf8,0xfc,0xf8,0x30,0x20,0x00,0x00,0x00,0x00,
	0x00,0x0f, 
	0x00,0x1e,0x10,0x10,0x10,0x10,0x17,0x17,0x17,0x10,0x10,0x10,0x10,0x1e,0x00 
};

unsigned char Question_Image[] = {
	0x02,
0x00,0x14, 
   0xff,0x01,0x01,0x01,0x01,0x01,0x01,0x79,0x7d,0xe5,0x85,0x35,0x39,0x01,0x01,0x01,
   0x01,0x01,0x01,0xff,
0x00,0x14, 
   0xff,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x98,0x9b,0x80,0x80,0x80,0x80,0x80,
   0x80,0x80,0x80,0xff 
};

unsigned char Cancle_Image[]={
   0x02,
   0x00,0x13, 
   0xff,0x01,0x01,0x01,0x01,0x19,0x39,0x71,0xe1,0xc1,0xe1,0x71,0x39,0x19,0x01,0x01,
   0x01,0x01,0xff,
   0x00,0x13, 
   0xff,0x80,0x80,0x80,0x80,0x8c,0x8e,0x87,0x83,0x81,0x83,0x87,0x8e,0x8c,0x80,0x80,
   0x80,0x80,0xff 
};

unsigned char Message_Image[]={
	0x02,
	0x00,0x14, 
	0xff,0x03,0x05,0x09,0x11,0x21,0x41,0x81,0x01,0x01,0x01,0x01,0x81,0x41,0x21,0x11,
	0x09,0x05,0x03,0xff,
	0x00,0x14, 
	0xff,0xe0,0xd0,0xc8,0xc4,0xc2,0xc1,0xc0,0xc1,0xc2,0xc2,0xc1,0xc0,0xc1,0xc2,0xc4,
    0xc8,0xd0,0xe0,0xff 
};

unsigned char m_sCurved_arrow_1[] = {
0x02,
0x00,0x10, 
   0x02,0x02,0x02,0x02,0x06,0x0e,0x3c,0xfc,0xf8,0xf8,0xe0,0x00,0x00,0x00,0x00,0x00,
   
0x00,0x10, 
   0x00,0x00,0x00,0x01,0x03,0x07,0x0f,0x1f,0x3f,0x7f,0x3f,0x1f,0x0f,0x07,0x03,0x00 
   
};
unsigned char Ok_Image[]={
	0x02,
0x00,0x13, 
   0xff,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x81,0xc1,0xe1,0x71,0x39,0x19,0x01,
   0x01,0x01,0xff,
0x00,0x13, 
   0xff,0xc0,0xc0,0xc0,0xc7,0xce,0xdc,0xce,0xc7,0xc3,0xc1,0xc0,0xc0,0xc0,0xc0,0xc0,
   0xc0,0xc0,0xff 
};
int	dmgDisplayTextAtLine(unsigned long i_dwLine, unsigned long i_dwColumn, char * i_lpszText, unsigned long i_wFlags) {
	int fRet = SUCCESSFULL, iLen = 0;
	char szDisplayText[120] = { 0 };
	char szDisplayBuf[125] = { 0 };
	char szBuffer[200] = { 0 };
	unsigned char iLine = 0;
	unsigned char byReverseFlag = false;
	unsigned char byLineSz = 0;
	unsigned char byLineRation = 2;
	int textSize = 25;//TUI_DSP_FONT_SIZE;


	memset(szDisplayText, 0, sizeof(szDisplayText));
	strcpy(szDisplayText, i_lpszText);
	//ArNumberType(0);

	memset(szBuffer, 0, sizeof(szBuffer));
	memset(szDisplayBuf, 0, sizeof(szDisplayBuf));


	//d.r
	switch (deviceModel) {
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S58_COLOR:
		byLineSz = 16;
		break;
	case DEVICE_MODEL_D210_COLOR:
		byLineSz = 2 * 16;
		break;
	default:
		byLineSz = 16;
		break;
	}
	iLine = (unsigned char)i_dwLine;

	switch (iLine) {
	case 0:
		iLine = 0;
		break;
	case 1:
		iLine = byLineSz;
		break;
	case 2:
		iLine = byLineSz * 2;
		break;
	case 3:
		iLine = byLineSz * 3;
		break;
	case 4:
		iLine = byLineSz * 4;
		break;
	case 5:
		iLine = byLineSz * 5;
		break;
	case 6:
		iLine = byLineSz * 6;
		break;
	case 7:
		iLine = byLineSz * 7;
		break;
	case 8:
		iLine = byLineSz * 8;
		break;
	}



	if (i_wFlags & DSP_REVERSE) {
		screen_arabicFont_setReverseMode(1, 1);
	}
	else {
		screen_arabicFont_setReverseMode(0, 0);
	}


	if (i_wFlags & DSP_LEFT_ALIGN) {
		if (byReverseFlag) {
			screen_arabicFont_setAlign(SHIFT_LEFT | EFT_REVERSE);
			screen_arabicFont_displayStringAtCoordinate(szDisplayText, (ushort)i_dwColumn, iLine);
		}
		else {
			screen_arabicFont_setAlign(SHIFT_LEFT);
			if (strlen(szDisplayBuf)) {
				screen_arabicFont_displayStringAtCoordinate(szBuffer,(unsigned char)i_dwColumn, iLine);
			}
			else
				screen_arabicFont_displayStringAtCoordinate(szDisplayText, (unsigned char)i_dwColumn, iLine);
		}
	}
	if (i_wFlags&DSP_RIGHT_ALIGN) {
		memset(szDisplayBuf, 0, sizeof(szDisplayBuf));
		strcpy(szDisplayBuf, " ");
		strcat(szDisplayBuf + strlen(szDisplayBuf), szDisplayText);

		if (byReverseFlag) {
			screen_arabicFont_setAlign(SHIFT_RIGHT | EFT_REVERSE);
			screen_arabicFont_displayStringAtCoordinate(szDisplayBuf, (unsigned char)i_dwColumn, iLine);
		}
		else {
			screen_arabicFont_setAlign(SHIFT_RIGHT);
			screen_arabicFont_displayStringAtCoordinate(szDisplayBuf, (unsigned char)i_dwColumn, iLine);
		}
	}
	if (i_wFlags&DSP_CENTER_ALIGN) {
		if (byReverseFlag) {
			screen_arabicFont_setAlign(SHIFT_CENTER | EFT_REVERSE);
			screen_arabicFont_displayStringAtCoordinate(szDisplayText,(unsigned char)i_dwColumn, iLine);
		}
		else {
			screen_arabicFont_setAlign(SHIFT_CENTER);
			screen_arabicFont_displayStringAtCoordinate(szDisplayText,(unsigned char)i_dwColumn, iLine);
		}
	}
	screen_arabicFont_setReverseMode(0, 0);
	return SUCCESSFULL;
}

static char s_szTemp[1024];
char g_szTempBuffer[512];

void strReverse(char *pStr) {
	unsigned short i = 0;
	unsigned short rev = (unsigned short)strlen(pStr);
	unsigned char temp = 0;

	if (rev == 0)
		return;
	memset(s_szTemp, 0, sizeof(s_szTemp));
	rev--;
	strcpy(s_szTemp, pStr);
	while (i < rev) {
		temp = s_szTemp[i];
		s_szTemp[i] = s_szTemp[rev];
		s_szTemp[rev] = temp;
		i++;
		rev--;

	}
	strcpy(pStr, s_szTemp);
}

unsigned short strTrimLeft(char* io_lpszText, unsigned char i_byChar) {
	unsigned short Index = 0;
	unsigned short wLen;

	memset(g_szTempBuffer, 0, sizeof(g_szTempBuffer));
	wLen = (unsigned short)strlen((char *)io_lpszText);
	if (!wLen)
		return 0;
	while (io_lpszText[Index] == i_byChar) {
		Index++;
		if (Index > wLen)
			return 0;
	}
	if (Index == wLen) {
		io_lpszText[0] = NULL;
		return Index;
	}
	strcpy(g_szTempBuffer, io_lpszText + Index);
	memset(io_lpszText, 0, wLen);
	memcpy(io_lpszText, g_szTempBuffer, wLen - Index);
	io_lpszText[wLen - Index] = 0;

	return Index;
}

void strTrimRight(char* io_lpszText, unsigned char i_byChar) {
	signed char Index = 0, wLen;

	memset(g_szTempBuffer, 0, sizeof(g_szTempBuffer));
	wLen = (signed char) strlen((char *)io_lpszText);
	if (!wLen)
		return;
	Index = wLen - 1;
	while (io_lpszText[Index] == i_byChar) {
		Index--;
		if (Index <= 0)
			return;
	}
	Index++;
	strncpy(g_szTempBuffer, io_lpszText, Index);
	g_szTempBuffer[Index] = 0;
	memset(io_lpszText, 0, wLen);
	strcpy(io_lpszText, g_szTempBuffer);
}

void strTrimSpace(char* io_lpszText){
	strTrimLeft(io_lpszText, ' ');
	strTrimRight(io_lpszText, ' ');
}

void showMessaegeCaption(char *i_pbyTitle) {
	char mainBuffer[20 + 1] = { 0 };
	int len = strlen(i_pbyTitle);
	if (strlen(i_pbyTitle) > 20)
		strncpy(mainBuffer, i_pbyTitle, 20);
	else
		strcpy(mainBuffer, i_pbyTitle);

	strTrimSpace(mainBuffer);
	mainBuffer[20] = 0;
	
	dmgDisplayTextAtLine(0, 0, mainBuffer, DSP_CENTER_ALIGN | DSP_REVERSE);
}

int	dmgShowImage(unsigned char* i_pbyImageData, unsigned long i_dwImageWidth, unsigned long i_dwImageHeight, unsigned long i_dwXOffset, unsigned long i_dwYOffset) {
	ScrGotoxy((unsigned char)i_dwXOffset, (unsigned char)i_dwYOffset);
	ScrDrLogo(i_pbyImageData);
	return SUCCESSFULL;
}

int showMessageBox(const char* szTitle, const char* szMessage, unsigned char i_byMessageType, IconPosition icon_position, int nDlgType) {
	char cpTitle[96] = { 0 };
	char cpMessage[96] = { 0 };
	const char *pTitleCp = "";
	const char *pMsgCp = NULL;
	if (szTitle && szTitle[0] != '\0') { fontManagement_utf8ToPaxPS(szTitle, cpTitle, sizeof(cpTitle)); pTitleCp = cpTitle; }
	if (szMessage && szMessage[0] != '\0') { fontManagement_utf8ToPaxPS(szMessage, cpMessage, sizeof(cpMessage)); pMsgCp = cpMessage; }
	int nWidth = 0;
	int nHeight = 0;

	int gifNo = 0;
	//=============================================================================================================================
	ScrGetLcdSize(&nWidth, &nHeight);
	screen_clear();
	//=============================================================================================================================
	if (icon_position == TOP) {
		switch (screen_isColor()) {
		case true:
			screen_showStringOnCenter(3, (char*)pTitleCp);
			if (pMsgCp != NULL) {
				screen_showStringOnCenter(4, (char*)pMsgCp);
			}
			break;
		case false:
			////TODO: This below line added by Moslehi======================================
			//screen_showStringOnCenter(2, (char*)pTitleCp);
			screen_showStringOnCenter(1, (char*)pTitleCp);
			////============================================================================
			if (pMsgCp != NULL) {
				screen_showStringOnCenter(2, (char*)pMsgCp);
			}
			break;
		}
	}
	else if (icon_position == BOTTOM) {
		screen_showStringOnCenter(0, (char*)pTitleCp);
		if (pMsgCp != NULL) {
			screen_showStringOnCenter(1, (char*)pMsgCp);
		}
	}
	else if (icon_position == UNKHOWN) {
		showMessaegeCaption((char*)pTitleCp);
		if (pMsgCp != NULL) {
			switch (screen_isColor()) {
			case true:
				screen_showStringOnCenter(2, (char*)pMsgCp);
				break;
			case false:
				screen_showStringOnCenter(1, (char*)pMsgCp);
				break;
			}
		}
	}
	//=============================================================================================================================
	if (i_byMessageType & MB_SUCCESSFULL) {
		switch (screen_isColor()) {
		case true:
			bmp_DrawIconImage("ok.jpg", 0);
			break;
		case false:
			screen_showStringOnCenter(1, (char*)pTitleCp);
			dmgShowImage(sSuccess, (nWidth / 2) - 14, nHeight, 55, 4);
			break;
		}

	}
	else if (i_byMessageType & MB_SUCCESSFULL_NEW) {
		switch (screen_isColor()) {
		case true:
			bmp_DrawIconImage("icon_tran_ok.jpg", 0);
			break;
		case false:
			screen_showStringOnCenter(1, (char*)pTitleCp);
			dmgShowImage(sSuccess, (nWidth / 2) - 14, nHeight, 55, 4);
			break;
		}


	}
	else if (i_byMessageType & MB_DATA_ENTRY) {
		switch (screen_isColor()) {
		case true:
			bmp_DrawIconImage("DataEntry_orange.jpg", 0);
			break;
		case false:
			break;
		}
	}
	else if (i_byMessageType & MB_WARRNING) {
		switch (screen_isColor()) {
		case true:
			bmp_DrawIconImage("warrning.jpg", 0);
			break;
		case false:
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, TR_CP1256("توجه", "Warning"));
			dmgShowImage(Cancle_Image, 0, 0, 0, 0);
			screen_arabicFont_setReverseMode(0, 0);
			break;
		}

	}
	else if (i_byMessageType & MB_ERROR) {
		switch (screen_isColor()) {
		case true:
			bmp_DrawIconImage("NotOk_1.jpg", 0);
			break;
		case false:
			screen_arabicFont_setReverseMode(1, 1);
			screen_showStringOnCenter(0, TR_CP1256("توجه", "Warning"));
			dmgShowImage(Cancle_Image, 0, 0, 0, 0);
			screen_arabicFont_setReverseMode(0, 0);
			break;
		}




		//dmgShowImage(Cancle_Image, (nWidth / 2 ) - 8 ,  nHeight , 0 , 0);
	}
	else if (i_byMessageType & MB_WAITING) {
		switch (screen_isColor()) {
		case true:
			gifNo = CLcdBgDrawGif((nWidth / 2) - 14, nHeight, "connecting.gif");
			break;
		case false:
			break;
		}


	}
	else if (i_byMessageType & MB_LOADING) {
		if (icon_position == BOTTOM) {
			gifNo = CLcdBgDrawGif(nWidth - 20, nHeight, "loading.gif");
		}		
	}
	else if (i_byMessageType & MB_PCPOS) {
		if (icon_position == BOTTOM) {
			gifNo = CLcdBgDrawGif(nWidth - 80, nHeight, "PcPos.gif");
		}
	}
	else if (i_byMessageType & MB_REVERSAL_SUCCESSFULL) {
		bmp_DrawIconImage("ok.jpg", 0);
	}
	//=============================================================================================================================
	if (nDlgType == DIALOG_SHOW_NO_SLEEP) {
		return (gifNo);
	}
	else if (nDlgType == DIALOG_SHOW_SLEEP) {
		timer_createDelay(1500);
		return (gifNo);
	}
	else if (nDlgType == DIALOG_SHOW_ANY_KEY) {
		timer_start(&menuTimer);
		while (!timer_isTimedOut(&menuTimer)) {
			if (keyboard_getKey()) {
				break;
			}
			timer_createDelay(100);
		}
		return (gifNo);
	}
	return (gifNo);
}
//======================================================================================================================

//===============================================iransystem=============================================================
unsigned char _CharIsInBeforeChasban(unsigned char *_Char) {
	const char _BeforeChasban[] = { "\xD8\xA8\xD9\xBE\xD8\xAA\xD8\xAB\xD8\xAC\xDA\x86\xD8\xAD\xD8\xAE\xD8\xB3\xD8\xB4\xD8\xB5\xD8\xB6\xD8\xB7\xD8\xB8\xD8\xB9\xD8\xBA\xD9\x81\xD9\x82\xDA\xA9\xDA\xAF\xD9\x84\xD9\x85\xD9\x86\xD9\x87\xDB\x8C\xD8\xA6\0" };
	//_CharIsInBeforeChasban....
	if (!strlen(_Char))
		return(0);
	if (strstr(_BeforeChasban, (const char*)_Char))
		return(1);
	else
		return(0);
}
//---------------------------------------------------------------------------
unsigned char _CharIsInAfterChasban(unsigned char *_Char) {
	const char _AfterChasban[] = { "\xD8\xA7\xD8\xA8\xD9\xBE\xD8\xAA\xD8\xAB\xD8\xAC\xDA\x86\xD8\xAD\xD8\xAE\xD8\xB3\xD8\xB4\xD8\xB5\xD8\xB6\xD8\xB7\xD8\xB8\xD8\xB9\xD8\xBA\xD9\x81\xD9\x82\xDA\xA9\xDA\xAF\xD9\x84\xD9\x85\xD9\x86\xD9\x87\xDB\x8C\xD8\xA6\xD8\xAF\xD8\xB0\xD8\xB1\xD8\xB2\xDA\x98\xD9\x88\0" };
	//_CharIsInAfterChasban....
	if (!strlen(_Char))
		return(0);
	if (strstr(_AfterChasban, (const char*)_Char))
		return(1);
	else
		return(0);
}
//---------------------------------------------------------------------------
unsigned char getPreviousCharacter(unsigned char *inputUtf8String, unsigned char indexOfInputUtf8String, unsigned char *outputCharacter) {
	//_GetBeforeChar...
	unsigned char temporaryCharacter[2 + 1] = { 0 };
	if (indexOfInputUtf8String == 0)
		return(0);
	if (inputUtf8String[indexOfInputUtf8String - 2] != 0xD8 && inputUtf8String[indexOfInputUtf8String - 2] != 0xD9 && inputUtf8String[indexOfInputUtf8String - 2] != 0xDA && inputUtf8String[indexOfInputUtf8String - 2] != 0xDB) {
		temporaryCharacter[0] = inputUtf8String[indexOfInputUtf8String - 1];
		strcpy(outputCharacter, temporaryCharacter);
		return(1);
	}
	else
		if (indexOfInputUtf8String == 1)
			return(0);
		else
			if (inputUtf8String[indexOfInputUtf8String - 2] == 0xD8 || inputUtf8String[indexOfInputUtf8String - 2] == 0xD9 || inputUtf8String[indexOfInputUtf8String - 2] == 0xDA || inputUtf8String[indexOfInputUtf8String - 2] == 0xDB) {
				temporaryCharacter[0] = inputUtf8String[indexOfInputUtf8String - 2];
				temporaryCharacter[1] = inputUtf8String[indexOfInputUtf8String - 1];
				strcpy(outputCharacter, temporaryCharacter);
				return(1);
			}
	return(0);
}
//---------------------------------------------------------------------------
unsigned char getNextCharacter(unsigned char *inputUtf8String, unsigned char indexOfInputUtf8String, unsigned char *outputCharacter) {
	//_GetBeforeChar....
	unsigned char temporaryCharacter[2 + 1] = { 0 };

	if (indexOfInputUtf8String >= strlen(inputUtf8String)) {
		return(0);
	}
	if (!inputUtf8String[indexOfInputUtf8String + 1]) {
		return(0);
	}
	if (inputUtf8String[indexOfInputUtf8String + 1] != 0xD8 && inputUtf8String[indexOfInputUtf8String + 1] != 0xD9 && inputUtf8String[indexOfInputUtf8String + 1] != 0xDA && inputUtf8String[indexOfInputUtf8String + 1] != 0xDB) {
		temporaryCharacter[0] = inputUtf8String[indexOfInputUtf8String + 1];
		strcpy(outputCharacter, temporaryCharacter);
		return(1);
	}
	else {
		if (indexOfInputUtf8String == strlen(inputUtf8String) - 1) {
			return(0);
		}
		else {
			if (inputUtf8String[indexOfInputUtf8String + 1] == 0xD8 || inputUtf8String[indexOfInputUtf8String + 1] == 0xD9 || inputUtf8String[indexOfInputUtf8String + 1] == 0xDA || inputUtf8String[indexOfInputUtf8String + 1] == 0xDB) {
				temporaryCharacter[0] = inputUtf8String[indexOfInputUtf8String + 1];
				temporaryCharacter[1] = inputUtf8String[indexOfInputUtf8String + 2];
				strcpy(outputCharacter, temporaryCharacter);
				return(1);
			}
		}
	}
	return(0);
}
//---------------------------------------------------------------------------
unsigned char getCurrentCharacter(unsigned char *inputUtf8String, unsigned char indexOfInputUtf8String, unsigned char *outputCharacter) {
	//_GetBeforeChar....
	unsigned char temporaryCharacter[2 + 1] = { 0 };
	if (indexOfInputUtf8String > strlen(inputUtf8String) - 1)
		return(0);
	if (inputUtf8String[indexOfInputUtf8String] != 0xD8 && inputUtf8String[indexOfInputUtf8String] != 0xD9 && inputUtf8String[indexOfInputUtf8String] != 0xDA && inputUtf8String[indexOfInputUtf8String] != 0xDB) {
		temporaryCharacter[0] = inputUtf8String[indexOfInputUtf8String];
		strcpy(outputCharacter, temporaryCharacter);
		return(1);
	}
	else
		if (inputUtf8String[indexOfInputUtf8String] == 0xD8 || inputUtf8String[indexOfInputUtf8String] == 0xD9 || inputUtf8String[indexOfInputUtf8String] == 0xDA || inputUtf8String[indexOfInputUtf8String] == 0xDB) {
			temporaryCharacter[0] = inputUtf8String[indexOfInputUtf8String];
			if (indexOfInputUtf8String <= strlen(inputUtf8String) - 2)
				temporaryCharacter[1] = inputUtf8String[indexOfInputUtf8String + 1];
			strcpy(outputCharacter, temporaryCharacter);
			return(1);
		}
	return(0);
}
//---------------------------------------------------------------------------
void convertUtf8ToIranSystemEncoding(unsigned char* inputUtf8String, unsigned char* outputIranSystemString) {
	int indexOfCurrentUtf8Character = 0;
	unsigned char iranSystemStringTemporary[256] = { 0 };
	unsigned char currentUtf8Character[2 + 1] = { 0 };
	unsigned char previousUtf8Character[2 + 1] = { 0 };
	unsigned char nextUtf8Character[2 + 1] = { 0 };
	unsigned char doesCurrentCharacterStickToPreviousCharacter;
	unsigned char doesCurrentCharacterStickToNextCharacter;
	int counterOfIranSystemStringTemporary = 0;

	for (indexOfCurrentUtf8Character = 0; indexOfCurrentUtf8Character < (int)strlen(inputUtf8String); indexOfCurrentUtf8Character++) {
		counterOfIranSystemStringTemporary++;
		//==============================================================================================================
		memset(currentUtf8Character, 0, sizeof(currentUtf8Character));
		memset(previousUtf8Character, 0, sizeof(previousUtf8Character));
		memset(nextUtf8Character, 0, sizeof(nextUtf8Character));
		doesCurrentCharacterStickToPreviousCharacter = 0;
		doesCurrentCharacterStickToNextCharacter = 0;
		//==============================================================================================================
		getCurrentCharacter(inputUtf8String, indexOfCurrentUtf8Character, currentUtf8Character);

		if (strlen(currentUtf8Character) == 1) {
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = currentUtf8Character[0];
			continue;
		}

		getPreviousCharacter(inputUtf8String, indexOfCurrentUtf8Character, previousUtf8Character);
		if (strlen(currentUtf8Character) == 1) {
			getNextCharacter(inputUtf8String, indexOfCurrentUtf8Character, nextUtf8Character);
		}
		else {
			getNextCharacter(inputUtf8String, indexOfCurrentUtf8Character + 1, nextUtf8Character);
		}
		doesCurrentCharacterStickToPreviousCharacter = _CharIsInBeforeChasban(previousUtf8Character);
		doesCurrentCharacterStickToNextCharacter = _CharIsInAfterChasban(nextUtf8Character);

		//Memo1->Lines->Append(stridx) ;
		//Memo1->Lines->Append(IntToHex(_ThisChar[0], 2) + IntToHex(_ThisChar[1], 2)) ;
		//Memo1->Lines->Append(IntToHex(_BeforeChar[0], 2) + IntToHex(_BeforeChar[1], 2)) ;
		//Memo1->Lines->Append(IntToHex(_AfterChar[0], 2) + IntToHex(_AfterChar[1], 2)) ;
		//Memo1->Lines->Append(_BeGhabliMichasbe) ;
		//Memo1->Lines->Append(_BeBaediMichasbe) ;
		//Memo1->Lines->Append("----------------") ;
		
		//==============================================================================================================
		if (strlen(currentUtf8Character) == 2)
			indexOfCurrentUtf8Character++;
		//==============================================================================================================
		if (strcmp((currentUtf8Character), "\xD8\xA2") == 0) { //
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x8D;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xD8\xA7") == 0) {//
			if (doesCurrentCharacterStickToPreviousCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x91;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x90;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xa8") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x93;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x92;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd9\xbe") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x95;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x94;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xaa") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x97;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x96;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xab") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x99;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x98;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xac") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x9B;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x9A;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xda\x86") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x9D;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x9C;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xad") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x9F;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x9E;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xae") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA1;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA0;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xaf") == 0) {//
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA2;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb0") == 0) {//
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA3;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb1") == 0) {//
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA4;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb2") == 0) {//
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA5;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xda\x98") == 0) {//
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA6;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb3") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA8;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA7;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb4") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xAA;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xA9;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb5") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xAC;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xAB;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb6") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xAE;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xAD;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb7") == 0) {//
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xAF;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb8") == 0) {//
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE0;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xb9") == 0) {//
			if (!doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE4;
			if (doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE3;
			if (doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE2;
			if (!doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE1;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xba") == 0) {//
			if (!doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE8;
			if (doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE7;
			if (doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE6;
			if (!doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE5;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd9\x81") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xEA;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xE9;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd9\x82") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xEC;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xEB;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xda\xa9") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xEE;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xED;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xda\xaf") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF0;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xEF;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd9\x84") == 0) {//
			//if(strcmp((_AfterChar), "\xD8\xA7") != 0){//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF3;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF1;
			/*}
			else{//لا
				_IranSysTemp[_IranSysCounter - 1] = 0xF2 ;
				stridx += 2 ;

			}*/
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd9\x85") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF5;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF4;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd9\x86") == 0) {//
			if (doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF7;
			else
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF6;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd9\x88") == 0) {//
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF8;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd9\x87") == 0) {//
			if (!doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xFB;
			if (doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xFA;
			if (doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF9;
			if (!doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xF9;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xdb\x8c") == 0) {//
			if (!doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xFE;
			if (doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xFE;
			if (doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xFC;
			if (!doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter)
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xFD;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xdb\x8c") == 0) {//
			if (!doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter) {
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x8E;
			}
			if (doesCurrentCharacterStickToPreviousCharacter && doesCurrentCharacterStickToNextCharacter) {
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x8E;
			}
			if (doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter) {
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xC6;
			}
			if (!doesCurrentCharacterStickToPreviousCharacter && !doesCurrentCharacterStickToNextCharacter) {
				iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0xC7;
			}
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\x8c") == 0) { //
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x8A;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\xa1") == 0) { //
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x8F;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\x9f") == 0) { //
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = 0x8C;
			continue;
		}
		if (strcmp((currentUtf8Character), "\xd8\x9b") == 0) { //
			iranSystemStringTemporary[counterOfIranSystemStringTemporary - 1] = ';';
			continue;
		}
	}
	strcpy(outputIranSystemString, iranSystemStringTemporary);
}
//=============================================================================================================



























































/*------------------------------------------------------------
* FileName: utility.c
* Author: masoud
* Date: 2017-11-21
------------------------------------------------------------*/

//uchar Pow(uchar x, uchar y)
//{
//	uchar i;
//	uchar p = 1;
//	for (i = 0; i<y; i++)
//		p *= x;
//	return p;
//}
//
//int PowInt(int x, int y)
//{
//	int i;
//	int p = 1;
//	for (i = 0; i<y; i++)
//		p *= x;
//	return p;
//}
//
//void shlArray(uchar* arr, int len, int nShift)
//{
//	int i;
//	int next, carry;
//	while ((nShift--) != 0)
//	{
//		carry = 0;
//		//next = 0;
//		for (i = len - 1; i >= 0; --i)
//		{
//			if ((arr[i] & 0x80) != 0)
//				next = 1;
//			else
//				next = 0;
//
//			arr[i] = (uchar)(carry | ((uchar)(arr[i] << 1)));
//			carry = next;
//		}
//	}
//}
//
//void ByteArrayToBitArray(uchar* bytes, int len_byte, uchar* bit)
//{
//	int i, j;
//	uchar tmp[200][8]; // 50, 8
//
//	for (j = 0; j < len_byte; j++) {
//		for (i = 0; i < 8; i++) {
//			if ((bytes[j] & (1 << i)) != 0)
//				tmp[j][7 - i] = 1;
//			else
//				tmp[j][7 - i] = 0;
//		}
//	}
//
//	memset(&bit[0], 0, sizeof(bit));
//
//	for (j = 0; j < len_byte; j++)
//		for (i = 0; i < 8; i++)
//			bit[8 * j + i] = tmp[j][i];
//}
//
//uchar BitArrayToByte(uchar* bit, int len)
//{
//	int i;
//	uchar num = 0;
//
//	for (i = 0; i < len; i++)
//		num += (uchar)(bit[len - 1 - i] * Pow(2, i));
//	return num;
//}
//
//int BitArrayToInt(uchar* bit, int len)
//{
//	int i;
//	int num = 0;
//
//	for (i = 0; i < len; i++)
//		num += (int)(bit[len - 1 - i] * PowInt(2, i));
//	return num;
//}
//
//int BitArrayToInt4Settlement(uchar* bit, int len)
//{
//	int i;
//	int num = 0;
//
//	for (i = 0; i < len; i++)
//		num += (int)(bit[len - 1 - i] * PowInt(2, i));
//	return num;
//}
//
//long BitArrayToLong(uchar* bit, int len)
//{
//	int i;
//	long num = 0;
//
//	for (i = 0; i < len; i++)
//		num += (long)(bit[len - 1 - i] * PowInt(2, i));
//	return num;
//}
//
//long BitArrayToLong4Settlement(uchar* bit, int len)
//{
//	int i;
//	long num = 0;
//
//	for (i = 0; i < len; i++)
//		num += (long)(bit[len - 1 - i] * PowInt(2, i));
//	return num;
//}
//
//void BitArrayToByteArray(uchar* bit, uchar* bytes, int len)
//{
//	int i;
//	int num;
//	uchar tmp[8];
//
//	if ((len % 8) != 0)
//		return;
//
//
//	memset(&bytes[0], 0, sizeof(bytes));
//
//
//	for (i = 0; i < (len / 8); i++)
//	{
//		memcpy(tmp, &bit[8 * i], 8);
//		num = BitArrayToByte(tmp, 8);
//		bytes[i] = (uchar)(num);
//	}
//
//}
//
//void Reverse(uchar* arr, int len)
//{
//	int i;
//	for (i = 0; i < len / 2; i++) {
//		uchar temp = arr[i];
//		arr[i] = arr[len - 1 - i];
//		arr[len - 1 - i] = temp;
//	}
//}
//
//void NumToHexByteArray(long num, uchar* arr, int len)
//{
//	int i;
//	for (i = 0; i < len; i++)
//	{
//		arr[len - 1 - i] = (uchar)(num % 16);
//		num /= 16;
//		arr[len - 1 - i] = (uchar)((num % 16 << 4) | arr[len - 1 - i]);
//		num /= 16;
//	}
//}
//
//void NumToOctalByteArray(long num, uchar* arr, int len)
//{
//	int i;
//	for (i = 0; i < len; i++)
//	{
//		arr[len - 1 - i] = (uchar)(num % 8);
//		num /= 8;
//		arr[len - 1 - i] = (uchar)((num % 8 << 4) | arr[len - 1 - i]);
//		num /= 8;
//	}
//}
//
//void NumToDecimalByteArray(long num, uchar* arr, int len)
//{
//	int i;
//	for (i = 0; i < len; i++)
//	{
//		arr[len - 1 - i] = (uchar)(num % 10);
//		num /= 10;
//		arr[len - 1 - i] = (uchar)((num % 10 << 4) | arr[len - 1 - i]);
//		num /= 10;
//	}
//}
//
//void numToBitArray(long number, uchar* arr, uchar len)
//{
//	uchar i;
//	uchar tmp[32];
//	for (i = 0; i < 32; ++i)
//		tmp[31 - i] = number & (1 << i) ? 1 : 0;
//	memset(arr, 0, len);
//	memcpy(arr, &tmp[32 - len], len);
//}
//
//uchar checkDigit(uchar number[], int len) {
//	uchar num1[len];
//	uchar num2[len];
//	uchar num3[len];
//
//	memset(&num1[0], 0, sizeof(num1));
//	memset(&num2[0], 0, sizeof(num2));
//	memset(&num3[0], 0, sizeof(num3));
//
//	uchar i, sum = 0;
//	uchar chkDigit;
//
//	for (i = 0; i<len; i++)
//	{
//		num1[i] = (uchar)(number[i]);
//
//		if (i % 2 == 0)
//			num2[i] = 2 * num1[i];
//		else
//			num2[i] = num1[i];
//
//		if (num2[i] >= 10)
//		{
//			num3[i] = num2[i] / 10;
//			num3[i] += num2[i] % 10;
//		}
//		else
//			num3[i] = num2[i];
//
//
//		sum += num3[i];
//
//	}
//
//	if (sum % 10 == 0)
//		chkDigit = 0;
//	else
//		chkDigit = 10 - (sum % 10);
//
//	return (uchar)(chkDigit);
//}
//
long DecimalByteArrayToNum(unsigned char * arr, int len){
	int i;
	long num = 0;

	// arr[0] --> MSB, arr[len-1] --> LSB

	for (i = 0; i<len; i++) {
		num += arr[i] * PowInt(10, len - 1 - i);
	}

	return num;
}

//====================================================================================================
unsigned char Pow(unsigned char x, unsigned char y) {
	unsigned char i;
	unsigned char p = 1;
	for (i = 0; i < y; i++)
		p *= x;
	return p;
}
int PowInt(int x, int y) {
	int i;
	int p = 1;
	for (i = 0; i < y; i++)
		p *= x;
	return p;
}
unsigned char convertBitArrayToUnsignedChar(unsigned char* inputBitArray, int lengthOfInputBitArray) {
	int i;
	unsigned char num = 0;
	for (i = 0; i < lengthOfInputBitArray; i++) {
		num += (unsigned char)(inputBitArray[lengthOfInputBitArray - 1 - i] * Pow(2, i));
	}
	return num;
}
void shlArray(unsigned char* arr, int len, int nShift) {
	int i;
	int next;
	int	carry;
	while ((nShift--) != 0) {
		carry = 0;
		//next = 0;
		for (i = len - 1; i >= 0; --i) {
			if ((arr[i] & 0x80) != 0)
				next = 1;
			else
				next = 0;

			arr[i] = (unsigned char)(carry | ((unsigned char)(arr[i] << 1)));
			carry = next;
		}
	}
}
void convertUnsignedCharArrayToBitArray(unsigned char inputByteArray[], int lengthOfInputByteArray, unsigned char outputBitArray[], int lengthOfOutputBitArray) {
	int i;
	int	j;
	int k = lengthOfInputByteArray;
	unsigned char tmp[1000][8];//unsigned char tmp[lengthOfInputByteArray][8];
	

	for (j = 0; j < lengthOfInputByteArray; j++) {
		for (i = 0; i < 8; i++) {
			if ((inputByteArray[j] & (1 << i)) != 0) {
				tmp[j][7 - i] = 1;
			}
			else {
				tmp[j][7 - i] = 0;
			}
		}
	}
	//----------------------------------------------------------------------
	memset(&outputBitArray[0], 0, lengthOfOutputBitArray);
	for (j = 0; j < lengthOfInputByteArray; j++) {
		for (i = 0; i < 8; i++) {
			outputBitArray[8 * j + i] = tmp[j][i];
		}
	}
}
void convertBitArrayToUnsignedCharArray(unsigned char inputBitArray[], int lengthOfInputBitArray, unsigned char* outputByteArray, int lengthOfOutputByteArray) {
	int i;
	int num;
	unsigned char tmp[8];
	memset(outputByteArray, 0, lengthOfOutputByteArray);
	for (i = 0; i < (lengthOfInputBitArray / 8); i++) {
		memcpy(tmp, &inputBitArray[8 * i], 8);
		num = convertBitArrayToUnsignedChar(tmp, 8);
		outputByteArray[i] = (unsigned char)(num);
	}
}
int convertBitArrayToInteger(unsigned char* bit, int len) {
	int i;
	int num = 0;

	for (i = 0; i < len; i++)
		num += (int)(bit[len - 1 - i] * PowInt(2, i));
	return num;
}
long convertBitArrayToLong(unsigned char* bit, int len) {
	int i;
	long num = 0;

	for (i = 0; i < len; i++) {
		num += (long)(bit[len - 1 - i] * PowInt(2, i));
	}
	return num;
}
//====================================================================================================
int utility_parseStringByCharacter(char* string, char* splitString, char* output[]) {
	char* token = strtok(string, splitString);
	int numberOfTokens = 0;
	// loop through the string to extract all other tokens
	while (token != NULL) {
		//printf("%s\n", token); //printing each token
		output[numberOfTokens] = token;
		token = strtok(NULL, splitString);
		numberOfTokens++;
	}
	return numberOfTokens;
}









