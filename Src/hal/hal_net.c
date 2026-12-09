#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "pal/pal_serial.h"
#include "pal/sdk/Display.h"
#include "pal/sdk/net.h"

int _netConnect2Management = 0;
int _net_temp_dial = 0;

/* ==========================================================================
 * 1. Internal DRY Helpers
 * ========================================================================== */

static void net_save_special_transaction(Transaction *tr) { (void)tr; }

static bool net_setup_lan(void) {
    bool bDhcp = (strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") == 0);
    if (bDhcp) {
        if (DhcpStart() < 0) {
            return false;
        }
    } else {
        DhcpStop();
        if (EthSet(terminalConfig.netSetting.lan.local_ip,
                   terminalConfig.netSetting.lan.sub_network_mask,
                   terminalConfig.netSetting.lan.broadcast_ip_address, 0) != 0) {
            return false;
        }
    }
    if (RouteSetDefault(0) < 0) {
        if (bDhcp) {
            DhcpStop();
        }
        return false;
    }
    if (terminal_config_get_ssl_status()) {
        ssl_init();
    }
    return true;
}

static bool net_build_dial_string(char *sz_tel, size_t cap) {
    memset(sz_tel, 0, cap);
    if (_netConnect2Management) {
        if (*m_managementCenter.transaction_telephone) {
            sprintf(sz_tel, "%s%s.", m_managementCenter.management_code, m_managementCenter.transaction_telephone);
            return true;
        }
        return false;
    }
    if (*(terminalConfig.netSetting.hdlc.telephone_number1) &&
        *(terminalConfig.netSetting.hdlc.telephone_number2)) {
        sprintf(sz_tel, "%s;%s.",
                terminalConfig.netSetting.hdlc.telephone_number1,
                terminalConfig.netSetting.hdlc.telephone_number2);
        return true;
    }
    if (*(terminalConfig.netSetting.hdlc.telephone_number1)) {
        sprintf(sz_tel, "%s.", terminalConfig.netSetting.hdlc.telephone_number1);
        return true;
    }
    if (*(terminalConfig.netSetting.hdlc.telephone_number2)) {
        sprintf(sz_tel, "%s.", terminalConfig.netSetting.hdlc.telephone_number2);
        return true;
    }
    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تغییر خودکار", "Can Not Connect"));
    return false;
}

/* ==========================================================================
 * 2. Dialup / HDLC Modem Primitives
 * ========================================================================== */

int mdm_dial(void) {
    unsigned char uc_ret;
    char sz_tel[32];
    COMM_PARA para;

    if (!net_build_dial_string(sz_tel, sizeof(sz_tel))) {
        return false;
    }

    memset(&para, 0, sizeof(para));
    memcpy(&para, "\x00\x00\x14\x0a\x46\x08\x03\x02\x04\x00", 10);
    switch (terminalConfig.netSetting.hdlc.baudrate) {
    case 0x00: para.SSETUP = 0x03; break;
    case 0x01: para.SSETUP = 0x23; break;
    default:   para.SSETUP = 0x43; break;
    }

    uc_ret = ModemDial(&para, (unsigned char *)sz_tel, 0);
    LOG_DBG(LOG_MOD_NET, "ModemDial() ucRet: %hhx", uc_ret);
    if (uc_ret == 0 || uc_ret == 0x0a) {
        timer_create_delay(100);
        uc_ret = ModemCheck();
        LOG_DBG(LOG_MOD_NET, "ModemCheck() ucRet: %hhx", uc_ret);
        return (uc_ret == 0 || uc_ret == 0x0a);
    }

    LOG_DBG(LOG_MOD_NET, "mdm_dial failed: ucRet=%hhx", uc_ret);
    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("تغییر خودکار", "Can Not Connect"));
    return false;
}

int mdm_send(unsigned char *p_data, int len) {
    return (ModemTxd(p_data, len) == 0);
}

int mdm_recv(unsigned char *buffer, unsigned short *p_buff_len) {
    unsigned char uc_ret;
    while ((uc_ret = ModemRxd(buffer, p_buff_len)) == 0x0c) {
        timer_create_delay(100);
    }
    return (uc_ret == 0);
}

