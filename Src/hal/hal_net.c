#include "Common.h"
#include "ECR.h"
#include "Display.h"
#include "net.h"

int _netConnect2Management = 0;
int _netTempDial = 0;

/* ==========================================================================
 * 1. Internal DRY Helpers
 * ========================================================================== */

static void net_saveSpecialTransaction(Transaction *tr) {
    if (!tr) return;
    switch (tr->cIsoMsgType) {
    case isoIsacoFinancial:
        transaction_saveIsacoTransaction(tr);
        break;
    case isoFuelFinancial:
        terminal_saveAllFuelTransaction(tr);
        break;
    case isoIsacoVerify:
    default:
        break;
    }
}

static bool net_setupLan(void) {
    bool bDhcp = (strcmp(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255") == 0);
    if (bDhcp) {
        if (DhcpStart() < 0) {
            return false;
        }
    } else {
        DhcpStop();
        if (EthSet(terminalConfig.netSetting.lan.localIP,
                   terminalConfig.netSetting.lan.subNetworkMask,
                   terminalConfig.netSetting.lan.broadcastIpAddress, 0) != 0) {
            return false;
        }
    }
    if (RouteSetDefault(0) < 0) {
        if (bDhcp) {
            DhcpStop();
        }
        return false;
    }
    if (terminalConfig_getSslStatus()) {
        ssl_Init();
    }
    return true;
}

static bool net_buildDialString(char *szTel, size_t cap) {
    memset(szTel, 0, cap);
    if (_netConnect2Management) {
        if (*m_managementCenter.transactionTelephone) {
            sprintf(szTel, "%s%s.", m_managementCenter.managementCode, m_managementCenter.transactionTelephone);
            return true;
        }
        return false;
    }
    if (*(terminalConfig.netSetting.hdlc.telephoneNumber1) &&
        *(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
        sprintf(szTel, "%s;%s.",
                terminalConfig.netSetting.hdlc.telephoneNumber1,
                terminalConfig.netSetting.hdlc.telephoneNumber2);
        return true;
    }
    if (*(terminalConfig.netSetting.hdlc.telephoneNumber1)) {
        sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber1);
        return true;
    }
    if (*(terminalConfig.netSetting.hdlc.telephoneNumber2)) {
        sprintf(szTel, "%s.", terminalConfig.netSetting.hdlc.telephoneNumber2);
        return true;
    }
    uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
    return false;
}

/* ==========================================================================
 * 2. Dialup / HDLC Modem Primitives
 * ========================================================================== */

int mdm_dial(void) {
    unsigned char ucRet;
    char szTel[32];
    COMM_PARA para;

    if (!net_buildDialString(szTel, sizeof(szTel))) {
        return false;
    }

    memset(&para, 0, sizeof(para));
    memcpy(&para, "\x00\x00\x14\x0a\x46\x08\x03\x02\x04\x00", 10);
    switch (terminalConfig.netSetting.hdlc.baudrate) {
    case 0x00: para.SSETUP = 0x03; break;
    case 0x01: para.SSETUP = 0x23; break;
    default:   para.SSETUP = 0x43; break;
    }

    ucRet = ModemDial(&para, (unsigned char *)szTel, 0);
    LOG_DBG(LOG_MOD_NET, "ModemDial() ucRet: %hhx", ucRet);
    if (ucRet == 0 || ucRet == 0x0a) {
        timer_createDelay(100);
        ucRet = ModemCheck();
        LOG_DBG(LOG_MOD_NET, "ModemCheck() ucRet: %hhx", ucRet);
        return (ucRet == 0 || ucRet == 0x0a);
    }

    LOG_DBG(LOG_MOD_NET, "mdm_dial failed: ucRet=%hhx", ucRet);
    uiShowDialog(DIALOG_SHOW_NO_SLEEP, 1, IDS_MENU2_CAN_NOT_CONNECT);
    return false;
}

int mdm_send(unsigned char *pData, int len) {
    return (ModemTxd(pData, len) == 0);
}

int mdm_recv(unsigned char *buffer, unsigned short *pBuffLen) {
    unsigned char ucRet;
    while ((ucRet = ModemRxd(buffer, pBuffLen)) == 0x0c) {
        timer_createDelay(100);
    }
    return (ucRet == 0);
}

void mdm_hangup(void) {
    LOG_DBG(LOG_MOD_NET, "mdm_hangup() 1");
    OnHook();
}

/* ==========================================================================
 * 3. Connection Lifecycle (Switch-Case, Zero Duplicate Code)
 * ========================================================================== */

int net_init(void) {
    switch (terminalConfig_getConnectionType()) {
    case CONNECTION_TYPE_GPRS: return wl_Init("");
    case CONNECTION_TYPE_WIFI: return wifi_initializeWifi(true, false);
    case CONNECTION_TYPE_HDLC: return true;
    case CONNECTION_TYPE_LAN:  return net_setupLan();
    default:                   return false;
    }
}

int net_Refresh(void) {
    switch (terminalConfig_getConnectionType()) {
    case CONNECTION_TYPE_GPRS: return wl_Init("");
    case CONNECTION_TYPE_WIFI: return wifi_refreshWifi(true, false);
    case CONNECTION_TYPE_HDLC: return true;
    case CONNECTION_TYPE_LAN:  return net_setupLan();
    default:                   return false;
    }
}

int net_preconnect(bool bChangeConnection) {
    unsigned char connType = terminalConfig_getConnectionType();
    int tryCount = 3;

    LOG_DBG(LOG_MOD_NET, "net_preconnect() 1");
    switch (deviceModel) {
    case DEVICE_MODEL_S910_COLOR:
    case DEVICE_MODEL_S910_MONO:
    case DEVICE_MODEL_D210_COLOR:
        bChangeConnection = false;
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 2");
        break;
    default:
        break;
    }
    if (!bChangeConnection) {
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
        if (wifi_isEstablishedNetwork() != SUCCESSFULL) {
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 12");
            if (wifi_initializeWifi(false, false) == 0) {
                LOG_DBG(LOG_MOD_NET, "net_preconnect() 13");
                return true;
            }
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 14");
            if (cust_ChangeAutoConnectionType(false, tryCount) != 1) {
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
        if (!g_simCard) {
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 4");
            return false;
        }
        ret = RouteSetDefault(GPRS_ROUTE_NUM);
        LOG_DBG(LOG_MOD_NET, "net_preconnect() 18, ret: %d", ret);
        if (terminalConfig_getAutoChangeConnectionTypeStatus()) {
            LOG_DBG(LOG_MOD_NET, "net_preconnect() 19");
            while ((ret = WlPppCheck()) == 1) {
                LOG_DBG(LOG_MOD_NET, "net_preconnect() 20");
                timer_createDelay(100);
            }
            if (ret == 0) {
                LOG_DBG(LOG_MOD_NET, "net_preconnect() 21");
                return true;
            }
            ret = cust_ChangeAutoConnectionType(false, tryCount);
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
    unsigned char connType = terminalConfig_getConnectionType();

    LOG_DBG(LOG_MOD_NET, "net_connect() 1");
    if (connType == CONNECTION_TYPE_GPRS && !g_simCard) {
        LOG_DBG(LOG_MOD_NET, "net_connect() 2");
        return false;
    }
    if (connType != CONNECTION_TYPE_GPRS &&
        connType != CONNECTION_TYPE_WIFI &&
        _netTempDial) {
        connType = CONNECTION_TYPE_HDLC;
    }

    switch (connType) {
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        LOG_DBG(LOG_MOD_NET, "net_connect() 3");
        return (wl_Connect() == 0);

    case CONNECTION_TYPE_HDLC: {
        unsigned char ucRet = 0xFF;
        int tries = 0;
        LOG_DBG(LOG_MOD_NET, "net_connect() 4");
        uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_CONNECTING_DATA1, IDS_COM_CONNECTING_DATA2);
        while (tries++ < 600) {
            ucRet = ModemCheck();
            if (ucRet == 0x0a) {
                timer_createDelay(100);
                continue;
            }
            break;
        }
        LOG_DBG(LOG_MOD_NET, "net_connect() 8, ucRet: %hhx", ucRet);
        return (ucRet == 0);
    }

    case CONNECTION_TYPE_LAN: {
        const char *dstIp = _netConnect2Management
            ? m_managementCenter.transactionIp
            : terminalConfig.netSetting.lan.hostIP;
        unsigned short dstPort = _netConnect2Management
            ? (unsigned short)atoi(m_managementCenter.transactionPort)
            : terminalConfig.netSetting.lan.hostPort;
        NetTransportProto proto = terminalConfig_getSslStatus() ? NET_PROTO_SSL : NET_PROTO_TCP;
        if (net_connectEndpoint(dstIp, dstPort, proto, true, _netConnect2Management != 0) != 0) {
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

int net_connectTcp(const char *ip, unsigned short port, bool bindLanIf) {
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
    } else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
        char wIp[20] = { 0 }, wMask[20] = { 0 }, wGw[20] = { 0 }, wDns[20] = { 0 };
        int rRoute = RouteSetDefault(WIFI_ROUTE_NUM);
        int rDev = NetDevGet(WIFI_ROUTE_NUM, wIp, wMask, wGw, wDns);
        int rPingGw = (wGw[0] != '\0') ? NetPing(wGw, 1000, 32) : -99;
        int rPingSrv = NetPing((char *)ip, 1000, 32);
        LOG_INFO(LOG_MOD_WIFI, "WiFi net: route=%d dev=%d ip=%s gw=%s pingGw=%d pingSrv=%d",
                 rRoute, rDev, wIp, wGw, rPingGw, rPingSrv);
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

int net_connectSsl(const char *ip, unsigned short port, bool initSsl) {
    int sret;
    if (!ip || ip[0] == '\0' || port == 0) {
        LOG_ERR(LOG_MOD_SSL, "SSL invalid endpoint: ip='%s' port=%u", ip ? ip : "", (unsigned int)port);
        return -1;
    }
    if (initSsl) {
        uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
        ssl_Init();
    }
    LOG_INFO(LOG_MOD_SSL, "SSL connecting to %s:%u", ip, (unsigned int)port);
    sret = ssl_Connect((char *)ip, (short)port);
    if (sret < 0) {
        LOG_ERR(LOG_MOD_SSL, "ssl_Connect(%s:%u) failed: ret=%d", ip, (unsigned int)port, sret);
        return -1;
    }
    LOG_INFO(LOG_MOD_SSL, "SSL connected OK (handle=%d)", handleOfSslSocket);
    return 0;
}

int net_connectEndpoint(const char *ip, unsigned short port, NetTransportProto proto,
                        bool bindLanIf, bool initSsl) {
    LOG_INFO(LOG_MOD_NET, "Endpoint %s:%u proto=%s",
             ip ? ip : "", (unsigned int)port,
             (proto == NET_PROTO_SSL) ? "SSL" : "TCP");
    return (proto == NET_PROTO_SSL)
        ? net_connectSsl(ip, port, initSsl)
        : net_connectTcp(ip, port, bindLanIf);
}

int net_connect_to_endpoint(const net_endpoint_t *endpnt) {
    if (!endpnt) return -1;
    return net_connectEndpoint(endpnt->ip, endpnt->port, endpnt->proto,
                               endpnt->bind_lan_if, endpnt->init_ssl);
}

int net_sendRaw(int sock, NetTransportProto proto, const unsigned char *data, int len) {
    int sent = 0;
    if (!data || len <= 0) return -1;
    if (proto == NET_PROTO_SSL) {
        int r = ssl_Send((char *)data, len);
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

int net_recvRaw(int sock, NetTransportProto proto, unsigned char *buf, int maxBuf) {
    if (!buf || maxBuf <= 0) return -1;
    if (proto == NET_PROTO_SSL) {
        return ssl_Recv((char *)buf, maxBuf);
    }
    return NetRecv(sock, (char *)buf, maxBuf, 0);
}

int net_sendFramed(int sock, NetTransportProto proto, const unsigned char *payload, int payloadLen) {
    unsigned char frame[1024];
    int totalLen = payloadLen + 2;
    if (!payload || payloadLen <= 0 || totalLen > (int)sizeof(frame)) {
        LOG_ERR(LOG_MOD_NET, "Invalid framed send len=%d", payloadLen);
        return -1;
    }
    frame[0] = (unsigned char)((payloadLen >> 8) & 0xFF);
    frame[1] = (unsigned char)(payloadLen & 0xFF);
    memcpy(frame + 2, payload, (size_t)payloadLen);
    if (net_sendRaw(sock, proto, frame, totalLen) < 0) {
        return -1;
    }
    LOG_INFO(LOG_MOD_NET, "%s send framed OK: %d bytes (payload=%d)",
             (proto == NET_PROTO_SSL) ? "SSL" : "TCP", totalLen, payloadLen);
    return totalLen;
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

int net_recvFramedTcp(int sock, unsigned char *buf, int maxBuf) {
    return net_recv_framed_tcp(sock, buf, maxBuf);
}

static int net_recv_framed_ssl(unsigned char *buf, int maxBuf) {
    int r = ssl_Recv((char *)buf, maxBuf);
    if (r < 0) {
        LOG_ERR(LOG_MOD_SSL, "SSL recv framed failed: ret=%d", r);
    }
    return r;
}

int net_recvFramed(int sock, NetTransportProto proto, unsigned char *buf, int maxBuf) {
    return (proto == NET_PROTO_SSL)
        ? net_recv_framed_ssl(buf, maxBuf)
        : net_recv_framed_tcp(sock, buf, maxBuf);
}

/* ==========================================================================
 * 5. Transaction Send / Receive (Unified DRY Paths for LAN, HDLC & Wireless)
 * ========================================================================== */

int eth_send(Transaction *pti, int flag_ShowTitle) {
    Iso8583Message iso8583Message;
    unsigned char sendingBuffer[1024];
    unsigned char recievingBuffer[1024];
    NetTransportProto proto = terminalConfig_getSslStatus() ? NET_PROTO_SSL : NET_PROTO_TCP;
    int ret;
    int rxLen;

    LOG_DBG(LOG_MOD_NET, "eth_send() 1");
    iso8583Message_initialize(&iso8583Message, sendingBuffer, sizeof(sendingBuffer));
    if (iso8583Message_packMessage(&iso8583Message, pti) < 0) {
        LOG_DBG(LOG_MOD_NET, "eth_send() 3");
        return false;
    }

    if (flag_ShowTitle) {
        uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_SEND_DATA1, IDS_COM_SEND_DATA2);
    }
    if (net_sendFramed(_netSock, proto, sendingBuffer, iso8583Message.currentPosition) < 0) {
        pti->communicationError = COMM_ERR_SENDINGFAILED;
        net_saveSpecialTransaction(pti);
        return false;
    }

    pti->communicationError = COMM_ERR_RECEIVEERROR;
    net_saveSpecialTransaction(pti);
    transaction_saveInLastTransactionFile(pti);

    if (flag_ShowTitle) {
        uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_RECEIVING_DATA1, IDS_COM_RECEIVING_DATA2);
    }
    ret = net_recvFramed(_netSock, proto, recievingBuffer, sizeof(recievingBuffer));
    if (ret < 2) {
        pti->communicationError = (ret == -13) ? COMM_ERR_RECEIVETIMEOUT : COMM_ERR_RECEIVEERROR;
        return false;
    }

    pti->communicationError = 0;
    rxLen = (((int)recievingBuffer[0]) << 8) | (int)recievingBuffer[1];
    if (rxLen <= 0 || rxLen > 1000) {
        pti->communicationError = COMM_ERR_NOTIMPLEMENTED;
        return false;
    }

    iso8583Message_reset(&iso8583Message);
    memcpy(iso8583Message.data, recievingBuffer + 2, (size_t)rxLen);
    if (iso8583Message_unpackMessage(iso8583Message.data, rxLen, pti) < 0) {
        pti->communicationError = COMM_ERR_BADFORMAT;
        return false;
    }
    return true;
}

static int net_sendHdlc(Transaction *transaction, bool showUi) {
    Iso8583Message b;
    byte bBuff[512];
    byte bBuffRes[512];
    unsigned short uSize = sizeof(bBuffRes);

    iso8583Message_initialize(&b, bBuff, sizeof(bBuff));
    if (iso8583Message_packMessage(&b, transaction) < 0) {
        return false;
    }

    if (showUi) {
        uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_SEND_DATA1, IDS_COM_SEND_DATA2);
    }
    if (!mdm_send(bBuff, b.currentPosition)) {
        transaction->communicationError = COMM_ERR_SENDINGFAILED;
        net_saveSpecialTransaction(transaction);
        return false;
    }

    transaction->communicationError = COMM_ERR_RECEIVEERROR;
    net_saveSpecialTransaction(transaction);
    transaction_saveInLastTransactionFile(transaction);

    if (showUi) {
        uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_COM_RECEIVING_DATA1, IDS_COM_RECEIVING_DATA2);
    }
    if (!mdm_recv(bBuffRes, &uSize)) {
        transaction->communicationError = COMM_ERR_RECEIVEERROR;
        return false;
    }
    transaction->communicationError = 0;

    if (uSize > sizeof(bBuffRes)) {
        transaction->communicationError = COMM_ERR_NOTIMPLEMENTED;
        return false;
    }
    if (iso8583Message_unpackMessage(bBuffRes, uSize, transaction) < 0) {
        transaction->communicationError = COMM_ERR_BADFORMAT;
        return false;
    }
    return true;
}

int net_send(Transaction *transaction) {
    unsigned char connType = terminalConfig_getConnectionType();
    int nWidth = 0;
    int nHeight = 0;
    int gifNo;
    int ret = false;

    if (connType != CONNECTION_TYPE_GPRS &&
        connType != CONNECTION_TYPE_WIFI &&
        _netTempDial) {
        connType = CONNECTION_TYPE_HDLC;
    }

    ScrGetLcdSize(&nWidth, &nHeight);
    gifNo = display_gif_start(nWidth - 40, nHeight + 30, "waitting_green.gif");

    switch (connType) {
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        ret = wl_SendTransaction(transaction, true);
        break;
    case CONNECTION_TYPE_HDLC:
        ret = net_sendHdlc(transaction, true);
        break;
    case CONNECTION_TYPE_LAN:
        ret = eth_send(transaction, true);
        break;
    default:
        uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, IDS_CONNTYPE_UNKHOWN);
        display_gif_stop(gifNo);
        return false;
    }

    display_gif_stop(gifNo);
    if (isThisRecievingTransactionForThisSendingTransaction() == false) {
        return false;
    }
    return ret;
}

int net_send_inBackground(Transaction *pti) {
    unsigned char connType = terminalConfig_getConnectionType();

    if (connType != CONNECTION_TYPE_GPRS &&
        connType != CONNECTION_TYPE_WIFI &&
        _netTempDial) {
        connType = CONNECTION_TYPE_HDLC;
    }

    switch (connType) {
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        return wl_SendTransaction(pti, false);
    case CONNECTION_TYPE_HDLC:
        return net_sendHdlc(pti, false);
    case CONNECTION_TYPE_LAN:
        return eth_send(pti, false);
    default:
        return true;
    }
}

void net_disconnect(void) {
    unsigned char connType = _netTempDial
        ? CONNECTION_TYPE_HDLC
        : terminalConfig_getConnectionType();

    LOG_DBG(LOG_MOD_NET, "net_disconnect() 1");
    switch (connType) {
    case CONNECTION_TYPE_HDLC:
        LOG_DBG(LOG_MOD_NET, "net_disconnect() 2");
        OnHook();
        break;
    case CONNECTION_TYPE_GPRS:
    case CONNECTION_TYPE_WIFI:
        LOG_DBG(LOG_MOD_NET, "net_disconnect() 3");
        wl_Disconnect();
        break;
    case CONNECTION_TYPE_LAN:
        LOG_DBG(LOG_MOD_NET, "net_disconnect() 4");
        wl_Disconnect();
        break;
    default:
        break;
    }
    LOG_DBG(LOG_MOD_NET, "net_disconnect() 5");
}

void net_postDisconnect(void) {
    LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 1");
    if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC || _netTempDial) {
        LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 2");
        (void)ModemReset();
        LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 4");
        mdm_hangup();
        _netTempDial = 0;
    }
    LOG_DBG(LOG_MOD_NET, "net_postDisconnect() 5");
}

void net_postDisconnect_new(void) {
    (void)ModemReset();
    mdm_hangup();
    _netTempDial = 0;
}

void net_cleanup(void) {
    wl_Cleanup();
}

/* ==========================================================================
 * 6. PC-POS / ECR Helpers (Deduplicated)
 * ========================================================================== */

int net_ECR_pcposReset(void) {
    if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN) {
        NetCloseSocket(netSock);
        NetCloseSocket(newSocket);
        netSock = -1;
    }
    (void)ecr_CloseSerial((unsigned char)terminalConfig.uECRPort);
    if (ecr_OpenSerial((unsigned char)terminalConfig.uECRPort) != SUCCESSFULL) {
        return FAIL;
    }
    return SUCCESSFULL;
}

int net_ECR_pcposResetLan(void) {
    if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) {
        (void)ecr_CloseSerial((unsigned char)terminalConfig.uECRPort);
    }
    NetCloseSocket(netSock);
    NetCloseSocket(newSocket);
    netSock = -1;
    (void)ecr_LanInit();
    return SUCCESSFULL;
}

int net_SerialSendData(BYTE *i_pbyData, DWORD i_dwDataLen) {
    BYTE byRet;
    PortReset((char)terminalConfig.uECRPort);
    byRet = PortSends((char)terminalConfig.uECRPort, i_pbyData, (unsigned short)i_dwDataLen);
    if (byRet == SUCCESSFULL) {
        while (PortTxPoolCheck((char)terminalConfig.uECRPort) != 0) {
        }
        return SUCCESSFULL;
    }
    return FAIL;
}

static unsigned char net_resolveEcrPort(void) {
    switch (terminalConfig.uECRPort) {
    case COM1:    return 0;
    case COM2:    return 1;
    case COM_USB: return 11;
    default:      return 0;
    }
}

static int net_recvSerialBytes(unsigned char port, BYTE *dst, DWORD *outLen, DWORD maxLen) {
    unsigned char byRet = SUCCESSFULL;
    DWORD i;
    for (i = 0; i < maxLen; ++i) {
        byRet = PortRecv(port, dst + i, 1000);
    }
    *outLen = maxLen;
    return (byRet == SUCCESSFULL) ? SUCCESSFULL : FAIL;
}

int net_SerialReceiveData(BYTE *o_pbyData, DWORD *o_pdwDataLen, DWORD i_dwMaxDataLen) {
    if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) {
        return net_recvSerialBytes(net_resolveEcrPort(), o_pbyData, o_pdwDataLen, i_dwMaxDataLen);
    }
    if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN) {
        int byRet = 0;
        DWORD i;
        for (i = 0; i < i_dwMaxDataLen; ++i) {
            byRet = NetRecv(newSocket, o_pbyData + i, 1, 0);
        }
        *o_pdwDataLen = i_dwMaxDataLen;
        return (byRet > 0) ? SUCCESSFULL : FAIL;
    }
    if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_PAND ||
        terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_SAMAN ||
        terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_KICCC ||
        terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
        return net_recvSerialBytes(0, o_pbyData, o_pdwDataLen, i_dwMaxDataLen);
    }
    return SUCCESSFULL;
}

int net_ECR_ReceiveData_(BYTE *o_pbyData, DWORD *o_pdwDataLen, DWORD i_dwMaxDataLen) {
    return net_SerialReceiveData(o_pbyData, o_pdwDataLen, i_dwMaxDataLen);
}

int net_LanCheck(void) {
    if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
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

static hps_net_status_t pax_hps_net_init(void *ctx) {
    (void)ctx;
    return net_init() ? HPS_NET_OK : HPS_NET_ERR_IO;
}

static hps_net_status_t pax_hps_net_preconnect(bool allow_fallback, void *ctx) {
    (void)ctx;
    return net_preconnect(allow_fallback) ? HPS_NET_OK : HPS_NET_ERR_NOT_READY;
}

static hps_net_status_t pax_hps_net_open(const hps_net_endpoint_t *ep,
                                         hps_net_handle_t *out_handle,
                                         void *ctx) {
    NetTransportProto proto;
    bool bindLan;
    bool initSsl;
    int ret;
    (void)ctx;

    if (!ep || !out_handle) return HPS_NET_ERR_INVALID_ARG;
    proto   = (ep->proto == HPS_NET_PROTO_TLS) ? NET_PROTO_SSL : NET_PROTO_TCP;
    bindLan = ((ep->flags & HPS_NET_FLAG_BIND_IF) != 0u);
    initSsl = ((ep->flags & HPS_NET_FLAG_INIT_TLS) != 0u);

    ret = net_connectEndpoint(ep->host, ep->port, proto, bindLan, initSsl);
    if (ret != 0) {
        return (ret == -13) ? HPS_NET_ERR_TIMEOUT : HPS_NET_ERR_CONNECT;
    }
    *out_handle = (proto == NET_PROTO_SSL) ? (hps_net_handle_t)handleOfSslSocket : (hps_net_handle_t)_netSock;
    return HPS_NET_OK;
}

static void pax_hps_net_close(hps_net_handle_t handle, void *ctx) {
    (void)ctx;
    if (terminalConfig_getSslStatus() && handle == (hps_net_handle_t)handleOfSslSocket) {
        ssl_disconnect();
    } else if (handle >= 0) {
        NetCloseSocket((int)handle);
        if ((int)handle == _netSock) {
            _netSock = -1;
        }
    }
}

static int32_t pax_hps_net_send_some(hps_net_handle_t handle, const uint8_t *data, size_t len, void *ctx) {
    NetTransportProto proto = terminalConfig_getSslStatus() ? NET_PROTO_SSL : NET_PROTO_TCP;
    (void)ctx;
    if (proto == NET_PROTO_SSL) {
        return (int32_t)ssl_Send((char *)data, (int)len);
    }
    return (int32_t)NetSend((int)handle, (char *)data, (int)len, 0);
}

static int32_t pax_hps_net_recv_some(hps_net_handle_t handle, uint8_t *buf, size_t cap, void *ctx) {
    NetTransportProto proto = terminalConfig_getSslStatus() ? NET_PROTO_SSL : NET_PROTO_TCP;
    (void)ctx;
    if (proto == NET_PROTO_SSL) {
        return (int32_t)ssl_Recv((char *)buf, (int)cap);
    }
    return (int32_t)NetRecv((int)handle, (char *)buf, (int)cap, 0);
}

static void pax_hps_net_cleanup(void *ctx) {
    (void)ctx;
    net_cleanup();
}

static const hps_net_ops_t s_pax_hps_net_ops = {
    pax_hps_net_init,
    pax_hps_net_preconnect,
    pax_hps_net_open,
    pax_hps_net_close,
    pax_hps_net_send_some,
    pax_hps_net_recv_some,
    pax_hps_net_cleanup
};

const hps_net_ops_t *pal_pax_net_ops_get(void) {
    return &s_pax_hps_net_ops;
}

static int32_t net_if_init(void)                      { return (int32_t)net_init(); }
static int32_t net_if_preconnect(bool allow_fallback) { return (int32_t)net_preconnect(allow_fallback); }
static int32_t net_if_connect(void)                   { return (int32_t)net_connect(); }
static void    net_if_disconnect(void)                { net_disconnect(); }
static void    net_if_cleanup(void)                   { net_cleanup(); }

static int32_t net_if_connect_tcp(const char *ip, uint16_t port, bool bind_lan) {
    return (int32_t)net_connectTcp(ip, (unsigned short)port, bind_lan);
}
static int32_t net_if_connect_ssl(const char *ip, uint16_t port, bool init_ssl) {
    return (int32_t)net_connectSsl(ip, (unsigned short)port, init_ssl);
}
static int32_t net_if_connect_endpoint(const char *ip, uint16_t port, NetTransportProto proto,
                                       bool bind_lan, bool init_ssl) {
    return (int32_t)net_connectEndpoint(ip, (unsigned short)port, proto, bind_lan, init_ssl);
}
static int32_t net_if_send_raw(net_socket_t sock, NetTransportProto proto, const uint8_t *data, int32_t len) {
    return (int32_t)net_sendRaw((int)sock, proto, (const unsigned char *)data, (int)len);
}
static int32_t net_if_recv_raw(net_socket_t sock, NetTransportProto proto, uint8_t *buf, int32_t max_buf) {
    return (int32_t)net_recvRaw((int)sock, proto, (unsigned char *)buf, (int)max_buf);
}
static int32_t net_if_send_framed(net_socket_t sock, NetTransportProto proto, const uint8_t *payload, int32_t len) {
    return (int32_t)net_sendFramed((int)sock, proto, (const unsigned char *)payload, (int)len);
}
static int32_t net_if_recv_framed(net_socket_t sock, NetTransportProto proto, uint8_t *buf, int32_t max_buf) {
    return (int32_t)net_recvFramed((int)sock, proto, (unsigned char *)buf, (int)max_buf);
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
