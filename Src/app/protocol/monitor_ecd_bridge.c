#include "service/payment_switch.h"
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "app/protocol/monitor_ecd_bridge.h"
#include "hps/string/cstr.h"
#include "hps/memory/hps_memory.h"
#include "pal/device/pal_system.h"
#include "app/log/debug.h"
#include "app/config/terminal_config.h"
#include "app/crypto/des_block.h"
#include "hal/device/hal_hw_spec.h"
#include "hps/container/hps_containers.h"
#include "hps/iso8583/iso8583_engine.h"
#include "app/ecd/ecd_transaction_dto.h"
#include "app/ecd/ecd_switch_codec.h"
#include "app/ecd/ecd_iso8583_profile.h"



static void write_2d(char *dst, int v) {
    if (v < 0) v = 0;
    dst[0] = (char)('0' + ((v / 10) % 10));
    dst[1] = (char)('0' + (v % 10));
}

static void write_4d(char *dst, int v) {
    if (v < 0) v = 0;
    dst[0] = (char)('0' + ((v / 1000) % 10));
    dst[1] = (char)('0' + ((v / 100) % 10));
    dst[2] = (char)('0' + ((v / 10) % 10));
    dst[3] = (char)('0' + (v % 10));
}

/* 3DES-ECB decryption for 16-byte (32 hex chars) working keys from tag 45/46/47 */
void monitor_ecd_3des_decrypt_hex32(const char *enc_hex32, const char *key_hex32, char out_plain_hex32[33]) {
    hps_vec_storage(key, uint8_t, DES_LEGACY_MAC_KEY_BYTES) = { 0 };
    hps_vec_storage(blocks, uint8_t, DES_LEGACY_MAC_KEY_BYTES) = { 0 };
    size_t i;

    hps_memset(out_plain_hex32, 0, 33u);
    if (enc_hex32 && key_hex32 &&
        hps_cstr_length(enc_hex32) == 32u && hps_cstr_length(key_hex32) == 32u &&
        iso_hex_to_bin(enc_hex32, 32u, blocks, sizeof(blocks)) == sizeof(blocks) &&
        iso_hex_to_bin(key_hex32, 32u, key, sizeof(key)) == sizeof(key)) {
        for (i = 0u; i < sizeof(blocks); i += DES_BLOCK_BYTES) {
            uint8_t *block = blocks + i;
            des_decrypt_block(block, block, key);
            des_encrypt_block(block, block, key + DES_BLOCK_BYTES);
            des_decrypt_block(block, block, key);
        }
        (void)iso_bin_to_hex(blocks, sizeof(blocks), out_plain_hex32, 33u);
    }
    hps_secure_zero(key, sizeof(key));
    hps_secure_zero(blocks, sizeof(blocks));
}

/* Only the initial management exchange uses the bootstrap MAC key. */
static bool monitor_ecd_mac_cb(const uint8_t *data, size_t data_len, uint8_t out_mac[8], void *ctx) {
    txn_op_type_t op = *(txn_op_type_t *)ctx;
    hps_cstr_field(key_hex, 32);
    hps_vec_storage(key_bin, uint8_t, DES_LEGACY_MAC_KEY_BYTES);
    bool result;

    hps_zero_obj(key_hex);
    hps_zero_obj(key_bin);

    if (terminal_config_has_working_keys()) {
        terminal_config_get_mac_key(key_hex, sizeof(key_hex));
    } else if (op == TXN_OP_GET_TERMINAL_INFO || op == TXN_OP_GET_TERMINAL_KEYS) {
        hps_cstr_copy(key_hex, sizeof(key_hex), ECD_DEFAULT_INIT_MAC_KEY);
    } else {
        LOG_WARN(LOG_MOD_ECD, "Working keys required for this transaction");
        return false;
    }
    if (hps_cstr_length(key_hex) != 32u) {
        hps_secure_zero(key_hex, sizeof(key_hex));
        LOG_ERR(LOG_MOD_ECD, "Working MAC key is missing or invalid");
        return false;
    }
    if (iso_hex_to_bin(key_hex, 32, key_bin, 16) != 16) {
        hps_secure_zero(key_hex, sizeof(key_hex));
        hps_secure_zero(key_bin, sizeof(key_bin));
        return false;
    }

    result = des_calculate_legacy_mac(out_mac, data, data_len, key_bin);

    hps_secure_zero(key_hex, sizeof(key_hex));
    hps_secure_zero(key_bin, sizeof(key_bin));
    return result;
}

