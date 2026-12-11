#ifndef HPS_MENU_H
#define HPS_MENU_H

/*
 * hps_menu.h -- Brand-agnostic, thread-safe, zero-heap Menu & Input UI engine.
 *
 * Standards : Strict ISO C89/C90 through C23, and C++98 through C++23.
 * Properties: Zero heap allocation, zero VLA, zero SDK/brand coupling.
 *             All platform I/O (display, keypad, timer, i18n title resolver)
 *             is injected via `hps_ui_ops_t` + caller-supplied `void *ctx`.
 */

#include "hps/base/hps_common.h"
#include "hps/base/hps_policy.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ==========================================================================
 * 1. Portable Virtual Key Codes (brand-independent)
 * ========================================================================== */
#include "hps/ui/hps_key.h"

/* ==========================================================================
 * 2. Menu Return Codes & Callback Signatures (Thread-Safe with void *ctx)
 * ========================================================================== */
#include "hps/ui/hps_menu_result.h"

struct hps_menu_s;

#include "hps/ui/hps_menu_action_fn.h"
#include "hps/ui/hps_menu_guard_fn.h"

/* ==========================================================================
 * 3. Brand-Agnostic UI / Display / Keypad / Timer VTable (`hps_ui_ops_t`)
 * ========================================================================== */
#include "hps/ui/hps_ui_ops.h"

/* ==========================================================================
 * 4. Generic Menu Node (`hps_menu_t`)
 * ========================================================================== */
#include "hps/ui/hps_menu_limits.h"


#include "hps/ui/hps_menu_type.h"

/* Optional title resolver hook (e.g., translates `node->tag` on language switch) */
#include "hps/ui/hps_menu_title_fn.h"

#include "hps/ui/hps_menu_session.h"

/* Node manipulation (pure logic, thread-safe, zero global state) */
void               hps_menu_init(hps_menu_t *node,
                                 const char *title,
                                 const void *tag,
                                 hps_menu_action_fn action,
                                 hps_menu_guard_fn guard,
                                 void *user_ctx);
hps_status         hps_menu_add_child(hps_menu_t *parent, hps_menu_t *child);
void               hps_menu_traverse_down(hps_menu_t *menu);
void               hps_menu_traverse_up(hps_menu_t *menu);
void               hps_menu_next_group(hps_menu_t *menu, int32_t page_size);
void               hps_menu_go_to_index(hps_menu_t *menu, int32_t one_based_index);
bool               hps_menu_validate_guard(const hps_menu_t *menu);
hps_menu_result_t  hps_menu_invoke_action(hps_menu_t *menu);
hps_menu_t        *hps_menu_get_selected(const hps_menu_t *menu);

/* Render & execute interactive menu loop on any POS brand */
void               hps_menu_render(const hps_menu_session_t *session, hps_menu_t *menu);
hps_menu_result_t  hps_menu_run(const hps_menu_session_t *session, hps_menu_t *root);

/* ==========================================================================
 * 5. Unified Ranged Input Primitives (replaces ui_GetNumber / _New / Text)
 * ========================================================================== */
#include "hps/ui/hps_input_mode.h"

#include "hps/ui/hps_input_spec.h"

/* Core thread-safe ranged input reader (works on PAX Prolin, Tianyu, Newland, etc.) */
hps_status hps_ui_read_input(const hps_ui_ops_t *ops,
                             void *ops_ctx,
                             const hps_input_spec_t *spec,
                             char *buf,
                             size_t buf_cap,
                             size_t *out_len);

/* Convenience builders for common ranged prompts */
hps_status hps_ui_read_number_range(const hps_ui_ops_t *ops,
                                    void *ops_ctx,
                                    int32_t line,
                                    size_t min_len,
                                    size_t max_len,
                                    bool group_thousands,
                                    bool allow_leading_zero,
                                    uint32_t timeout_ms,
                                    char *buf,
                                    size_t buf_cap);

hps_status hps_ui_read_alpha_range(const hps_ui_ops_t *ops,
                                   void *ops_ctx,
                                   int32_t line,
                                   size_t min_len,
                                   size_t max_len,
                                   bool alnum,
                                   bool uppercase,
                                   uint32_t timeout_ms,
                                   char *buf,
                                   size_t buf_cap);

#ifdef __cplusplus
}
#endif

#endif /* HPS_MENU_H */
