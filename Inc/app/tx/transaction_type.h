#ifndef APP_TRANSACTION_TYPE_H
#define APP_TRANSACTION_TYPE_H

#include "hps/time/hps_datetime_type.h"
#include "hps/base/hps_common.h"
#include "app/tx/transaction_kahroba.h"
#include "app/tx/simcard_operator.h"
#include "app/tx/service_type.h"
#include "app/tx/transaction_types_limits.h"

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

    hps_datetime_t      gregorianDateTime;
    hps_datetime_t      solarDateTime;

    transaction_kahroba_t kahroba;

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

#endif /* APP_TRANSACTION_TYPE_H */
