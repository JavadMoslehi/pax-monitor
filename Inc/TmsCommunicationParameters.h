#ifndef _TMSCOMMUNICATIONPARAMETER_H
#define _TMSCOMMUNICATIONPARAMETER_H

#include <posapi.h>
#include <posapi_all.h>
#include"../Inc/DataType.h"
#include"../Inc/DateTime.h"
#include <stdio.h>
#include "../Inc/Common.h"

typedef T_INCOMMPARA TmsCommunicationParameters;

int tmsCommunicationParameters_setDefaultConfig(TmsCommunicationParameters* thisTmsCommunicationParameters, uint8_t connectionType);
void tmsCommunicationParameters_freeDefaultConfigMemory(TmsCommunicationParameters* thisTmsCommunicationParameters);
uint8_t tmsCommunicationParameters_getConnectionType();



#endif
