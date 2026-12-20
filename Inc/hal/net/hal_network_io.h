#ifndef HAL_NETWORK_IO_H
#define HAL_NETWORK_IO_H

#include "hps/base/hps_common.h"

typedef struct hal_network_io_s {
    int (*dhcp_start)(void);
    void (*dhcp_stop)(void);
    int (*ethernet_set)(char *ip, char *mask, char *gateway, char *dns);
    int (*ethernet_get)(char *ip, char *mask, char *gateway, char *dns, long *state);
    int (*set_route)(int route);
    int (*tcp_validate_endpoint)(const char *ip, unsigned short port);
    int (*tcp_open)(void);
    int (*tcp_bind_ethernet)(int socket);
    int (*tcp_connect)(int socket, const char *ip, unsigned short port);
    int (*is_already_connected)(int status);
    int (*socket_send)(int socket, const void *buf, int size, int flags);
    int (*socket_receive)(int socket, void *buf, int size, int flags);
    int (*socket_close)(int socket);
    int (*get_route)(void);
    int (*get_interface)(int route, char *ip, char *mask, char *gateway, char *dns);
    int (*cellular_init)(const unsigned char *pin);
    int (*cellular_select)(unsigned char slot);
    void (*cellular_logout)(void);
    int (*cellular_check)(void);
    int (*cellular_login)(unsigned char *apn, unsigned char *user, unsigned char *password, long auth, int timeout, int alive_interval);
    /* 0..5 ascending bars on success, 0xff if unavailable. Check rc too. */
    int (*cellular_signal)(unsigned char *level);
    void (*cellular_power)(unsigned char enabled);
    unsigned char (*modem_hangup)(void);
    unsigned char (*modem_check)(void);
    unsigned char (*modem_reset)(void);
    unsigned char (*modem_send)(unsigned char *data, unsigned short size);
    unsigned char (*modem_receive)(unsigned char *data, unsigned short *size);
    unsigned char (*modem_dial)(const char *number, unsigned char baud_rate);
    uint32_t (*time_ms)(void);
    int (*wifi_connect_saved)(void);
    int (*wifi_poll_saved_link)(void);
    int cellular_route;
    int wifi_route;
    int (*async_open)(const char *ip, unsigned short port, int ethernet);
    int (*async_transfer)(int socket, unsigned char *data, int length, int sending);
} hal_network_io_t;

extern const hal_network_io_t hal_network_io;
#endif
