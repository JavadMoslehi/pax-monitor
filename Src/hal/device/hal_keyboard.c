#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/pax/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/pax/sdk/FileManagement.h"
#include "hps/hps_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/pax/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/pax/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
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