void mdm_hangup(void) {
    LOG_DBG(LOG_MOD_NET, "mdm_hangup() 1");
    OnHook();
}

/* ==========================================================================
 * 3. Connection Lifecycle (Switch-Case, Zero Duplicate Code)
 * ========================================================================== */

int net_init(void) {
    switch (terminal_config_get_connection_type()) {
    case CONNECTION_TYPE_GPRS: return wl_init("");
    case CONNECTION_TYPE_WIFI: return wifi_initialize_wifi(true, false);
    case CONNECTION_TYPE_HDLC: return true;
    case CONNECTION_TYPE_LAN:  return net_setup_lan();
    default:                   return false;
    }
}

int net_refresh(void) {
    switch (terminal_config_get_connection_type()) {
    case CONNECTION_TYPE_GPRS: return wl_init("");
    case CONNECTION_TYPE_WIFI: return wifi_refresh_wifi(true, false);
    case CONNECTION_TYPE_HDLC: return true;
    case CONNECTION_TYPE_LAN:  return net_setup_lan();
    default:                   return false;
    }
}

int net_preconnect(bool b_change_connection) {
    unsigned char connType = terminal_config_get_connection_type();
    int tryCount = 3;

    LOG_DBG(LOG_MOD_NET, "net_preconnect() 1");
    switch (deviceModel) {
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S910_MONO:
    case DEVICE_MODEL_D210_COLOR:
        b_change_connection = false;
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 2");
        break;
    default:
        break;
    }
    if (!b_change_connection) {
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 3");
        tryCount = 1;
    }

    switch (connType) {
    case CONNECTION_TYPE_HDLC:
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 5");
        mdm_hangup();
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 6");
        return mdm_dial();

    case CONNECTION_TYPE_LAN: {
        long state = 0;
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 7");
        if (EthGet(0, 0, 0, 0, &state) != 0) {
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 8");
            return false;
        }
        if ((state & 0x1) == 0) {
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 10");
            return false;
        }
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 9");
        return true;
    }

    case CONNECTION_TYPE_WIFI:
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 11");
        RouteSetDefault(WIFI_ROUTE_NUM);
        if (wifi_is_established_network() != SUCCESSFULL) {
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 12");
            if (wifi_initialize_wifi(false, false) == 0) {
                LOG_DBG(LOG_MOD_NET, "net_preconnect() 13");
                return true;
            }
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 14");
            if (cust_change_auto_connection_type(false, tryCount) != 1) {
                LOG_DBG(LOG_MOD_NET, "net_preconnect() 15");
                return false;
            }
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 16");
            return true;
        }
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 17");
        return true;

    case CONNECTION_TYPE_GPRS: {
        int ret;
        if (!g_sim_card) {
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 4");
            return false;
        }
        ret = RouteSetDefault(GPRS_ROUTE_NUM);
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 18, ret: %d", ret);
        if (terminal_config_get_auto_change_connection_type_status()) {
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 19");
            while ((ret = WlPppCheck()) == 1) {
                LOG_DBG(LOG_MOD_NET, "net_preconnect() 20");
                timer_create_delay(100);
            }
            if (ret == 0) {
                LOG_DBG(LOG_MOD_NET, "net_preconnect() 21");
                return true;
            }
            ret = cust_change_auto_connection_type(false, tryCount);
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 22 ret: %d", ret);
            if (ret == -1) {
                LOG_DBG(LOG_MOD_NET, "net_preconnect() 23");
                return false;
            }
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 24");
            return true;
        }
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 25");
        return true;
    }

    default:
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 26");
        return true;
    }
}

