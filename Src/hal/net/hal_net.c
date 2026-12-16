#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"
#include "app/base/primitive_types.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "pal/monitor/pal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "hal/ui/hal_display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "hal/storage/hal_storage.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "app/ui/app_ui.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/protocol/monitor_ecd_bridge.h"
#include "app/config/terminal_config.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
#include "pal/monitor/pal_serial.h"
#include "hal/ui/hal_display.h"
#include "hal/net/hal_net.h"

int g_connect_to_management = 0;
int _net_temp_dial = 0;

/* ==========================================================================
 * 1. Internal DRY Helpers
 * ========================================================================== */

static void net_save_special_transaction(transaction_t *tr) { (void)tr; }

static bool net_setup_lan(void) {
    bool bDhcp = (hps_cstr_compare(g_terminal_network_settings.lan.sub_network_mask, "255.255.255.255") == 0);
    if (bDhcp) {
        if (pal_net_dhcp_start() < 0) {
            return false;
        }
    } else {
        pal_net_dhcp_stop();
        if (pal_net_ethernet_set(g_terminal_network_settings.lan.local_ip,
                   g_terminal_network_settings.lan.sub_network_mask,
                   g_terminal_network_settings.lan.broadcast_ip_address, 0) != 0) {
            return false;
        }
    }
    if (pal_net_set_route(0) < 0) {
        if (bDhcp) {
            pal_net_dhcp_stop();
        }
        return false;
    }
    if (terminal_config_get_ssl_status()) {
        ssl_init();
    }
    return true;
}

static bool net_build_dial_string(char *dial_number, size_t cap) {
    hps_memset(dial_number, 0, cap);
    if (g_connect_to_management) {
        hps_cstr_format(dial_number, cap, "%s%.15s.", g_management_dial_prefix,
                        terminal_get_management_telephone());
        return true;
    }
    if (*(g_terminal_network_settings.hdlc.telephone_number1) &&
        *(g_terminal_network_settings.hdlc.telephone_number2)) {
        hps_cstr_format_unbounded(dial_number, "%s;%s.",
                g_terminal_network_settings.hdlc.telephone_number1,
                g_terminal_network_settings.hdlc.telephone_number2);
        return true;
    }
    if (*(g_terminal_network_settings.hdlc.telephone_number1)) {
        hps_cstr_format_unbounded(dial_number, "%s.", g_terminal_network_settings.hdlc.telephone_number1);
        return true;
    }
    if (*(g_terminal_network_settings.hdlc.telephone_number2)) {
        hps_cstr_format_unbounded(dial_number, "%s.", g_terminal_network_settings.hdlc.telephone_number2);
        return true;
    }
    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("اتصال برقرار نشد", "Could not connect"));
    return false;
}

/* ==========================================================================
 * 2. Dialup / HDLC Modem Primitives
 * ========================================================================== */

int mdm_dial(void) {
    unsigned char uc_ret;
    hps_cstr_field(dial_number, 31);

    if (!net_build_dial_string(dial_number, sizeof(dial_number))) {
        return false;
    }

    uc_ret = pal_net_modem_dial(dial_number, g_terminal_network_settings.hdlc.baudrate);
    LOG_DBG(LOG_MOD_NET, "ModemDial() ucRet: %hhx", uc_ret);
    if (uc_ret == 0 || uc_ret == 0x0a) {
        timer_create_delay(100);
        uc_ret = pal_net_modem_check();
        LOG_DBG(LOG_MOD_NET, "pal_net_modem_check() ucRet: %hhx", uc_ret);
        return (uc_ret == 0 || uc_ret == 0x0a);
    }

    LOG_DBG(LOG_MOD_NET, "mdm_dial failed: ucRet=%hhx", uc_ret);
    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("اتصال برقرار نشد", "Could not connect"));
    return false;
}

int mdm_send(unsigned char *p_data, int len) {
    return (pal_net_modem_send(p_data, len) == 0);
}

int mdm_recv(unsigned char *buffer, unsigned short *p_buff_len) {
    unsigned char uc_ret;
    while ((uc_ret = pal_net_modem_receive(buffer, p_buff_len)) == 0x0c) {
        timer_create_delay(100);
    }
    return (uc_ret == 0);
}

void mdm_hangup(void) {
    pal_net_modem_hangup();
}

/* ==========================================================================
 * 3. Connection Lifecycle (Switch-Case, Zero Duplicate Code)
 * ========================================================================== */

const char *net_connection_type_name(unsigned char type) {
    switch (type) {
    case CONNECTION_TYPE_WIFI: return "wifi";
    case CONNECTION_TYPE_GPRS: return "gprs";
    case CONNECTION_TYPE_LAN: return "ethernet";
    case CONNECTION_TYPE_HDLC: return "dialup";
    default: return "unknown";
    }
}

static int net_prepare_link(bool wait_for_wifi) {
    switch (terminal_config_get_connection_type()) {
    case CONNECTION_TYPE_GPRS: return wl_init("");
    case CONNECTION_TYPE_WIFI: return wait_for_wifi ? pal_wifi_connect_saved() : pal_wifi_poll_saved_link();
    case CONNECTION_TYPE_HDLC: return true;
    case CONNECTION_TYPE_LAN:  return net_setup_lan();
    default:                   return false;
    }
}

