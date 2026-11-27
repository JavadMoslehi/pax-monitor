#include "Language.h"

typedef struct {
    const char *code;
    const char *native_name;
    bool        is_rtl;
} lang_meta;

static const lang_meta g_lang_meta[LANG_COUNT] = {
    [LANG_FA] = { .code = "fa", .native_name = "فارسی",   .is_rtl = true  },
    [LANG_EN] = { .code = "en", .native_name = "English", .is_rtl = false }
};

static AppLang g_current_lang = LANG_FA;

void lang_set(AppLang lang) {
    if ((unsigned int)lang < (unsigned int)LANG_COUNT) {
        g_current_lang = lang;
    } else {
        g_current_lang = LANG_FA;
    }
}

AppLang lang_get(void) {
    return g_current_lang;
}

bool lang_is_rtl(AppLang lang) {
    if ((unsigned int)lang < (unsigned int)LANG_COUNT) {
        return g_lang_meta[lang].is_rtl;
    }
    return true;
}

bool lang_is_persian(void) {
    return (g_current_lang == LANG_FA);
}

bool lang_is_english(void) {
    return (g_current_lang == LANG_EN);
}

const char *lang_code(AppLang lang) {
    if ((unsigned int)lang < (unsigned int)LANG_COUNT) {
        return g_lang_meta[lang].code;
    }
    return "fa";
}

const char *lang_native_name(AppLang lang) {
    if ((unsigned int)lang < (unsigned int)LANG_COUNT) {
        return g_lang_meta[lang].native_name;
    }
    return "فارسی";
}

const char *lang_resolve(const I18nText *item) {
    if (!item) return "";
    if ((unsigned int)g_current_lang < (unsigned int)LANG_COUNT) {
        const char *s = item->text[g_current_lang];
        if (s && s[0] != '\0') return s;
    }
    if (item->text[LANG_EN] && item->text[LANG_EN][0] != '\0') {
        return item->text[LANG_EN];
    }
    if (item->text[LANG_FA] && item->text[LANG_FA][0] != '\0') {
        return item->text[LANG_FA];
    }
    for (unsigned int i = 0u; i < (unsigned int)LANG_COUNT; ++i) {
        if (item->text[i] && item->text[i][0] != '\0') {
            return item->text[i];
        }
    }
    return "";
}
