#include "../Inc/Debug.h"
#include <stdio.h>
#include <string.h>

#ifndef RELEASE
static char g_dbg_buf[DEBUG_MAXIMUM_LENGTH_BUFFER + 256];
#endif

void debug_log_v(bool enabled, const char* file, const char* func, long line,
                 const char* title, const char* fmt, va_list args) {
#ifndef RELEASE
	if (!enabled) {
		return;
	}

	int pos = sprintf(g_dbg_buf, "(File: %s, Function: %s(), Line: %ld)",
	                  (file && file[0]) ? file : "",
	                  (func && func[0]) ? func : "",
	                  (line > 0) ? line : 0L);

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
	(void)enabled; (void)file; (void)func; (void)line;
	(void)title; (void)fmt; (void)args;
#endif
}

void debug_log(bool enabled, const char* file, const char* func, long line,
               const char* fmt, ...) {
#ifndef RELEASE
	if (!enabled) {
		return;
	}
	va_list args;
	va_start(args, fmt);
	debug_log_v(enabled, file, func, line, NULL, fmt, args);
	va_end(args);
#else
	(void)enabled; (void)file; (void)func; (void)line; (void)fmt;
#endif
}

void debug_sendToPort(bool debugLevel, const char* thisFile, const char* thisFunction,
                      long thisLine, const char* title, const char* description, ...) {
#ifndef RELEASE
	if (!debugLevel) {
		return;
	}
	va_list args;
	va_start(args, description);
	debug_log_v(debugLevel, thisFile, thisFunction, thisLine, title, description, args);
	va_end(args);
#else
	(void)debugLevel; (void)thisFile; (void)thisFunction;
	(void)thisLine; (void)title; (void)description;
#endif
}