int net_init(void) { return net_prepare_link(false); }
int net_refresh(void) { return net_prepare_link(true); }

int net_preconnect(bool allow_connection_change) {
    unsigned char connection_kind = terminal_config_get_connection_type();
    int attempt_limit = 3;
    LOG_DBG(LOG_MOD_NET, "");
    switch (g_device_model) {
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S910_MONO:
    case DEVICE_MODEL_D210_COLOR:
        allow_connection_change = false;
        break;
    default:
        break;
    }
    if (!allow_connection_change) {
        attempt_limit = 1;
    }

    switch (connection_kind) {
    case CONNECTION_TYPE_HDLC:
        mdm_hangup();
        LOG_DBG(LOG_MOD_NET, "Dial-up: starting server call");
        return mdm_dial();

    case CONNECTION_TYPE_LAN: {
        long state = 0;
        int ret = pal_net_ethernet_get(0, 0, 0, 0, &state);
        if (ret != 0) {
            LOG_WARN(LOG_MOD_NET, "Could not read Ethernet link state: sdk_rc=%d", ret);
            return false;
        }
        if ((state & 0x1) == 0) {
            LOG_WARN(LOG_MOD_NET, "Ethernet link is down");
            return false;
        }
        LOG_DBG(LOG_MOD_NET, "Ethernet link is up");
        return true;
    }

    case CONNECTION_TYPE_WIFI:
        pal_net_set_route(PAL_NET_ROUTE_WIFI);
        if (pal_wifi_connect_saved() == SUCCESSFULL) {
            return true;
        }
        if (cust_change_auto_connection_type(false, attempt_limit) != 1) {
            LOG_WARN(LOG_MOD_NET, "Saved Wi-Fi and configured fallback did not establish a link");
            return false;
        }
        return true;

    case CONNECTION_TYPE_GPRS:
        if (wl_wait_ready()) {
            return true;
        }
        if (!g_sim_card) {
            LOG_WARN(LOG_MOD_NET, "GPRS unavailable: SIM or modem could not be initialized");
        } else {
            LOG_WARN(LOG_MOD_NET, "GPRS unavailable: no active cellular data link");
        }
        return terminal_config_get_auto_change_connection_type_status() &&
               cust_change_auto_connection_type(false, attempt_limit) == 1;

    default:
        return true;
    }
}

int net_connect(void) {
    unsigned char connection_kind = terminal_config_get_connection_type();

    if (connection_kind == CONNECTION_TYPE_GPRS && !g_sim_card) {
        LOG_WARN(LOG_MOD_NET, "GPRS connection skipped: SIM unavailable");
        return false;
    }
    if (connection_kind != CONNECTION_TYPE_GPRS &&
        connection_kind != CONNECTION_TYPE_WIFI &&
        _net_temp_dial) {
        connection_kind = CONNECTION_TYPE_HDLC;
    }

    switch (connection_kind) {
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        return (wl_connect() == 0);

    case CONNECTION_TYPE_HDLC: {
        unsigned char uc_ret = 0xFF;
        int tries = 0;
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("به سرور", "To server"), TR("در حال اتصال", "Connecting"));
        while (tries++ < 600) {
            uc_ret = pal_net_modem_check();
            if (uc_ret == 0x0a) {
                timer_create_delay(100);
                continue;
            }
            break;
        }
        if (uc_ret != 0) {
            LOG_WARN(LOG_MOD_NET, "Dial-up connection failed: modem_rc=0x%02X", (unsigned)uc_ret);
        }
        return (uc_ret == 0);
    }

    case CONNECTION_TYPE_LAN: {
        const char *dst_ip = g_terminal_network_settings.lan.host_ip;
        unsigned short dst_port = g_terminal_network_settings.lan.host_port;
        net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
        if (g_connect_to_management) {
            terminal_get_management_endpoint(CONNECTION_TYPE_LAN, &dst_ip, &dst_port);
        }
        if (net_connect_endpoint(dst_ip, dst_port, proto, true, g_connect_to_management != 0) != 0) {
            return false;
        }
        break;
    }

    default:
        break;
    }

    return true;
}

/* ==========================================================================
 * 4. Low-Level TCP / SSL Endpoint & Framed I/O (Backed by `hps_net`)
 * ========================================================================== */

/* Only the plain TCP / GPRS path. Never retry a financial message here.
 * A new socket may be retried once on connect timeout, before any NetSend.
 * Restore the SDK's original socket timeout before returning a live socket.
 * If the SDK does not implement these ioctls, retain its existing policy. */
#define CELLULAR_TCP_CONNECT_TIMEOUT_MS 10000
#define CELLULAR_TCP_CONNECT_ATTEMPTS 2
#define CELLULAR_TCP_TIMEOUT_RC (-13)
#define CELLULAR_TCP_ALREADY_CONNECTED_RC (-12)

/* Owned by the foreground purchase screen. No financial bytes before PIN approval. */
static int prepared_socket = -1;
static uint32_t prepared_at;
static unsigned short prepared_port;
hps_cstr_define_ex(static, prepared_ip, 63);

void net_purchase_cancel(void)
{
    if (prepared_socket >= 0) pal_net_socket_close(prepared_socket);
    prepared_socket = -1;
}

