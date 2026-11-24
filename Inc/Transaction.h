#ifndef _TRANSACTION_H
#define _TRANSACTION_H
//==================================================================================================
#include "../Inc/net.h"
#include "../Inc/Common.h"
#include "../Inc/CommonTypes.h"
//==================================================================================================


typedef struct {
	char mti[4 + 1];
	int traceNumber;
	char referenceNumber[MAXIMUM_NUMBER_OF_REFERENCE_NUMBER + 1];
	char terminalId[MAXIMUM_NUMBER_OF_TERMINAL_ID + 1];
} TransactionUniqueData;


//==================================================================================================
int transaction_getActionCode(Transaction* thisTransaction);
void transaction_setActionCode(Transaction* thisTransaction, int actionCode);
unsigned char transaction_getIsoMessageType(Transaction* thisTransaction);
void transaction_setIsoMessageType(Transaction* thisTransaction, char isoMessageType);
int transaction_reset(Transaction* thisTransaction);
int transaction_setReferenceNumber(Transaction *thisTransaction, char* inputReferenceNumber);
int transaction_setTrack2(Transaction* thisTransaction, char* track2);
int transaction_setAmount(Transaction* thisTransaction, char* amount);
int transaction_kahroba_setApplicationId(Transaction* thisTransaction, char* applicationId);
void transaction_setField55(Transaction* thisTransaction, char* field55);
void transaction_setField56(Transaction* thisTransaction, char* field56);
int transaction_addField55(Transaction* thisTransaction, char* field55);
bool transaction_isKahroba(Transaction* thisTransaction);
void transaction_kahroba_setBin(Transaction* thisTransaction, uint8_t* bin);
uint8_t* transaction_kahroba_getBin(Transaction* thisTransaction);
bool transaction_kahroba_getPinRequirement(Transaction* thisTransaction);
void transaction_kahroba_setPinRequirement(Transaction* thisTransaction, bool pinRequirement);
void transaction_kahroba_setLast4DigitsOfPan(Transaction* thisTransaction, char* last4DigitsOfPan);
char* transaction_kahroba_getLast4DigitsOfPan(Transaction* thisTransaction);
void transaction_kahroba_setApplicationLable(Transaction* thisTransaction, char* applicationLable);
char* transaction_kahroba_getApplicationLable(Transaction* thisTransaction);
void transaction_fuelStationRecord_debug(FuelStationRecord *fuelStationRecord);
void transaction_debug(Transaction *thisTransaction);
unsigned char transaction_isEqualFinancialToVerify(Transaction* transaction1, Transaction* transaction2);
bool transaction_saveInLastTransactionFile(Transaction* thisTransaction);
bool transaction_saveIsacoTransaction(Transaction* transaction);
void transaction_setOkLastTransaction(void);
int transaction_send(Transaction* transaction, int isEstablishedNetwork);
bool transaction_isSuccessful(Transaction* thisTransaction);
Transaction* transaction_getLastIsacoTransaction(Transaction* outputTransaction);
bool transaction_confirmationOfFinancial_send(const Transaction* inputFinancialTransaction, bool bConnect, bool bChangeConnection);
bool transaction_correctionOfFinancial_send(const Transaction* inputFinancialTransaction, bool bConnect, bool bChangeConnection);
bool transaction_shouldItBeReversed(Transaction* thisTransaction);
bool transaction_isFinancialType(Transaction* transaction);
char* transaction_getCardNumber(Transaction* thisTransaction, char* outputCardNumber);
//==================================================================================================
Transaction* transaction_getDateTime(Transaction* thisTransaction);
//===============================================================================================================================================
int transaction_readFromTheEndOfFile(Transaction* outputTransaction, char* inputFileName);
int transaction_writeAtTheEndOfFile(Transaction* inputTransaction,const char* inputFileName);
//===============================================================================================================================================
void transaction_sendConfirmationBeforeReciept(Transaction* transaction);
void transaction_sendConfirmationAfterReciept(Transaction* transaction);
bool Transaction_isFuel(const Transaction* transaction);


#endif
