#ifndef APP_CUSTOMER_FLOW_H
#define APP_CUSTOMER_FLOW_H
#include "app/tx/transaction_type.h"

/* Customer service entry points shared by purchase flows. */
typedef enum {
    CUSTOMER_TRANSACTION_HANDLED,
    CUSTOMER_TRANSACTION_RESULT_FAILED,
    CUSTOMER_TRANSACTION_PIN_CANCELLED
} customer_transaction_result_t;

bool cust_check_trans_limit(transaction_t *tx);
bool cust_get_pin(bool second, char *amount);
customer_transaction_result_t customer_execute_transaction(
    transaction_t *transaction, int connected, bool retry_kahroba_pin);

#endif
