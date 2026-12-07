#ifndef HPS_COORDINATE_H
#define HPS_COORDINATE_H

#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_coordinate_s {
    uint32_t x;
    uint32_t y;
} hps_coordinate_t;

void hps_coordinate_set_x(hps_coordinate_t *const self, uint32_t x);
void hps_coordinate_set_y(hps_coordinate_t *const self, uint32_t y);
uint32_t hps_coordinate_get_x(const hps_coordinate_t *const self);
uint32_t hps_coordinate_get_y(const hps_coordinate_t *const self);

#ifdef __cplusplus
}
#endif

#endif /* HPS_COORDINATE_H */
