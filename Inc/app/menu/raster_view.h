#ifndef APP_RASTER_VIEW_H
#define APP_RASTER_VIEW_H
#include "app/menu/menu.h"
#include "hal/ui/hal_raster.h"
void raster_settings_load(void);
bool raster_toggle(void);
bool raster_menu(Menu *menu, int visible);
bool raster_page_open(int count);
void raster_page_line(int row, const char *text, bool selected);
bool raster_page_show(void);
bool raster_code_demo(hps_barcode_kind_t kind, bool paper);
#endif
