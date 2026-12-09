#include "iso8583/iso_dto.h"
#include "hps/memory/hps_memory.h"
#include <string.h>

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
