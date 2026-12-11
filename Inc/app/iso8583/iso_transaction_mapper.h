#ifndef ISO_TRANSACTION_MAPPER_H
#define ISO_TRANSACTION_MAPPER_H

#include "app/tx/transaction_record.h"

#ifdef __cplusplus
extern "C" {
#endif

struct iso_dto_s;

void iso_dto_apply_record_fields(struct iso_dto_s *dto, const transaction_record_t *record);
void iso_dto_update_record_from_response(const struct iso_dto_s *dto, transaction_record_t *record);

#ifdef __cplusplus
}
#endif

#endif /* ISO_TRANSACTION_MAPPER_H */
