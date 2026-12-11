#include "hps/time/hps_datetime.h"

bool hps_dt_interval_is_valid(const hps_interval_datetime_t *iv) {
    if (!iv) return false;
    return hps_dt_compare(&iv->start, &iv->end) <= 0;
}

bool hps_dt_interval_contains(const hps_interval_datetime_t *iv, const hps_datetime_t *dt) {
    if (!iv || !dt) return false;
    return (hps_dt_compare(&iv->start, dt) <= 0) && (hps_dt_compare(dt, &iv->end) <= 0);
}
