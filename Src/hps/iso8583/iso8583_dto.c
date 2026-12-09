#include "iso8583_internal.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"

static uint8_t *iso8583_dto_alloc(iso8583_dto_t *msg, uint16_t size) {
    uint8_t *ptr;

    if (!msg || size == 0) return NULL;
    if ((uint32_t)msg->storage_used + (uint32_t)size > ISO8583_STORAGE_MAX) {
        return NULL;
    }
    ptr = &msg->storage[msg->storage_used];
    msg->storage_used = (uint16_t)(msg->storage_used + size);
    return ptr;
}

bool iso8583_dto_reserve_decoded(iso8583_dto_t *msg, uint16_t length, uint8_t **data) {
    if (msg->count >= ISO8583_MAX_ACTIVE_DE || length >= ISO8583_STORAGE_MAX) return false;
    *data = length == 0u ? NULL : iso8583_dto_alloc(msg, (uint16_t)(length + 1u));
    return length == 0u || *data != NULL;
}

void iso8583_dto_commit_decoded(iso8583_dto_t *msg, uint16_t field, uint8_t *data, uint16_t length) {
    iso8583_field_t *slot = &msg->fields[msg->count++];

    if (data) data[length] = '\0';
    slot->number = field;
    slot->data = data;
    slot->length = length;
    slot->owned = length != 0u;
}

void iso8583_init(iso8583_dto_t *msg) {
    if (!msg) return;
    hps_memset(msg, 0, sizeof(*msg));
    msg->mti.format    = ISO_FMT_BCD;
    msg->bitmap.format = ISO_FMT_BINARY;
    msg->bitmap.count  = 1;
}

void iso8583_clear(iso8583_dto_t *msg) {
    iso8583_format_t mfmt;
    iso8583_format_t bfmt;

    if (!msg) return;
    mfmt = msg->mti.format;
    bfmt = msg->bitmap.format;
    iso8583_init(msg);
    msg->mti.format    = mfmt;
    msg->bitmap.format = bfmt;
}

bool iso8583_set_mti(iso8583_dto_t *msg, iso8583_format_t fmt, const char mti_str[4]) {
    int i;

    if (!msg || !mti_str) return false;
    for (i = 0; i < 4; ++i) {
        if (mti_str[i] < '0' || mti_str[i] > '9') return false;
        msg->mti.digits[i] = (uint8_t)mti_str[i];
    }
    msg->mti.format = fmt;
    return true;
}

bool iso8583_message_set_mti(iso8583_dto_t *dto, const char mti[4]) {
    return iso8583_set_mti(dto, ISO_FMT_BCD, mti);
}

bool iso8583_get_mti(const iso8583_dto_t *msg, char out_mti[5]) {
    if (!msg || !out_mti) return false;
    hps_memcpy(out_mti, msg->mti.digits, 4);
    out_mti[4] = '\0';
    return true;
}

void iso8583_set_bitmap_format(iso8583_dto_t *msg, iso8583_format_t fmt) {
    if (msg) msg->bitmap.format = fmt;
}

bool iso8583_put_bytes(iso8583_dto_t *msg, uint16_t field, const uint8_t *data, uint16_t len) {
    iso8583_field_t *slot = NULL;
    uint8_t *copy = NULL;
    uint16_t i;

    if (!msg || !iso8583_data_field_number(field)) return false;
    if (len > 0 && !data) return false;

    if ((size_t)len >= ISO8583_STORAGE_MAX) return false;

    for (i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) {
            slot = &msg->fields[i];
            break;
        }
    }
    if (!slot && msg->count >= ISO8583_MAX_ACTIVE_DE) return false;

    if (len > 0) {
        copy = iso8583_dto_alloc(msg, (uint16_t)(len + 1u));
        if (!copy) return false;
        hps_memcpy(copy, data, len);
        copy[len] = '\0';
    }
    if (!slot) {
        slot = &msg->fields[msg->count++];
        slot->number = field;
    }

    slot->data   = copy;
    slot->length = len;
    slot->owned  = (len > 0);
    iso8583_bitmap_set(&msg->bitmap, field, true);
    return true;
}

bool iso8583_put_str(iso8583_dto_t *msg, uint16_t field, const char *str) {
    size_t slen;

    if (!str) return false;
    slen = hps_cstr_length(str);
    if (slen > 0xFFFFu) return false;
    return iso8583_put_bytes(msg, field, (const uint8_t *)str, (uint16_t)slen);
}

bool iso8583_put_empty(iso8583_dto_t *msg, uint16_t field) {
    return iso8583_put_bytes(msg, field, NULL, 0);
}

bool iso8583_remove_field(iso8583_dto_t *msg, uint16_t field) {
    uint16_t i;

    if (!msg || !iso8583_data_field_number(field)) return false;
    iso8583_bitmap_set(&msg->bitmap, field, false);
    for (i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) {
            if (i + 1 < msg->count) {
                hps_memmove(&msg->fields[i], &msg->fields[i + 1],
                        (size_t)(msg->count - i - 1) * sizeof(iso8583_field_t));
            }
            msg->count--;
            return true;
        }
    }
    return true;
}

const iso8583_field_t *iso8583_dto_find(const iso8583_dto_t *msg, uint16_t field) {
    uint16_t i;

    if (!msg) return NULL;
    for (i = 0u; i < msg->count; ++i) {
        if (msg->fields[i].number == field) return &msg->fields[i];
    }
    return NULL;
}

bool iso8583_has_field(const iso8583_dto_t *msg, uint16_t field) {
    return iso8583_dto_find(msg, field) != NULL;
}

uint16_t iso8583_get_bytes(const iso8583_dto_t *HPS_RESTRICT msg, uint16_t field,
                            uint8_t *HPS_RESTRICT out_buf, size_t out_cap) {
    uint16_t i;

    if (!msg || !out_buf || out_cap == 0) return 0;
    for (i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) {
            uint16_t n = msg->fields[i].length;
            if (n > out_cap) n = (uint16_t)out_cap;
            if (n > 0 && msg->fields[i].data) {
                hps_memcpy(out_buf, msg->fields[i].data, n);
            }
            return n;
        }
    }
    return 0;
}

uint16_t iso8583_get_str(const iso8583_dto_t *HPS_RESTRICT msg, uint16_t field,
                          char *HPS_RESTRICT out_str, size_t out_cap) {
    uint16_t i;

    if (!msg || !out_str || out_cap == 0) return 0;
    out_str[0] = '\0';
    for (i = 0; i < msg->count; ++i) {
        if (msg->fields[i].number == field) {
            uint16_t n = msg->fields[i].length;
            if (n >= out_cap) n = (uint16_t)(out_cap - 1);
            if (n > 0 && msg->fields[i].data) {
                hps_memcpy(out_str, msg->fields[i].data, n);
            }
            out_str[n] = '\0';
            return n;
        }
    }
    return 0;
}
