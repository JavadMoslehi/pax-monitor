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
    unsigned char sample = 0xffu;
    int result;
    if (!level) return -1;
    result = WlGetSignal(&sample);
    /* Monitor reports ascending bars. Never turn unknown samples into full bars. */
    *level = (result == 0 && sample <= 5u) ? sample : (unsigned char)0xffu;
    return result;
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

int pal_net_tcp_connect(int socket, const char *ip, unsigned short port)
{
    NET_SOCKADDR address;
    int status;
    hps_zero_obj(address);
    status = SockAddrSet(&address, (char *)ip, port);
    return status != 0 ? status : NetConnect(socket, &address, sizeof(address));
}

/* Never fall back to a blocking socket on an unsupported Monitor SDK. */
int pal_net_async_open(const char *ip, unsigned short port, int ethernet)
{
    int fd = pal_net_tcp_open();
    int rc;
    if (fd < 0) return fd;
    if (Netioctl(fd, CMD_IO_SET, 1) != 0 ||
        (ethernet && pal_net_tcp_bind_ethernet(fd) < 0)) {
        pal_net_socket_close(fd);
        return -1;
    }
    rc = pal_net_tcp_connect(fd, ip, port);
    if (rc != 0 && rc != NET_ERR_ISCONN && rc != -14 && rc != -6) {
        pal_net_socket_close(fd);
        return rc;
    }
    return fd;
}

int pal_net_async_transfer(int socket, unsigned char *data, int length, int sending)
{
    int rc = sending ? pal_net_socket_send(socket, data, length, 0)
                     : pal_net_socket_receive(socket, data, length, 0);
    if (rc == -14 || (sending && rc == -6)) return 0;
    return rc == 0 && !sending ? -1 : rc;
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
