#ifndef _TMSCOMMUNICATIONPARAMETER_H
#define _TMSCOMMUNICATIONPARAMETER_H

#include <posapi.h>
#include <posapi_all.h>
#include "hps/string/cstr.h"
#include"../Inc/DateTime.h"
#include <stdio.h>
#include "PrimitiveTypes.h"
#include "hps/string/cstr.h"
#include "DateTime.h"
#include "Timer.h"
#include "Battery.h"
#include "RgbColor.h"
#include "merchant/business_id.h"
#include "TransactionTypes.h"
#include "MenuTypes.h"
#include "Keyboard.h"
#include "Display.h"
#include "MagneticCardReader.h"
#include "Printer.h"
#include "Smart.h"
#include "PiccReader.h"
#include "Shift.h"
#include "FileManagement.h"
#include "Bitmap.h"
#include "Menu.h"
#include "Customer.h"
#include "UI.h"
#include "Messaging.h"
#include "Transaction.h"
#include "Reciept.h"
#include "Terminal.h"
#include "hal/hal_net.h"
#include "DES.h"
#include "Iso8583Message.h"
#include "TerminalConfig.h"
#include "BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "Language.h"
#include "HardwareSpecification.h"
#include "Version.h"

typedef T_INCOMMPARA TmsCommunicationParameters;

int tmsCommunicationParameters_setDefaultConfig(TmsCommunicationParameters* thisTmsCommunicationParameters, uint8_t connectionType);
void tmsCommunicationParameters_freeDefaultConfigMemory(TmsCommunicationParameters* thisTmsCommunicationParameters);
uint8_t tmsCommunicationParameters_getConnectionType();



#endif
