#ifndef _WL_H__INCLUDED
#define _WL_H__INCLUDED

#include "app/transaction_types.h"
#include "app/primitive_types.h"




int		wl_init(const char* sSIMPIN);
int		wl_send_transaction(Transaction* transaction, int flag_show_title);
void	wl_cleanup(void);

int wl_connect(void);
void wl_disconnect(void);
bool wl_check(void);

#endif
