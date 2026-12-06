//#include "hps/hps_menu.h"
//#include <stdio.h>
//#include <string.h>
//
///* ==========================================================================
// * 1. Menu Tree Pure Operations (Zero Global State, Thread-Safe)
// * ========================================================================== */
//
//static void hps_menu_copy_str(char *dst, size_t dst_cap, const char *src) {
//    size_t i = 0u;
//    if (!dst || dst_cap == 0u) return;
//    if (!src) {
//        dst[0] = '\0';
//        return;
//    }
//    while (i + 1u < dst_cap && src[i] != '\0') {
//        dst[i] = src[i];
//        ++i;
//    }
//    dst[i] = '\0';
//}
//
//void hps_menu_init(hps_menu_t *node,
//                   const char *title,
//                   const void *tag,
//                   hps_menu_action_fn action,
//                   hps_menu_guard_fn guard,
//                   void *user_ctx) {
//    size_t i;
//    if (!node) return;
//    hps_menu_copy_str(node->title, sizeof(node->title), title);
//    node->tag            = tag;
//    node->action         = action;
//    node->guard          = guard;
//    node->user_ctx       = user_ctx;
//    node->selected_index = 1;
//    node->top_index      = 1;
//    node->child_count    = 0;
//    for (i = 0u; i < HPS_MENU_MAX_CHILDREN; ++i) {
//        node->children[i] = (hps_menu_t *)0;
//    }
//}
//
//hps_status hps_menu_add_child(hps_menu_t *parent, hps_menu_t *child) {
//    if (!parent || !child) return HPS_ERR_NULL_ARG;
//    if (parent->child_count < 0 || (size_t)parent->child_count >= HPS_MENU_MAX_CHILDREN) {
//        return HPS_ERR_OVERFLOW;
//    }
//    parent->children[parent->child_count++] = child;
//    return HPS_OK;
//}
//
//void hps_menu_traverse_down(hps_menu_t *menu) {
//    if (!menu || menu->child_count <= 0) return;
//    menu->selected_index += 1;
//    if (menu->selected_index > menu->child_count) {
//        menu->selected_index = 1;
//    }
//}
//
//void hps_menu_traverse_up(hps_menu_t *menu) {
//    if (!menu || menu->child_count <= 0) return;
//    menu->selected_index -= 1;
//    if (menu->selected_index <= 0) {
//        menu->selected_index = menu->child_count;
//    }
//}
//
//void hps_menu_next_group(hps_menu_t *menu, int32_t page_size) {
//    int32_t step = (page_size > 0) ? page_size : 4;
//    if (!menu || menu->child_count <= 0) return;
//    menu->top_index += step;
//    if (menu->top_index > menu->child_count) {
//        menu->top_index = 1;
//    }
//    menu->selected_index = menu->top_index;
//}
//
//void hps_menu_go_to_index(hps_menu_t *menu, int32_t one_based_index) {
//    if (!menu || menu->child_count <= 0) return;
//    if (one_based_index >= 1 && one_based_index <= menu->child_count) {
//        menu->selected_index = one_based_index;
//    }
//}
//
//bool hps_menu_validate_guard(const hps_menu_t *menu) {
//    if (!menu) return false;
//    return menu->guard ? menu->guard(menu, menu->user_ctx) : true;
//}
//
//hps_menu_result_t hps_menu_invoke_action(hps_menu_t *menu) {
//    if (!menu) return HPS_MENU_STAY;
//    return menu->action ? menu->action(menu, menu->user_ctx) : HPS_MENU_STAY;
//}
//
//hps_menu_t *hps_menu_get_selected(const hps_menu_t *menu) {
//    if (!menu || menu->child_count <= 0) return (hps_menu_t *)0;
//    if (menu->selected_index < 1 || menu->selected_index > menu->child_count) {
//        return (hps_menu_t *)0;
//    }
//    return menu->children[menu->selected_index - 1];
//}
//
///* ==========================================================================
// * 2. Brand-Agnostic Menu Renderer & Event Loop
// * ========================================================================== */
//
//static const char *hps_menu_get_title(const hps_menu_session_t *session,
//                                      hps_menu_t *node,
//                                      char *buf,
//                                      size_t cap) {
//    if (!node) return "";
//    if (session && session->resolve_title) {
//        const char *res = session->resolve_title(node, buf, cap, session->ops_ctx);
//        if (res) return res;
//    }
//    hps_menu_copy_str(buf, cap, node->title);
//    return buf;
//}
//
//void hps_menu_render(const hps_menu_session_t *session, hps_menu_t *menu) {
//    const hps_ui_ops_t *ops;
//    int32_t max_vis;
//    int32_t vis_count;
//    int32_t row;
//    bool rtl;
//    char title_buf[96];
//
//    if (!session || !session->ops || !menu) return;
//    ops = session->ops;
//
//    max_vis = ops->max_visible_items ? ops->max_visible_items(session->ops_ctx) : 4;
//    if (max_vis <= 0) return;
//
//    rtl = ops->is_rtl ? ops->is_rtl(session->ops_ctx) : false;
//
//    if (ops->draw_title) {
//        ops->draw_title(hps_menu_get_title(session, menu, title_buf, sizeof(title_buf)),
//                        session->ops_ctx);
//    }
//
//    if (menu->selected_index > menu->top_index + (max_vis - 1)) {
//        menu->top_index = menu->selected_index - (max_vis - 1);
//    }
//    if (menu->selected_index < menu->top_index) {
//        menu->top_index = menu->selected_index;
//    }
//    if (menu->top_index < 1) {
//        menu->top_index = 1;
//    }
//
//    vis_count = ((menu->child_count - menu->top_index) > (max_vis - 1))
//        ? max_vis
//        : (menu->child_count - menu->top_index + 1);
//    if (vis_count < 0) vis_count = 0;
//
//    for (row = 0; row < vis_count; ++row) {
//        int32_t item_num = menu->top_index + row;
//        hps_menu_t *child = menu->children[item_num - 1];
//        char item_title[96];
//        char line_buf[128];
//        const char *resolved;
//        bool is_sel = (item_num == menu->selected_index);
//
//        if (!child) continue;
//        resolved = hps_menu_get_title(session, child, item_title, sizeof(item_title));
//        if (rtl) {
//            sprintf(line_buf, " %ld-%s", (long)item_num, resolved);
//        } else {
//            sprintf(line_buf, " %ld. %s", (long)item_num, resolved);
//        }
//
//        if (ops->draw_line) {
//            ops->draw_line(row + 1, line_buf, is_sel, rtl, session->ops_ctx);
//        }
//    }
//
//    for (row = vis_count + 1; row <= max_vis; ++row) {
//        if (ops->clear_line) {
//            ops->clear_line(row, session->ops_ctx);
//        } else if (ops->draw_line) {
//            ops->draw_line(row, "", false, rtl, session->ops_ctx);
//        }
//    }
//}
//
//hps_menu_result_t hps_menu_run(const hps_menu_session_t *session, hps_menu_t *root) {
//    const hps_ui_ops_t *ops;
//    uint32_t last_activity_ms;
//    uint32_t timeout_ms;
//    int32_t page_step;
//
//    if (!session || !session->ops || !root) return HPS_MENU_STAY;
//    ops = session->ops;
//    timeout_ms = (session->idle_timeout_ms > 0u) ? session->idle_timeout_ms : 30000u;
//    page_step  = (session->page_step > 0)
//        ? session->page_step
//        : (ops->max_visible_items ? ops->max_visible_items(session->ops_ctx) : 4);
//
//    if (ops->clear_keys)   ops->clear_keys(session->ops_ctx);
//    if (ops->clear_screen) ops->clear_screen(session->ops_ctx);
//    hps_menu_render(session, root);
//
//    last_activity_ms = ops->now_ms ? ops->now_ms(session->ops_ctx) : 0u;
//
//    for (;;) {
//        int32_t key = ops->poll_key ? ops->poll_key(session->ops_ctx) : HPS_KEY_NONE;
//        if (key == HPS_KEY_NONE) {
//            if (ops->now_ms && (ops->now_ms(session->ops_ctx) - last_activity_ms) >= timeout_ms) {
//                return HPS_MENU_EXIT_ALL;
//            }
//            if (ops->delay_ms) ops->delay_ms(50u, session->ops_ctx);
//            continue;
//        }
//
//        if (ops->now_ms) {
//            last_activity_ms = ops->now_ms(session->ops_ctx);
//        }
//
//        if (key >= HPS_KEY_1 && key <= HPS_KEY_9) {
//            hps_menu_go_to_index(root, (key - HPS_KEY_0));
//        } else {
//            switch (key) {
//            case HPS_KEY_DOWN:
//                hps_menu_traverse_down(root);
//                break;
//            case HPS_KEY_UP:
//                hps_menu_traverse_up(root);
//                break;
//            case HPS_KEY_MENU:
//                hps_menu_next_group(root, page_step);
//                break;
//            case HPS_KEY_ENTER: {
//                hps_menu_t *sub = hps_menu_get_selected(root);
//                if (sub && hps_menu_validate_guard(sub)) {
//                    if (sub->child_count > 0) {
//                        hps_menu_result_t r = hps_menu_run(session, sub);
//                        if (r == HPS_MENU_EXIT_ALL) return HPS_MENU_EXIT_ALL;
//                    } else if (sub->action) {
//                        hps_menu_result_t r = hps_menu_invoke_action(sub);
//                        if (r == HPS_MENU_EXIT_ALL) return HPS_MENU_EXIT_ALL;
//                    } else {
//                        if (ops->clear_screen) ops->clear_screen(session->ops_ctx);
//                        return HPS_MENU_EXIT_ALL;
//                    }
//                }
//                break;
//            }
//            case HPS_KEY_CANCEL:
//                return HPS_MENU_STAY;
//            default:
//                break;
//            }
//        }
//
//        if (ops->now_ms) {
//            last_activity_ms = ops->now_ms(session->ops_ctx);
//        }
//        if (ops->clear_screen) ops->clear_screen(session->ops_ctx);
//        hps_menu_render(session, root);
//    }
//}
//
///* ==========================================================================
// * 3. Unified Thread-Safe Ranged Input Reader (`hps_ui_read_input`)
// * ========================================================================== */
//
//static void hps_format_thousands(const char *src, char *dst, size_t dst_cap) {
//    size_t len = strlen(src);
//    size_t first_grp;
//    size_t si = 0u;
//    size_t di = 0u;
//
//    if (dst_cap == 0u) return;
//    if (len == 0u) {
//        dst[0] = '\0';
//        return;
//    }
//    first_grp = len % 3u;
//    if (first_grp == 0u) first_grp = 3u;
//
//    while (si < len && di + 1u < dst_cap) {
//        if (si > 0u && ((si - first_grp) % 3u == 0u) && di + 2u < dst_cap) {
//            dst[di++] = ',';
//        }
//        dst[di++] = src[si++];
//    }
//    dst[di] = '\0';
//}
//
//static char hps_t9_pick_char(int32_t digit_idx, size_t tap_idx, hps_input_mode_t mode, bool upper) {
//    static const char *const k_alpha_map[10] = {
//        " 0", "qz.1", "abc2", "def3", "ghi4", "jkl5", "mno6", "prs7", "tuv8", "wxy9"
//    };
//    static const char *const k_alpha_only_map[10] = {
//        " ", "qz", "abc", "def", "ghi", "jkl", "mno", "prs", "tuv", "wxy"
//    };
//    const char *tbl = (mode == HPS_INPUT_ALPHA) ? k_alpha_only_map[digit_idx] : k_alpha_map[digit_idx];
//    size_t tlen = strlen(tbl);
//    char ch = tbl[tap_idx % tlen];
//    if (upper && ch >= 'a' && ch <= 'z') {
//        ch = (char)(ch - ('a' - 'A'));
//    }
//    return ch;
//}
//
//static bool hps_input_char_allowed(const hps_input_spec_t *spec, char ch) {
//    if (spec->char_policy && !spec->char_policy(ch)) {
//        return false;
//    }
//    switch (spec->mode) {
//    case HPS_INPUT_DIGITS:
//    case HPS_INPUT_AMOUNT:
//        return hps_char_digit(ch);
//    case HPS_INPUT_DECIMAL:
//        return hps_char_digit(ch) || (ch == '.');
//    case HPS_INPUT_ALPHA:
//        return hps_char_alpha(ch) || (ch == ' ');
//    case HPS_INPUT_ALNUM:
//        return hps_char_alnum(ch) || (ch == ' ') || (ch == '.');
//    case HPS_INPUT_CUSTOM_POLICY:
//        return spec->char_policy ? spec->char_policy(ch) : hps_char_printable(ch);
//    default:
//        return false;
//    }
//}
//
//hps_status hps_ui_read_input(const hps_ui_ops_t *ops,
//                             void *ops_ctx,
//                             const hps_input_spec_t *spec,
//                             char *buf,
//                             size_t buf_cap,
//                             size_t *out_len) {
//    size_t len;
//    uint32_t timeout_ms;
//    uint32_t last_key_ms;
//    uint32_t last_tap_ms = 0u;
//    int32_t last_digit = -1;
//    size_t tap_idx = 0u;
//    bool upper;
//    char disp[96];
//
//    if (!ops || !spec || !buf) return HPS_ERR_NULL_ARG;
//    if (buf_cap <= spec->max_len || spec->min_len > spec->max_len) {
//        return HPS_ERR_OVERFLOW;
//    }
//
//    len = strlen(buf);
//    if (len > spec->max_len) {
//        buf[spec->max_len] = '\0';
//        len = spec->max_len;
//    }
//
//    timeout_ms  = (spec->timeout_ms > 0u) ? spec->timeout_ms : 20000u;
//    upper       = spec->uppercase;
//    last_key_ms = ops->now_ms ? ops->now_ms(ops_ctx) : 0u;
//
//    if (ops->clear_keys) ops->clear_keys(ops_ctx);
//    if (ops->clear_line) ops->clear_line(spec->line, ops_ctx);
//
//    for (;;) {
//        int32_t key;
//        uint32_t now;
//
//        if (spec->mask_char != '\0') {
//            size_t m = (len < sizeof(disp) - 1u) ? len : (sizeof(disp) - 1u);
//            memset(disp, (unsigned char)spec->mask_char, m);
//            disp[m] = '\0';
//        } else if (spec->group_thousands &&
//                   (spec->mode == HPS_INPUT_DIGITS || spec->mode == HPS_INPUT_AMOUNT)) {
//            hps_format_thousands(buf, disp, sizeof(disp));
//        } else {
//            hps_menu_copy_str(disp, sizeof(disp), buf);
//        }
//
//        if (ops->draw_center) {
//            ops->draw_center(spec->line, disp, ops_ctx);
//        } else if (ops->draw_line) {
//            ops->draw_line(spec->line, disp, false, false, ops_ctx);
//        }
//
//        key = ops->poll_key ? ops->poll_key(ops_ctx) : HPS_KEY_NONE;
//        now = ops->now_ms ? ops->now_ms(ops_ctx) : 0u;
//
//        if (key == HPS_KEY_NONE) {
//            if (ops->now_ms && (now - last_key_ms) >= timeout_ms) {
//                return HPS_ERR_UNDERFLOW;
//            }
//            if (ops->delay_ms) ops->delay_ms(50u, ops_ctx);
//            continue;
//        }
//
//        last_key_ms = now;
//
//        if (key == HPS_KEY_CANCEL) {
//            return HPS_ERR_UNDERFLOW;
//        }
//        if (key == HPS_KEY_ENTER) {
//            if (len >= spec->min_len && len <= spec->max_len) {
//                if (out_len) *out_len = len;
//                return HPS_OK;
//            }
//            continue;
//        }
//        if (key == HPS_KEY_CLEAR) {
//            if (len > 0u) {
//                --len;
//                buf[len] = '\0';
//                last_digit = -1;
//                tap_idx = 0u;
//            }
//            continue;
//        }
//        if (key == HPS_KEY_ALPHA) {
//            upper = !upper;
//            continue;
//        }
//
//        if (key == HPS_KEY_00 && (spec->mode == HPS_INPUT_DIGITS || spec->mode == HPS_INPUT_AMOUNT)) {
//            if (!spec->allow_leading_zero && len == 0u) continue;
//            if (len + 2u <= spec->max_len && hps_input_char_allowed(spec, '0')) {
//                buf[len++] = '0';
//                buf[len++] = '0';
//                buf[len]   = '\0';
//            }
//            continue;
//        }
//
//        if ((key == HPS_KEY_UP || key == HPS_KEY_DOWN) && spec->mode == HPS_INPUT_DECIMAL) {
//            if (len < spec->max_len && hps_input_char_allowed(spec, '.')) {
//                buf[len++] = '.';
//                buf[len]   = '\0';
//            }
//            continue;
//        }
//
//        if (key >= HPS_KEY_0 && key <= HPS_KEY_9) {
//            int32_t d = key - HPS_KEY_0;
//
//            if (spec->mode == HPS_INPUT_ALPHA ||
//                spec->mode == HPS_INPUT_ALNUM ||
//                spec->mode == HPS_INPUT_CUSTOM_POLICY) {
//                bool multi_tap = (d == last_digit) && (len > 0u) &&
//                                 (ops->now_ms && (now - last_tap_ms) <= 600u);
//                if (multi_tap) {
//                    char ch;
//                    ++tap_idx;
//                    ch = hps_t9_pick_char(d, tap_idx, spec->mode, upper);
//                    if (hps_input_char_allowed(spec, ch)) {
//                        buf[len - 1u] = ch;
//                    }
//                    last_tap_ms = now;
//                } else if (len < spec->max_len) {
//                    char ch;
//                    tap_idx = 0u;
//                    ch = hps_t9_pick_char(d, tap_idx, spec->mode, upper);
//                    if (hps_input_char_allowed(spec, ch)) {
//                        buf[len++] = ch;
//                        buf[len]   = '\0';
//                        last_digit  = d;
//                        last_tap_ms = now;
//                    }
//                }
//            } else {
//                char ch = (char)('0' + d);
//                if (d == 0 && !spec->allow_leading_zero && len == 0u) {
//                    continue;
//                }
//                if (len < spec->max_len && hps_input_char_allowed(spec, ch)) {
//                    if (spec->auto_dot_3 && spec->mode == HPS_INPUT_DECIMAL) {
//                        const char *dot = strrchr(buf, '.');
//                        size_t seg_len = dot ? (size_t)(len - (size_t)(dot + 1 - buf)) : len;
//                        if (seg_len >= 3u && len + 1u < spec->max_len) {
//                            buf[len++] = '.';
//                        }
//                    }
//                    buf[len++] = ch;
//                    buf[len]   = '\0';
//                }
//            }
//        }
//    }
//}
//
//hps_status hps_ui_read_number_range(const hps_ui_ops_t *ops,
//                                    void *ops_ctx,
//                                    int32_t line,
//                                    size_t min_len,
//                                    size_t max_len,
//                                    bool group_thousands,
//                                    bool allow_leading_zero,
//                                    uint32_t timeout_ms,
//                                    char *buf,
//                                    size_t buf_cap) {
//    hps_input_spec_t spec = HPS_ZERO_INIT_;
//    memset(&spec, 0, sizeof(spec));
//    spec.mode               = group_thousands ? HPS_INPUT_AMOUNT : HPS_INPUT_DIGITS;
//    spec.min_len            = min_len;
//    spec.max_len            = max_len;
//    spec.line               = line;
//    spec.timeout_ms         = timeout_ms;
//    spec.allow_leading_zero = allow_leading_zero;
//    spec.group_thousands    = group_thousands;
//    return hps_ui_read_input(ops, ops_ctx, &spec, buf, buf_cap, (size_t *)0);
//}
//
//hps_status hps_ui_read_alpha_range(const hps_ui_ops_t *ops,
//                                   void *ops_ctx,
//                                   int32_t line,
//                                   size_t min_len,
//                                   size_t max_len,
//                                   bool alnum,
//                                   bool uppercase,
//                                   uint32_t timeout_ms,
//                                   char *buf,
//                                   size_t buf_cap) {
//    hps_input_spec_t spec;
//    memset(&spec, 0, sizeof(spec));
//    spec.mode       = alnum ? HPS_INPUT_ALNUM : HPS_INPUT_ALPHA;
//    spec.min_len    = min_len;
//    spec.max_len    = max_len;
//    spec.line       = line;
//    spec.timeout_ms = timeout_ms;
//    spec.uppercase  = uppercase;
//    return hps_ui_read_input(ops, ops_ctx, &spec, buf, buf_cap, (size_t *)0);
//}






























































