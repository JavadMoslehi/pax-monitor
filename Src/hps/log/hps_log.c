#include "hps/base/hps_thread_local.h"
#include "hps/string/hps_fixed_str.h"
#include "hps/base/hps_common.h"
#include "hps/memory/hps_memory.h"
#include "hps/log/hps_log.h"
/*
 * hps_log.c -- Pure ISO C89/C99/C++ self-contained embedded logger engine.
 * Zero heap allocation, zero VLA, zero libc vsnprintf dependency.
 */

typedef struct hps_log_mod_entry_s {
    hps_cstr_field(name, 4); /* 4-char padded tag + NUL */
    unsigned char level;
    bool          registered;
} hps_log_mod_entry;

typedef struct hps_log_c89_ctx_s {
    unsigned char level;
    unsigned int mod_id;
    const char* file;
    const char* func;
    long line;
    bool active;
} hps_log_c89_ctx;

static hps_log_sink      g_sinks[HPS_LOG_MAX_SINKS];
static hps_log_mod_entry g_mods[HPS_LOG_MAX_MODULES];
static hps_log_hooks     g_hooks;
static unsigned char       g_global_level = HPS_LOG_LVL_TRACE;
static unsigned char       g_default_level = HPS_LOG_LVL_ERR;
static bool                g_ansi_color = false;
static bool                g_initialized = false;
static HPS_THREAD_LOCAL hps_log_c89_ctx   g_c89_ctx;

/* ============================================================================
 * Bounded Zero-Dependency String Builder & Micro-Formatter
 * ============================================================================ */
typedef struct hps_buf_s {
    char* data;
    size_t cap;
    size_t len;
} hps_log_buf;

static void buf_init(hps_log_buf* b, char* mem, size_t cap) {
    b->data = mem;
    b->cap = cap;
    b->len = 0u;
    if (cap > 0u) b->data[0] = '\0';
}

static void buf_putc(hps_log_buf* b, char c) {
    if (b->len + 1u < b->cap) {
        b->data[b->len++] = c;
        b->data[b->len] = '\0';
    }
}

static void buf_puts_n(hps_log_buf* b, const char* s, size_t n) {
    size_t i;
    if (!s) return;
    for (i = 0u; i < n; ++i) {
        if (b->len + 1u >= b->cap) break;
        b->data[b->len++] = s[i];
    }
    if (b->cap > 0u) b->data[b->len] = '\0';
}

static void buf_puts(hps_log_buf* b, const char* s) {
    if (!s) s = "(null)";
    while (*s != '\0' && (b->len + 1u < b->cap)) {
        b->data[b->len++] = *s++;
    }
    if (b->cap > 0u) b->data[b->len] = '\0';
}

static void buf_put_uint(hps_log_buf* b, unsigned long val, unsigned int base,
    bool upper, int width, char pad_ch, bool left_align) {
    const char* digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
    hps_cstr_field(tmp, 31);
    int n = 0;
    int pad;

    if (val == 0ul) {
        tmp[n++] = '0';
    }
    else {
        while (val > 0ul && n < (int)sizeof(tmp)) {
            tmp[n++] = digits[val % base];
            val /= base;
        }
    }

    pad = (width > n) ? (width - n) : 0;
    if (!left_align) {
        while (pad-- > 0) buf_putc(b, pad_ch);
    }
    while (n-- > 0) buf_putc(b, tmp[n]);
    if (left_align) {
        while (pad-- > 0) buf_putc(b, ' ');
    }
}

static void buf_put_sint(hps_log_buf* b, long val, int width, char pad_ch, bool left_align) {
    unsigned long mag;
    bool neg = false;

    if (val < 0l) {
        neg = true;
        mag = (unsigned long)(-(val + 1l)) + 1ul; /* avoids LONG_MIN UB */
    }
    else {
        mag = (unsigned long)val;
    }

    if (neg && pad_ch == '0' && !left_align) {
        buf_putc(b, '-');
        if (width > 0) width--;
        buf_put_uint(b, mag, 10u, false, width, '0', false);
    }
    else {
        hps_cstr_field(tmp, 31);
        int n = 0;
        int pad;
        if (mag == 0ul) {
            tmp[n++] = '0';
        }
        else {
            while (mag > 0ul && n < (int)sizeof(tmp) - 1) {
                tmp[n++] = (char)('0' + (mag % 10ul));
                mag /= 10ul;
            }
        }
        if (neg) tmp[n++] = '-';
        pad = (width > n) ? (width - n) : 0;
        if (!left_align) {
            while (pad-- > 0) buf_putc(b, ' ');
        }
        while (n-- > 0) buf_putc(b, tmp[n]);
        if (left_align) {
            while (pad-- > 0) buf_putc(b, ' ');
        }
    }
}

