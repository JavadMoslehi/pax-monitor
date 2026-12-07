#ifndef HPS_NET_H
#define HPS_NET_H

/*
 * hps_net.h -- Portable, thread-safe, zero-heap Network Transport & Framing API.
 *
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, zero OS/SDK coupling.
 *             Reusable across embedded POS (PAX, Tianyu, Newland) and
 *             multi-threaded Linux/telecom stacks (e.g. Open5GS).
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ==========================================================================
 * 1. Core Network Types, Protocols, Media & Status Codes
 * ========================================================================== */
typedef int32_t hps_net_handle_t;
#define HPS_NET_INVALID_HANDLE  ((hps_net_handle_t)-1)

typedef enum hps_net_proto_e {
    HPS_NET_PROTO_TCP  = 0,
    HPS_NET_PROTO_TLS  = 1,
    HPS_NET_PROTO_SSL  = 1, /* alias for legacy POS code */
    HPS_NET_PROTO_UDP  = 2,
    HPS_NET_PROTO_SCTP = 3  /* e.g. 3GPP / Open5GS NGAP, S1AP, Diameter */
} hps_net_proto_t;

typedef enum hps_net_media_e {
    HPS_NET_MEDIA_ANY      = 0,
    HPS_NET_MEDIA_ETH      = 1,
    HPS_NET_MEDIA_WIFI     = 2,
    HPS_NET_MEDIA_CELLULAR = 3,
    HPS_NET_MEDIA_MODEM    = 4
} hps_net_media_t;

typedef enum hps_net_frame_e {
    HPS_NET_FRAME_NONE   = 0, /* raw stream */
    HPS_NET_FRAME_U16_BE = 1, /* 2-byte big-endian length prefix (ISO-8583) */
    HPS_NET_FRAME_U32_BE = 2  /* 4-byte big-endian length prefix */
} hps_net_frame_t;

typedef enum hps_net_status_e {
    HPS_NET_OK              = 0,
    HPS_NET_ERR_INVALID_ARG = -1,
    HPS_NET_ERR_OVERFLOW    = -2,
    HPS_NET_ERR_NOT_READY   = -3,
    HPS_NET_ERR_CONNECT     = -4,
    HPS_NET_ERR_TIMEOUT     = -5,
    HPS_NET_ERR_CLOSED      = -6,
    HPS_NET_ERR_IO          = -7,
    HPS_NET_ERR_PROTO       = -8,
    HPS_NET_ERR_UNSUPPORTED = -9
} hps_net_status_t;

/* Endpoint option flags (bitmask) */
#define HPS_NET_FLAG_NONE       ((uint32_t)0x00u)
#define HPS_NET_FLAG_BIND_IF    ((uint32_t)0x01u) /* bind socket to specific interface (e.g. LAN) */
#define HPS_NET_FLAG_INIT_TLS   ((uint32_t)0x02u) /* initialize TLS context before handshake */
#define HPS_NET_FLAG_NODELAY    ((uint32_t)0x04u) /* TCP_NODELAY */
#define HPS_NET_FLAG_KEEPALIVE  ((uint32_t)0x08u) /* SO_KEEPALIVE */

typedef struct hps_net_endpoint_s {
    const char      *host;
    uint16_t         port;
    hps_net_proto_t  proto;
    hps_net_media_t  media;
    uint32_t         connect_timeout_ms;
    uint32_t         io_timeout_ms;
    uint32_t         flags;
} hps_net_endpoint_t;

#define HPS_NET_ENDPOINT_INIT(host_, port_, proto_, media_, conn_ms_, io_ms_, flags_) \
    { (host_), (port_), (proto_), (media_), (conn_ms_), (io_ms_), (flags_) }

/* Optional mutex hook for thread-safe multi-threaded stacks (NULL on single-threaded POS) */
typedef void (*hps_net_lock_fn)(bool lock, void *lock_ctx);

/* ==========================================================================
 * 2. Platform-Independent Transport VTable (`hps_net_ops_t`)
 *    Every method receives `void *ctx` (zero hidden globals, 100% reentrant).
 * ========================================================================== */
typedef struct hps_net_ops_s {
    hps_net_status_t (*init)(void *ctx);
    hps_net_status_t (*preconnect)(bool allow_fallback, void *ctx);
    hps_net_status_t (*open)(const hps_net_endpoint_t *ep, hps_net_handle_t *out_handle, void *ctx);
    void             (*close)(hps_net_handle_t handle, void *ctx);
    int32_t          (*send_some)(hps_net_handle_t handle, const uint8_t *data, size_t len, void *ctx);
    int32_t          (*recv_some)(hps_net_handle_t handle, uint8_t *buf, size_t cap, void *ctx);
    void             (*cleanup)(void *ctx);
} hps_net_ops_t;

/* ==========================================================================
 * 3. Thread-Safe Network Channel (`hps_net_channel_t`)
 * ========================================================================== */
typedef struct hps_net_channel_s {
    const hps_net_ops_t *ops;
    void                *ops_ctx;
    hps_net_lock_fn      lock;
    void                *lock_ctx;
    hps_net_handle_t     handle;
    hps_net_endpoint_t   endpoint;
} hps_net_channel_t;

/* Endpoint & IPv4 validation helpers (freestanding, zero libc atoi) */
bool             hps_net_endpoint_is_valid(const hps_net_endpoint_t *ep);
hps_net_status_t hps_net_ipv4_parse(const char *ip_str, uint8_t out_octets[4]);

/* Channel lifecycle */
void             hps_net_channel_init(hps_net_channel_t *ch,
                                      const hps_net_ops_t *ops,
                                      void *ops_ctx,
                                      hps_net_lock_fn lock,
                                      void *lock_ctx);
hps_net_status_t hps_net_channel_connect(hps_net_channel_t *ch, const hps_net_endpoint_t *ep);
void             hps_net_channel_close(hps_net_channel_t *ch);

/* Reliable stream & length-framed I/O (handles partial send/recv safely) */
hps_net_status_t hps_net_send_all(hps_net_channel_t *ch, const uint8_t *data, size_t len);
hps_net_status_t hps_net_recv_exact(hps_net_channel_t *ch, uint8_t *buf, size_t len);

hps_net_status_t hps_net_send_framed(hps_net_channel_t *ch,
                                     hps_net_frame_t framing,
                                     const uint8_t *payload,
                                     size_t payload_len);

/* Receives a framed packet. If `include_header` is true, keeps the 2/4-byte header in `buf`. */
hps_net_status_t hps_net_recv_framed(hps_net_channel_t *ch,
                                     hps_net_frame_t framing,
                                     bool include_header,
                                     uint8_t *buf,
                                     size_t buf_cap,
                                     size_t *out_len);

/* Atomic lock-guarded request/response over a channel */
hps_net_status_t hps_net_transact_framed(hps_net_channel_t *ch,
                                         hps_net_frame_t framing,
                                         const uint8_t *tx_payload,
                                         size_t tx_len,
                                         uint8_t *rx_buf,
                                         size_t rx_cap,
                                         size_t *out_rx_len);

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_H */
