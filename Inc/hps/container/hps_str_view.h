#ifndef HPS_CONTAINER_HPS_STR_VIEW_H
#define HPS_CONTAINER_HPS_STR_VIEW_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_str_view_s {
    const char *data;
    size_t      length;
} hps_str_view;

static hps_inline hps_str_view hps_str_view_make(const char *data, size_t length) {
    hps_str_view v;
    v.data   = data ? data : "";
    v.length = data ? length : 0u;
    return v;
}

#if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define HPS_STR_VIEW_LIT(lit_) ((hps_str_view){ .data = (lit_), .length = sizeof(lit_) - 1u })
#endif

#ifdef __cplusplus
}
#endif

#endif /* HPS_CONTAINER_HPS_STR_VIEW_H */
