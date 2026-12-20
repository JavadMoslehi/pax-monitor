#include "app/i18n/language.h"
#include "app/i18n/text.h"
#include <assert.h>
#include <string.h>

int main(void)
{
    int i;
    const i18n_text_t title = TXT_ITEM(PURCHASE);
    const i18n_text_t fallback = {{ "", "fallback" }};
    const i18n_text_t missing_en = {{ "فارسی", NULL }};
    const char *borrowed;
    for (i = 0; i < TXT_ID_COUNT; ++i) {
        const i18n_text_t *row = text_item((text_id_t)i);
        assert(row->text[LANG_FA] && row->text[LANG_FA][0]);
        assert(row->text[LANG_EN] && row->text[LANG_EN][0]);
        assert(text_get_for((text_id_t)i, LANG_FA) == row->text[LANG_FA]);
        assert(text_get_for((text_id_t)i, LANG_EN) == row->text[LANG_EN]);
    }
    lang_set(LANG_FA);
    borrowed = TXT(AMOUNT_RIAL);
    assert(!strcmp(borrowed, "مبلغ (ریال)"));
    assert(!strcmp(lang_resolve(&title), "خرید"));
    lang_set(LANG_EN);
    assert(!strcmp(TXT(AMOUNT_RIAL), "Amount (rial)"));
    assert(!strcmp(lang_resolve(&title), "Purchase"));
    assert(!strcmp(borrowed, "مبلغ (ریال)"));
    assert(!strcmp(lang_resolve_for(&fallback, LANG_FA), "fallback"));
    assert(!strcmp(lang_resolve_for(&missing_en, LANG_EN), "فارسی"));
    assert(!*text_get((text_id_t)-1) && !*text_get(TXT_ID_COUNT));
    return 0;
}
