#include "app/i18n/text.h"
#include "app/i18n/language.h"

static const i18n_text_t catalog[] = {
#define APP_TEXT_ROW(name, fa, en) {{ fa, en }},
#include "app/i18n/text_catalog.h"
#undef APP_TEXT_ROW
};

typedef char text_catalog_layout_check[
    (LANG_FA == 0 && LANG_EN == 1 &&
     sizeof(catalog) / sizeof(catalog[0]) == TXT_ID_COUNT) ? 1 : -1];

const i18n_text_t *text_item(text_id_t id)
{
    static const i18n_text_t empty = {{ "", "" }};
    if ((unsigned int)id >= (unsigned int)TXT_ID_COUNT) return &empty;
    return &catalog[id];
}

static const char *const *catalog_row(size_t id)
{
    if (id >= (size_t)TXT_ID_COUNT) return NULL;
    return catalog[id].text;
}

const hps_i18n_catalog_t app_text_catalog = HPS_I18N_CATALOG_INIT(catalog_row, catalog);

const char *text_get_for(text_id_t id, app_lang_t language)
{
    return hps_i18n_get_for(&app_text_catalog, (size_t)id, (size_t)language, LANG_EN);
}

