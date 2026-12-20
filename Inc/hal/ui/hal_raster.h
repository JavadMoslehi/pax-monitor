#ifndef HAL_RASTER_H
#define HAL_RASTER_H
#include "hps/barcode/hps_barcode.h"
#include "hps/base/hps_bool_type.h"
/* UI loop owned. Layout uses the same embedded glyphs for LCD and paper. */
void hal_raster_enable(bool on);
bool hal_raster_enabled(void);
bool hal_raster_begin(hps_bitmap_t *b, size_t width, size_t height);
int hal_raster_width(const char *text);
bool hal_raster_text(hps_bitmap_t *b, int top, int height, const char *text,
                     char alignment, bool selected);
#endif
