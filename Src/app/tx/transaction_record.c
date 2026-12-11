#include "app/tx/transaction_record.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"

void transaction_record_init(transaction_record_t *rec, tx_op_type_t op) {
    if (!rec) return;
    hps_zero_obj(*rec);
    rec->op          = op;
    rec->status      = TX_STATUS_NEW;
    rec->action_code = -1;
}

bool transaction_record_is_approved(const transaction_record_t *rec) {
    if (!rec) return false;
    return (rec->status == TX_STATUS_APPROVED && rec->action_code == 0 && !rec->reversed);
}

void transaction_record_mask_pan(const char *raw_pan, char *out_masked, size_t out_cap) {
    if (!out_masked || out_cap == 0u) return;
    out_masked[0] = '\0';
    if (!raw_pan) return;
    {
        size_t len = hps_cstr_length(raw_pan);
        if (len >= out_cap) {
            len = out_cap - 1u;
        }
        {
            size_t i = 0;
            for (i = 0u; i < len; ++i) {
                out_masked[i] = (len >= 12u && i >= 6u && i < (len - 4u)) ? '*' : raw_pan[i];
            }
        }
        out_masked[len] = '\0';
    }
}
