#ifndef APP_I18N_LANGUAGE_H
#define APP_I18N_LANGUAGE_H

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "app/i18n/app_lang.h"

#include "app/i18n/i18n_text.h"

void lang_set(app_lang_t lang);
app_lang_t lang_get(void);
bool lang_is_rtl(app_lang_t lang);
bool lang_is_persian(void);
bool lang_is_english(void);
const char *lang_code(app_lang_t lang);
const char *lang_native_name(app_lang_t lang);
const char *lang_resolve(const i18n_text_t *item);
const char *lang_resolve_for(const i18n_text_t *item, app_lang_t language);

#include "app/i18n/i18n.h"

#ifdef __cplusplus
}
#endif

#endif /* APP_I18N_LANGUAGE_H */
