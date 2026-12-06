
/*
 * Reciept.h -- Layered Receipt & Printing Architecture
 * 
 * Layer 1: Physical Paper Receipt (رسید کاغذی) - Thermal printer formatting, headers, footers, cutting.
 * Layer 2: Screen Display Preview Receipt (رسید نمایشی) - UI display buffers, scrollable views.
 * Layer 3: Common Formatting & Data Renderers (توابع مشترک رندرینگ اطلاعات تراکنش و شیفت).
 */

#ifndef _RECIEPT_H_
#define _RECIEPT_H_

#include "app/transaction_types.h"
#include "config/shift.h"

#define RECIEPT_PAPER_IS_FOR_CUSTOMER                   0
#define RECIEPT_PAPER_IS_FOR_MERCHANT                   1
#define RECIEPT_PAPER_FOR_AGAIN                         2
#define RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED      3
#define RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING       4
#define RECIEPT_PAPER_FOR_BONUS                         5

/* ==========================================================================
 * LAYER 1: Physical Paper Receipt APIs (رسید کاغذی)
 * ========================================================================== */
bool printform_printForce(bool bUI, bool bFeed);
void printform_PrintHeader(const char* szTerminalID);
void printer_PrintTransactionTitle(char* szText);
void reciept_paper_printTitleOfChargeType(Transaction* transaction, int bSec);
void printform_PrintChargeHelp(Transaction*);
void printform_PrintChargeCode(Transaction*);
void printform_PrintChargeSerial(Transaction*);
void printform_PrintFactorNumber(int FactorNumber);
void printform_PrintSolidLine(void);
void printform_PrintField(const char* szFieldNameUtf8, char *szData);
void printform_PrintLineResource(const char* szTextUtf8, char Align);
void reciept_paper_printDateTime(const Transaction*);
void printform_PrintCurrentDateTime(void);
void reciept_paper_printMerchantId(Transaction* pti);
void reciept_paper_printTerminalId(Transaction* pti);
void printform_PrintSettlementHeader(Transaction* Tran_info);
void printform_PrintSettlementHeader2(Transaction* Tran_info);
void reciept_paper_printCardNumber(Transaction *transaction);
void printform_PrintAmount(const char* szFieldNameUtf8, char* amount, int bRev);
void printform_PrintVolum(const char* szFieldNameUtf8, char* amount, int bRev);
bool printform_PrintReceiptHeader(Transaction*);
bool printform_PrintReceiptRemnent(Transaction*);
bool reciept_paper_printTransaction(Transaction*, int nPrintNum);

/* ==========================================================================
 * LAYER 2: Screen Display Preview Receipt APIs (رسید نمایشی روی ال سی دی)
 * ========================================================================== */
bool reciept_display_previewTransaction(Transaction* transaction, int nPrintNum);
bool reciept_display_previewReport(void);

/* ==========================================================================
 * LAYER 3: Common Data Renderers & Formatters
 * ========================================================================== */
void reciept_common_formatAmount(const char* srcAmount, char* outFormatted);

#endif /* _RECIEPT_H_ */
