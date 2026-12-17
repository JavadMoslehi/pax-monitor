#include "app/protocol/iso8583_message.h"
#include "service/payment_switch.h"

/* Pack-only path used for confirmation preparation. */
int iso8583_message_pack_message(hps_byte_buffer_t *message, transaction_t *transaction)
{
    payment_exchange_t exchange = {0};
    return payment_switch.pack(&exchange, message, transaction);
}
