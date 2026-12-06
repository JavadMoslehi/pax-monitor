
#include "../Inc/Common.h"
#include "hps/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(common_str_pool, 512u, 8u)

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_LEN 20

GAS_MOVAZE_ITEM  g_GasMovazeItemObj;
GAS_SILANDR_ITEM  g_GasSilandrItemObj;
GAS_MOVAZE  g_GasMovazeObj;
GAS_SILANDR  g_GasSilandrObj;
OIL_INQUIRY  g_OilInquiryObj;



int deviceModel = 0;
//============================================================================
int _discountIndex = 0;
int _nOriginalAmount = 0;
int _nMerchantAmt = 0;
//============================================================================
int _CharityIndex = 0;
int _CharityParentIndex = 0;
//============================================================================
bool g_simCard = true;
//============================================================================
char fixedAmount[12 + 1] = { 0 };
//bool g_MarketOtherAmount = false;
bool fixedOtherAmount = false;
//============================================================================

bool g_Gas = false;
bool g_Silandr = false;
int g_nGasSaleType = 0;



void common_ConvertAmount2String(unsigned long amount, char* szText) {
    char szTemp[30] = {0};
    int nTempIndex = 28;
    szTemp[nTempIndex] = '0';
    do {
        szTemp[nTempIndex] = (amount % 10) + '0';
        nTempIndex--;
        amount /= 10;
	} while (amount);
    strcpy(szText, szTemp + nTempIndex + 1);
}

void common_ConvertString2Amount(char* szText, unsigned long* pAmount) {
    *pAmount = 0;
    while(*szText) {
        *pAmount *= 10;
        *pAmount += *szText - '0';
        ++szText;
    }
}

char* commonConvertAsciiStringToItsEquivalentHexString(char* inputAsciiString) {
	//function to convert ascii char[] to hex-string (char[])
	//
	//declare output string with double size of input string because each character of input
	//string will be converted in 2 bytes

	int inputAsciiStringIndex = 0;
	int outputHexStringIndex = 0;

	//char outputHexStringIndex[(strlen(inputAsciiString)*2) + 1];
	char *outputHexString = (char*)common_str_pool_malloc(((strlen(inputAsciiString) * 2) + 1) * sizeof(char));

	while (inputAsciiString[inputAsciiStringIndex] != '\0') {
		sprintf((char*)(outputHexString + outputHexStringIndex), "%02X", inputAsciiString[inputAsciiStringIndex]);
		inputAsciiStringIndex += 1;
		outputHexStringIndex += 2;
	}
	//insert NULL at the end of the outputHexString string
	outputHexString[outputHexStringIndex++] = '\0';
	return outputHexString;
}


void common_MakeTextCenterAlign(char* szText , int nLength) {
    char szTemp[50] = {0};
	int i;
	int iMax;
    int nTextLength = strlen(szText);
	for (i = 0, iMax = (nLength - nTextLength) / 2; i < iMax; i++) {
		szTemp[i] = ' ';
    }
    strcat(szTemp, szText);
    strcpy(szText, szTemp);
	for (i = strlen(szText), iMax = nLength; i < iMax; i++) {
        szText[i] = ' ';
    }
    szText[nLength] = '\0';
}

void common_MakeTextRightAlign(char* szText, int nLength) {
    char szTemp[50] = {0};
    int i, iMax;
    int nTextLength = strlen(szText);
    for (i = 0, iMax = (nLength - nTextLength);i < iMax;i++) {
        szTemp[i] = ' ';
    }
    strcat(szTemp, szText);
    strcpy(szText, szTemp);
    szText[nLength] = '\0';
}

