#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "app/tx/transaction_storage.h"

#include "app/log/debug.h"
#include "app/protocol/iso8583_message_kind.h"
#include "app/tx/service_type.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "hal/storage/hal_storage.h"

/* Physical layout of records written before Transaction was split. */
typedef struct {
    char          c_iso_msg_type;
    int           message_type_id;
    int           process_code;
    hps_cstr_field(terminal_id, MAXIMUM_NUMBER_OF_TERMINAL_ID);
    hps_cstr_field(merchant_id, MAXIMUM_NUMBER_OF_MERCHANT_ID);
    hps_cstr_field(amount, MAXIMUM_NUMBER_OF_AMOUNT);
    hps_cstr_field(balance, MAXIMUM_NUMBER_OF_AMOUNT);
    int           trace_number;
    hps_cstr_field(reference_number, MAXIMUM_NUMBER_OF_REFERENCE_NUMBER);
    hps_datetime_t      gregorianDateTime;
    hps_datetime_t      solarDateTime;
    transaction_kahroba_t kahroba;
    hps_cstr_field(track2, 39);
    hps_cstr_field(encrypted_pin1, 16);
    int           actionCode;
    int           communication_error;
    simcard_operator      OperatorType;
    service_type   service_type;
    int           n_print_type;
    bool          b_secondary_print;
    hps_cstr_field(sz_peyment_count, 2);
    hps_cstr_field(charge_code, MAXIMUM_NUMBER_OF_NORMAL_CHARGE_CODE);
    hps_cstr_field(serial_code, MAXIMUM_NUMBER_OF_NORMAL_SERIAL_CODE);
    hps_cstr_field(saleId, MAXIMUM_NUMBER_OF_SALE_ID);
    hps_cstr_field(billId, MAXIMUM_NUMBER_OF_BIIL_ID);
    hps_cstr_field(payId, MAXIMUM_NUMBER_OF_PAY_ID);
    hps_cstr_field(sz_aut_id_res, 6);
    bool          b_is_reversal;
    hps_cstr_field(factor_no, 7);
    hps_cstr_field(customer_id, 8);
    hps_cstr_field(user_id, 8);
    hps_vec_storage(reserved, char, 14 + 1);
    short         n_shift;
    hps_cstr_field(field46, 127);
    hps_cstr_field(field07, 19);
    hps_cstr_field(field48, 1023);
    hps_cstr_field(field55, 1023);
    hps_cstr_field(field56, 255);
    hps_cstr_field(field63, 1023);
    bool          test_status;
    int           piccStatus;
    hps_cstr_field(pos_id, 12);
} transaction_disk_t;

#define TRANSACTION_DISK_FIELDS(COPY) \
    COPY(c_iso_msg_type, c_iso_msg_type) \
    COPY(process_code, process_code) \
    COPY(terminal_id, terminal_id) \
    COPY(merchant_id, merchant_id) \
    COPY(amount, amount) \
    COPY(trace_number, reference.stan) \
    COPY(reference_number, reference.rrn) \
    COPY(gregorianDateTime, date_time.gregorian) \
    COPY(solarDateTime, date_time.solar) \
    COPY(kahroba, kahroba) \
    COPY(track2, card.track2) \
    COPY(encrypted_pin1, card.encrypted_pin) \
    COPY(actionCode, result.action_code) \
    COPY(communication_error, result.communication_error) \
    COPY(OperatorType, service.recharge.operator_type) \
    COPY(n_print_type, receipt.print_type) \
    COPY(b_secondary_print, receipt.secondary_print) \
    COPY(sz_peyment_count, service.purchase.quantity) \
    COPY(charge_code, service.recharge.voucher_pin) \
    COPY(serial_code, service.recharge.voucher_serial) \
    COPY(billId, service.bill.bill_id) \
    COPY(payId, service.bill.payment_id) \
    COPY(sz_aut_id_res, result.authorization_code) \
    COPY(b_is_reversal, result.reversed) \
    COPY(factor_no, service.purchase.invoice_number) \
    COPY(customer_id, service.purchase.customer_id) \
    COPY(user_id, service.purchase.user_id) \
    COPY(n_shift, receipt.shift_number) \
    COPY(test_status, receipt.is_test) \
    COPY(piccStatus, receipt.picc_status) \
    COPY(pos_id, receipt.pos_id)

