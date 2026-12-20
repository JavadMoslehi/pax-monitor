#ifndef PAX_PAL_BITMAP_H
#define PAX_PAL_BITMAP_H
#include "hps/barcode/hps_barcode.h"
#include "hps/base/hps_bool_type.h"

#ifdef __cplusplus
extern "C" {
#endif

bool pal_bitmap_present(const hps_bitmap_t *b, int x, int y);
unsigned char pal_bitmap_print(const hps_bitmap_t *b);
void bmp_draw_mono_idle_logo(int width, int height);
int bmp_draw_bg_image(int x, int y, const char *file_name);
int bmp_draw_icon_image(const char *file_name, int line);

#ifdef __cplusplus
}
#endif

#endif /* PAX_PAL_BITMAP_H */
