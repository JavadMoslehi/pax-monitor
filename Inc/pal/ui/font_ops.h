#ifndef PAL_FONT_OPS_H
#define PAL_FONT_OPS_H

#include "pal/ui/font_target.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct font_ops_s {
    int32_t  (*init)(void);
    void     (*deinit)(void);
    uint32_t (*open_file)(const char *file_name);
    void     (*close_file)(uint32_t handle);
    uint8_t  (*select)(font_target target, uint8_t size_index);
    uint8_t  (*select_raw)(font_target target, uint32_t handle, uint8_t raw_index);
    uint8_t  (*resolve_display_index)(uint8_t size_index);
    void     (*toggle_display_density)(void);
    char     (*char_to_ascii)(char c);
    char     (*char_to_pax_ps)(char c);
    void     (*str_to_ascii)(char *text, int32_t len, bool reverse);
    void     (*str_to_pax_ps)(char *text, int32_t len, bool reverse);
    uint32_t (*utf8_to_pax_ps)(const char *utf8, char *out_cp1256, uint32_t out_cap);
    uint32_t (*pax_ps_to_utf8)(const char *cp1256, char *out_utf8, uint32_t out_cap);
} font_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* PAL_FONT_OPS_H */
