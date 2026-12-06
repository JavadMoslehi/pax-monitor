#ifndef PAL_PAX_H
#define PAL_PAX_H

/*
 * pal_pax.h -- PAX Sxx / Monitor Platform Abstraction Layer (PAL) entry point.
 *              Registers all PAX-specific hardware drivers into the unified HAL.
 */

#include "hps/hps_common.h"
#include "hps/hps_datetime.h"
#include "pal/pax/pal_pax_ui_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

const hps_clock_ops_t *pal_pax_clock_ops_get(void);
hps_status             pal_pax_register_hal(void);

#ifdef __cplusplus
}
#endif

#endif /* PAL_PAX_H */
