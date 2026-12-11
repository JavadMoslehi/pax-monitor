#ifndef HPS_TIME_HPS_INTERVAL_DATETIME_H
#define HPS_TIME_HPS_INTERVAL_DATETIME_H

#include "hps/time/hps_datetime_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_interval_datetime_s {
    hps_datetime_t start;
    hps_datetime_t end;
} hps_interval_datetime_t;

/* Interval helpers */
bool hps_dt_interval_is_valid(const hps_interval_datetime_t *iv);
bool hps_dt_interval_contains(const hps_interval_datetime_t *iv, const hps_datetime_t *dt);

#ifdef __cplusplus
}
#endif

#endif /* HPS_TIME_HPS_INTERVAL_DATETIME_H */