void Hexstring_to_Hex(char* hexString, char* hex) {
	char temp[20 + 1] = { 0 };   //(maximum len of additional data)/2
	char* s = hexString;
	char* p = temp;
	int i;
	int len;
	int it;
	int il;

	DEBUG(hexString);
	len = strlen(hexString);
	//DEBUg();
	//Hexstring to char Hex array
	for (i = 0; i < len / 2 /*sizeof(temp)/sizeof(*temp)*/; i++) {
		sscanf(s, "%2hhx", &temp[i]);
		s += 2;
	}

	//DEBUG("Convert");

	{
		/*
		char buff[1024];
		char slen[2], slencnv[8];
		//slen[0] = ((char*)&temp)[1];
		//slen[1] = ((char*)&temp)[0];
		bin2hex(slencnv, (byte*)slen, 2);
		PrnStr("%s\n", slencnv);
		bin2hex(buff, req->ptr, req->pos);
		*/
		//printform_PrePrint();
		//printform_PrintHeader();
		//strcpy(buffer, TR_CP1256("موجودی سوخت", "Device Type Rahan"));
		//printform_PrintField(TR("تغییر بستر ارتباطی", "Trace"), hex);
		//printer_PrintLine(temp, 'C');
	}


	//FIXING ��
	il = strlen(p);
	if (il > 40) {  //24
		il = 40; //24
	}

	for (it = 0; it < il; it++) {
		if (p[it] == 0xf2) {
			int it2;
			for (it2 = il; it2 > it; it2--) {
				p[it2] = p[it2 - 1];
			}
			p[it] = 0x91;
			p[++it] = 0xf3;
			il++;
		}
	}
	//DEBUG("len");
	//DEBUGDWORD(il);
	//DEBUG("to hex");
	//DEBUG(p);

	memcpy(hex, p, il);
}

char* common_SubString(char *destinationString, const char *sourceString, int begginingIndex, int length) {
	// copy n characters from source string starting from
	// beg index into destination
	strncpy(destinationString, (sourceString + begginingIndex), length);
	// return the destination string
	return destinationString;
}

void common_EncryptPin(Transaction* pTranInfo) {
	char szF[16 + 1] = { 0 };
	char szTemp[16 + 1] = { 0 };
	char szCardNumber[19 + 1] = { 0 };
	char szPanToXor[16 + 1] = { 0 };
	char *sep = NULL;
	unsigned char bPan;
	unsigned char bPin;
	int i;
	int pinLen;
	int keyLen;

	if (!pTranInfo) return;
	if (pTranInfo->cIsoMsgType == isoManagement ||
		pTranInfo->cIsoMsgType == isoVerify ||
		pTranInfo->cIsoMsgType == isoReversal ||
		pTranInfo->cIsoMsgType == isoVerifyCharge ||
		pTranInfo->cIsoMsgType == isoReversalCharge ||
		pTranInfo->cIsoMsgType == isoEmvVerify ||
		pTranInfo->cIsoMsgType == isoEmvReversal) {
		return;
	}

	pinLen = (int)strlen(pTranInfo->encryptedPin1);
	if (pinLen == 0 || pinLen >= 16) return;

	sep = strchr(pTranInfo->track2, '=');
	if (!sep) sep = strchr(pTranInfo->track2, 'D');
	if (!sep) return;

	memset(szF, 'F', 16);
	szF[16 - (pinLen + 2)] = '\0';
	sprintf(szTemp, "%02d%s%s", pinLen, pTranInfo->encryptedPin1, szF);
	strcpy(pTranInfo->encryptedPin1, szTemp);

	if ((sep - pTranInfo->track2) > 19 || (sep - pTranInfo->track2) < 13) return;
	strncpy(szCardNumber, pTranInfo->track2, (size_t)(sep - pTranInfo->track2));
	szCardNumber[sep - pTranInfo->track2] = '\0';

	strcpy(szPanToXor, "0000");
	strncat(szPanToXor, szCardNumber + strlen(szCardNumber) - 13, 12);

	for (i = 0; i < 16; i += 2) {
		bPin = (unsigned char)((common_HexToInt(pTranInfo->encryptedPin1[i]) << 4) |
		                       (common_HexToInt(pTranInfo->encryptedPin1[i + 1]) & 0x0F));
		bPan = (unsigned char)((common_HexToInt(szPanToXor[i]) << 4) |
		                       (common_HexToInt(szPanToXor[i + 1]) & 0x0F));
		bPin ^= bPan;
		pTranInfo->encryptedPin1[i]     = common_IntToHex(bPin >> 4);
		pTranInfo->encryptedPin1[i + 1] = common_IntToHex(bPin & 0x0F);
	}

	keyLen = (int)strlen(terminalConfig.transactionSetting.pinBlockKey);
	if (keyLen > 16) {
		char k1[16 + 1] = { 0 };
		char k2[16 + 1] = { 0 };
		strncpy(k1, terminalConfig.transactionSetting.pinBlockKey, 16);
		strncpy(k2, terminalConfig.transactionSetting.pinBlockKey + 16, 16);
		des_Encrypte((unsigned char *)pTranInfo->encryptedPin1, (unsigned char *)k1);
		des_Decrypte((unsigned char *)pTranInfo->encryptedPin1, (unsigned char *)k2);
		des_Encrypte((unsigned char *)pTranInfo->encryptedPin1, (unsigned char *)k1);
	} else {
		des_Encrypte((unsigned char *)pTranInfo->encryptedPin1,
		             (unsigned char *)terminalConfig.transactionSetting.pinBlockKey);
	}
}
char common_IntToHex(int num) {
    char sz[2] = {0};
    sprintf(sz, "%1.1X", num);
    return sz[0];
}

