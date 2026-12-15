#include "hps/container/hps_fixed_vec.h"
#include "hps/net/hps_net.h"
#include "hps/memory/hps_memory.h"
static void hps_net_lock_acquire(const hps_net_channel_t *ch) {
    if (ch && ch->lock) {
        ch->lock(true, ch->lock_ctx);
    }
}

static void hps_net_lock_release(const hps_net_channel_t *ch) {
    if (ch && ch->lock) {
        ch->lock(false, ch->lock_ctx);
    }
}

bool hps_net_endpoint_is_valid(const hps_net_endpoint_t *ep) {
    return (ep != (const hps_net_endpoint_t *)0) &&
           (ep->host != (const char *)0) &&
           (ep->host[0] != '\0') &&
           (ep->port != 0u);
}

hps_net_status_t hps_net_ipv4_parse(const char *ip_str, uint8_t out_octets[4]) {
    size_t idx = 0u;
    size_t part;
    if (!ip_str || !out_octets) return HPS_NET_ERR_INVALID_ARG;

    for (part = 0u; part < 4u; ++part) {
        uint32_t val = 0u;
        size_t digits = 0u;
        while (ip_str[idx] >= '0' && ip_str[idx] <= '9') {
            val = (val * 10u) + (uint32_t)(ip_str[idx] - '0');
            if (val > 255u) return HPS_NET_ERR_INVALID_ARG;
            ++digits;
            ++idx;
        }
        if (digits == 0u) return HPS_NET_ERR_INVALID_ARG;
        out_octets[part] = (uint8_t)val;
        if (part < 3u) {
            if (ip_str[idx] != '.') return HPS_NET_ERR_INVALID_ARG;
            ++idx;
        }
    }
    return (ip_str[idx] == '\0') ? HPS_NET_OK : HPS_NET_ERR_INVALID_ARG;
}

void hps_net_channel_init(hps_net_channel_t *ch,
                          const hps_net_ops_t *ops,
                          void *ops_ctx,
                          hps_net_lock_fn lock,
                          void *lock_ctx) {
    if (!ch) return;
    hps_zero_obj(*ch);
    ch->ops      = ops;
    ch->ops_ctx  = ops_ctx;
    ch->lock     = lock;
    ch->lock_ctx = lock_ctx;
    ch->handle   = HPS_NET_INVALID_HANDLE;
}

hps_net_status_t hps_net_channel_connect(hps_net_channel_t *ch, const hps_net_endpoint_t *ep) {
    hps_net_status_t st;
    hps_net_handle_t h = HPS_NET_INVALID_HANDLE;

    if (!ch || !ch->ops || !ch->ops->open || !hps_net_endpoint_is_valid(ep)) {
        return HPS_NET_ERR_INVALID_ARG;
    }

    hps_net_lock_acquire(ch);
    if (ch->handle != HPS_NET_INVALID_HANDLE && ch->ops->close) {
        ch->ops->close(ch->handle, ch->ops_ctx);
        ch->handle = HPS_NET_INVALID_HANDLE;
    }
    st = ch->ops->open(ep, &h, ch->ops_ctx);
    if (st == HPS_NET_OK) {
        ch->handle   = h;
        ch->endpoint = *ep;
    }
    hps_net_lock_release(ch);
    return st;
}

void hps_net_channel_close(hps_net_channel_t *ch) {
    if (!ch || !ch->ops) return;
    hps_net_lock_acquire(ch);
    if (ch->handle != HPS_NET_INVALID_HANDLE && ch->ops->close) {
        ch->ops->close(ch->handle, ch->ops_ctx);
    }
    ch->handle = HPS_NET_INVALID_HANDLE;
    hps_net_lock_release(ch);
}

