#ifndef ISO8583_WIRE_H
#define ISO8583_WIRE_H

#include "hps/iso8583/iso8583_field_def.h"
#include "hps/iso8583/iso8583_dto.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef bool (*iso_mac_fn_t)(const uint8_t *data, size_t data_len, uint8_t out_mac[8], void *ctx);

#define ISO8583_MAC_FN_INIT NULL

bool iso8583_wire_pack(iso8583_dto_t *HPS_RESTRICT msg,
                       const iso8583_field_def_t defs[], size_t def_count,
                       bool include_2byte_len,
                       const uint8_t *tpdu5,
                       iso_mac_fn_t mac_fn, void *mac_ctx,
                       uint8_t *HPS_RESTRICT out_buf, size_t out_cap, size_t *HPS_RESTRICT out_len);

bool iso8583_wire_unpack(iso8583_dto_t *HPS_RESTRICT msg,
                         const iso8583_field_def_t defs[], size_t def_count,
                         bool has_2byte_len,
                         bool has_5byte_tpdu,
                         uint8_t out_tpdu5[5],
                         const uint8_t *HPS_RESTRICT in_buf, size_t in_len);

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_WIRE_H */
