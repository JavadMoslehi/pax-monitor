#ifndef PAX_PAL_BITMAP_H
#define PAX_PAL_BITMAP_H

#ifdef __cplusplus
extern "C" {
#endif

void bmp_draw_mono_idle_logo(int width, int height);
int bmp_draw_bg_image(int x, int y, const char *file_name);
int bmp_draw_icon_image(const char *file_name, int line);

#ifdef __cplusplus
}
#endif

#endif /* PAX_PAL_BITMAP_H */
