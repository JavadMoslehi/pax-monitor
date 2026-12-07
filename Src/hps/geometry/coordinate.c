#include "hps/geometry/coordinate.h"

void hps_coordinate_set_x(hps_coordinate_t *const self, uint32_t x)
{
    if (self) self->x = x;
}

void hps_coordinate_set_y(hps_coordinate_t *const self, uint32_t y)
{
    if (self) self->y = y;
}

uint32_t hps_coordinate_get_x(const hps_coordinate_t *const self)
{
    return self ? self->x : 0u;
}

uint32_t hps_coordinate_get_y(const hps_coordinate_t *const self)
{
    return self ? self->y : 0u;
}
