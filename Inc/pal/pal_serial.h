#ifndef PAL_SERIAL_H
#define PAL_SERIAL_H

/*
 * pal_serial.h -- Portable PAL contract for UART / USB / Pinpad Serial Ports.
 */

#include "hps/base/hps_common.h"

#include <posapi.h>

#define PORT_COM1               0
#define PORT_COM2               1
#define PORT_RS_485             RS485
#define PORT_PINPAD             PINPAD
#define PORT_IC                 IC_COMMPORT
#define PORT_USB_DEV            COM_USB

#define PORT_BAUDRATE_000600    600
#define PORT_BAUDRATE_001200    1200
#define PORT_BAUDRATE_002400    2400
#define PORT_BAUDRATE_004800    4800
#define PORT_BAUDRATE_009600    9600
#define PORT_BAUDRATE_014400    14400
#define PORT_BAUDRATE_019200    19200
#define PORT_BAUDRATE_028800    28800
#define PORT_BAUDRATE_038400    38400
#define PORT_BAUDRATE_057600    57600
#define PORT_BAUDRATE_115200    115200
#define PORT_BAUDRATE_230400    230400

#define PORT_DATA_BIT_5         5
#define PORT_DATA_BIT_6         6
#define PORT_DATA_BIT_7         7
#define PORT_DATA_BIT_8         8
#define PORT_DATA_PARITY_METHOD_7 7
#define PORT_DATA_PARITY_METHOD_8 8
#define PORT_PARITY_METHOD_NO   'n'
#define PORT_STOP_BIT_1         1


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
