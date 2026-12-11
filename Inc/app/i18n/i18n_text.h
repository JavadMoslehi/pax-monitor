#ifndef APP_I18N_TEXT_H
#define APP_I18N_TEXT_H

#include "app/i18n/app_lang.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct i18n_text_s {
    const char *text[LANG_COUNT]; /* UTF-8 string per language */
} i18n_text_t;

#ifdef __cplusplus
}
#endif

#endif /* APP_I18N_TEXT_H */