#include "hps/hps_menu.h"
#include <string.h>

/* ==========================================================================
 * 1. Menu Tree Pure Operations (Zero Global State, Thread-Safe)
 * ========================================================================== */

static void hps_menu_copy_str(char* dst, size_t dst_cap, const char* src) {
    size_t i = 0u;
    if (!dst || dst_cap == 0u) return;
    if (!src) {
        dst[0] = '\0';
        return;
    }
    while (i + 1u < dst_cap && src[i] != '\0') {
        dst[i] = src[i];
        ++i;
    }
    dst[i] = '\0';
}

void hps_menu_init(hps_menu_t* node,
    const char* title,
    const void* tag,
    hps_menu_action_fn action,
    hps_menu_guard_fn guard,
    void* user_ctx) {
    size_t i;
    if (!node) return;
    hps_menu_copy_str(node->title, sizeof(node->title), title);
    node->tag = tag;
    node->action = action;
    node->guard = guard;
    node->user_ctx = user_ctx;
    node->selected_index = 1;
    node->top_index = 1;
    node->child_count = 0;
    for (i = 0u; i < HPS_MENU_MAX_CHILDREN; ++i) {
        node->children[i] = (hps_menu_t*)0;
    }
}

hps_status hps_menu_add_child(hps_menu_t* parent, hps_menu_t* child) {
    if (!parent || !child) return HPS_ERR_NULL_ARG;
    if (parent->child_count < 0 || (size_t)parent->child_count >= HPS_MENU_MAX_CHILDREN) {
        return HPS_ERR_OVERFLOW;
    }
    parent->children[parent->child_count++] = child;
    return HPS_OK;
}

