#ifndef HAL_NETWORK_IO_H
#define HAL_NETWORK_IO_H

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
} hal_network_io_t;

extern const hal_network_io_t hal_network_io;
#endif
