#ifndef PAL_STORAGE_OPS_H
#define PAL_STORAGE_OPS_H

#include "pal/storage/file_seek.h"
#include "pal/storage/file_management.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct storage_ops_s {
    file_management *(*create)(const char *file_name);
    file_management *(*open)(const char *file_name);
    void            (*close)(file_management *handle);
    void            (*remove)(const char *file_name);
    bool            (*exists)(const char *file_name);
    int32_t         (*read)(file_management *handle, void *buf, int32_t len);
    int32_t         (*write)(file_management *handle, const void *buf, int32_t len);
    bool            (*seek)(file_management *handle, int32_t offset, file_seek origin);
    int32_t         (*size_of)(const char *file_name);
    int32_t         (*rename)(const char *old_name, const char *new_name);
} storage_ops_t;

const storage_ops_t *storage_ops_get(void);

#ifdef __cplusplus
}
#endif

#endif /* PAL_STORAGE_OPS_H */
