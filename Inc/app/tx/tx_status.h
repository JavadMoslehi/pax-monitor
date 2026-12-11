#ifndef APP_TX_TX_STATUS_H
#define APP_TX_TX_STATUS_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum tx_status_e {
    TX_STATUS_NEW = 0,
    TX_STATUS_SENT,
    TX_STATUS_APPROVED,
    TX_STATUS_DECLINED,
    TX_STATUS_REVERSED,
    TX_STATUS_COMM_ERROR
} tx_status_t;

#define TX_STATUS_ITEMS(item_) \
    item_(TX_STATUS_NEW, "TX_STATUS_NEW") \
    item_(TX_STATUS_SENT, "TX_STATUS_SENT") \
    item_(TX_STATUS_APPROVED, "TX_STATUS_APPROVED") \
    item_(TX_STATUS_DECLINED, "TX_STATUS_DECLINED") \
    item_(TX_STATUS_REVERSED, "TX_STATUS_REVERSED") \
    item_(TX_STATUS_COMM_ERROR, "TX_STATUS_COMM_ERROR")

HPS_ENUM_DECLARE(tx_status_t, tx_status, TX_STATUS_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* APP_TX_TX_STATUS_H */
