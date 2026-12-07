#include "ecd/ecd_switch_codec.h"

#define ISO_DEF(num, maxl, ltype, lfmt, vfmt, pad) \
    { \
        .number   = (iso_u16_t)(num), \
        .max_len  = (iso_u16_t)(maxl), \
        .len_type = (ltype), \
        .len_fmt  = (lfmt), \
        .val_fmt  = (vfmt), \
        .pad_mode = (pad) \
    }
#include "hps/memory/hps_memory.h"
#include "ecd/ecd_tlv.h"
#include <string.h>

const iso_field_def_t ECD_SWITCH_FIELD_DEFS[] = {
    ISO_DEF(  2,  19, ISO_LEN_LLVAR,  ISO_FMT_BCD,    ISO_FMT_BCD,    ISO_PAD_RIGHT_F    ),
    ISO_DEF(  3,   6, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF(  4,  12, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF(  5,  12, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF(  6,  12, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF(  7,  10, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF(  9,   8, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 10,   8, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 11,   6, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 12,   6, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 13,   4, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 14,   4, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 22,   3, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 24,   3, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 25,   2, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BCD,    ISO_PAD_LEFT_ZERO  ),
    ISO_DEF( 35,  37, ISO_LEN_LLVAR,  ISO_FMT_BCD,    ISO_FMT_BCD,    ISO_PAD_RIGHT_F    ),
    ISO_DEF( 37,  12, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_ASCII,  ISO_PAD_RIGHT_SPACE),
    ISO_DEF( 38,   6, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_ASCII,  ISO_PAD_RIGHT_SPACE),
    ISO_DEF( 39,   2, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 41,   8, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_ASCII,  ISO_PAD_RIGHT_SPACE),
    ISO_DEF( 42,  15, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_ASCII,  ISO_PAD_RIGHT_SPACE),
    ISO_DEF( 44,  99, ISO_LEN_LLLVAR, ISO_FMT_BCD,    ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 48, 999, ISO_LEN_LLLVAR, ISO_FMT_BCD,    ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 49,   3, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 50,   3, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 51,   3, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 52,   8, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BINARY, ISO_PAD_NONE       ),
    ISO_DEF( 54, 120, ISO_LEN_LLLVAR, ISO_FMT_BCD,    ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 55, 999, ISO_LEN_LLLVAR, ISO_FMT_BCD,    ISO_FMT_BINARY, ISO_PAD_NONE       ),
    ISO_DEF( 62, 999, ISO_LEN_LLLVAR, ISO_FMT_BCD,    ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 63, 999, ISO_LEN_LLLVAR, ISO_FMT_BCD,    ISO_FMT_ASCII,  ISO_PAD_NONE       ),
    ISO_DEF( 64,   8, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BINARY, ISO_PAD_NONE       ),
    ISO_DEF(128,   8, ISO_LEN_FIXED,  ISO_FMT_ASCII,  ISO_FMT_BINARY, ISO_PAD_NONE       )
};

const size_t ECD_SWITCH_FIELD_DEFS_COUNT = HPS_ARR_LEN(ECD_SWITCH_FIELD_DEFS);

typedef struct {
    txn_op_type_t op;
    char          mti[5];
    char          proc[7];
    char          func[4];
} ecd_op_meta_t;

static const ecd_op_meta_t ECD_OP_TABLE[] = {
    { .op = TXN_OP_GET_TERMINAL_INFO, .mti = "0800", .proc = "990000", .func = "995" },
    { .op = TXN_OP_GET_TERMINAL_KEYS, .mti = "0800", .proc = "990000", .func = "996" },
    { .op = TXN_OP_BALANCE_INQUIRY,   .mti = "0100", .proc = "310000", .func = "108" },
    { .op = TXN_OP_PURCHASE,          .mti = "0200", .proc = "000000", .func = "200" },
    { .op = TXN_OP_PURCHASE_CONFIRM,  .mti = "0220", .proc = "000000", .func = "215" },
    { .op = TXN_OP_PURCHASE_REVERSAL, .mti = "0420", .proc = "000000", .func = "400" },
    { .op = TXN_OP_TOPUP,             .mti = "0200", .proc = "500000", .func = "284" },
    { .op = TXN_OP_TOPUP_CONFIRM,     .mti = "0220", .proc = "500000", .func = "215" },
    { .op = TXN_OP_TOPUP_REVERSAL,    .mti = "0420", .proc = "500000", .func = "400" },
    { .op = TXN_OP_VOUCHER,           .mti = "0200", .proc = "500000", .func = "282" },
    { .op = TXN_OP_VOUCHER_CONFIRM,   .mti = "0220", .proc = "500000", .func = "215" },
    { .op = TXN_OP_VOUCHER_REVERSAL,  .mti = "0420", .proc = "500000", .func = "400" },
    { .op = TXN_OP_BILL,              .mti = "0200", .proc = "500000", .func = "280" },
    { .op = TXN_OP_BILL_CONFIRM,      .mti = "0220", .proc = "500000", .func = "215" },
    { .op = TXN_OP_BILL_REVERSAL,     .mti = "0420", .proc = "500000", .func = "400" }
};

static void u32_to_zpad_dec(iso_u32_t val, int width, char *out) {
    for (int i = width - 1; i >= 0; --i) {
        out[i] = (char)('0' + (val % 10u));
        val /= 10u;
    }
    out[width] = '\0';
}

bool ecd_switch_get_op_codes(txn_op_type_t op,
                             char out_req_mti[5],
                             char out_proc_code[7],
                             char out_func_code[4]) {
    for (size_t i = 0u; i < HPS_ARR_LEN(ECD_OP_TABLE); ++i) {
        if (ECD_OP_TABLE[i].op == op) {
            if (out_req_mti)   memcpy(out_req_mti,   ECD_OP_TABLE[i].mti,  5u);
            if (out_proc_code) memcpy(out_proc_code, ECD_OP_TABLE[i].proc, 7u);
            if (out_func_code) memcpy(out_func_code, ECD_OP_TABLE[i].func, 4u);
            return true;
        }
    }
    return false;
}

static void left_pad_str(const char *src, char pad_ch, size_t width, char *dst, size_t dst_cap) {
    if (dst_cap <= width) return;
    const size_t slen = src ? strlen(src) : 0u;
    if (slen >= width) {
        memcpy(dst, src + (slen - width), width);
    } else {
        const size_t pad = width - slen;
        memset(dst, (unsigned char)pad_ch, pad);
        if (slen > 0u) memcpy(dst + pad, src, slen);
    }
    dst[width] = '\0';
}

static void build_tpdu(const char *nii_str, iso_u8_t out_tpdu[5]) {
    char nii4[5];
    iso_u8_t nii_bin[2] = { 0x01, 0x29 };
    left_pad_str((nii_str && nii_str[0]) ? nii_str : "129", '0', 4u, nii4, sizeof(nii4));
    iso_hex_to_bin(nii4, 4u, nii_bin, 2u);
    out_tpdu[0] = 0x60;
    out_tpdu[1] = nii_bin[0];
    out_tpdu[2] = nii_bin[1];
    out_tpdu[3] = nii_bin[0];
    out_tpdu[4] = nii_bin[1];
}

static bool is_confirm_op(txn_op_type_t op) {
    return (op == TXN_OP_PURCHASE_CONFIRM ||
            op == TXN_OP_TOPUP_CONFIRM ||
            op == TXN_OP_VOUCHER_CONFIRM ||
            op == TXN_OP_BILL_CONFIRM);
}

static bool is_reversal_op(txn_op_type_t op) {
    return (op == TXN_OP_PURCHASE_REVERSAL ||
            op == TXN_OP_TOPUP_REVERSAL ||
            op == TXN_OP_VOUCHER_REVERSAL ||
            op == TXN_OP_BILL_REVERSAL);
}

static bool is_config_op(txn_op_type_t op) {
    return (op == TXN_OP_GET_TERMINAL_INFO || op == TXN_OP_GET_TERMINAL_KEYS);
}

static bool build_de48_tlv(const transaction_dto_t *HPS_RESTRICT dto, char *HPS_RESTRICT out_de48, size_t out_cap) {
    ecd_tlv_list_t list;
    ecd_tlv_init(&list);

    const char *conn = !ecd_conn_type_is_empty(&dto->conn_type) ? ecd_conn_type_cstr(&dto->conn_type) : "02";
    const char *lang = !ecd_lang_code_is_empty(&dto->lang_code) ? ecd_lang_code_cstr(&dto->lang_code) : "00";

    if (dto->op == TXN_OP_BILL || dto->op == TXN_OP_BILL_CONFIRM || dto->op == TXN_OP_BILL_REVERSAL) {
        char pad18[19];
        if (!ecd_pay_id_is_empty(&dto->pay_id)) {
            left_pad_str(ecd_pay_id_cstr(&dto->pay_id), '0', 18u, pad18, sizeof(pad18));
            ecd_tlv_add_str(&list, 0x13, pad18);
        }
        ecd_tlv_add_str(&list, 0x40, conn);
        if (!ecd_bill_id_is_empty(&dto->bill_id)) {
            left_pad_str(ecd_bill_id_cstr(&dto->bill_id), '0', 18u, pad18, sizeof(pad18));
            ecd_tlv_add_str(&list, 0x12, pad18);
        }
        ecd_tlv_add_str(&list, 0x01, lang);
        ecd_tlv_add_str(&list, 0x08, !ecd_operator_code_is_empty(&dto->operator_code)
                                     ? ecd_operator_code_cstr(&dto->operator_code) : "0001");
    } else if (dto->op == TXN_OP_TOPUP || dto->op == TXN_OP_TOPUP_CONFIRM || dto->op == TXN_OP_TOPUP_REVERSAL) {
        ecd_tlv_add_str(&list, 0x40, conn);
        if (!ecd_mobile_number_is_empty(&dto->mobile_number)) {
            ecd_tlv_add_str(&list, 0x37, ecd_mobile_number_cstr(&dto->mobile_number));
        }
        ecd_tlv_add_str(&list, 0x01, lang);
        if (!ecd_operator_code_is_empty(&dto->operator_code)) {
            ecd_tlv_add_str(&list, 0x08, ecd_operator_code_cstr(&dto->operator_code));
        }
    } else if (dto->op == TXN_OP_VOUCHER || dto->op == TXN_OP_VOUCHER_CONFIRM || dto->op == TXN_OP_VOUCHER_REVERSAL) {
        ecd_tlv_add_str(&list, 0x40, conn);
        ecd_tlv_add_str(&list, 0x01, lang);
        if (!ecd_operator_code_is_empty(&dto->operator_code)) {
            ecd_tlv_add_str(&list, 0x08, ecd_operator_code_cstr(&dto->operator_code));
        }
    } else {
        ecd_tlv_add_str(&list, 0x40, conn);
        ecd_tlv_add_str(&list, 0x01, lang);
    }

    if (is_confirm_op(dto->op) && !ecd_orig_date_is_empty(&dto->orig_date_yyyymmdd)) {
        ecd_tlv_add_str(&list, 0x24, ecd_orig_date_cstr(&dto->orig_date_yyyymmdd));
    }
    if (!ecd_app_info_is_empty(&dto->app_info)) {
        ecd_tlv_add_str(&list, 0x43, ecd_app_info_cstr(&dto->app_info));
    }
    ecd_tlv_add_str(&list, 0x6D, "0");
    if (!ecd_ip_addr_is_empty(&dto->terminal_ip)) {
        ecd_tlv_add_str(&list, 0x35, ecd_ip_addr_cstr(&dto->terminal_ip));
    }
    if (!ecd_device_info_is_empty(&dto->device_info)) {
        ecd_tlv_add_str(&list, 0x44, ecd_device_info_cstr(&dto->device_info));
    }
    ecd_tlv_add_str(&list, 0x6C, "0");

    return (ecd_tlv_serialize(&list, out_de48, out_cap) > 0u);
}

bool ecd_switch_pack_wire(const transaction_dto_t *HPS_RESTRICT dto,
                          iso_mac_fn_t mac_fn, void *mac_ctx,
                          iso_u8_t *HPS_RESTRICT out_wire, size_t out_cap, size_t *HPS_RESTRICT out_len) {
    if (!dto || !out_wire || !out_len) return false;

    char mti[5], proc[7], func[4];
    if (!ecd_switch_get_op_codes(dto->op, mti, proc, func)) return false;

    iso8583_t msg;
    iso8583_init(&msg);
    iso8583_set_mti(&msg, ISO_FMT_BCD, mti);
    iso8583_set_bitmap_format(&msg, ISO_FMT_BINARY);

    bool ok = true;
    char pan_local[20] = { 0 };
    if (!ecd_pan_is_empty(&dto->pan)) {
        strncpy(pan_local, ecd_pan_cstr(&dto->pan), sizeof(pan_local) - 1u);
        pan_local[sizeof(pan_local) - 1u] = '\0';
    } else if (!ecd_track2_is_empty(&dto->track2)) {
        txndto_extract_pan_from_track2(ecd_track2_cstr(&dto->track2), pan_local, sizeof(pan_local));
    }

    if (!is_config_op(dto->op) && pan_local[0]) {
        ok = ok && iso8583_put_str(&msg, 2, pan_local);
    }
    hps_secure_zero(pan_local, sizeof(pan_local));

    ok = ok && iso8583_put_str(&msg, 3, proc);

    if (!is_config_op(dto->op) && dto->op != TXN_OP_BALANCE_INQUIRY) {
        const char *amt = !ecd_amount_is_empty(&dto->amount) ? ecd_amount_cstr(&dto->amount) : "0";
        ok = ok && iso8583_put_str(&msg, 4, amt);
    }

    char stan_str[7];
    u32_to_zpad_dec(dto->stan % 1000000u, 6, stan_str);
    ok = ok && iso8583_put_str(&msg, 11, stan_str);
    ok = ok && iso8583_put_str(&msg, 12, !ecd_local_time_is_empty(&dto->local_time) ? ecd_local_time_cstr(&dto->local_time) : "000000");
    ok = ok && iso8583_put_str(&msg, 13, !ecd_local_date_is_empty(&dto->local_date) ? ecd_local_date_cstr(&dto->local_date) : "0101");

    const char *nii_str = !ecd_nii_is_empty(&dto->nii) ? ecd_nii_cstr(&dto->nii) : "129";
    ok = ok && iso8583_put_str(&msg, 22, !ecd_entry_mode_is_empty(&dto->entry_mode) ? ecd_entry_mode_cstr(&dto->entry_mode) : "021");
    ok = ok && iso8583_put_str(&msg, 24, nii_str);
    ok = ok && iso8583_put_str(&msg, 25, is_config_op(dto->op) ? "29" : "10");

    if (!is_config_op(dto->op) && !is_confirm_op(dto->op) && !is_reversal_op(dto->op)) {
        if (!ecd_track2_is_empty(&dto->track2)) {
            ok = ok && iso8583_put_str(&msg, 35, ecd_track2_cstr(&dto->track2));
        }
    }

    if (is_confirm_op(dto->op) && !ecd_rrn_is_empty(&dto->rrn)) {
        ok = ok && iso8583_put_str(&msg, 37, ecd_rrn_cstr(&dto->rrn));
    }

    if (dto->op != TXN_OP_GET_TERMINAL_INFO && !ecd_terminal_id_is_empty(&dto->terminal_id)) {
        ok = ok && iso8583_put_str(&msg, 41, ecd_terminal_id_cstr(&dto->terminal_id));
    }

    if (!ecd_raw_de48_is_empty(&dto->raw_de48)) {
        ok = ok && iso8583_put_bytes(&msg, 48,
                                     (const iso_u8_t *)ecd_raw_de48_const_data(&dto->raw_de48),
                                     (iso_u16_t)ecd_raw_de48_len(&dto->raw_de48));
    } else {
        char de48_buf[512];
        ok = ok && build_de48_tlv(dto, de48_buf, sizeof(de48_buf));
        ok = ok && iso8583_put_str(&msg, 48, de48_buf);
    }

    if (!is_config_op(dto->op)) {
        ok = ok && iso8583_put_str(&msg, 49, "364");
    }

    if (!is_config_op(dto->op) && !is_confirm_op(dto->op) && !is_reversal_op(dto->op)) {
        if (dto->has_pin_block) {
            ok = ok && iso8583_put_bytes(&msg, 52, dto->pin_block.data, (iso_u16_t)ecd_pin_block_size());
        }
    }

    char sn12[13];
    left_pad_str(ecd_serial_number_cstr(&dto->serial_number), '0', 12u, sn12, sizeof(sn12));
    const char *pcode = !ecd_pos_code_is_empty(&dto->pos_code) ? ecd_pos_code_cstr(&dto->pos_code) : "14";
    char de62_buf[32];
    de62_buf[0] = pcode[0];
    de62_buf[1] = pcode[1] ? pcode[1] : '4';
    memcpy(&de62_buf[2], func, 3u);
    memcpy(&de62_buf[5], sn12, 12u);
    de62_buf[17] = '\0';
    ok = ok && iso8583_put_str(&msg, 62, de62_buf);

    if (!ok) {
        hps_secure_zero(&msg, sizeof(msg));
        return false;
    }

    iso_u8_t tpdu[5];
    build_tpdu(nii_str, tpdu);
    const bool packed = iso8583_wire_pack(&msg, ECD_SWITCH_FIELD_DEFS, ECD_SWITCH_FIELD_DEFS_COUNT,
                                          true, tpdu, mac_fn, mac_ctx, out_wire, out_cap, out_len);
    hps_secure_zero(&msg, sizeof(msg));
    return packed;
}

bool ecd_switch_unpack_wire(const iso_u8_t *HPS_RESTRICT in_wire, size_t in_len,
                            bool has_2byte_len,
                            transaction_dto_t *HPS_RESTRICT io_dto) {
    if (!in_wire || !io_dto) return false;

    iso8583_t msg;
    iso8583_init(&msg);
    iso8583_set_mti(&msg, ISO_FMT_BCD, "0000");
    iso8583_set_bitmap_format(&msg, ISO_FMT_BINARY);

    if (!iso8583_wire_unpack(&msg, ECD_SWITCH_FIELD_DEFS, ECD_SWITCH_FIELD_DEFS_COUNT,
                             has_2byte_len, true, NULL, in_wire, in_len)) {
        return false;
    }

    char tmp_str[64];
    if (iso8583_get_str(&msg, 39, tmp_str, sizeof(tmp_str)) > 0) ecd_response_code_set(&io_dto->response_code, tmp_str);
    if (iso8583_get_str(&msg, 37, tmp_str, sizeof(tmp_str)) > 0) ecd_rrn_set(&io_dto->rrn, tmp_str);
    if (iso8583_get_str(&msg, 38, tmp_str, sizeof(tmp_str)) > 0) ecd_auth_code_set(&io_dto->auth_code, tmp_str);
    if (iso8583_get_str(&msg, 41, tmp_str, sizeof(tmp_str)) > 0) ecd_terminal_id_set(&io_dto->terminal_id, tmp_str);
    if (iso8583_get_str(&msg, 42, tmp_str, sizeof(tmp_str)) > 0) ecd_merchant_id_set(&io_dto->merchant_id, tmp_str);

    if (io_dto->op == TXN_OP_BALANCE_INQUIRY) {
        if (iso8583_get_str(&msg, 4, tmp_str, sizeof(tmp_str)) > 0) {
            ecd_balance_set(&io_dto->avail_balance, tmp_str);
        }
    }

    char de54_str[128];
    const iso_u16_t n54 = iso8583_get_str(&msg, 54, de54_str, sizeof(de54_str));
    if (n54 >= 20) {
        ecd_balance_set_n(&io_dto->avail_balance, &de54_str[8], 12u);
        if (n54 >= 40) {
            ecd_balance_set_n(&io_dto->ledger_balance, &de54_str[28], 12u);
        }
    }

    char de48_str[1024];
    const iso_u16_t n48 = iso8583_get_str(&msg, 48, de48_str, sizeof(de48_str));
    if (n48 > 0) {
        const size_t store_n = (n48 <= ecd_raw_de48_capacity()) ? (size_t)n48 : ecd_raw_de48_capacity();
        ecd_raw_de48_set(&io_dto->raw_de48, de48_str, store_n);

        ecd_tlv_list_t tlv;
        if (ecd_tlv_parse(de48_str, n48, &tlv)) {
            const ecd_tlv_item_t *it = NULL;
            char khex[33];
            char kcv[17];

            if ((it = ecd_tlv_find(&tlv, 0x45)) != NULL && ecd_tlv_extract_key_kcv(it->value, khex, kcv)) {
                ecd_key_hex_set(&io_dto->out_mac_key_hex, khex);
                if (kcv[0]) ecd_kcv_hex_set(&io_dto->out_mac_kcv_hex, kcv);
            }
            if ((it = ecd_tlv_find(&tlv, 0x46)) != NULL && ecd_tlv_extract_key_kcv(it->value, khex, kcv)) {
                ecd_key_hex_set(&io_dto->out_pin_key_hex, khex);
                if (kcv[0]) ecd_kcv_hex_set(&io_dto->out_pin_kcv_hex, kcv);
            }
            if ((it = ecd_tlv_find(&tlv, 0x47)) != NULL && ecd_tlv_extract_key_kcv(it->value, khex, kcv)) {
                ecd_key_hex_set(&io_dto->out_data_key_hex, khex);
                if (kcv[0]) ecd_kcv_hex_set(&io_dto->out_data_kcv_hex, kcv);
            }
            hps_secure_zero(khex, sizeof(khex));
            hps_secure_zero(kcv, sizeof(kcv));

            if ((it = ecd_tlv_find(&tlv, 0x50)) != NULL) ecd_merchant_name_set(&io_dto->out_merchant_name, it->value);
            if ((it = ecd_tlv_find(&tlv, 0x59)) != NULL) ecd_merchant_phone_set(&io_dto->out_merchant_phone, it->value);
            if ((it = ecd_tlv_find(&tlv, 0x60)) != NULL) ecd_postal_code_set(&io_dto->out_postal_code, it->value);
            if ((it = ecd_tlv_find(&tlv, 0x55)) != NULL) ecd_ip_addr_set(&io_dto->out_switch_ip, it->value);
            if ((it = ecd_tlv_find(&tlv, 0x56)) != NULL) ecd_switch_port_set(&io_dto->out_switch_port, it->value);
            if ((it = ecd_tlv_find(&tlv, 0x70)) != NULL) ecd_voucher_code_set(&io_dto->out_voucher_serial, it->value);
            if ((it = ecd_tlv_find(&tlv, 0x71)) != NULL) ecd_voucher_code_set(&io_dto->out_voucher_pin, it->value);
        }
    }

    hps_secure_zero(&msg, sizeof(msg));
    return true;
}