void net_purchase_prepare(void)
{
    const char *ip = g_terminal_network_settings.gprs.host_ip;
    unsigned short port = g_terminal_network_settings.gprs.host_port;
    int rc;
    net_purchase_cancel();
    if (terminal_config_get_connection_type() != CONNECTION_TYPE_GPRS ||
        terminal_config_get_ssl_status() || g_connect_to_management ||
        !g_sim_card || !port || pal_net_tcp_validate_endpoint(ip, port) ||
        pal_net_cellular_check() != 0) return;
    prepared_socket = pal_net_tcp_open();
    if (prepared_socket < 0) return;
    if (pal_net_tcp_bind_cellular(prepared_socket) != 0 ||
        pal_net_tcp_async_mode(prepared_socket, 1) != 0) {
        net_purchase_cancel();
        return;
    }
    hps_cstr_copy(prepared_ip, sizeof(prepared_ip), ip);
    prepared_port = port;
    prepared_at = pal_timer_get_count();
    rc = pal_net_tcp_connect(prepared_socket, ip, port);
    LOG_INFO(LOG_MOD_GPRS, "Purchase TCP start: rc=%d call_ms=%lu", rc,
        (unsigned long)(uint32_t)(pal_timer_get_count()-prepared_at));
    if (rc != 0 && rc != -14 && rc != CELLULAR_TCP_ALREADY_CONNECTED_RC)
        net_purchase_cancel();
}

static bool net_purchase_take(const char *ip, unsigned short port)
{
    uint32_t start = pal_timer_get_count();
    int ready;
    if (prepared_socket < 0) return false;
    if (!g_connect_to_management && prepared_port == port &&
        hps_cstr_compare(prepared_ip, ip) == 0) {
        while ((uint32_t)(pal_timer_get_count()-prepared_at) < CELLULAR_TCP_CONNECT_TIMEOUT_MS) {
            ready = pal_net_tcp_write_ready(prepared_socket);
            if (ready < 0) break;
            if (ready > 0) {
                if (pal_net_tcp_async_mode(prepared_socket, 0) != 0) break;
                g_network_socket = prepared_socket;
                prepared_socket = -1;
                LOG_INFO(LOG_MOD_GPRS, "Purchase TCP ready: after_pin_wait_ms=%lu",
                    (unsigned long)(uint32_t)(pal_timer_get_count()-start));
                return true;
            }
            timer_create_delay(50);
        }
    }
    net_purchase_cancel();
    LOG_WARN(LOG_MOD_GPRS, "Prepared socket unavailable, using normal connect");
    return false;
}

static int net_connect_cellular_tcp(const char *ip, unsigned short port, int first_attempt)
{
    int attempt;
    int rc = -1;
    for (attempt = first_attempt; attempt <= CELLULAR_TCP_CONNECT_ATTEMPTS; ++attempt) {
        uint32_t started = pal_timer_get_count();
        uint32_t opened;
        uint32_t ready;
        int bind_rc;
        int bound_if;
        int saved_timeout;
        int timeout_rc = -1;
        int restore_rc = 0;
        bool timeout_changed = false;

        g_network_socket = pal_net_tcp_open();
        if (g_network_socket < 0) {
            LOG_ERR(LOG_MOD_GPRS, "Cellular TCP socket open failed: rc=%d", g_network_socket);
            rc = g_network_socket;
            g_network_socket = -1;
            return rc;
        }
        opened = pal_timer_get_count();
        bind_rc = pal_net_tcp_bind_cellular(g_network_socket);
        bound_if = pal_net_tcp_get_bound_interface(g_network_socket);
        if (bind_rc != 0) {
            LOG_WARN(LOG_MOD_GPRS, "Cellular socket bind unsupported/failed: rc=%d if=%d; using default route", bind_rc, bound_if);
        }
        saved_timeout = pal_net_tcp_get_timeout(g_network_socket);
        /* Do not overwrite an unknown or already shorter SDK policy. */
        if (saved_timeout == 0 || saved_timeout > CELLULAR_TCP_CONNECT_TIMEOUT_MS) {
            timeout_rc = pal_net_tcp_set_timeout(g_network_socket, CELLULAR_TCP_CONNECT_TIMEOUT_MS);
            timeout_changed = timeout_rc == 0;
        }
        LOG_INFO(LOG_MOD_GPRS, "Cellular TCP policy: attempt=%d bind_rc=%d if=%d route=%d saved_timeout_ms=%d set_timeout_rc=%d effective_timeout_ms=%d",
                 attempt, bind_rc, bound_if, pal_net_get_route(), saved_timeout, timeout_rc,
                 pal_net_tcp_get_timeout(g_network_socket));
        ready = pal_timer_get_count();
        rc = pal_net_tcp_connect(g_network_socket, ip, port);
        LOG_INFO(LOG_MOD_NET, "TCP timing: socket_ms=%lu route_ms=%lu connect_ms=%lu sdk_rc=%d",
                 (unsigned long)(opened - started), (unsigned long)(ready - opened),
                 (unsigned long)(pal_timer_get_count() - ready), rc);
        if (rc == 0 || rc == CELLULAR_TCP_ALREADY_CONNECTED_RC) {
            if (timeout_changed) {
                restore_rc = pal_net_tcp_set_timeout(g_network_socket, saved_timeout);
                LOG_INFO(LOG_MOD_GPRS, "Cellular TCP timeout restore: rc=%d timeout_ms=%d", restore_rc, saved_timeout);
            }
            if (restore_rc == 0) {
                LOG_INFO(LOG_MOD_NET, "TCP connected: socket=%d", g_network_socket);
                return 0;
            }
            /* Never pass a socket with an unintended financial I/O timeout. */
            rc = restore_rc;
        }
        pal_net_socket_close(g_network_socket);
        g_network_socket = -1;
        /* Retry only the explicit pre-send timeout, and only if the SDK
         * accepted the bounded timeout. Unsupported SDKs keep old behavior. */
        if (rc != CELLULAR_TCP_TIMEOUT_RC || !timeout_changed || restore_rc != 0 ||
            attempt == CELLULAR_TCP_CONNECT_ATTEMPTS) break;
        LOG_WARN(LOG_MOD_GPRS, "Cellular TCP connect timed out; retrying on a fresh socket before send");
    }
    LOG_ERR(LOG_MOD_GPRS, "Cellular TCP connect failed: sdk_rc=%d", rc);
    return rc;
}

