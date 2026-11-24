#ifndef ISO8583_ENGINE_H
#define ISO8583_ENGINE_H

#include "iso8583/iso8583_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ISO8583_MAX_FIELD_NUM   128
#define ISO8583_MAX_ACTIVE_DE   48
#define ISO8583_STORAGE_MAX     2048

typedef enum {
    ISO_FMT_ASCII  = 0,
    ISO_FMT_BCD    = 1,
    ISO_FMT_BINARY = 2
} iso_fmt_t;

typedef enum {
    ISO_LEN_FIXED  = 0,
    ISO_LEN_LLVAR  = 2,
    ISO_LEN_LLLVAR = 3
} iso_len_type_t;

typedef enum {
    ISO_PAD_NONE        = 0,
    ISO_PAD_LEFT_ZERO   = 1,
    ISO_PAD_RIGHT_F     = 2,
    ISO_PAD_RIGHT_ZERO  = 3,
    ISO_PAD_RIGHT_SPACE = 4
} iso_pad_t;

typedef struct {
    iso_u16_t      number;
    iso_u16_t      max_len;
    iso_len_type_t len_type;
    iso_fmt_t      len_fmt;
    iso_fmt_t      val_fmt;
    iso_pad_t      pad_mode;
} iso_field_def_t;

#define ISO_DEF(num, maxl, ltype, lfmt, vfmt, pad) \
    { \
        .number   = (iso_u16_t)(num), \
        .max_len  = (iso_u16_t)(maxl), \
        .len_type = (ltype), \
        .len_fmt  = (lfmt), \
        .val_fmt  = (vfmt), \
        .pad_mode = (pad) \
    }

typedef struct {
    iso_u8_t  digits[4];
    iso_fmt_t format;
} iso_mti_t;

typedef struct {
    iso_u8_t  primary[8];
    iso_u8_t  secondary[8];
    iso_u8_t  count;
    iso_fmt_t format;
} iso_bitmap_t;

typedef struct {
    iso_u16_t       number;
    const iso_u8_t *data;
    iso_u16_t       length;
    bool            owned;
} iso_field_t;

typedef struct {
    iso_mti_t    mti;
    iso_bitmap_t bitmap;
    iso_field_t  fields[ISO8583_MAX_ACTIVE_DE];
    iso_u16_t    count;
    iso_u8_t     storage[ISO8583_STORAGE_MAX];
    iso_u16_t    storage_used;
} iso8583_t;

typedef bool (*iso_mac_fn_t)(const iso_u8_t *data, size_t data_len, iso_u8_t out_mac[8], void *ctx);

void iso8583_init(iso8583_t *msg);
void iso8583_clear(iso8583_t *msg);

bool iso8583_set_mti(iso8583_t *msg, iso_fmt_t fmt, const char mti_str[4]);
bool iso8583_get_mti(const iso8583_t *msg, char out_mti[5]);
void iso8583_set_bitmap_format(iso8583_t *msg, iso_fmt_t fmt);

bool iso8583_put_str(iso8583_t *msg, iso_u16_t field, const char *str);
bool iso8583_put_bytes(iso8583_t *msg, iso_u16_t field, const iso_u8_t *data, iso_u16_t len);
bool iso8583_put_empty(iso8583_t *msg, iso_u16_t field);
bool iso8583_remove_field(iso8583_t *msg, iso_u16_t field);

bool      iso8583_has_field(const iso8583_t *msg, iso_u16_t field);
iso_u16_t iso8583_get_str(const iso8583_t *HPS_RESTRICT msg, iso_u16_t field, char *HPS_RESTRICT out_str, size_t out_cap);
iso_u16_t iso8583_get_bytes(const iso8583_t *HPS_RESTRICT msg, iso_u16_t field, iso_u8_t *HPS_RESTRICT out_buf, size_t out_cap);

bool iso8583_pack(const iso8583_t *HPS_RESTRICT msg,
                  const iso_field_def_t defs[], size_t def_count,
                  iso_u8_t *HPS_RESTRICT out_buf, size_t out_cap, size_t *HPS_RESTRICT out_len);

bool iso8583_unpack(iso8583_t *HPS_RESTRICT msg,
                    const iso_field_def_t defs[], size_t def_count,
                    const iso_u8_t *HPS_RESTRICT in_buf, size_t in_len);

bool iso8583_wire_pack(iso8583_t *HPS_RESTRICT msg,
                       const iso_field_def_t defs[], size_t def_count,
                       bool include_2byte_len,
                       const iso_u8_t *tpdu5,
                       iso_mac_fn_t mac_fn, void *mac_ctx,
                       iso_u8_t *HPS_RESTRICT out_buf, size_t out_cap, size_t *HPS_RESTRICT out_len);

bool iso8583_wire_unpack(iso8583_t *HPS_RESTRICT msg,
                         const iso_field_def_t defs[], size_t def_count,
                         bool has_2byte_len,
                         bool has_5byte_tpdu,
                         iso_u8_t out_tpdu5[5],
                         const iso_u8_t *HPS_RESTRICT in_buf, size_t in_len);

size_t iso_bin_to_hex(const iso_u8_t *HPS_RESTRICT bin, size_t bin_len, char *HPS_RESTRICT hex_out, size_t hex_cap);
size_t iso_hex_to_bin(const char *HPS_RESTRICT hex, size_t hex_len, iso_u8_t *HPS_RESTRICT bin_out, size_t bin_cap);

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_ENGINE_H */
