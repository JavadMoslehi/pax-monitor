#include "../Inc/Iso8583bin.h"
#include "hps/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(iso_bin_field_pool, 256u, 128u)


#define		LEFT	(0)
#define		RIGHT	(1)


const int pv_FieldsFormat[128][3] = {
	/* Primary bitmap */
	{FIX_BIN,		8,		LEFT	},		// Secondary bitmap
	{LLVAR_BCD,		19,		RIGHT	},		// Primary account number
	{FIX_BCD,		6,		LEFT	},		// Processing code
	{FIX_BCD,		12,		LEFT	},		// Transaction amount
	{FIX_BCD,		12,		LEFT	},		// Reconciliation amount
	{FIX_BCD,		12,		LEFT	},		// Card holder billing amount
	{FIX_BCD,		10,		LEFT	},		// Transmission date and time
	{FIX_BCD,		8,		LEFT	},		// Card holder billing fee amount
	{FIX_BCD,		8,		LEFT	},		// Reconciliation conversion rate
	{FIX_BCD,		8,		LEFT	},		// Card holder billing conversion rate
	{FIX_BCD,		6,		LEFT	},		// Systems trace audit number
	{FIX_BCD,		6,		LEFT	},		// Local transaction time
	{FIX_BCD,		4,		LEFT	},		// Local transaction date
	{FIX_BCD,		4,		LEFT	},		// Expiration date
	{FIX_BCD,		4,		LEFT	},		// Settlement date
	{FIX_BCD,		4,		LEFT	},		// Conversion date
	{FIX_BCD,		4,		LEFT	},		// Capture date
	{FIX_BCD,		4,		LEFT	},		// Merchant type
	{FIX_BCD,		3,		LEFT	},		// Acquiring institution country code
	{FIX_BCD,		3,		LEFT	},		// Primary account number country code
	{FIX_BCD,		3,		LEFT	},		// Forwarding institution country code
	{FIX_BCD,		3,		LEFT	},		// Point of service record mode
	{FIX_BCD,		3,		LEFT	},		// Card sequence number
	{FIX_BCD,		3,		LEFT	},		// Network international identifier
	{FIX_BCD,		2,		LEFT	},		// Point of service condition code
	{FIX_BCD,		2,		LEFT	},		// Point of service PIN capture code
	{FIX_BCD,		1,		LEFT	},		// Authorization Identification response length
	{FIX_BCD,		9,		LEFT	},		// Transaction fee amount
	{FIX_BCD,		9,		LEFT	},		// Settlement fee amount
	{FIX_BCD,		9,		LEFT	},		// Transaction processing fee amount
	{FIX_BCD,		9,		LEFT	},		// Settlement processing fee amount
	{LLVAR_BCD,		11,		LEFT	},		// Acquirer institution identification code
	{LLVAR_BCD,		11,		LEFT	},		// Forwarding institution identification code
	{LLVAR_BCD,		11,		LEFT	},		// Extended primary account number
	{LLVAR_BCD,		37,		RIGHT	},		// Track 2 data
	{LLVAR_BCD,		104,	LEFT	},		// Track 3 data
	{FIX_ASC,		12,		LEFT	},		// Retrieval reference number
	{FIX_ASC,		6,		LEFT	},		// Authorization identification response
	{FIX_ASC,		2,		LEFT	},		// Response code
	{FIX_ASC,		3,		LEFT	},		// Service restriction code
	{FIX_ASC,		8,		LEFT	},		// Card acceptor terminal identification
	{FIX_ASC,		15,		LEFT	},		// Card acceptor identification code
	{FIX_ASC,		40,		LEFT	},		// Card acceptor name/location
	{LLVAR_BCD,		25,		LEFT	},		// Additional response data
	{LLVAR_BCD,		76,		LEFT	},		// Track 1 data
	{LLLVAR_ASC,	999,	LEFT	},		// Additional data - ISO
	{LLLVAR_ASC,	999,	LEFT	},		// Additional data - national
	{LLLVAR_ASC,	999,	LEFT	},		// Additional data - private
	{FIX_ASC,		3,		LEFT	},		// Transaction currency code
    {FIX_ASC,		3,		LEFT	},		// Reconciliation currency code
	{FIX_ASC,		3,		LEFT	},		// Cardholder billing currency code
	{FIX_BIN,		8,		LEFT	},		// Personal identification number (PIN) data
	{FIX_BCD,		16,		LEFT	},		// Security related control information
	{LLLVAR_BCD,	120,	LEFT	},		// Amounts, additional
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_BCD,	999,	LEFT	},		// Reserved for private use
	{FIX_BIN,		8,		LEFT	},		// Message authentication code field
	{FIX_BIN,		8,		LEFT	},		// Reserved for ISO use
	{FIX_BCD,		1,		LEFT	},		// Settlement code
	{FIX_BCD,		2,		LEFT	},		// Extended payment data
	{FIX_BCD,		3,		LEFT	},		// Receiving institution country code
	{FIX_BCD,		3,		LEFT	},		// Settlement institution country code
	{FIX_BCD,		3,		LEFT	},		// Network management information code
	{FIX_BCD,		4,		LEFT	},		// Message number
	{FIX_BCD,		4,		LEFT	},		// Last message number
	{FIX_ASC,		6,		LEFT	},		// Action date
	{FIX_ASC,		10,		LEFT	},		// Credits, number
	{FIX_BCD,		10,		LEFT	},		// Credits, reversal number
	{FIX_BCD,		10,		LEFT	},		// Debits, number
	{FIX_BCD,		10,		LEFT	},		// Debits, reversal number
	{FIX_BCD,		10,		LEFT	},		// Transfer, number
	{FIX_BCD,		10,		LEFT	},		// Transfer, reversal number
	{FIX_BCD,		10,		LEFT	},		// Inquiries, number
	{FIX_BCD,		10,		LEFT	},		// Authorizations, number
	{FIX_BCD,		12,		LEFT	},		// Credits, processing fee amount
	{FIX_BCD,		12,		LEFT	},		// Credits, transaction fee amount
	{FIX_BCD,		12,		LEFT	},		// Debits, processing fee amount
	{FIX_BCD,		12,		LEFT	},		// Debits, transaction fee amount
	{FIX_BCD,		16,		LEFT	},		// Credits, amount
	{FIX_BCD,		16,		LEFT	},		// Credits, reversal amount
	{FIX_BCD,		16,		LEFT	},		// Debits, amount
	{FIX_BCD,		16,		LEFT	},		// Debits, reversal amount
	{FIX_BCD,		42,		LEFT	},		// Original Data Elements
	{FIX_ASC,		1,		LEFT	},		// File update code
	{FIX_ASC,		2,		LEFT	},		// File security code
	{FIX_ASC,		6,		LEFT	},		// Response indicator
	{FIX_ASC,		7,		LEFT	},		// Service indicator
	{FIX_ASC,		42,		LEFT	},		// Replacement amounts
	{FIX_BIN,		16,		LEFT	},		// Message security code
	{FIX_BCD,		17,		LEFT	},		// Amount, net settlement
	{FIX_ASC,		25,		LEFT	},		// Payee
	{LLVAR_BCD,		11,		LEFT	},		// Settlement institution Id code
	{LLVAR_BCD,		11,		LEFT	},		// Receiving institution Id code
	{LLVAR_BCD,		17,		LEFT	},		// File name
	{LLVAR_BCD,		28,		LEFT	},		// Account identification 1
	{LLVAR_BCD,		28,		LEFT	},		// Account identification 2
	{LLLVAR_BCD,	100,	LEFT	},		// Transaction description
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for ISO use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for national use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for private use
	{LLLVAR_ASC,	999,	LEFT	},		// Reserved for private use
	{FIX_BIN,		8,		LEFT	}		// Message authentication code
};

