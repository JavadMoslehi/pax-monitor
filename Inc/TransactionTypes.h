#ifndef _TRANSACTION_TYPES_H
#define _TRANSACTION_TYPES_H

#include "PrimitiveTypes.h"
#include "DateTime.h"

#define MAXIMUM_NUMBER_OF_MERCHANT_ID           15
#define MAXIMUM_NUMBER_OF_TERMINAL_ID           8
#define MAXIMUM_NUMBER_OF_REFERENCE_NUMBER      12
#define MAXIMUM_NUMBER_OF_AMOUNT                12
#define MAXIMUM_NUMBER_OF_BIIL_ID               18
#define MAXIMUM_NUMBER_OF_PAY_ID                18
#define MAXIMUM_NUMBER_OF_MOBILE_NUMBER         11
#define MAXIMUM_NUMBER_OF_NORMAL_CHARGE_CODE    16
#define MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE    19
#define MAXIMUM_NUMBER_OF_SALE_ID               19

#define _DEF_IP         "217.218.94.203"
#define _DEF_PO         17777
#define _DEF_APN        "KICCC"
#define _DEF_TERMINALID "03005709"
#define _DEF_VOUCHERID  "03005706"
#define _DEF_MERCH_ID   "222490000460"

typedef struct {
    char terminalId[8 + 1];
    char amount[12 + 1];
    char traceNumber[6 + 1];
    char referenceNumber[12 + 1];
    char pan[16 + 1];
    char dateTime[14 + 1];
    char paymentType[1 + 1];
} QrRecords;

typedef struct {
    char terminalId[8 + 1];
    char amount[12 + 1];
    char traceNumber[6 + 1];
    char referenceNumber[12 + 1];
    char pan[16 + 1];
    char dateTime[14 + 1];
    char paymentType[1 + 1];
} FuelStationRecord;

typedef enum {
    OPERATOR_INVALID,
    OPERATOR_MTN,
    OPERATOR_MCI,
    OPERATOR_RTL,
    OPERATOR_UNKHOWN
} Operator;

typedef enum {
    TOPUP_TYPE_NORMAL,
    TOPUP_TYPE_WONDERFUL,
    TOPUP_TYPE_SENSATIONAL
} TopupType;

typedef enum {
    SERVICE_TYPE_CHARGE,
    SERVICE_TYPE_BILL_PAYMENT
} ServiceType;

typedef struct {
    char          mobileNumber1[11 + 1];
    char          mobileNumber2[11 + 1];
    unsigned char generationReceiptKind;
} Qr;

typedef struct {
    char          cIsoMsgType;
    int           messageTypeId;
    int           processCode;

    char          merchantId[MAXIMUM_NUMBER_OF_MERCHANT_ID + 1];
    char          terminalId[MAXIMUM_NUMBER_OF_TERMINAL_ID + 1];

    char          amount[MAXIMUM_NUMBER_OF_AMOUNT + 1];
    char          balance[MAXIMUM_NUMBER_OF_AMOUNT + 1];

    unsigned long creditBalance;
    unsigned long creditCeilSale;

    int           traceNumber;
    char          referenceNumber[MAXIMUM_NUMBER_OF_REFERENCE_NUMBER + 1];

    DateTime      gregorianDateTime;
    DateTime      solarDateTime;

    struct {
        uint8_t bin[6 + 1];
        uint8_t last4DigitsOfPan[4 + 1];
        uint8_t randomNumber[8 + 1];
        uint8_t applicationLable[16 + 1];
        uint8_t applicationId[30 + 1];
        uint8_t applicationCryptogram[30 + 1];
        bool    pinRequirement;
    } kahroba;

    char          track2[40];
    char          encryptedPin1[16 + 1];

    int           actionCode;
    int           communicationError;

    Operator      OperatorType;
    ServiceType   ServiceType;
    int           nPrintType;
    bool          bSecondaryPrint;
    char          szPeymentCount[3];

    char          chargeCode[MAXIMUM_NUMBER_OF_NORMAL_CHARGE_CODE + 1];
    char          serialCode[MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE + 1];
    char          saleId[MAXIMUM_NUMBER_OF_SALE_ID + 1];
    char          billId[MAXIMUM_NUMBER_OF_BIIL_ID + 1];
    char          payId[MAXIMUM_NUMBER_OF_PAY_ID + 1];

    char          szAutIdRes[6 + 1];
    bool          bIsReversal;

    char          FactorNo[7 + 1];
    char          CustomerId[8 + 1];
    char          UserId[8 + 1];
    char          reserved[14 + 1];
    short         nShift;

    char          field46[128];
    char          field07[20];
    char          field48[1024];
    char          field55[1024];
    char          field56[255 + 1];
    char          field63[1024];

    struct {
        char factorNumber[8 + 1];
        char serviceCode[8 + 1];
    } isaco;

    bool          testStatus;
    int           piccStatus;
    char          posId[12 + 1];
} Transaction;

typedef struct {
    char QR_MobileNumber1[MAXIMUM_NUMBER_OF_MOBILE_NUMBER + 1];
    char QR_MobileNumber2[MAXIMUM_NUMBER_OF_MOBILE_NUMBER + 1];
    char QR_InvoiceNumber[16 + 1];
    char _F48[1024];
    char _F61[256];
} Transaction_QR_Info;

typedef struct {
    char nozzleNumber[16 + 1];
    char field48[1024];
} FuelStation;

typedef struct {
    int status;
    int currentTurn;
    int printingTurnStatus;
} TurningRatings;

typedef struct TRANSACTION_OIL_INFO {
    int  oilType;
    char nOil[12 + 1];
    char szOilRrn[12 + 1];
    char _F48[1024];
} TRANSACTION_OIL_INFO;

typedef struct TRANSACTION_GAS_INFO {
    int  oilType;
    char nOil[12 + 1];
    char szOilRrn[12 + 1];
    int  nGasSaleType;
    int  nGas_Movaze_Id;
    int  nGasSlandrId;
    int  nGasSlandrKG;
    char nGasSlandrAmount[13];
} TRANSACTION_GAS_INFO;

struct TRANSACTION_QR_LAST_FILE {
    char InvoiceNumber[16 + 1];
};

struct TransactionDetail {
    int           ProcessCode;
    int           Count;
    unsigned long nAmount;
};

extern Transaction_QR_Info  *Tran_QR_Info;
extern FuelStation          *fuelStation;
extern TRANSACTION_OIL_INFO *Tran_Oil_Info;
extern TRANSACTION_GAS_INFO *Tran_Gas_Info;
extern int                   isRecievedDataFromNetworkForIsoIsacoVerify;

#endif /* _TRANSACTION_TYPES_H */
