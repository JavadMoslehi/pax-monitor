#include "../Inc/Debug.h"
#include <stdio.h>
#include <string.h>

/*
 * Debug.c — Written in strict ISO C89-clean C so it compiles cleanly under
 * -std=c89 -pedantic, -std=c99 -pedantic, and -std=gnu99 alike.
 */

#ifndef RELEASE
static char          g_dbg_buf[DEBUG_MAXIMUM_LENGTH_BUFFER + 256];
static unsigned int  g_log_mask  = LOG_ACTIVE_MASK;
static unsigned char g_log_level = LOG_GLOBAL_LEVEL;

/* Curried context used by strict C89 path (debug_log_at -> debug_log_emit_c89) */
static unsigned char g_c89_lvl     = LOG_LVL_DBG;
static const char*   g_c89_file    = NULL;
static const char*   g_c89_func    = NULL;
static long          g_c89_line    = 0L;
static int           g_c89_scope   = 1;
static int           g_c89_file_en = 1;

static const char* log_level_tag(unsigned char level) {
	switch (level) {
	case LOG_LVL_ERR:   return "E";
	case LOG_LVL_WARN:  return "W";
	case LOG_LVL_INFO:  return "I";
	case LOG_LVL_DBG:   return "D";
	case LOG_LVL_TRACE: return "T";
	default:            return "?";
	}
}
#endif

void log_init(void) {
#ifndef RELEASE
	PortOpen(COM_USB, (unsigned char*)"9600,8,n,1");
#endif
}

void log_set_mask(unsigned int mask) {
#ifndef RELEASE
	g_log_mask = mask;
#else
	(void)mask;
#endif
}

unsigned int log_get_mask(void) {
#ifndef RELEASE
	return g_log_mask;
#else
	return 0u;
#endif
}

void log_enable_mod(unsigned int mod) {
#ifndef RELEASE
	g_log_mask |= mod;
#else
	(void)mod;
#endif
}

void log_disable_mod(unsigned int mod) {
#ifndef RELEASE
	g_log_mask &= ~mod;
#else
	(void)mod;
#endif
}

void log_set_level(unsigned char level) {
#ifndef RELEASE
	g_log_level = level;
#else
	(void)level;
#endif
}

unsigned char log_get_level(void) {
#ifndef RELEASE
	return g_log_level;
#else
	return LOG_LVL_NONE;
#endif
}

bool log_is_enabled(unsigned int mod, unsigned char level) {
#ifndef RELEASE
	return (bool)((level > LOG_LVL_NONE) && (level <= g_log_level) && ((g_log_mask & mod) != 0u));
#else
	(void)mod; (void)level;
	return false;
#endif
}

void debug_log_v(unsigned char level, const char* file, const char* func, long line,
                 const char* title, const char* fmt, va_list args) {
#ifndef RELEASE
	int pos;

	pos = sprintf(g_dbg_buf, "[%s](%s:%ld %s) ",
	              log_level_tag(level),
	              (file && file[0]) ? file : "",
	              (line > 0L) ? line : 0L,
	              (func && func[0]) ? func : "");

	if (title && title[0]) {
		pos += sprintf(g_dbg_buf + pos, "%s", title);
	}
	if (fmt && fmt[0]) {
		pos += vsprintf(g_dbg_buf + pos, (char*)fmt, args);
	}

	g_dbg_buf[pos++] = '\n';
	g_dbg_buf[pos]   = '\0';
	PortSends(COM_USB, (unsigned char*)g_dbg_buf, (unsigned short)pos);
#else
	(void)level; (void)file; (void)func; (void)line;
	(void)title; (void)fmt; (void)args;
#endif
}

void debug_log_emit(unsigned char level, const char* file, const char* func, long line,
                    const char* fmt, ...) {
#ifndef RELEASE
	va_list args;
	va_start(args, fmt);
	debug_log_v(level, file, func, line, NULL, fmt, args);
	va_end(args);
#else
	(void)level; (void)file; (void)func; (void)line; (void)fmt;
#endif
}

void debug_log_hex(unsigned char level, const char* file, const char* func, long line,
                   const char* title, const void* data, size_t len) {
#ifndef RELEASE
	static const char lut[] = "0123456789ABCDEF";
	const unsigned char* bytes;
	int pos;
	size_t max_bytes;
	size_t n;
	size_t i;

	bytes = (const unsigned char*)data;
	pos = sprintf(g_dbg_buf, "[%s](%s:%ld %s) %s(%uB): ",
	              log_level_tag(level),
	              (file && file[0]) ? file : "",
	              (line > 0L) ? line : 0L,
	              (func && func[0]) ? func : "",
	              (title && title[0]) ? title : "HEX",
	              (unsigned int)len);

	if (bytes && len > 0u) {
		max_bytes = (sizeof(g_dbg_buf) - (size_t)pos - 4u) / 3u;
		n = (len < max_bytes) ? len : max_bytes;
		for (i = 0u; i < n; ++i) {
			g_dbg_buf[pos++] = lut[(bytes[i] >> 4) & 0x0Fu];
			g_dbg_buf[pos++] = lut[bytes[i] & 0x0Fu];
			g_dbg_buf[pos++] = ' ';
		}
	}

	g_dbg_buf[pos++] = '\n';
	g_dbg_buf[pos]   = '\0';
	PortSends(COM_USB, (unsigned char*)g_dbg_buf, (unsigned short)pos);
#else
	(void)level; (void)file; (void)func; (void)line;
	(void)title; (void)data; (void)len;
#endif
}

static void debug_log_emit_c89(unsigned int mod, const char* fmt, ...) {
#ifndef RELEASE
	va_list args;
	bool active;

	if (g_c89_scope == 2) {
		active = true;
	} else if (g_c89_scope == 1 && g_c89_file_en) {
		active = log_is_enabled(mod, g_c89_lvl);
	} else {
		active = false;
	}

	if (!active) {
		return;
	}
	va_start(args, fmt);
	debug_log_v(g_c89_lvl, g_c89_file, g_c89_func, g_c89_line, NULL, fmt, args);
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

void debug_sendToPort(bool debugLevel, const char* thisFile, const char* thisFunction,
                      long thisLine, const char* title, const char* description, ...) {
#ifndef RELEASE
	va_list args;
	if (!debugLevel) {
		return;
	}
	va_start(args, description);
	debug_log_v(LOG_LVL_DBG, thisFile, thisFunction, thisLine, title, description, args);
	va_end(args);
#else
	(void)debugLevel; (void)thisFile; (void)thisFunction;
	(void)thisLine; (void)title; (void)description;
#endif
}
