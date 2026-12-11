#ifndef HAL_NETWORK_OPS_H
#define HAL_NETWORK_OPS_H

#include "hal/net/net_transport_proto.h"
#include "hal/net/net_socket.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct network_ops_s {
    int32_t (*init)(void);
    int32_t (*preconnect)(bool allow_fallback);
    int32_t (*connect)(void);
    void    (*disconnect)(void);
    void    (*cleanup)(void);

    int32_t (*connect_tcp)(const char *ip, uint16_t port, bool bind_lan);
    int32_t (*connect_ssl)(const char *ip, uint16_t port, bool init_ssl);
    int32_t (*connect_endpoint)(const char *ip, uint16_t port, net_transport_proto proto,
                                bool bind_lan, bool init_ssl);

    int32_t (*send_raw)(net_socket_t sock, net_transport_proto proto, const uint8_t *data, int32_t len);
    int32_t (*recv_raw)(net_socket_t sock, net_transport_proto proto, uint8_t *buf, int32_t max_buf);
    int32_t (*send_framed)(net_socket_t sock, net_transport_proto proto, const uint8_t *payload, int32_t len);
    int32_t (*recv_framed)(net_socket_t sock, net_transport_proto proto, uint8_t *buf, int32_t max_buf);
} network_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* HAL_NETWORK_OPS_H */