/* Supports: %d, %i, %u, %x, %X, %p, %c, %s, %%, width, 0-pad, -, %.Ns, h/l/z */
static void buf_vfmt(hps_log_buf* b, const char* fmt, va_list args) {
    const char* p = fmt;
    if (!p) return;

    while (*p != '\0' && (b->len + 1u < b->cap)) {
        bool left_align = false;
        char pad_ch = ' ';
        int  width = 0;
        int  prec = -1;
        int  len_mod = 0; /* 0: int, 1: long, 2: size_t */

        if (*p != '%') {
            buf_putc(b, *p++);
            continue;
        }
        p++;
        if (*p == '%') {
            buf_putc(b, '%');
            p++;
            continue;
        }

        while (*p == '-' || *p == '0') {
            if (*p == '-') left_align = true;
            if (*p == '0') pad_ch = '0';
            p++;
        }
        if (left_align) pad_ch = ' ';

        while (*p >= '0' && *p <= '9') {
            width = width * 10 + (*p - '0');
            p++;
        }

        if (*p == '.') {
            p++;
            prec = 0;
            while (*p >= '0' && *p <= '9') {
                prec = prec * 10 + (*p - '0');
                p++;
            }
        }

        if (*p == 'l') {
            len_mod = 1;
            p++;
            if (*p == 'l') p++;
        }
        else if (*p == 'h') {
            p++;
            if (*p == 'h') p++;
        }
        else if (*p == 'z') {
            len_mod = 2;
            p++;
        }

        switch (*p) {
        case 'd':
        case 'i': {
            long v = (len_mod == 1) ? va_arg(args, long) : (long)va_arg(args, int);
            buf_put_sint(b, v, width, pad_ch, left_align);
            break;
        }
        case 'u': {
            unsigned long v = (len_mod == 1) ? va_arg(args, unsigned long)
                : (len_mod == 2) ? (unsigned long)va_arg(args, size_t)
                : (unsigned long)va_arg(args, unsigned int);
            buf_put_uint(b, v, 10u, false, width, pad_ch, left_align);
            break;
        }
        case 'x':
        case 'X': {
            unsigned long v = (len_mod == 1) ? va_arg(args, unsigned long)
                : (len_mod == 2) ? (unsigned long)va_arg(args, size_t)
                : (unsigned long)va_arg(args, unsigned int);
            buf_put_uint(b, v, 16u, (*p == 'X'), width, pad_ch, left_align);
            break;
        }
        case 'p': {
            unsigned long v = (unsigned long)(size_t)va_arg(args, const void*);
            buf_puts(b, "0x");
            buf_put_uint(b, v, 16u, false, (int)(sizeof(void*) * 2u), '0', false);
            break;
        }
        case 'c': {
            char ch = (char)va_arg(args, int);
            buf_putc(b, ch);
            break;
        }
        case 's': {
            const char* s = va_arg(args, const char*);
            size_t slen = 0u;
            int pad;
            if (!s) s = "(null)";
            while (s[slen] != '\0' && (prec < 0 || (int)slen < prec)) slen++;
            pad = (width > (int)slen) ? (width - (int)slen) : 0;
            if (!left_align) {
                while (pad-- > 0) buf_putc(b, ' ');
            }
            buf_puts_n(b, s, slen);
            if (left_align) {
                while (pad-- > 0) buf_putc(b, ' ');
            }
            break;
        }
        default:
            if (*p != '\0') buf_putc(b, *p);
            break;
        }
        if (*p != '\0') p++;
    }
}

/* ============================================================================
 * Helpers: Basename, Lock, Level Tag/Color, Sink Dispatch
 * ============================================================================ */
