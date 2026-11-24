#include "../Inc/ecd_transaction_dto.h"
#include <string.h>

void txndto_init(transaction_dto_t *dto, txn_op_type_t op) {
    if (!dto) return;
    memset(dto, 0, sizeof(*dto));
    dto->op = op;
    strcpy(dto->pos_code, "14");
    strcpy(dto->nii, "129");
    strcpy(dto->entry_mode, "021");
    strcpy(dto->conn_type, "02");
    strcpy(dto->lang_code, "00");
    strcpy(dto->app_info, "BPS3.18");
    strcpy(dto->device_info, "0021PAX S90");
    strcpy(dto->terminal_ip, "192.168.1.100");
}

void txndto_clear_sensitive(transaction_dto_t *dto) {
    volatile ecd_u8_t *p;
    size_t i;
    if (!dto) return;

    p = (volatile ecd_u8_t *)dto->pan;
    for (i = 0; i < sizeof(dto->pan); ++i) p[i] = 0;

    p = (volatile ecd_u8_t *)dto->track2;
    for (i = 0; i < sizeof(dto->track2); ++i) p[i] = 0;

    p = (volatile ecd_u8_t *)dto->pin_block;
    for (i = 0; i < sizeof(dto->pin_block); ++i) p[i] = 0;

    dto->has_pin_block = false;
}

bool txndto_extract_pan_from_track2(const char *track2, char *out_pan, size_t out_cap) {
    size_t i = 0;
    if (!track2 || !out_pan || out_cap < 20) return false;
    if (track2[0] == ';') track2++;

    while (track2[i] != '\0' && track2[i] != '=' && track2[i] != 'D' && track2[i] != 'd') {
        if (track2[i] < '0' || track2[i] > '9') return false;
        if (i + 1 >= out_cap) return false;
        out_pan[i] = track2[i];
        i++;
    }
    out_pan[i] = '\0';
    return (i >= 13 && i <= 19);
}