int net_connect_tcp(const char *ip, unsigned short port, bool bind_ethernet) {
    int ret;
    uint32_t started;
    uint32_t opened;
    uint32_t ready;

    if (!ip || ip[0] == '\0' || port == 0) {
        LOG_ERR(LOG_MOD_NET, "TCP invalid endpoint: ip='%s' port=%u", ip ? ip : "", (unsigned int)port);
        return -1;
    }
    LOG_INFO(LOG_MOD_NET, "Connecting: transport=tcp endpoint=%s:%u bind_ethernet=%d", ip, (unsigned int)port, bind_ethernet ? 1 : 0);
    if ((ret = pal_net_tcp_validate_endpoint(ip, port)) != 0) {
        LOG_ERR(LOG_MOD_NET, "Invalid TCP address: ret=%d", ret);
        return ret;
    }
    if (!bind_ethernet && terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
        int first_attempt = prepared_socket >= 0 ? 2 : 1;
        if (net_purchase_take(ip, port)) return 0;
        return net_connect_cellular_tcp(ip, port, first_attempt);
    }
    started = pal_timer_get_count();
    if ((g_network_socket = pal_net_tcp_open()) < 0) {
        LOG_ERR(LOG_MOD_NET, "TCP socket open failed: ret=%d", g_network_socket);
        return g_network_socket;
    }
    opened = pal_timer_get_count();
    if (bind_ethernet) {
        if ((ret = pal_net_tcp_bind_ethernet(g_network_socket)) < 0) {
            LOG_ERR(LOG_MOD_NET, "Ethernet socket bind failed: ret=%d", ret);
            pal_net_socket_close(g_network_socket);
            g_network_socket = -1;
            return ret;
        }
    } else if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
        int route_status = pal_net_set_route(PAL_NET_ROUTE_WIFI);
        if (route_status != 0) {
            LOG_WARN(LOG_MOD_WIFI, "Wi-Fi route selection failed: sdk_rc=%d", route_status);
        }
    }

    ready = pal_timer_get_count();
    ret = pal_net_tcp_connect(g_network_socket, ip, port);
    LOG_INFO(LOG_MOD_NET, "TCP timing: socket_ms=%lu route_ms=%lu connect_ms=%lu sdk_rc=%d",
             (unsigned long)(opened - started), (unsigned long)(ready - opened),
             (unsigned long)(pal_timer_get_count() - ready), ret);
    if (ret != 0) {
        if (!bind_ethernet && pal_net_is_already_connected(ret)) {
            LOG_INFO(LOG_MOD_NET, "TCP already connected (ret=%d, sock=%d)", ret, g_network_socket);
            return 0;
        }
        LOG_ERR(LOG_MOD_NET, "TCP connect failed: endpoint=%s:%u reason=%s sdk_rc=%d",
                ip, (unsigned int)port, ret == -13 ? "timeout" : "sdk_error", ret);
        pal_net_socket_close(g_network_socket);
        g_network_socket = -1;
        return ret;
    }
    LOG_INFO(LOG_MOD_NET, "TCP connected: socket=%d", g_network_socket);
    return 0;
}

int net_connect_ssl(const char *ip, unsigned short port, bool initSsl) {
    int sret;
    if (!ip || ip[0] == '\0' || port == 0) {
        LOG_ERR(LOG_MOD_SSL, "SSL invalid endpoint: ip='%s' port=%u", ip ? ip : "", (unsigned int)port);
        return -1;
    }
    if (initSsl) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("در حال آماده سازی دستگاه", "Starting terminal"), TR("در حال بارگذاری ...", "Please Wait"));
        ssl_init();
    }
    LOG_INFO(LOG_MOD_SSL, "Connecting: transport=tls endpoint=%s:%u", ip, (unsigned int)port);
    sret = ssl_connect((char *)ip, (short)port);
    if (sret < 0) {
        LOG_ERR(LOG_MOD_SSL, "TLS connect failed: endpoint=%s:%u sdk_rc=%d", ip, (unsigned int)port, sret);
        return -1;
    }
    LOG_INFO(LOG_MOD_SSL, "TLS connected: handle=%d", handleOfSslSocket);
    return 0;
}