static txn_op_type_t map_monitor_op(const transaction_t *tr) {
    switch (tr->c_iso_msg_type) {
    case isoManagement:
        if (tr->process_code == ECD_MGMT_PROC_GET_KEYS) return TXN_OP_GET_TERMINAL_KEYS;
        if (tr->process_code == ECD_MGMT_PROC_GET_INFO) return TXN_OP_GET_TERMINAL_INFO;
        return TXN_OP_NONE;
    case isoVenonRegister: return TXN_OP_VENON_REGISTER;
    case isoVenonInquiry: return TXN_OP_VENON_INQUIRY;
    case isoVenonPurchase: return TXN_OP_VENON_PURCHASE;
    case isoVenonConfirm: return TXN_OP_VENON_CONFIRM;
    case isoVenonReversal: return TXN_OP_VENON_REVERSAL;
    case isoBalanceInquiry:  return TXN_OP_BALANCE_INQUIRY;
    case isoSale:
    case isoSalewID:         return TXN_OP_PURCHASE;
    case isoVoucherConfirm:  return TXN_OP_VOUCHER_CONFIRM;
    case isoBillConfirm:     return TXN_OP_BILL_CONFIRM;
    case isoPurchaseConfirm: return TXN_OP_PURCHASE_CONFIRM;
    case isoBillReversal: return TXN_OP_BILL_REVERSAL;
    case isoVoucherReversal: return TXN_OP_VOUCHER_REVERSAL;
    case isoTopupConfirm: return TXN_OP_TOPUP_CONFIRM;
    case isoTopupReversal: return TXN_OP_TOPUP_REVERSAL;
    case isoPurchaseReversal:return TXN_OP_PURCHASE_REVERSAL;
    case isoBillPaymentInq:
    case isoVerify:
    case isoVerifyCharge:
    case isoReversal:
    case isoReversalCharge:
        return TXN_OP_NONE;
    case isoDirectCharge:    return TXN_OP_TOPUP;
    case isoNormalCharge:    return TXN_OP_VOUCHER;
    //case isoDirectCharge:
    //                                ? TXN_OP_TOPUP_CONFIRM : TXN_OP_VOUCHER_CONFIRM;
    //case isoNormalCharge:
    //                                ? TXN_OP_TOPUP_REVERSAL : TXN_OP_VOUCHER_REVERSAL;
    case isoBillPayment:     return TXN_OP_BILL;
    default:                 return TXN_OP_NONE;
    }
}

static const char *map_operator_code(simcard_operator op) {
    switch (op) {
    case OPERATOR_MCI: return "0091";
    case OPERATOR_MTN: return "0935";
    case OPERATOR_RTL: return "0921";
    default:           return "0091";
    }
}