static hps_net_status_t hps_net_send_all_unlocked(hps_net_channel_t *ch,
                                                  const uint8_t *data,
                                                  size_t len) {
    size_t sent = 0u;
    if (!ch || !ch->ops || !ch->ops->send_some || !data || len == 0u) {
        return HPS_NET_ERR_INVALID_ARG;
    }
    if (ch->handle == HPS_NET_INVALID_HANDLE) {
        return HPS_NET_ERR_NOT_READY;
    }
    while (sent < len) {
        int32_t r = ch->ops->send_some(ch->handle, data + sent, len - sent, ch->ops_ctx);
        if (r < 0) return HPS_NET_ERR_IO;
        if (r == 0) return HPS_NET_ERR_CLOSED;
        sent += (size_t)r;
    }
    return HPS_NET_OK;
}

static hps_net_status_t hps_net_recv_exact_unlocked(hps_net_channel_t *ch,
                                                    uint8_t *buf,
                                                    size_t len) {
    size_t got = 0u;
    if (!ch || !ch->ops || !ch->ops->recv_some || !buf) {
        return HPS_NET_ERR_INVALID_ARG;
    }
    if (ch->handle == HPS_NET_INVALID_HANDLE) {
        return HPS_NET_ERR_NOT_READY;
    }
    while (got < len) {
        int32_t r = ch->ops->recv_some(ch->handle, buf + got, len - got, ch->ops_ctx);
        if (r == -13) return HPS_NET_ERR_TIMEOUT;
        if (r < 0)    return HPS_NET_ERR_IO;
        if (r == 0)   return HPS_NET_ERR_CLOSED;
        got += (size_t)r;
    }
    return HPS_NET_OK;
}

hps_net_status_t hps_net_send_all(hps_net_channel_t *ch, const uint8_t *data, size_t len) {
    hps_net_status_t st;
    if (!ch) return HPS_NET_ERR_INVALID_ARG;
    hps_net_lock_acquire(ch);
    st = hps_net_send_all_unlocked(ch, data, len);
    hps_net_lock_release(ch);
    return st;
}

hps_net_status_t hps_net_recv_exact(hps_net_channel_t *ch, uint8_t *buf, size_t len) {
    hps_net_status_t st;
    if (!ch) return HPS_NET_ERR_INVALID_ARG;
    hps_net_lock_acquire(ch);
    st = hps_net_recv_exact_unlocked(ch, buf, len);
    hps_net_lock_release(ch);
    return st;
}

static hps_net_status_t hps_net_send_framed_unlocked(hps_net_channel_t *ch,
                                                     hps_net_frame_t framing,
                                                     const uint8_t *payload,
                                                     size_t payload_len) {
    hps_vec_storage(hdr, uint8_t, 4);
    size_t hdr_len = 0u;
    hps_net_status_t st;

    if (!payload || payload_len == 0u) return HPS_NET_ERR_INVALID_ARG;

    if (framing == HPS_NET_FRAME_U16_BE) {
        if (payload_len > 0xFFFFu) return HPS_NET_ERR_OVERFLOW;
        hdr[0] = (uint8_t)((payload_len >> 8) & 0xFFu);
        hdr[1] = (uint8_t)(payload_len & 0xFFu);
        hdr_len = 2u;
    } else if (framing == HPS_NET_FRAME_U32_BE) {
        hdr[0] = (uint8_t)((payload_len >> 24) & 0xFFu);
        hdr[1] = (uint8_t)((payload_len >> 16) & 0xFFu);
        hdr[2] = (uint8_t)((payload_len >> 8)  & 0xFFu);
        hdr[3] = (uint8_t)(payload_len & 0xFFu);
        hdr_len = 4u;
    }

    if (hdr_len > 0u) {
        st = hps_net_send_all_unlocked(ch, hdr, hdr_len);
        if (st != HPS_NET_OK) return st;
    }
    return hps_net_send_all_unlocked(ch, payload, payload_len);
}

