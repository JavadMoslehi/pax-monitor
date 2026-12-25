#ifndef APP_TRANSACTION_SERVICE_H
#define APP_TRANSACTION_SERVICE_H

#include "app/tx/venon.h"
#include "app/tx/transaction_purchase.h"
#include "app/tx/transaction_balance.h"
#include "app/tx/transaction_recharge.h"
#include "app/tx/transaction_bill.h"

typedef struct {
    transaction_purchase_t purchase;
    transaction_balance_t balance;
    transaction_recharge_t recharge;
    transaction_bill_t bill;
    venon_t venon;
    venon_registration_t venon_registration;
} transaction_service_t;

#endif /* APP_TRANSACTION_SERVICE_H */
