#ifndef APP_I18N_H
#define APP_I18N_H

#include "app/i18n/i18n_text.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct i18n_s {
    i18n_text_t text;
    bool has_text;
    
} i18n_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_I18N_H */
