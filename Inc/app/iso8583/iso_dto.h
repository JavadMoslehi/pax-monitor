#ifndef ISO8583_ISO_DTO_H
#define ISO8583_ISO_DTO_H

/*
 * iso_dto.h -- Switch-level ISO 8583 Message DTO & Multi-Switch Adapter Contract.
 *
 * Completely decoupled from persistent `transaction_record_t`.
 * Each payment switch (ECD, SEP, BehPardakht, ...) implements `switch_adapter_ops_t`.
 */

#include "hps/base/hps_common.h"
#include "hps/base/hps_stdint.h"
#include "app/iso8583/iso_transaction_mapper.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "app/iso8583/iso_dto_limits_e.h"

#include "app/iso8583/iso_dto_type.h"

void iso_dto_init(iso_dto_t *dto, tx_op_type_t op);
void iso_dto_clear_sensitive(iso_dto_t *dto);

#include "app/iso8583/switch_adapter_ops.h"

#include "app/iso8583/switch_adapter.h"

#ifdef __cplusplus
}
#endif

#endif /* ISO8583_ISO_DTO_H */
