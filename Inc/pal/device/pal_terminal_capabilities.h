#ifndef PAL_MONITOR_PAL_TERMINAL_CAPABILITIES_H
#define PAL_MONITOR_PAL_TERMINAL_CAPABILITIES_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"

#include "hps/base/hps_bool_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct pal_terminal_capabilities_s {
    bool has_modem;
    bool has_ethernet;
    bool has_cellular;
    bool has_wifi;
    bool has_contactless;
    bool has_contact;
} pal_terminal_capabilities_t;

unsigned char pal_system_get_model(void);
pal_terminal_capabilities_t pal_system_get_capabilities(pal_terminal_capabilities_t *out);

#define PAL_TERMINAL_CAPABILITIES_INIT(has_modem_, has_ethernet_, has_cellular_, has_wifi_, has_contactless_, \
    has_contact_) \
    { (has_modem_), (has_ethernet_), (has_cellular_), (has_wifi_), (has_contactless_), \
    (has_contact_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
pal_terminal_capabilities_t *pal_terminal_capabilities_init(
    pal_terminal_capabilities_t *self, bool has_modem, bool has_ethernet, bool has_cellular,
    bool has_wifi, bool has_contactless, bool has_contact);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
pal_terminal_capabilities_t *(pal_terminal_capabilities_default)(pal_terminal_capabilities_t *self);
pal_terminal_capabilities_t *(pal_terminal_capabilities_copy)(
    pal_terminal_capabilities_t *self,
    const pal_terminal_capabilities_t *other);
pal_terminal_capabilities_t *(pal_terminal_capabilities_move)(
    pal_terminal_capabilities_t *self,
    pal_terminal_capabilities_t *other);
void (pal_terminal_capabilities_clear)(pal_terminal_capabilities_t *self);
void (pal_terminal_capabilities_swap)(pal_terminal_capabilities_t *a, pal_terminal_capabilities_t *b);
bool (pal_terminal_capabilities_is_valid)(const pal_terminal_capabilities_t *self);
bool (pal_terminal_capabilities_equals)(
    const pal_terminal_capabilities_t *a,
    const pal_terminal_capabilities_t *b);
bool (pal_terminal_capabilities_is_default)(const pal_terminal_capabilities_t *self);
uint8_t *(pal_terminal_capabilities_to_string)(
    const pal_terminal_capabilities_t *self,
    uint8_t *buffer,
    size_t capacity);

pal_terminal_capabilities_t (pal_terminal_capabilities_value)(
    bool has_modem_, bool has_ethernet_, bool has_cellular_, bool has_wifi_,
    bool has_contactless_, bool has_contact_);
pal_terminal_capabilities_t (pal_terminal_capabilities_make)(
    bool has_modem_, bool has_ethernet_, bool has_cellular_, bool has_wifi_,
    bool has_contactless_, bool has_contact_);

#if HPS_C_IS_C99
#define pal_terminal_capabilities_make(has_modem_, has_ethernet_, has_cellular_, has_wifi_, has_contactless_, \
    has_contact_) \
    HPS_LVALUE(pal_terminal_capabilities_t, \
    .has_modem = (has_modem_), .has_ethernet = (has_ethernet_), .has_cellular = (has_cellular_), \
    .has_wifi = (has_wifi_), .has_contactless = (has_contactless_), \
    .has_contact = (has_contact_))
#else
#define pal_terminal_capabilities_make pal_terminal_capabilities_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void pal_terminal_capabilities_set_has_modem(pal_terminal_capabilities_t *const self, bool value);
bool pal_terminal_capabilities_get_has_modem(const pal_terminal_capabilities_t *const self);
void pal_terminal_capabilities_set_has_ethernet(pal_terminal_capabilities_t *const self, bool value);
bool pal_terminal_capabilities_get_has_ethernet(const pal_terminal_capabilities_t *const self);
void pal_terminal_capabilities_set_has_cellular(pal_terminal_capabilities_t *const self, bool value);
bool pal_terminal_capabilities_get_has_cellular(const pal_terminal_capabilities_t *const self);
void pal_terminal_capabilities_set_has_wifi(pal_terminal_capabilities_t *const self, bool value);
bool pal_terminal_capabilities_get_has_wifi(const pal_terminal_capabilities_t *const self);
void pal_terminal_capabilities_set_has_contactless(pal_terminal_capabilities_t *const self, bool value);
bool pal_terminal_capabilities_get_has_contactless(const pal_terminal_capabilities_t *const self);
void pal_terminal_capabilities_set_has_contact(pal_terminal_capabilities_t *const self, bool value);
bool pal_terminal_capabilities_get_has_contact(const pal_terminal_capabilities_t *const self);

#ifdef __cplusplus
}
#endif

#endif