void hps_menu_traverse_down(hps_menu_t* menu) {
    if (!menu || menu->child_count <= 0) return;
    menu->selected_index += 1;
    if (menu->selected_index > menu->child_count) {
        menu->selected_index = 1;
    }
}

void hps_menu_traverse_up(hps_menu_t* menu) {
    if (!menu || menu->child_count <= 0) return;
    menu->selected_index -= 1;
    if (menu->selected_index <= 0) {
        menu->selected_index = menu->child_count;
    }
}

void hps_menu_next_group(hps_menu_t* menu, int32_t page_size) {
    int32_t step = (page_size > 0) ? page_size : 4;
    if (!menu || menu->child_count <= 0) return;
    menu->top_index += step;
    if (menu->top_index > menu->child_count) {
        menu->top_index = 1;
    }
    menu->selected_index = menu->top_index;
}

void hps_menu_go_to_index(hps_menu_t* menu, int32_t one_based_index) {
    if (!menu || menu->child_count <= 0) return;
    if (one_based_index >= 1 && one_based_index <= menu->child_count) {
        menu->selected_index = one_based_index;
    }
}

bool hps_menu_validate_guard(const hps_menu_t* menu) {
    if (!menu) return false;
    return menu->guard ? menu->guard(menu, menu->user_ctx) : true;
}

