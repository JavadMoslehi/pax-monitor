#ifndef _WL_H__INCLUDED
#define _WL_H__INCLUDED

#include "app/base/primitive_types.h"




int		wl_init(const char* sSIMPIN);
void	wl_cleanup(void);

int wl_connect(void);
void wl_disconnect(void);
bool wl_check(void);
bool wl_wait_ready(void);
int wl_last_init_error(void);
void wl_start_saved(void);
bool wl_poll_saved(void);

/* Passive snapshot: no modem I/O from the display or transaction path. */
typedef struct {
    bool sim_initialized;
    int ppp_result;
    int signal_result;
    unsigned char signal_raw; /* Monitor convention: 0 strongest, 5 no bars. */
    bool signal_valid;
    bool held;
    unsigned char sample; /* Latest SDK sample, before temporary retention. */
} wl_status_t;

void wl_get_status(wl_status_t *status);

#endif
