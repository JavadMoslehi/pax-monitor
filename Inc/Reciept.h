#ifndef _RECIEPT_H_
#define _RECIEPT_H_

#include "../Inc/CommonTypes.h"


//=================================================================================================================================
#define RECIEPT_PAPER_IS_FOR_CUSTOMER						0
#define RECIEPT_PAPER_IS_FOR_MERCHANT						1
#define RECIEPT_PAPER_FOR_AGAIN								2
#define RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED			3
#define RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING			4
#define RECIEPT_PAPER_FOR_BONUS								5
//=================================================================================================================================


bool printform_printForce(bool bUI, bool bFeed);
void printform_PrintHeader(const char* szTerminalID);
void printer_PrintTransactionTitle(char* szText);
void printform_Sukht_LastInquiry(char *_TerminalID, DateTime *_sDate, char *_Pan, char *_RRN, char *_TraceNumber, char *_Amount, char *_NazelNumber);
void reciept_paper_printTitleOfChargeType(Transaction* transaction, int bSec);
void printform_PrintChargeHelp(Transaction*);
void printform_PrintChargeCode(Transaction*);
void printform_PrintChargeSerial(Transaction*);
void printform_PrintFactorNumber(int FactorNumber);
void printform_PrintSolidLine(void);
void printform_PrintField(int nFieldName,char *szData);
void printform_PrintLineResource(int szText,char Align);
void reciept_paper_printDateTime(const Transaction*);
void printform_PrintCurrentDateTime(void);
void reciept_paper_printMerchantId( Transaction* pti);
void reciept_paper_printTerminalId( Transaction* pti);
void printform_PrintSettlementHeader( Transaction* Tran_info);
void printform_PrintSettlementHeader2( Transaction* Tran_info);
void reciept_paper_printCardNumber(Transaction *transaction);
void printform_PrintAmount(int nFieldName, char* amount, int bRev);
void printform_PrintVolum(int nFieldName,char* amount, int bRev);
bool printform_PrintReceiptHeader( Transaction*);
bool printform_PrintReceiptRemnent( Transaction*);
bool reciept_paper_printTransaction( Transaction*, int nPrintNumber);
bool printform_PrintTransactionFailed( Transaction*);
bool printform_PrintPurchase( Transaction*, int nPrintNumber);
bool printform_printIsacoPurchase( Transaction* pTranInfo, int nPrintNumber);
bool printform_PrintPurchaseParmiss( Transaction* pTranInfo, int nPrintNumber);
bool printform_PrintBalance( Transaction*);
bool reciept_paper_printDirectCharge( Transaction*,int nPrintNumber);
bool reciept_paper_printNormalCharge( Transaction*,int nPrintNumber);
bool printform_PrintBillpayment( Transaction*,char);
bool printform_PrintReversal( Transaction*);
bool printform_PrintCreditReversal( Transaction*);
bool printform_PrintPeymentReversal( Transaction*);
bool pv_IsPrintingHeader( Transaction*);
bool pv_IsPrintingRemnent( Transaction*);
void printform_PrintPrintSettlemnet( Transaction* tran_info);
void printform_PrintPrintSettlemnet2( Transaction* tran_info);
void pv_printSerialNumber(void);
void printform_PrintReportDateHeader( Transaction* tran_info);
void printform_PrintReportDateHeader2( Transaction* tran_info, int);
void printform_PrintIssuerName(const char* szBin);
void reciept_paper_printVoucherId(Transaction* thisTransaction);
void reciept_paper_printVoucherIdAndDateTime(Transaction* thisTransaction);
void printform_PrintSerialandVersion(void);
void reciept_paper_printTitleAndResponseCode(Transaction* transaction, int nPrintNumber);
void reciept_paper_printTransactionAgain( Transaction* pTranInfo);
void printform_Print72Hours( Transaction* pTranInfo);

void printform_QrRecords(QrRecords inputQrRecords, char *_InvoiceNumber);
void printform_printFuelStationRecord(FuelStationRecord *inputFuelStationRecord);

void reciept_paper_printFactorNumberAndServiceCode(const  Transaction* pti);
bool printform_printCurrentTurnOfBakery( Transaction* pTranInfo, int nPrintNumber);
void printform_printBrandFooter();

void printform_PrintTransCol(Transaction* pTranInfo);
void printform_PrintMerchantsReport(bool bUpdated, char* i_Merchant, char* i_TermId);
void printform_PrintTransColReference( Transaction* pTranInfo);
void reciept_paper_printAmountAndOperator( Transaction* pTranInfo);

bool reciept_paper_printAccountBalance(Transaction* pTranInfo);

void printform_PrintResponseCode( Transaction* lpTran);
bool printform_PrintBonus( Transaction* pTranInfo);
void printform_PrintShift( Shift* shift,  Shift*);
void printform_PrePrint( Transaction* lpTran);
void printform_PrePrint_Failed( Transaction* pTranInfo, int nShift);
void printform_PrePrint_Failed_parmiss( Transaction* pTranInfo);
void printform_PrePrint_Failed_Charge( Transaction* pTranInfo);
void printform_ChangeMerchant( Transaction* pTranInfo ,char* i_Merchant , char* i_TermId) ;
void printform_DateTimeTerminal( Transaction*) ;
int printform_QRGenerate( Transaction* pTranInfo) ;
void printform_QR_LastInquiry(char *_TerminalID, DateTime*_sDate, char *_Pan, char *_RRN, char *_TraceNumber, char *_Amountt, char *_InvoiceNumber) ;
void Print_RepScrollTransDetails( Transaction *tran_info) ;
void printform_PrePrint_Failed_QR( Transaction* pTranInfo);


bool printform_printFuel(Transaction* pTranInfo, int nPrintNumber);



bool printform_printCurrentTurnOfBakery(Transaction* pTranInfo, int nPrintNumber);
bool printform_printCurrentTurnOfBusinessTurning(Transaction* pTranInfo, int nPrintNumber);
//=================================================================================================================================
void reciept_demo_showTransaction(Transaction* transaction);
//=================================================================================================================================
bool printform_PrintPurchase_successful(Transaction* pTranInfo, int nPrintNumber);
void reciept_paper_printTerminalIdAndDateTime(Transaction* transaction);

void reciept_paper_printPinRequirement(Transaction* thisTransaction);


#endif