hps_menu_result_t hps_menu_invoke_action(hps_menu_t* menu) {
    if (!menu) return HPS_MENU_STAY;
    return menu->action ? menu->action(menu, menu->user_ctx) : HPS_MENU_STAY;
}

hps_menu_t* hps_menu_get_selected(const hps_menu_t* menu) {
    if (!menu || menu->child_count <= 0) return (hps_menu_t*)0;
    if (menu->selected_index < 1 || menu->selected_index > menu->child_count) {
        return (hps_menu_t*)0;
    }
    return menu->children[menu->selected_index - 1];
}

/* ==========================================================================
 * 2. Brand-Agnostic Menu Renderer & Event Loop
 * ========================================================================== */

static const char* hps_menu_get_title(const hps_menu_session_t* session,
    hps_menu_t* node,
    char* buf,
    size_t cap) {
    if (!node) return "";
    if (session && session->resolve_title) {
        const char* res = session->resolve_title(node, buf, cap, session->ops_ctx);
        if (res) return res;
    }
    hps_menu_copy_str(buf, cap, node->title);
    return buf;
}

static void hps_menu_format_item(char* dst, size_t dst_cap, int32_t num, const char* title, bool rtl) {
    char num_buf[16];
    size_t nlen = 0u;
    size_t di = 0u;
    long v = (long)num;
    unsigned long uv;
    if (!dst || dst_cap == 0u) return;
    if (di + 1u < dst_cap) dst[di++] = ' ';
    if (v < 0) {
        if (di + 1u < dst_cap) dst[di++] = '-';
        uv = (unsigned long)(-v);
    }
    else {
        uv = (unsigned long)v;
    }
    do {
        num_buf[nlen++] = (char)('0' + (uv % 10ul));
        uv /= 10ul;
    } while (uv > 0ul && nlen < sizeof(num_buf));
    while (nlen > 0u && di + 1u < dst_cap) {
        dst[di++] = num_buf[--nlen];
    }
    if (rtl) {
        if (di + 1u < dst_cap) dst[di++] = '-';
    }
    else {
        if (di + 1u < dst_cap) dst[di++] = '.';
        if (di + 1u < dst_cap) dst[di++] = ' ';
    }
    if (title) {
        size_t ti = 0u;
        while (title[ti] != '\0' && di + 1u < dst_cap) {
            dst[di++] = title[ti++];
        }
    }
    dst[di] = '\0';
}

