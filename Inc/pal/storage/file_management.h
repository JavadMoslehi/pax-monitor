#ifndef PAL_FILE_MANAGEMENT_H
#define PAL_FILE_MANAGEMENT_H

#include "pal/storage/pal_storage_limits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int  file_handle;
    char fileName[MAX_FILE_LENGTH];
} file_management;

#ifdef __cplusplus
}
#endif

#endif /* PAL_FILE_MANAGEMENT_H */
