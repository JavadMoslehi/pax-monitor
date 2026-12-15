#ifndef APP_TRANSACTION_STORAGE_H
#define APP_TRANSACTION_STORAGE_H

#include "app/tx/transaction_type.h"
#include "pal/storage/file_management.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Size and I/O of an existing on-disk transaction record. I/O returns bytes. */
int transaction_storage_size(void);
int transaction_storage_read(file_management *file, transaction_t *transaction);
int transaction_storage_write(file_management *file, const transaction_t *transaction);

#ifdef __cplusplus
}
#endif

#endif /* APP_TRANSACTION_STORAGE_H */
