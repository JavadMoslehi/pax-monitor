#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hal/net/net_endpoint.h"

net_endpoint_t *net_endpoint_init(
    net_endpoint_t *self, const char *ip, uint16_t port, net_transport_proto proto,
    bool bind_lan_if, bool init_ssl)
{
    if (!self) return NULL;
    self->ip = ip;
    self->port = port;
    self->proto = proto;
    self->bind_lan_if = bind_lan_if;
    self->init_ssl = init_ssl;
    return self;
}

net_endpoint_t (net_endpoint_value)(
    const char * ip_, uint16_t port_, net_transport_proto proto_, bool bind_lan_if_,
    bool init_ssl_)
{
    net_endpoint_t result;
    (void)net_endpoint_init(&result, ip_, port_, proto_, bind_lan_if_, init_ssl_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef net_endpoint_make
net_endpoint_t (net_endpoint_make)(
    const char * ip_, uint16_t port_, net_transport_proto proto_, bool bind_lan_if_,
    bool init_ssl_)
{
    return net_endpoint_value(ip_, port_, proto_, bind_lan_if_, init_ssl_);
}

void net_endpoint_set_ip(net_endpoint_t *const self, const char * value)
{
    if (self) self->ip = value;
}

const char * net_endpoint_get_ip(const net_endpoint_t *const self)
{
    return self ? self->ip : (const char *)0;
}

void net_endpoint_set_port(net_endpoint_t *const self, uint16_t value)
{
    if (self) self->port = value;
}

uint16_t net_endpoint_get_port(const net_endpoint_t *const self)
{
    return self ? self->port : (uint16_t)0;
}

void net_endpoint_set_proto(net_endpoint_t *const self, net_transport_proto value)
{
    if (self) self->proto = value;
}

net_transport_proto net_endpoint_get_proto(const net_endpoint_t *const self)
{
    return self ? self->proto : (net_transport_proto)0;
}

void net_endpoint_set_bind_lan_if(net_endpoint_t *const self, bool value)
{
    if (self) self->bind_lan_if = value;
}

bool net_endpoint_get_bind_lan_if(const net_endpoint_t *const self)
{
    return self ? self->bind_lan_if : (bool)0;
}

void net_endpoint_set_init_ssl(net_endpoint_t *const self, bool value)
{
    if (self) self->init_ssl = value;
}

bool net_endpoint_get_init_ssl(const net_endpoint_t *const self)
{
    return self ? self->init_ssl : (bool)0;
}

net_endpoint_t *(net_endpoint_default)(net_endpoint_t *self)
{
    static const net_endpoint_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

net_endpoint_t *(net_endpoint_copy)(net_endpoint_t *self, const net_endpoint_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

net_endpoint_t *(net_endpoint_move)(net_endpoint_t *self, net_endpoint_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)net_endpoint_default(other);
    }
    return self;
}

void (net_endpoint_clear)(net_endpoint_t *self)
{
    (void)net_endpoint_default(self);
}

void (net_endpoint_swap)(net_endpoint_t *a, net_endpoint_t *b)
{
    net_endpoint_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (net_endpoint_is_valid)(const net_endpoint_t *self)
{
    return self != NULL && self->ip && self->ip[0] && self->port != 0u;
}

bool (net_endpoint_equals)(const net_endpoint_t *a, const net_endpoint_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return hps_object_text_equal(a->ip, b->ip) &&
           a->port == b->port &&
           a->proto == b->proto &&
           a->bind_lan_if == b->bind_lan_if &&
           a->init_ssl == b->init_ssl;
}

bool (net_endpoint_is_default)(const net_endpoint_t *self)
{
    static const net_endpoint_t empty = { 0 };
    return net_endpoint_equals(self, &empty);
}

uint8_t *(net_endpoint_to_string)(const net_endpoint_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "net_endpoint");
    hps_object_text_unsigned(&out, "port=", (uint64_t)self->port);
    hps_object_text_unsigned(&out, ", proto=", (uint64_t)self->proto);
    hps_object_text_unsigned(&out, ", bind_lan_if=", (uint64_t)self->bind_lan_if);
    hps_object_text_unsigned(&out, ", init_ssl=", (uint64_t)self->init_ssl);
    return hps_object_text_finish(&out);
}
