#include "app/protocol/monitor_ecd_bridge.h"
#include "hps/string/cstr.h"
#include "hps/memory/hps_memory.h"
#include "pal/monitor/pal_system.h"
#include "app/log/debug.h"
#include "app/config/terminal_config.h"
#include "app/crypto/des_block.h"
#include "hal/device/hal_hw_spec.h"
#include "hps/container/hps_containers.h"
#include "hps/iso8583/iso8583_engine.h"
#include "app/ecd/ecd_transaction_dto.h"
#include "app/ecd/ecd_switch_codec.h"
#include "app/ecd/ecd_iso8583_profile.h"

static int  g_last_tx_stan = 0;
static int  g_last_rx_stan = 0;
static char g_last_tx_tid[9] = { 0 };
static char g_last_rx_tid[9] = { 0 };
static bool g_last_tx_is_info = false;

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
    uint8_t key[DES_LEGACY_MAC_KEY_BYTES] = { 0 };
    uint8_t blocks[DES_LEGACY_MAC_KEY_BYTES] = { 0 };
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

/* Management uses the bootstrap key. Financial requests use the installed MAC key. */
static bool monitor_ecd_mac_cb(const uint8_t *data, size_t data_len, uint8_t out_mac[8], void *ctx) {
    txn_op_type_t op = *(txn_op_type_t *)ctx;
    char key_hex[33];
    uint8_t key_bin[DES_LEGACY_MAC_KEY_BYTES];
    bool result;

    hps_zero_obj(key_hex);
    hps_zero_obj(key_bin);

    if (op == TXN_OP_GET_TERMINAL_INFO || op == TXN_OP_GET_TERMINAL_KEYS) {
        terminal_config_get_test_key(key_hex, sizeof(key_hex));
        if (hps_cstr_length(key_hex) != 32u) {
            hps_cstr_copy(key_hex, sizeof(key_hex), ECD_DEFAULT_INIT_MAC_KEY);
        }
    } else {
        terminal_config_get_mac_key(key_hex, sizeof(key_hex));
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

static txn_op_type_t map_monitor_op(const Transaction *tr) {
    switch (tr->c_iso_msg_type) {
    case isoManagement:
        return (tr->process_code == ECD_MGMT_PROC_GET_KEYS)
               ? TXN_OP_GET_TERMINAL_KEYS : TXN_OP_GET_TERMINAL_INFO;
    case isoBalanceInquiry:  return TXN_OP_BALANCE_INQUIRY;
    case isoSale:
    case isoSalewID:
    case isoBillPaymentInq:
    case isoVerify:
    case isoVerifyCharge:
    case isoReversal:
    case isoReversalCharge:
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

int monitor_ecd_pack_message(hps_byte_buffer_t *msg, Transaction *tr) {
    transaction_dto_t dto;
    uint8_t wire_buf[1024];
    size_t wire_len = 0;
    char serial[40];
    char dt_buf[9];
    char pan_tmp[20];
    uint8_t pin_bin[8];
    txn_op_type_t op;
    char *tid_cfg = NULL;

    if (!hps_byte_buffer_data(msg) || !tr) {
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
    if (ecd_nii_set(&dto.nii, ECD_SWITCH_NII) != HPS_OK) {
        LOG_ERR(LOG_MOD_ECD, "Invalid configured NII");
        return -1;
    }
    ecd_app_info_set(&dto.app_info, "BPS3.18");
    ecd_device_info_set(&dto.device_info, "0021PAX S90");
    if ((op == TXN_OP_GET_TERMINAL_INFO || op == TXN_OP_GET_TERMINAL_KEYS) &&
        terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI &&
        g_terminal_network_settings.wifi.local_ip[0] != '\0') {
        ecd_ip_addr_set(&dto.terminal_ip, g_terminal_network_settings.wifi.local_ip);
    } else if (g_terminal_network_settings.lan.local_ip[0] != '\0') {
        ecd_ip_addr_set(&dto.terminal_ip, g_terminal_network_settings.lan.local_ip);
    } else {
        ecd_ip_addr_set(&dto.terminal_ip, "192.168.1.50");
    }

    ecd_serial_number_set(&dto.serial_number, serial);

    tid_cfg = terminal_config_get_main_terminal_id();
    if (tr->terminalId[0] != '\0') {
        ecd_terminal_id_set(&dto.terminal_id, tr->terminalId);
    } else if (tid_cfg && tid_cfg[0] != '\0') {
        ecd_terminal_id_set(&dto.terminal_id, tid_cfg);
        hps_cstr_copy_padded(tr->terminalId, tid_cfg, sizeof(tr->terminalId) - 1);
    }

    if (tr->reference.stan <= 0) {
        tr->reference.stan = terminal_config_next_stan();
    }
    LOG_ERR(LOG_MOD_ECD, "tr->trace_number: %d", tr->reference.stan);
    dto.stan = (uint32_t)tr->reference.stan;
    LOG_ERR(LOG_MOD_ECD, "dto.stan: %d", dto.stan);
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
    if (op == TXN_OP_TOPUP) {
        ecd_mobile_number_set(&dto.mobile_number, tr->service.recharge.mobile_number);
    } else if (tr->service.purchase.sale_id[0] != '\0') {
        ecd_mobile_number_set(&dto.mobile_number, tr->service.purchase.sale_id);
    }
    ecd_operator_code_set(&dto.operator_code, map_operator_code(tr->service.recharge.operator_type));

    if (!ecd_switch_pack_wire(&dto, monitor_ecd_mac_cb, &op, wire_buf, sizeof(wire_buf), &wire_len)) {
        LOG_ERR(LOG_MOD_ECD, "ECD request encoding failed: op=%d stan=%lu", (int)op, (unsigned long)dto.stan);
        txndto_clear_sensitive(&dto);
        return -1;
    }

    /* net.c / wl.c prepend the 2-byte length themselves, so copy payload starting at wire_buf + 2 */
    if (wire_len <= 2 || hps_byte_buffer_assign(msg, wire_buf + 2, wire_len - 2) != HPS_OK) {
        LOG_ERR(LOG_MOD_ECD, "Could not stage encoded ECD request: op=%d wire_bytes=%u",
                (int)op, (unsigned)wire_len);
        txndto_clear_sensitive(&dto);
        return -1;
    }

    LOG_DBG(LOG_MOD_ECD, "ECD request encoded: op=%d stan=%lu payload_bytes=%u",
            (int)op, (unsigned long)dto.stan, (unsigned)(wire_len - 2u));
    g_last_tx_stan = (int)(dto.stan % 1000000u);
    hps_cstr_copy_padded(g_last_tx_tid, ecd_terminal_id_cstr(&dto.terminal_id), 8);
    g_last_tx_tid[8] = '\0';
    g_last_tx_is_info = (op == TXN_OP_GET_TERMINAL_INFO);

    txndto_clear_sensitive(&dto);
    return (int)hps_byte_buffer_length(msg);
}

/* A working key is usable only if the response KCV matches its plaintext. */
static bool monitor_ecd_validate_working_key(const ecd_key_hex *wrapped, const ecd_kcv_hex *kcv,
                                             const char *test_key, char plain[33])
{
    uint8_t key[DES_LEGACY_MAC_KEY_BYTES] = { 0 };
    uint8_t block[DES_BLOCK_BYTES] = { 0 };
    uint8_t expected[DES_BLOCK_BYTES] = { 0 };
    const size_t kcv_len = ecd_kcv_hex_len(kcv);
    bool valid = false;

    if (ecd_key_hex_len(wrapped) != 32u || (kcv_len != 6u && kcv_len != 16u) ||
        iso_hex_to_bin(ecd_kcv_hex_cstr(kcv), kcv_len, expected, sizeof(expected)) != kcv_len / 2u) {
        return false;
    }
    monitor_ecd_3des_decrypt_hex32(ecd_key_hex_cstr(wrapped), test_key, plain);
    if (iso_hex_to_bin(plain, 32u, key, sizeof(key)) == sizeof(key)) {
        des_encrypt_block(block, block, key);
        des_decrypt_block(block, block, key + DES_BLOCK_BYTES);
        des_encrypt_block(block, block, key);
        valid = hps_memcmp(block, expected, kcv_len / 2u) == 0;
    }
    hps_secure_zero(key, sizeof(key));
    hps_secure_zero(block, sizeof(block));
    hps_secure_zero(expected, sizeof(expected));
    return valid;
}

static bool monitor_ecd_install_working_keys(const transaction_dto_t *dto)
{
    char test_key[33] = { 0 };
    char mac_key[33] = { 0 };
    char pin_key[33] = { 0 };
    char data_key[33] = { 0 };
    bool valid;

    terminal_config_get_test_key(test_key, sizeof(test_key));
    if (hps_cstr_length(test_key) != 32u) {
        hps_cstr_copy(test_key, sizeof(test_key), ECD_DEFAULT_MASTER_KEY);
    }
    valid = monitor_ecd_validate_working_key(&dto->out_mac_key_hex, &dto->out_mac_kcv_hex,
                                             test_key, mac_key);
    if (!valid) {
        LOG_WARN(LOG_MOD_ECD, "0810/996 MAC key or KCV invalid: tag=45");
    } else if (!monitor_ecd_validate_working_key(&dto->out_pin_key_hex, &dto->out_pin_kcv_hex,
                                                 test_key, pin_key)) {
        LOG_WARN(LOG_MOD_ECD, "0810/996 PIN key or KCV invalid: tag=46");
        valid = false;
    } else if (!monitor_ecd_validate_working_key(&dto->out_data_key_hex, &dto->out_data_kcv_hex,
                                                 test_key, data_key)) {
        LOG_WARN(LOG_MOD_ECD, "0810/996 data key or KCV invalid: tag=47");
        valid = false;
    }
    if (valid) {
        terminal_config_set_mac_key(mac_key);
        terminal_config_set_pin_block_key(pin_key);
        terminal_config_set_data_key(data_key);
    }
    hps_secure_zero(test_key, sizeof(test_key));
    hps_secure_zero(mac_key, sizeof(mac_key));
    hps_secure_zero(pin_key, sizeof(pin_key));
    hps_secure_zero(data_key, sizeof(data_key));
    return valid;
}

int monitor_ecd_unpack_message(const unsigned char *res, int len, Transaction *tr) {
    transaction_dto_t dto;
    txn_op_type_t op;
    int result = 0;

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

    tr->result.action_code = !ecd_response_code_is_empty(&dto.response_code)
                     ? hps_cstr_to_int((char *)ecd_response_code_cstr(&dto.response_code)) : -1;

    if (!ecd_rrn_is_empty(&dto.rrn)) {
        hps_cstr_copy_padded(tr->reference.rrn, ecd_rrn_cstr(&dto.rrn), sizeof(tr->reference.rrn) - 1);
    }
    if (!ecd_auth_code_is_empty(&dto.auth_code)) {
        hps_cstr_copy_padded(tr->result.authorization_code, ecd_auth_code_cstr(&dto.auth_code), sizeof(tr->result.authorization_code) - 1);
    }
    if (!ecd_terminal_id_is_empty(&dto.terminal_id)) {
        hps_cstr_copy_padded(tr->terminalId, ecd_terminal_id_cstr(&dto.terminal_id), sizeof(tr->terminalId) - 1);
    }
    if (!ecd_merchant_id_is_empty(&dto.merchant_id)) {
        hps_cstr_copy_padded(tr->merchantId, ecd_merchant_id_cstr(&dto.merchant_id), sizeof(tr->merchantId) - 1);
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
    g_last_rx_stan = (int)dto.stan;
    hps_cstr_copy_padded(g_last_rx_tid, ecd_terminal_id_cstr(&dto.terminal_id), 8);
    g_last_rx_tid[8] = '\0';

    /* Step 1 (995): Persist Terminal ID, Merchant ID & Merchant Info (matches Tianyu TabariSwitch.c) */
    if (tr->result.action_code == 0 && op == TXN_OP_GET_TERMINAL_INFO &&
        monitor_ecd_is_matching_response()) {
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
        if (monitor_ecd_is_matching_response() && monitor_ecd_install_working_keys(&dto)) {
            LOG_INFO(LOG_MOD_ECD, "0810/996: working keys verified by KCV");
        } else {
            result = -1;
        }
    }

    txndto_clear_keys(&dto);
    txndto_clear_sensitive(&dto);
    return result;
}

bool monitor_ecd_is_matching_response(void) {
    if (g_last_tx_stan != g_last_rx_stan) {
        LOG_DBG(LOG_MOD_ECD, "Response STAN mismatch: expected=%lu received=%lu",
                (unsigned long)g_last_tx_stan, (unsigned long)g_last_rx_stan);
        return false;
    }
    if (!g_last_tx_is_info && hps_cstr_compare(g_last_tx_tid, g_last_rx_tid) != 0) {
        LOG_DBG(LOG_MOD_ECD, "Response terminal ID mismatch");
        return false;
    }
    return true;
}

#ifndef RELEASE
/* Only fields used by ECD management may appear in a full wire trace. */
static bool monitor_ecd_trace_management_fields(const iso8583_dto_t *message)
{
    size_t i;
    for (i = 0u; i < message->count; ++i) {
        switch (message->fields[i].number) {
        case 3: case 7: case 11: case 12: case 13: case 22: case 24: case 25:
        case 37: case 38: case 39: case 41: case 42: case 48: case 62: case 64:
            break;
        default:
            return false;
        }
    }
    return true;
}

/* DE48 in a response can carry wrapped keys and KCVs. Match its decoded
 * bytes back to the original frame and cover only that wire field's value. */
static bool monitor_ecd_trace_received(const uint8_t *frame, size_t length,
                                       const uint8_t *body, size_t body_len,
                                       const iso8583_field_t *field)
{
    uint8_t redacted[1024];
    size_t i;
    size_t match = body_len;

    if (!field->data || field->length == 0u || field->length > body_len ||
        length > sizeof(redacted)) {
        return false;
    }
    for (i = 10u; i <= body_len - field->length; ++i) {
        if (hps_memcmp(body + i, field->data, field->length) == 0) {
            if (match != body_len) {
                return false;
            }
            match = i;
        }
    }
    if (match == body_len) {
        return false;
    }
    hps_memcpy(redacted, frame, length);
    hps_memset(redacted + (size_t)(body - frame) + match, '*', field->length);
    LOG_HEX(LOG_MOD_NET, "ECD RX frame (DE48 masked)", redacted, length);
    hps_secure_zero(redacted, length);
    return true;
}
#endif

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
    size_t i;
    char stan[7];
    char response[3];
    char process[7];

    if (!frame || !LOG_CHECK_(LOG_MOD_NET, LOG_LVL_DBG)) {
        return;
    }
    LOG_DBG(LOG_MOD_NET, "ECD %s transport=%s bytes=%u framing=%s",
            direction, transport, (unsigned int)length, framed ? "length+payload" : "payload");
    if (length < header_length || frame[prefix] != 0x60u ||
        (framed && ((size_t)frame[0] * 256u + frame[1]) != length - prefix)) {
        return;
    }
    body = frame + body_offset;
    if (body[0] != 0x08u || body[1] != (receive ? 0x10u : 0x00u)) {
        LOG_HEX(LOG_MOD_NET, receive ? "ECD RX header only" : "ECD TX header only", frame, header_length);
        return;
    }
    if (iso8583_message_unpack(&message, hps_bytes_view_make(body, length - body_offset),
                              receive ? &ecd_iso8583_response_profile : &ecd_iso8583_request_profile) != HPS_OK ||
        !monitor_ecd_trace_management_fields(&message) ||
        iso8583_get_str(&message, 3u, process, sizeof(process)) != 6u ||
        hps_cstr_compare(process, "990000") != 0) {
        LOG_HEX(LOG_MOD_NET, receive ? "ECD RX header only" : "ECD TX header only", frame, header_length);
        hps_secure_zero(&message, sizeof(message));
        return;
    }
    iso8583_get_str(&message, 11u, stan, sizeof(stan));
    if (receive) {
        iso8583_get_str(&message, 39u, response, sizeof(response));
        LOG_DBG(LOG_MOD_NET, "ECD RX STAN=%s DE39=%s", stan, response);
        for (i = 0u; i < message.count; ++i) {
            if (message.fields[i].number == 48u) {
                if (!monitor_ecd_trace_received(frame, length, body, length - body_offset,
                                                &message.fields[i])) {
                    LOG_HEX(LOG_MOD_NET, "ECD RX header only (DE48 could not be isolated)", frame, header_length);
                }
                hps_secure_zero(&message, sizeof(message));
                return;
            }
        }
        LOG_HEX(LOG_MOD_NET, "ECD RX management frame", frame, length);
    } else {
        LOG_DBG(LOG_MOD_NET, "ECD TX STAN=%s", stan);
        LOG_HEX(LOG_MOD_NET, "ECD TX management frame", frame, length);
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
