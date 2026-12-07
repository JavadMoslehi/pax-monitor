#ifndef HPS_COLOR_H
#define HPS_COLOR_H

/*
 * hps_color.h -- Portable 24-bit RGB / 32-bit ARGB color utilities (C89..C23 & C++).
 * Properties: Header-only, zero heap, zero SDK/brand coupling, thread-safe.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t hps_rgb_t;   /* 0x00RRGGBB */
typedef uint32_t hps_argb_t;  /* 0xAARRGGBB */

/* Common standard colors */
#define HPS_COLOR_BLACK       ((hps_rgb_t)0x000000ul)
#define HPS_COLOR_WHITE       ((hps_rgb_t)0xFFFFFFul)
#define HPS_COLOR_RED         ((hps_rgb_t)0xFF0000ul)
#define HPS_COLOR_GREEN       ((hps_rgb_t)0x00FF00ul)
#define HPS_COLOR_BLUE        ((hps_rgb_t)0x0000FFul)
#define HPS_COLOR_YELLOW      ((hps_rgb_t)0xFFFF00ul)
#define HPS_COLOR_CYAN        ((hps_rgb_t)0x00FFFFul)
#define HPS_COLOR_MAGENTA     ((hps_rgb_t)0xFF00FFul)
#define HPS_COLOR_GRAY        ((hps_rgb_t)0x808080ul)
#define HPS_COLOR_DARK_GRAY   ((hps_rgb_t)0x404040ul)
#define HPS_COLOR_LIGHT_GRAY  ((hps_rgb_t)0xC0C0C0ul)
#define HPS_COLOR_ORANGE      ((hps_rgb_t)0xFFA500ul)
#define HPS_COLOR_NAVY        ((hps_rgb_t)0x000080ul)

static hps_inline hps_rgb_t hps_color_rgb(uint8_t r, uint8_t g, uint8_t b) {
    return (((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b);
}

static hps_inline hps_argb_t hps_color_argb(uint8_t a, uint8_t r, uint8_t g, uint8_t b) {
    return (((uint32_t)a << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b);
}

static hps_inline hps_argb_t hps_color_with_alpha(uint8_t a, hps_rgb_t rgb) {
    return (((uint32_t)a << 24) | (rgb & 0x00FFFFFFul));
}

static hps_inline uint8_t hps_color_alpha(hps_argb_t c) { return (uint8_t)((c >> 24) & 0xFFu); }
static hps_inline uint8_t hps_color_red(hps_argb_t c)   { return (uint8_t)((c >> 16) & 0xFFu); }
static hps_inline uint8_t hps_color_green(hps_argb_t c) { return (uint8_t)((c >> 8)  & 0xFFu); }
static hps_inline uint8_t hps_color_blue(hps_argb_t c)  { return (uint8_t)(c & 0xFFu); }

/* Convert 24-bit RGB888 -> 16-bit RGB565 (common on embedded POS LCDs) */
static hps_inline uint16_t hps_color_to_rgb565(hps_rgb_t rgb) {
    uint16_t r = (uint16_t)((rgb >> 19) & 0x1Fu);
    uint16_t g = (uint16_t)((rgb >> 10) & 0x3Fu);
    uint16_t b = (uint16_t)((rgb >> 3)  & 0x1Fu);
    return (uint16_t)((r << 11) | (g << 5) | b);
}

#ifdef __cplusplus
}
#endif

#endif /* HPS_COLOR_H */
