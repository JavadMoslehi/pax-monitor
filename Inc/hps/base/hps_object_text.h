#ifndef HPS_OBJECT_TEXT_H
#define HPS_OBJECT_TEXT_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Internal diagnostic writer. Failure discards partial text. */
typedef struct hps_object_text_s {
    uint8_t *buffer;
    size_t capacity;
    size_t used;
} hps_object_text_t;

void hps_object_text_start(hps_object_text_t *out, uint8_t *buffer,
                           size_t capacity, const char *name);
void hps_object_text_unsigned(hps_object_text_t *out, const char *key, uint64_t value);
void hps_object_text_signed(hps_object_text_t *out, const char *key, int64_t value);
uint8_t *hps_object_text_finish(hps_object_text_t *out);
bool hps_object_text_equal(const char *a, const char *b);
bool hps_object_bytes_equal(const void *a, const void *b, size_t count);

#ifdef __cplusplus
}
#endif
#endif