int net_connect(void) {
    unsigned char connType = terminal_config_get_connection_type();

    LOG_DBG(LOG_MOD_NET, "net_connect() 1");
    if (connType == CONNECTION_TYPE_GPRS && !g_sim_card) {
        LOG_DBG(LOG_MOD_NET, "net_connect() 2");
        return false;
    }
    if (connType != CONNECTION_TYPE_GPRS &&
        connType != CONNECTION_TYPE_WIFI &&
        _net_temp_dial) {
        connType = CONNECTION_TYPE_HDLC;
    }

    switch (connType) {
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        LOG_DBG(LOG_MOD_NET, "net_connect() 3");
        return (wl_connect() == 0);

    case CONNECTION_TYPE_HDLC: {
        unsigned char uc_ret = 0xFF;
        int tries = 0;
        LOG_DBG(LOG_MOD_NET, "net_connect() 4");
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("اطلاعات", "Com Connecting Data"), TR("در حال برقراری", "Com Connecting Data"));
        while (tries++ < 600) {
            uc_ret = ModemCheck();
            if (uc_ret == 0x0a) {
                timer_create_delay(100);
                continue;
            }
            break;
        }
        LOG_DBG(LOG_MOD_NET, "net_connect() 8, ucRet: %hhx", uc_ret);
        return (uc_ret == 0);
    }

    case CONNECTION_TYPE_LAN: {
        const char *dst_ip = _netConnect2Management
            ? m_managementCenter.transaction_ip
            : terminalConfig.netSetting.lan.host_ip;
        unsigned short dst_port = _netConnect2Management
            ? (unsigned short)atoi(m_managementCenter.transaction_port)
            : terminalConfig.netSetting.lan.host_port;
        net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
        if (net_connect_endpoint(dst_ip, dst_port, proto, true, _netConnect2Management != 0) != 0) {
            return false;
        }
        break;
    }

    default:
        break;
    }

    LOG_DBG(LOG_MOD_NET, "net_connect() 23");
    return true;
}

/* ==========================================================================
 * 4. Low-Level TCP / SSL Endpoint & Framed I/O (Backed by `hps_net`)
 * ========================================================================== */

int net_connect_tcp(const char *ip, unsigned short port, bool bindLanIf) {
    NET_SOCKADDR saddr;
    int ret;

    if (!ip || ip[0] == '\0' || port == 0) {
        LOG_ERR(LOG_MOD_NET, "TCP invalid endpoint: ip='%s' port=%u", ip ? ip : "", (unsigned int)port);
        return -1;
    }
    LOG_INFO(LOG_MOD_NET, "TCP connecting to %s:%u (bindLan=%d)", ip, (unsigned int)port, bindLanIf ? 1 : 0);
    memset(&saddr, 0, sizeof(saddr));
    if ((ret = SockAddrSet(&saddr, (char *)ip, (unsigned short)port)) != 0) {
        LOG_ERR(LOG_MOD_NET, "SockAddrSet failed: ret=%d", ret);
        return ret;
    }
    if ((_netSock = NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0)) < 0) {
        LOG_ERR(LOG_MOD_NET, "NetSocket failed: ret=%d", _netSock);
        return _netSock;
    }
    if (bindLanIf) {
        if ((ret = Netioctl(_netSock, CMD_IF_SET, 0)) < 0) {
            LOG_ERR(LOG_MOD_NET, "Netioctl(CMD_IF_SET, 0) failed: ret=%d", ret);
            NetCloseSocket(_netSock);
            _netSock = -1;
            return ret;
        }
    } else if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
        char w_ip[20] = { 0 }, wMask[20] = { 0 }, wGw[20] = { 0 }, wDns[20] = { 0 };
        int r_route = RouteSetDefault(WIFI_ROUTE_NUM);
        int r_dev = NetDevGet(WIFI_ROUTE_NUM, w_ip, wMask, wGw, wDns);
        int r_ping_gw = (wGw[0] != '\0') ? NetPing(wGw, 1000, 32) : -99;
        int r_ping_srv = NetPing((char *)ip, 1000, 32);
        LOG_INFO(LOG_MOD_WIFI, "WiFi net: route=%d dev=%d ip=%s gw=%s pingGw=%d pingSrv=%d",
                 r_route, r_dev, w_ip, wGw, r_ping_gw, r_ping_srv);
    }

    ret = NetConnect(_netSock, &saddr, sizeof(saddr));
    if (ret != 0) {
        if (!bindLanIf && (ret == NET_ERR_ISCONN || ret == -16)) {
            LOG_INFO(LOG_MOD_NET, "TCP already connected (ret=%d, sock=%d)", ret, _netSock);
            return 0;
        }
        LOG_ERR(LOG_MOD_NET, "NetConnect(%s:%u) failed: ret=%d", ip, (unsigned int)port, ret);
        NetCloseSocket(_netSock);
        _netSock = -1;
        return ret;
    }
    LOG_INFO(LOG_MOD_NET, "TCP connected OK (sock=%d)", _netSock);
    return 0;
}

