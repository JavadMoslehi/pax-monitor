#include "app/i18n/text.h"
#include "app/tx/transaction.h"
#include "app/customer/customer_flow.h"
#include "app/receipt/receipt.h"
#include "hps/memory/hps_memory.h"

static bool registration_input(venon_registration_t *reg)
{
    const int row = screen_is_color() ? 3 : 2;
    screen_clear();
    show_message_box(TXT(VENON_REG_TITLE), TXT(ENTER_MOBILE_NUMBER), 0, UNKHOWN, 0);
    if (!ui_get_number_range(reg->mobile, 11u, 11u, row, false, false, false)) return false;
    if (!venon_mobile_valid(reg->mobile)) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(INVALID_MOBILE_NUMBER));
        return false;
    }
    for (;;) {
        screen_clear();
        show_message_box(TXT(VENON_REG_TITLE), TXT(VENON_OPTIONAL_ID), 0, UNKHOWN, 0);
        hps_secure_zero(reg->national_code, sizeof(reg->national_code));
        if (!ui_get_number_range(reg->national_code, 0u, 10u, row, false, false, false))
            return false;
        /* Only an explicit Enter on an empty field means "omitted".
         * The ECD encoder supplies the switch placeholder for that case. */
        if (!reg->national_code[0] || venon_national_code_valid(reg->national_code))
            return true;
        ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TXT(VENON_INVALID_ID));
    }
}

customer_result_t customer_venon_register(void) {
    transaction_t tx = { 0 };
    customer_result_t status = CUSTOMER_NOK;
    bool sent;

    if (!ui_get_merchant_id_and_terminal_id_from_user(tx.terminal_id, tx.merchant_id, 0x00) ||
        !registration_input(&tx.service.venon_registration) || !cust_get_pin(true, NULL))
        goto cleanup;

    customer_initialize_transaction(&tx, isoVenonRegister);
    hps_secure_zero(customer_magnetic_card_plained_text_pin1, sizeof(customer_magnetic_card_plained_text_pin1));
    if (!terminal_config_save_stan()) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(VENON_STORAGE_ERROR));
        goto cleanup;
    }

    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TXT(VENON_REG_TITLE));
    sent = transaction_send(&tx, false);
    hps_secure_zero(&tx.service.venon_registration, sizeof(tx.service.venon_registration));
    hps_secure_zero(tx.card.encrypted_pin, sizeof(tx.card.encrypted_pin));
    if (!sent || !transaction_is_successful(&tx)) {
        if (tx.result.communication_error)
            ui_show_communication_error(tx.result.communication_error, false);
        else if (sent && tx.result.action_code == 2)
            ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(VENON_ALREADY_REGISTERED));
        else
            ui_show_transaction_error2(&tx, false);
        goto cleanup;
    }
    status = CUSTOMER_OK;
    if (ui_show_dialog(DIALOG_CANCEL_OK, 2, TXT(VENON_REGISTERED), TXT(PRINT_RECEIPT_2))
        && cust_check_printer_paper()
        && !receipt_print_transaction(&tx, RECIEPT_PAPER_IS_FOR_CUSTOMER)) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(RECEIPT_PRINT_FAILED));
    }

cleanup:
    net_disconnect();
    cust_customer_reset();
    hps_secure_zero(&tx, sizeof(tx));
    return status;
}

/* A credit choice is not payment consent. Cancel/timeout at either prompt
 * exits without a 0200, including when the credit covers the entire sale. */
