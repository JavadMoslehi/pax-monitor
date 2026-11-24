
#include "..\Inc\SimorqCard.h"
//============================================================================================================
#include "..\Inc\Common.h"
#include "..\Inc\DesfireEv1Card.h"
#include "..\Inc\Utility.h"
//============================================================================================================
unsigned char simorqCard_isThisCardSimorqType() {
	int i;
	unsigned char applicationsId[512] = { 0 };
	unsigned short applicationsIdLength = 0;
	desfireEv1Card_getApplicationsIdWhichExistInCard(&applicationsId[0], &applicationsIdLength);
	if (applicationsIdLength != 0) {
		int numberOfApplicationsInCard = applicationsIdLength / 3;


		for (i = 0; i < numberOfApplicationsInCard; i++) {

			if (memcmp(&applicationsId[i * 3], SIMORQ_CARD_APPLICATION_ID, sizeof(SIMORQ_CARD_APPLICATION_ID)) == 0) {
				return true;
			}
		}
	}
	return false;
}
unsigned char simorqCard_selectCardApplicationId() {
	unsigned char simorghApplicationId[3] = { 0x00, 0x00, 0x00 };
	return desfireEv1Card_selectApplicationId(simorghApplicationId, sizeof(simorghApplicationId));
}
unsigned char simorqCard_getApplicationSelectedKeySetting(unsigned char *outputKeySetting, unsigned short *outputKeySettingLength) {
	unsigned char arrayKeySetting[512] = { 0 };
	unsigned short arrayKeySettingLength = 0;
	unsigned char result = desfireEv1Card_getApplicationSelectedKeySetting(&arrayKeySetting[0], &arrayKeySettingLength);
	memcpy(outputKeySetting, arrayKeySetting, arrayKeySettingLength);
	*outputKeySettingLength = arrayKeySettingLength;
	return result;
}
unsigned char simorqCard_getSimorqCardUid(unsigned char *simorqCardUid, unsigned short *simorqCardUidLength) {
	unsigned char uid[8] = { 0 };
	unsigned short uidLength = 0;
	unsigned char result = desfireEv1Card_getCardUid(&uid[0], &uidLength);
	if (result == true) {
		uid[7] = uid[0] ^ uid[1] ^ uid[2] ^ uid[3] ^ uid[4] ^ uid[5] ^ uid[6];
		memcpy(&simorqCardUid[0], &uid[0], sizeof(uid));
		*simorqCardUidLength = sizeof(uid);
		return true;
	}
	return false;
}
unsigned char simorqCard_selectSimorqApplicationId() {
	unsigned char simorghApplicationId[3] = { 0x01, 0x02, 0x03 };
	return desfireEv1Card_selectApplicationId(simorghApplicationId, sizeof(simorghApplicationId));
}
ApplicationEnvironmentData simorqCard_readApplicationEnvironmentFile() {
	unsigned char data[100] = { 0 };
	unsigned short dataLength = 0;
	//========================================================================================================
	unsigned char bitArray[8 * 100] = { 0 };
	//========================================================================================================
	memset(&applicationEnvironmentData, 0, sizeof(applicationEnvironmentData));
	//========================================================================================================
	desfireEv1Card_readStandardOrBackupFile(&data[0], &dataLength, FILE_ID_APPLICATION_ENVIRONMENT_DATA);
	convertUnsignedCharArrayToBitArray(data, 100, bitArray, 800);
	{
		int currentBitPosition = 0;
		int numberOfBits;
		//int i;



		//unsigned char applicationEnvironmentDataTemporary[100];
		//piccReader_sendCommandReadApplicationEnvironmentDataFileToDesfireEv1(paxCommandApdu, paxResponseApdu);
		//memcpy(&applicationEnvironmentDataTemporary, paxResponseApdu->DataOut, paxResponseApdu->LenOut);
		//convertUnsignedCharArrayToBitArray(applicationEnvironmentDataTemporary, 100, bitArray, 800);
		convertUnsignedCharArrayToBitArray(data, 100, bitArray, 800);



#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
		
		communicationPort_usb_int_sendAsDecimal("dataLength: ", dataLength, ", ");
		for (i = 0; i < dataLength; i++) {
			communicationPort_usb_characterArray_sendElementAsHexaDecimal("applicationEnvironmentData[", i, "]: ", data[i], ", ");
		}
#endif 


		{
			numberOfBits = 10;
			applicationEnvironmentData.versionNumber = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("versionNumber: %d\n", versionNumber);
			//printf("versionNumber: 0x%X\n", versionNumber);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("bitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			communicationPort_usb_character_sendAsHexaDecimal("versionNumber: ", applicationEnvironmentData.versionNumber, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 24;
			applicationEnvironmentData.networkId = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("networkId: 0x%X\n", networkId);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/



#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			communicationPort_usb_character_sendAsHexaDecimal("networkId: ", applicationEnvironmentData.networkId, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 32;
			applicationEnvironmentData.applicationSerialNumber = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("applicationSerialNumber: %d\n", applicationSerialNumber);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			communicationPort_usb_character_sendAsHexaDecimal("applicationSerialNumber: ", applicationEnvironmentData.applicationSerialNumber, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 8;
			applicationEnvironmentData.applicationStatus = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("applicationStatus: %d\n", applicationStatus);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			//communicationPort_usb_character_sendAsHexaDecimal("applicationStatus: ", applicationStatus, ", ");
			communicationPort_usb_int_sendAsDecimal("applicationStatus: ", applicationEnvironmentData.applicationStatus, ", ");
#endif

			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 32;
			applicationEnvironmentData.applicationDepositedAmount = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("applicationDepositedAmount: %d\n", applicationDepositedAmount);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			//communicationPort_usb_character_sendAsHexaDecimal("applicationDepositedAmount: ", applicationDepositedAmount, ", ");
			communicationPort_usb_int_sendAsDecimal("applicationDepositedAmount: ", applicationEnvironmentData.applicationDepositedAmount, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			{
				numberOfBits = 7;
				applicationEnvironmentData.applicationEndValidityDate.year = (short)convertBitArrayToLong(bitArray + currentBitPosition, numberOfBits);
				applicationEnvironmentData.applicationEndValidityDate.year += 1990;
				//printf("year: %d\n", year);
				/*
				for (i = 0; i < numberOfBits ; i++) {
				printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
				}
				*/

#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
				communicationPort_usb_int_sendAsDecimal("year: ", applicationEnvironmentData.applicationEndValidityDate.year, ", ");
#endif 

				currentBitPosition += numberOfBits;
			}
			{
				numberOfBits = 4;
				applicationEnvironmentData.applicationEndValidityDate.month = (char)convertBitArrayToLong(bitArray + currentBitPosition, numberOfBits);
				//printf("month: %d\n", month);
				/*
				for (i = 0; i < numberOfBits ; i++) {
				printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
				}
				*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
				communicationPort_usb_int_sendAsDecimal("month: ", applicationEnvironmentData.applicationEndValidityDate.month, ", ");
#endif 

				currentBitPosition += numberOfBits;
			}
			{
				numberOfBits = 5;
				applicationEnvironmentData.applicationEndValidityDate.day = (char)convertBitArrayToLong(bitArray + currentBitPosition, numberOfBits);
				//printf("day: %d\n", day);
				/*
				for (i = 0; i < numberOfBits ; i++) {
				printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
				}
				*/

#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
				communicationPort_usb_int_sendAsDecimal("day: ", applicationEnvironmentData.applicationEndValidityDate.day, ", ");
#endif 

				currentBitPosition += numberOfBits;
			}
		}
		{
			numberOfBits = 10;
			applicationEnvironmentData.applicationCurrencyCode = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("applicationCurrencyCode: %d\n", applicationCurrencyCode);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			communicationPort_usb_int_sendAsDecimal("applicationCurrencyCode: ", applicationEnvironmentData.applicationCurrencyCode, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 10;
			applicationEnvironmentData.keyTableVersion = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("keyTableVersion: %d\n", keyTableVersion);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			communicationPort_usb_int_sendAsDecimal("keyTableVersion: ", applicationEnvironmentData.keyTableVersion, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 9;
			applicationEnvironmentData.applicationRecycleCounter = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("applicationRecycleCounter: %d\n", applicationRecycleCounter);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/

#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			communicationPort_usb_int_sendAsDecimal("applicationRecycleCounter: ", applicationEnvironmentData.applicationRecycleCounter, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 3;
			applicationEnvironmentData.personalizationFlag = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("personalizationFlag: %d\n", personalizationFlag);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			communicationPort_usb_character_sendAsHexaDecimal("personalizationFlag: ", applicationEnvironmentData.personalizationFlag, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{

			numberOfBits = 138;
			memset(&applicationEnvironmentData.applicationId, 0, sizeof(&applicationEnvironmentData.applicationId));
			//convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			convertBitArrayToUnsignedCharArray(bitArray + currentBitPosition, numberOfBits, &applicationEnvironmentData.applicationId[0], sizeof(&applicationEnvironmentData.applicationId));
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/
			/*
			for (i = 0; i < sizeof(applicationId) ; i++) {
			//printf("applicationId[%d]: %d\n", i , applicationId[i]);
			printf("applicationId[%d]: 0x%02X\n", i , applicationId[i]);
			}
			*/
			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 32;
			applicationEnvironmentData.applicationProductsIndex = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("applicationProductsIndex: %d\n", applicationProductsIndex);
			//printf("applicationProductsIndex: 0x%02X\n", applicationProductsIndex);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			//communicationPort_usb_character_sendAsHexaDecimal("applicationProductsIndex: ", applicationProductsIndex, ", ");
			communicationPort_usb_int_sendAsDecimal("applicationProductsIndex: ", applicationEnvironmentData.applicationProductsIndex, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			//unsigned int applicationLabelLanguageCode;
			numberOfBits = 8;
			applicationEnvironmentData.applicationLabelLanguageCode = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			//printf("applicationLabelLanguageCode: %d\n", applicationLabelLanguageCode);
			//printf("applicationLabelLanguageCode: 0x%02X\n", applicationLabelLanguageCode);
			/*
			for (i = 0; i < numberOfBits ; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/


#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
			communicationPort_usb_int_sendAsDecimal("applicationLabelLanguageCode: ", applicationEnvironmentData.applicationLabelLanguageCode, ", ");
#endif 

			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 160;
			//applicationLabel = convertBitArrayToInteger(bitArray + currentBitPosition, numberOfBits);
			memset(applicationEnvironmentData.applicationLabel, 0, sizeof(applicationEnvironmentData.applicationLabel));
			convertBitArrayToUnsignedCharArray(bitArray + currentBitPosition, numberOfBits, applicationEnvironmentData.applicationLabel, sizeof(applicationEnvironmentData.applicationLabel));

			/*
			for (i = 0; i < sizeof(applicationLabel); i++ ) {
			//printf("applicationLabel[%d]: %c\n", i, applicationLabel[i]);
			//printf("applicationLabel[%d]: %d\n", i, applicationLabel[i]);
			printf("applicationLabel[%d]: 0x%02X\n", i, applicationLabel[i]);
			}
			*/
			/*
			for (i = 0; i < numberOfBits; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/
			currentBitPosition += numberOfBits;
		}
		{
			numberOfBits = 308;
			/*
			for (i = 0; i < numberOfBits; i++) {
			printf("BitArray[%d]: %d\n", i + currentBitPosition, bitArray[i + currentBitPosition]);
			}
			*/
			currentBitPosition += numberOfBits;
		}
		//printf("currentBitPosition: %d\n", currentBitPosition);
	}
	return applicationEnvironmentData;
}
unsigned char simorqCard_start() {
	unsigned char simorqCardUid[8] = { 0 };
	{

		if (simorqCard_isThisCardSimorqType() == false) {
			return false;
		}
		else {
		}
	}
	{
		if (simorqCard_selectCardApplicationId() == false) {
			return false;
		}
		else {
		}
	}
	{
		int i;
		unsigned char applicationKeySetting[512] = { 0 };
		unsigned short applicationKeySettingLength = 0;
		if (simorqCard_getApplicationSelectedKeySetting(&applicationKeySetting[0], &applicationKeySettingLength) == false) {
			return false;
		}
		else {
			for (i = 0; i < applicationKeySettingLength; i++) {
				communicationPort_usb_characterArray_sendElementAsHexaDecimal("applicationKeySetting[", i, "]: ", applicationKeySetting[i], ",");
			}
		}
	}
	{
		int i;
		unsigned short simorqCardUidLength = 0;
		if (simorqCard_getSimorqCardUid(&simorqCardUid[0], &simorqCardUidLength) == false) {
			return false;
		}
		else {
			for (i = 0; i < simorqCardUidLength; i++) {
				communicationPort_usb_characterArray_sendElementAsHexaDecimal("simorqCardUid[", i, "]: ", simorqCardUid[i], ",");
			}

		}
	}
	{
		if (simorqCard_selectSimorqApplicationId() == false) {
			return false;
		}
		else {
		}
	}
	{
		int i;
		unsigned char applicationKeySetting[512] = { 0 };
		unsigned short applicationKeySettingLength = 0;
		if (simorqCard_getApplicationSelectedKeySetting(&applicationKeySetting[0], &applicationKeySettingLength) == false) {
			return false;
		}
		else {
			for (i = 0; i < applicationKeySettingLength; i++) {
				communicationPort_usb_characterArray_sendElementAsHexaDecimal("applicationKeySetting[", i, "]: ", applicationKeySetting[i], ",");
			}
		}
	}
	{
		simorqCard_readApplicationEnvironmentFile();



//#ifdef DEBUG_LEVEL_ON_SIMORQ_EPURSE
//		communicationPort_usb_int_sendAsDecimal("versionNumber: ", applicationEnvironmentData.versionNumber, "");
//		communicationPort_usb_character_sendAsHexaDecimal("networkId: ", applicationEnvironmentData.networkId, "");
//		communicationPort_usb_int_sendAsDecimal("applicationSerialNumber: ", applicationEnvironmentData.applicationSerialNumber, "");
//		communicationPort_usb_int_sendAsDecimal("applicationStatus: ", applicationEnvironmentData.applicationStatus, "");
//		communicationPort_usb_int_sendAsDecimal("applicationDepositedAmount: ", applicationEnvironmentData.applicationDepositedAmount, "");
//		communicationPort_usb_int_sendAsDecimal("year: ", applicationEnvironmentData.applicationEndValidityDate.Year, "");
//		communicationPort_usb_int_sendAsDecimal("month: ", applicationEnvironmentData.applicationEndValidityDate.Month, "");
//		communicationPort_usb_int_sendAsDecimal("day: ", applicationEnvironmentData.applicationEndValidityDate.Day, "");
//		communicationPort_usb_int_sendAsDecimal("applicationCurrencyCode: ", applicationEnvironmentData.applicationCurrencyCode, "");
//		communicationPort_usb_int_sendAsDecimal("keyTableVersion: ", applicationEnvironmentData.keyTableVersion, "");
//		communicationPort_usb_int_sendAsDecimal("applicationRecycleCounter: ", applicationEnvironmentData.applicationRecycleCounter, "");
//		communicationPort_usb_int_sendAsDecimal("personalizationFlag: ", applicationEnvironmentData.personalizationFlag, "");
//		communicationPort_usb_string_send("applicationId: ", applicationEnvironmentData.applicationId, "");
//		communicationPort_usb_int_sendAsDecimal("applicationProductsIndex: ", applicationEnvironmentData.applicationProductsIndex, "");
//		communicationPort_usb_int_sendAsDecimal("applicationLabelLanguageCode: ", applicationEnvironmentData.applicationLabelLanguageCode, "");
//		communicationPort_usb_string_send("applicationLabel: ", applicationEnvironmentData.applicationLabel, "");
//#endif


	}








	return true;
}
//============================================================================================================


































































































































//============================================================================================================
void setExpirationDate(long year, long month, long day, unsigned char* eprDate) {
	unsigned char expirationDate[7 + 1];
	memset(&expirationDate, 0, 8);
	int i;
	for (i = 0; i < 4; i++) {
		expirationDate[3 - i] = (unsigned char)(year % 10);
		year /= 10;
	}
	expirationDate[4] = (unsigned char)month / 10;
	expirationDate[5] = (unsigned char)month % 10;

	expirationDate[6] = (unsigned char)day / 10;
	expirationDate[7] = (unsigned char)day % 10;

	memcpy(eprDate, expirationDate, 8);

}

unsigned long getAmount(unsigned char* num){
	unsigned long amount = 0;

	amount = num[0] * 1000000 + num[1] * 100000 + num[2] * 10000 + num[3] * 1000 + num[4] * 100 + num[5] * 10 + num[6];

	return amount;
}

void setBalance(unsigned long balance, unsigned char* balanceArray) {
	unsigned char i = 0, len;
	unsigned int n[7];
	memset(&balanceArray[0], 0, 7);


	do {
		n[i] = balance % 10;
		balance = (unsigned int)(balance / 10);
		i++;
	} while (balance);

	len = i;
	for (i = 0; i < len; i++) {
		balanceArray[6 - i] = n[i];
	}
}

void settransactionNo(long transactionNo, unsigned char* transactionNoArray) {
	unsigned char i = 0;
	unsigned char len;
	unsigned int n[10];
	memset(&transactionNoArray[0], 0, 10);

	do {
		n[i] = transactionNo % 10;
		transactionNo = (unsigned int)(transactionNo / 10);
		i++;
	} while (transactionNo);

	len = i;
	for (i = 0; i < len; i++) {
		transactionNoArray[9 - i] = n[i];
	}
}

void eodRecords2eodStructs(unsigned char *rec, struct EOD_DATA *eod_data) {
	int i;
	int j;
	int k;

	// number of EOD items is 9
	// KeyTableRecord;ApplicationId;ApplicationOwner;ApplicationRetailerID;ProductId;ProductOwner;ProductRetailerID;NetworkID;Title/

	unsigned char items[9][50];
	memset(&items, 0, sizeof(items));

	j = 0;
	for (i = 0; i < 9; i++) {

		k = 0;
		while (rec[j] != 0x3B) {// 3B --> ;
			if (i < 8)
				items[i][k + 1] = rec[j] - 0x30; // number = number ascii code - 0x30
			else
				items[i][k + 1] = rec[j]; // title is characters

			j++;
			k++;
		}
		items[i][0] = k;
		j++;
	}

	eod_data->KeyTableVersion = (unsigned char)DecimalByteArrayToNum(&items[0][1], items[0][0]);

	eod_data->ApplicationID[0] = items[1][1] * 16 + items[1][2];
	eod_data->ApplicationID[1] = items[1][3] * 16 + items[1][4];
	eod_data->ApplicationID[2] = items[1][5] * 16 + items[1][6];

	eod_data->ApplicationOwnerID = DecimalByteArrayToNum(&items[2][1], items[2][0]);
	eod_data->ApplicationRetailerID = DecimalByteArrayToNum(&items[3][1], items[3][0]);
	eod_data->InternalProductID = DecimalByteArrayToNum(&items[4][1], items[4][0]);
	eod_data->ProductOwnerID = DecimalByteArrayToNum(&items[5][1], items[5][0]);
	eod_data->ProductRetailerID = DecimalByteArrayToNum(&items[6][1], items[6][0]);

	eod_data->NetworkID[0] = items[7][1] * 16 + items[7][2];
	eod_data->NetworkID[1] = items[7][3] * 16 + items[7][4];
	eod_data->NetworkID[2] = items[7][5] * 16 + items[7][6];

	memcpy(&eod_data->Title[0], &items[8][1], items[8][0]);
}

void parseEOD(unsigned char *content) {
	unsigned char records[10][100];
	memset(&records[0][0], 0, sizeof(records));

	int i = 0, j = 0, k = 0;
	while (content[i] != NULL) {
		if (content[i] == 0x2F) {
			i += 3; // 2F 0D 0A  -->  / CR LF
			j++;
			k = 0;
		}

		records[j][k] = content[i];

		k++;
		i++;
	}

	eodRecordNumber = j;

	for (i = 0; i < j; i++) {
		eodRecords2eodStructs(&records[i][0], &eodData[i]);
	}
}

//void readEODFile() {
//
//	unsigned char ret;
//
//	unsigned char buff[1000];
//	memset(&buff[0], 0, sizeof(buff));
//
//	ret = FileRead(FILE_EOD, 0, &buff, sizeof(buff));
//
//	parseEOD(&buff[0]);
//
//
//	//    PortSends(channel,&buff[0],(unsigned short)sizeof(buff));
//
//}

//void keyTableRecords2keyTableStructs(unsigned char *rec, struct KEY_TABLE *key_table)
//{
//	int i, j, k;
//
//	// number of Key Table items is 9
//	// KeyTableRecord;KeyIndex1;KeyIndex2;KeyIndex3;KeyIndex4;KeyIndex5;KeyIndex6;KeyIndex7;KeyIndex8;/
//
//	unsigned char items[9][50];
//	memset(&items, 0, sizeof(items));
//
//	j = 0;
//	for (i = 0; i<9; i++) {
//
//		k = 0;
//		while (rec[j] != 0x3B) // 3B --> ;
//		{
//			items[i][k + 1] = rec[j] - 0x30; // number = number ascii code - 0x30
//
//			j++;
//			k++;
//		}
//		items[i][0] = k;
//		j++;
//	}
//
//	key_table->KeyTableVersion = DecimalByteArrayToNum(&items[0][1], items[0][0]);
//	key_table->KeyIndex1 = DecimalByteArrayToNum(&items[1][1], items[1][0]);
//	key_table->KeyIndex2 = DecimalByteArrayToNum(&items[2][1], items[2][0]);
//	key_table->KeyIndex3 = DecimalByteArrayToNum(&items[3][1], items[3][0]);
//	key_table->KeyIndex4 = DecimalByteArrayToNum(&items[4][1], items[4][0]);
//	key_table->KeyIndex5 = DecimalByteArrayToNum(&items[5][1], items[5][0]);
//	key_table->KeyIndex6 = DecimalByteArrayToNum(&items[6][1], items[6][0]);
//	key_table->KeyIndex7 = DecimalByteArrayToNum(&items[7][1], items[7][0]);
//	key_table->KeyIndex8 = DecimalByteArrayToNum(&items[8][1], items[8][0]);
//}

//void parseKeyTable(unsigned char *content) {
//	unsigned char records[10][50];
//	memset(&records[0][0], 0, sizeof(records));
//
//	int i = 0, j = 0, k = 0;
//	while (content[i] != NULL) {
//
//		if (content[i] == 0x2F) {
//			i += 3; // 2F 0D 0A  -->  / CR LF
//			j++;
//			k = 0;
//		}
//
//		records[j][k] = content[i];
//
//		k++;
//		i++;
//	}
//
//	keyTableRecordNumber = j;
//
//	for (i = 0; i<j; i++) {
//		keyTableRecords2keyTableStructs(&records[i][0], &keyTable[i]);
//	}
//
//}

//void readKeyTableFile() {
//
//	unsigned char ret;
//
//	unsigned char buff[500];
//	memset(&buff[0], 0, sizeof(buff));
//
//	ret = FileRead(FILE_KEY_TABLE, 0, &buff, sizeof(buff));
//
//	parseKeyTable(&buff[0]);
//
//}
//============================================================================================================