int net_connect_ssl(const char *ip, unsigned short port, bool initSsl) {
    int sret;
    if (!ip || ip[0] == '\0' || port == 0) {
        LOG_ERR(LOG_MOD_SSL, "SSL invalid endpoint: ip='%s' port=%u", ip ? ip : "", (unsigned int)port);
        return -1;
    }
    if (initSsl) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
        ssl_init();
    }
    LOG_INFO(LOG_MOD_SSL, "SSL connecting to %s:%u", ip, (unsigned int)port);
    sret = ssl_connect((char *)ip, (short)port);
    if (sret < 0) {
        LOG_ERR(LOG_MOD_SSL, "ssl_Connect(%s:%u) failed: ret=%d", ip, (unsigned int)port, sret);
        return -1;
    }
    LOG_INFO(LOG_MOD_SSL, "SSL connected OK (handle=%d)", handleOfSslSocket);
    return 0;
}

int net_connect_endpoint(const char *ip, unsigned short port, net_transport_proto proto,
                        bool bindLanIf, bool initSsl) {
    LOG_INFO(LOG_MOD_NET, "Endpoint %s:%u proto=%s",
             ip ? ip : "", (unsigned int)port,
             (proto == NET_PROTO_SSL) ? "SSL" : "TCP");
    return (proto == NET_PROTO_SSL)
        ? net_connect_ssl(ip, port, initSsl)
        : net_connect_tcp(ip, port, bindLanIf);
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
        int r = NetSend(sock, (char *)(data + sent), len - sent, 0);
        if (r <= 0) {
            LOG_ERR(LOG_MOD_NET, "NetSend failed: r=%d sent=%d/%d", r, sent, len);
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
    return NetRecv(sock, (char *)buf, maxBuf, 0);
}

int net_send_framed(int sock, net_transport_proto proto, const unsigned char *payload, int payloadLen) {
    unsigned char frame[1024];
    int total_len = payloadLen + 2;
    if (!payload || payloadLen <= 0 || total_len > (int)sizeof(frame)) {
        LOG_ERR(LOG_MOD_NET, "Invalid framed send len=%d", payloadLen);
        return -1;
    }
    frame[0] = (unsigned char)((payloadLen >> 8) & 0xFF);
    frame[1] = (unsigned char)(payloadLen & 0xFF);
    memcpy(frame + 2, payload, (size_t)payloadLen);
    if (net_send_raw(sock, proto, frame, total_len) < 0) {
        return -1;
    }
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
        r = NetRecv(sock, (char *)(buf + got), 2 - got, 0);
        if (r <= 0) {
            LOG_ERR(LOG_MOD_NET, "TCP recv len header failed: r=%d got=%d", r, got);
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
        r = NetRecv(sock, (char *)(buf + got), (expected + 2) - got, 0);
        if (r <= 0) {
            LOG_ERR(LOG_MOD_NET, "TCP recv body failed: r=%d got=%d/%d", r, got, expected + 2);
            return (r < 0) ? r : -1;
        }
        got += r;
    }
    LOG_INFO(LOG_MOD_NET, "TCP recv framed OK: %d bytes (payload=%d)", got, expected);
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

/* ==========================================================================
 * 5. Transaction Send / Receive (Unified DRY Paths for LAN, HDLC & Wireless)
 * ========================================================================== */

int eth_send(Transaction *pti, int flag_show_title) {
    hps_byte_buffer_t iso8583Message;
    unsigned char sending_buffer[1024];
    unsigned char recieving_buffer[1024];
    net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
    int ret;
    int rx_len;

    LOG_DBG(LOG_MOD_NET, "eth_send() 1");
    if (hps_byte_buffer_init(&iso8583Message, sending_buffer, sizeof(sending_buffer)) != HPS_OK ||
        iso8583_message_pack_message(&iso8583Message, pti) < 0) {
        LOG_DBG(LOG_MOD_NET, "eth_send() 3");
        return false;
    }

    if (flag_show_title) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("اطلاعات", "Com Send Data"), TR("در حال ارسال", "Com Send Data"));
    }
    if (net_send_framed(_netSock, proto, sending_buffer, (int)hps_byte_buffer_length(&iso8583Message)) < 0) {
        pti->communication_error = COMM_ERR_SENDINGFAILED;
        net_save_special_transaction(pti);
        return false;
    }

    pti->communication_error = COMM_ERR_RECEIVEERROR;
    net_save_special_transaction(pti);
    transaction_save_in_last_transaction_file(pti);

    if (flag_show_title) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش باموفقیتانجامشد", "Com Receiving Data"), TR("در حال دریافت", "Com Receiving Data"));
    }
    ret = net_recv_framed(_netSock, proto, recieving_buffer, sizeof(recieving_buffer));
    if (ret < 2) {
        pti->communication_error = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
        return false;
    }

    pti->communication_error = 0;
    rx_len = (((int)recieving_buffer[0]) << 8) | (int)recieving_buffer[1];
    if (rx_len <= 0 || rx_len > 1000 || (proto == NET_PROTO_TCP && rx_len > ret - 2)) {
        pti->communication_error = COMM_ERR_NOTIMPLEMENTED;
        return false;
    }

    if (hps_byte_buffer_reset(&iso8583Message) != HPS_OK ||
        hps_byte_buffer_assign(&iso8583Message, recieving_buffer + 2, (size_t)rx_len) != HPS_OK ||
        iso8583_message_unpack_message(hps_byte_buffer_data(&iso8583Message), rx_len, pti) < 0) {
        pti->communication_error = COMM_ERR_BADFORMAT;
        return false;
    }
    return true;
}