void hps_menu_render(const hps_menu_session_t* session, hps_menu_t* menu) {
    const hps_ui_ops_t* ops;
    int32_t max_vis;
    int32_t vis_count;
    int32_t row;
    bool rtl;
    char title_buf[96];

    if (!session || !session->ops || !menu) return;
    ops = session->ops;

    max_vis = ops->max_visible_items ? ops->max_visible_items(session->ops_ctx) : 4;
    if (max_vis <= 0) return;

    rtl = ops->is_rtl ? ops->is_rtl(session->ops_ctx) : false;

    if (ops->draw_title) {
        ops->draw_title(hps_menu_get_title(session, menu, title_buf, sizeof(title_buf)),
            session->ops_ctx);
    }

    if (menu->selected_index > menu->top_index + (max_vis - 1)) {
        menu->top_index = menu->selected_index - (max_vis - 1);
    }
    if (menu->selected_index < menu->top_index) {
        menu->top_index = menu->selected_index;
    }
    if (menu->top_index < 1) {
        menu->top_index = 1;
    }

    vis_count = ((menu->child_count - menu->top_index) > (max_vis - 1))
        ? max_vis
        : (menu->child_count - menu->top_index + 1);
    if (vis_count < 0) vis_count = 0;

    for (row = 0; row < vis_count; ++row) {
        int32_t item_num = menu->top_index + row;
        hps_menu_t* child = menu->children[item_num - 1];
        char item_title[96];
        char line_buf[128];
        const char* resolved;
        bool is_sel = (item_num == menu->selected_index);

        if (!child) continue;
        resolved = hps_menu_get_title(session, child, item_title, sizeof(item_title));
        hps_menu_format_item(line_buf, sizeof(line_buf), item_num, resolved, rtl);

        if (ops->draw_line) {
            ops->draw_line(row + 1, line_buf, is_sel, rtl, session->ops_ctx);
        }
    }

    for (row = vis_count + 1; row <= max_vis; ++row) {
        if (ops->clear_line) {
            ops->clear_line(row, session->ops_ctx);
        }
        else if (ops->draw_line) {
            ops->draw_line(row, "", false, rtl, session->ops_ctx);
        }
    }
}

