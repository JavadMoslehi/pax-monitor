#ifndef _SIMORQCARD_H
#define _SIMORQCARD_H
//====================================================================================================
#include "PrimitiveTypes.h"
#include"DateTime.h"
//====================================================================================================
#define SIMORQ_CARD_APPLICATION_ID "\x01\x02\x03"
//====================================================================================================
typedef struct {
	int ownerId;
	unsigned char typeId;
	unsigned char subTypeId;
} Template;
typedef struct {
	int issueDate;
	int issueTime;
} IssuanceSerialNumber;
typedef struct {
	Template template;
	int retailerId;
	long long issuanceComponentId;
	IssuanceSerialNumber issuanceSerialNumber;
} ApplicationId;

typedef struct {
	int ownerId;
	unsigned char typeId;
	int serialNumber;
} ComponentId;



typedef struct {
	unsigned short versionNumber;
	unsigned int networkId;
	unsigned int applicationSerialNumber;
	unsigned char applicationStatus;
	unsigned int applicationDepositedAmount;
	DateTime applicationEndValidityDate;
	unsigned short applicationCurrencyCode;
	unsigned short keyTableVersion;
	unsigned short applicationRecycleCounter;
	unsigned char personalizationFlag;
	unsigned char applicationId[18 + 1];
	unsigned int applicationProductsIndex;
	unsigned char applicationLabelLanguageCode;
	unsigned char applicationLabel[20 + 1];
} ApplicationEnvironmentData;
ApplicationEnvironmentData applicationEnvironmentData;
//====================================================================================================

struct SimorqCardReport {
	// 7 --> debit, 4 --> load, 1 --> check in, 2 --> check out
	int transactionType;
	long amount;
	char jalaliDate[19 + 1];
	char miladiDate[19 + 1];
	char time[19 + 1];
};


struct SimorqCard {
	unsigned char errorCode;
	long balance;
	long balanceBeforeDebit;
	long balanceAfterDebit;
	long balanceBeforeCredit;
	long balanceAfterCredit;
	long transactionNo;
	unsigned char uid[7];
	unsigned char expirationDate[8];
	unsigned char applicationID4Settlement[36];
	unsigned char productID4Settlement[36];
	unsigned char internalProductId4Settlement[3];
	unsigned char pan4Settlement[19];
	struct SimorqCardReport report[10];
	int reportcounter;
};

// EOD Items
struct EOD_DATA {

	unsigned char KeyTableVersion;
	unsigned char NetworkID[3];

	unsigned char ApplicationID[3];
	int ApplicationOwnerID;
	int ApplicationRetailerID;

	int InternalProductID;
	int ProductOwnerID;
	int ProductRetailerID;

	char Title[50];

} eodData[10];

// KEY TABLE Items
struct KEY_TABLE {
	unsigned char KeyTableVersion;
	unsigned char KeyIndex1;
	unsigned char KeyIndex2;
	unsigned char KeyIndex3;
	unsigned char KeyIndex4;
	unsigned char KeyIndex5;
	unsigned char KeyIndex6;
	unsigned char KeyIndex7;
	unsigned char KeyIndex8;

} keyTable[10];

int eodRecordNumber;
int keyTableRecordNumber;

unsigned char FILE_EOD[50];
unsigned char FILE_KEY_TABLE[50];

////////////////////////////////////////////////////////

void setExpirationDate(long year, long month, long day, unsigned char* eprDate);

void setBalance(unsigned long balance, unsigned char* balanceArray);

void settransactionNo(long transactionNo, unsigned char* transactionNoArray);

unsigned long getAmount(unsigned char* num);

//void readEODFile();

//void readKeyTableFile();
unsigned char simorqCard_start();





//============================================================================================================

unsigned char simorqCard_start();
//============================================================================================================

//============================================================================================================



#endif // _SIMORQCARD_H


