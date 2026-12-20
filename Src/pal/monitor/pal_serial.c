#include "pal/monitor/pal_serial.h"
#include <posapi.h>

uint8_t pal_serial_open(uint8_t channel, const uint8_t *para) {
    return (uint8_t)PortOpen((uchar)channel, (uchar *)para);
}

uint8_t pal_serial_close(uint8_t channel) {
    return (uint8_t)PortClose((uchar)channel);
}

uint8_t pal_serial_reset(uint8_t channel) {
    return (uint8_t)PortReset((uchar)channel);
}

uint8_t pal_serial_send_byte(uint8_t channel, uint8_t byte_val) {
    return (uint8_t)PortSend((uchar)channel, (uchar)byte_val);
}

uint8_t pal_serial_send(uint8_t channel, const uint8_t *buf, uint16_t len) {
    return (uint8_t)PortSends((uchar)channel, (uchar *)buf, (ushort)len);
}

uint8_t pal_serial_recv_byte(uint8_t channel, uint8_t *out_byte, uint16_t timeout_ms) {
    return (uint8_t)PortRecv((uchar)channel, (uchar *)out_byte, (ushort)timeout_ms);
}

int32_t pal_serial_recv(uint8_t channel, uint8_t *buf, uint16_t max_len, uint16_t timeout_ms) {
    return (int32_t)PortRecvs((uchar)channel, (uchar *)buf, (ushort)max_len, (ushort)timeout_ms);
}

uint8_t pal_serial_tx_pending(uint8_t channel) {
    return (uint8_t)PortTxPoolCheck((uchar)channel);
}

uint8_t pal_serial_usb_channel(void) {
    return COM_USB;
}

void pal_debug_open(void)
{
#ifndef RELEASE
    (void)pal_serial_open(pal_serial_usb_channel(), (const uint8_t *)"9600,8,n,1");
#endif
}

void pal_debug_write(const uint8_t *data, uint16_t length)
{
#ifndef RELEASE
    (void)pal_serial_send(pal_serial_usb_channel(), data, length);
#else
    (void)data;
    (void)length;
#endif
}
