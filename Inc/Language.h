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

#include "hps/hps_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LANG_FA = 0,   /* فارسی (RTL) */
    LANG_EN = 1,   /* English (LTR) */
    /* Future languages can be appended right here:
     * LANG_AR = 2,
     * LANG_TR = 3,
     */
    LANG_COUNT
} AppLang;

typedef struct i18n_text_s {
    const char *text[LANG_COUNT]; /* UTF-8 string per language */
} i18n_text_t;

#if !defined(__cplusplus) && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#  define I18N_FA_EN(fa_str_, en_str_) \
       ((i18n_text_t){ .text = { [LANG_FA] = (fa_str_), [LANG_EN] = (en_str_) } })
#  define I18N_ONE(str_) \
       ((i18n_text_t){ .text = { [LANG_FA] = (str_), [LANG_EN] = (str_) } })
#else
#  define I18N_FA_EN(fa_str_, en_str_)  { { (fa_str_), (en_str_) } }
#  define I18N_ONE(str_)                { { (str_), (str_) } }
#endif

void        lang_set(AppLang lang);
AppLang     lang_get(void);
bool        lang_is_rtl(AppLang lang);
bool        lang_is_persian(void);
bool        lang_is_english(void);
const char *lang_code(AppLang lang);
const char *lang_native_name(AppLang lang);
const char *lang_resolve(const i18n_text_t*item);

#ifdef __cplusplus
}
#endif

#endif /* HPS_LANGUAGE_H */
