#ifndef HPS_LANGUAGE_H
#define HPS_LANGUAGE_H

/*
 * Language.h -- Extensible multi-language (i18n) support with native UTF-8 strings.
 *
 * Adding a new language in the future (e.g. Arabic or Turkish):
 *   1) Add LANG_AR (or LANG_TR) before LANG_COUNT in `AppLang`.
 *   2) Add its descriptor row in `g_lang_meta[]` in `Src/Language.c`.
 *   3) Existing I18N_FA_EN(...) entries keep compiling without changes and
 *      automatically fall back to English/Persian for untranslated items.
 */

#include "hps/base/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "app/i18n/app_lang.h"

#include "app/i18n/i18n_text.h"

#if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define I18N_FA_EN(fa_str_, en_str_)  ((i18n_text_t){ .text = { [LANG_FA] = (fa_str_),    [LANG_EN] = (en_str_) } })
#  define I18N_ONE(str_)                ((i18n_text_t){ .text = { [LANG_FA] = (str_),       [LANG_EN] = (str_) } })
#else
#  define I18N_FA_EN(fa_str_, en_str_)  {{ (fa_str_), (en_str_) }}
#  define I18N_ONE(str_)                {{ (str_), (str_) }}
#endif

void lang_set(app_lang_t lang);
app_lang_t lang_get(void);
bool lang_is_rtl(app_lang_t lang);
bool lang_is_persian(void);
bool lang_is_english(void);
const char *lang_code(app_lang_t lang);
const char *lang_native_name(app_lang_t lang);
const char *lang_resolve(const i18n_text_t *item);
const char *lang_pick(const char *fa_utf8, const char *en_utf8);

/* TR selects UTF-8 for application text. Display and printer drivers handle encoding. */
#ifndef TR
#  define TR(fa_str_, en_str_) lang_pick((fa_str_), (en_str_))
#endif


#include "app/i18n/i18n.h"

#ifdef __cplusplus
}
#endif

#endif /* HPS_LANGUAGE_H */