int monitor_ecd_pack_message(payment_exchange_t *exchange, hps_byte_buffer_t *msg, transaction_t *tr) {
    transaction_dto_t dto;
    hps_vec_storage(wire_buf, uint8_t, 1024);
    size_t wire_len = 0;
    hps_cstr_field(serial, 39);
    hps_cstr_field(dt_buf, 8);
    hps_cstr_field(pan_tmp, 19);
    hps_vec_storage(pin_bin, uint8_t, 8);
    txn_op_type_t op;
    char *tid_cfg = NULL;

    if (!exchange) return -1;
    exchange->request_ready = false;
    exchange->response_ready = false;
    if (!msg || !hps_byte_buffer_data(msg) || !tr) {
        LOG_ERR(LOG_MOD_ECD, "return -1");
        return -1;
    }
    op = map_monitor_op(tr);
    if (op == TXN_OP_NONE) {
        LOG_ERR(LOG_MOD_ECD, "Request operation has no ECD mapping: transaction_type=%u",(unsigned)tr->c_iso_msg_type);
        return -1;
    }

    if (pal_system_read_serial_number(serial, sizeof(serial)) != HPS_OK) {
        LOG_ERR(LOG_MOD_ECD, "return -1");
        return -1;
    }
    txndto_init(&dto, op);
    dto.venon = tr->service.venon;
    if (ecd_nii_set(&dto.nii, ECD_SWITCH_NII) != HPS_OK) {
        LOG_ERR(LOG_MOD_ECD, "Invalid configured NII");
        return -1;
    }
    ecd_app_info_set(&dto.app_info, "BPS3.18");
    ecd_device_info_set(&dto.device_info, "0021PAX S90");
    if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI &&
        g_terminal_network_settings.wifi.local_ip[0] != '\0') {
        ecd_ip_addr_set(&dto.terminal_ip, g_terminal_network_settings.wifi.local_ip);
    } else if (g_terminal_network_settings.lan.local_ip[0] != '\0') {
        ecd_ip_addr_set(&dto.terminal_ip, g_terminal_network_settings.lan.local_ip);
    } else {
        ecd_ip_addr_set(&dto.terminal_ip, "192.168.1.50");
    }

    ecd_serial_number_set(&dto.serial_number, serial);

    tid_cfg = terminal_config_get_main_terminal_id();
    if (tr->terminal_id[0] != '\0') {
        ecd_terminal_id_set(&dto.terminal_id, tr->terminal_id);
    } else if (tid_cfg && tid_cfg[0] != '\0') {
        ecd_terminal_id_set(&dto.terminal_id, tid_cfg);
        hps_cstr_copy_padded(tr->terminal_id, tid_cfg, sizeof(tr->terminal_id) - 1);
    }

    if (op == TXN_OP_GET_TERMINAL_INFO || op == TXN_OP_GET_TERMINAL_KEYS) {
        if (!terminal_config_has_working_keys()) {
            tr->reference.stan = 1;
        } else if (tr->reference.stan <= 0) {
            tr->reference.stan = terminal_config_management_stan();
            if (tr->reference.stan <= 0) return -1;
        }
    } else if (tr->reference.stan <= 0) {
        tr->reference.stan = terminal_config_next_stan();
    }
    dto.stan = (uint32_t)tr->reference.stan;
    /* hps_datetime_t fields in Inc/hps_datetime_t.h: year, month, day, hour, minutes, seconds */
    write_2d(&dt_buf[0], (int)tr->date_time.gregorian.hour);
    write_2d(&dt_buf[2], (int)tr->date_time.gregorian.minute);
    write_2d(&dt_buf[4], (int)tr->date_time.gregorian.second);
    dt_buf[6] = '\0';
    ecd_local_time_set(&dto.local_time, dt_buf);

    write_2d(&dt_buf[0], (int)tr->date_time.gregorian.month);
    write_2d(&dt_buf[2], (int)tr->date_time.gregorian.day);
    dt_buf[4] = '\0';
    ecd_local_date_set(&dto.local_date, dt_buf);

    write_4d(&dt_buf[0], (int)tr->date_time.gregorian.year);
    write_2d(&dt_buf[4], (int)tr->date_time.gregorian.month);
    write_2d(&dt_buf[6], (int)tr->date_time.gregorian.day);
    dt_buf[8] = '\0';
    ecd_orig_date_set(&dto.orig_date_yyyymmdd, dt_buf);

    if (tr->card.track2[0] != '\0') {
        ecd_track2_set(&dto.track2, tr->card.track2);
        if (txndto_extract_pan_from_track2(tr->card.track2, pan_tmp, sizeof(pan_tmp))) {
            ecd_pan_set(&dto.pan, pan_tmp);
            hps_secure_zero(pan_tmp, sizeof(pan_tmp));
        }
    }

    if (hps_cstr_length(tr->card.encrypted_pin) == 16) {
        if (iso_hex_to_bin(tr->card.encrypted_pin, 16, pin_bin, 8) == 8) {
            if (ecd_pin_block_set_exact(&dto.pin_block, pin_bin, 8) == HPS_OK) {
                dto.has_pin_block = true;
            }
            hps_secure_zero(pin_bin, sizeof(pin_bin));
        }
    }

    if (op == TXN_OP_PURCHASE && tr->card.encrypted_pin[0] && !dto.has_pin_block) {
        LOG_ERR(LOG_MOD_ECD, "Purchase rejected locally: invalid PIN block");
        txndto_clear_sensitive(&dto);
        return -1;
    }

    if (tr->amount[0] != '\0') {
        ecd_amount_set(&dto.amount, tr->amount);
    }
    if (tr->reference.rrn[0] != '\0') {
        ecd_rrn_set(&dto.rrn, tr->reference.rrn);
    }
    if (tr->service.bill.bill_id[0] != '\0') {
        ecd_bill_id_set(&dto.bill_id, tr->service.bill.bill_id);
    }
    if (tr->service.bill.payment_id[0] != '\0') {
        ecd_pay_id_set(&dto.pay_id, tr->service.bill.payment_id);
    }
    if (op == TXN_OP_TOPUP || op == TXN_OP_TOPUP_CONFIRM || op == TXN_OP_TOPUP_REVERSAL) {
        ecd_mobile_number_set(&dto.mobile_number, tr->service.recharge.mobile_number);
    } else if (tr->service.purchase.sale_id[0] != '\0') {
        ecd_mobile_number_set(&dto.mobile_number, tr->service.purchase.sale_id);
    }
    if (op == TXN_OP_TOPUP_CONFIRM || op == TXN_OP_TOPUP_REVERSAL || op == TXN_OP_VOUCHER_REVERSAL || op == TXN_OP_TOPUP || op == TXN_OP_VOUCHER || op == TXN_OP_VOUCHER_CONFIRM)
        ecd_operator_code_set(&dto.operator_code, map_operator_code(tr->service.recharge.operator_type));

    if (op == TXN_OP_VENON_REGISTER) dto.venon_registration = tr->service.venon_registration;
    if (!ecd_switch_pack_wire(&dto, monitor_ecd_mac_cb, &op, wire_buf, sizeof(wire_buf), &wire_len)) {
        LOG_ERR(LOG_MOD_ECD, "ECD request encoding failed: op=%d stan=%lu", (int)op, (unsigned long)dto.stan);
        hps_secure_zero(wire_buf, sizeof(wire_buf));
        txndto_clear_sensitive(&dto);
        return -1;
    }

    /* net.c / wl.c prepend the 2-byte length themselves, so copy payload starting at wire_buf + 2 */
    if (wire_len <= 2 || hps_byte_buffer_assign(msg, wire_buf + 2, wire_len - 2) != HPS_OK) {
        LOG_ERR(LOG_MOD_ECD, "Could not stage encoded ECD request: op=%d wire_bytes=%u",
                (int)op, (unsigned)wire_len);
        hps_secure_zero(wire_buf, sizeof(wire_buf));
        txndto_clear_sensitive(&dto);
        return -1;
    }

    hps_secure_zero(wire_buf, sizeof(wire_buf));
    LOG_DBG(LOG_MOD_ECD, "ECD request encoded: op=%d stan=%lu payload_bytes=%u",
            (int)op, (unsigned long)dto.stan, (unsigned)(wire_len - 2u));
    exchange->request_ready = true;
    exchange->tx_stan = (int)(dto.stan % 1000000u);
    hps_cstr_copy_padded(exchange->tx_tid, ecd_terminal_id_cstr(&dto.terminal_id), 8);
    exchange->tx_tid[8] = '\0';
    exchange->tx_is_info = (op == TXN_OP_GET_TERMINAL_INFO);

    txndto_clear_sensitive(&dto);
    return (int)hps_byte_buffer_length(msg);
}

