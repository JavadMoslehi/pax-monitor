#include "../Inc/Display.h"


#include "../Inc/common.h"
#include "../Inc/FontManagement.h"
#include <arabic_farsi_api.h>
#include "../Inc/Utility.h"
#include "../Inc/Menu.h"

/*
#define IS_NUMBER(x)  (x>='0' && x<='9')
#define IS_EN_LETTER(x)  ((x>='A' && x<='Z') || (x>='a' && x<='z'))
*/
int display_gif_start(int startingXCoordinate, int startingYCoordinate, char* imageFileName) {
	int gifNo = 0;
	switch (screen_isColor()) {
	case true:
		gifNo = CLcdBgDrawGif(startingXCoordinate, startingYCoordinate, imageFileName);
		break;
	case false:
		break;
	}
	return gifNo;
}
int display_gif_stop(int gifNumber) {
	int result = 0;
	switch (screen_isColor()) {
	case true:
		result = screen_color_gif_stop(gifNumber);
	case false:
		break;
	}
	return result;
}
void displayBeepNotOk(void) {
	BeepF(0, 400);
	BeepF(4, 200);
	BeepF(0, 400);
}
void displayConvertNumberToPersian(char* szText) {
	int i;
	int iMax;
	for (i = 0, iMax = strlen(szText); i < iMax; i++) {
		if ('0' <= szText[i] && szText[i] <= '9') {
			szText[i] += 80;
		}
	}
}
void displayShowTextL(int nLine, int nRow, const char* szText) {
	char szTemp[256] = { 0 };
	strcpy(szTemp, szText);
	fontManagement_arabic_convertStringToPaxPS(szTemp, screen_getMaximumColumn(), 0);
	screen_arabicFont_setAlign(AR_ALIGN_LEFT);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp,nRow* screen_getCharacterWidth(), nLine* screen_getRowHeight());
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}
void displayShowText(int nLine, int nRow, const char* szText) {
	char szTemp[256] = { 0 };
	strcpy(szTemp, szText);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp, nRow * screen_getCharacterWidth(), nLine * screen_getRowHeight());
}
void displayShowTextHightlight(int nLine, int nRow, const char* szText) {
	screen_arabicFont_setReverseMode(1, 1);
	displayShowText(nLine, nRow, szText);
	screen_arabicFont_setReverseMode(0, 0);
}
void displayShowTextFromRight(int nLine, int nRow, const char* szText) {
	char szTemp[256] = { 0 };
	strcpy(szTemp, szText);
	screen_arabicFont_setAlign(AR_ALIGN_LEFT);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp,nRow * screen_getCharacterWidth(), nLine * screen_getRowHeight());
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}
void displayShowTextCenterNew(int nLine, const char* szText) {
	char szTemp[256] = { 0 };
	strcpy(szTemp, szText);
	screen_arabicFont_setAlign(AR_ALIGN_CENTER);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp,0, nLine * 32);
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}
void screen_showStringOnCenter(int nLine, const char* szText) {
	char szTemp[256] = { 0 };
	strcpy(szTemp, szText);
	screen_arabicFont_setAlign(AR_ALIGN_CENTER);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp, 0, nLine * screen_getRowHeight());
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}
//=================================================================================================================================
int displayImage(const char* fileName, int i_Line) {
	int fRet = -1;
	int nWidth;
	int nHeight;

	ScrGetLcdSize(&nWidth, &nHeight);
	fRet = bmp_DrawBgImage(nWidth - 20, i_Line * 20, fileName);
	return fRet;
}
void displayMessage(const char* inputMessage, int lineNumber, int howToAlign) {
	char szTemp[256] = { 0 };
	strcpy(szTemp, inputMessage);
	screen_arabicFont_setAlign(howToAlign);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp, 0, lineNumber * screen_getRowHeight());
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}
void displayGetTextCenter(int nLine, const char* szText) {
	char szTemp[256] = {0};
	if (nLine == 4) {
		ScrClrLine((nLine * 2) - 1, (nLine * 2) + 2);
	} else if (nLine != 0) {
		ScrClrLine((nLine * 2), (nLine * 2));
	}
	strcpy(szTemp, szText);
	screen_arabicFont_setAlign(AR_ALIGN_CENTER);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp, 0, nLine* screen_getRowHeight());
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}
void displayGetTextCenterNew(int nLine, const char* szText) {
	char szTemp[256] = {0};
	if (nLine == 4 || nLine == 3) {
		ScrClrLine((nLine * 2) - 1, (nLine * 2) + 2);
	} else if (nLine != 0) {
		ScrClrLine((nLine * 2), (nLine * 2));
	}
	strcpy(szTemp, szText);
	screen_arabicFont_setAlign(AR_ALIGN_CENTER);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp, 0, nLine* screen_getRowHeight());
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}
void displayShowTextTitle(const char* szText) {
	char szTemp[256] = { 0 };
	strcpy(szTemp, szText);
	screen_arabicFont_setReverseMode(1, 1);
	screen_arabicFont_setAlign(AR_ALIGN_CENTER);
	screen_arabicFont_displayStringAtCoordinate((unsigned char*)szTemp,0, 0);
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
	screen_arabicFont_setReverseMode(0, 1);
}
void displayShowMenu(Menu* menu) {
	int currentIndexMenuWhichDisplayedByLcd;
	int iMax;
	char titleBuf[64] = { 0 };
	bool isRtl = lang_is_rtl(lang_get());

	if (!menu) return;

	displayShowMenuTitle(menu_getRenderedTitle(menu, titleBuf, sizeof(titleBuf)));

	if (menu->subMenuSelectedIndex > menu->subMenuTopIndex + (screen_getMaximumMenuItemsWhichCanBeShowed() - 1)) {
		menu->subMenuTopIndex = menu->subMenuSelectedIndex - (screen_getMaximumMenuItemsWhichCanBeShowed() - 1);
	}
	if (menu->subMenuSelectedIndex < menu->subMenuTopIndex) {
		menu->subMenuTopIndex = menu->subMenuSelectedIndex;
	}

	iMax = ((menu->subMenuLength - menu->subMenuTopIndex > (screen_getMaximumMenuItemsWhichCanBeShowed() - 1))
		? screen_getMaximumMenuItemsWhichCanBeShowed()
		: (menu->subMenuLength - menu->subMenuTopIndex + 1));

	screen_arabicFont_setAlign(isRtl ? AR_ALIGN_RIGHT : AR_ALIGN_LEFT);

	for (currentIndexMenuWhichDisplayedByLcd = 0; currentIndexMenuWhichDisplayedByLcd < iMax; currentIndexMenuWhichDisplayedByLcd++) {
		char szTempMenu[256 + 1] = { 0 };
		char itemTitle[64] = { 0 };
		Menu* item = menu->subMenu[menu->subMenuTopIndex + currentIndexMenuWhichDisplayedByLcd - 1];

		menu_getRenderedTitle(item, itemTitle, sizeof(itemTitle));
		displayFormatMenu(
			szTempMenu,
			menu->subMenuTopIndex + currentIndexMenuWhichDisplayedByLcd,
			itemTitle,
			(menu->subMenuTopIndex + iMax <= menu->subMenuLength) && (currentIndexMenuWhichDisplayedByLcd == (screen_getMaximumMenuItemsWhichCanBeShowed() - 1)),
			(menu->subMenuTopIndex > 1) && (currentIndexMenuWhichDisplayedByLcd == 0)
		);

		if (menu->subMenuTopIndex + currentIndexMenuWhichDisplayedByLcd == menu->subMenuSelectedIndex) {
			displayShowTextHightlight(currentIndexMenuWhichDisplayedByLcd + 1, 0, szTempMenu);
		}
		else {
			displayShowText(currentIndexMenuWhichDisplayedByLcd + 1, 0, szTempMenu);
		}
	}

	for (++iMax; iMax <= screen_getMaximumMenuItemsWhichCanBeShowed(); iMax++) {
		displayShowText(iMax, 0, "                    ");
	}
	screen_arabicFont_setAlign(AR_ALIGN_RIGHT);
}