void pv_ClearAssembledData() {
	memset(iso8583_AssembledData, 0, sizeof(iso8583_AssembledData));
}

int pv_AddField(int FieldIndex, char* FieldData, int nIndex) {
	int nFieldType = pv_FieldsFormat[FieldIndex][0];
	int nLength = pv_FieldsFormat[FieldIndex][1];
	int nPadSide = pv_FieldsFormat[FieldIndex][2];
	char szLength[4] = { 0 };
	switch (nFieldType) {
	case FIX_BIN:
		memcpy(iso8583_AssembledData + nIndex, FieldData, nLength);
		return nIndex + nLength;
	case FIX_BCD:
		return pv_AddBcd(nIndex, FieldData, nPadSide);
	case FIX_ASC:
		memcpy(iso8583_AssembledData + nIndex, FieldData, nLength);
		return nIndex + nLength;
	case LLVAR_BCD:
		sprintf(szLength, "%2.2d", strlen(FieldData));
		nIndex = pv_AddBcd(nIndex, szLength, LEFT);
		return pv_AddBcd(nIndex, FieldData, nPadSide);
	case LLLVAR_BCD:
		sprintf(szLength, "%3.3d", strlen(FieldData));
		nIndex = pv_AddBcd(nIndex, szLength, LEFT);
		return pv_AddBcd(nIndex, FieldData, nPadSide);
	case LLLVAR_ASC:
		nLength = strlen(FieldData);
		sprintf(szLength, "%3.3d", nLength);
		nIndex = pv_AddBcd(nIndex, szLength, LEFT);
		memcpy(iso8583_AssembledData + nIndex, FieldData, nLength);
		return nIndex + nLength;
	}
	return nIndex;
}