static int net_send_hdlc(Transaction *transaction, bool show_ui) {
    hps_byte_buffer_t b;
    uint8_t b_buff[512] = { 0 };
    uint8_t bBuffRes[512] = { 0 };
    unsigned short u_size = sizeof(bBuffRes);

    if (hps_byte_buffer_init(&b, b_buff, sizeof(b_buff)) != HPS_OK ||
        iso8583_message_pack_message(&b, transaction) < 0) {
        return false;
    }

    if (show_ui) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("اطلاعات", "Com Send Data"), TR("در حال ارسال", "Com Send Data"));
    }
    if (!mdm_send(b_buff, (int)hps_byte_buffer_length(&b))) {
        transaction->communication_error = COMM_ERR_SENDINGFAILED;
        net_save_special_transaction(transaction);
        return false;
    }

    transaction->communication_error = COMM_ERR_RECEIVEERROR;
    net_save_special_transaction(transaction);
    transaction_save_in_last_transaction_file(transaction);

    if (show_ui) {
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش باموفقیتانجامشد", "Com Receiving Data"), TR("در حال دریافت", "Com Receiving Data"));
    }
    if (!mdm_recv(bBuffRes, &u_size)) {
        transaction->communication_error = COMM_ERR_RECEIVEERROR;
        return false;
    }
    transaction->communication_error = 0;

    if (u_size > sizeof(bBuffRes)) {
        transaction->communication_error = COMM_ERR_NOTIMPLEMENTED;
        return false;
    }
    if (iso8583_message_unpack_message(bBuffRes, u_size, transaction) < 0) {
        transaction->communication_error = COMM_ERR_BADFORMAT;
        return false;
    }
    return true;
}

int net_send(Transaction *transaction) {
    unsigned char connType = terminal_config_get_connection_type();
    int n_width = 0;
    int n_height = 0;
    int gif_no;
    int ret = false;

    if (connType != CONNECTION_TYPE_GPRS &&
        connType != CONNECTION_TYPE_WIFI &&
        _net_temp_dial) {
        connType = CONNECTION_TYPE_HDLC;
    }

    ScrGetLcdSize(&n_width, &n_height);
    gif_no = display_gif_start(n_width - 40, n_height + 30, "waitting_green.gif");

    switch (connType) {
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        ret = wl_send_transaction(transaction, true);
        break;
    case CONNECTION_TYPE_HDLC:
        ret = net_send_hdlc(transaction, true);
        break;
    case CONNECTION_TYPE_LAN:
        ret = eth_send(transaction, true);
        break;
    default:
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("است آیا تمایل دارید", "Conntype Unkhown"));
        display_gif_stop(gif_no);
        return false;
    }

    display_gif_stop(gif_no);
    if (is_this_recieving_transaction_for_this_sending_transaction() == false) {
        return false;
    }
    return ret;
}

