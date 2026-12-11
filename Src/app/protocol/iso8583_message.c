#include "app/protocol/iso8583_message.h"
#include "app/protocol/monitor_ecd_bridge.h"

int iso8583_message_pack_message(hps_byte_buffer_t *message, Transaction *transaction)
{
    return monitor_ecd_pack_message(message, transaction);
}

int iso8583_message_unpack_message(const unsigned char *data, int length, Transaction *transaction)
{
    return monitor_ecd_unpack_message(data, length, transaction);
}

bool is_this_recieving_transaction_for_this_sending_transaction(void)
{
    return monitor_ecd_is_matching_response();
}
