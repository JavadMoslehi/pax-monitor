#ifndef HAL_DEBUG_H
#define HAL_DEBUG_H
#include "hps/base/hps_common.h"
void hal_debug_open(void);
void hal_debug_write(const char *data, size_t length);
unsigned long hal_debug_time_ms(void);
#endif
