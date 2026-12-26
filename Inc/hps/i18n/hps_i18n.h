#ifndef HPS_I18N_H
#define HPS_I18N_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"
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

#define HPS_I18N_LANGUAGE_INIT(code_, native_name_, direction_) \
    { (code_), (native_name_), (direction_) }

/* Returns self or NULL. Input strings remain owned by the caller. */
hps_i18n_language_t *hps_i18n_language_init(
    hps_i18n_language_t *self, const char *code, const char *native_name,
    hps_i18n_direction_t direction);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
hps_i18n_language_t *(hps_i18n_language_default)(hps_i18n_language_t *self);
hps_i18n_language_t *(hps_i18n_language_copy)(
    hps_i18n_language_t *self,
    const hps_i18n_language_t *other);
hps_i18n_language_t *(hps_i18n_language_move)(hps_i18n_language_t *self, hps_i18n_language_t *other);
void (hps_i18n_language_clear)(hps_i18n_language_t *self);
void (hps_i18n_language_swap)(hps_i18n_language_t *a, hps_i18n_language_t *b);
bool (hps_i18n_language_is_valid)(const hps_i18n_language_t *self);
bool (hps_i18n_language_equals)(const hps_i18n_language_t *a, const hps_i18n_language_t *b);
bool (hps_i18n_language_is_default)(const hps_i18n_language_t *self);
uint8_t *(hps_i18n_language_to_string)(const hps_i18n_language_t *self, uint8_t *buffer, size_t capacity);

hps_i18n_language_t (hps_i18n_language_value)(
    const char * code_, const char * native_name_, hps_i18n_direction_t direction_);
hps_i18n_language_t (hps_i18n_language_make)(
    const char * code_, const char * native_name_, hps_i18n_direction_t direction_);

#if HPS_C_IS_C99
#define hps_i18n_language_make(code_, native_name_, direction_) \
    HPS_LVALUE(hps_i18n_language_t, \
    .code = (code_), .native_name = (native_name_), .direction = (direction_))
#else
#define hps_i18n_language_make hps_i18n_language_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void hps_i18n_language_set_code(hps_i18n_language_t *const self, const char * value);
const char * hps_i18n_language_get_code(const hps_i18n_language_t *const self);
void hps_i18n_language_set_native_name(hps_i18n_language_t *const self, const char * value);
const char * hps_i18n_language_get_native_name(const hps_i18n_language_t *const self);
void hps_i18n_language_set_direction(hps_i18n_language_t *const self, hps_i18n_direction_t value);
hps_i18n_direction_t hps_i18n_language_get_direction(const hps_i18n_language_t *const self);

#ifdef __cplusplus
}
#endif
#endif
