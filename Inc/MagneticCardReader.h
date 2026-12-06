#ifndef _MAGNETICCARDREADER_H_
#define _MAGNETICCARDREADER_H_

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
#include "../Inc/Keyboard.h"
#include <posapi.h>
#include "PrimitiveTypes.h"

bool magneticCardReader_isSwiped();
int magneticCardReader_open(void);
void magneticCardReader_close(void);
int magneticCardReader_read(char* outputTrack2);
int magneticCardReader_readWithoutWaitting(char* outputTrack2);
void magneticCardReader_reset();
#endif // _MAGNETICCARDREADER_H_
