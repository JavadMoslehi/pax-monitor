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
#include "hps/net/hps_net_handle.h"
#define HPS_NET_INVALID_HANDLE  ((hps_net_handle_t)-1)

#include "hps/net/hps_net_proto.h"

#include "hps/net/hps_net_media.h"

#include "hps/net/hps_net_frame.h"

#include "hps/net/hps_net_status.h"

/* Endpoint option flags (bitmask) */
#define HPS_NET_FLAG_NONE       ((uint32_t)0x00u)
#define HPS_NET_FLAG_BIND_IF    ((uint32_t)0x01u) /* bind socket to specific interface (e.g. LAN) */
#define HPS_NET_FLAG_INIT_TLS   ((uint32_t)0x02u) /* initialize TLS context before handshake */
#define HPS_NET_FLAG_NODELAY    ((uint32_t)0x04u) /* TCP_NODELAY */
#define HPS_NET_FLAG_KEEPALIVE  ((uint32_t)0x08u) /* SO_KEEPALIVE */

#include "hps/net/hps_net_endpoint.h"

#define HPS_NET_ENDPOINT_INIT(host_, port_, proto_, media_, conn_ms_, io_ms_, flags_) \
    { (host_), (port_), (proto_), (media_), (conn_ms_), (io_ms_), (flags_) }

/* Optional mutex hook for thread-safe multi-threaded stacks (NULL on single-threaded POS) */
#include "hps/net/hps_net_lock_fn.h"

/* ==========================================================================
 * 2. Platform-Independent Transport VTable (`hps_net_ops_t`)
 *    Every method receives `void *ctx` (zero hidden globals, 100% reentrant).
 * ========================================================================== */
#include "hps/net/hps_net_ops.h"

/* ==========================================================================
 * 3. Thread-Safe Network Channel (`hps_net_channel_t`)
 * ========================================================================== */
#include "hps/net/hps_net_channel.h"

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
