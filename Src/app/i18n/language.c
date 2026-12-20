#include "app/i18n/language.h"

#include "app/i18n/text.h"

static const hps_i18n_language_t g_lang_meta[LANG_COUNT] = {
    { "fa", "فارسی", HPS_I18N_DIRECTION_RTL },
    { "en", "English", HPS_I18N_DIRECTION_LTR }
};

/* Only the UI loop changes this context. Other tasks use text_get_for. */
static hps_i18n_context_t ui_language = { &app_text_catalog, LANG_FA, LANG_EN };

void lang_set(app_lang_t lang)
{
    if (hps_i18n_set_language(&ui_language, (size_t)lang) != HPS_OK)
        ui_language.language_id = LANG_FA;
}

app_lang_t lang_get(void)
{
    return (app_lang_t)ui_language.language_id;
}

const char *text_get(text_id_t id)
{
    return hps_i18n_get(&ui_language, (size_t)id);
}

bool lang_is_rtl(app_lang_t lang) {
    if ((unsigned int)lang < (unsigned int)LANG_COUNT) {
        return g_lang_meta[lang].direction == HPS_I18N_DIRECTION_RTL;
    }
    return true;
}

bool lang_is_persian(void) {
    return (lang_get() == LANG_FA);
}

bool lang_is_english(void) {
    return (lang_get() == LANG_EN);
}

const char *lang_code(app_lang_t lang) {
    if ((unsigned int)lang < (unsigned int)LANG_COUNT) {
        return g_lang_meta[lang].code;
    }
    return "fa";
}

const char *lang_native_name(app_lang_t lang) {
    if ((unsigned int)lang < (unsigned int)LANG_COUNT) {
        return g_lang_meta[lang].native_name;
    }
    return "فارسی";
}

const char *lang_resolve(const i18n_text_t *item)
{
    return lang_resolve_for(item, lang_get());
}

const char *lang_resolve_for(const i18n_text_t *item, app_lang_t language)
{
    if (!item) return "";
    return hps_i18n_resolve(item->text, LANG_COUNT, (size_t)language, LANG_EN);
}
