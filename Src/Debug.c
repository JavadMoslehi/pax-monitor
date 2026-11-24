#include "../Inc/Debug.h"
#include <stdio.h>
#include <string.h>

#ifndef RELEASE
static char        g_dbg_buf[DEBUG_MAXIMUM_LENGTH_BUFFER + 256];
static const char* g_dbg_file = NULL;
static const char* g_dbg_func = NULL;
static long        g_dbg_line = 0;
#endif

void debug_log_v(bool enabled,
	const char* file, const char* func, long line,
	const char* title, const char* fmt, va_list args) {

#ifndef RELEASE
	int pos = 0;

	if (!enabled) { 
		return; 
	}

	pos += sprintf(g_dbg_buf + pos, "(File: %s, Function: %s(), Line: %ld)",
	               (file && file[0]) ? file : "",
	               (func && func[0]) ? func : "",
	               (line > 0) ? line : 0L);

	if (title && title[0]) {
		pos += sprintf(g_dbg_buf + pos, "%s", title);
	}
	if (fmt && fmt[0]) {
		pos += vsprintf(g_dbg_buf + pos, fmt, args);
	}

	g_dbg_buf[pos++] = '\n';
	g_dbg_buf[pos]   = '\0';
	PortSends(COM_USB, (unsigned char*)g_dbg_buf, (unsigned short)pos);
#else
	(void)enabled; (void)file; (void)func; (void)line;
	(void)title; (void)fmt; (void)args;
#endif
}

static void debug_log_emit(bool enabled, const char* fmt, ...) {
#ifndef RELEASE
	va_list args;
	if (!enabled) {
		return;
	}
	va_start(args, fmt);
	debug_log_v(enabled, g_dbg_file, g_dbg_func, g_dbg_line, NULL, fmt, args);
	va_end(args);
#else
	(void)enabled; (void)fmt;
#endif
}

debug_log_fn_t debug_log_at(const char* file, const char* func, long line) {
#ifndef RELEASE
	g_dbg_file = file;
	g_dbg_func = func;
	g_dbg_line = line;
#else
	(void)file; (void)func; (void)line;
#endif
	return debug_log_emit;
}

void debug_sendToPort(bool debugLevel, const char* thisFile, const char* thisFunction,
                      long thisLine, const char* title, const char* description, ...) {
#ifndef RELEASE
	va_list args;
	if (!debugLevel) {
		return;
	}
	va_start(args, description);
	debug_log_v(debugLevel, thisFile, thisFunction, thisLine, title, description, args);
	va_end(args);
#else
	(void)debugLevel; (void)thisFile; (void)thisFunction;
	(void)thisLine; (void)title; (void)description;
#endif
}
