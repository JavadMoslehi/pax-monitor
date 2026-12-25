#ifndef SERVICE_TRANSACTION_FLOW_H
#define SERVICE_TRANSACTION_FLOW_H
#include "service/payment_switch.h"

typedef enum {
    FLOW_PAYMENT, FLOW_BALANCE, FLOW_INQUIRY, FLOW_CONFIG,
    FLOW_CONFIRM, FLOW_REVERSE
} transaction_role_t;

typedef enum {
    FLOW_NO_DATA, FLOW_PURCHASE, FLOW_BILL, FLOW_VOUCHER, FLOW_TOPUP, FLOW_VENON
} transaction_payload_t;

typedef struct {
    char kind;
    transaction_role_t role;
    transaction_payload_t payload;
    char confirmation;
    char reversal;
    bool require_rrn;
    bool reverse_now;
} transaction_profile_t;

/* A kind without a profile cannot be sent. Profiles are immutable. */
const transaction_profile_t *transaction_profile(char kind);
char transaction_followup_kind(const transaction_t *source, bool confirmation);
bool transaction_can_confirm(const transaction_t *source);
bool transaction_flow_encode(payment_exchange_t *exchange, transaction_t *tx,
                             hps_byte_buffer_t *message);
bool transaction_flow_decode(payment_exchange_t *exchange, transaction_t *tx,
                             const uint8_t *payload, int size);
#endif