static hps_net_status_t hps_net_recv_framed_unlocked(hps_net_channel_t *ch,
                                                     hps_net_frame_t framing,
                                                     bool include_header,
                                                     uint8_t *buf,
                                                     size_t buf_cap,
                                                     size_t *out_len) {
    hps_vec_storage(hdr, uint8_t, 4);
    size_t hdr_len = 0u;
    size_t payload_len = 0u;
    size_t offset = 0u;
    hps_net_status_t st;

    if (!ch || !ch->ops || !ch->ops->recv_some || !buf || buf_cap == 0u) {
        return HPS_NET_ERR_INVALID_ARG;
    }
    if (ch->handle == HPS_NET_INVALID_HANDLE) {
        return HPS_NET_ERR_NOT_READY;
    }

    if (framing == HPS_NET_FRAME_NONE) {
        int32_t r = ch->ops->recv_some(ch->handle, buf, buf_cap, ch->ops_ctx);
        if (r == -13) return HPS_NET_ERR_TIMEOUT;
        if (r < 0)    return HPS_NET_ERR_IO;
        if (r == 0)   return HPS_NET_ERR_CLOSED;
        if (out_len) *out_len = (size_t)r;
        return HPS_NET_OK;
    }

    hdr_len = (framing == HPS_NET_FRAME_U16_BE) ? 2u : 4u;
    st = hps_net_recv_exact_unlocked(ch, hdr, hdr_len);
    if (st != HPS_NET_OK) return st;

    if (framing == HPS_NET_FRAME_U16_BE) {
        payload_len = (((size_t)hdr[0]) << 8) | (size_t)hdr[1];
    } else {
        payload_len = (((size_t)hdr[0]) << 24) | (((size_t)hdr[1]) << 16) |
                      (((size_t)hdr[2]) << 8)  | (size_t)hdr[3];
    }

    if (payload_len == 0u) return HPS_NET_ERR_PROTO;

    if (include_header) {
        if (payload_len > buf_cap || (payload_len + hdr_len) > buf_cap) {
            return HPS_NET_ERR_OVERFLOW;
        }
        hps_memcpy(buf, hdr, hdr_len);
        offset = hdr_len;
    } else {
        if (payload_len > buf_cap) {
            return HPS_NET_ERR_OVERFLOW;
        }
    }

    st = hps_net_recv_exact_unlocked(ch, buf + offset, payload_len);
    if (st != HPS_NET_OK) return st;

    if (out_len) *out_len = offset + payload_len;
    return HPS_NET_OK;
}

hps_net_status_t hps_net_send_framed(hps_net_channel_t *ch,
                                     hps_net_frame_t framing,
                                     const uint8_t *payload,
                                     size_t payload_len) {
    hps_net_status_t st;
    if (!ch) return HPS_NET_ERR_INVALID_ARG;
    hps_net_lock_acquire(ch);
    st = hps_net_send_framed_unlocked(ch, framing, payload, payload_len);
    hps_net_lock_release(ch);
    return st;
}

hps_net_status_t hps_net_recv_framed(hps_net_channel_t *ch,
                                     hps_net_frame_t framing,
                                     bool include_header,
                                     uint8_t *buf,
                                     size_t buf_cap,
                                     size_t *out_len) {
    hps_net_status_t st;
    if (!ch) return HPS_NET_ERR_INVALID_ARG;
    hps_net_lock_acquire(ch);
    st = hps_net_recv_framed_unlocked(ch, framing, include_header, buf, buf_cap, out_len);
    hps_net_lock_release(ch);
    return st;
}

hps_net_status_t hps_net_transact_framed(hps_net_channel_t *ch,
                                         hps_net_frame_t framing,
                                         const uint8_t *tx_payload,
                                         size_t tx_len,
                                         uint8_t *rx_buf,
                                         size_t rx_cap,
                                         size_t *out_rx_len) {
    hps_net_status_t st;
    if (!ch) return HPS_NET_ERR_INVALID_ARG;
    hps_net_lock_acquire(ch);
    st = hps_net_send_framed_unlocked(ch, framing, tx_payload, tx_len);
    if (st == HPS_NET_OK) {
        st = hps_net_recv_framed_unlocked(ch, framing, false, rx_buf, rx_cap, out_rx_len);
    }
    hps_net_lock_release(ch);
    return st;
}
