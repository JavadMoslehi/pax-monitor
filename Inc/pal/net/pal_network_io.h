#ifndef PAL_NET_PAL_NETWORK_IO_H
#define PAL_NET_PAL_NETWORK_IO_H


#ifdef __cplusplus
extern "C" {
#endif

int pal_net_dhcp_start(void);
void pal_net_dhcp_stop(void);
int pal_net_ethernet_get(char *ip, char *mask, char *gateway, char *dns, long *state);
int pal_net_ethernet_set(char *ip, char *mask, char *gateway, char *dns);
enum {
    PAL_NET_ROUTE_CELLULAR = 11,
    PAL_NET_ROUTE_WIFI = 12
};

int pal_net_set_route(int route);
int pal_net_get_route(void);
int pal_net_get_interface(int route, char *ip, char *mask, char *gateway, char *dns);
int pal_net_ping(char *ip, long timeout, int size);
int pal_net_async_open(const char *ip, unsigned short port, int ethernet);
int pal_net_async_transfer(int socket, unsigned char *data, int length, int sending);
int pal_net_socket_close(int socket);
int pal_net_socket_send(int socket, const void *buf, int size, int flags);
int pal_net_socket_receive(int socket, void *buf, int size, int flags);
int pal_net_cellular_init(const unsigned char *pin);
int pal_net_cellular_select(unsigned char slot);
void pal_net_cellular_logout(void);
int pal_net_cellular_check(void);
int pal_net_cellular_login(unsigned char *apn, unsigned char *user, unsigned char *password, long auth, int timeout, int alive_interval);
/* Convert device readings to 0..5 bars, or 0xff if unavailable. */
int pal_net_cellular_signal(unsigned char *level);
void pal_net_cellular_power(unsigned char enabled);
unsigned char pal_net_modem_hangup(void);
unsigned char pal_net_modem_check(void);
unsigned char pal_net_modem_reset(void);
unsigned char pal_net_modem_send(unsigned char *data, unsigned short size);
unsigned char pal_net_modem_receive(unsigned char *data, unsigned short *size);
int pal_net_tcp_validate_endpoint(const char *ip, unsigned short port);
int pal_net_tcp_open(void);
int pal_net_tcp_bind_ethernet(int socket);
int pal_net_tcp_connect(int socket, const char *ip, unsigned short port);
int pal_net_is_already_connected(int status);
unsigned char pal_net_modem_dial(const char *number, unsigned char baud_rate);
#ifdef __cplusplus
}
#endif

#endif