int net_connect_endpoint(const char *ip, unsigned short port, net_transport_proto proto,
                        bool bind_ethernet, bool initSsl) {
    return (proto == NET_PROTO_SSL)
        ? net_connect_ssl(ip, port, initSsl)
        : net_connect_tcp(ip, port, bind_ethernet);
}

int net_connect_to_endpoint(const net_endpoint_t *endpnt) {
    if (!endpnt) return -1;
    return net_connect_endpoint(endpnt->ip, endpnt->port, endpnt->proto,
                               endpnt->bind_lan_if, endpnt->init_ssl);
}

int net_send_raw(int sock, net_transport_proto proto, const unsigned char *data, int len) {
    int sent = 0;
    if (!data || len <= 0) return -1;
    if (proto == NET_PROTO_SSL) {
        int r = ssl_send((char *)data, len);
        if (r < 0) {
            LOG_ERR(LOG_MOD_SSL, "ssl_Send failed: ret=%d len=%d", r, len);
            return r;
        }
        return len;
    }
    while (sent < len) {
        const bool cellular = terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS;
        const uint32_t started = cellular ? pal_timer_get_count() : 0u;
        int r = pal_net_socket_send(sock, (char *)(data + sent), len - sent, 0);
        if (cellular) {
            LOG_INFO(LOG_MOD_GPRS, "Cellular TCP send: requested=%d rc=%d elapsed_ms=%lu",
                     len - sent, r, (unsigned long)(uint32_t)(pal_timer_get_count() - started));
        }
        if (r <= 0) {
            LOG_ERR(LOG_MOD_NET, "pal_net_socket_send failed: r=%d sent=%d/%d", r, sent, len);
            return (r < 0) ? r : -1;
        }
        sent += r;
    }
    return sent;
}

int net_recv_raw(int sock, net_transport_proto proto, unsigned char *buf, int maxBuf) {
    if (!buf || maxBuf <= 0) return -1;
    if (proto == NET_PROTO_SSL) {
        return ssl_recv((char *)buf, maxBuf);
    }
    return pal_net_socket_receive(sock, (char *)buf, maxBuf, 0);
}

int net_send_framed(int sock, net_transport_proto proto, const unsigned char *payload, int payloadLen) {
    hps_vec_storage(frame, unsigned char, 1024);
    int total_len = payloadLen + 2;
    if (!payload || payloadLen <= 0 || total_len > (int)sizeof(frame)) {
        LOG_ERR(LOG_MOD_NET, "Invalid framed send len=%d", payloadLen);
        return -1;
    }
    frame[0] = (unsigned char)((payloadLen >> 8) & 0xFF);
    frame[1] = (unsigned char)(payloadLen & 0xFF);
    hps_memcpy(frame + 2, payload, (size_t)payloadLen);
    if (net_send_raw(sock, proto, frame, total_len) < 0) {
        return -1;
    }
    monitor_ecd_log_frame(proto == NET_PROTO_SSL ? "lan/tls" : "lan/tcp",
                          false, true, frame, (size_t)total_len);
    LOG_INFO(LOG_MOD_NET, "%s send framed OK: %d bytes (payload=%d)",
             (proto == NET_PROTO_SSL) ? "SSL" : "TCP", total_len, payloadLen);
    return total_len;
}

int net_recv_framed_tcp(int sock, unsigned char *buf, int maxBuf) {
    int got = 0;
    int r;
    int expected;

    if (!buf || maxBuf < 3) return -1;
    while (got < 2) {
        const bool cellular = terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS;
        const uint32_t started = cellular ? pal_timer_get_count() : 0u;
        r = pal_net_socket_receive(sock, (char *)(buf + got), 2 - got, 0);
        if (cellular) {
            LOG_INFO(LOG_MOD_GPRS, "Cellular TCP recv header: requested=%d rc=%d elapsed_ms=%lu",
                     2 - got, r, (unsigned long)(uint32_t)(pal_timer_get_count() - started));
        }
        if (r <= 0) {
            LOG_ERR(LOG_MOD_NET, "TCP frame header read failed: sdk_rc=%d bytes_read=%d", r, got);
            return (r < 0) ? r : -1;
        }
        got += r;
    }
    expected = (((int)buf[0]) << 8) | (int)buf[1];
    if (expected <= 0 || (expected + 2) > maxBuf) {
        LOG_ERR(LOG_MOD_NET, "TCP invalid frame length: expected=%d max=%d", expected, maxBuf);
        return -1;
    }
    while (got < (expected + 2)) {
        const bool cellular = terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS;
        const uint32_t started = cellular ? pal_timer_get_count() : 0u;
        r = pal_net_socket_receive(sock, (char *)(buf + got), (expected + 2) - got, 0);
        if (cellular) {
            LOG_INFO(LOG_MOD_GPRS, "Cellular TCP recv payload: requested=%d rc=%d elapsed_ms=%lu",
                     (expected + 2) - got, r, (unsigned long)(uint32_t)(pal_timer_get_count() - started));
        }
        if (r <= 0) {
            LOG_ERR(LOG_MOD_NET, "TCP frame read failed: sdk_rc=%d bytes_read=%d expected_bytes=%d", r, got, expected + 2);
            return (r < 0) ? r : -1;
        }
        got += r;
    }
    LOG_INFO(LOG_MOD_NET, "TCP frame received: wire_bytes=%d payload_bytes=%d", got, expected);
    return got;
}


