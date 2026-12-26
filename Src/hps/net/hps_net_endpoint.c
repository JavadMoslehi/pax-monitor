#include "hps/base/hps_object_text.h"
#include "hps/base/hps_stddef.h"
#include "hps/net/hps_net_endpoint.h"

hps_net_endpoint_t *hps_net_endpoint_init(
    hps_net_endpoint_t *self, const char *host, uint16_t port, hps_net_proto_t proto,
    hps_net_media_t media, uint32_t connect_timeout_ms, uint32_t io_timeout_ms,
    uint32_t flags)
{
    if (!self) return NULL;
    self->host = host;
    self->port = port;
    self->proto = proto;
    self->media = media;
    self->connect_timeout_ms = connect_timeout_ms;
    self->io_timeout_ms = io_timeout_ms;
    self->flags = flags;
    return self;
}

hps_net_endpoint_t (hps_net_endpoint_value)(
    const char * host_, uint16_t port_, hps_net_proto_t proto_, hps_net_media_t media_,
    uint32_t connect_timeout_ms_, uint32_t io_timeout_ms_, uint32_t flags_)
{
    hps_net_endpoint_t result;
    (void)hps_net_endpoint_init(&result, host_, port_, proto_, media_, connect_timeout_ms_,
        io_timeout_ms_, flags_);
    return result;
}

/* Keep the existing link symbol and addressable function. */
#undef hps_net_endpoint_make
hps_net_endpoint_t (hps_net_endpoint_make)(
    const char * host_, uint16_t port_, hps_net_proto_t proto_, hps_net_media_t media_,
    uint32_t connect_timeout_ms_, uint32_t io_timeout_ms_, uint32_t flags_)
{
    return hps_net_endpoint_value(host_, port_, proto_, media_, connect_timeout_ms_, io_timeout_ms_,
        flags_);
}

void hps_net_endpoint_set_host(hps_net_endpoint_t *const self, const char * value)
{
    if (self) self->host = value;
}

const char * hps_net_endpoint_get_host(const hps_net_endpoint_t *const self)
{
    return self ? self->host : (const char *)0;
}

void hps_net_endpoint_set_port(hps_net_endpoint_t *const self, uint16_t value)
{
    if (self) self->port = value;
}

uint16_t hps_net_endpoint_get_port(const hps_net_endpoint_t *const self)
{
    return self ? self->port : (uint16_t)0;
}

void hps_net_endpoint_set_proto(hps_net_endpoint_t *const self, hps_net_proto_t value)
{
    if (self) self->proto = value;
}

hps_net_proto_t hps_net_endpoint_get_proto(const hps_net_endpoint_t *const self)
{
    return self ? self->proto : (hps_net_proto_t)0;
}

void hps_net_endpoint_set_media(hps_net_endpoint_t *const self, hps_net_media_t value)
{
    if (self) self->media = value;
}

hps_net_media_t hps_net_endpoint_get_media(const hps_net_endpoint_t *const self)
{
    return self ? self->media : (hps_net_media_t)0;
}

void hps_net_endpoint_set_connect_timeout_ms(hps_net_endpoint_t *const self, uint32_t value)
{
    if (self) self->connect_timeout_ms = value;
}

uint32_t hps_net_endpoint_get_connect_timeout_ms(const hps_net_endpoint_t *const self)
{
    return self ? self->connect_timeout_ms : (uint32_t)0;
}

void hps_net_endpoint_set_io_timeout_ms(hps_net_endpoint_t *const self, uint32_t value)
{
    if (self) self->io_timeout_ms = value;
}

uint32_t hps_net_endpoint_get_io_timeout_ms(const hps_net_endpoint_t *const self)
{
    return self ? self->io_timeout_ms : (uint32_t)0;
}

void hps_net_endpoint_set_flags(hps_net_endpoint_t *const self, uint32_t value)
{
    if (self) self->flags = value;
}

uint32_t hps_net_endpoint_get_flags(const hps_net_endpoint_t *const self)
{
    return self ? self->flags : (uint32_t)0;
}

hps_net_endpoint_t *(hps_net_endpoint_default)(hps_net_endpoint_t *self)
{
    static const hps_net_endpoint_t empty = { 0 };
    if (self) *self = empty;
    return self;
}

hps_net_endpoint_t *(hps_net_endpoint_copy)(hps_net_endpoint_t *self, const hps_net_endpoint_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) *self = *other;
    return self;
}

hps_net_endpoint_t *(hps_net_endpoint_move)(hps_net_endpoint_t *self, hps_net_endpoint_t *other)
{
    if (!self || !other) return NULL;
    if (self != other) {
        *self = *other;
        (void)hps_net_endpoint_default(other);
    }
    return self;
}

void (hps_net_endpoint_clear)(hps_net_endpoint_t *self)
{
    (void)hps_net_endpoint_default(self);
}

void (hps_net_endpoint_swap)(hps_net_endpoint_t *a, hps_net_endpoint_t *b)
{
    hps_net_endpoint_t temp;
    if (!a || !b || a == b) return;
    temp = *a;
    *a = *b;
    *b = temp;
}

bool (hps_net_endpoint_equals)(const hps_net_endpoint_t *a, const hps_net_endpoint_t *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    return hps_object_text_equal(a->host, b->host) &&
           a->port == b->port &&
           a->proto == b->proto &&
           a->media == b->media &&
           a->connect_timeout_ms == b->connect_timeout_ms &&
           a->io_timeout_ms == b->io_timeout_ms &&
           a->flags == b->flags;
}

bool (hps_net_endpoint_is_default)(const hps_net_endpoint_t *self)
{
    static const hps_net_endpoint_t empty = { 0 };
    return hps_net_endpoint_equals(self, &empty);
}

uint8_t *(hps_net_endpoint_to_string)(const hps_net_endpoint_t *self, uint8_t *buffer, size_t capacity)
{
    hps_object_text_t out;
    if (!self || !buffer || !capacity) {
        if (buffer && capacity) buffer[0] = 0u;
        return NULL;
    }
    hps_object_text_start(&out, buffer, capacity, "net_endpoint");
    hps_object_text_unsigned(&out, "port=", (uint64_t)self->port);
    hps_object_text_unsigned(&out, ", proto=", (uint64_t)self->proto);
    hps_object_text_unsigned(&out, ", media=", (uint64_t)self->media);
    hps_object_text_unsigned(&out, ", connect_timeout_ms=", (uint64_t)self->connect_timeout_ms);
    hps_object_text_unsigned(&out, ", io_timeout_ms=", (uint64_t)self->io_timeout_ms);
    hps_object_text_unsigned(&out, ", flags=", (uint64_t)self->flags);
    return hps_object_text_finish(&out);
}
