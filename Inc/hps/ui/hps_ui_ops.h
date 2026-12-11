#ifndef HPS_UI_HPS_UI_OPS_H
#define HPS_UI_HPS_UI_OPS_H

#include "hps/base/hps_policy.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct hps_ui_ops_s {
    /* Screen primitives */
    void     (*clear_screen)(void *ctx);
    void     (*clear_line)(int32_t line, void *ctx);
    void     (*draw_title)(const char *title, void *ctx);
    void     (*draw_line)(int32_t line, const char *text, bool highlight, bool rtl, void *ctx);
    void     (*draw_center)(int32_t line, const char *text, void *ctx);

    /* Layout & localization queries */
    int32_t  (*max_visible_items)(void *ctx);
    bool     (*is_rtl)(void *ctx);

    /* Keypad & monotonic clock */
    void     (*clear_keys)(void *ctx);
    int32_t  (*poll_key)(void *ctx);           /* returns hps_key_t or 0 if none */
    void     (*delay_ms)(uint32_t ms, void *ctx);
    uint32_t (*now_ms)(void *ctx);             /* monotonic ms clock (replaces global Timer) */
} hps_ui_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* HPS_UI_HPS_UI_OPS_H */
