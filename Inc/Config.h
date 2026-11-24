#ifndef __CONFIG_H__
#define __CONFIG_H__


#include "../Inc/Common.h"


struct POS_CONFIGURATION {
	char szPosName[30];
	int nTerminalID;
} m_PosConfiguration;

void config_LoadConfig(void);
void config_SaveConfig(void);
bool config_ConfigLoaded;
char* config_GetPosName(void);
int config_GetTerminalID(void);

#endif

