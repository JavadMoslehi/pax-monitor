#include "hps/base/hps_thread_local.h"
#include "hps/string/hps_fixed_str.h"
#include "app/log/debug.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/device/pal_serial.h"
#include "pal/device/pal_timer.h"
/*
 * Debug.c -- PAX Platform Adaptation Layer (PAL) & backward-compatible facade
 *            mounted on top of the portable hps_log engine.
 *
 * Written in strict ISO C89-clean C so it compiles cleanly under -std=c89,
 * -std=c99, and -std=gnu99 alike.
 */

#ifndef RELEASE
static bool          g_pax_log_ready = false;
static unsigned int  g_compat_mask   = LOG_ACTIVE_MASK;
static unsigned char g_compat_level  = LOG_GLOBAL_LEVEL;

/* Curried context for strict ISO C89 LOG_* facade calls */
static HPS_THREAD_LOCAL unsigned char g_c89_lvl       = LOG_LVL_DBG;
static HPS_THREAD_LOCAL const char*   g_c89_file      = NULL;
static HPS_THREAD_LOCAL const char*   g_c89_func      = NULL;
static HPS_THREAD_LOCAL long          g_c89_line      = 0L;
static HPS_THREAD_LOCAL int           g_c89_scope     = 1;
static HPS_THREAD_LOCAL int           g_c89_file_en   = 1;

static const char* const g_mod_names[LOG_ID_COUNT] = {
	"APP",  /* LOG_ID_APP       */
	"NET",  /* LOG_ID_NET       */
	"GPRS", /* LOG_ID_GPRS      */
	"WIFI", /* LOG_ID_WIFI      */
	"SSL",  /* LOG_ID_SSL       */
	"ECD",  /* LOG_ID_ECD       */
	"ISO",  /* LOG_ID_ISO       */
	"TXN",  /* LOG_ID_TXN       */
	"CUST", /* LOG_ID_CUSTOMER  */
	"TERM", /* LOG_ID_TERMINAL  */
	"TCHG", /* LOG_ID_TERM_CHG  */
	"MGMT", /* LOG_ID_MGMT      */
	"CFG",  /* LOG_ID_CONFIG    */
	"EVNT", /* LOG_ID_EVENT     */
	"RCPT", /* LOG_ID_RECEIPT   */
	"DRCP", /* LOG_ID_DEMO_RCPT */
	"PRNT", /* LOG_ID_PRINTER   */
	"CARD", /* LOG_ID_CARD      */
	"TLV",  /* LOG_ID_TLV       */
	"TMS",  /* LOG_ID_TMS       */
	"FILE", /* LOG_ID_FILE      */
	"BATT", /* LOG_ID_BATTERY   */
	"UI"    /* LOG_ID_UI        */
};

/* PAX USB Sink callback */
static void pal_usb_sink_write(const char* data, size_t len, void* ctx) {
	(void)ctx;
	if (data && len > 0u) {
		pal_serial_send(pal_serial_usb_channel(), (const uint8_t *)data, (uint16_t)len);
	}
}

/* PAX monotonic millisecond clock hook */
static unsigned long pal_log_time_ms(void* ctx) {
	(void)ctx;
	return (unsigned long)pal_timer_get_count();
}

static bool log_module_is_muted(unsigned int id) {
	return (LOG_MUTED_MASK & (1u << id)) != 0u;
}

static unsigned char log_module_level(unsigned int id) {
	if (log_module_is_muted(id)) {
		return LOG_LVL_NONE;
	}
	return (g_compat_mask & (1u << id)) != 0u
		? g_compat_level
		: (unsigned char)LOG_DEFAULT_LEVEL;
}

static void apply_mask_to_hps_log(void) {
	unsigned int id;
	for (id = 0u; id < (unsigned int)LOG_ID_COUNT; ++id) {
		hps_log_set_mod_level(id, log_module_level(id));
	}
}

static void ensure_pax_log_ready(void) {
	if (g_pax_log_ready) { 
		return; 
	}
	hps_log_init((unsigned char)LOG_DEFAULT_LEVEL);
	hps_log_set_global_level(g_compat_level);
	{
		hps_log_hooks hooks;
		hps_zero_obj(hooks);
		hooks.time_ms = pal_log_time_ms;
		hps_log_set_hooks(&hooks);
	}
	{
		hps_log_sink usb_sink;
		hps_zero_obj(usb_sink);
		usb_sink.write = pal_usb_sink_write;
		usb_sink.max_level = HPS_LOG_LVL_TRACE;
		usb_sink.enabled = true;
		hps_log_add_sink(&usb_sink);
	}
	hps_log_set_ansi_color(LOG_DEBUG_ANSI_COLOR != 0);
	{
		unsigned int id;
		for (id = 0u; id < (unsigned int)LOG_ID_COUNT; ++id) {
			hps_log_reg_module(id, g_mod_names[id], log_module_level(id));
		}
	}
	g_pax_log_ready = true;
}
#endif

unsigned int log_mod_to_id(unsigned int mod_mask) {
	unsigned int id = 0u;
	if (mod_mask == 0u) {
		return (unsigned int)LOG_ID_APP;
	}
	while (((mod_mask & 1u) == 0u) && (id < (unsigned int)LOG_ID_COUNT)) {
		mod_mask >>= 1;
		id++;
	}
	return (id < (unsigned int)LOG_ID_COUNT) ? id : (unsigned int)LOG_ID_APP;
}

void log_init(void) {
#ifndef RELEASE
	pal_serial_open(pal_serial_usb_channel(), (const uint8_t *)"9600,8,n,1");
	ensure_pax_log_ready();
#endif
}

