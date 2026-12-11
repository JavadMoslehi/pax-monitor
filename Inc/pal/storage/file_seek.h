#ifndef PAL_FILE_SEEK_H
#define PAL_FILE_SEEK_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FILE_SEEK_FROM_START = 0,
    FILE_SEEK_FROM_CURRENT,
    FILE_SEEK_FROM_END
} file_seek;

#define FILE_SEEK_ITEMS(item_) \
    item_(FILE_SEEK_FROM_START, "FILE_SEEK_FROM_START") \
    item_(FILE_SEEK_FROM_CURRENT, "FILE_SEEK_FROM_CURRENT") \
    item_(FILE_SEEK_FROM_END, "FILE_SEEK_FROM_END")

HPS_ENUM_DECLARE(file_seek, file_seek, FILE_SEEK_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* PAL_FILE_SEEK_H */