static void monitor_ecd_encrypt_kcv_block(uint8_t *block, const uint8_t *key)
{
    des_encrypt_block(block, block, key);
    des_decrypt_block(block, block, key + DES_BLOCK_BYTES);
    des_encrypt_block(block, block, key);
}

/* Both formats start with E(K, 0). Legacy switches repeat that block.
 * For CBC with zero IV and PKCS#7, C2 = E(K, C1 XOR 08...08). */
static bool monitor_ecd_kcv_matches(const uint8_t *key, const uint8_t *expected, size_t length)
{
    hps_vec_storage(block, uint8_t, DES_BLOCK_BYTES) = { 0 };
    unsigned int first_diff = 0u;
    unsigned int repeated_diff = 0u;
    unsigned int padded_diff = 0u;
    size_t i;

    if (length != 3u && length != DES_BLOCK_BYTES && length != 2u * DES_BLOCK_BYTES) {
        return false;
    }
    monitor_ecd_encrypt_kcv_block(block, key);
    for (i = 0u; i < length && i < DES_BLOCK_BYTES; ++i) {
        first_diff |= (unsigned int)(block[i] ^ expected[i]);
    }
    if (length == 2u * DES_BLOCK_BYTES) {
        for (i = 0u; i < DES_BLOCK_BYTES; ++i) {
            repeated_diff |= (unsigned int)(block[i] ^ expected[DES_BLOCK_BYTES + i]);
            block[i] ^= DES_BLOCK_BYTES;
        }
        monitor_ecd_encrypt_kcv_block(block, key);
        for (i = 0u; i < DES_BLOCK_BYTES; ++i) {
            padded_diff |= (unsigned int)(block[i] ^ expected[DES_BLOCK_BYTES + i]);
        }
    }
    hps_secure_zero(block, sizeof(block));
    return first_diff == 0u && (repeated_diff == 0u || padded_diff == 0u);
}

