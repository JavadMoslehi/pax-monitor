#ifndef ISO8583_ENGINE_H
#define ISO8583_ENGINE_H

#include "hps/iso8583/iso8583_dto.h"
#include "hps/iso8583/iso8583_profile.h"
#include "hps/iso8583/iso8583_wire.h"
#include "hps/memory/hps_byte_buffer.h"
#include "hps/container/hps_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Pack appends one ISO body. Existing valid output bytes and length survive
 * failure; unused backing storage may be written. Output and DTO must not overlap.
 * Unpack decodes exactly one body from a read-only byte view.
 * A decoding failure clears the destination DTO. Profiles are read-only. */
hps_status_t iso8583_message_pack(hps_byte_buffer_t *output, const iso8583_dto_t *input,
                                  const iso8583_profile_t *profile);
hps_status_t iso8583_message_unpack(iso8583_dto_t *output, hps_bytes_view input,
                                    const iso8583_profile_t *profile);

bool iso8583_pack(const iso8583_dto_t *HPS_RESTRICT msg,
                  const iso8583_field_def_t defs[], size_t def_count,
                  uint8_t *HPS_RESTRICT out_buf, size_t out_cap, size_t *HPS_RESTRICT out_len);

bool iso8583_unpack(iso8583_dto_t *HPS_RESTRICT msg,
                    const iso8583_field_def_t defs[], size_t def_count,
                    const uint8_t *HPS_RESTRICT in_buf, size_t in_len);

size_t iso_bin_to_hex(const uint8_t *HPS_RESTRICT bin, size_t bin_len, char *HPS_RESTRICT hex_out, size_t hex_cap);
size_t iso_hex_to_bin(const char *HPS_RESTRICT hex, size_t hex_len, uint8_t *HPS_RESTRICT bin_out, size_t bin_cap);

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_ENGINE_H */
