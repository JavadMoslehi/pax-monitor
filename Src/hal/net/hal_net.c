#include "hal/net/hal_net.h"
#include "hal/net/hal_network_io.h"
#include "hal/platform/hal_settings.h"
#include "hps/container/hps_fixed_vec.h"
#include "hps/memory/hps_memory.h"
#include "pal/device/pal_timer.h"
#include "diagnostics/debug.h"

int net_send_raw(int sock, net_transport_proto proto, const unsigned char* data, int len) {
    int sent = 0;
    if (!data || len <= 0) return -1;
    if (proto == NET_PROTO_SSL) {
        int r = ssl_send((char*)data, len);
        if (r < 0) {
            LOG_ERR(LOG_MOD_SSL, "ssl_Send failed: ret=%d len=%d", r, len);
            return r;
        }
        return len;
    }
    while (sent < len) {
        const bool cellular = hal_settings.cellular();
        const uint32_t started = cellular ? pal_timer_get_count() : 0u;
        int r = hal_network_io.socket_send(sock, (char*)(data + sent), len - sent, 0);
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

int net_recv_raw(int sock, net_transport_proto proto, unsigned char* buf, int maxBuf) {
    if (!buf || maxBuf <= 0) return -1;
    if (proto == NET_PROTO_SSL) {
        return ssl_recv((char*)buf, maxBuf);
    }
    return hal_network_io.socket_receive(sock, (char*)buf, maxBuf, 0);
}

int net_send_framed(int sock, net_transport_proto proto, const unsigned char* payload, int payloadLen) {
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
    LOG_INFO(LOG_MOD_NET, "%s send framed OK: %d bytes (payload=%d)",
        (proto == NET_PROTO_SSL) ? "SSL" : "TCP", total_len, payloadLen);
    return total_len;
}

int net_recv_framed_tcp(int sock, unsigned char* buf, int maxBuf) {
    int got = 0;
    int r;
    int expected;

    if (!buf || maxBuf < 3) return -1;
    while (got < 2) {
        const bool cellular = hal_settings.cellular();
        const uint32_t started = cellular ? pal_timer_get_count() : 0u;
        r = hal_network_io.socket_receive(sock, (char*)(buf + got), 2 - got, 0);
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
        const bool cellular = hal_settings.cellular();
        const uint32_t started = cellular ? pal_timer_get_count() : 0u;
        r = hal_network_io.socket_receive(sock, (char*)(buf + got), (expected + 2) - got, 0);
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


static int net_recv_framed_ssl(unsigned char* buf, int maxBuf) {
    int r = ssl_recv((char*)buf, maxBuf);
    if (r < 0) {
        LOG_ERR(LOG_MOD_SSL, "SSL recv framed failed: ret=%d", r);
    }
    return r;
}

int net_recv_framed(int sock, net_transport_proto proto, unsigned char* buf, int maxBuf) {
    return (proto == NET_PROTO_SSL)
        ? net_recv_framed_ssl(buf, maxBuf)
        : net_recv_framed_tcp(sock, buf, maxBuf);
}