int pv_AddBcd(int nIndex, char* szData, int PadSide) {
	int i;
	int iMax;
	unsigned char szTemp[1024] = { 0 };
	iMax = strlen(szData);
	if ((iMax & 1) == 1) {
		if (PadSide == LEFT) {
			szTemp[0] = '0';
			strcpy((char*)szTemp + 1, szData);
			++iMax;
		}
		else {
			strcpy((char*)szTemp, szData);
			szTemp[iMax++] = '0';
		}
	}
	else {
		strcpy((char*)szTemp, szData);
	}
	for (i = 0; i < iMax; i += 2) {
		if (szTemp[i] < 0x40) {
			iso8583_AssembledData[nIndex] = szTemp[i] - '0';
		}
		else {
			iso8583_AssembledData[nIndex] = szTemp[i] - '7';
		}
		iso8583_AssembledData[nIndex] <<= 4;
		if (szTemp[i + 1]) {
			if (szTemp[i + 1] < 0x40) {
				iso8583_AssembledData[nIndex] |= szTemp[i + 1] - '0';
			}
			else {
				iso8583_AssembledData[nIndex] |= szTemp[i + 1] - '7';
			}
		}
		++nIndex;
	}
	return nIndex;
}

int pv_PrepareBitmap(int nIndex) {
	int i;
	char primarybitmap[8] = { 0 };
	char secondarybitmap[8] = { 0 };
	bool SecondaryNeeded = false;
	for (i = 64; i < 128; i++) {
		if (pv_Fields[i]) {
			secondarybitmap[(i & (~64)) >> 3] |= 1 << (7 - ((i & (~64)) & 7));
			SecondaryNeeded = true;
		}
	}
	iso8583_ClearField(1);
	if (SecondaryNeeded) {
		pv_Fields[0] = (char*)iso_bin_field_pool_malloc(8);
		memcpy(pv_Fields[0], secondarybitmap, 8);
	}
	for (i = 0; i < 64; i++) {
		if (pv_Fields[i]) {
			primarybitmap[i >> 3] |= 1 << (7 - (i & 7));
		}
	}
	memcpy(iso8583_AssembledData + nIndex, primarybitmap, 8);
	nIndex += 8;
	return nIndex;
}