/* Additional amounts fit in an unused legacy slot. The marker distinguishes
 * these records from earlier files that used no balance extension. */
hps_cstr_define_from_ex(static const, balance_marker, 4, "BAL1");
HPS_STATIC_ASSERT(transaction_balances_fit_legacy_slot,
    sizeof(balance_marker) + 3u * sizeof(((transaction_disk_t *)0)->balance)
        <= sizeof(((transaction_disk_t *)0)->field46));

/* On-disk layout is independent of the target's struct tail padding.
 * Keep the legacy 15-byte slot: marker, market, 12 digits plus NUL. */
enum {
    VENON_DISK_MARKER = 0,
    VENON_DISK_MARKET = 1,
    VENON_DISK_CREDIT = 2
};
HPS_STATIC_ASSERT(venon_fits_reserved_slot,
    VENON_DISK_CREDIT + sizeof(((venon_t *)0)->credit)
        <= sizeof(((transaction_disk_t *)0)->reserved));

static char *legacy_balance_slot(transaction_t *transaction)
{
    if (transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSalewID)
        return transaction->service.purchase.tip;
    if (transaction->c_iso_msg_type == isoNormalCharge)
        return transaction->service.recharge.voucher_amount;
    return transaction->service.balance.available;
}

int transaction_storage_size(void)
{
    return (int)sizeof(transaction_disk_t);
}

int transaction_storage_read(file_management *file, transaction_t *transaction)
{
    transaction_disk_t disk;
    int bytes;

    if (!file || !transaction) {
        return -1;
    }
    bytes = file_management_read_from_file(file, &disk, sizeof(disk));
    if (bytes == (int)sizeof(disk)) {
        hps_zero_obj(*transaction);
#define COPY(disk_field, tx_field) hps_copy_obj(transaction->tx_field, disk.disk_field);
        TRANSACTION_DISK_FIELDS(COPY)
#undef COPY
        if (transaction->c_iso_msg_type == isoVenonPurchase) {
            char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1];
            venon_t *split = &transaction->service.venon;
            split->market = disk.reserved[VENON_DISK_MARKET];
            hps_memcpy(split->credit, disk.reserved + VENON_DISK_CREDIT, sizeof(split->credit));
            if (disk.reserved[VENON_DISK_MARKER] != 'V' ||
                !venon_paid_amount(split, transaction->amount, paid)) {
                hps_zero_obj(*transaction);
                hps_secure_zero(&disk, sizeof(disk));
                return 0;
            }
        }
        if (disk.message_type_id == 400) {
            transaction->result.reversed = true;
        }
        if (transaction->c_iso_msg_type == isoDirectCharge) {
            hps_cstr_copy_n(transaction->service.recharge.mobile_number,
                            sizeof(transaction->service.recharge.mobile_number),
                            disk.saleId, 11u);
        } else {
            hps_copy_obj(transaction->service.purchase.sale_id, disk.saleId);
        }
        hps_memcpy(legacy_balance_slot(transaction), disk.balance, sizeof(disk.balance));
        if (hps_memcmp(disk.field46, balance_marker, sizeof(balance_marker)) == 0) {
            const char *extra = disk.field46 + sizeof(balance_marker);
            hps_memcpy(transaction->service.balance.available, extra, sizeof(disk.balance));
            extra += sizeof(disk.balance);
            hps_memcpy(transaction->service.balance.withdrawable, extra, sizeof(disk.balance));
            extra += sizeof(disk.balance);
            hps_memcpy(transaction->service.balance.ledger, extra, sizeof(disk.balance));
        }
    }
    hps_secure_zero(&disk, sizeof(disk));
    return bytes == (int)sizeof(disk) ? bytes : (bytes < 0 ? bytes : 0);
}

