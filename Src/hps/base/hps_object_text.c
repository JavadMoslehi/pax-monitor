#include "hps/base/hps_object_text.h"

static void put_byte(hps_object_text_t *out, uint8_t value)
{
    if (!out->buffer) return;
    if (out->capacity == 0u || out->used >= out->capacity - 1u) {
        if (out->capacity) out->buffer[0] = 0u;
        out->buffer = NULL;
        return;
    }
    out->buffer[out->used++] = value;
}

static void append_label(hps_object_text_t *out, const char *text)
{
    while (out->buffer && *text) put_byte(out, (uint8_t)*text++);
}

static void append_number(hps_object_text_t *out, uint64_t value)
{
    uint8_t digits[20];
    size_t n = 0u;
    do {
        digits[n++] = (uint8_t)((uint64_t)'0' + value % 10u);
        value /= 10u;
    } while (value);
    while (n) put_byte(out, digits[--n]);
}

void hps_object_text_start(hps_object_text_t *out, uint8_t *buffer,
                           size_t capacity, const char *name)
{
    out->buffer = buffer;
    out->capacity = capacity;
    out->used = 0u;
    append_label(out, name);
    put_byte(out, (uint8_t)'(');
}

void hps_object_text_unsigned(hps_object_text_t *out, const char *key, uint64_t value)
{
    append_label(out, key);
    append_number(out, value);
}

void hps_object_text_signed(hps_object_text_t *out, const char *key, int64_t value)
{
    append_label(out, key);
    if (value < 0) {
        put_byte(out, (uint8_t)'-');
        append_number(out, (uint64_t)(-(value + 1)) + 1u);
    } else {
        append_number(out, (uint64_t)value);
    }
}

uint8_t *hps_object_text_finish(hps_object_text_t *out)
{
    put_byte(out, (uint8_t)')');
    if (out->buffer) out->buffer[out->used] = 0u;
    return out->buffer;
}

bool hps_object_text_equal(const char *a, const char *b)
{
    if (a == b) return true;
    if (!a || !b) return false;
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

bool hps_object_bytes_equal(const void *a, const void *b, size_t count)
{
    const unsigned char *x = (const unsigned char *)a;
    const unsigned char *y = (const unsigned char *)b;
    size_t i;
    if (!count) return true;
    if (!x || !y) return false;
    for (i = 0u; i < count; ++i) {
        if (x[i] != y[i]) return false;
    }
    return true;
}
