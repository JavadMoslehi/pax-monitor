#ifndef APP_ISO8583_SWITCH_ADAPTER_OPS_H
#define APP_ISO8583_SWITCH_ADAPTER_OPS_H

#include "app/tx/transaction_record_type.h"
#include "app/iso8583/iso_dto_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct switch_adapter_ops_s {
    const char *switch_name;
    hps_status (*initialize)(void *ctx);
    hps_status (*encode)(void *ctx, const transaction_record_t *rec,
                         const iso_dto_t *ephemeral_in, iso_dto_t *out_iso);
    hps_status (*decode)(void *ctx, const iso_dto_t *in_iso,
                         transaction_record_t *out_rec);
    void       (*deinitialize)(void *ctx);
} switch_adapter_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_ISO8583_SWITCH_ADAPTER_OPS_H */