static const char* path_basename(const char* path) {
    const char* base;
    const char* p;
    if (!path) return "";
    base = path;
    for (p = path; *p != '\0'; ++p) {
        if (*p == '/' || *p == '\\') {
            base = p + 1;
        }
    }
    return base;
}

static void log_lock(bool acquire) {
    if (g_hooks.lock) {
        g_hooks.lock(acquire, g_hooks.ctx);
    }
}

static char level_char(unsigned char lvl) {
    switch (lvl) {
    case HPS_LOG_LVL_ERR:   return 'E';
    case HPS_LOG_LVL_WARN:  return 'W';
    case HPS_LOG_LVL_INFO:  return 'I';
    case HPS_LOG_LVL_DBG:   return 'D';
    case HPS_LOG_LVL_TRACE: return 'T';
    default:                return '?';
    }
}

static const char* level_ansi(unsigned char lvl) {
    switch (lvl) {
    case HPS_LOG_LVL_ERR:   return "\x1B[31m"; /* Red */
    case HPS_LOG_LVL_WARN:  return "\x1B[33m"; /* Yellow */
    case HPS_LOG_LVL_INFO:  return "\x1B[32m"; /* Green */
    case HPS_LOG_LVL_DBG:   return "\x1B[36m"; /* Cyan */
    case HPS_LOG_LVL_TRACE: return "\x1B[90m"; /* Gray */
    default:                return "";
    }
}

static void dispatch_line(unsigned char level, const char* line, size_t len) {
    unsigned int i;
    for (i = 0u; i < HPS_LOG_MAX_SINKS; ++i) {
        if (g_sinks[i].enabled && g_sinks[i].write && level <= g_sinks[i].max_level) {
            g_sinks[i].write(line, len, g_sinks[i].ctx);
        }
    }
}

static void format_prefix(hps_log_buf* b, unsigned char level, unsigned int mod_id) {
    if (g_ansi_color) {
        buf_puts(b, level_ansi(level));
    }

    if (g_hooks.time_ms) {
        unsigned long ms = g_hooks.time_ms(g_hooks.ctx);
        unsigned long sec = ms / 1000ul;
        unsigned long rem = ms % 1000ul;
        buf_put_uint(b, sec, 10u, false, 4, '0', false);
        buf_putc(b, '.');
        buf_put_uint(b, rem, 10u, false, 3, '0', false);
        buf_putc(b, ' ');
    }

    buf_putc(b, '[');
    buf_putc(b, level_char(level));
    buf_puts(b, "][");
    if (mod_id < HPS_LOG_MAX_MODULES && g_mods[mod_id].registered) {
        buf_puts(b, g_mods[mod_id].name);
    }
    else {
        buf_puts(b, "M");
        buf_put_uint(b, (unsigned long)mod_id, 10u, false, 3, '0', false);
    }
    buf_puts(b, "] ");
}

static void finish_line(hps_log_buf* b, unsigned char level,
    const char* file, const char* func, long line) {
    size_t tail_need = (g_ansi_color ? 6u : 2u) + 1u;

    /* Always include short basename:line (and function name) on every log level */
    (void)level;
    {
        const char* base = path_basename(file);
        if (base[0] != '\0') {
            buf_puts(b, " (");
            buf_puts(b, base);
            buf_putc(b, ':');
            buf_put_sint(b, line, 0, ' ', false);
            if (func && func[0] != '\0') {
                buf_putc(b, ' ');
                buf_puts(b, func);
            }
            buf_putc(b, ')');
        }
    }

    /* Reserve room for ANSI reset + CRLF even on truncated lines */
    if (b->len + tail_need > b->cap && b->cap > tail_need) {
        b->len = b->cap - tail_need;
        b->data[b->len] = '\0';
    }
    if (g_ansi_color) {
        buf_puts(b, "\x1B[0m");
    }
    buf_putc(b, '\r');
    buf_putc(b, '\n');
}

/* ============================================================================
 * Public Lifecycle & Configuration API
 * ============================================================================ */
