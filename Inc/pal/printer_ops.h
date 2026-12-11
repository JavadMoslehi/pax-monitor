#ifndef PAL_PRINTER_OPS_H
#define PAL_PRINTER_OPS_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct printer_ops_s {
    uint8_t (*init)(void);
    void    (*open)(void);
    void    (*close)(void);
    uint8_t (*status)(void);
    bool    (*has_paper)(void);
    int32_t (*line_width_chars)(void);
    void    (*feed_pixels)(int16_t pixels);
    void    (*feed_line)(void);
    void    (*print_line)(char *text, char align);
    void    (*print_line_rev)(char *text);
    uint8_t (*print_logo)(uint8_t *logo);
    void    (*print_barcode)(char *text, char align);
    bool    (*flush)(uint8_t *out_result);
} printer_ops_t;

#ifdef __cplusplus
}
#endif

#endif /* PAL_PRINTER_OPS_H */
