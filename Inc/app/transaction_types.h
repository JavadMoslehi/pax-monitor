#ifndef _TRANSACTION_TYPES_H
#define _TRANSACTION_TYPES_H

#include "app/primitive_types.h"
#include "app/date_time.h"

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
#define TYPE_OIL 1
#define TYPE_GAS 2
#define _DEF_MERCH_ID   "222490000460"

typedef enum {
    OPERATOR_INVALID,
    OPERATOR_MTN,
    OPERATOR_MCI,
    OPERATOR_RTL,
    OPERATOR_UNKHOWN
} simcard_operator;

typedef enum {
    TOPUP_TYPE_NORMAL,
    TOPUP_TYPE_WONDERFUL,
    TOPUP_TYPE_SENSATIONAL
} topup_type;

typedef enum {
    SERVICE_TYPE_CHARGE,
    SERVICE_TYPE_BILL_PAYMENT
} service_type;

typedef struct {
    char          mobile_number1[11 + 1];
    char          mobile_number2[11 + 1];
    unsigned char generation_receipt_kind;
} Qr;

typedef struct {
    char          c_iso_msg_type;
    int           message_type_id;
    int           process_code;

    char          merchantId[MAXIMUM_NUMBER_OF_MERCHANT_ID + 1];
    char          terminalId[MAXIMUM_NUMBER_OF_TERMINAL_ID + 1];

    char          amount[MAXIMUM_NUMBER_OF_AMOUNT + 1];
    char          balance[MAXIMUM_NUMBER_OF_AMOUNT + 1];

    unsigned long credit_balance;
    unsigned long credit_ceil_sale;

    int           trace_number;
    char          reference_number[MAXIMUM_NUMBER_OF_REFERENCE_NUMBER + 1];

    DateTime      gregorianDateTime;
    DateTime      solarDateTime;

    struct {
        uint8_t bin[6 + 1];
        uint8_t last4_digits_of_pan[4 + 1];
        uint8_t random_number[8 + 1];
        uint8_t application_lable[16 + 1];
        uint8_t application_id[30 + 1];
        uint8_t application_cryptogram[30 + 1];
        bool    pin_requirement;
    } kahroba;

    char          track2[40];
    char          encrypted_pin1[16 + 1];

    int           actionCode;
    int           communication_error;

    simcard_operator      OperatorType;
    service_type   service_type;
    int           n_print_type;
    bool          b_secondary_print;
    char          sz_peyment_count[3];

    char          charge_code[MAXIMUM_NUMBER_OF_NORMAL_CHARGE_CODE + 1];
    char          serial_code[MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE + 1];
    char          saleId[MAXIMUM_NUMBER_OF_SALE_ID + 1];
    char          billId[MAXIMUM_NUMBER_OF_BIIL_ID + 1];
    char          payId[MAXIMUM_NUMBER_OF_PAY_ID + 1];

    char          sz_aut_id_res[6 + 1];
    bool          b_is_reversal;

    char          factor_no[7 + 1];
    char          customer_id[8 + 1];
    char          user_id[8 + 1];
    char          reserved[14 + 1];
    short         n_shift;

    char          field46[128];
    char          field07[20];
    char          field48[1024];
    char          field55[1024];
    char          field56[255 + 1];
    char          field63[1024];

    bool          test_status;
    int           piccStatus;
    char          pos_id[12 + 1];
} Transaction;


#define WATER_BILLS_ID   '1'
#define ELECT_BILLS_ID   '2'
#define GAS_BILLS_ID     '3'
#define PHONE_BILLS_ID   '4'
#define MOBILE_BILLS_ID  '5'
#define SHAHR_BILLS_ID   '6'

#endif /* _TRANSACTION_TYPES_H */
