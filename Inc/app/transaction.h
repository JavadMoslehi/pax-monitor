#ifndef _TRANSACTION_H
#define _TRANSACTION_H
//==================================================================================================
#include "pal/pax/sdk/net.h"
#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/pax/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/pax/sdk/FileManagement.h"
#include "hps/hps_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/pax/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/pax/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "app/transaction_types.h"
#include "tx/transaction_record.h"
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
void transaction_debug(Transaction *thisTransaction);
unsigned char transaction_isEqualFinancialToVerify(Transaction* transaction1, Transaction* transaction2);
bool transaction_saveInLastTransactionFile(Transaction* thisTransaction);
void transaction_setOkLastTransaction(void);
int transaction_send(Transaction* transaction, int isEstablishedNetwork);
bool transaction_isSuccessful(Transaction* thisTransaction);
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


void transaction_to_record(const Transaction *legacy, transaction_record_t *out_rec);
void transaction_from_record(const transaction_record_t *rec, Transaction *out_legacy);


/* Financial amount & bill validation helpers */
void common_ConvertAmount2String(unsigned long amount, char* szText);
void common_ConvertString2Amount(char* szText, unsigned long* pAmount);
void common_ThousandsGroup(char* szInput, char* szOutput);
void common_AddAmounts(const char* amt1, const char* amt2, char* output);
void common_AddAmounts_Report(const char* amt1, const char* amt2, char* output);
bool common_CheckBillID(char* Bbuffer);
bool common_CheckBillAmount(char* bufferID, char* bufferAmount);
bool common_CheckBillID_new(char* Bbuffer);
bool common_CheckBillAmount_new(char* bufferID, char* bufferAmount);
bool common_CheckNationalCode(const char* p);
int common_GetResValue(int nProcessCode);
int common_GenerateRandomNumber(int floor, int ceil, DateTime transactionDateTime);


extern int  _CharityIndex;
extern int  _CharityParentIndex;
extern int  _discountIndex;
extern int  _nOriginalAmount;
extern int  _nMerchantAmt;
extern char fixedAmount[12 + 1];
extern bool fixedOtherAmount;
extern int  prePrintFlag;

bool transaction_saveToDefaultFile(Transaction *thisTransaction, const char *filename);

#endif