const char* common_HexToInt(char c) {
    if (c >= 'A' && c <= 'F') {
        return (c + 10) - 'A';
    }
    else if (c >= 'a' && c <= 'f') {
        return (c + 10) - 'a';
    }
    else {
        return c - '0';
    }
}

void common_HexStringToBinary(char* input, char* output, int inputlength) {
	int i;
	for (i = 0; i < inputlength; i += 2) {
		output[i >> 1] = (common_HexToInt(input[i]) << 4) | common_HexToInt(input[i + 1]);
	}
}

void common_ExtractCardNumber(char* track2, char* cardno) {
    int nEqIndex;
    char* lpEq = strchr(track2, '=');
    if (lpEq) {
        nEqIndex = lpEq - track2;
    }
    else {
        nEqIndex = 19;
    }
    strncpy(cardno, track2, nEqIndex);
    cardno[nEqIndex] = '\0';
}
void common_extractEmvCardNumber(char* track2, char* cardno) {
	int nEqIndex;
	char* lpEq = strchr(track2, 'D');
	if (lpEq) {
		nEqIndex = lpEq - track2;
	}
	else {
		nEqIndex = 19;
	}
	strncpy(cardno, track2, nEqIndex);
	cardno[nEqIndex] = '\0';
}
void common_ExtractExpireDate(char* track2, char* expiredate) {
    int nEqIndex;
    char* lpEq = strchr(track2, '=');
    if (lpEq) {
        nEqIndex = lpEq - track2;
    }
    else {
        nEqIndex = 19;
    }
    memset(expiredate, NULL, 5);
    strncpy(expiredate, track2 + nEqIndex + 1, 4);
}

void common_FormatTrack2Data(char* track2, char* output) {
    char* lpEq;
    strcpy(output, track2);
    lpEq = strchr(output, '=');
    if (lpEq) {
        *lpEq = 'D';
    }
}

void common_PadLeft(char* szData, int nLength, char cPad) {
    int nDataLength = strlen(szData);
    if (nDataLength < nLength) {
        char* szTemp = (char*)common_str_pool_malloc((size_t)(nLength + 1));
        memset(szTemp, cPad, nLength - nDataLength);
        strcpy(szTemp + (nLength - nDataLength), szData);
        strcpy(szData, szTemp);
        (void)common_str_pool_free_ptr(szTemp);
    }
}

void common_ThousandsGroup(char* szInput, char* szOutput) {
	int nIndex = strlen(szInput) % 3;
	strcpy(szOutput, "");
	while (1) {
		if (nIndex) {
			strncat(szOutput, szInput, nIndex);
			szInput += nIndex;
			if (*szInput == NULL) {
				break;
			}
			strcat(szOutput, ",");
			szOutput += nIndex + 1;
		}
		nIndex = 3;
	}
}