int pv_ReadBcd(int nIndex, char* szData, int nLength, int nPadSide) {
	int i;
	int iMax;
	char c;
	bool bOdd = (nLength & 1) == 1;
	char szTemp[1024] = { 0 };
	if (bOdd) {
		++nLength;
	}
	for (i = 0, iMax = nLength; i < iMax; i++) {
		c = iso8583_AssembledData[nIndex + (i >> 1)];
		szTemp[i] = ((i & 1) == 1) ? c & 0x0F : ((unsigned char)c) >> 4;
		if (szTemp[i] < 10) {
			szTemp[i] += 0x30;
		}
		else {
			szTemp[i] += 0x37;
		}
	}
	if (nPadSide == LEFT) {
		strcpy(szData, szTemp + (bOdd ? 1 : 0));
	}
	else {
		if (bOdd) {
			strcpy(szData, szTemp);
			szData[strlen(szData) - 1] = '\0';
		}
		else {
			strcpy(szData, szTemp);
		}
	}
	return nIndex + ((nLength) >> 1);
}

int pv_ReadBin(int nIndex, char* pData, int length) {
	memcpy(pData, iso8583_AssembledData + nIndex, length);
	return nIndex + length;
}

bool pv_FieldExist(char* primerybitmap, char* secondarybitmap, int nFieldNumber) {
	int currentor;
	char* currentbitmap;
	if (nFieldNumber > 64) {
		currentbitmap = secondarybitmap;
		nFieldNumber -= 64;
	}
	else {
		currentbitmap = primerybitmap;
	}
	if (currentbitmap) {
		currentor = 1 << (7 - (nFieldNumber & 7));
		return (currentbitmap[nFieldNumber >> 3] & currentor) == currentor;
	}
	else {
		return false;
	}
}

int pv_ReadField(int nIndex, int FieldIndex) {
	int nReadLength;
	char szTemp[1024] = { 0 };
	int FieldLength = pv_FieldsFormat[FieldIndex][1];
	int nPadSide = pv_FieldsFormat[FieldIndex][2];
	switch (pv_FieldsFormat[FieldIndex][0]) {
	case FIX_BIN:
		iso8583_SetFieldDataBinary(FieldIndex + 1, (char*)iso8583_AssembledData + nIndex);
		nIndex += FieldLength;
		break;
	case FIX_BCD:
		nIndex = pv_ReadBcd(nIndex, szTemp, FieldLength, nPadSide);
		iso8583_SetFieldData(FieldIndex + 1, szTemp);
		break;
	case FIX_ASC:
		strncpy(szTemp, (char*)iso8583_AssembledData + nIndex, FieldLength);
		iso8583_SetFieldData(FieldIndex + 1, szTemp);
		nIndex += FieldLength;
		break;
	case LLVAR_BCD:
		nIndex = pv_ReadBcd(nIndex, szTemp, 2, LEFT);
		nReadLength = atol(szTemp);
		nIndex = pv_ReadBcd(nIndex, szTemp, nReadLength, nPadSide);
		iso8583_SetFieldData(FieldIndex + 1, szTemp);
		break;
	case LLLVAR_BCD:
		nIndex = pv_ReadBcd(nIndex, szTemp, 3, LEFT);
		nReadLength = atol(szTemp);
		nIndex = pv_ReadBcd(nIndex, szTemp, nReadLength, nPadSide);
		iso8583_SetFieldData(FieldIndex + 1, szTemp);
		break;
	case LLLVAR_ASC:
		nIndex = pv_ReadBcd(nIndex, szTemp, 3, LEFT);
		nReadLength = atol(szTemp);
		memcpy(szTemp, (char*)iso8583_AssembledData + nIndex, nReadLength);
		iso8583_SetFieldDataVarBinary(FieldIndex + 1, szTemp, nReadLength);
		nIndex += nReadLength;
		break;
	}
	return nIndex;
}

void pv_ClearFields() {
	int i;
	iso8583_MTI = 0;
	for (i = 0; i < 128; i++) {
		if (pv_Fields[i]) {
			iso_bin_field_pool_free_ptr(pv_Fields[i]);
		}
	}
	memset(pv_Fields, 0, sizeof(pv_Fields));
	memset(pv_FieldsLength, 0, sizeof(pv_FieldsLength));
}

