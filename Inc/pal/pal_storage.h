#ifndef _FILE_MANAGEMENT_H
#define _FILE_MANAGEMENT_H

#include <posapi.h>
#include "app/primitive_types.h"
#include "app/transaction_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "pal/pal_storage_limits.h"

#include "pal/direction_of_move_in_file.h"

#include "pal/file_seek.h"

#include "pal/file_information.h"

#include "pal/file_management.h"

/* ==========================================================================
 * Generic Storage / File Interface (vtable pattern)
 * ========================================================================== */
#include "pal/storage_ops.h"

file_management *file_management_create_file(char *sz_file_name);
file_management *file_management_open_file(char *fileName);
void            file_management_close_file(file_management *thisFileManagement);
long            file_management_get_offset(direction_of_move_in_file directionOfMoveInFile, long number_of_bytes);
void            file_management_delete_file(file_management *thisFileManagement);
void            file_management_delete_file_by_name(char *sz_file_name);
int             file_management_read_from_file(file_management *thisFileManagement, void *buffer, int n_length);
int             file_management_write_in_file(file_management *thisFileManagement, void *buffer, int n_length);
long            file_management_get_file_size_on_bytes_by_name(char *sz_file_name);
long            file_management_get_file_size_on_bytes(file_management *thisFileManagement);
int             file_management_seek_in_file(file_management *thisFileManagement, int offset, file_seek fromWhere);
int             file_get_file_size(file_management *thisFileManagement);
int             file_management_get_file_size_by_name(char *sz_file_name);
unsigned long   file_management_get_file_size(char *i_lpsz_file_name);
void           *file_management_allocate_memory(unsigned long i_dw_memory_size);
void            file_management_free_memory(void *i_pv_allocated_memory);
int             file_management_mul_create_file_name(char *i_lpsz_file_name);
int             file_management_rename_file_index(char *i_lpsz_old_file_name, char *i_lpsz_new_file_name);
int             file_management_rename_file(char *i_lpsz_old_file_name, char *i_lpsz_new_file_name);
bool            file_management_is_exist_file(char *fileName);
bool            file_management_save_transaction_object_without_password(file_management *fileManagement, Transaction *inputTransaction);

#ifdef __cplusplus
}
#endif

#endif /* _FILE_MANAGEMENT_H */
