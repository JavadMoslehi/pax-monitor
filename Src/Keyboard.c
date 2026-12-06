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
#include "pal/pal_keyboard.h"




char keyboard_waitForPressingKey(void) {
	unsigned char pressedKey = pal_keyboard_get_key();
	if (pressedKey) {
		return pressedKey;
	} else {
		return '\0';
	}
}
char keyboard_getKey(void) {
	if (pal_keyboard_hit() == 0x00) {
		return keyboard_waitForPressingKey();
	}
	return '\0';
}
//int kb_CancelPressed(void) {
int keyboard_isPressedCancleKey(void) {
	return (keyboard_getKey() == KBD_CANCEL);
}



void keyboard_clearBuffer(void) {
	pal_keyboard_flush();
}



char keyboard_getKeyWithTimer(Timer *timer) {
	char keyPressedByUser = '\0';
	timer_start(timer);
	while (!timer_isTimedOut(timer)) {
		switch (keyPressedByUser = keyboard_getKey()) {
		case '\0':
			break;
		default:
			return keyPressedByUser;
		}
		
		timer_createDelay(100);
	}
	return keyPressedByUser;
}

bool keyboard_getConfirmWithTimer(Timer *timer) {
	timer_start(timer);
	while (!timer_isTimedOut(timer)) {
		switch (keyboard_getKey()) {
		case KEYENTER:
			return true;
		case KEYCANCEL:
			return false;
		default:
			break;
		}
		timer_createDelay(100);
	}
	return false;
}


void keyboard_setKeyBeepStatus(unsigned char keyBeepStatus) {
	pal_keyboard_set_mute(keyBeepStatus);
}