hps_menu_result_t hps_menu_run(const hps_menu_session_t* session, hps_menu_t* root) {
    const hps_ui_ops_t* ops;
    uint32_t last_activity_ms;
    uint32_t timeout_ms;
    int32_t page_step;

    if (!session || !session->ops || !root) return HPS_MENU_STAY;
    ops = session->ops;
    timeout_ms = (session->idle_timeout_ms > 0u) ? session->idle_timeout_ms : 30000u;
    page_step = (session->page_step > 0)
        ? session->page_step
        : (ops->max_visible_items ? ops->max_visible_items(session->ops_ctx) : 4);

    if (ops->clear_keys)   ops->clear_keys(session->ops_ctx);
    if (ops->clear_screen) ops->clear_screen(session->ops_ctx);
    hps_menu_render(session, root);

    last_activity_ms = ops->now_ms ? ops->now_ms(session->ops_ctx) : 0u;

    for (;;) {
        int32_t key = ops->poll_key ? ops->poll_key(session->ops_ctx) : HPS_KEY_NONE;
        if (key == HPS_KEY_NONE) {
            if (ops->now_ms && (ops->now_ms(session->ops_ctx) - last_activity_ms) >= timeout_ms) {
                return HPS_MENU_EXIT_ALL;
            }
            if (ops->delay_ms) ops->delay_ms(50u, session->ops_ctx);
            continue;
        }

        if (ops->now_ms) {
            last_activity_ms = ops->now_ms(session->ops_ctx);
        }

        if (key >= HPS_KEY_1 && key <= HPS_KEY_9) {
            hps_menu_go_to_index(root, (key - HPS_KEY_0));
        }
        else {
            switch (key) {
            case HPS_KEY_DOWN:
                hps_menu_traverse_down(root);
                break;
            case HPS_KEY_UP:
                hps_menu_traverse_up(root);
                break;
            case HPS_KEY_MENU:
                hps_menu_next_group(root, page_step);
                break;
            case HPS_KEY_ENTER: {
                hps_menu_t* sub = hps_menu_get_selected(root);
                if (sub && hps_menu_validate_guard(sub)) {
                    if (sub->child_count > 0) {
                        hps_menu_result_t r = hps_menu_run(session, sub);
                        if (r == HPS_MENU_EXIT_ALL) return HPS_MENU_EXIT_ALL;
                    }
                    else if (sub->action) {
                        hps_menu_result_t r = hps_menu_invoke_action(sub);
                        if (r == HPS_MENU_EXIT_ALL) return HPS_MENU_EXIT_ALL;
                    }
                    else {
                        if (ops->clear_screen) ops->clear_screen(session->ops_ctx);
                        return HPS_MENU_EXIT_ALL;
                    }
                }
                break;
            }
            case HPS_KEY_CANCEL:
                return HPS_MENU_STAY;
            default:
                break;
            }
        }

        if (ops->now_ms) {
            last_activity_ms = ops->now_ms(session->ops_ctx);
        }
        if (ops->clear_screen) ops->clear_screen(session->ops_ctx);
        hps_menu_render(session, root);
    }
}

