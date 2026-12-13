#include "app/base/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "hal/ui/hal_display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "hal/storage/hal_storage.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "app/ui/app_ui.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
#include "pal/monitor/pal_keyboard.h"




char keyboard_wait_for_pressing_key(void) {
	unsigned char pressed_key = pal_keyboard_get_key();
	if (pressed_key) {
		return pressed_key;
	} else {
		return '\0';
	}
}
char keyboard_get_key(void) {
	if (pal_keyboard_hit() == 0x00) {
		return keyboard_wait_for_pressing_key();
	}
	return '\0';
}
//int kb_CancelPressed(void) {
int keyboard_is_pressed_cancle_key(void) {
	return (keyboard_get_key() == KBD_CANCEL);
}



void keyboard_clear_buffer(void) {
	pal_keyboard_flush();
}



const char keyboard_confirm_cancel_keys[] = { KBD_ENTER, KBD_CANCEL, '\0' };

static char keyboard_wait_for_key_impl(Timer *timer, const char *keys,
                                       unsigned short poll_ms, bool input_first)
{
    for (;;) {
        char key;
        const char *accepted = keys;

        if (!input_first && timer != NULL && timer_is_timed_out(timer)) {
            return '\0';
        }
        key = (timer == NULL && poll_ms == 0u)
            ? keyboard_wait_for_pressing_key() : keyboard_get_key();

        if (key != '\0') {
            if (accepted == NULL) {
                return key;
            }
            for (; *accepted != '\0'; ++accepted) {
                if (*accepted == key) {
                    return key;
                }
            }
        }
        if (input_first && timer != NULL && timer_is_timed_out(timer)) {
            return '\0';
        }
        if (poll_ms != 0u) {
            timer_create_delay(poll_ms);
        }
    }
}

char keyboard_wait_for_key(Timer *timer, const char *keys, unsigned short poll_ms)
{
    return keyboard_wait_for_key_impl(timer, keys, poll_ms, false);
}

char keyboard_wait_for_pending_key(Timer *timer)
{
    return keyboard_wait_for_key_impl(timer, NULL, 100u, true);
}

char keyboard_get_key_with_timer(Timer *timer)
{
    timer_start(timer);
    return keyboard_wait_for_key(timer, NULL, 100u);
}

bool keyboard_get_confirm_with_timer(Timer *timer)
{
    timer_start(timer);
    return keyboard_wait_for_key(timer, keyboard_confirm_cancel_keys, 100u) == KBD_ENTER;
}

void keyboard_set_key_beep_status(unsigned char key_beep_status) {
	pal_keyboard_set_mute(key_beep_status);
}




