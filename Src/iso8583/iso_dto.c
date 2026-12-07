#include "iso8583/iso_dto.h"
#include "hps/memory/hps_memory.h"
#include <string.h>
#include <stdlib.h>

static void copy_str_bounded(char *dst, size_t dst_cap, const char *src) {
    size_t len;
    if (!dst || dst_cap == 0u) return;
    if (!src) { dst[0] = '\0'; return; }
    len = strlen(src);
    if (len >= dst_cap) len = dst_cap - 1u;
    memcpy(dst, src, len);
    dst[len] = '\0';
}

void iso_dto_init(iso_dto_t *dto, tx_op_type_t op) {
    if (!dto) return;
    memset(dto, 0, sizeof(*dto));
    dto->op = op;
}

void iso_dto_clear_sensitive(iso_dto_t *dto) {
    if (!dto) return;
    hps_secure_zero(dto->pan, sizeof(dto->pan));
    hps_secure_zero(dto->track2, sizeof(dto->track2));
    hps_secure_zero(dto->pin_block, sizeof(dto->pin_block));
    dto->has_pin_block = false;
    hps_secure_zero(dto->mac_key_hex, sizeof(dto->mac_key_hex));
    hps_secure_zero(dto->mac_kcv_hex, sizeof(dto->mac_kcv_hex));
    hps_secure_zero(dto->pin_key_hex, sizeof(dto->pin_key_hex));
    hps_secure_zero(dto->pin_kcv_hex, sizeof(dto->pin_kcv_hex));
    hps_secure_zero(dto->data_key_hex, sizeof(dto->data_key_hex));
    hps_secure_zero(dto->data_kcv_hex, sizeof(dto->data_kcv_hex));
}

void iso_dto_apply_record_fields(iso_dto_t *dto, const transaction_record_t *rec) {
    if (!dto || !rec) return;
    dto->op   = rec->op;
    dto->stan = (iso_u32_t)rec->stan;
    copy_str_bounded(dto->terminal_id, sizeof(dto->terminal_id), rec->terminal_id);
    copy_str_bounded(dto->merchant_id, sizeof(dto->merchant_id), rec->merchant_id);
    copy_str_bounded(dto->amount,      sizeof(dto->amount),      rec->amount);
    copy_str_bounded(dto->rrn,         sizeof(dto->rrn),         rec->rrn);
    copy_str_bounded(dto->auth_code,   sizeof(dto->auth_code),   rec->auth_code);
    copy_str_bounded(dto->bill_id,     sizeof(dto->bill_id),     rec->bill_id);
    copy_str_bounded(dto->pay_id,      sizeof(dto->pay_id),      rec->pay_id);
    copy_str_bounded(dto->sale_id,     sizeof(dto->sale_id),     rec->sale_id);
}

void iso_dto_update_record_from_response(const iso_dto_t *dto, transaction_record_t *rec) {
    if (!dto || !rec) return;
    copy_str_bounded(rec->response_code, sizeof(rec->response_code), dto->response_code);
    if (dto->rrn[0] != '\0') copy_str_bounded(rec->rrn, sizeof(rec->rrn), dto->rrn);
    if (dto->auth_code[0] != '\0') copy_str_bounded(rec->auth_code, sizeof(rec->auth_code), dto->auth_code);
    if (dto->avail_balance[0] != '\0') copy_str_bounded(rec->balance, sizeof(rec->balance), dto->avail_balance);
    if (dto->pan[0] != '\0' && rec->masked_pan[0] == '\0') {
        transaction_record_mask_pan(dto->pan, rec->masked_pan, sizeof(rec->masked_pan));
    }
    if (dto->response_code[0] != '\0') {
        rec->action_code = (int32_t)atoi(dto->response_code);
        rec->status      = (rec->action_code == 0) ? TX_STATUS_APPROVED : TX_STATUS_DECLINED;
    }
}
