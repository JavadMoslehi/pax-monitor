#ifndef HAL_NET_ENDPOINT_H
#define HAL_NET_ENDPOINT_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hal/net/net_transport_proto.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct net_endpoint_s {
    const char       *ip;
    uint16_t          port;
    net_transport_proto proto;
    bool              bind_lan_if;
    bool              init_ssl;
} net_endpoint_t;

#define NET_ENDPOINT_INIT(ipcstr_, portval_, proto_, bind_lan_if_, init_ssl_) \
    { (ipcstr_), (portval_), (proto_), (bind_lan_if_), (init_ssl_) }

/* Returns self or NULL. Input strings remain owned by the caller. */
net_endpoint_t *net_endpoint_init(
    net_endpoint_t *self, const char *ip, uint16_t port, net_transport_proto proto,
    bool bind_lan_if, bool init_ssl);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
net_endpoint_t *(net_endpoint_default)(net_endpoint_t *self);
net_endpoint_t *(net_endpoint_copy)(net_endpoint_t *self, const net_endpoint_t *other);
net_endpoint_t *(net_endpoint_move)(net_endpoint_t *self, net_endpoint_t *other);
void (net_endpoint_clear)(net_endpoint_t *self);
void (net_endpoint_swap)(net_endpoint_t *a, net_endpoint_t *b);
bool (net_endpoint_is_valid)(const net_endpoint_t *self);
bool (net_endpoint_equals)(const net_endpoint_t *a, const net_endpoint_t *b);
bool (net_endpoint_is_default)(const net_endpoint_t *self);
uint8_t *(net_endpoint_to_string)(const net_endpoint_t *self, uint8_t *buffer, size_t capacity);

net_endpoint_t (net_endpoint_value)(
    const char * ip_, uint16_t port_, net_transport_proto proto_, bool bind_lan_if_,
    bool init_ssl_);
net_endpoint_t (net_endpoint_make)(
    const char * ip_, uint16_t port_, net_transport_proto proto_, bool bind_lan_if_,
    bool init_ssl_);

#if HPS_C_IS_C99
#define net_endpoint_make(ip_, port_, proto_, bind_lan_if_, init_ssl_) \
    HPS_LVALUE(net_endpoint_t, \
    .ip = (ip_), .port = (port_), .proto = (proto_), .bind_lan_if = (bind_lan_if_), \
    .init_ssl = (init_ssl_))
#else
#define net_endpoint_make net_endpoint_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void net_endpoint_set_ip(net_endpoint_t *const self, const char * value);
const char * net_endpoint_get_ip(const net_endpoint_t *const self);
void net_endpoint_set_port(net_endpoint_t *const self, uint16_t value);
uint16_t net_endpoint_get_port(const net_endpoint_t *const self);
void net_endpoint_set_proto(net_endpoint_t *const self, net_transport_proto value);
net_transport_proto net_endpoint_get_proto(const net_endpoint_t *const self);
void net_endpoint_set_bind_lan_if(net_endpoint_t *const self, bool value);
bool net_endpoint_get_bind_lan_if(const net_endpoint_t *const self);
void net_endpoint_set_init_ssl(net_endpoint_t *const self, bool value);
bool net_endpoint_get_init_ssl(const net_endpoint_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HAL_NET_ENDPOINT_H */