static int net_recv_framed_ssl(unsigned char *buf, int maxBuf) {
    int r = ssl_recv((char *)buf, maxBuf);
    if (r < 0) {
        LOG_ERR(LOG_MOD_SSL, "SSL recv framed failed: ret=%d", r);
    }
    return r;
}

int net_recv_framed(int sock, net_transport_proto proto, unsigned char *buf, int maxBuf) {
    return (proto == NET_PROTO_SSL)
        ? net_recv_framed_ssl(buf, maxBuf)
        : net_recv_framed_tcp(sock, buf, maxBuf);
}

static unsigned char net_transaction_connection_type(void)
{
    unsigned char type = terminal_config_get_connection_type();

    if (type != CONNECTION_TYPE_GPRS && type != CONNECTION_TYPE_WIFI && _net_temp_dial) {
        return CONNECTION_TYPE_HDLC;
    }
    return type;
}

static const char *net_transaction_transport(unsigned char type, net_transport_proto proto)
{
    switch (type) {
    case CONNECTION_TYPE_WIFI: return proto == NET_PROTO_SSL ? "wifi/tls" : "wifi/tcp";
    case CONNECTION_TYPE_GPRS: return proto == NET_PROTO_SSL ? "gprs/tls" : "gprs/tcp";
    case CONNECTION_TYPE_LAN:  return proto == NET_PROTO_SSL ? "lan/tls" : "lan/tcp";
    case CONNECTION_TYPE_HDLC: return "hdlc";
    default:                  return NULL;
    }
}

static int net_transaction_write(uint8_t *frame, int length, bool framed,
                                 net_transport_proto proto)
{
    if (!framed) {
        return mdm_send(frame, length) ? length : -1;
    }
    frame[0] = (uint8_t)((length - 2) >> 8);
    frame[1] = (uint8_t)(length - 2);
    return net_send_raw(g_network_socket, proto, frame, length);
}

static int net_transaction_read(uint8_t *frame, int capacity, bool framed,
                                net_transport_proto proto)
{
    unsigned short length = (unsigned short)capacity;

    if (!framed) {
        return mdm_recv(frame, &length) ? (int)length : -1;
    }
    return net_recv_framed(g_network_socket, proto, frame, capacity);
}

static bool net_exchange_transaction(transaction_t *transaction, unsigned char type, bool show_ui)
{
    hps_vec_storage(frame, uint8_t, 1024) = { 0 };
    hps_byte_buffer_t message;
    const net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
    const char *transport = net_transaction_transport(type, proto);
    const bool framed = type != CONNECTION_TYPE_HDLC;
    const bool save_special = type == CONNECTION_TYPE_HDLC || type == CONNECTION_TYPE_LAN;
    const int prefix = framed ? 2 : 0;
    const int capacity = framed ? (int)sizeof(frame) : 512;
    int wire_bytes;
    int payload_bytes;
    int result;

    if (transport == NULL) {
        transaction->result.communication_error = COMM_ERR_NOSETTING;
        return false;
    }
    if (hps_byte_buffer_init(&message, frame + prefix, (size_t)(capacity - prefix)) != HPS_OK ||
        iso8583_message_pack_message(&message, transaction) < 0 ||
        hps_byte_buffer_length(&message) == 0u) {
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
        LOG_WARN(LOG_MOD_NET, "Could not encode transaction: transport=%s", transport);
        return false;
    }

    if (show_ui) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("درخواست", "Request"), TR("در حال ارسال", "Sending"));
    }
    wire_bytes = prefix + (int)hps_byte_buffer_length(&message);
    result = net_transaction_write(frame, wire_bytes, framed, proto);
    if (result != wire_bytes) {
        transaction->result.communication_error = COMM_ERR_SENDINGFAILED;
        if (save_special) {
            net_save_special_transaction(transaction);
        }
        LOG_WARN(LOG_MOD_NET, "Transaction write failed: transport=%s expected_bytes=%d sdk_rc=%d",
                 transport, wire_bytes, result);
        return false;
    }
    monitor_ecd_log_frame(transport, false, framed, frame, (size_t)wire_bytes);

    transaction->result.communication_error = COMM_ERR_RECEIVEERROR;
    if (save_special) {
        net_save_special_transaction(transaction);
    }
    if (!transaction_save_in_last_transaction_file(transaction)) {
        LOG_ERR(LOG_MOD_NET, "Pending record write failed stan=%d", (int)transaction->reference.stan);
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    } else if (transaction_is_financial_type(transaction) &&
               terminal_config_debug_current() == TERMINAL_DEBUG_DROP_0210) {
        terminal_config_debug_end();
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("در حال ساخت اصلاحیه", "Preparing reversal"));
        transaction->result.communication_error = COMM_ERR_RECEIVETIMEOUT;
        transaction->result.action_code = -1;
        LOG_WARN(LOG_MOD_NET, "TEST 0420: 0200 saved, skipping 0210 read stan=%d",
                 (int)transaction->reference.stan);
        /* transaction_exchange closes the unread stream before reconnecting. */
        return false;
