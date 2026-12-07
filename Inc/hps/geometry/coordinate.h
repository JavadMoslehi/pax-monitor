#ifndef HPS_COORDINATE_H
#define HPS_COORDINATE_H

#include "hps/base/hps_inline.h"
#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_coordinate_s {
    uint32_t x;
    uint32_t y;
} hps_coordinate_t;

static hps_inline void hps_coordinate_set_x(hps_coordinate_t *const self, uint32_t x)
{
    if (self) self->x = x;
}

static hps_inline void hps_coordinate_set_y(hps_coordinate_t *const self, uint32_t y)
{
    if (self) self->y = y;
}

static hps_inline uint32_t hps_coordinate_get_x(const hps_coordinate_t *const self)
{
    return self ? self->x : 0u;
}

static hps_inline uint32_t hps_coordinate_get_y(const hps_coordinate_t *const self)
{
    return self ? self->y : 0u;
}

#ifdef __cplusplus
}
#endif

#endif /* HPS_COORDINATE_H */
