#ifndef APP_TX_VENON_H
#define APP_TX_VENON_H

#include "hps/base/hps_common.h"
#include "app/tx/transaction_types_limits.h"

typedef struct {
    char market;
    /* Quoted credit before selection, effective credit after selection. */
    char credit[MAXIMUM_NUMBER_OF_AMOUNT + 1];
} venon_t;

/* Transient only. Never part of the persisted purchase record. */
typedef struct venon_registration_s {
    char mobile[12];
    /* Empty after explicit skip, otherwise ten validated digits. */
    char national_code[11];
} venon_registration_t;

#ifdef __cplusplus
extern "C" {
#endif

bool venon_mobile_valid(const char *mobile);
bool venon_national_code_valid(const char *code);

/* All amounts are unsigned decimal rial strings, up to 12 digits. */
bool venon_total_valid(const char *total);
bool venon_paid_amount(const venon_t *offer, const char *total,
                       char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1]);
bool venon_select_credit(venon_t *offer, const char *total, bool use_credit);

#ifdef __cplusplus
}
#endif
#endif
