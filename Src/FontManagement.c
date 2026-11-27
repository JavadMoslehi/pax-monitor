#include "../Inc/FontManagement.h"
//=============================================================================================================
//#include <posapi.h>
//#include <arabic_farsi_api.h>

#include "../Inc/Common.h"
#include "../Inc/TerminalConfig.h"
#include "../Inc/Lcd.h"
//=============================================================================================================
char fontConvertTable[] = {
	0x8D, 0xC2,
	0x8E, 0xC6,
	0x8F, 0xC1,
	0x90, 0xC7,
	0x91, 0xC7,
	0x92, 0xC8,
	0x93, 0xC8,
	0x94, 0x81,
	0x95, 0x81,
	0x96, 0xCA,
	0x97, 0xCA,
	0x98, 0xCB,
	0x99, 0xCB,
	0x9A, 0xCC,
	0x9B, 0xCC,
	0x9C, 0x8D,
	0x9D, 0x8D,
	0x9E, 0xCD,
	0x9F, 0xCD,
	0xA0, 0xCE,
	0xA1, 0xCE,
	0xA2, 0xCF,
	0xA3, 0xD0,
	0xA4, 0xD1,
	0xA5, 0xD2,
	0xA6, 0x8E,
	0xA7, 0xD3,
	0xA8, 0xD3,
	0xA9, 0xD4,
	0xAA, 0xD4,
	0xAB, 0xD5,
	0xAC, 0xD5,
	0xAD, 0xD6,
	0xAE, 0xD6,
	0xAF, 0xD8,
	0xE0, 0xD9,
	0xE1, 0xDA,
	0xE2, 0xDA,
	0xE3, 0xDA,
	0xE4, 0xDA,
	0xE5, 0xDB,
	0xE6, 0xDB,
	0xE7, 0xDB,
	0xE8, 0xDB,
	0xE9, 0xDD,
	0xEA, 0xDD,
	0xEB, 0xDE,
	0xEC, 0xDE,
	0xED, 0xDF,
	0xEE, 0xDF,
	0xEF, 0x90,
	0xF0, 0x90,
	0xF1, 0xE1,
	0xF2, 0xE1,
	0xF3, 0xE1,
	0xF4, 0xE3,
	0xF5, 0xE3,
	0xF6, 0xE4,
	0xF7, 0xE4,
	0xF8, 0xE6,
	0xF9, 0xE5,
	0xFA, 0xE5,
	0xFB, 0xE5,
	0xFC, 0xED,
	0xFD, 0xED,
	0xFE, 0xED,
	0x80, 0x30,
	0x81, 0x31,
	0x82, 0x32,
	0x83, 0x33,
	0x84, 0x34,
	0x85, 0x35,
	0x86, 0x36,
	0x87, 0x37,
	0x88, 0x38,
	0x89, 0x39,
	'(', ')',
	')', '('
};
//=================================================================================================================================
void fontManagement_setPrinterFileName(FontManagement* thisFontManagement, unsigned char* printerFileName) {
	if (thisFontManagement == NULL) {
		return;
	}
	if (printerFileName == NULL) {
		return;
	}
	string_copy(thisFontManagement->printerFileName, ARRAY_LENGTH(thisFontManagement->printerFileName), printerFileName);
}
void fontManagement_setPrinterFileHandle(FontManagement* thisFontManagement, unsigned int printerFileHandle) {
	if (thisFontManagement == NULL) {
		return;
	}
	//if (printerFileHandle < 0) {
	//	return;
	//}
	thisFontManagement->printerFileHandle = printerFileHandle;
}
void fontManagement_setScreenFileName(FontManagement* thisFontManagement, unsigned char* screenFileName) {
	if (thisFontManagement == NULL) {
		return;
	}
	if (screenFileName == NULL) {
		return;
	}
	string_copy(thisFontManagement->screenFileName, ARRAY_LENGTH(thisFontManagement->screenFileName), screenFileName);
}
void fontManagement_setScreenFileHandle(FontManagement* thisFontManagement, unsigned int screenFileHandle) {
	if (thisFontManagement == NULL) {
		return;
	}
	//if (screenFileHandle < 0) {
	//	return;
	//}
	thisFontManagement->screenFileHandle = screenFileHandle;
}
//=================================================================================================================================
unsigned int fontManagement_arabic_openFontFile(unsigned char *fontFileName) {
	return ArFontOpen(fontFileName);
}
void fontManagement_arabic_closeFontFile(unsigned int fontFileHandle) {
	 ArFontClose(fontFileHandle);
}
unsigned char fontManagement_arabic_selectScreenFont(unsigned int fontFileHandle, unsigned char fontIndex) {
	//return ArScrFontSelect(fontFileHandle, fontIndex);
	return ArScrFontSelect(fontFileHandle, fontIndex);
	//return ArScrFontSelect(fontFileHandle, fontManagement_arabic_getDisplay(fontIndex));
}
unsigned char fontManagement_arabic_selectPrinterFont(unsigned int fontFileHandle, unsigned char fontIndex) {
	return ArPrnFontSelect(fontFileHandle, fontIndex);
}
//=============================================================================================================
char fontManagement_arabic_getDisplay(int index) {
#ifdef DEBUG_LEVEL_ON_SCREEN
	LOG_DBG(LOG_MOD_UI, "fontManagement_arabic_getDisplay() 1, index: %d", (int)(index));
	LOG_DBG(LOG_MOD_UI, "fontManagement_arabic_getDisplay() 2, terminalConfig.reserved[11]: %d", (int)(terminalConfig.reserved[11]));
#endif 
	char result;
	switch (deviceModel) {
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S58_MONO:

	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S80_COLOR:	
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
			result = terminalConfig.reserved[11] ? 2 + index : index;
		break;
	case DEVICE_MODEL_S910_MONO://Added
		result = index;
		break;

	case DEVICE_MODEL_S90_MONO:
	default:
		result = 2 + index;
		break;
	}
#ifdef DEBUG_LEVEL_ON_SCREEN
	LOG_DBG(LOG_MOD_UI, "fontManagement_arabic_getDisplay() 3, result: %d", (int)(result));
#endif
	return result;
}
char fontManagement_arabic_convertCharacterToAscii(char c) {
	int i;
	for (i = 0; i < sizeof(fontConvertTable) / 2; i++) {
		if (c == fontConvertTable[i * 2 + 1])
			return fontConvertTable[i * 2];
	}
	return c;
}
char fontManagement_arabic_convertCharacterToPaxPS(char c) {
	int i;
	for (i = 0; i < sizeof(fontConvertTable) / 2; i++) {
		if (c == fontConvertTable[i * 2]) {
			return fontConvertTable[i * 2 + 1];
		}
	}
	return c;
}
void fontManagement_arabic_convertStringToAscii(char* szText, int nLen, int bRev) {
	int i;
	int nScan = (nLen >= 0) ? nLen : strlen(szText);
	char szTemp[1024];
	strncpy(szTemp, szText, nScan);
	if (bRev) {
		for (i = 0; i < nScan; i++) {
			szTemp[i] = fontManagement_arabic_convertCharacterToAscii(szText[nScan - (i + 1)]);
		}
	} else {
		for (i = 0; i < nScan; i++) {
			szTemp[i] = fontManagement_arabic_convertCharacterToAscii(szText[i]);
		}
	}
	strncpy(szText, szTemp, nScan);
}
void fontManagement_arabic_convertStringToPaxPS(char* szText, int nLen, int bRev) {
	int i;
	int nScan = (nLen >= 0) ? nLen : strlen(szText);
	char szTemp[1024];

	strncpy(szTemp, szText, nScan);
	if (bRev) {
		for (i = 0; i < nScan; i++) {
			szTemp[i] = fontManagement_arabic_convertCharacterToPaxPS(szText[nScan - (i + 1)]);
		}
		//for (i = 0; i < nScan; i++) {
		//	szTemp[i] = fontManagement_arabic_convertCharacterToPaxPS(szText[nScan - (i + 1)]);
		//}
	} else {
		for (i = 0; i < nScan; i++) {
			szTemp[i] = fontManagement_arabic_convertCharacterToPaxPS(szText[i]);
		}
	}
	strncpy(szText, szTemp, nScan);
}
void fontManagement_arabic_selectFont(int bScr, int nNewIndex) {
	/*if(deviceModel == DEVICE_MODEL_S80_MONO)
      fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(3));
	else*/
	
	//fontManagement_arabic_selectScreenFont(bScr ? screenFontFileHandle : printerFontFileHandle, fontManagement_arabic_getDisplay(nNewIndex));
	ArScrFontSelect(bScr ? screenFontFileHandle : printerFontFileHandle, fontManagement_arabic_getDisplay(nNewIndex));
}
int fontManagement_arabic_initialize(void) {
	screenFontFileHandle = fontManagement_arabic_openFontFile((unsigned char *)"DSPFONT.FONT");
	if (screenFontFileHandle == AR_OPENFILE_ERROR || screenFontFileHandle == AR_PARA_ERROR)  {//arabic
		return 0;
	}
	//---------------------------------------initialize screen
	switch (deviceModel) {
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_D210_COLOR:	
	case DEVICE_MODEL_S80_COLOR_GPRS:
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		break;
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		break;
	}

	//---------------------------------------initialize screen

	//=========================================================================================================
	printerFontFileHandle = fontManagement_arabic_openFontFile((unsigned char *)"PRNBOLD.FONT");
	if (printerFontFileHandle == AR_OPENFILE_ERROR || printerFontFileHandle == AR_PARA_ERROR) {//arabic
		return 0;
	}
	

	//---------------------------------------initialize printer
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);	
	//---------------------------------------initialize printer

	return 1;
}
void fontManagement_arabic_cleanUp(void) {
	fontManagement_arabic_closeFontFile(screenFontFileHandle);
	fontManagement_arabic_closeFontFile(printerFontFileHandle);
}
void fontManagement_arabic_changeD210Font(void) {
	if (terminalConfig.reserved[11]) {
		terminalConfig.reserved[11] = 0x00;
	} else {
		terminalConfig.reserved[11] = 0x01;
	}

	terminalConfig_saveFile();

	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		break;
	}
}

