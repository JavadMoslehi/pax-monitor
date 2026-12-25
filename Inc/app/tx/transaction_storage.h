#ifndef APP_TRANSACTION_STORAGE_H
#define APP_TRANSACTION_STORAGE_H

#include "app/tx/transaction_type.h"
#include "hal/storage/hal_storage.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Size and I/O of an existing on-disk transaction record. I/O returns bytes. */
int transaction_storage_size(void);
int transaction_storage_read(file_management *file, transaction_t *transaction);
int transaction_storage_write(file_management *file, const transaction_t *transaction);
/* LastTran only. Venon needs DE2 to finish the original authorization. */
int transaction_storage_write_pending(file_management *file, const transaction_t *transaction);

#ifdef __cplusplus
}
#endif

#endif /* APP_TRANSACTION_STORAGE_H */