int common_GetResValue(int nProcessCode) {
	switch (nProcessCode) {
	case 0:
		return IDS_return TR("مشتری", "Customer Purchase");
	case 310000:
		return TR("شماره پایانه", "Customer Balance");
	case 170000:
		return TR("انجام گردید", "Customer Mobile Top-Up");
	default:
		return TR("را بکشید", "TR("منو", "Menu")"); //for next use
	}
}

long int common_atol(char* sz) {
    long int ret = 0;
    while(*sz) {
		if (*sz > '9' || *sz < '0') {
            break;
        }
        ret *= 10;
        ret += (*sz - '0');
        sz++;
    }
    return ret;
}

void common_trimLeft(char* szText, char trimchar) {
	char* szOrig = szText;
	while ((*szText) == trimchar) {
		szText++;
	}
	strcpy(szOrig, szText);
}

bool common_CheckBillID(char* Bbuffer) {
	int i;
	int j = 1;
	int Sum = 0;
	for (i = 11; i >= 0; i--) {
        j++;
        if(j>7)
			j=2;
		{
            Sum +=  (Bbuffer[i] - 48) * j ;
        }
    }
    Sum = Sum % 11 ;
    
	if (Sum == 1 || Sum == 0) {
        Sum = 0 ;
    } else {
		Sum = 11 - Sum;
	}
	if (Sum == Bbuffer[12] - 48) {
        return true;
    }
    return false;
}

bool common_CheckBillAmount(char* bufferID, char* bufferAmount) {
	char Fullbill[34] = { 0 };
	char bufferAmountTrim[17] = { 0 };
	int i;
	int j = 1;
	int Sum = 0;

	strcpy(bufferAmountTrim, bufferAmount);
	common_trimLeft(bufferAmountTrim, '0');
	strcat(Fullbill, bufferID);
	strcat(Fullbill, bufferAmountTrim);

	for (i = 10; i >= 0; i--) {
		j++;
		if (j > 7) j = 2; {
			Sum += (bufferAmount[i] - 48)* j;
		}
	}
	Sum = Sum % 11;
	if (Sum == 1 || Sum == 0) {
		Sum = 0;
	}
	else {
		Sum = 11 - Sum;
	}

	if (Sum != bufferAmount[11] - 48) {
		return false;
	}
	j = 1; Sum = 0;
	/* Ta inja Hamechi OK ! */
	for (i = strlen(Fullbill) - 2; i >= 0; i--) {
		j++;
		if (j > 7) j = 2; {
			Sum += (Fullbill[i] - 48)* j;
		}
	}
	Sum = Sum % 11;
	if (Sum == 1 || Sum == 0) {
		Sum = 0;
	}
	else {
		Sum = 11 - Sum;
	}
	if (Sum != Fullbill[strlen(Fullbill) - 1] - 48) {
		return false;
	}
	return true;
}


int common_GetOrgCode(char* bufferID) {
	int ttt;
	int ttt2;
    common_PadLeft(bufferID, 13, '0');
    ttt2 = bufferID[11];
    ttt = ttt2 - '0';
    return ttt;
}

void common_GetBillAmount(char* bufferAmount, char* Amount) {
    strncpy(Amount, bufferAmount, 8);
    common_trimLeft(Amount, '0');
}

//-------------------------------------------------------------------------------------------------------------
char* common_RevStr(const char* pStr, char* buffer) {
	int i, len = strlen(pStr);
	for (i = 0; i < len; i++) {
		buffer[len - i - 1] = pStr[i];
	}
	buffer[len] = '\0';
	return buffer;
}

int common_GenerateRandomNumber(int floor, int ceil, DateTime transactionDateTime) {
	int systemTime = (int)(transactionDateTime.year + transactionDateTime.month + transactionDateTime.day + transactionDateTime.hour + transactionDateTime.minutes + transactionDateTime.seconds);
	srand((unsigned int)systemTime);
	return (floor + (rand() % ceil));
}


