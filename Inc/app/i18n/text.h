#ifndef APP_I18N_TEXT_API_H
#define APP_I18N_TEXT_API_H
#include "app/i18n/i18n_text.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
#define APP_TEXT_ROW(name, fa, en) TXT_ID_##name,
#include "app/i18n/text_catalog.h"
#undef APP_TEXT_ROW
    TXT_ID_COUNT
} text_id_t;

extern const hps_i18n_catalog_t app_text_catalog;

/* Borrowed immutable UTF-8. Use text_get_for for an explicit language. */
const char *text_get(text_id_t id);
const char *text_get_for(text_id_t id, app_lang_t language);
const i18n_text_t *text_item(text_id_t id);

#define TXT(name) text_get(TXT_ID_##name)
#define TXT_ITEM(name) (*text_item(TXT_ID_##name))

#ifdef __cplusplus
}
#endif
#endif
