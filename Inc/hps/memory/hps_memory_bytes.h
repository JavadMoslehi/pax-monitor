#ifndef HPS_MEMORY_HPS_MEMORY_BYTES_H
#define HPS_MEMORY_HPS_MEMORY_BYTES_H

#include "hps/base/hps_stddef.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Ordinary RAM. memcpy requires disjoint ranges (identical addresses are OK).
 * memmove accepts overlap. memcmp compares unsigned bytes, stopping at a difference. */
void *hps_memset(void *dst, int value, size_t size);
void *hps_memcpy(void *dst, const void *src, size_t size);
void *hps_memmove(void *dst, const void *src, size_t size);
int hps_memcmp(const void *left, const void *right, size_t size);
void hps_secure_zero(void *ptr, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* HPS_MEMORY_HPS_MEMORY_BYTES_H */
