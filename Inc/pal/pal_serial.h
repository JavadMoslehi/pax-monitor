#ifndef PAL_SERIAL_H
#define PAL_SERIAL_H

/*
 * pal_serial.h -- Portable PAL contract for UART / USB / Pinpad Serial Ports.
 */

#include "hps/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

uint8_t pal_serial_open(uint8_t channel, const uint8_t *para);
uint8_t pal_serial_close(uint8_t channel);
uint8_t pal_serial_reset(uint8_t channel);
uint8_t pal_serial_send_byte(uint8_t channel, uint8_t byte_val);
uint8_t pal_serial_send(uint8_t channel, const uint8_t *buf, uint16_t len);
uint8_t pal_serial_recv_byte(uint8_t channel, uint8_t *out_byte, uint16_t timeout_ms);
int32_t pal_serial_recv(uint8_t channel, uint8_t *buf, uint16_t max_len, uint16_t timeout_ms);
uint8_t pal_serial_tx_pending(uint8_t channel);

#ifdef __cplusplus
}
#endif

#endif /* PAL_SERIAL_H */
