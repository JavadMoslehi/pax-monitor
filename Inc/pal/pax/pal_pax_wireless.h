#ifndef _WL_H__INCLUDED
#define _WL_H__INCLUDED




int		wl_Init(const char* sSIMPIN);
int		wl_SendTransaction(Transaction* transaction, int flag_ShowTitle);
void	wl_Cleanup(void);

int wl_Connect(void);
void wl_Disconnect(void);
bool wl_Check(void);

#endif
