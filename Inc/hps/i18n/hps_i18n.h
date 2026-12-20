#ifndef HPS_I18N_H
#define HPS_I18N_H
#include "hps/base/hps_stddef.h"
#include "hps/base/hps_status.h"
#include "hps/base/hps_attributes.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    HPS_I18N_DIRECTION_LTR,
    HPS_I18N_DIRECTION_RTL
} hps_i18n_direction_t;

typedef struct {
    const char *code;
    const char *native_name;
    hps_i18n_direction_t direction;
} hps_i18n_language_t;

/* The provider returns a borrowed row of language_count pointers or NULL.
 * A typed accessor keeps nested arrays intact, without flattening or casts. */
typedef const char *const *(*hps_i18n_row_fn)(size_t id);
typedef struct {
    hps_i18n_row_fn row;
    size_t text_count;
    size_t language_count;
} hps_i18n_catalog_t;

typedef struct {
    const hps_i18n_catalog_t *catalog;
    size_t language_id;
    size_t fallback_id;
} hps_i18n_context_t;

#define HPS_I18N_ROW_TYPE(name, width) typedef struct { const char *text[width]; } name
#define HPS_I18N_CATALOG_INIT(fn, rows) \
    { (fn), sizeof(rows) / sizeof((rows)[0]), \
      sizeof((rows)[0].text) / sizeof((rows)[0].text[0]) }

HPS_NODISCARD hps_status_t hps_i18n_init(hps_i18n_context_t *self,
    const hps_i18n_catalog_t *catalog, size_t language_id, size_t fallback_id);
HPS_NODISCARD hps_status_t hps_i18n_set_language(hps_i18n_context_t *self, size_t language_id);
HPS_NODISCARD const char *hps_i18n_get(const hps_i18n_context_t *self, size_t id);
HPS_NODISCARD const char *hps_i18n_get_for(const hps_i18n_catalog_t *catalog,
    size_t id, size_t language_id, size_t fallback_id);
HPS_NODISCARD const char *hps_i18n_resolve(const char *const *row, size_t width,
    size_t language_id, size_t fallback_id);
#ifdef __cplusplus
}
#endif
#endif
