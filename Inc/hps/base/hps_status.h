#ifndef HPS_STATUS_H
#define HPS_STATUS_H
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
typedef hps_status_t hps_status;
#ifdef __cplusplus
}
#endif
#endif /* HPS_STATUS_H */