void iso8583_ctor(void) {
	pv_ClearFields();
	pv_ClearAssembledData();
}

void iso8583_dtor(void) {
	pv_ClearFields();
	pv_ClearAssembledData();
}

void iso8583_SetFieldData(int nFieldIndex, char* szData) {
	--nFieldIndex;
	if (pv_Fields[nFieldIndex]) {
		iso_bin_field_pool_free_ptr(pv_Fields[nFieldIndex]);
	}
	pv_Fields[nFieldIndex] = (char*)iso_bin_field_pool_malloc(strlen(szData) + 1);
	strcpy(pv_Fields[nFieldIndex], szData);
	pv_FieldsLength[nFieldIndex] = (short)strlen(szData);
}

void iso8583_SetFieldDataLong(int nFieldIndex, long int nData) {
	char szFormat[10] = { 0 };
	char szData[20] = { 0 };
	switch (pv_FieldsFormat[nFieldIndex][0]) {
	case FIX_ASC:
	case FIX_BCD:
		sprintf(szFormat, "%%%d.%dd", pv_FieldsFormat[nFieldIndex - 1][1], pv_FieldsFormat[nFieldIndex - 1][1]);
		break;
	default:
		strcpy(szFormat, "%d");
		break;
	}
	sprintf(szData, szFormat, nData);
	iso8583_SetFieldData(nFieldIndex, szData);
}

void iso8583_SetFieldDataBinary(int nFieldIndex, char* pData) {
	int nLength;
	nLength = pv_FieldsFormat[nFieldIndex - 1][1];
	iso8583_SetFieldDataVarBinary(nFieldIndex, pData, nLength);
}

void iso8583_SetFieldDataVarBinary(int nFieldIndex, char* pData, int nLength) {
	--nFieldIndex;
	if (pv_Fields[nFieldIndex]) {
		iso_bin_field_pool_free_ptr(pv_Fields[nFieldIndex]);
	}
	pv_Fields[nFieldIndex] = (char*)iso_bin_field_pool_malloc(nLength);
	memcpy(pv_Fields[nFieldIndex], pData, nLength);
	pv_FieldsLength[nFieldIndex] = nLength;
}

bool iso8583_GetFieldData(int nFieldIndex, char* szData) {
	--nFieldIndex;
	if (pv_Fields[nFieldIndex]) {
		memcpy(szData, pv_Fields[nFieldIndex], pv_FieldsLength[nFieldIndex]);
		return true;
	}
	else {
		return false;
	}
}

void iso8583_ClearField(int nFieldIndex) {
	--nFieldIndex;
	if (pv_Fields[nFieldIndex]) {
		iso_bin_field_pool_free_ptr(pv_Fields[nFieldIndex]);
	}
	pv_Fields[nFieldIndex] = NULL;
}

int iso8583_Assemble(void) {
	char szMTI[5] = { 0 };
	int nIndex;
	int i;
	pv_ClearAssembledData();
	sprintf(szMTI, "%4.4d", iso8583_MTI);
	nIndex = 0;
	nIndex = pv_AddBcd(nIndex, szMTI, LEFT);
	nIndex = pv_PrepareBitmap(nIndex);
	for (i = 0; i < 128; i++) {
		if (pv_Fields[i]) {
			nIndex = pv_AddField(i, pv_Fields[i], nIndex);
		}
	}
	return nIndex;
}

bool iso8583_DisAssemble(void) {
	char szMTI[5] = { 0 };
	int nIndex = 0;
	int i;
	char primerybitmap[8] = { 0 };

	pv_ClearFields();

	nIndex = pv_ReadBcd(nIndex, szMTI, 4, LEFT);
	iso8583_MTI = atol(szMTI);
	nIndex = pv_ReadBin(nIndex, primerybitmap, 8);

	for (i = 0; i < 128; i++) {
		if (pv_FieldExist(primerybitmap, pv_Fields[0], i)) {
			nIndex = pv_ReadField(nIndex, i);
		}
	}
	return true;
}


