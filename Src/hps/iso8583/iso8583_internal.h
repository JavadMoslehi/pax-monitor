#ifndef ISO8583_INTERNAL_H
#define ISO8583_INTERNAL_H

#include "hps/iso8583/iso8583_dto.h"
#include "hps/iso8583/iso8583_profile.h"

/* Package-private helpers shared by the ISO 8583 implementation modules. */
bool iso8583_data_field_number(uint16_t field);
void iso8583_bitmap_set(iso8583_bitmap_t *bitmap, uint16_t field, bool present);
bool iso8583_bitmap_test(const iso8583_bitmap_t *bitmap, uint16_t field);
bool iso8583_bitmap_pack(const iso8583_bitmap_t *bitmap, iso8583_format_t encoding,
                         uint8_t *output, size_t capacity, size_t *written);
bool iso8583_bitmap_unpack(iso8583_bitmap_t *bitmap, iso8583_format_t encoding,
                           const uint8_t *input, size_t length, size_t *consumed);

const iso8583_field_t *iso8583_dto_find(const iso8583_dto_t *message, uint16_t field);
bool iso8583_dto_reserve_decoded(iso8583_dto_t *message, uint16_t length, uint8_t **data);
void iso8583_dto_commit_decoded(iso8583_dto_t *message, uint16_t field, uint8_t *data, uint16_t length);

bool iso8583_profile_valid(const iso8583_profile_t *profile);
const iso8583_field_def_t *iso8583_find_field_def(const iso8583_field_def_t defs[], size_t count, uint16_t number);
bool iso8583_pack_field(const iso8583_field_def_t *def, const iso8583_field_t *field,
                        uint8_t *out, size_t capacity, size_t *position);
bool iso8583_unpack_field(iso8583_dto_t *message, const iso8583_field_def_t *def,
                          const uint8_t *input, size_t available, size_t *consumed,
                          bool legacy);

#endif /* ISO8583_INTERNAL_H */
