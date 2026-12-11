#ifndef HPS_CONTAINER_HPS_BYTES_VIEW_H
#define HPS_CONTAINER_HPS_BYTES_VIEW_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_bytes_view_s {
    const uint8_t *data;
    size_t         length;
} hps_bytes_view;

static hps_inline hps_bytes_view hps_bytes_view_make(const uint8_t *data, size_t length) {
    hps_bytes_view v;
    v.data   = data;
    v.length = data ? length : 0u;
    return v;
}

#ifdef __cplusplus
}
#endif

#endif /* HPS_CONTAINER_HPS_BYTES_VIEW_H */
