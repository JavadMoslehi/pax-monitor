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
typedef enum hps_key_e {
    HPS_KEY_NONE   = 0,
    HPS_KEY_0      = '0',
    HPS_KEY_1      = '1',
    HPS_KEY_2      = '2',
    HPS_KEY_3      = '3',
    HPS_KEY_4      = '4',
    HPS_KEY_5      = '5',
    HPS_KEY_6      = '6',
    HPS_KEY_7      = '7',
    HPS_KEY_8      = '8',
    HPS_KEY_9      = '9',
    HPS_KEY_00     = 0x10,
    HPS_KEY_ENTER  = 0x0D,
    HPS_KEY_CANCEL = 0x1B,
    HPS_KEY_CLEAR  = 0x08,
    HPS_KEY_UP     = 0x26,
    HPS_KEY_DOWN   = 0x28,
    HPS_KEY_MENU   = 0x24,
    HPS_KEY_ALPHA  = 0x11,
    HPS_KEY_FUNC   = 0x12
} hps_key_t;

/* ==========================================================================
 * 2. Menu Return Codes & Callback Signatures (Thread-Safe with void *ctx)
 * ========================================================================== */
typedef enum hps_menu_result_e {
    HPS_MENU_STAY     = 0,
    HPS_MENU_EXIT_ALL = 1
} hps_menu_result_t;

struct hps_menu_s;

typedef hps_menu_result_t (*hps_menu_action_fn)(struct hps_menu_s *node, void *ctx);
typedef bool              (*hps_menu_guard_fn)(const struct hps_menu_s *node, void *ctx);

/* ==========================================================================
 * 3. Brand-Agnostic UI / Display / Keypad / Timer VTable (`hps_ui_ops_t`)
 * ========================================================================== */
typedef struct hps_ui_ops_s {
    /* Screen primitives */
    void     (*clear_screen)(void *ctx);
    void     (*clear_line)(int32_t line, void *ctx);
    void     (*draw_title)(const char *title, void *ctx);
    void     (*draw_line)(int32_t line, const char *text, bool highlight, bool rtl, void *ctx);
    void     (*draw_center)(int32_t line, const char *text, void *ctx);

    /* Layout & localization queries */
    int32_t  (*max_visible_items)(void *ctx);
    bool     (*is_rtl)(void *ctx);

    /* Keypad & monotonic clock */
    void     (*clear_keys)(void *ctx);
    int32_t  (*poll_key)(void *ctx);           /* returns hps_key_t or 0 if none */
    void     (*delay_ms)(uint32_t ms, void *ctx);
    uint32_t (*now_ms)(void *ctx);             /* monotonic ms clock (replaces global Timer) */
} hps_ui_ops_t;

/* ==========================================================================
 * 4. Generic Menu Node (`hps_menu_t`)
 * ========================================================================== */
#ifndef HPS_MENU_TITLE_MAX
#  define HPS_MENU_TITLE_MAX    48u
#endif
#ifndef HPS_MENU_MAX_CHILDREN
#  define HPS_MENU_MAX_CHILDREN 16u
#endif

typedef struct hps_menu_s {
    char                title[HPS_MENU_TITLE_MAX];
    const void         *tag;           /* optional brand/i18n descriptor (e.g. const i18n_text_t*) */
    hps_menu_action_fn  action;
    hps_menu_guard_fn   guard;
    void               *user_ctx;      /* per-node context passed to action/guard */

    int32_t             selected_index;/* 1-based index into children [1..child_count] */
    int32_t             top_index;     /* 1-based first visible row */

    int32_t             child_count;
    struct hps_menu_s  *children[HPS_MENU_MAX_CHILDREN];
} hps_menu_t;

/* Optional title resolver hook (e.g., translates `node->tag` on language switch) */
typedef const char *(*hps_menu_title_fn)(hps_menu_t *node, char *buf, size_t cap, void *ctx);

typedef struct hps_menu_session_s {
    const hps_ui_ops_t *ops;
    void               *ops_ctx;
    hps_menu_title_fn   resolve_title; /* optional: if NULL, uses node->title directly */
    uint32_t            idle_timeout_ms;
    int32_t             page_step;     /* items jumped on HPS_KEY_MENU (0 -> max_visible) */
} hps_menu_session_t;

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
typedef enum hps_input_mode_e {
    HPS_INPUT_DIGITS = 0,   /* '0'..'9' only */
    HPS_INPUT_DECIMAL,      /* '0'..'9' + '.' (IP address or decimal) */
    HPS_INPUT_AMOUNT,       /* '0'..'9' + '00' + optional thousands grouping */
    HPS_INPUT_ALPHA,        /* T9 multi-tap letters ('a'..'z', 'A'..'Z') */
    HPS_INPUT_ALNUM,        /* T9 multi-tap letters + digits */
    HPS_INPUT_CUSTOM_POLICY /* any character accepted by `char_policy` */
} hps_input_mode_t;

typedef struct hps_input_spec_s {
    hps_input_mode_t   mode;
    size_t             min_len;          /* e.g. 0 (optional), 7 (min ID), 11 (mobile) */
    size_t             max_len;          /* maximum characters accepted */
    int32_t            line;             /* display row index */
    uint32_t           timeout_ms;       /* idle timeout in milliseconds (e.g. 20000) */
    bool               allow_leading_zero;
    bool               group_thousands;  /* format "1000000" -> "1,000,000" on screen */
    bool               auto_dot_3;       /* auto-insert '.' every 3 digits (legacy IP mode) */
    bool               uppercase;        /* start T9 alpha in uppercase */
    char               mask_char;        /* 0 = plain text, '*' = masked PIN/password */
    hps_char_policy_fn char_policy;      /* optional extra policy from hps_policy.h */
} hps_input_spec_t;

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
