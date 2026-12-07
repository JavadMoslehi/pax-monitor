#ifndef HPS_VIEW_H
#define HPS_VIEW_H
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_stdint.h"
#include "hps/base/hps_inline.h"
#ifdef __cplusplus
extern "C" {
#endif
#define HPS_NPOS ((size_t)-1)
typedef struct hps_str_view_s {
    const char *data;
    size_t      length;
} hps_str_view;
typedef struct hps_bytes_view_s {
    const uint8_t *data;
    size_t         length;
} hps_bytes_view;
HPS_STATIC_INLINE hps_str_view hps_str_view_make(const char *data, size_t length) {
    hps_str_view v;
    v.data   = data ? data : "";
    v.length = data ? length : 0u;
    return v;
}
HPS_STATIC_INLINE hps_bytes_view hps_bytes_view_make(const uint8_t *data, size_t length) {
    hps_bytes_view v;
    v.data   = data;
    v.length = data ? length : 0u;
    return v;
}
#if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define HPS_STR_VIEW_LIT(lit_) ((hps_str_view){ .data = (lit_), .length = sizeof(lit_) - 1u })
#endif
#ifdef __cplusplus
}
#endif
#endif /* HPS_VIEW_H */
