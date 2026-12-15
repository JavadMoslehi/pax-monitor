#ifndef ISO8583_DTO_H
#define ISO8583_DTO_H
#include "hps/container/hps_fixed_vec.h"

#include "hps/base/hps_common.h"
#include "hps/base/hps_standard.h"
#include "hps/iso8583/iso8583_bitmap.h"
#include "hps/iso8583/iso8583_field.h"
#include "hps/iso8583/iso8583_mti.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    iso8583_mti_t    mti;
    iso8583_bitmap_t bitmap;
    hps_vec_storage(fields, iso8583_field_t, ISO8583_MAX_ACTIVE_DE);
    uint16_t         count;
    hps_vec_storage(storage, uint8_t, ISO8583_STORAGE_MAX);
    uint16_t         storage_used;
} iso8583_dto_t;

/* Empty message with the same defaults as iso8583_init(). Set MTI before packing. */
#if HPS_C_IS_C99
#define ISO8583_DTO_INIT() \
    { .mti = ISO8583_MTI_INIT(0u, 0u, 0u, 0u, ISO_FMT_BCD), \
      .bitmap = ISO8583_BITMAP_INIT(ISO_FMT_BINARY), \
      .fields = { ISO8583_FIELD_INIT(0u, NULL, 0u, false) }, \
      .count = 0u, .storage = { 0u }, .storage_used = 0u }
#else
#define ISO8583_DTO_INIT() \
    { ISO8583_MTI_INIT(0u, 0u, 0u, 0u, ISO_FMT_BCD), \
      ISO8583_BITMAP_INIT(ISO_FMT_BINARY), \
      { ISO8583_FIELD_INIT(0u, NULL, 0u, false) }, 0u, { 0u }, 0u }
#endif

/* The DTO owns its field bytes. Initialize before use and pass by pointer.
 * Copying a live DTO by assignment would copy pointers into the old storage. */
typedef iso8583_dto_t iso8583_t;

#define ISO8583_INIT() ISO8583_DTO_INIT()

/* Application assigns canonical MTI text (e.g. "0810"). */
bool iso8583_message_set_mti(iso8583_dto_t *dto, const char mti[4]);

void iso8583_init(iso8583_dto_t *msg);
void iso8583_clear(iso8583_dto_t *msg);

bool iso8583_set_mti(iso8583_dto_t *msg, iso8583_format_t fmt, const char mti_str[4]);
bool iso8583_get_mti(const iso8583_dto_t *msg, char out_mti[5]);
void iso8583_set_bitmap_format(iso8583_dto_t *msg, iso8583_format_t fmt);

bool iso8583_put_str(iso8583_dto_t *msg, uint16_t field, const char *str);
bool iso8583_put_bytes(iso8583_dto_t *msg, uint16_t field, const uint8_t *data, uint16_t len);
bool iso8583_put_empty(iso8583_dto_t *msg, uint16_t field);
bool iso8583_remove_field(iso8583_dto_t *msg, uint16_t field);

bool      iso8583_has_field(const iso8583_dto_t *msg, uint16_t field);
uint16_t iso8583_get_str(const iso8583_dto_t *HPS_RESTRICT msg, uint16_t field, char *HPS_RESTRICT out_str, size_t out_cap);
uint16_t iso8583_get_bytes(const iso8583_dto_t *HPS_RESTRICT msg, uint16_t field, uint8_t *HPS_RESTRICT out_buf, size_t out_cap);

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_DTO_H */