/* ==========================================================================
 * 3. Unified Thread-Safe Ranged Input Reader (`hps_ui_read_input`)
 * ========================================================================== */

static void hps_format_thousands(const char* src, char* dst, size_t dst_cap) {
    size_t len = strlen(src);
    size_t first_grp;
    size_t si = 0u;
    size_t di = 0u;

    if (dst_cap == 0u) return;
    if (len == 0u) {
        dst[0] = '\0';
        return;
    }
    first_grp = len % 3u;
    if (first_grp == 0u) first_grp = 3u;

    while (si < len && di + 1u < dst_cap) {
        if (si > 0u && ((si - first_grp) % 3u == 0u) && di + 2u < dst_cap) {
            dst[di++] = ',';
        }
        dst[di++] = src[si++];
    }
    dst[di] = '\0';
}

static char hps_t9_pick_char(int32_t digit_idx, size_t tap_idx, hps_input_mode_t mode, bool upper) {
    static const char* const k_alpha_map[10] = {
        " 0", "qz.1", "abc2", "def3", "ghi4", "jkl5", "mno6", "prs7", "tuv8", "wxy9"
    };
    static const char* const k_alpha_only_map[10] = {
        " ", "qz", "abc", "def", "ghi", "jkl", "mno", "prs", "tuv", "wxy"
    };
    const char* tbl = (mode == HPS_INPUT_ALPHA) ? k_alpha_only_map[digit_idx] : k_alpha_map[digit_idx];
    size_t tlen = strlen(tbl);
    char ch = tbl[tap_idx % tlen];
    if (upper && ch >= 'a' && ch <= 'z') {
        ch = (char)(ch - ('a' - 'A'));
    }
    return ch;
}

static bool hps_input_char_allowed(const hps_input_spec_t* spec, char ch) {
    if (spec->char_policy && !spec->char_policy(ch)) {
        return false;
    }
    switch (spec->mode) {
    case HPS_INPUT_DIGITS:
    case HPS_INPUT_AMOUNT:
        return hps_char_digit(ch);
    case HPS_INPUT_DECIMAL:
        return hps_char_digit(ch) || (ch == '.');
    case HPS_INPUT_ALPHA:
        return hps_char_alpha(ch) || (ch == ' ');
    case HPS_INPUT_ALNUM:
        return hps_char_alnum(ch) || (ch == ' ') || (ch == '.');
    case HPS_INPUT_CUSTOM_POLICY:
        return spec->char_policy ? spec->char_policy(ch) : hps_char_printable(ch);
    default:
        return false;
    }
}