void hps_log_init(unsigned char default_mod_level) {
    unsigned int i;
    hps_memset(g_sinks, 0, sizeof(g_sinks));
    hps_memset(g_mods, 0, sizeof(g_mods));
    hps_zero_obj(g_hooks);
    hps_zero_obj(g_c89_ctx);

    g_default_level = default_mod_level;
    g_global_level = HPS_LOG_LVL_TRACE;
    g_ansi_color = false;

    for (i = 0u; i < HPS_LOG_MAX_MODULES; ++i) {
        g_mods[i].level = default_mod_level;
    }
    hps_log_reg_module(0u, "APP", default_mod_level);
    g_initialized = true;
}

void hps_log_set_hooks(const hps_log_hooks* hooks) {
    if (hooks) {
        g_hooks = *hooks;
    }
    else {
        hps_zero_obj(g_hooks);
    }
}

void hps_log_set_ansi_color(bool enabled) {
    g_ansi_color = enabled;
}

int hps_log_add_sink(const hps_log_sink* sink) {
    unsigned int i;
    if (!sink || !sink->write) return -1;
    log_lock(true);
    for (i = 0u; i < HPS_LOG_MAX_SINKS; ++i) {
        if (!g_sinks[i].write) {
            g_sinks[i] = *sink;
            log_lock(false);
            return (int)i;
        }
    }
    log_lock(false);
    return -1;
}

bool hps_log_remove_sink(int sink_id) {
    if (sink_id < 0 || (unsigned int)sink_id >= HPS_LOG_MAX_SINKS) return false;
    log_lock(true);
    hps_zero_obj(g_sinks[sink_id]);
    log_lock(false);
    return true;
}

bool hps_log_set_sink_level(int sink_id, unsigned char max_level) {
    if (sink_id < 0 || (unsigned int)sink_id >= HPS_LOG_MAX_SINKS) return false;
    if (!g_sinks[sink_id].write) return false;
    log_lock(true);
    g_sinks[sink_id].max_level = max_level;
    log_lock(false);
    return true;
}

void hps_log_flush_all(void) {
    unsigned int i;
    log_lock(true);
    for (i = 0u; i < HPS_LOG_MAX_SINKS; ++i) {
        if (g_sinks[i].enabled && g_sinks[i].flush) {
            g_sinks[i].flush(g_sinks[i].ctx);
        }
    }
    log_lock(false);
}

bool hps_log_reg_module(unsigned int mod_id, const char* short_name, unsigned char level) {
    size_t i;
    bool ended = false;
    if (mod_id >= HPS_LOG_MAX_MODULES) return false;
    log_lock(true);
    for (i = 0u; i < 4u; ++i) {
        if (!ended && short_name && short_name[i] != '\0') {
            g_mods[mod_id].name[i] = short_name[i];
        }
        else {
            ended = true;
            g_mods[mod_id].name[i] = ' ';
        }
    }
    g_mods[mod_id].name[4] = '\0';
    g_mods[mod_id].level = level;
    g_mods[mod_id].registered = true;
    log_lock(false);
    return true;
}

void hps_log_set_mod_level(unsigned int mod_id, unsigned char level) {
    if (mod_id >= HPS_LOG_MAX_MODULES) return;
    log_lock(true);
    g_mods[mod_id].level = level;
    log_lock(false);
}

unsigned char hps_log_get_mod_level(unsigned int mod_id) {
    if (mod_id >= HPS_LOG_MAX_MODULES) return HPS_LOG_LVL_NONE;
    return g_mods[mod_id].level;
}

void hps_log_set_global_level(unsigned char level) {
    log_lock(true);
    g_global_level = level;
    log_lock(false);
}

unsigned char hps_log_get_global_level(void) {
    return g_global_level;
}

bool hps_log_should_emit(unsigned int mod_id, unsigned char level,
    int scope_en, int file_en) {
    unsigned char mod_lvl;
    if (!g_initialized || level == HPS_LOG_LVL_NONE) return false;
    if (scope_en == 0) return false;
    if (scope_en == 2) return true;
    if (!file_en) return false;
    if (level > g_global_level) return false;
    mod_lvl = (mod_id < HPS_LOG_MAX_MODULES) ? g_mods[mod_id].level : g_default_level;
    return (bool)(level <= mod_lvl);
}

