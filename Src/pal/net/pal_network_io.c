#include <posapi.h>
#include "pal/net/pal_network_io.h"
#include "hps/memory/hps_memory.h"

int pal_net_dhcp_start(void)
{
    return DhcpStart();
}

void pal_net_dhcp_stop(void)
{
    DhcpStop();
}

int pal_net_ethernet_get(char *ip, char *mask, char *gateway, char *dns, long *state)
{
    return EthGet(ip, mask, gateway, dns, state);
}

int pal_net_ethernet_set(char *ip, char *mask, char *gateway, char *dns)
{
    return EthSet(ip, mask, gateway, dns);
}

int pal_net_set_route(int route)
{
    return RouteSetDefault(route);
}

int pal_net_get_route(void)
{
    return RouteGetDefault();
}

int pal_net_get_interface(int route, char *ip, char *mask, char *gateway, char *dns)
{
    return NetDevGet(route, ip, mask, gateway, dns);
}

int pal_net_ping(char *ip, long timeout, int size)
{
    return NetPing(ip, timeout, size);
}

int pal_net_socket_close(int socket)
{
    return NetCloseSocket(socket);
}

int pal_net_socket_send(int socket, const void *buf, int size, int flags)
{
    return NetSend(socket, (void *)buf, size, flags);
}

int pal_net_socket_receive(int socket, void *buf, int size, int flags)
{
    return NetRecv(socket, buf, size, flags);
}

int pal_net_cellular_check(void)
{
    return WlPppCheck();
}

int pal_net_cellular_login(unsigned char *apn, unsigned char *user, unsigned char *password, long auth, int timeout, int alive_interval)
{
    return WlPppLogin(apn, user, password, auth, timeout, alive_interval);
}

int pal_net_cellular_signal(unsigned char *level)
{
    return WlGetSignal(level);
}

void pal_net_cellular_power(unsigned char enabled)
{
    WlSwitchPower(enabled);
}

unsigned char pal_net_modem_hangup(void)
{
    return OnHook();
}

unsigned char pal_net_modem_check(void)
{
    return ModemCheck();
}

unsigned char pal_net_modem_reset(void)
{
    return ModemReset();
}

unsigned char pal_net_modem_send(unsigned char *data, unsigned short size)
{
    return ModemTxd(data, size);
}

unsigned char pal_net_modem_receive(unsigned char *data, unsigned short *size)
{
    return ModemRxd(data, size);
}

int pal_net_tcp_validate_endpoint(const char *ip, unsigned short port)
{
    NET_SOCKADDR address;
    hps_zero_obj(address);
    return SockAddrSet(&address, (char *)ip, port);
}

int pal_net_tcp_open(void)
{
    return NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0);
}

int pal_net_tcp_bind_ethernet(int socket)
{
    return Netioctl(socket, CMD_IF_SET, 0);
}

/* Monitor SDK Guide 18.13/18.20: interface 11 is wireless PPP.
 * Do not change global routing or socket policy for other transports. */
int pal_net_tcp_bind_cellular(int socket)
{
    return Netioctl(socket, CMD_IF_SET, PAL_NET_ROUTE_CELLULAR);
}

int pal_net_tcp_get_bound_interface(int socket)
{
    return Netioctl(socket, CMD_IF_GET, 0);
}

int pal_net_tcp_get_timeout(int socket)
{
    return Netioctl(socket, CMD_TO_GET, 0);
}

int pal_net_tcp_set_timeout(int socket, int timeout_ms)
{
    return Netioctl(socket, CMD_TO_SET, timeout_ms);
}

int pal_net_tcp_connect(int socket, const char *ip, unsigned short port)
{
    NET_SOCKADDR address;
    int status;
    hps_zero_obj(address);
    status = SockAddrSet(&address, (char *)ip, port);
    return status != 0 ? status : NetConnect(socket, &address, sizeof(address));
}

int pal_net_is_already_connected(int status)
{
    return status == NET_ERR_ISCONN || status == -16;
}

unsigned char pal_net_modem_dial(const char *number, unsigned char baud_rate)
{
    COMM_PARA parameters;
    hps_zero_obj(parameters);
    hps_memcpy(&parameters, "\x00\x00\x14\x0a\x46\x08\x03\x02\x04\x00", 10);
    switch (baud_rate) {
    case 0x00: parameters.SSETUP = 0x03; break;
    case 0x01: parameters.SSETUP = 0x23; break;
    default:   parameters.SSETUP = 0x43; break;
    }
    return ModemDial(&parameters, (unsigned char *)number, 0);
}

int pal_net_tcp_async_mode(int socket, int enabled)
{
    if (Netioctl(socket, CMD_IO_SET, enabled) != 0) return -1;
    return Netioctl(socket, CMD_IO_GET, 0) == enabled ? 0 : -1;
}

int pal_net_tcp_write_ready(int socket)
{
    int events = Netioctl(socket, CMD_EVENT_GET, 0);
    if (events < 0 || (events & (SOCK_EVENT_ERROR | SOCK_EVENT_READ))) return -1;
    return (events & SOCK_EVENT_WRITE) != 0;
}