/* A working key is usable only if the response KCV matches its plaintext. */
static bool monitor_ecd_validate_working_key(const ecd_key_hex *wrapped, const ecd_kcv_hex *kcv,
                                             unsigned int tag, char plain[33])
{
    hps_vec_storage(key, uint8_t, DES_LEGACY_MAC_KEY_BYTES) = { 0 };
    hps_vec_storage(expected, uint8_t, ECD_KCV_BYTES) = { 0 };
    const size_t kcv_len = ecd_kcv_hex_len(kcv);
    bool valid = false;

    if (ecd_key_hex_len(wrapped) != 32u || (kcv_len != 6u && kcv_len != 16u && kcv_len != ECD_KCV_HEX_LEN) ||
        iso_hex_to_bin(ecd_kcv_hex_cstr(kcv), kcv_len, expected, sizeof(expected)) != kcv_len / 2u) {
        LOG_WARN(LOG_MOD_ECD, "0810/996 invalid key field: tag=%02X key_chars=%u kcv_chars=%u",
                 tag, (unsigned int)ecd_key_hex_len(wrapped), (unsigned int)kcv_len);
        return false;
    }
    monitor_ecd_3des_decrypt_hex32(ecd_key_hex_cstr(wrapped), ECD_DEFAULT_MASTER_KEY, plain);
    if (iso_hex_to_bin(plain, 32u, key, sizeof(key)) == sizeof(key)) {
        valid = monitor_ecd_kcv_matches(key, expected, kcv_len / 2u);
    }
    hps_secure_zero(key, sizeof(key));
    hps_secure_zero(expected, sizeof(expected));
    if (!valid) {
        LOG_WARN(LOG_MOD_ECD, "0810/996 working key verification failed: tag=%02X kcv_chars=%u",
                 tag, (unsigned int)kcv_len);
    }
    (void)tag;
    return valid;
}

