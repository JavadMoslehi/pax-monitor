#include "hps/i18n/hps_i18n.h"
#include <assert.h>
#include <string.h>

HPS_I18N_ROW_TYPE(test_row_t, 3);
static const test_row_t rows[] = {
    {{ "one", "un", "eins" }},
    {{ NULL, "deux", "" }}
};
static const char *const *row(size_t id)
{
    assert(id < 2u);
    return rows[id].text;
}

int main(void)
{
    static const hps_i18n_catalog_t catalog = HPS_I18N_CATALOG_INIT(row, rows);
    hps_i18n_context_t a = {0};
    hps_i18n_context_t b = {0};
    assert(hps_i18n_init(NULL, &catalog, 0u, 1u) == HPS_ERR_NULL_ARG);
    assert(hps_i18n_init(&a, &catalog, 0u, 1u) == HPS_OK);
    assert(hps_i18n_init(&b, &catalog, 2u, 1u) == HPS_OK);
    assert(!strcmp(hps_i18n_get(&a, 0u), "one"));
    assert(!strcmp(hps_i18n_get(&b, 0u), "eins"));
    assert(!strcmp(hps_i18n_get(&b, 1u), "deux"));
    assert(!strcmp(hps_i18n_get(&a, 1u), "deux"));
    assert(hps_i18n_set_language(&a, 1u) == HPS_OK);
    assert(hps_i18n_set_language(&a, 3u) == HPS_ERR_OUT_OF_RANGE);
    assert(hps_i18n_init(&a, &catalog, 1u, 3u) == HPS_ERR_OUT_OF_RANGE);
    assert(hps_i18n_get(&a, 0u) == rows[0].text[1]);
    assert(hps_i18n_get(&b, 0u) == rows[0].text[2]);
    assert(!*hps_i18n_get(&b, (size_t)-1));
    assert(!*hps_i18n_get(NULL, 0u));
    return 0;
}
