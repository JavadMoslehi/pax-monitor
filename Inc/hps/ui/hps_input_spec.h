#ifndef HPS_UI_HPS_INPUT_SPEC_H
#define HPS_UI_HPS_INPUT_SPEC_H

#include "hps/base/hps_policy.h"
#include "hps/ui/hps_input_mode.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_input_spec_s {
    hps_input_mode_t   mode;
    size_t             min_len;          /* e.g. 0 (optional), 7 (min ID), 11 (mobile) */
    size_t             max_len;          /* maximum characters accepted */
    int32_t            line;             /* display row index */
    uint32_t           timeout_ms;       /* idle timeout in milliseconds (e.g. 20000) */
    bool               allow_leading_zero;
    bool               group_thousands;  /* format "1000000" -> "1,000,000" on screen */
    bool               auto_dot_3;       /* auto-insert '.' every 3 digits (legacy IP mode) */
    bool               uppercase;        /* start T9 alpha in uppercase */
    char               mask_char;        /* 0 = plain text, '*' = masked PIN/password */
    hps_char_policy_fn char_policy;      /* optional extra policy from hps_policy.h */
} hps_input_spec_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_INPUT_SPEC_H */
