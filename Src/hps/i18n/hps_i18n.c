#include "hps/i18n/hps_i18n.h"

hps_status_t hps_i18n_init(hps_i18n_context_t *self,
    const hps_i18n_catalog_t *catalog, size_t language_id, size_t fallback_id)
{
    if (self == NULL || catalog == NULL || catalog->row == NULL) return HPS_ERR_NULL_ARG;
    if (catalog->text_count == 0u || language_id >= catalog->language_count ||
        fallback_id >= catalog->language_count) return HPS_ERR_OUT_OF_RANGE;
    self->catalog = catalog;
    self->language_id = language_id;
    self->fallback_id = fallback_id;
    return HPS_OK;
}

hps_status_t hps_i18n_set_language(hps_i18n_context_t *self, size_t language_id)
{
    if (self == NULL || self->catalog == NULL) return HPS_ERR_NULL_ARG;
    if (language_id >= self->catalog->language_count) return HPS_ERR_OUT_OF_RANGE;
    self->language_id = language_id;
    return HPS_OK;
}

const char *hps_i18n_resolve(const char *const *row, size_t width,
    size_t language_id, size_t fallback_id)
{
    const char *value;
    if (row == NULL || fallback_id >= width) return "";
    value = language_id < width ? row[language_id] : NULL;
    if (value == NULL || value[0] == '\0') value = row[fallback_id];
    if (value == NULL || value[0] == '\0') value = row[0];
    return value != NULL ? value : "";
}

const char *hps_i18n_get_for(const hps_i18n_catalog_t *catalog,
    size_t id, size_t language_id, size_t fallback_id)
{
    if (catalog == NULL || catalog->row == NULL || id >= catalog->text_count ||
        fallback_id >= catalog->language_count) return "";
    return hps_i18n_resolve(catalog->row(id), catalog->language_count, language_id, fallback_id);
}

const char *hps_i18n_get(const hps_i18n_context_t *self, size_t id)
{
    if (self == NULL) return "";
    return hps_i18n_get_for(self->catalog, id, self->language_id, self->fallback_id);
}