int net_send_in_background(Transaction *pti) {
    unsigned char connType = terminal_config_get_connection_type();

    if (connType != CONNECTION_TYPE_GPRS &&
        connType != CONNECTION_TYPE_WIFI &&
        _net_temp_dial) {
        connType = CONNECTION_TYPE_HDLC;
    }

    switch (connType) {
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        return wl_send_transaction(pti, false);
    case CONNECTION_TYPE_HDLC:
        return net_send_hdlc(pti, false);
    case CONNECTION_TYPE_LAN:
        return eth_send(pti, false);
    default:
        return true;
    }
}

void net_disconnect(void) {
    unsigned char connType = _net_temp_dial
        ? CONNECTION_TYPE_HDLC
        : terminal_config_get_connection_type();

    LOG_DBG(LOG_MOD_NET, "net_disconnect() 1");
    switch (connType) {
    case CONNECTION_TYPE_HDLC:
        LOG_DBG(LOG_MOD_NET, "net_disconnect() 2");
        OnHook();
        break;
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        LOG_DBG(LOG_MOD_NET, "net_disconnect() 3");
        wl_disconnect();
        break;
    case CONNECTION_TYPE_LAN:
        LOG_DBG(LOG_MOD_NET, "net_disconnect() 4");
        wl_disconnect();
        break;
    default:
        break;
    }
    LOG_DBG(LOG_MOD_NET, "net_disconnect() 5");
}

void net_post_disconnect(void) {
    LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 1");
    if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC || _net_temp_dial) {
        LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 2");
        (void)ModemReset();
        LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 4");
        mdm_hangup();
        _net_temp_dial = 0;
    }
    LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 5");
}

void net_post_disconnect_new(void) {
    (void)ModemReset();
    mdm_hangup();
    _net_temp_dial = 0;
}

void net_cleanup(void) {
    wl_cleanup();
}

/* ==========================================================================
 * 6. PC-POS / ECR Helpers (Deduplicated)
 * ========================================================================== */








int net_lan_check(void) {
    if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
        long state = 0;
        if (EthGet(0, 0, 0, 0, &state) != 0) {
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
    (void)ctx;
    return net_init() ? HPS_NET_OK : HPS_NET_ERR_IO;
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
    *out_handle = (proto == NET_PROTO_SSL) ? (hps_net_handle_t)handleOfSslSocket : (hps_net_handle_t)_netSock;
    return HPS_NET_OK;
}

static void pal_hps_net_close(hps_net_handle_t handle, void *ctx) {
    (void)ctx;
    if (terminal_config_get_ssl_status() && handle == (hps_net_handle_t)handleOfSslSocket) {
        ssl_disconnect();
    } else if (handle >= 0) {
        NetCloseSocket((int)handle);
        if ((int)handle == _netSock) {
            _netSock = -1;
        }
    }
}

static int32_t pal_hps_net_send_some(hps_net_handle_t handle, const uint8_t *data, size_t len, void *ctx) {
    net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
    (void)ctx;
    if (proto == NET_PROTO_SSL) {
        return (int32_t)ssl_send((char *)data, (int)len);
    }
    return (int32_t)NetSend((int)handle, (char *)data, (int)len, 0);
}

static int32_t pal_hps_net_recv_some(hps_net_handle_t handle, uint8_t *buf, size_t cap, void *ctx) {
    net_transport_proto proto = terminal_config_get_ssl_status() ? NET_PROTO_SSL : NET_PROTO_TCP;
    (void)ctx;
    if (proto == NET_PROTO_SSL) {
        return (int32_t)ssl_recv((char *)buf, (int)cap);
    }
    return (int32_t)NetRecv((int)handle, (char *)buf, (int)cap, 0);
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

bool g_sim_card = true;
bool m_auto_change_connection = false;
bool m_force_disconnect = false;
int net_sock = -1;
int new_socket = -1;
