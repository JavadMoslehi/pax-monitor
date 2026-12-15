#ifndef PAL_FILE_MANAGEMENT_H
#define PAL_FILE_MANAGEMENT_H
#include "hps/string/hps_fixed_str.h"

#include "pal/storage/pal_storage_limits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int  file_handle;
    hps_cstr_field(fileName, (MAX_FILE_LENGTH) - 1u);
} file_management;

#ifdef __cplusplus
}
#endif

#endif /* PAL_FILE_MANAGEMENT_H */
