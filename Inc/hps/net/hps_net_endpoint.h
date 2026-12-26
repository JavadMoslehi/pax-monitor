#ifndef HPS_NET_HPS_NET_ENDPOINT_H
#define HPS_NET_HPS_NET_ENDPOINT_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/net/hps_net_proto.h"
#include "hps/net/hps_net_media.h"

#ifdef __cplusplus
extern "C" {
#endif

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

/* Returns self or NULL. Input strings remain owned by the caller. */
hps_net_endpoint_t *hps_net_endpoint_init(
    hps_net_endpoint_t *self, const char *host, uint16_t port, hps_net_proto_t proto,
    hps_net_media_t media, uint32_t connect_timeout_ms, uint32_t io_timeout_ms,
    uint32_t flags);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_net_endpoint_t *(hps_net_endpoint_default)(hps_net_endpoint_t *self);
hps_net_endpoint_t *(hps_net_endpoint_copy)(hps_net_endpoint_t *self, const hps_net_endpoint_t *other);
hps_net_endpoint_t *(hps_net_endpoint_move)(hps_net_endpoint_t *self, hps_net_endpoint_t *other);
void (hps_net_endpoint_clear)(hps_net_endpoint_t *self);
void (hps_net_endpoint_swap)(hps_net_endpoint_t *a, hps_net_endpoint_t *b);
bool (hps_net_endpoint_is_valid)(const hps_net_endpoint_t *self);
bool (hps_net_endpoint_equals)(const hps_net_endpoint_t *a, const hps_net_endpoint_t *b);
bool (hps_net_endpoint_is_default)(const hps_net_endpoint_t *self);
uint8_t *(hps_net_endpoint_to_string)(const hps_net_endpoint_t *self, uint8_t *buffer, size_t capacity);

hps_net_endpoint_t (hps_net_endpoint_value)(
    const char * host_, uint16_t port_, hps_net_proto_t proto_, hps_net_media_t media_,
    uint32_t connect_timeout_ms_, uint32_t io_timeout_ms_, uint32_t flags_);
hps_net_endpoint_t (hps_net_endpoint_make)(
    const char * host_, uint16_t port_, hps_net_proto_t proto_, hps_net_media_t media_,
    uint32_t connect_timeout_ms_, uint32_t io_timeout_ms_, uint32_t flags_);

#if HPS_C_IS_C99
#define hps_net_endpoint_make(host_, port_, proto_, media_, connect_timeout_ms_, io_timeout_ms_, \
    flags_) \
    HPS_LVALUE(hps_net_endpoint_t, \
    .host = (host_), .port = (port_), .proto = (proto_), .media = (media_), \
    .connect_timeout_ms = (connect_timeout_ms_), .io_timeout_ms = (io_timeout_ms_), \
    .flags = (flags_))
#else
#define hps_net_endpoint_make hps_net_endpoint_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void hps_net_endpoint_set_host(hps_net_endpoint_t *const self, const char * value);
const char * hps_net_endpoint_get_host(const hps_net_endpoint_t *const self);
void hps_net_endpoint_set_port(hps_net_endpoint_t *const self, uint16_t value);
uint16_t hps_net_endpoint_get_port(const hps_net_endpoint_t *const self);
void hps_net_endpoint_set_proto(hps_net_endpoint_t *const self, hps_net_proto_t value);
hps_net_proto_t hps_net_endpoint_get_proto(const hps_net_endpoint_t *const self);
void hps_net_endpoint_set_media(hps_net_endpoint_t *const self, hps_net_media_t value);
hps_net_media_t hps_net_endpoint_get_media(const hps_net_endpoint_t *const self);
void hps_net_endpoint_set_connect_timeout_ms(hps_net_endpoint_t *const self, uint32_t value);
uint32_t hps_net_endpoint_get_connect_timeout_ms(const hps_net_endpoint_t *const self);
void hps_net_endpoint_set_io_timeout_ms(hps_net_endpoint_t *const self, uint32_t value);
uint32_t hps_net_endpoint_get_io_timeout_ms(const hps_net_endpoint_t *const self);
void hps_net_endpoint_set_flags(hps_net_endpoint_t *const self, uint32_t value);
uint32_t hps_net_endpoint_get_flags(const hps_net_endpoint_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_NET_HPS_NET_ENDPOINT_H */