static bool monitor_ecd_install_working_keys(const transaction_dto_t *dto)
{
    /* Management MAC and working-key unwrapping use distinct keys. */
    hps_cstr_define(mac_key, 32);
    hps_cstr_define(pin_key, 32);
    hps_cstr_define(data_key, 32);
    bool valid;

    valid = monitor_ecd_validate_working_key(&dto->out_mac_key_hex, &dto->out_mac_kcv_hex, 0x45u, mac_key) &&
            monitor_ecd_validate_working_key(&dto->out_pin_key_hex, &dto->out_pin_kcv_hex, 0x46u, pin_key) &&
            monitor_ecd_validate_working_key(&dto->out_data_key_hex, &dto->out_data_kcv_hex, 0x47u, data_key);
    if (valid) {
        valid = terminal_config_install_working_keys(mac_key, pin_key, data_key);
    }
    hps_secure_zero(mac_key, sizeof(mac_key));
    hps_secure_zero(pin_key, sizeof(pin_key));
    hps_secure_zero(data_key, sizeof(data_key));
    return valid;
}

int monitor_ecd_unpack_message(payment_exchange_t *exchange, const unsigned char *res, int len, transaction_t *tr) {
    transaction_dto_t dto;
    txn_op_type_t op;
    int result = 0;

    if (!exchange || !exchange->request_ready) return -1;
    exchange->response_ready = false;
    if (!res || len <= 0 || !tr) {
        LOG_ERR(LOG_MOD_ECD, "return -1");
        return -1;
    }
    op = map_monitor_op(tr);
    txndto_init(&dto, op);

    if (!ecd_switch_unpack_wire(res, (size_t)len, false, &dto)) {
        LOG_ERR(LOG_MOD_ECD, "ECD response decoding failed: op=%d payload_bytes=%d", (int)op, len);
        return -1;
    }

    if (op == TXN_OP_VENON_REGISTER || op == TXN_OP_VENON_INQUIRY || op == TXN_OP_VENON_PURCHASE ||
        op == TXN_OP_VENON_CONFIRM || op == TXN_OP_VENON_REVERSAL) {
        char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1];
        const bool approved = hps_cstr_compare(ecd_response_code_cstr(&dto.response_code), "00") == 0;
        if (dto.stan != (uint32_t)tr->reference.stan ||
            hps_cstr_compare(tr->terminal_id, ecd_terminal_id_cstr(&dto.terminal_id)) != 0 ||
            (approved && op != TXN_OP_VENON_REGISTER && !ecd_amount_is_empty(&dto.amount) &&
             hps_cstr_compare(tr->amount, ecd_amount_cstr(&dto.amount)) != 0) ||
            (approved && op == TXN_OP_VENON_INQUIRY &&
             !venon_paid_amount(&dto.venon, tr->amount, paid))) return -1;
        if (op == TXN_OP_VENON_INQUIRY) tr->service.venon = dto.venon;
    }

    if ((op == TXN_OP_TOPUP || op == TXN_OP_TOPUP_CONFIRM || op == TXN_OP_BILL_REVERSAL || op == TXN_OP_TOPUP_REVERSAL || op == TXN_OP_VOUCHER_REVERSAL ||
         op == TXN_OP_VOUCHER_CONFIRM || op == TXN_OP_BILL_CONFIRM || op == TXN_OP_PURCHASE || op == TXN_OP_PURCHASE_CONFIRM || op == TXN_OP_PURCHASE_REVERSAL) &&
        (dto.stan != (uint32_t)tr->reference.stan ||
         hps_cstr_compare(tr->terminal_id, ecd_terminal_id_cstr(&dto.terminal_id)) != 0)) {
        LOG_ERR(LOG_MOD_ECD, "Financial response does not match request STAN or terminal ID");
        txndto_clear_sensitive(&dto);
        txndto_clear_keys(&dto);
        return -1;
    }

    tr->result.action_code = !ecd_response_code_is_empty(&dto.response_code)
                     ? hps_cstr_to_int((char *)ecd_response_code_cstr(&dto.response_code)) : -1;

    if (!ecd_rrn_is_empty(&dto.rrn)) {
        hps_cstr_copy_padded(tr->reference.rrn, ecd_rrn_cstr(&dto.rrn), sizeof(tr->reference.rrn) - 1);
    }
    if (!ecd_auth_code_is_empty(&dto.auth_code)) {
        hps_cstr_copy_padded(tr->result.authorization_code, ecd_auth_code_cstr(&dto.auth_code), sizeof(tr->result.authorization_code) - 1);
    }
    if (!ecd_terminal_id_is_empty(&dto.terminal_id)) {
        hps_cstr_copy_padded(tr->terminal_id, ecd_terminal_id_cstr(&dto.terminal_id), sizeof(tr->terminal_id) - 1);
    }
    if (!ecd_merchant_id_is_empty(&dto.merchant_id)) {
        hps_cstr_copy_padded(tr->merchant_id, ecd_merchant_id_cstr(&dto.merchant_id), sizeof(tr->merchant_id) - 1);
    }
    if (!ecd_balance_is_empty(&dto.avail_balance)) {
        hps_cstr_copy_padded(tr->service.balance.available, ecd_balance_cstr(&dto.avail_balance), sizeof(tr->service.balance.available) - 1);
    }
    if (!ecd_balance_is_empty(&dto.ledger_balance)) {
        hps_cstr_copy(tr->service.balance.ledger, sizeof(tr->service.balance.ledger),
                      ecd_balance_cstr(&dto.ledger_balance));
    }
    if (!ecd_voucher_code_is_empty(&dto.out_voucher_serial)) {
        hps_cstr_copy_padded(tr->service.recharge.voucher_serial, ecd_voucher_code_cstr(&dto.out_voucher_serial), sizeof(tr->service.recharge.voucher_serial) - 1);
    }
    if (!ecd_voucher_code_is_empty(&dto.out_voucher_pin)) {
        hps_cstr_copy_padded(tr->service.recharge.voucher_pin, ecd_voucher_code_cstr(&dto.out_voucher_pin), sizeof(tr->service.recharge.voucher_pin) - 1);
    }

    LOG_DBG(LOG_MOD_ECD, "ECD response decoded: op=%d stan=%d response_code=%d payload_bytes=%d",
            (int)op, tr->reference.stan, tr->result.action_code, len);
    exchange->response_ready = true;
    exchange->rx_stan = (int)dto.stan;
    hps_cstr_copy_padded(exchange->rx_tid, ecd_terminal_id_cstr(&dto.terminal_id), 8);
    exchange->rx_tid[8] = '\0';

    /* Step 1 (995): Persist Terminal ID, Merchant ID & Merchant Info (matches Tianyu TabariSwitch.c) */
    if (tr->result.action_code == 0 && op == TXN_OP_GET_TERMINAL_INFO &&
        monitor_ecd_is_matching_response(exchange)) {
        if (!ecd_terminal_id_is_empty(&dto.terminal_id)) {
            terminal_config_set_main_terminal_id((char *)ecd_terminal_id_cstr(&dto.terminal_id));
        }
        if (!ecd_merchant_id_is_empty(&dto.merchant_id)) {
            terminal_config_set_main_merchant_id((char *)ecd_merchant_id_cstr(&dto.merchant_id));
        }
        if (!ecd_merchant_name_is_empty(&dto.out_merchant_name)) {
            terminal_config_set_main_merchant_name((char *)ecd_merchant_name_cstr(&dto.out_merchant_name));
        }
        if (!ecd_merchant_phone_is_empty(&dto.out_merchant_phone)) {
            terminal_config_set_main_merchant_phone_number((char *)ecd_merchant_phone_cstr(&dto.out_merchant_phone));
        }
        if (!ecd_postal_code_is_empty(&dto.out_postal_code)) {
            terminal_config_set_main_merchant_postal_code((char *)ecd_postal_code_cstr(&dto.out_postal_code));
        }
#ifdef ECD_APPLY_HOST_IP_FROM_0810
        if (!ecd_ip_addr_is_empty(&dto.out_switch_ip)) {
            hps_cstr_copy_unbounded(g_terminal_network_settings.gprs.host_ip, ecd_ip_addr_cstr(&dto.out_switch_ip));
            hps_cstr_copy_unbounded(g_terminal_network_settings.lan.host_ip,  ecd_ip_addr_cstr(&dto.out_switch_ip));
        }
        if (!ecd_switch_port_is_empty(&dto.out_switch_port)) {
            unsigned short p = (unsigned short)hps_cstr_to_int(ecd_switch_port_cstr(&dto.out_switch_port));
            if (p > 0) {
                g_terminal_network_settings.gprs.host_port = p;
                g_terminal_network_settings.lan.host_port  = p;
            }
        }
#endif
        terminal_config_save_file();
    } else if (tr->result.action_code == 0 && op == TXN_OP_GET_TERMINAL_KEYS) {
        if (monitor_ecd_is_matching_response(exchange) && monitor_ecd_install_working_keys(&dto)) {
            LOG_INFO(LOG_MOD_ECD, "0810/996 working keys verified, saved and read back");
        } else {
            result = -1;
        }
    }

    txndto_clear_keys(&dto);
    txndto_clear_sensitive(&dto);
    return result;
}

