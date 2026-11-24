#include "../Inc/ecd_switch_codec.h"
#include "../Inc/ecd_tlv.h"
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

const size_t ECD_SWITCH_FIELD_DEFS_COUNT =
    sizeof(ECD_SWITCH_FIELD_DEFS) / sizeof(ECD_SWITCH_FIELD_DEFS[0]);

static void u32_to_zpad_dec(ecd_u32_t val, int width, char *out) {
    int i;
    for (i = width - 1; i >= 0; --i) {
        out[i] = (char)('0' + (val % 10U));
        val /= 10U;
    }
    out[width] = '\0';
}

bool ecd_switch_get_op_codes(txn_op_type_t op,
                             char out_req_mti[5],
                             char out_proc_code[7],
                             char out_func_code[4]) {
    const char *mti = NULL;
    const char *proc = NULL;
    const char *func = NULL;

    switch (op) {
    case TXN_OP_GET_TERMINAL_INFO: mti = "0800"; proc = "990000"; func = "995"; break;
    case TXN_OP_GET_TERMINAL_KEYS: mti = "0800"; proc = "990000"; func = "996"; break;
    case TXN_OP_BALANCE_INQUIRY:   mti = "0100"; proc = "310000"; func = "108"; break;
    case TXN_OP_PURCHASE:          mti = "0200"; proc = "000000"; func = "200"; break;
    case TXN_OP_PURCHASE_CONFIRM:  mti = "0220"; proc = "000000"; func = "215"; break;
    case TXN_OP_PURCHASE_REVERSAL: mti = "0420"; proc = "000000"; func = "400"; break;
    case TXN_OP_TOPUP:             mti = "0200"; proc = "500000"; func = "284"; break;
    case TXN_OP_TOPUP_CONFIRM:     mti = "0220"; proc = "500000"; func = "215"; break;
    case TXN_OP_TOPUP_REVERSAL:    mti = "0420"; proc = "500000"; func = "400"; break;
    case TXN_OP_VOUCHER:           mti = "0200"; proc = "500000"; func = "282"; break;
    case TXN_OP_VOUCHER_CONFIRM:   mti = "0220"; proc = "500000"; func = "215"; break;
    case TXN_OP_VOUCHER_REVERSAL:  mti = "0420"; proc = "500000"; func = "400"; break;
    case TXN_OP_BILL:              mti = "0200"; proc = "500000"; func = "280"; break;
    case TXN_OP_BILL_CONFIRM:      mti = "0220"; proc = "500000"; func = "215"; break;
    case TXN_OP_BILL_REVERSAL:     mti = "0420"; proc = "500000"; func = "400"; break;
    default: return false;
    }

    if (out_req_mti)   strcpy(out_req_mti, mti);
    if (out_proc_code) strcpy(out_proc_code, proc);
    if (out_func_code) strcpy(out_func_code, func);
    return true;
}

static void left_pad_str(const char *src, char pad_ch, size_t width, char *dst, size_t dst_cap) {
    size_t slen = src ? strlen(src) : 0;
    size_t pad = 0;
    if (dst_cap <= width) return;
    if (slen >= width) {
        memcpy(dst, src + (slen - width), width);
    } else {
        pad = width - slen;
        memset(dst, pad_ch, pad);
        if (slen > 0) memcpy(dst + pad, src, slen);
    }
    dst[width] = '\0';
}