hps_status hps_ui_read_input(const hps_ui_ops_t* ops,
    void* ops_ctx,
    const hps_input_spec_t* spec,
    char* buf,
    size_t buf_cap,
    size_t* out_len) {
    size_t len;
    uint32_t timeout_ms;
    uint32_t last_key_ms;
    uint32_t last_tap_ms = 0u;
    int32_t last_digit = -1;
    size_t tap_idx = 0u;
    bool upper;
    char disp[96];

    if (!ops || !spec || !buf) return HPS_ERR_NULL_ARG;
    if (buf_cap <= spec->max_len || spec->min_len > spec->max_len) {
        return HPS_ERR_OVERFLOW;
    }

    len = strlen(buf);
    if (len > spec->max_len) {
        buf[spec->max_len] = '\0';
        len = spec->max_len;
    }

    timeout_ms = (spec->timeout_ms > 0u) ? spec->timeout_ms : 20000u;
    upper = spec->uppercase;
    last_key_ms = ops->now_ms ? ops->now_ms(ops_ctx) : 0u;

    if (ops->clear_keys) ops->clear_keys(ops_ctx);
    if (ops->clear_line) ops->clear_line(spec->line, ops_ctx);

    for (;;) {
        int32_t key;
        uint32_t now;

        if (spec->mask_char != '\0') {
            size_t m = (len < sizeof(disp) - 1u) ? len : (sizeof(disp) - 1u);
            memset(disp, (unsigned char)spec->mask_char, m);
            disp[m] = '\0';
        }
        else if (spec->group_thousands &&
            (spec->mode == HPS_INPUT_DIGITS || spec->mode == HPS_INPUT_AMOUNT)) {
            hps_format_thousands(buf, disp, sizeof(disp));
        }
        else {
            hps_menu_copy_str(disp, sizeof(disp), buf);
        }

        if (ops->draw_center) {
            ops->draw_center(spec->line, disp, ops_ctx);
        }
        else if (ops->draw_line) {
            ops->draw_line(spec->line, disp, false, false, ops_ctx);
        }

        key = ops->poll_key ? ops->poll_key(ops_ctx) : HPS_KEY_NONE;
        now = ops->now_ms ? ops->now_ms(ops_ctx) : 0u;

        if (key == HPS_KEY_NONE) {
            if (ops->now_ms && (now - last_key_ms) >= timeout_ms) {
                return HPS_ERR_UNDERFLOW;
            }
            if (ops->delay_ms) ops->delay_ms(50u, ops_ctx);
            continue;
        }

        last_key_ms = now;

        if (key == HPS_KEY_CANCEL) {
            return HPS_ERR_UNDERFLOW;
        }
        if (key == HPS_KEY_ENTER) {
            if (len >= spec->min_len && len <= spec->max_len) {
                if (out_len) *out_len = len;
                return HPS_OK;
            }
            continue;
        }
        if (key == HPS_KEY_CLEAR) {
            if (len > 0u) {
                --len;
                buf[len] = '\0';
                last_digit = -1;
                tap_idx = 0u;
            }
            continue;
        }
        if (key == HPS_KEY_ALPHA) {
            upper = !upper;
            continue;
        }

        if (key == HPS_KEY_00 && (spec->mode == HPS_INPUT_DIGITS || spec->mode == HPS_INPUT_AMOUNT)) {
            if (!spec->allow_leading_zero && len == 0u) continue;
            if (len + 2u <= spec->max_len && hps_input_char_allowed(spec, '0')) {
                buf[len++] = '0';
                buf[len++] = '0';
                buf[len] = '\0';
            }
            continue;
        }

        if ((key == HPS_KEY_UP || key == HPS_KEY_DOWN) && spec->mode == HPS_INPUT_DECIMAL) {
            if (len < spec->max_len && hps_input_char_allowed(spec, '.')) {
                buf[len++] = '.';
                buf[len] = '\0';
            }
            continue;
        }

        if (key >= HPS_KEY_0 && key <= HPS_KEY_9) {
            int32_t d = key - HPS_KEY_0;

            if (spec->mode == HPS_INPUT_ALPHA ||
                spec->mode == HPS_INPUT_ALNUM ||
                spec->mode == HPS_INPUT_CUSTOM_POLICY) {
                bool multi_tap = (d == last_digit) && (len > 0u) &&
                    (ops->now_ms && (now - last_tap_ms) <= 600u);
                if (multi_tap) {
                    char ch;
                    ++tap_idx;
                    ch = hps_t9_pick_char(d, tap_idx, spec->mode, upper);
                    if (hps_input_char_allowed(spec, ch)) {
                        buf[len - 1u] = ch;
                    }
                    last_tap_ms = now;
                }
                else if (len < spec->max_len) {
                    char ch;
                    tap_idx = 0u;
                    ch = hps_t9_pick_char(d, tap_idx, spec->mode, upper);
                    if (hps_input_char_allowed(spec, ch)) {
                        buf[len++] = ch;
                        buf[len] = '\0';
                        last_digit = d;
                        last_tap_ms = now;
                    }
                }
            }
            else {
                char ch = (char)('0' + d);
                if (d == 0 && !spec->allow_leading_zero && len == 0u) {
                    continue;
                }
                if (len < spec->max_len && hps_input_char_allowed(spec, ch)) {
                    if (spec->auto_dot_3 && spec->mode == HPS_INPUT_DECIMAL) {
                        const char* dot = strrchr(buf, '.');
                        size_t seg_len = dot ? (size_t)(len - (size_t)(dot + 1 - buf)) : len;
                        if (seg_len >= 3u && len + 1u < spec->max_len) {
                            buf[len++] = '.';
                        }
                    }
                    buf[len++] = ch;
                    buf[len] = '\0';
                }
            }
        }
    }
}

hps_status hps_ui_read_number_range(const hps_ui_ops_t* ops,
    void* ops_ctx,
    int32_t line,
    size_t min_len,
    size_t max_len,
    bool group_thousands,
    bool allow_leading_zero,
    uint32_t timeout_ms,
    char* buf,
    size_t buf_cap) {
    hps_input_spec_t spec;
    memset(&spec, 0, sizeof(spec));
    memset(&spec, 0, sizeof(spec));
    spec.mode = group_thousands ? HPS_INPUT_AMOUNT : HPS_INPUT_DIGITS;
    spec.min_len = min_len;
    spec.max_len = max_len;
    spec.line = line;
    spec.timeout_ms = timeout_ms;
    spec.allow_leading_zero = allow_leading_zero;
    spec.group_thousands = group_thousands;
    return hps_ui_read_input(ops, ops_ctx, &spec, buf, buf_cap, (size_t*)0);
}

hps_status hps_ui_read_alpha_range(const hps_ui_ops_t* ops,
    void* ops_ctx,
    int32_t line,
    size_t min_len,
    size_t max_len,
    bool alnum,
    bool uppercase,
    uint32_t timeout_ms,
    char* buf,
    size_t buf_cap) {
    hps_input_spec_t spec;
    memset(&spec, 0, sizeof(spec));
    spec.mode = alnum ? HPS_INPUT_ALNUM : HPS_INPUT_ALPHA;
    spec.min_len = min_len;
    spec.max_len = max_len;
    spec.line = line;
    spec.timeout_ms = timeout_ms;
    spec.uppercase = uppercase;
    return hps_ui_read_input(ops, ops_ctx, &spec, buf, buf_cap, (size_t*)0);
}
