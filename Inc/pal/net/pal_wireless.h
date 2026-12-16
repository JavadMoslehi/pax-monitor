#ifndef _WL_H__INCLUDED
#define _WL_H__INCLUDED

#include "app/base/primitive_types.h"




int		wl_init(const char* sSIMPIN);
void	wl_cleanup(void);

int wl_connect(void);
void wl_disconnect(void);
bool wl_check(void);
int wl_last_init_error(void);
void wl_start_saved(void);
bool wl_poll_saved(void);

#endif