unsigned int fontManagement_utf8ToPaxPS(const char* utf8, char* outCp1256, unsigned int outCap) {
	unsigned int i = 0u;
	unsigned int o = 0u;
	if (!utf8 || !outCp1256 || outCap == 0u) {
		return 0u;
	}
	while (utf8[i] != '\0' && (o + 1u) < outCap) {
		unsigned char c0 = (unsigned char)utf8[i];

		/* Direct ASCII (English letters, digits, punctuation) */
		if (c0 < 0x80u) {
			outCp1256[o++] = (char)c0;
			i += 1u;
			continue;
		}

		/* 2-byte UTF-8 sequence (Persian & Arabic block U+0600..U+06FF) */
		if ((c0 & 0xE0u) == 0xC0u && utf8[i + 1u] != '\0') {
			unsigned char c1 = (unsigned char)utf8[i + 1u];
			unsigned int cp = ((unsigned int)(c0 & 0x1Fu) << 6) | (unsigned int)(c1 & 0x3Fu);
			unsigned char out = '?';

			switch (cp) {
			case 0x0621u: out = 0xC1u; break; /* ء */
			case 0x0622u: out = 0xC2u; break; /* آ */
			case 0x0623u: out = 0xC3u; break; /* أ */
			case 0x0624u: out = 0xC4u; break; /* ؤ */
			case 0x0625u: out = 0xC5u; break; /* إ */
			case 0x0626u: out = 0xC6u; break; /* ئ */
			case 0x0627u: out = 0xC7u; break; /* ا */
			case 0x0628u: out = 0xC8u; break; /* ب */
			case 0x0629u: out = 0xC9u; break; /* ة */
			case 0x062Au: out = 0xCAu; break; /* ت */
			case 0x062Bu: out = 0xCBu; break; /* ث */
			case 0x062Cu: out = 0xCCu; break; /* ج */
			case 0x062Du: out = 0xCDu; break; /* ح */
			case 0x062Eu: out = 0xCEu; break; /* خ */
			case 0x062Fu: out = 0xCFu; break; /* د */
			case 0x0630u: out = 0xD0u; break; /* ذ */
			case 0x0631u: out = 0xD1u; break; /* ر */
			case 0x0632u: out = 0xD2u; break; /* ز */
			case 0x0633u: out = 0xD3u; break; /* س */
			case 0x0634u: out = 0xD4u; break; /* ش */
			case 0x0635u: out = 0xD5u; break; /* ص */
			case 0x0636u: out = 0xD6u; break; /* ض */
			case 0x0637u: out = 0xD8u; break; /* ط */
			case 0x0638u: out = 0xD9u; break; /* ظ */
			case 0x0639u: out = 0xDAu; break; /* ع */
			case 0x063Au: out = 0xDBu; break; /* غ */
			case 0x0641u: out = 0xDDu; break; /* ف */
			case 0x0642u: out = 0xDEu; break; /* ق */
			case 0x0643u: /* ك */
			case 0x06A9u: out = 0xDFu; break; /* ک */
			case 0x0644u: out = 0xE1u; break; /* ل */
			case 0x0645u: out = 0xE3u; break; /* م */
			case 0x0646u: out = 0xE4u; break; /* ن */
			case 0x0647u: out = 0xE5u; break; /* ه */
			case 0x0648u: out = 0xE6u; break; /* و */
			case 0x0649u: out = 0xECu; break; /* ى */
			case 0x064Au: /* ي */
			case 0x06CCu: out = 0xEDu; break; /* ی */
			case 0x067Eu: out = 0x81u; break; /* پ */
			case 0x0686u: out = 0x8Du; break; /* چ */
			case 0x0698u: out = 0x8Eu; break; /* ژ */
			case 0x06AFu: out = 0x90u; break; /* گ */
			case 0x060Cu: out = 0xA1u; break; /* ، */
			case 0x061Bu: out = 0xBAu; break; /* ؛ */
			case 0x061Fu: out = 0xBFu; break; /* ؟ */
			default:
				if (cp >= 0x06F0u && cp <= 0x06F9u) {
					out = (unsigned char)('0' + (cp - 0x06F0u)); /* ۰..۹ */
				}
				else if (cp >= 0x0660u && cp <= 0x0669u) {
					out = (unsigned char)('0' + (cp - 0x0660u)); /* ٠..٩ */
				}
				break;
			}
			outCp1256[o++] = (char)out;
			i += 2u;
			continue;
		}

		/* 3-byte UTF-8 sequence (e.g. ZWNJ U+200C -> space for PAX font) */
		if ((c0 & 0xF0u) == 0xE0u && utf8[i + 1u] != '\0' && utf8[i + 2u] != '\0') {
			if (c0 == 0xE2u && (unsigned char)utf8[i + 1u] == 0x80u && (unsigned char)utf8[i + 2u] == 0x8Cu) {
				outCp1256[o++] = ' ';
			}
			i += 3u;
			continue;
		}

		i += 1u;
	}
	outCp1256[o] = '\0';
	return o;
}