static void build_tpdu(const char *nii_str, ecd_u8_t out_tpdu[5]) {
    char nii4[5];
    ecd_u8_t nii_bin[2] = {0x01, 0x29};
    left_pad_str((nii_str && nii_str[0]) ? nii_str : "129", '0', 4, nii4, sizeof(nii4));
    iso_hex_to_bin(nii4, 4, nii_bin, 2);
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

static bool build_de48_tlv(const transaction_dto_t *dto, char *out_de48, size_t out_cap) {
    ecd_tlv_list_t list;
    ecd_tlv_init(&list);

    if (dto->op == TXN_OP_BILL || dto->op == TXN_OP_BILL_CONFIRM || dto->op == TXN_OP_BILL_REVERSAL) {
        char pad18[19];
        if (dto->pay_id[0]) {
            left_pad_str(dto->pay_id, '0', 18, pad18, sizeof(pad18));
            ecd_tlv_add_str(&list, 0x13, pad18);
        }
        ecd_tlv_add_str(&list, 0x40, dto->conn_type[0] ? dto->conn_type : "02");
        if (dto->bill_id[0]) {
            left_pad_str(dto->bill_id, '0', 18, pad18, sizeof(pad18));
            ecd_tlv_add_str(&list, 0x12, pad18);
        }
        ecd_tlv_add_str(&list, 0x01, dto->lang_code[0] ? dto->lang_code : "00");
        ecd_tlv_add_str(&list, 0x08, dto->operator_code[0] ? dto->operator_code : "0001");
    } else if (dto->op == TXN_OP_TOPUP || dto->op == TXN_OP_TOPUP_CONFIRM || dto->op == TXN_OP_TOPUP_REVERSAL) {
        ecd_tlv_add_str(&list, 0x40, dto->conn_type[0] ? dto->conn_type : "02");
        if (dto->mobile_number[0]) {
            ecd_tlv_add_str(&list, 0x37, dto->mobile_number);
        }
        ecd_tlv_add_str(&list, 0x01, dto->lang_code[0] ? dto->lang_code : "00");
        if (dto->operator_code[0]) {
            ecd_tlv_add_str(&list, 0x08, dto->operator_code);
        }
    } else if (dto->op == TXN_OP_VOUCHER || dto->op == TXN_OP_VOUCHER_CONFIRM || dto->op == TXN_OP_VOUCHER_REVERSAL) {
        ecd_tlv_add_str(&list, 0x40, dto->conn_type[0] ? dto->conn_type : "02");
        ecd_tlv_add_str(&list, 0x01, dto->lang_code[0] ? dto->lang_code : "00");
        if (dto->operator_code[0]) {
            ecd_tlv_add_str(&list, 0x08, dto->operator_code);
        }
    } else {
        ecd_tlv_add_str(&list, 0x40, dto->conn_type[0] ? dto->conn_type : "02");
        ecd_tlv_add_str(&list, 0x01, dto->lang_code[0] ? dto->lang_code : "00");
    }

    if (is_confirm_op(dto->op) && dto->orig_date_yyyymmdd[0]) {
        ecd_tlv_add_str(&list, 0x24, dto->orig_date_yyyymmdd);
    }

    if (dto->app_info[0])    ecd_tlv_add_str(&list, 0x43, dto->app_info);
    ecd_tlv_add_str(&list, 0x6D, "0");
    if (dto->terminal_ip[0]) ecd_tlv_add_str(&list, 0x35, dto->terminal_ip);
    if (dto->device_info[0]) ecd_tlv_add_str(&list, 0x44, dto->device_info);
    ecd_tlv_add_str(&list, 0x6C, "0");

    return (ecd_tlv_serialize(&list, out_de48, out_cap) > 0);
}

bool ecd_switch_pack_wire(const transaction_dto_t *dto,
                          iso_mac_fn_t mac_fn, void *mac_ctx,
                          ecd_u8_t *out_wire, size_t out_cap, size_t *out_len) {
    iso8583_t msg;
    char mti[5], proc[7], func[4];
    char stan_str[7];
    char de48_buf[512];
    char de62_buf[32];
    char sn12[13];
    ecd_u8_t tpdu[5];
    char pan_local[20];
    const char *pcode;

    if (!dto || !out_wire || !out_len) return false;
    if (!ecd_switch_get_op_codes(dto->op, mti, proc, func)) return false;

    iso8583_init(&msg);
    iso8583_set_mti(&msg, ISO_FMT_BCD, mti);
    iso8583_set_bitmap_format(&msg, ISO_FMT_BINARY);

    pan_local[0] = '\0';
    if (dto->pan[0]) {
        strncpy(pan_local, dto->pan, sizeof(pan_local) - 1);
        pan_local[sizeof(pan_local) - 1] = '\0';
    } else if (dto->track2[0]) {
        txndto_extract_pan_from_track2(dto->track2, pan_local, sizeof(pan_local));
    }

    if (!is_config_op(dto->op) && pan_local[0]) {
        if (!iso8583_put_str(&msg, 2, pan_local)) return false;
    }

    if (!iso8583_put_str(&msg, 3, proc)) return false;

    if (!is_config_op(dto->op) && dto->op != TXN_OP_BALANCE_INQUIRY) {
        const char *amt = dto->amount[0] ? dto->amount : "0";
        if (!iso8583_put_str(&msg, 4, amt)) return false;
    }

    u32_to_zpad_dec(dto->stan % 1000000UL, 6, stan_str);
    if (!iso8583_put_str(&msg, 11, stan_str)) return false;
    if (!iso8583_put_str(&msg, 12, dto->local_time[0] ? dto->local_time : "000000")) return false;
    if (!iso8583_put_str(&msg, 13, dto->local_date[0] ? dto->local_date : "0101")) return false;

    if (!iso8583_put_str(&msg, 22, dto->entry_mode[0] ? dto->entry_mode : "021")) return false;
    if (!iso8583_put_str(&msg, 24, dto->nii[0] ? dto->nii : "129")) return false;
    if (!iso8583_put_str(&msg, 25, is_config_op(dto->op) ? "29" : "10")) return false;

    if (!is_config_op(dto->op) && !is_confirm_op(dto->op) && !is_reversal_op(dto->op)) {
        if (dto->track2[0]) {
            if (!iso8583_put_str(&msg, 35, dto->track2)) return false;
        }
    }

    if (is_confirm_op(dto->op) && dto->rrn[0]) {
        if (!iso8583_put_str(&msg, 37, dto->rrn)) return false;
    }

    if (dto->op != TXN_OP_GET_TERMINAL_INFO && dto->terminal_id[0]) {
        if (!iso8583_put_str(&msg, 41, dto->terminal_id)) return false;
    }

    if (dto->raw_de48[0]) {
        if (!iso8583_put_str(&msg, 48, dto->raw_de48)) return false;
    } else {
        if (!build_de48_tlv(dto, de48_buf, sizeof(de48_buf))) return false;
        if (!iso8583_put_str(&msg, 48, de48_buf)) return false;
    }

    if (!is_config_op(dto->op)) {
        if (!iso8583_put_str(&msg, 49, "364")) return false;
    }

    if (!is_config_op(dto->op) && !is_confirm_op(dto->op) && !is_reversal_op(dto->op)) {
        if (dto->has_pin_block) {
            if (!iso8583_put_bytes(&msg, 52, dto->pin_block, 8)) return false;
        }
    }

    left_pad_str(dto->serial_number, '0', 12, sn12, sizeof(sn12));
    pcode = dto->pos_code[0] ? dto->pos_code : "14";
    de62_buf[0] = pcode[0];
    de62_buf[1] = pcode[1] ? pcode[1] : '4';
    memcpy(&de62_buf[2], func, 3);
    memcpy(&de62_buf[5], sn12, 12);
    de62_buf[17] = '\0';
    if (!iso8583_put_str(&msg, 62, de62_buf)) return false;

    build_tpdu(dto->nii, tpdu);
    return iso8583_wire_pack(&msg, ECD_SWITCH_FIELD_DEFS, ECD_SWITCH_FIELD_DEFS_COUNT,
                             true, tpdu, mac_fn, mac_ctx, out_wire, out_cap, out_len);
}

bool ecd_switch_unpack_wire(const ecd_u8_t *in_wire, size_t in_len,
                            bool has_2byte_len,
                            transaction_dto_t *io_dto) {
    iso8583_t msg;
    char de48_str[1024];
    char de54_str[128];
    ecd_u16_t n;

    if (!in_wire || !io_dto) return false;
    iso8583_init(&msg);
    iso8583_set_mti(&msg, ISO_FMT_BCD, "0000");
    iso8583_set_bitmap_format(&msg, ISO_FMT_BINARY);

    if (!iso8583_wire_unpack(&msg, ECD_SWITCH_FIELD_DEFS, ECD_SWITCH_FIELD_DEFS_COUNT,
                             has_2byte_len, true, NULL, in_wire, in_len)) {
        return false;
    }

    iso8583_get_str(&msg, 39, io_dto->response_code, sizeof(io_dto->response_code));
    iso8583_get_str(&msg, 37, io_dto->rrn, sizeof(io_dto->rrn));
    iso8583_get_str(&msg, 38, io_dto->auth_code, sizeof(io_dto->auth_code));
    iso8583_get_str(&msg, 41, io_dto->terminal_id, sizeof(io_dto->terminal_id));
    iso8583_get_str(&msg, 42, io_dto->merchant_id, sizeof(io_dto->merchant_id));

    if (io_dto->op == TXN_OP_BALANCE_INQUIRY) {
        iso8583_get_str(&msg, 4, io_dto->avail_balance, sizeof(io_dto->avail_balance));
    }

    n = iso8583_get_str(&msg, 54, de54_str, sizeof(de54_str));
    if (n >= 20) {
        memcpy(io_dto->avail_balance, &de54_str[8], 12);
        io_dto->avail_balance[12] = '\0';
        if (n >= 40) {
            memcpy(io_dto->ledger_balance, &de54_str[28], 12);
            io_dto->ledger_balance[12] = '\0';
        }
    }

    n = iso8583_get_str(&msg, 48, de48_str, sizeof(de48_str));
    if (n > 0) {
        ecd_tlv_list_t tlv;
        strncpy(io_dto->raw_de48, de48_str, sizeof(io_dto->raw_de48) - 1);
        io_dto->raw_de48[sizeof(io_dto->raw_de48) - 1] = '\0';

        if (ecd_tlv_parse(de48_str, n, &tlv)) {
            const ecd_tlv_item_t *it;
            if ((it = ecd_tlv_find(&tlv, 0x45)) != NULL) {
                ecd_tlv_extract_key_kcv(it->value, io_dto->out_mac_key_hex, io_dto->out_mac_kcv_hex);
            }
            if ((it = ecd_tlv_find(&tlv, 0x46)) != NULL) {
                ecd_tlv_extract_key_kcv(it->value, io_dto->out_pin_key_hex, io_dto->out_pin_kcv_hex);
            }
            if ((it = ecd_tlv_find(&tlv, 0x47)) != NULL) {
                ecd_tlv_extract_key_kcv(it->value, io_dto->out_data_key_hex, io_dto->out_data_kcv_hex);
            }
            if ((it = ecd_tlv_find(&tlv, 0x50)) != NULL) {
                strncpy(io_dto->out_merchant_name, it->value, sizeof(io_dto->out_merchant_name) - 1);
            }
            if ((it = ecd_tlv_find(&tlv, 0x59)) != NULL) {
                strncpy(io_dto->out_merchant_phone, it->value, sizeof(io_dto->out_merchant_phone) - 1);
            }
            if ((it = ecd_tlv_find(&tlv, 0x60)) != NULL) {
                strncpy(io_dto->out_postal_code, it->value, sizeof(io_dto->out_postal_code) - 1);
            }
            if ((it = ecd_tlv_find(&tlv, 0x55)) != NULL) {
                strncpy(io_dto->out_switch_ip, it->value, sizeof(io_dto->out_switch_ip) - 1);
            }
            if ((it = ecd_tlv_find(&tlv, 0x56)) != NULL) {
                strncpy(io_dto->out_switch_port, it->value, sizeof(io_dto->out_switch_port) - 1);
            }
            if ((it = ecd_tlv_find(&tlv, 0x70)) != NULL) {
                strncpy(io_dto->out_voucher_serial, it->value, sizeof(io_dto->out_voucher_serial) - 1);
            }
            if ((it = ecd_tlv_find(&tlv, 0x71)) != NULL) {
                strncpy(io_dto->out_voucher_pin, it->value, sizeof(io_dto->out_voucher_pin) - 1);
            }
        }
    }

    return true;
}
