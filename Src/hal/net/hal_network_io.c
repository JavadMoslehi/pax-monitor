#include "pal/device/pal_timer.h"
#include "pal/net/pal_wifi.h"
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
    pal_net_socket_close,
    pal_net_get_route,
    pal_net_get_interface,
    pal_net_cellular_init,
    pal_net_cellular_select,
    pal_net_cellular_logout,
    pal_net_cellular_check,
    pal_net_cellular_login,
    pal_net_cellular_signal,
    pal_net_cellular_power,
    pal_net_modem_hangup,
    pal_net_modem_check,
    pal_net_modem_reset,
    pal_net_modem_send,
    pal_net_modem_receive,
    pal_net_modem_dial,
    pal_timer_get_count,
    pal_wifi_connect_saved,
    pal_wifi_poll_saved_link,
    PAL_NET_ROUTE_CELLULAR,
    PAL_NET_ROUTE_WIFI,
    pal_net_async_open,
    pal_net_async_transfer
};

#include "hal/net/hal_exchange_lock.h"
#include "pal/net/pal_exchange_lock.h"

const hps_lock_t *hal_exchange_lock(void)
{
    return pal_exchange_lock();
}
