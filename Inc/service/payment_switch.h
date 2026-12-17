#ifndef SERVICE_PAYMENT_SWITCH_H
#define SERVICE_PAYMENT_SWITCH_H

#include "app/tx/transaction_types.h"
#include "hps/memory/hps_byte_buffer.h"

/* Owned by one exchange. Never serialized into a transaction record. */
typedef struct payment_exchange_s {
    int tx_stan;
    int rx_stan;
    char tx_tid[9];
    char rx_tid[9];
    bool tx_is_info;
    bool request_ready;
    bool response_ready;
} payment_exchange_t;

typedef struct payment_switch_s {
    int info_code;
    int keys_code;
    const char *initial_mac_hex;
    int (*pack)(payment_exchange_t *, hps_byte_buffer_t *, transaction_t *);
    int (*unpack)(payment_exchange_t *, const unsigned char *, int, transaction_t *);
    bool (*matches)(const payment_exchange_t *);
    void (*trace)(const char *, bool, bool, const uint8_t *, size_t);
    bool (*merchant_utf8)(const char *, char *, size_t);
} payment_switch_t;

/* Exactly one provider is linked by the target. */
extern const payment_switch_t payment_switch;
#endif