void common_AddAmounts(const char* inputAmount1, const char* inputAmount2, char* output) {
	int i;
	int nLastTen = 0;
	char amount1[12 + 1];
	char amount2[12 + 1];
	int len1 = strlen(inputAmount1);
	int len2 = strlen(inputAmount2);

	strcpy(amount1, "000000000000");
	strcpy(amount2, "000000000000");

	strncpy(amount1 + (strlen(amount1) - len1), inputAmount1, len1);
	strncpy(amount2 + (strlen(amount2) - len2), inputAmount2, len2);

	for (i = 0; i < 12; i++) {
		int nT = (amount1[11 - i] - '0') + (amount2[11 - i] - '0') + nLastTen;
		output[11 - i] = nT%10 + '0';
		nLastTen = nT/10;
	}
	output[12] = '\0';

}

void common_AddAmounts_Report(const char* amt1, const char* amt2, char* output) {
	int i, nLastTen = 0;
	char tmp1[MAX_LEN] = { 0 };
	char tmp2[MAX_LEN] = { 0 };
	int len1 = strlen(amt1);
	int len2 = strlen(amt2);

	for (i = 0; i < MAX_LEN - len1; i++) {
		tmp1[i] = '0';
	}
	for (i = 0; i < MAX_LEN - len2; i++) {
		tmp2[i] = '0';
	}

	strncpy(tmp1 + (MAX_LEN - len1), amt1, len1);
	strncpy(tmp2 + (MAX_LEN - len2), amt2, len2);

	for (i = 0; i < MAX_LEN; i++) {
		int nT = (tmp1[MAX_LEN - 1 - i] - '0') + (tmp2[MAX_LEN - 1 - i] - '0') + nLastTen;
		output[MAX_LEN - 1 - i] = nT % 10 + '0';
		nLastTen = nT / 10;
	}
	output[MAX_LEN + 1] = '\0';
}

//const char *_szDefVersionD210 = "D212", *_szDefVersionS80 = "P512", *_szDefVersionS90 = "S912", *_szDefVersionAll = "PA13";


bool common_CheckNationalCode(const char* p) {
	char buffer[] = "0000000000";
	int i, reminder, sum = 0;

	if (strlen(p) != 10) {
		return false;
	}
	memcpy(buffer + 10 - strlen(p), p, strlen(p));
	reminder = (buffer[9] - '0');

	for (i = 0; i < 9; i++) {
		sum += (buffer[i] - '0')*(10 - i);
	}

	sum = (sum % 11);

	if (sum < 2 && sum == reminder)
		return true;
	return (sum + reminder == 11);
}
void _StrRev(char *_InStr, char *_OutStr) {
	char _Str[32] = { 0 };
	unsigned int i;
	for (i = 0; i < strlen(_InStr); i++) {
		_Str[i] = _InStr[strlen(_InStr) - i - 1];
	}
	_Str[strlen(_InStr)] = '\0';
	strcpy(_OutStr, _Str);
}


int GetNameOilTran(int Type) {
	int oilType;
	char szText[32] = { 0 };
	//DEBUG("type3");
	//DEBUGDWORD(Tran_Oil_Info->oilType);
	switch (Type)	{
	case OILTYPE_GASOLINE:
		oilType = TR("حجم سوخت(لیتر):", "Gasoline");
		break;
	case OILTYPE_WHITEOIL:
		oilType = TR("بنزین", "Kerosene");
		break;
	case OILTYPE_FAMWHITEOIL:
		oilType = TR("نفت سفید", "Famwhiteoil");
		break;
	case OILTYPE_FUELOIL:
		oilType = TR("نفت سفید خانوار", "Fuel Oil");
		break;
	case OILTYPE_GASOIL:
		oilType = TR("بالکی", "Gasoil");
		break;
	case OILTYPE_LIQGAS:
		oilType = TR("نفت کوره", "Liquefied Gas");
		break;
	case OILTYPE_FAMLIQGAS:
		oilType = TR("گاز مایع", "Famliqgas");
		break;
	case OIL_TYPE_NON_SUBSIDIZED_LIQUEFIED_GAS:
		oilType = TR("عدم تعریف کد پایانه یا کد فروشندگی", "Non Subsidized Liquefied Gas");
		break;
	case OIL_TYPE_AUTOMATIVE_LIQUID_GAS:
		oilType = TR("گاز مایع غیر یارانه ای", "Automobile Liquid Gas");
		break;
	default:
		oilType = TR("سیمکارت فعال راعوض کنید", "Unknown Issuer");
		break;
	}
	return oilType;
}
//=============================================================================






