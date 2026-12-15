#include "app/protocol/iso8583_message.h"
#include "app/protocol/monitor_ecd_bridge.h"

int iso8583_message_pack_message(hps_byte_buffer_t *message, transaction_t *transaction){
    return monitor_ecd_pack_message(message, transaction);
}
int iso8583_message_unpack_message(const unsigned char *data, int length, transaction_t *transaction){
    return monitor_ecd_unpack_message(data, length, transaction);
}
bool iso8583_response_matches_request(void){
    return monitor_ecd_is_matching_response();
}
