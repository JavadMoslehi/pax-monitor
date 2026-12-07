#ifndef PAL_PLATFORM_H
#define PAL_PLATFORM_H

/*
 * pal_platform.h -- PAX Sxx / Monitor Platform Abstraction Layer (PAL) entry point.
 *              Registers all PAX-specific hardware drivers into the unified HAL.
 */

#include "hps/base/hps_common.h"
#include "hps/time/hps_datetime.h"
#include "pal/pal_ui_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

const hps_clock_ops_t *pal_clock_ops_get(void);
hps_status             pal_register_hal(void);

#ifdef __cplusplus
}
#endif

#endif /* PAL_PLATFORM_H */
