#ifndef APP_TRANSACTION_TYPE_H
#define APP_TRANSACTION_TYPE_H

#include "hps/time/hps_datetime_type.h"
#include "app/tx/transaction_kahroba.h"
#include "app/tx/transaction_reference.h"
#include "app/tx/transaction_card_data.h"
#include "app/tx/transaction_result.h"
#include "app/tx/transaction_receipt_data.h"
#include "app/tx/transaction_service.h"

typedef struct {
    char c_iso_msg_type;
    int process_code;
    hps_cstr_field(terminal_id, MAXIMUM_NUMBER_OF_TERMINAL_ID);
    hps_cstr_field(merchant_id, MAXIMUM_NUMBER_OF_MERCHANT_ID);
    hps_cstr_field(amount, MAXIMUM_NUMBER_OF_AMOUNT);
    transaction_reference_t reference;
    struct {
        hps_datetime_t gregorian;
        hps_datetime_t solar;
    } date_time;
    transaction_kahroba_t kahroba;
    transaction_card_data_t card;
    transaction_result_t result;
    transaction_service_t service;
    transaction_receipt_data_t receipt;
} transaction_t;

#endif /* APP_TRANSACTION_TYPE_H */