/* ============================================================================
 * Core Emission & Multi-Line Canonical Hex Dump
 * ============================================================================ */
void hps_log_vemit(unsigned char level, unsigned int mod_id,
    const char* file, const char* func, long line,
    const char* fmt, va_list args) {
    hps_cstr_field(raw, (HPS_LOG_LINE_BUF_SIZE) - 1u);
    hps_log_buf b;

    buf_init(&b, raw, sizeof(raw));
    format_prefix(&b, level, mod_id);
    if (fmt && fmt[0] != '\0') {
        buf_vfmt(&b, fmt, args);
    }
    finish_line(&b, level, file, func, line);

    log_lock(true);
    dispatch_line(level, b.data, b.len);
    log_lock(false);
}

void hps_log_emit(unsigned char level, unsigned int mod_id,
    const char* file, const char* func, long line,
    const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    hps_log_vemit(level, mod_id, file, func, line, fmt, args);
    va_end(args);
}

void hps_log_hexdump(unsigned char level, unsigned int mod_id,
    const char* file, const char* func, long line,
    const char* title, const void* data, size_t len) {
    hps_cstr_define_from_ex(static const, hex_lut, 16, "0123456789ABCDEF");
    const unsigned char* bytes = (const unsigned char*)data;
    hps_cstr_field(raw, (HPS_LOG_LINE_BUF_SIZE) - 1u);
    hps_log_buf b;
    size_t offset;

    buf_init(&b, raw, sizeof(raw));
    format_prefix(&b, level, mod_id);
    buf_puts(&b, title ? title : "HEX");
    buf_puts(&b, " (");
    buf_put_uint(&b, (unsigned long)len, 10u, false, 0, ' ', false);
    buf_puts(&b, " bytes)");
    finish_line(&b, level, file, func, line);

    log_lock(true);
    dispatch_line(level, b.data, b.len);

    if (bytes && len > 0u) {
        for (offset = 0u; offset < len; offset += 16u) {
            size_t i;
            size_t chunk = ((len - offset) < 16u) ? (len - offset) : 16u;

            buf_init(&b, raw, sizeof(raw));
            buf_puts(&b, "  ");
            buf_put_uint(&b, (unsigned long)offset, 16u, true, 4, '0', false);
            buf_puts(&b, ": ");

            for (i = 0u; i < 16u; ++i) {
                if (i < chunk) {
                    buf_putc(&b, hex_lut[(bytes[offset + i] >> 4) & 0x0Fu]);
                    buf_putc(&b, hex_lut[bytes[offset + i] & 0x0Fu]);
                    buf_putc(&b, ' ');
                }
                else {
                    buf_puts(&b, "   ");
                }
                if (i == 7u) buf_putc(&b, ' ');
            }

            buf_puts(&b, " |");
            for (i = 0u; i < chunk; ++i) {
                unsigned char c = bytes[offset + i];
                buf_putc(&b, (c >= 0x20u && c <= 0x7Eu) ? (char)c : '.');
            }
            buf_puts(&b, "|\r\n");
            dispatch_line(level, b.data, b.len);
        }
    }
    log_lock(false);
}

/* ============================================================================
 * Strict ISO C89 Currying Implementation
 * ============================================================================ */
static void hps_log_c89_emit_(const char* fmt, ...) {
    va_list args;
    if (!g_c89_ctx.active) return;
    va_start(args, fmt);
    hps_log_vemit(g_c89_ctx.level, g_c89_ctx.mod_id,
        g_c89_ctx.file, g_c89_ctx.func, g_c89_ctx.line,
        fmt, args);
    va_end(args);
}

hps_log_curried_fn hps_log_at_(unsigned char level, unsigned int mod_id,
    const char* file, const char* func, long line,
    int scope_en, int file_en) {
    g_c89_ctx.active = hps_log_should_emit(mod_id, level, scope_en, file_en);
    if (g_c89_ctx.active) {
        g_c89_ctx.level = level;
        g_c89_ctx.mod_id = mod_id;
        g_c89_ctx.file = file;
        g_c89_ctx.func = func;
        g_c89_ctx.line = line;
    }
    return hps_log_c89_emit_;
}

void hps_log_noop_(const char* fmt, ...) {
    (void)fmt;
}