char* string_splitStringByCharacterAndIndex(char* outputString, char* inputString, int index, char sepratorCharacter) {
	char	*p1;
	char	*p2;
	int i;

	p1 = inputString;

	for (i = 0; i < index; i++) {
		if ((p2 = strchr(p1, sepratorCharacter)) == 0) {
			return 0;
		}
		p1 = p2 + 1;
	}

	if ((p2 = strchr(p1, sepratorCharacter)) == 0) {
		strcpy(outputString, p1);
	}
	else {
		int len = (int)(p2 - p1);
		strncpy(outputString, p1, len);
		outputString[len] = '\0';
	}


	return outputString;
}

bool common_CheckBillID_new(char* Bbuffer) {
	char szTmp[128] = { 0 };
	char szDigit[128] = { 0 };
	int nCheckDigit = 0;
	int i = 0, nCoef = 0;
	int dCalc = 0;

	if (strlen(Bbuffer) == 0)
	{
		return false;
	}

	if ((szTmp[0] = Bbuffer[strlen(Bbuffer) - 1]) == 0x00)
	{
		return false;
	}

	nCheckDigit = atoi(szTmp);
	memcpy(szDigit, Bbuffer, strlen(Bbuffer) - 1);
	dCalc = 0;
	for (i = strlen(szDigit) - 1, nCoef = 2; i >= 0; --i, ++nCoef)
	{
		dCalc += (szDigit[i] - 0x30) * nCoef;
		if (nCoef == 7)
			nCoef = 1;
	}

	dCalc = dCalc % 11;
	dCalc = (dCalc < 2) ? 0 : 11 - dCalc;

	if (dCalc != nCheckDigit)
	{
		return false;
	}
	return true;
}
bool common_CheckBillAmount_new(char* bufferID, char* bufferAmount) {
	char lpszSub[128], * pTemp, szMain[256];

	strcpy(lpszSub, bufferID);
	pTemp = lpszSub;
	while (*pTemp == '0')
		pTemp++;
	strcpy(szMain, pTemp);

	strcpy(lpszSub, bufferAmount);

	pTemp = lpszSub;
	while (*pTemp == '0')
		pTemp++;

	strcat(szMain, pTemp);
	if (common_CheckBillID_new(szMain))
	{
		return true;
	}

	return false;
}




typedef struct {
	const char *bin;
	const char *fa;
	const char *en;
} card_issuer_bin_entry_t;