#endif
    }

    if (show_ui) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("پاسخ سرور", "Server response"), TR("در حال دریافت", "Receiving"));
    }
    wire_bytes = net_transaction_read(frame, capacity, framed, proto);
    if (wire_bytes <= prefix) {
        transaction->result.communication_error = wire_bytes == -13 ?
            COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
        LOG_WARN(LOG_MOD_NET, "Transaction read failed: transport=%s sdk_rc=%d", transport, wire_bytes);
        return false;
    }

    payload_bytes = wire_bytes - prefix;
    if (wire_bytes > capacity ||
        (framed && (payload_bytes > 1000 ||
                    payload_bytes != (((int)frame[0] << 8) | (int)frame[1])))) {
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
        LOG_WARN(LOG_MOD_NET, "Invalid transaction frame length: transport=%s wire_bytes=%d",
                 transport, wire_bytes);
        return false;
    }
    monitor_ecd_log_frame(transport, true, framed, frame, (size_t)wire_bytes);

    transaction->result.communication_error = COMM_ERR_SUCCESSFUL;
    if (iso8583_message_unpack_message(frame + prefix, payload_bytes, transaction) < 0) {
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
        return false;
    }
    return true;
}

int net_send(transaction_t *transaction) {
    const unsigned char connection_kind = net_transaction_connection_type();
    int n_width = 0;
    int n_height = 0;
    int gif_no;
    bool ret;

    if (net_transaction_transport(connection_kind, NET_PROTO_TCP) == NULL) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("نوع اتصال نامشخص است", "Unknown connection type"));
        return false;
    }

    screen_get_size(&n_width, &n_height);
    gif_no = display_gif_start(n_width - 40, n_height + 30, "waitting_green.gif");

    ret = net_exchange_transaction(transaction, connection_kind, true);

    transaction_debug("Transaction after network exchange", transaction);

    display_gif_stop(gif_no);
    if (!ret) return false;
    if (iso8583_response_matches_request() == false) {
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
        transaction->result.action_code = -1;
        return false;
    }
    return ret;
}

int net_send_in_background(transaction_t *transaction) {
    const unsigned char type = net_transaction_connection_type();

    if (net_transaction_transport(type, NET_PROTO_TCP) == NULL) {
        transaction->result.communication_error = COMM_ERR_NOSETTING;
        return false;
    }
    if (!net_exchange_transaction(transaction, type, false)) return false;
    if (!iso8583_response_matches_request()) {
        transaction->result.communication_error = COMM_ERR_BADFORMAT;
        return false;
    }
    return true;
}

void net_disconnect(void) {
    unsigned char connection_kind = _net_temp_dial
        ? CONNECTION_TYPE_HDLC
        : terminal_config_get_connection_type();

    if (g_network_socket >= 0 || connection_kind == CONNECTION_TYPE_HDLC) {
        LOG_DBG(LOG_MOD_NET, "Closing connection: network=%s", net_connection_type_name(connection_kind));
    }
    switch (connection_kind) {
    case CONNECTION_TYPE_HDLC:
        pal_net_modem_hangup();
        break;
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        wl_disconnect();
        break;
    case CONNECTION_TYPE_LAN:
        wl_disconnect();
        break;
    default:
        break;
    }
}

void net_post_disconnect(void) {
    if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC || _net_temp_dial) {
        (void)pal_net_modem_reset();
        mdm_hangup();
        _net_temp_dial = 0;
    }
}

void net_post_disconnect_new(void) {
    (void)pal_net_modem_reset();
    mdm_hangup();
    _net_temp_dial = 0;
}

void net_cleanup(void) {
    wl_cleanup();
}

int net_lan_check(void) {
    if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
        long state = 0;
        int ret = pal_net_ethernet_get(0, 0, 0, 0, &state);
        if (ret != 0) {
            LOG_WARN(LOG_MOD_NET, "Could not read Ethernet link state: sdk_rc=%d", ret);
            return false;
        }
        return ((state & 0x1) != 0);
    }
    return true;
}

/* ==========================================================================
 * 7. Thread-Safe `hps_net_ops_t` PAX Adapter + Legacy `network_i` VTable
 * ========================================================================== */

static hps_net_status_t pal_hps_net_init(void *ctx) {
    const unsigned char connection = terminal_config_get_connection_type();
    const int status = net_init();
    (void)ctx;

    if (connection == CONNECTION_TYPE_WIFI || connection == CONNECTION_TYPE_GPRS) {
        return status == SUCCESSFULL ? HPS_NET_OK : HPS_NET_ERR_IO;
    }
    return status > 0 ? HPS_NET_OK : HPS_NET_ERR_IO;
}

static hps_net_status_t pal_hps_net_preconnect(bool allow_fallback, void *ctx) {
    (void)ctx;
    return net_preconnect(allow_fallback) ? HPS_NET_OK : HPS_NET_ERR_NOT_READY;
}