bool monitor_ecd_is_matching_response(const payment_exchange_t *exchange) {
    if (!exchange || !exchange->request_ready || !exchange->response_ready) return false;
    if (exchange->tx_stan != exchange->rx_stan) {
        LOG_DBG(LOG_MOD_ECD, "Response STAN mismatch: expected=%lu received=%lu",
                (unsigned long)exchange->tx_stan, (unsigned long)exchange->rx_stan);
        return false;
    }
    if (!exchange->tx_is_info && hps_cstr_compare(exchange->tx_tid, exchange->rx_tid) != 0) {
        LOG_DBG(LOG_MOD_ECD, "Response terminal ID mismatch");
        return false;
    }
    return true;
}

void monitor_ecd_log_frame(const char *transport, bool receive, bool framed,
                           const uint8_t *frame, size_t length)
{
#ifndef RELEASE
    const size_t prefix = framed ? 2u : 0u;
    const size_t body_offset = prefix + 5u;
    const size_t header_length = body_offset + 10u;
    const char *direction = receive ? "RX" : "TX";
    iso8583_dto_t message;
    const uint8_t *body;
    hps_cstr_define(stan, 6);
    hps_cstr_define(response, 2);

    if (!frame || !LOG_CHECK_(LOG_MOD_NET, LOG_LVL_DBG)) {
        return;
    }
    LOG_DBG(LOG_MOD_NET, "ECD %s transport=%s bytes=%u framing=%s",
            direction, transport, (unsigned int)length, framed ? "length+payload" : "payload");
    /* Capture the exact wire bytes even if ISO or TLV decoding fails. */
    LOG_HEX(LOG_MOD_NET, receive ? "ECD RX raw frame" : "ECD TX raw frame", frame, length);
    if (length < header_length || frame[prefix] != 0x60u ||
        (framed && ((size_t)frame[0] * 256u + frame[1]) != length - prefix)) {
        return;
    }
    body = frame + body_offset;
    if (body[0] != 0x08u || body[1] != (receive ? 0x10u : 0x00u)) {
        return;
    }
    if (iso8583_message_unpack(&message, hps_bytes_view_make(body, length - body_offset),
                              receive ? &ecd_iso8583_response_profile : &ecd_iso8583_request_profile) == HPS_OK) {
        iso8583_get_str(&message, 11u, stan, sizeof(stan));
        if (receive) {
            iso8583_get_str(&message, 39u, response, sizeof(response));
            LOG_DBG(LOG_MOD_NET, "ECD RX STAN=%s DE39=%s", stan, response);
        } else {
            LOG_DBG(LOG_MOD_NET, "ECD TX STAN=%s", stan);
        }
    }
    hps_secure_zero(&message, sizeof(message));
#else
    (void)transport;
    (void)receive;
    (void)framed;
    (void)frame;
    (void)length;
#endif
}

#include "app/ecd/ecd_merchant_name.h"

const payment_switch_t payment_switch = {
    ECD_MGMT_PROC_GET_INFO, ECD_MGMT_PROC_GET_KEYS, ECD_DEFAULT_INIT_MAC_KEY,
    monitor_ecd_pack_message, monitor_ecd_unpack_message,
    monitor_ecd_is_matching_response, monitor_ecd_log_frame,
    ecd_merchant_name_to_utf8
};
