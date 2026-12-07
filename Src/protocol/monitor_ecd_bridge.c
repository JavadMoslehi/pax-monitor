#include "protocol/monitor_ecd_bridge.h"
#include "hps/memory/hps_memory.h"
#include "pal/pal_system.h"
#include "app/debug.h"
#include "config/terminal_config.h"
#include "crypto/des.h"
#include "hal/device/hal_hw_spec.h"
#include "hps/container/hps_containers.h"
#include "hps/iso8583/iso8583_engine.h"
#include "ecd/ecd_transaction_dto.h"
#include "ecd/ecd_switch_codec.h"
#include <string.h>
#include <stdlib.h>

extern void calculate_mac_data(unsigned char *_result_mac, unsigned char *_Data, int _data_len, unsigned char *_Key);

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
    char k1[16 + 1];
    char k2[16 + 1];
    char blk1[16 + 1];
    char blk2[16 + 1];

    memset(out_plain_hex32, 0, 33);
    if (!enc_hex32 || !key_hex32 || strlen(enc_hex32) < 32 || strlen(key_hex32) < 32) {
        return;
    }

    memset(k1, 0, sizeof(k1));
    memset(k2, 0, sizeof(k2));
    memset(blk1, 0, sizeof(blk1));
    memset(blk2, 0, sizeof(blk2));

    memcpy(k1, key_hex32, 16);
    memcpy(k2, key_hex32 + 16, 16);
    memcpy(blk1, enc_hex32, 16);
    memcpy(blk2, enc_hex32 + 16, 16);

    des_decrypte((unsigned char *)blk1, (unsigned char *)k1);
    des_encrypte((unsigned char *)blk1, (unsigned char *)k2);
    des_decrypte((unsigned char *)blk1, (unsigned char *)k1);

    des_decrypte((unsigned char *)blk2, (unsigned char *)k1);
    des_encrypte((unsigned char *)blk2, (unsigned char *)k2);
    des_decrypte((unsigned char *)blk2, (unsigned char *)k1);

    memcpy(out_plain_hex32, blk1, 16);
    memcpy(out_plain_hex32 + 16, blk2, 16);
    out_plain_hex32[32] = '\0';

    hps_secure_zero(k1, sizeof(k1));
    hps_secure_zero(k2, sizeof(k2));
    hps_secure_zero(blk1, sizeof(blk1));
    hps_secure_zero(blk2, sizeof(blk2));
}