static hps_net_status_t pal_hps_net_open(const hps_net_endpoint_t *ep,
                                         hps_net_handle_t *out_handle,
                                         void *ctx) {
    net_transport_proto proto;
    bool bindLan;
    bool initSsl;
    int ret;
    (void)ctx;

    if (!ep || !out_handle) return HPS_NET_ERR_INVALID_ARG;
    proto   = (ep->proto == HPS_NET_PROTO_TLS) ? NET_PROTO_SSL : NET_PROTO_TCP;
    bindLan = ((ep->flags & HPS_NET_FLAG_BIND_IF) != 0u);
    initSsl = ((ep->flags & HPS_NET_FLAG_INIT_TLS) != 0u);

    ret = net_connect_endpoint(ep->host, ep->port, proto, bindLan, initSsl);
    if (ret != 0) {
        return (ret == -13) ? HPS_NET_ERR_TIMEOUT : HPS_NET_ERR_CONNECT;
    }
    *out_handle = (proto == NET_PROTO_SSL) ? (hps_net_handle_t)handleOfSslSocket : (hps_net_handle_t)g_network_socket;
    return HPS_NET_OK;
}

static void pal_hps_net_close(hps_net_handle_t handle, void *ctx) {
    (void)ctx;
    if (terminal_config_get_ssl_status() && handle == (hps_net_handle_t)handleOfSslSocket) {
        ssl_disconnect();
    } else if (handle >= 0) {
        pal_net_socket_close((int)handle);
        if ((int)handle == g_network_socket) {
            g_network_socket = -1;
        }
    }
}

static int32_t pal_hps_net_send_some(hps_net_handle_t handle, const uint8_t *data, size_t len, void *ctx) {
    net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
    (void)ctx;
    if (proto == NET_PROTO_SSL) {
        return (int32_t)ssl_send((char *)data, (int)len);
    }
    return (int32_t)pal_net_socket_send((int)handle, (char *)data, (int)len, 0);
}

static int32_t pal_hps_net_recv_some(hps_net_handle_t handle, uint8_t *buf, size_t cap, void *ctx) {
    net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
    (void)ctx;
    if (proto == NET_PROTO_SSL) {
        return (int32_t)ssl_recv((char *)buf, (int)cap);
    }
    return (int32_t)pal_net_socket_receive((int)handle, (char *)buf, (int)cap, 0);
}

static void pal_hps_net_cleanup(void *ctx) {
    (void)ctx;
    net_cleanup();
}

static const hps_net_ops_t s_pal_hps_net_ops = {
    pal_hps_net_init,
    pal_hps_net_preconnect,
    pal_hps_net_open,
    pal_hps_net_close,
    pal_hps_net_send_some,
    pal_hps_net_recv_some,
    pal_hps_net_cleanup
};

const hps_net_ops_t *pal_net_ops_get(void) {
    return &s_pal_hps_net_ops;
}

static int32_t net_if_init(void)                      { return (int32_t)net_init(); }
static int32_t net_if_preconnect(bool allow_fallback) { return (int32_t)net_preconnect(allow_fallback); }
static int32_t net_if_connect(void)                   { return (int32_t)net_connect(); }
static void    net_if_disconnect(void)                { net_disconnect(); }
static void    net_if_cleanup(void)                   { net_cleanup(); }

static int32_t net_if_connect_tcp(const char *ip, uint16_t port, bool bind_lan) {
    return (int32_t)net_connect_tcp(ip, (unsigned short)port, bind_lan);
}
static int32_t net_if_connect_ssl(const char *ip, uint16_t port, bool init_ssl) {
    return (int32_t)net_connect_ssl(ip, (unsigned short)port, init_ssl);
}
static int32_t net_if_connect_endpoint(const char *ip, uint16_t port, net_transport_proto proto,
                                       bool bind_lan, bool init_ssl) {
    return (int32_t)net_connect_endpoint(ip, (unsigned short)port, proto, bind_lan, init_ssl);
}
static int32_t net_if_send_raw(net_socket_t sock, net_transport_proto proto, const uint8_t *data, int32_t len) {
    return (int32_t)net_send_raw((int)sock, proto, (const unsigned char *)data, (int)len);
}
static int32_t net_if_recv_raw(net_socket_t sock, net_transport_proto proto, uint8_t *buf, int32_t max_buf) {
    return (int32_t)net_recv_raw((int)sock, proto, (unsigned char *)buf, (int)max_buf);
}
static int32_t net_if_send_framed(net_socket_t sock, net_transport_proto proto, const uint8_t *payload, int32_t len) {
    return (int32_t)net_send_framed((int)sock, proto, (const unsigned char *)payload, (int)len);
}
static int32_t net_if_recv_framed(net_socket_t sock, net_transport_proto proto, uint8_t *buf, int32_t max_buf) {
    return (int32_t)net_recv_framed((int)sock, proto, (unsigned char *)buf, (int)max_buf);
}

static const network_ops_t s_network_ops = {
    net_if_init,
    net_if_preconnect,
    net_if_connect,
    net_if_disconnect,
    net_if_cleanup,
    net_if_connect_tcp,
    net_if_connect_ssl,
    net_if_connect_endpoint,
    net_if_send_raw,
    net_if_recv_raw,
    net_if_send_framed,
    net_if_recv_framed
};

const network_ops_t *network_ops_get(void) {
    return &s_network_ops;
}

bool g_sim_card = false;
bool m_auto_change_connection = false;
bool m_force_disconnect = false;
int net_sock = -1;
