#ifndef HPS_STATUS_H
#define HPS_STATUS_H

#include "hps/enum/traits.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum hps_status_e {
    HPS_OK = 0,
    HPS_ERR_NULL_ARG,
    HPS_ERR_OVERFLOW,
    HPS_ERR_UNDERFLOW,
    HPS_ERR_OUT_OF_RANGE,
    HPS_ERR_POLICY_VIOLATION,
    HPS_ERR_EXACT_LEN,
    HPS_ERR_CORRUPT_STATE,
    HPS_ERR_INVALID_ARG,
    HPS_ERR_INVALID_STATE,
    HPS_ERR_UNSUPPORTED,
    HPS_ERR_BUSY,
    HPS_ERR_FAULTED
} hps_status_t;

#define HPS_STATUS_ITEMS(item_) \
    item_(HPS_OK, "HPS_OK") \
    item_(HPS_ERR_NULL_ARG, "HPS_ERR_NULL_ARG") \
    item_(HPS_ERR_OVERFLOW, "HPS_ERR_OVERFLOW") \
    item_(HPS_ERR_UNDERFLOW, "HPS_ERR_UNDERFLOW") \
    item_(HPS_ERR_OUT_OF_RANGE, "HPS_ERR_OUT_OF_RANGE") \
    item_(HPS_ERR_POLICY_VIOLATION, "HPS_ERR_POLICY_VIOLATION") \
    item_(HPS_ERR_EXACT_LEN, "HPS_ERR_EXACT_LEN") \
    item_(HPS_ERR_CORRUPT_STATE, "HPS_ERR_CORRUPT_STATE") \
    item_(HPS_ERR_INVALID_ARG, "HPS_ERR_INVALID_ARG") \
    item_(HPS_ERR_INVALID_STATE, "HPS_ERR_INVALID_STATE") \
    item_(HPS_ERR_UNSUPPORTED, "HPS_ERR_UNSUPPORTED") \
    item_(HPS_ERR_BUSY, "HPS_ERR_BUSY") \
    item_(HPS_ERR_FAULTED, "HPS_ERR_FAULTED")

HPS_ENUM_DECLARE(hps_status_t, hps_status, HPS_STATUS_ITEMS);
typedef hps_status_t hps_status;
#ifdef __cplusplus
}
#endif
#endif /* HPS_STATUS_H */