void displayFormatMenu(char* result, int MenuNumber, char* szMenuTitle, bool bLastItem, bool bFirstItem) {
	char szTemp[256] = { 0 };
	char menuTitle[64] = { 0 };
	bool isRtl = lang_is_rtl(lang_get());

	if (!result) return;
	if (szMenuTitle) {
		strncpy(menuTitle, szMenuTitle, sizeof(menuTitle) - 1u);
		menuTitle[sizeof(menuTitle) - 1u] = '\0';
	}

	if (isRtl) {
		sprintf(szTemp, " %d-%s", MenuNumber, menuTitle);
	}
	else {
		sprintf(szTemp, " %d. %s", MenuNumber, menuTitle);
	}

	if (bLastItem || bFirstItem) {
		int nWidth = 0, nTemp = 0, nStrWidth = 0, nSpaceWidth = 0;
		switch (screen_isColor()) {
		case true:
			nWidth = 300;
			break;
		case false:
			ScrGetLcdSize(&nWidth, &nTemp);
			break;
		}
		nStrWidth   = screen_arabicFont_getStringWidth((unsigned char*)szTemp);
		nSpaceWidth = screen_arabicFont_getStringWidth((unsigned char*)" ");
		while (nSpaceWidth > 0 && (nStrWidth + nSpaceWidth < nWidth) && (strlen(szTemp) + 2u < sizeof(szTemp))) {
			strcat(szTemp, " ");
			nStrWidth += nSpaceWidth;
		}
	}
	strcpy(result, szTemp);
}

void displayShowMenuTitle(const char* szMenuTitle) {
	char szTemp[64] = " ";
	if (szMenuTitle) {
		strncat(szTemp, szMenuTitle, sizeof(szTemp) - 2u);
	}
	screen_showStringOnCenter(0, szTemp);
}
