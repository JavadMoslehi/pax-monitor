#include "hal/card/hal_magcard_reader.h"
#include "hal/device/hal_keyboard.h"
#include "hal/device/hal_timer.h"
#include "diagnostics/debug.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/device/pal_magcard.h"



bool magnetic_card_reader_is_swiped() {
	return (pal_magcard_swiped() == 0);
}
int magnetic_card_reader_open(void) {
	pal_magcard_open();
	return 1;
}
void magnetic_card_reader_close(void) {
	pal_magcard_close();
}
int magnetic_card_reader_read(char* outputTrack2) {
	Timer timer;
	timer_start(timer_timer(&timer, 0, 15 SECONDS));
	//magneticCardReader_reset();
	while (pal_magcard_swiped() != 0) {// no swipe?
		if (keyboard_is_pressed_cancle_key()) {// if cancel is pressed just return		
			return 0;
		}
		if (timer_is_timed_out(&timer)) {// if timeout's been reached return BUGGY
			return 0;
		}
	}
	unsigned char u_ret = pal_magcard_read(0, (unsigned char*)outputTrack2, 0);
	if ((u_ret & 0x02u) == 0u) {
		LOG_WARN(LOG_MOD_CARD, "Magstripe capture failed: sdk_rc=%u", (unsigned int)u_ret);
	} else {
		LOG_DBG(LOG_MOD_CARD, "Magstripe capture complete");
	}
	return (u_ret & 0x02u);
}
int magnetic_card_reader_try_read(char* outputTrack2) {
	unsigned char u_ret;
	if (pal_magcard_swiped() != 0) {// no swipe? just return
		return 0;
	}

	

	u_ret = pal_magcard_read(0, (unsigned char *)outputTrack2, 0);
	

	magnetic_card_reader_reset();

	if ((u_ret & 0x02u) == 0u) {
		LOG_WARN(LOG_MOD_CARD, "Magstripe capture failed: sdk_rc=%u", (unsigned int)u_ret);
	} else {
		LOG_DBG(LOG_MOD_CARD, "Magstripe capture complete");
	}
	return (u_ret & 0x02u);
}
void magnetic_card_reader_reset() {
	pal_magcard_reset();
}