/* MAC callback matching Tianyu reqMac(): 1C1C...1C for 0800, macKey for financial */
static bool monitor_ecd_mac_cb(const iso_u8_t *data, size_t data_len, iso_u8_t out_mac[8], void *ctx) {
    txn_op_type_t op = *(txn_op_type_t *)ctx;
    char key_hex[33];
    iso_u8_t key_bin[16];

    memset(key_hex, 0, sizeof(key_hex));
    memset(key_bin, 0, sizeof(key_bin));

    if (op == TXN_OP_GET_TERMINAL_INFO || op == TXN_OP_GET_TERMINAL_KEYS) {
        terminal_config_get_test_key(key_hex, sizeof(key_hex));
    } else {
        terminal_config_get_mac_key(key_hex, sizeof(key_hex));
    }
    if (strlen(key_hex) < 32) {
        strcpy(key_hex, "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
    }
    if (iso_hex_to_bin(key_hex, 32, key_bin, 16) != 16) {
        hps_secure_zero(key_hex, sizeof(key_hex));
        return false;
    }

    calculate_mac_data(out_mac, (unsigned char *)data, (int)data_len, key_bin);

    hps_secure_zero(key_hex, sizeof(key_hex));
    hps_secure_zero(key_bin, sizeof(key_bin));
    return true;
}

static txn_op_type_t map_monitor_op(const Transaction *tr) {
    switch (tr->c_iso_msg_type) {
    case isoManagement:
        return (tr->process_code == ECD_MGMT_PROC_GET_KEYS)
               ? TXN_OP_GET_TERMINAL_KEYS : TXN_OP_GET_TERMINAL_INFO;
    case isoBalanceInquiry:  return TXN_OP_BALANCE_INQUIRY;
    case isoSale:
    case isoSalewID:
    case isoSale:    return TXN_OP_PURCHASE;
    case isoVerify:
    case isoSale:       return TXN_OP_PURCHASE_CONFIRM;
    case isoReversal:
    case isoSale:     return TXN_OP_PURCHASE_REVERSAL;
    case isoDirectCharge:    return TXN_OP_TOPUP;
    case isoNormalCharge:    return TXN_OP_VOUCHER;
    case isoVerifyCharge:    return (tr->saleId[0] == '0' && tr->saleId[1] == '9')
                                    ? TXN_OP_TOPUP_CONFIRM : TXN_OP_VOUCHER_CONFIRM;
    case isoReversalCharge:  return (tr->saleId[0] == '0' && tr->saleId[1] == '9')
                                    ? TXN_OP_TOPUP_REVERSAL : TXN_OP_VOUCHER_REVERSAL;
    case isoBillPayment:     return TXN_OP_BILL;
    default:                 return TXN_OP_NONE;
    }
}

static const char *map_operator_code(operator op) {
    switch (op) {
    case OPERATOR_MCI: return "0091";
    case OPERATOR_MTN: return "0935";
    case OPERATOR_RTL: return "0921";
    default:           return "0091";
    }
}

int monitor_ecd_pack_message(iso8583_message *msg, Transaction *tr) {
    transaction_dto_t dto;
    iso_u8_t wire_buf[1024];
    size_t wire_len = 0;
    unsigned char sn_raw[40];
    char dt_buf[9];
    char pan_tmp[20];
    iso_u8_t pin_bin[8];
    txn_op_type_t op;
    char *tid_cfg = NULL;

    if (!msg || !msg->data || !tr) return -1;
    op = map_monitor_op(tr);
    if (op == TXN_OP_NONE) return -1;

    memset(sn_raw, 0, sizeof(sn_raw));
    txndto_init(&dto, op);
    ecd_nii_set(&dto.nii, "129");
    ecd_app_info_set(&dto.app_info, "BPS3.18");
    ecd_device_info_set(&dto.device_info, "0021PAX S90");
    if (terminalConfig.netSetting.lan.local_ip[0] != '\0') {
        ecd_ip_addr_set(&dto.terminal_ip, terminalConfig.netSetting.lan.local_ip);
    } else {
        ecd_ip_addr_set(&dto.terminal_ip, "192.168.1.50");
    }

    pal_system_read_sn(sn_raw);
    ecd_serial_number_set(&dto.serial_number, (const char *)sn_raw);

    tid_cfg = terminal_config_get_main_terminal_id();
    if (tr->terminalId[0] != '\0') {
        ecd_terminal_id_set(&dto.terminal_id, tr->terminalId);
    } else if (tid_cfg && tid_cfg[0] != '\0') {
        ecd_terminal_id_set(&dto.terminal_id, tid_cfg);
        strncpy(tr->terminalId, tid_cfg, sizeof(tr->terminalId) - 1);
    }

    if (tr->trace_number <= 0) {
        tr->trace_number = ++terminalConfig.transactionSetting.current_trace_number;
    }
    dto.stan = (iso_u32_t)tr->trace_number;

    /* DateTime fields in Inc/DateTime.h: year, month, day, hour, minutes, seconds */
    write_2d(&dt_buf[0], (int)tr->gregorianDateTime.hour);
    write_2d(&dt_buf[2], (int)tr->gregorianDateTime.minutes);
    write_2d(&dt_buf[4], (int)tr->gregorianDateTime.seconds);
    dt_buf[6] = '\0';
    ecd_local_time_set(&dto.local_time, dt_buf);

    write_2d(&dt_buf[0], (int)tr->gregorianDateTime.month);
    write_2d(&dt_buf[2], (int)tr->gregorianDateTime.day);
    dt_buf[4] = '\0';
    ecd_local_date_set(&dto.local_date, dt_buf);

    write_4d(&dt_buf[0], (int)tr->gregorianDateTime.year);
    write_2d(&dt_buf[4], (int)tr->gregorianDateTime.month);
    write_2d(&dt_buf[6], (int)tr->gregorianDateTime.day);
    dt_buf[8] = '\0';
    ecd_orig_date_set(&dto.orig_date_yyyymmdd, dt_buf);

    if (tr->track2[0] != '\0') {
        ecd_track2_set(&dto.track2, tr->track2);
        if (txndto_extract_pan_from_track2(tr->track2, pan_tmp, sizeof(pan_tmp))) {
            ecd_pan_set(&dto.pan, pan_tmp);
            hps_secure_zero(pan_tmp, sizeof(pan_tmp));
        }
    }

    if (strlen(tr->encrypted_pin1) == 16) {
        if (iso_hex_to_bin(tr->encrypted_pin1, 16, pin_bin, 8) == 8) {
            if (ecd_pin_block_set_exact(&dto.pin_block, pin_bin, 8) == HPS_OK) {
                dto.has_pin_block = true;
            }
            hps_secure_zero(pin_bin, sizeof(pin_bin));
        }
    }

    if (tr->amount[0] != '\0')          ecd_amount_set(&dto.amount, tr->amount);
    if (tr->reference_number[0] != '\0') ecd_rrn_set(&dto.rrn, tr->reference_number);
    if (tr->billId[0] != '\0')          ecd_bill_id_set(&dto.bill_id, tr->billId);
    if (tr->payId[0] != '\0')           ecd_pay_id_set(&dto.pay_id, tr->payId);
    if (tr->saleId[0] != '\0')          ecd_mobile_number_set(&dto.mobile_number, tr->saleId);
    ecd_operator_code_set(&dto.operator_code, map_operator_code(tr->OperatorType));

    if (!ecd_switch_pack_wire(&dto, monitor_ecd_mac_cb, &op, wire_buf, sizeof(wire_buf), &wire_len)) {
        LOG_ERR(LOG_MOD_ECD, "ecd_switch_pack_wire failed (op=%d, sn='%s')", (int)op, ecd_serial_number_cstr(&dto.serial_number));
        txndto_clear_sensitive(&dto);
        return -1;
    }
    LOG_INFO(LOG_MOD_ECD, "PACK op=%d stan=%u tid='%s' sn='%s' wire=%uB",
             (int)op, (unsigned int)dto.stan, ecd_terminal_id_cstr(&dto.terminal_id),
             ecd_serial_number_cstr(&dto.serial_number), (unsigned int)wire_len);
    LOG_HEX(LOG_MOD_ECD, "TX ECD", wire_buf, wire_len);

    /* net.c / wl.c prepend the 2-byte length themselves, so copy payload starting at wire_buf + 2 */
    if (wire_len <= 2 || (wire_len - 2) > msg->number_of_bytes_in_data) {
        txndto_clear_sensitive(&dto);
        return -1;
    }

    memcpy(msg->data, wire_buf + 2, wire_len - 2);
    msg->current_position = (unsigned short)(wire_len - 2);
    msg->number_of_bytes_in_data = msg->current_position;

    g_last_tx_stan = tr->trace_number;
    strncpy(g_last_tx_tid, ecd_terminal_id_cstr(&dto.terminal_id), 8);
    g_last_tx_tid[8] = '\0';
    g_last_tx_is_info = (op == TXN_OP_GET_TERMINAL_INFO);

    txndto_clear_sensitive(&dto);
    return (int)msg->current_position;
}

int monitor_ecd_unpack_message(const unsigned char *res, int len, Transaction *tr) {
    transaction_dto_t dto;
    txn_op_type_t op;
    char test_key[33];
    char plain_key[33];

    if (!res || len <= 0 || !tr) return -1;
    op = map_monitor_op(tr);
    txndto_init(&dto, op);

    LOG_HEX(LOG_MOD_ECD, "RX ECD", res, (size_t)len);
    if (!ecd_switch_unpack_wire(res, (size_t)len, false, &dto)) {
        LOG_ERR(LOG_MOD_ECD, "ecd_switch_unpack_wire failed (op=%d, len=%d)", (int)op, len);
        return -1;
    }
    LOG_INFO(LOG_MOD_ECD, "UNPACK op=%d rc='%s' tid='%s' mid='%s' rrn='%s'",
             (int)op, ecd_response_code_cstr(&dto.response_code), ecd_terminal_id_cstr(&dto.terminal_id),
             ecd_merchant_id_cstr(&dto.merchant_id), ecd_rrn_cstr(&dto.rrn));

    tr->actionCode = !ecd_response_code_is_empty(&dto.response_code)
                     ? atoi((char *)ecd_response_code_cstr(&dto.response_code)) : -1;

    if (!ecd_rrn_is_empty(&dto.rrn)) {
        strncpy(tr->reference_number, ecd_rrn_cstr(&dto.rrn), sizeof(tr->reference_number) - 1);
    }
    if (!ecd_auth_code_is_empty(&dto.auth_code)) {
        strncpy(tr->sz_aut_id_res, ecd_auth_code_cstr(&dto.auth_code), sizeof(tr->sz_aut_id_res) - 1);
    }
    if (!ecd_terminal_id_is_empty(&dto.terminal_id)) {
        strncpy(tr->terminalId, ecd_terminal_id_cstr(&dto.terminal_id), sizeof(tr->terminalId) - 1);
    }
    if (!ecd_merchant_id_is_empty(&dto.merchant_id)) {
        strncpy(tr->merchantId, ecd_merchant_id_cstr(&dto.merchant_id), sizeof(tr->merchantId) - 1);
    }
    if (!ecd_balance_is_empty(&dto.avail_balance)) {
        strncpy(tr->balance, ecd_balance_cstr(&dto.avail_balance), sizeof(tr->balance) - 1);
    }
    if (!ecd_voucher_code_is_empty(&dto.out_voucher_serial)) {
        strncpy(tr->serial_code, ecd_voucher_code_cstr(&dto.out_voucher_serial), sizeof(tr->serial_code) - 1);
    }
    if (!ecd_voucher_code_is_empty(&dto.out_voucher_pin)) {
        strncpy(tr->charge_code, ecd_voucher_code_cstr(&dto.out_voucher_pin), sizeof(tr->charge_code) - 1);
    }
    if (!ecd_raw_de48_is_empty(&dto.raw_de48)) {
        size_t copy_n = ecd_raw_de48_len(&dto.raw_de48);
        if (copy_n >= sizeof(tr->field48)) copy_n = sizeof(tr->field48) - 1;
        memcpy(tr->field48, ecd_raw_de48_const_data(&dto.raw_de48), copy_n);
        tr->field48[copy_n] = '\0';
    }

    g_last_rx_stan = tr->trace_number;
    strncpy(g_last_rx_tid, ecd_terminal_id_cstr(&dto.terminal_id), 8);
    g_last_rx_tid[8] = '\0';

    /* Step 1 (995): Persist Terminal ID, Merchant ID & Merchant Info (matches Tianyu TabariSwitch.c) */
    if (tr->actionCode == 0 && op == TXN_OP_GET_TERMINAL_INFO) {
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
            strcpy(terminalConfig.netSetting.gprs.host_ip, ecd_ip_addr_cstr(&dto.out_switch_ip));
            strcpy(terminalConfig.netSetting.lan.host_ip,  ecd_ip_addr_cstr(&dto.out_switch_ip));
        }
        if (!ecd_switch_port_is_empty(&dto.out_switch_port)) {
            unsigned short p = (unsigned short)atoi(ecd_switch_port_cstr(&dto.out_switch_port));
            if (p > 0) {
                terminalConfig.netSetting.gprs.host_port = p;
                terminalConfig.netSetting.lan.host_port  = p;
            }
        }
#endif
        terminal_config_save_file();
    } else if (tr->actionCode == 0 && op == TXN_OP_GET_TERMINAL_KEYS) {
        /* Step 2 (996): 3DES decrypt tags 45/46/47 using testKey (1C1C...1C) */
        memset(test_key, 0, sizeof(test_key));
        memset(plain_key, 0, sizeof(plain_key));
        terminal_config_get_test_key(test_key, sizeof(test_key));
        if (strlen(test_key) < 32) {
            strcpy(test_key, "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
        }

        if (ecd_key_hex_len(&dto.out_mac_key_hex) == 32u) {
            monitor_ecd_3des_decrypt_hex32(ecd_key_hex_cstr(&dto.out_mac_key_hex), test_key, plain_key);
            terminal_config_set_mac_key(plain_key);
        }
        if (ecd_key_hex_len(&dto.out_pin_key_hex) == 32u) {
            monitor_ecd_3des_decrypt_hex32(ecd_key_hex_cstr(&dto.out_pin_key_hex), test_key, plain_key);
            terminal_config_set_pin_block_key(plain_key);
        }
        if (ecd_key_hex_len(&dto.out_data_key_hex) == 32u) {
            monitor_ecd_3des_decrypt_hex32(ecd_key_hex_cstr(&dto.out_data_key_hex), test_key, plain_key);
            terminal_config_set_data_key(plain_key);
        }
        hps_secure_zero(test_key, sizeof(test_key));
        hps_secure_zero(plain_key, sizeof(plain_key));
        terminal_config_save_file();
    }

    txndto_clear_keys(&dto);
    txndto_clear_sensitive(&dto);
    return 0;
}

bool monitor_ecd_is_matching_response(void) {
    if (g_last_tx_is_info) {
        return (g_last_tx_stan == g_last_rx_stan);
    }
    return (g_last_tx_stan == g_last_rx_stan) &&
           (strcmp(g_last_tx_tid, g_last_rx_tid) == 0);
}