static const card_issuer_bin_entry_t k_card_issuer_bins[] = {
	{ "603799", "بانک ملی ایران", "Bank Melli Iran" },
	{ "603769", "بانک صادرات", "Bank Saderat" },
	{ "610433", "بانک ملت", "Bank Mellat" },
	{ "589210", "بانک سپه", "Bank Sepah" },
	{ "627353", "بانک تجارت", "Bank Tejarat" },
	{ "585983", "بانک تجارت", "Bank Tejarat" },
	{ "627488", "بانک کارآفرین", "Karafarin Bank" },
	{ "603770", "بانک کشاورزی", "Bank Keshavarzi" },
	{ "639217", "بانک کشاورزی", "Bank Keshavarzi" },
	{ "627884", "بانک پارسیان", "Parsian Bank" },
	{ "622106", "بانک پارسیان", "Parsian Bank" },
	{ "628023", "بانک مسکن", "Bank Maskan" },
	{ "589463", "بانک رفاه", "Refah Bank" },
	{ "502229", "بانک پاسارگاد", "Bank Pasargad" },
	{ "639347", "بانک پاسارگاد", "Bank Pasargad" },
	{ "627412", "اقتصاد نوین", "EN Bank" },
	{ "627381", "سپه(انصار سابق)", "Bank Sepah (Ansar)" },
	{ "621986", "بانک سامان", "Saman Bank" },
	{ "639346", "بانک سینا", "Sina Bank" },
	{ "504706", "بانک شهر", "Shahr Bank" },
	{ "502806", "بانک شهر", "Shahr Bank" },
	{ "639607", "بانک سرمایه", "Sarmayeh Bank" },
	{ "627760", "پست بانک ایران", "Post Bank of Iran" },
	{ "606373", "بانک مهر ایران", "Mehr Iran Bank" },
	{ "636214", "بانک آینده", "Ayandeh Bank" },
	{ "627961", "صنعت و معدن", "Bank of Industry & Mine" },
	{ "502938", "بانک دی", "Day Bank" },
	{ "628157", "اعتباری توسعه", "Tosee Credit Inst." },
	{ "627648", "توسعه صادرات", "Export Dev. Bank" },
	{ "207177", "توسعه صادرات", "Export Dev. Bank" },
	{ "504172", "بانک رسالت", "Resalat Bank" },
	{ "502908", "توسعه تعاون", "Tosee Taavon Bank" },
	{ "505785", "ایران زمین", "Iran Zamin Bank" },
	{ "505416", "بانک گردشگری", "Tourism Bank" },
	{ "636949", "سپه(حکمت سابق)", "Bank Sepah (Hekmat)" },
	{ "639599", "سپه(قوامین سابق)", "Bank Sepah (Ghavamin)" },
	{ "639591", "سپه(قوامین سابق)", "Bank Sepah (Ghavamin)" },
	{ "505809", "بانک خاورمیانه", "Middle East Bank" },
	{ "585947", "بانک خاورمیانه", "Middle East Bank" },
	{ "505801", "سپه(کوثر سابق)", "Bank Sepah (Kosar)" },
	{ "606256", "موسسه  ملل", "Melal Credit Inst." },
	{ "300033", "ستارگان سپیر", "Setaregan Sepir" },
	{ "581874", "ایران ونزوئل", "Iran-Venezuela Bank" },
	{ "507677", "موسسه اع. نور", "Noor Credit Inst." },
	{ "186214", "بانک آینده", "Ayandeh Bank" },
	{ "636795", "بانک مرکزی", "Central Bank of Iran" },
	{ "16606", "بانک مرکزی", "Central Bank of Iran" },
	{ "639370", "بانک مرکزی", "Central Bank of Iran" },
};

const char* card_getIssuerBankNameUtf8(const char* szBin) {
	unsigned int i;
	if (!szBin || szBin[0] == '\0') return TR("بانک نامشخص", "Unknown Issuer");
	if (strncmp(szBin, "16606", 5) == 0) return TR("بانک مرکزی", "Central Bank of Iran");
	for (i = 0u; i < (unsigned int)(sizeof(k_card_issuer_bins) / sizeof(k_card_issuer_bins[0])); ++i) {
		if (strncmp(szBin, k_card_issuer_bins[i].bin, 6) == 0) {
			return TR(k_card_issuer_bins[i].fa, k_card_issuer_bins[i].en);
		}
	}
	return TR("بانک نامشخص", "Unknown Issuer");
}

const char* card_getIssuerBankNameCp1256(const char* szBin) {
	static char s_bank_cp1256[64];
	const char *utf8 = card_getIssuerBankNameUtf8(szBin);
	memset(s_bank_cp1256, 0, sizeof(s_bank_cp1256));
	fontManagement_utf8ToPaxPS(utf8, s_bank_cp1256, (unsigned int)sizeof(s_bank_cp1256));
	return s_bank_cp1256;
}
