#ifndef SRC_PAL_UI_PAL_FONT_INTERNAL_H
#define SRC_PAL_UI_PAL_FONT_INTERNAL_H

#include "hps/base/hps_stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

uint32_t font_prepare_pax_text(const char *text, char *out, uint32_t out_cap);

#ifdef __cplusplus
}
#endif

#endif
