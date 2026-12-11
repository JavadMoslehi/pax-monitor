#include "app/i18n/language.h"

typedef struct {
    const char *code;
    const char *native_name;
    bool        is_rtl;
} lang_meta;

static const lang_meta g_lang_meta[LANG_COUNT] = {
    [LANG_FA] = { .code = "fa", .native_name = "فارسی",   .is_rtl = true  },
    [LANG_EN] = { .code = "en", .native_name = "English", .is_rtl = false }
};

static app_lang_t g_current_lang = LANG_FA;

void lang_set(app_lang_t lang) {
    if ((unsigned int)lang < (unsigned int)LANG_COUNT) {
        g_current_lang = lang;
    } else {
        g_current_lang = LANG_FA;
    }
}
app_lang_t lang_get(void) {
    return g_current_lang;
}

bool lang_is_rtl(app_lang_t lang) {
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

const char *lang_resolve(const i18n_text_t *item) {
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

const char *lang_pick(const char *fa_utf8, const char *en_utf8) {
    if (g_current_lang == LANG_EN) {
        if (en_utf8 && en_utf8[0] != '\0') {
            return en_utf8;
        }
        return fa_utf8 ? fa_utf8 : "" ;
    }
    if (fa_utf8 && fa_utf8[0] != '\0') {
        return fa_utf8;
    }
    return en_utf8 ? en_utf8 : "";
}
