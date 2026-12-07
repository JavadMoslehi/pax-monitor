#ifndef HAL_H
#define HAL_H

/*
 * hal.h -- Unified Hardware Abstraction Layer (single brand-agnostic API).
 *
 * Layering:
 *   hps/  -> Pure portable framework (containers, log, net, menu, sync, datetime, bcd, color)
 *   hal/  -> Unified hardware abstraction registry (single code across all POS brands)
 *   pal/  -> Platform Abstraction Layer (vendor/SDK-specific drivers: PAX, Tianyu, Newland, Linux)
 *   app/  -> Application business logic, menus & screens
 */

#include "hps/base/hps_common.h"
#include "hps/sync/hps_sync.h"
#include "hps/net/hps_net.h"
#include "hps/ui/hps_menu.h"
#include "hps/time/hps_datetime.h"

#include "hal/hal_display.h"
#include "hal/hal_font.h"
#include "hal/hal_storage.h"
#include "hal/hal_printer.h"
#include "hal/hal_net.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hal_platform_ops_s {
    const char            *platform_name;  /* e.g. "PAX-Sxx-Monitor", "PAX-Prolin", "Tianyu-Linux" */
    const display_ops_t   *display;
    const font_ops_t      *font;
    const storage_ops_t   *storage;
    const printer_ops_t   *printer;
    const network_ops_t   *network;
    const hps_net_ops_t   *hps_net;
    const hps_ui_ops_t    *hps_ui;
    const hps_clock_ops_t *hps_clock;
} hal_platform_ops_t;

hps_status                hal_register_platform(const hal_platform_ops_t *ops);
const hal_platform_ops_t *hal_platform_ops_get(void);
const char               *hal_platform_name(void);

const display_ops_t      *hal_display_ops_get(void);
const font_ops_t         *hal_font_ops_get(void);
const storage_ops_t      *hal_storage_ops_get(void);
const printer_ops_t      *hal_printer_ops_get(void);
const network_ops_t      *hal_network_ops_get(void);
const hps_net_ops_t      *hal_hps_net_ops_get(void);
const hps_ui_ops_t       *hal_hps_ui_ops_get(void);
const hps_clock_ops_t    *hal_hps_clock_ops_get(void);

#ifdef __cplusplus
}
#endif

#endif /* HAL_H */
