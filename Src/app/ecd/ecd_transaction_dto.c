#include "app/ecd/ecd_transaction_dto.h"
#include "hps/memory/hps_memory.h"

bool ecd_char_track2(char ch) {
    return hps_char_digit(ch) || (ch == '=') || (ch == 'D') || (ch == 'd') || (ch == ';') || (ch == '?');
}

void txndto_init(transaction_dto_t *dto, txn_op_type_t op) {
    if (!dto) return;
    hps_zero_obj(*dto);
    dto->op = op;

    ecd_pos_code_set(&dto->pos_code, "14");
    ecd_nii_set(&dto->nii, "129");
    ecd_entry_mode_set(&dto->entry_mode, "021");
    ecd_conn_type_set(&dto->conn_type, "02");
    ecd_lang_code_set(&dto->lang_code, "00");
    ecd_app_info_set(&dto->app_info, "BPS3.18");
    ecd_device_info_set(&dto->device_info, "0021PAX S90");
    ecd_ip_addr_set(&dto->terminal_ip, "192.168.1.100");
}

void txndto_clear_sensitive(transaction_dto_t *dto) {
    if (!dto) return;
    hps_secure_zero(&dto->venon_registration, sizeof(dto->venon_registration));
    ecd_pan_wipe(&dto->pan);
    ecd_track2_wipe(&dto->track2);
    ecd_pin_block_wipe(&dto->pin_block);
    dto->has_pin_block = false;
}

void txndto_clear_keys(transaction_dto_t *dto) {
    if (!dto) return;
    ecd_key_hex_wipe(&dto->out_mac_key_hex);
    ecd_kcv_hex_wipe(&dto->out_mac_kcv_hex);
    ecd_key_hex_wipe(&dto->out_pin_key_hex);
    ecd_kcv_hex_wipe(&dto->out_pin_kcv_hex);
    ecd_key_hex_wipe(&dto->out_data_key_hex);
    ecd_kcv_hex_wipe(&dto->out_data_kcv_hex);
}

bool txndto_extract_pan_from_track2(const char *HPS_RESTRICT track2, char *HPS_RESTRICT out_pan, size_t out_cap) {
    if (!track2 || !out_pan || out_cap < 20u) return false;
    if (track2[0] == ';') track2++;

    size_t i = 0u;
    while (track2[i] != '\0' && track2[i] != '=' && track2[i] != 'D' && track2[i] != 'd') {
        if (!hps_char_digit(track2[i])) return false;
        if (i + 1u >= out_cap) return false;
        out_pan[i] = track2[i];
        i++;
    }
    out_pan[i] = '\0';
    return (i >= 13u && i <= 19u);
}
