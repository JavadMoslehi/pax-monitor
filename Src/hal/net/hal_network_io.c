#include "hal/net/hal_network_io.h"
#include "pal/net/pal_network_io.h"

const hal_network_io_t hal_network_io = {
    pal_net_dhcp_start,
    pal_net_dhcp_stop,
    pal_net_ethernet_set,
    pal_net_ethernet_get,
    pal_net_set_route,
    pal_net_tcp_validate_endpoint,
    pal_net_tcp_open,
    pal_net_tcp_bind_ethernet,
    pal_net_tcp_connect,
    pal_net_is_already_connected,
    pal_net_socket_send,
    pal_net_socket_receive,
    pal_net_socket_close
};

#include "hal/net/hal_exchange_lock.h"
#include "pal/net/pal_exchange_lock.h"

const hps_lock_t *hal_exchange_lock(void)
{
    return pal_exchange_lock();
}