void log_set_mask(unsigned int mask) {
#ifndef RELEASE
	ensure_pax_log_ready();
	g_compat_mask = mask & ~LOG_MUTED_MASK;
	apply_mask_to_hps_log();
#else
	(void)mask;
#endif
}

unsigned int log_get_mask(void) {
#ifndef RELEASE
	return g_compat_mask;
#else
	return 0u;
#endif
}

void log_enable_mod(unsigned int mod) {
#ifndef RELEASE
	ensure_pax_log_ready();
	g_compat_mask |= mod & ~LOG_MUTED_MASK;
	apply_mask_to_hps_log();
#else
	(void)mod;
#endif
}

void log_disable_mod(unsigned int mod) {
#ifndef RELEASE
	ensure_pax_log_ready();
	g_compat_mask &= ~mod;
	apply_mask_to_hps_log();
#else
	(void)mod;
#endif
}

void log_set_level(unsigned char level) {
#ifndef RELEASE
	ensure_pax_log_ready();
	g_compat_level = level;
	hps_log_set_global_level(level);
	apply_mask_to_hps_log();
#else
	(void)level;
#endif
}

unsigned char log_get_level(void) {
#ifndef RELEASE
	return g_compat_level;
#else
	return LOG_LVL_NONE;
#endif
}

bool log_is_enabled(unsigned int mod, unsigned char level) {
#ifndef RELEASE
	const unsigned int id = log_mod_to_id(mod);
	ensure_pax_log_ready();
	return !log_module_is_muted(id) && hps_log_should_emit(id, level, 1, 1);
#else
	(void)mod; (void)level;
	return false;
#endif
}

void debug_log_v(unsigned char level, unsigned int mod_mask,
                 const char* file, const char* func, long line,
                 const char* title, const char* fmt, va_list args) {
#ifndef RELEASE
	unsigned int mod_id;
	ensure_pax_log_ready();
	mod_id = log_mod_to_id(mod_mask);
	if (log_module_is_muted(mod_id)) {
		return;
	}
	if (title && title[0] != '\0') {
		if (fmt && fmt[0] != '\0') {
			/* Emit title + formatted body in one line via local combined format */
			hps_cstr_field(merged, 127);
			size_t tlen = hps_cstr_length(title);
			size_t flen = hps_cstr_length(fmt);
			if (tlen + flen < sizeof(merged)) {
				hps_memcpy(merged, title, tlen);
				hps_memcpy(merged + tlen, fmt, flen + 1u);
				hps_log_vemit(level, mod_id, file, func, line, merged, args);
				return;
			}
		} else {
			hps_log_emit(level, mod_id, file, func, line, "%s", title);
			return;
		}
	}
	hps_log_vemit(level, mod_id, file, func, line, fmt, args);
#else
	(void)level; (void)mod_mask; (void)file; (void)func; (void)line;
	(void)title; (void)fmt; (void)args;
#endif
}

void debug_log_emit(unsigned char level, unsigned int mod_mask,
                    const char* file, const char* func, long line,
                    const char* fmt, ...) {
#ifndef RELEASE
	va_list args;
	const unsigned int id = log_mod_to_id(mod_mask);
	ensure_pax_log_ready();
	if (log_module_is_muted(id)) {
		return;
	}
	va_start(args, fmt);
	hps_log_vemit(level, id, file, func, line, fmt, args);
	va_end(args);
#else
	(void)level; (void)mod_mask; (void)file; (void)func; (void)line; (void)fmt;
#endif
}

void debug_log_hex(unsigned char level, unsigned int mod_mask,
                   const char* file, const char* func, long line,
                   const char* title, const void* data, size_t len) {
#ifndef RELEASE
	const unsigned int id = log_mod_to_id(mod_mask);
	ensure_pax_log_ready();
	if (!log_module_is_muted(id)) {
		hps_log_hexdump(level, id, file, func, line, title, data, len);
	}
#else
	(void)level; (void)mod_mask; (void)file; (void)func; (void)line;
	(void)title; (void)data; (void)len;
#endif
}

static void debug_log_emit_c89(unsigned int mod, const char* fmt, ...) {
#ifndef RELEASE
	va_list args;
	unsigned int mod_id;
	ensure_pax_log_ready();
	mod_id = log_mod_to_id(mod);
	if (log_module_is_muted(mod_id) ||
	    !hps_log_should_emit(mod_id, g_c89_lvl, g_c89_scope, g_c89_file_en)) {
		return;
	}
	va_start(args, fmt);
	hps_log_vemit(g_c89_lvl, mod_id, g_c89_file, g_c89_func, g_c89_line, fmt, args);
	va_end(args);
#else
	(void)mod; (void)fmt;
#endif
}

debug_log_fn_t debug_log_at(unsigned char level, const char* file, const char* func,
                            long line, int scope_en, int file_en) {
#ifndef RELEASE
	g_c89_lvl     = level;
	g_c89_file    = file;
	g_c89_func    = func;
	g_c89_line    = line;
	g_c89_scope   = scope_en;
	g_c89_file_en = file_en;
#else
	(void)level; (void)file; (void)func;
	(void)line; (void)scope_en; (void)file_en;
#endif
	return debug_log_emit_c89;
}

void debug_log_noop(unsigned int mod, const char* fmt, ...) {
	(void)mod; (void)fmt;
}

void debug_send_to_port(bool debug_level, const char* thisFile, const char* thisFunction,
                      long this_line, const char* title, const char* description, ...) {
#ifndef RELEASE
	va_list args;
	if (!debug_level) {
		return;
	}
	va_start(args, description);
	debug_log_v(LOG_LVL_DBG, LOG_MOD_APP, thisFile, thisFunction, this_line, title, description, args);
	va_end(args);
#else
	(void)debug_level; (void)thisFile; (void)thisFunction;
	(void)this_line; (void)title; (void)description;
#endif
}
