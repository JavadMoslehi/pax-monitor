#ifndef _FONT_H_
#define _FONT_H_

#include "app/primitive_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum font_target_e {
    FONT_TARGET_DISPLAY = 0,
    FONT_TARGET_PRINTER
} font_target;

typedef enum font_size_e {
    FONT_SIZE_08      = 1,
    FONT_SIZE_12      = 2,
    FONT_SIZE_16      = 3,
    FONT_SIZE_24      = 4,
    FONT_SIZE_24_BOLD = 5,
    FONT_SIZE_32      = 6,
    FONT_SIZE_32_BOLD = 7,
    FONT_SIZE_40      = 8,
    FONT_SIZE_40_BOLD = 9
} font_size;

#define FONT_PRINTER_DEFAULT_SIZE  FONT_SIZE_40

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

const font_ops_t *font_ops_get(void);

int32_t  font_init(void);
void     font_deinit(void);
uint32_t font_open_file(const char *file_name);
void     font_close_file(uint32_t handle);
/* For display fonts this applies the model and density-specific index mapping. */
uint8_t  font_select(font_target target, uint8_t size_index);
/* Raw indices preserve layouts that select a specific PAX font. */
uint8_t  font_select_display_raw(uint8_t raw_index);
font_size font_default_screen_size(void);
void     font_select_default_screen(void);
uint8_t  font_select_raw(font_target target, uint32_t handle, uint8_t raw_index);
uint8_t  font_resolve_display_index(uint8_t size_index);
void     font_toggle_display_density(void);
char     font_char_to_ascii(char c);
char     font_char_to_pax_ps(char c);
void     font_str_to_ascii(char *text, int32_t len, bool reverse);
void     font_str_to_pax_ps(char *text, int32_t len, bool reverse);
/* PAX rendering adapter for UTF-8 labels and legacy terminal field bytes. */
uint32_t font_prepare_pax_text(const char *text, char *out, uint32_t out_cap);
uint32_t font_utf8_to_pax_ps(const char *utf8, char *out_cp1256, uint32_t out_cap);
uint32_t font_pax_ps_to_utf8(const char *cp1256, char *out_utf8, uint32_t out_cap);

extern uint32_t g_display_font_handle;
extern uint32_t g_printer_font_handle;

#ifdef __cplusplus
}
#endif

#endif /* _FONT_H_ */
