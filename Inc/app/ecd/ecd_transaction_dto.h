#ifndef ECD_TRANSACTION_DTO_H
#define ECD_TRANSACTION_DTO_H

#include "hps/container/hps_containers.h"
#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Domain-specific character policy for ISO Track 2 (digits, '=', 'D', 'd', ';', '?') */


/*
 * Field length constants (single source of truth).
 * Compile-time integer constants for fixed-capacity HPS fields (C99).
 */
#include "app/ecd/ecd_txn_dto_limits_e.h"

/* Compile-time contract checks */
HPS_STATIC_ASSERT(ecd_tid_is_8,         ECD_TERMINAL_ID_LEN == 8);
HPS_STATIC_ASSERT(ecd_mid_is_15,        ECD_MERCHANT_ID_LEN == 15);
HPS_STATIC_ASSERT(ecd_pan_fits_19,      ECD_PAN_LEN >= 19);
HPS_STATIC_ASSERT(ecd_track2_fits_37,   ECD_TRACK2_LEN >= 37);
HPS_STATIC_ASSERT(ecd_pin_block_is_8,   ECD_PIN_BLOCK_BYTES == 8);
HPS_STATIC_ASSERT(ecd_key_hex_is_32,    ECD_KEY_HEX_LEN == 32);

/* ======================================================================
 * Policy-Enforced HPS Field Types
 * Each type validates its allowed alphabet/bounds automatically!
 * ====================================================================== */
#include "app/ecd/ecd_terminal_id.h"
#include "app/ecd/ecd_merchant_id.h"
#include "app/ecd/ecd_serial_number.h"
#include "app/ecd/ecd_pos_code.h"
#include "app/ecd/ecd_nii.h"
#include "app/ecd/ecd_entry_mode.h"
#include "app/ecd/ecd_conn_type.h"
#include "app/ecd/ecd_lang_code.h"
#include "app/ecd/ecd_app_info.h"
#include "app/ecd/ecd_device_info.h"
#include "app/ecd/ecd_ip_addr.h"

#include "app/ecd/ecd_local_time.h"
#include "app/ecd/ecd_local_date.h"
#include "app/ecd/ecd_orig_date.h"

#include "app/ecd/ecd_pan.h"
#include "app/ecd/ecd_track2.h"
#include "app/ecd/ecd_pin_block.h"

#include "app/ecd/ecd_amount.h"
#include "app/ecd/ecd_balance.h"

#include "app/ecd/ecd_operator_code.h"
#include "app/ecd/ecd_mobile_number.h"
#include "app/ecd/ecd_bill_id.h"
#include "app/ecd/ecd_pay_id.h"
#include "app/ecd/ecd_sale_id.h"

#include "app/ecd/ecd_response_code.h"
#include "app/ecd/ecd_rrn.h"
#include "app/ecd/ecd_auth_code.h"

#include "app/ecd/ecd_key_hex.h"
#include "app/ecd/ecd_kcv_hex.h"

#include "app/ecd/ecd_merchant_name.h"
#include "app/ecd/ecd_merchant_phone.h"
#include "app/ecd/ecd_postal_code.h"
#include "app/ecd/ecd_switch_port.h"
#include "app/ecd/ecd_voucher_code.h"

/* Unified (data + length) container for raw DE48 bytes — no separate raw_de48_len! */
#include "app/ecd/ecd_raw_de48.h"

#include "app/ecd/txn_op_type.h"

#include "app/ecd/ecd_transaction_dto_type.h"


void txndto_init(transaction_dto_t *dto, txn_op_type_t op);
void txndto_clear_sensitive(transaction_dto_t *dto);
void txndto_clear_keys(transaction_dto_t *dto);
bool txndto_extract_pan_from_track2(const char *HPS_RESTRICT track2, char *HPS_RESTRICT out_pan, size_t out_cap);

#ifdef __cplusplus
}
#endif

#endif /* ECD_TRANSACTION_DTO_H */
