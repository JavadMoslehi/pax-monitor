#ifndef SERVICE_PAYMENT_EXCHANGE_H
#define SERVICE_PAYMENT_EXCHANGE_H
#include "app/tx/transaction_types.h"
int net_send(transaction_t *transaction);
int net_send_in_background(transaction_t *transaction);
#endif