static int write_record(file_management *file, const transaction_t *transaction, bool pending)
{
    transaction_disk_t disk;
    char *extra = disk.field46 + sizeof(balance_marker);
    const char *legacy_balance;
    int bytes;

    if (!file || !transaction) {
        return -1;
    }
    LOG_MARK(LOG_MOD_FILE);
    legacy_balance = transaction->service.balance.available;
    hps_zero_obj(disk);
#define COPY(disk_field, tx_field) hps_copy_obj(disk.disk_field, transaction->tx_field);
    TRANSACTION_DISK_FIELDS(COPY)
#undef COPY
    if (transaction->c_iso_msg_type == isoVenonPurchase) {
        char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1];
        size_t i;
        if (!venon_paid_amount(&transaction->service.venon, transaction->amount, paid)) {
            hps_secure_zero(&disk, sizeof(disk));
            return -1;
        }
        disk.message_type_id = 200;
        disk.reserved[VENON_DISK_MARKER] = 'V';
        disk.reserved[VENON_DISK_MARKET] = transaction->service.venon.market;
        hps_memcpy(disk.reserved + VENON_DISK_CREDIT, transaction->service.venon.credit,
                   sizeof(transaction->service.venon.credit));
        /* Keep the PAN delimiter for legacy receipt / DE2 extraction only. */
        for (i = 0u; i < sizeof(disk.track2); ++i) {
            if (disk.track2[i] == '=' || disk.track2[i] == 'D' || disk.track2[i] == 'd') {
                hps_secure_zero(disk.track2 + i + 1u, sizeof(disk.track2) - i - 1u);
                if (!pending && i > 10u) hps_memset(disk.track2 + 6u, '*', i - 10u);
                break;
            }
        }
        if (i == sizeof(disk.track2)) {
            hps_secure_zero(&disk, sizeof(disk));
            return -1;
        }
    }
    if (transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSalewID) {
        disk.message_type_id = 200;
        legacy_balance = transaction->service.purchase.tip;
    } else if (transaction->c_iso_msg_type == isoNormalCharge) {
        disk.service_type = SERVICE_TYPE_CHARGE;
        legacy_balance = transaction->service.recharge.voucher_amount;
    } else if (transaction->c_iso_msg_type == isoDirectCharge) {
        disk.service_type = SERVICE_TYPE_CHARGE;
    } else if (transaction->c_iso_msg_type == isoBillPayment ||
               transaction->c_iso_msg_type == isoBillPaymentInq) {
        disk.service_type = SERVICE_TYPE_BILL_PAYMENT;
    }
    if (transaction->result.reversed || transaction->c_iso_msg_type == isoReversal ||
        transaction->c_iso_msg_type == isoReversalCharge)
        disk.message_type_id = 400;
    if (transaction->c_iso_msg_type == isoDirectCharge) {
        hps_cstr_copy(disk.saleId, sizeof(disk.saleId), transaction->service.recharge.mobile_number);
    } else {
        hps_copy_obj(disk.saleId, transaction->service.purchase.sale_id);
    }
    hps_memcpy(disk.balance, legacy_balance, sizeof(disk.balance));
    hps_memcpy(disk.field46, balance_marker, sizeof(balance_marker));
    hps_memcpy(extra, transaction->service.balance.available, sizeof(disk.balance));
    extra += sizeof(disk.balance);
    hps_memcpy(extra, transaction->service.balance.withdrawable, sizeof(disk.balance));
    extra += sizeof(disk.balance);
    hps_memcpy(extra, transaction->service.balance.ledger, sizeof(disk.balance));
    hps_cstr_copy(disk.encrypted_pin1, sizeof(disk.encrypted_pin1), "xxxxxxxxxxxxxxxx");
    bytes = file_management_write_in_file(file, &disk, sizeof(disk));
    if (bytes == (int)sizeof(disk)) {
        LOG_DBG(LOG_MOD_FILE, "transaction wrote successfully in %s (bytes=%d)", file->fileName, bytes);
    }
    hps_secure_zero(&disk, sizeof(disk));
    return bytes;
}

int transaction_storage_write(file_management *file, const transaction_t *transaction)
{
    return write_record(file, transaction, false);
}

int transaction_storage_write_pending(file_management *file, const transaction_t *transaction)
{
    return write_record(file, transaction, true);
}
