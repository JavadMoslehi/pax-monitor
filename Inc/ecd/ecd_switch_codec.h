#ifndef ECD_SWITCH_CODEC_H
#define ECD_SWITCH_CODEC_H

#include "hps/iso8583/iso8583_engine.h"
#include "ecd/ecd_transaction_dto.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const iso_field_def_t ECD_SWITCH_FIELD_DEFS[];
extern const size_t          ECD_SWITCH_FIELD_DEFS_COUNT;

bool ecd_switch_pack_wire(const transaction_dto_t *HPS_RESTRICT dto,
                          iso_mac_fn_t mac_fn, void *mac_ctx,
                          iso_u8_t *HPS_RESTRICT out_wire, size_t out_cap, size_t *HPS_RESTRICT out_len);

bool ecd_switch_unpack_wire(const iso_u8_t *HPS_RESTRICT in_wire, size_t in_len,
                            bool has_2byte_len,
                            transaction_dto_t *HPS_RESTRICT io_dto);

bool ecd_switch_get_op_codes(txn_op_type_t op,
                             char out_req_mti[5],
                             char out_proc_code[7],
                             char out_func_code[4]);

#ifdef __cplusplus
}
#endif

#endif /* ECD_SWITCH_CODEC_H */