static bool customer_venon_confirm(transaction_t *tx){
    static const char choices[] = { KBD_KEY1, KBD_KEY2, KBD_CANCEL, 0 };
    venon_t *offer = &tx->service.venon;
    char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1];
    char grouped[24] = {0};
    char *digits;
    bool use_credit = false;

    if (!venon_paid_amount(offer, tx->amount, paid)) {
        return false;
    }
    if (offer->market == '2' && venon_total_valid(offer->credit)) {
        char key;
        digits = offer->credit;
        while (*digits == '0' && digits[1]) ++digits;
        common_thousands_group(digits, grouped);
        keyboard_clear_buffer();
        ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 
            4, 
            TXT(VENON_CREDIT), 
            grouped,
            TXT(VENON_WITH_CREDIT),
            TXT(VENON_NO_CREDIT));
        timer_start(&g_menu_timer);
        key = keyboard_wait_for_key(&g_menu_timer, choices, 100u);
        if (key != KBD_KEY1 && key != KBD_KEY2) return false;
        use_credit = key == KBD_KEY1;
    }
    if (!venon_select_credit(offer, tx->amount, use_credit)
        || !venon_paid_amount(offer, tx->amount, paid)) {
        return false;
    }
    digits = paid;
    while (*digits == '0' && digits[1]) ++digits;
    common_thousands_group(digits, grouped);
    return ui_show_dialog(DIALOG_CANCEL_OK, 2,
                          use_credit ? TXT(VENON_CONFIRM_PAID) : TXT(VENON_CONFIRM_FULL), grouped);
}

customer_result_t customer_venon_purchase(void)
{
    transaction_t tx = {0};
    customer_result_t status = CUSTOMER_NOK;
    char merchant[MAXIMUM_NUMBER_OF_MERCHANT_ID + 1];
    int inquiry_stan;

    if (terminal_has_pending_transactions()) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(CHECK_PENDING_QUEUE));
        goto cleanup;
    }
    if (!ui_get_merchant_id_and_terminal_id_from_user(tx.terminal_id, tx.merchant_id, 0x00) ||
        !cust_check_trans_limit(&tx) || !ui_get_amount(tx.amount, true)) goto cleanup;
    if (!venon_total_valid(tx.amount)) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(INVALID_AMOUNT));
        goto cleanup;
    }
    if (terminal_config_get_customer_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING &&
        !cust_check_printer_paper()) goto cleanup;
    if (!cust_get_pin(false, tx.amount)) goto cleanup;
    customer_initialize_transaction(&tx, isoVenonInquiry);
    hps_secure_zero(customer_magnetic_card_plained_text_pin1, sizeof(customer_magnetic_card_plained_text_pin1));
    inquiry_stan = tx.reference.stan;
    hps_copy_obj(merchant, tx.merchant_id);
    if (!terminal_config_save_stan()) goto storage_error;
    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TXT(VENON_INQUIRY));
    if (!transaction_send(&tx, false) || !transaction_is_successful(&tx)) {
        if (tx.result.communication_error)
            ui_show_communication_error(tx.result.communication_error, false);
        else
            ui_show_transaction_error2(&tx, false);
        goto cleanup;
    }
    net_disconnect();
    if (!customer_venon_confirm(&tx)) goto cleanup;

    /* Keep the same card, PIN block, quote, total and selected merchant.
     * The inquiry's RRN and authorization must never identify the debit. */
    hps_copy_obj(tx.merchant_id, merchant);
    hps_zero_obj(tx.reference);
    hps_zero_obj(tx.result);
    hps_zero_obj(tx.service.balance);
    tx.c_iso_msg_type = isoVenonPurchase;
    tx.result.action_code = -1;
    transaction_get_date_time(&tx);
    tx.reference.stan = terminal_config_next_stan();
    if (tx.reference.stan == inquiry_stan || !terminal_config_save_stan()) goto storage_error;
    ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TXT(VENON_PURCHASE));
    (void)customer_execute_transaction(&tx, false, false);
    if (transaction_is_successful(&tx)) status = CUSTOMER_OK;
    goto cleanup;

storage_error:
    ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(VENON_STORAGE_ERROR));
cleanup:
    net_disconnect();
    cust_customer_reset();
    hps_secure_zero(&tx, sizeof(tx));
    return status;
}
