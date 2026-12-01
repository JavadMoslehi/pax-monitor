#ifndef _PROJECT_TYPES_H
#define _PROJECT_TYPES_H

#include "PrimitiveTypes.h"

#define MAXIMUM_OF_DISCOUNT_NAME_LENGTH      24

#define ALGORITHM_TYPE_IS_NOT_EXIST          0
#define ALGORITHM_TYPE_IS_EXIST              1
#define ALGORITHM_TYPE_FOR_SOBHAN            7
#define ALGORITHM_TYPE_FOR_MAHAN             6
#define ALGORITHM_TYPE_FOR_PAYMENT_SERVICE   10

typedef struct {
    unsigned short uOverallDiscount;
    unsigned short uMerDiscount;
    unsigned short uMerDisPart[9];
    unsigned char  uReserved[9];
    unsigned char  ubWSaleID;
    unsigned char  uName[24 + 1];
    unsigned char  organizationCode[8];
    unsigned char  uServiceCode[8];
    unsigned char  uSeqCode[8];
    unsigned char  uYearCode[8];
    unsigned char  uPeriodCode[8];
    unsigned char  uBankCode[8];
} Sharing;

typedef struct {
    unsigned char uName[32];
    unsigned char cCharity;
    char          reserved[3];
    struct {
        unsigned char uName[31 + 1];
        char          szMerchantID[15 + 1];
        char          szTerminalID[8 + 1];
        char          szDefAmount[12 + 1];
        char          reserved[2];
    } c[10];
} ProjectOfCharity;

typedef struct {
    unsigned short count;
    char           amount[5][12 + 1];
} ProjectOfFixedAmounts;

typedef struct {
    int          status;
    unsigned int count;
    int          value;
} ProjectOfSobhanSaleId;

typedef struct {
    int  status;
    char saleId[50 + 1];
} ProjectOfMahanSaleId;

typedef struct {
    int status;
    int type;
} ProjectOfSpecialServicesIsaco;

typedef struct {
    int  status;
    int  type;
    char data[100 + 1];
} ProjectOfPurchaseWithId;

typedef struct {
    int  status;
    int  type;
    int  numberOfBins;
    char data[8 + 1][50];
} ProjectOfNoorInstitute;

typedef struct {
    int status;
    int type;
    int turnStatus;
    int currentTurn;
    int printingTurnStatus;
} ProjectOfBakery;

typedef struct {
    int           status;
    int           type;
    unsigned char nozzleNumber[16 + 1];
} ProjectOfFuel;

typedef struct {
    int  status;
    char lengthOfId;
} ProjectOfPurchaseWtihConstantLengthId;

typedef struct {
    unsigned char status;
} ProjectOfTermeCard;

typedef struct {
    int  status;
    int  type;
    char data[100 + 1];
} ProjectOfPaymentService;

typedef enum {
    CHARITY_TYPE_NONE   = 0,
    CHARITY_TYPE_EMDAD  = 1,
    CHARITY_TYPE_UNICEF = 2
} CharityType;

extern ProjectOfCharity                    projectOfCharity[5];
extern ProjectOfFixedAmounts               projectOfFixedAmounts;
extern ProjectOfSobhanSaleId               projectOfSobhanSaleId;
extern ProjectOfMahanSaleId                projectOfMahanSaleId;
extern ProjectOfSpecialServicesIsaco       projectOfSpecialServicesIsaco;
extern ProjectOfPurchaseWithId             projectOfPurchaseWithId;
extern ProjectOfNoorInstitute              projectOfNoorInstitute;
extern ProjectOfBakery                     projectOfBakery;
extern ProjectOfFuel                       projectOfFuel;
extern ProjectOfPurchaseWtihConstantLengthId projectOfPurchaseWtihConstantLengthId;
extern ProjectOfTermeCard                  projectOfTermeCard;
extern ProjectOfPaymentService             projectOfPaymentService;
extern CharityType                         charityType;

#endif /* _PROJECT_TYPES_H */
