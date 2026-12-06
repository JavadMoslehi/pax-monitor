#ifndef __PRINTER_H__
#define __PRINTER_H__

#include "hal/hal_printer.h"
#include "pal/pax/pal_pax_printer.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Physical Printer Abstraction Layer */
static inline int printer_initialize(void) { return pal_pax_printer_init(); }
static inline void printer_feed_lines(int lines) { pal_pax_printer_feed(lines); }

#ifdef __cplusplus
}
#endif

#endif /* __PRINTER_H__ */
