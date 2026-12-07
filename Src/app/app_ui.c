#include "pal/sdk/UI.h"
#include "pal/pal_system.h"
#include "pal/pal_timer.h"

static char ip_get[17];
static char mask_get[17];
static char gw_get[17];
#define TRANS_AMT_TITLE "Amount (Rial): "
bool pv_get_pin_prompt(char* sz_pin, const char* szLine1, const char* szLine2, char* amt) {
	char sz_entered_pin[5] = { 0 };
	char sz_display_pin[5] = { 0 };
	char buffer[32] = { 0 };
	char buffer_amt[12] = { 0 };
	bool beep_status = -1;
	Timer timer;
	int n_pin_length;
	int i;
	char c;
	int n_l = 0;
	int f_ret = 0;

	int n_width = 0;
	int n_height = 0;

	

	timer_set_timer_number(&timer,0);
	timer_set_time_out(&timer, 25 SECONDS);
	timer_start(&timer);
	beep_status = terminal_config_get_key_beep_status();
	keyboard_set_key_beep_status(true);

	keyboard_clear_buffer();
	screen_clear();
	if (szLine1 && strcmp(szLine1, TR("لطفا رمز خودرا واردکنید", "Please Enter Pin")) == 0) {
		if (szLine2 != NULL && szLine2[0] != '\0') {
			screen_arabic_font_set_reverse_mode(1, 1);
			screen_show_string_on_center(0, TR_CP1256("خرید شارژ", "Print Balance Wage"));
			screen_arabic_font_set_reverse_mode(0, 1);
		}
		/*else
		{
		screen_arabicFont_setReverseMode(1, 1);
		displayShowText(0, 0, TR_CP1256("نامعتبر است", "Response Code Reversal Balance Is Invalid 13"));
		screen_arabicFont_setReverseMode(0, 1);
		}*/




		//if (amt) {
		//	char *p = amt;
		//	char tmp[32] = { 0 };
		//	strcpy(buffer, TRANS_AMT_TITLE);
		//	/* already CP1256 */
		//	while (*p == '0')
		//		p++;
		//	strcpy(bufferAmt, ((*p) ? p : "0"));
		//	
		//	common_ThousandsGroup(bufferAmt, tmp);
		//
		//	if ((strlen(buffer) + strlen(tmp)) < screen_getRowHeight()) {
		//		strcat(buffer, tmp);
		//	}
		//	else {
		//		memset(buffer, 0, sizeof(buffer));
		//		strcpy(buffer, tmp);
		//		strcat(buffer, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));
		//	}
		//
		//	switch (deviceModel) {
		//	case DEVICE_MODEL_D210_COLOR:
		//	case DEVICE_MODEL_S910_COLOR:
		//	case DEVICE_MODEL_S80_COLOR:
		//	case DEVICE_MODEL_S90_COLOR:
		//	case DEVICE_MODEL_S58_COLOR:
		//		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
		//
		//		screen_arabicFont_setReverseMode(1, 1);
		//		screen_showStringOnCenter(0, buffer);
		//		screen_arabicFont_setReverseMode(0, 1);
		//
		//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		//		break;
		//	case DEVICE_MODEL_S80_MONO:
		//	case DEVICE_MODEL_S90_MONO:
		//	case DEVICE_MODEL_S910_MONO:
		//	case DEVICE_MODEL_S58_MONO:
		//
		//		screen_arabicFont_setReverseMode(1, 1);
		//		screen_showStringOnCenter(0, buffer);
		//		screen_arabicFont_setReverseMode(0, 1);
		//		break;
		//	}
		//}


		if (amt) {
			char *p = amt;
			char tmp[32] = { 0 };
			strcpy(buffer, TRANS_AMT_TITLE);
			/* already CP1256 */
			while (*p == '0')
				p++;
			strcpy(buffer_amt, ((*p) ? p : "0"));

			if (strcmp(buffer_amt, "0") == 0 || (strcmp(buffer_amt, "00000000") == 0)) {
				;
			}
			else {

				common_thousands_group(buffer_amt, tmp);

				if ((int)(strlen(buffer) + strlen(tmp)) < screen_get_row_height()) {
					strcat(buffer, tmp);
				}
				else {
					memset(buffer, 0, sizeof(buffer));
					strcpy(buffer, tmp);
					strcat(buffer, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));
				}

				switch (screen_is_color()) {
				case true:

					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
					screen_arabic_font_set_reverse_mode(true, true);
					screen_show_string_on_center(0, buffer);
					screen_arabic_font_set_reverse_mode(false, true);
					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
					break;
				case false:
					screen_arabic_font_set_reverse_mode(true, true);
					screen_show_string_on_center(0, buffer);
					screen_arabic_font_set_reverse_mode(false, true);
					break;
				}
			}





		}













		display_show_text(1, 0, TR_CP1256("ورود مبلغ(ریال)", "Enter PIN"));



		screen_arabic_font_set_reverse_mode(1, 1);
		switch (screen_is_color()) {
		case true:
			screen_show_string_on_center(4, TR_CP1256("کارمزد موجودی 0441 ریال", "Enter PIN By Customer"));
			break;
		case false:
			screen_show_string_on_center(3, TR_CP1256("کارمزد موجودی 0441 ریال", "Enter PIN By Customer"));
			break;
		}
		screen_arabic_font_set_reverse_mode(0, 1);







		n_l = 2;
	}
	while (!timer_is_timed_out(&timer)) {
		memset(sz_display_pin, ' ', 5);
		if (4 == (n_pin_length = strlen(sz_entered_pin))) {
			memset(sz_display_pin, '*', 4);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= n_pin_length; i++) {
				sz_display_pin[i] = '*';
			}
		}
		sz_display_pin[4] = '\0';

		ScrClrRect(0, n_l* ((screen_get_row_height() - screen_get_row_height() / 6) / 2), 320, (n_l + 1)* ((screen_get_row_height() - screen_get_row_height() / 6) / 2));
		display_get_text_center(n_l, sz_display_pin);

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&timer)) {
				keyboard_set_key_beep_status(beep_status);
				return false;
			}
			timer_create_delay(100);
			continue;
		}
		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_pin_length < 4) {
				sz_entered_pin[n_pin_length] = c - KBD_KEY0 + '0';
				sz_entered_pin[n_pin_length + 1] = '\0';
			}
			break;
		case KBD_ENTER:
			if (n_pin_length == 4) {
				strcpy(sz_pin, sz_entered_pin);



				keyboard_set_key_beep_status(beep_status);
				return true;
			}
			break;
		case KBD_CLEAR:
			if (n_pin_length > 0) {
				sz_entered_pin[n_pin_length - 1] = '\0';
			}
			break;
		case KBD_CANCEL:
			keyboard_set_key_beep_status(beep_status);
			return false;
			// case KBD_TIMEOUT:
			//    return false;
		}
	}



	keyboard_set_key_beep_status(beep_status);
	return true;
}
bool pv_get_pin_prompt_admin(char* sz_pin, const char* szLine1, const char* szLine2, int step) {
	char sz_entered_pin[5] = { 0 };
	char sz_display_pin[5] = { 0 };
	char buffer[32] = { 0 };
	Timer tos;
	int n_pin_length;
	int i;
	char c;
	int n_l = 0;
	int f_ret = 0;
	int n_width = 0;
	int n_height = 0;


	timer_set_timer_number(&tos, 0);
	timer_set_time_out(&tos, 25 SECONDS);
	timer_start(&tos);

	screen_clear();

	screen_arabic_font_set_reverse_mode(1, 1);
	screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
	screen_arabic_font_set_reverse_mode(0, 1);

	if (step == 2) {
		szLine2 = TR("مجددا رمز جدید را وارد کنید", "Please Reenter New Pin");
	}

	screen_show_string_on_center(1, TR_CP1256(szLine1, szLine1));
	screen_show_string_on_center(2, TR_CP1256(szLine2, szLine2));

	n_l = 4;

	while (!timer_is_timed_out(&tos)) {
		memset(sz_display_pin, ' ', 5);
		if (4 == (n_pin_length = strlen(sz_entered_pin))) {
			memset(sz_display_pin, '*', 4);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= n_pin_length; i++) {
				sz_display_pin[i] = '*';
			}
		}
		sz_display_pin[4] = '\0';
		display_get_text_center(n_l, sz_display_pin);

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&tos)) {
				return false;
			}
			timer_create_delay(100);
			continue;
		}
		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_pin_length < 4) {
				sz_entered_pin[n_pin_length] = c - KBD_KEY0 + '0';
				sz_entered_pin[n_pin_length + 1] = '\0';
			}
			break;
		case KBD_ENTER:
			if (n_pin_length == 4) {
				strcpy(sz_pin, sz_entered_pin);
				return true;
			}
			break;
		case KBD_CLEAR:
			if (n_pin_length > 0) {
				sz_entered_pin[n_pin_length - 1] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		}
	}
	return true;
}
bool pv_get_pin_prompt_show_box(char* sz_pin, const char* szField, const char* szLine1, const char* szLine2) {

	char sz_entered_pin[4 + 1] = { 0 };
	char sz_display_pin[4 + 1] = { 0 };
	char sz_display[50] = { 0 };
	Timer tos;
	int n_pin_length;
	int i;
	char c = -1;
	int n_l = 0;
	int f_ret = 0;


	timer_set_timer_number(&tos,0);
	timer_set_time_out(&tos, 25 SECONDS);
	timer_start(&tos);


	screen_clear();

	switch (screen_is_color()) {
	case true:
	{
		int n_width;
		int n_height;
		ScrGetLcdSize(&n_width, &n_height);

		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256(szField, szField));
		screen_arabic_font_set_reverse_mode(0, 0);


		f_ret = bmp_draw_bg_image(n_width, 47, "pass.jpg");

		screen_show_string_on_center(3, TR_CP1256(szLine1, szLine1));

		n_l = 4;
	}
	break;
	case false:
	{
		screen_show_string_on_center(0, TR_CP1256(szField, szField));

		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(1, TR_CP1256(szLine1, szLine1));//0
		dmg_show_image(Question_Image, 0, 0, 0, 2); //0, 0, 0, 0
		screen_arabic_font_set_reverse_mode(0, 0);

		n_l = 3; //2
	}
	break;
	}


	while (!timer_is_timed_out(&tos)) {
		
		memset(sz_display_pin, ' ', sizeof(sz_display_pin) );

		if ((n_pin_length = strlen(sz_entered_pin)) == 4) {
			memset(sz_display_pin, '*', 4);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= n_pin_length; i++) {
				sz_display_pin[i] = '*';
			}
		}
		sz_display_pin[4] = '\0';

		display_get_text_center(n_l, sz_display_pin);

		//if (!(c = keyboard_getKey())) {
		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&tos)) {
				return false;
			}
			timer_create_delay(100);
			continue;
		}

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_pin_length < 4) {
				sz_entered_pin[n_pin_length] = c - KBD_KEY0 + '0';
				sz_entered_pin[n_pin_length + 1] = '\0';
			}
			break;

		case KBD_ENTER:
		{

			if (n_pin_length == 4) {

				strcpy(sz_pin, sz_entered_pin);
				return true;
			}

		}
		break;

		case KBD_CLEAR:
			if (n_pin_length > 0) {
				sz_entered_pin[n_pin_length - 1] = '\0';
			}
			break;

		case KBD_CANCEL:
		default:
			return false;
			// case KBD_TIMEOUT:
			//    return false;
		}
	}
	return false;
}
bool pv_get_dynamic_password_from_user(char* sz_pin, int n_field, int n_line1, int n_line2) {
	char sz_entered_pin[5 + 1] = { 0 };
	char sz_display_pin[5 + 1] = { 0 };
	char sz_display[50] = { 0 };
	Timer tos;
	int n_pin_length;
	int i;
	char key_pressed_by_user = -1;
	int n_l = 0;
	int f_ret = 0;


	timer_set_timer_number(&tos, 0);
	timer_set_time_out(&tos, 25 SECONDS);

	timer_start(&tos);

	screen_clear();


	switch (screen_is_color()) {
	case true:
	{
		int n_width;
		int n_height;
		ScrGetLcdSize(&n_width, &n_height);

		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256(szField, szField));
		screen_arabic_font_set_reverse_mode(0, 0);

		f_ret = bmp_draw_bg_image(n_width, 47, "pass.jpg");

		screen_show_string_on_center(3, TR_CP1256(szLine1, szLine1));
		n_l = 4;
	}
	break;
	case false:
	{
		screen_show_string_on_center(0, TR_CP1256(szField, szField));
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(1, TR_CP1256(szLine1, szLine1));//0
		dmg_show_image(Question_Image, 0, 0, 0, 2); //0, 0, 0, 0
		screen_arabic_font_set_reverse_mode(0, 0);
		n_l = 3; //2
	}
	break;
	}

	while (!timer_is_timed_out(&tos)) {
		memset(sz_display_pin, ' ', sizeof(sz_display_pin));
		if ((n_pin_length = strlen(sz_entered_pin)) == 5) {
			memset(sz_display_pin, '*', 5);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= n_pin_length; i++) {
				sz_display_pin[i] = '*';
			}
		}
		sz_display_pin[5] = '\0';
		display_get_text_center(n_l, sz_display_pin);

		//if (!(keyPressedByUser = keyboard_getKey())) {
		while (!(key_pressed_by_user = keyboard_get_key())) {
			if (timer_is_timed_out(&tos)) {
				return false;
			}
			timer_create_delay(100);
			continue;
		}

		switch (key_pressed_by_user) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_pin_length < 5) {
				sz_entered_pin[n_pin_length] = key_pressed_by_user - KBD_KEY0 + '0';
				sz_entered_pin[n_pin_length + 1] = '\0';
			}
			break;
		case KBD_ENTER:

			if (strcmp(sz_entered_pin, "0852")==0)
			{
				strcpy(sz_pin, sz_entered_pin);
				return true;
			}
			if (n_pin_length == 5) {
				strcpy(sz_pin, sz_entered_pin);
				return true;
			}
			break;
		case KBD_CLEAR:
			if (n_pin_length > 0) {
				sz_entered_pin[n_pin_length - 1] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		default:
			return false;
			// case KBD_TIMEOUT:
			//    return false;
		}
	}
	return false;
}
bool pv_get_pin_prompt_new(char* sz_pin, const char* szLine1, const char* szLine2) {
	char sz_entered_pin[5] = { 0 };
	char sz_display_pin[5] = { 0 };
	char sz_display[50] = { 0 };
	Timer tos;
	int n_pin_length;
	int i;
	char c = -1;
	int n_l = 0;
	int f_ret = 0;

	
	timer_set_timer_number(&tos, 0);
	timer_set_time_out(&tos, 25 SECONDS);
	timer_start(&tos);

	screen_clear();
	{
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256(szLine1, szLine1));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
		n_l = 2;
	}
	while (!timer_is_timed_out(&tos)) {
		memset(sz_display_pin, ' ', 5);
		if (4 == (n_pin_length = strlen(sz_entered_pin))) {
			memset(sz_display_pin, '*', 4);
		}
		else {
			//szDisplayPin[0] = '_';
			for (i = 1; i <= n_pin_length; i++) {
				sz_display_pin[i] = '*';
			}
		}
		sz_display_pin[4] = '\0';
		display_get_text_center(n_l, sz_display_pin);

		//if (!(c = keyboard_getKey())) {
		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&tos)) {
				return false;
			}
			timer_create_delay(100);
			continue;
		}

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_pin_length < 4) {
				sz_entered_pin[n_pin_length] = c - KBD_KEY0 + '0';
				sz_entered_pin[n_pin_length + 1] = '\0';
			}
			break;
		case KBD_ENTER:
			if (n_pin_length == 4) {
				strcpy(sz_pin, sz_entered_pin);
				return true;
			}
			break;
		case KBD_CLEAR:
			if (n_pin_length > 0) {
				sz_entered_pin[n_pin_length - 1] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		default:
			return false;
		}
	}
	return false;
}
bool ui_get_confirm_from_user(unsigned short time_out) {
	keyboard_clear_buffer();
	Timer timer = { 0 };
	timer_set_timer_number(&timer, 25);
	timer_set_time_out(&timer, time_out);
	for (timer_start(&timer); timer_is_timed_out(&timer) != true;) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_create_delay(100);
	}
	return false;
}

int ui_confirm_amount2(const char* amt) {
	const char *p = amt;
	char buffer[32];
	char buffer_amt[12];
	Timer ts;

	screen_clear();
	strcpy(buffer, TRANS_AMT_TITLE);
	/* already CP1256 */
	while (*p == '0') p++;
	strcpy(buffer_amt, ((*p) ? p : "0"));
	strcat(buffer, buffer_amt);
	screen_show_string_on_center(1, buffer);

	switch (screen_is_color()) {
	case true:
		break;
	case false:
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Cancle_Image, 0, 0, 0, 0); //Cancle_Image  //Question_Image
		screen_arabic_font_set_reverse_mode(0, 0);
		break;
	}
	screen_show_string_on_center(3, TR_CP1256("پروتکل راه آهن", "Confir Amount Card"));

	
	timer_set_timer_number(&ts, 3);
	timer_set_time_out(&ts, 15 SECONDS);
	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		magnetic_card_reader_reset();
		if (!magnetic_card_reader_read(customer_magnetic_card_track2))
			return false;
		else
			return 2;

		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_create_delay(100);
	}
	return false;
}
int ui_confirm_amount(const char* amt) {
	const char *p = amt;
	char buffer[32];
	char buffer_amt[12];
	Timer ts;

	screen_clear();
	strcpy(buffer, TRANS_AMT_TITLE);
	/* already CP1256 */
	while (*p == '0') {
		p++;
	}
	strcpy(buffer_amt, ((*p) ? p : "0"));
	strcat(buffer, buffer_amt);
	screen_show_string_on_center(1, buffer);


	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
		break;
	}
	screen_show_string_on_center(2, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));


	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 15 SECONDS);
	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_create_delay(100);
	}
	return false;
}

bool ui_kish_lover_second_market_do_you_want_to_use_from_your_credit(const char* amt) {
	const char* p = amt;
	char buffer[32];
	char buffer_amt[12];
	

	screen_clear();
	strcpy(buffer, /*TRANS_AMT_TITLE*/TR_CP1256("اعتبار (ریال): ", "Credit (Rial): "));
	
	/* already CP1256 */
	while (*p == '0') {
		p++;
	}
	strcpy(buffer_amt, ((*p) ? p : "0"));
	strcat(buffer, buffer_amt);
	screen_show_string_on_center(1, buffer);


	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabic_font_set_reverse_mode(true, true);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(false, false);
		break;
	}
	screen_show_string_on_center(2, TR_CP1256("مانده اعتبار", "Do You Use From Your Credit"));
	return ui_get_confirm_from_user(30 SECONDS);
}

bool ui_confirm_reseting_bakery_turning() {
	char buffer[32];
	Timer ts;

	screen_clear();
	strcpy(buffer, TR_CP1256("ریست نوبتدهی نانوایی", "Reset Bakery Queue"));
	/* already CP1256 */

	strcat(buffer, "");
	screen_show_string_on_center(1, buffer);
	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
		break;
	}
	screen_show_string_on_center(2, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));



	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 15 SECONDS);
	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_create_delay(100);
	}
	return false;
}

bool ui_confirm_reseting_turning() {
	char buffer[32];
	Timer ts;

	screen_clear();
	strcpy(buffer, TR_CP1256("ریست نوبتدهی", "Reset Queue"));
	//strcpy(buffer, fontManagement_utf8ToPaxPSRing(titleId));
	/* already CP1256 */

	strcat(buffer, "");
	screen_show_string_on_center(1, buffer);

	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
		break;
	}
	screen_show_string_on_center(2, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));



	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 15 SECONDS);
	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_create_delay(100);
	}
	return false;
}

bool ui_confirm_id(const char* txt, const char* id) {
	const char *p = id;
	char buffer[32] = { 0 };
	char buffer_amt[32] = { 0 };
	Timer ts;

	memset(buffer_amt, 0, sizeof(buffer_amt));
	memset(buffer, 0, sizeof(buffer));

	screen_clear();
	strcpy(buffer, fontManagement_utf8ToPaxPSRing(txt));

	while (*p == '0') p++;
	strcpy(buffer_amt, ((*p) ? p : "0"));
	strcat(buffer, buffer_amt);
	if (txt == TR("شناسه پرداخت:", "Customer Sale with ID") || txt == TR("یکشنبه", "Customer Payment Service")) {
		screen_show_string_on_center(0, buffer);
	}
	else {
		screen_show_string_on_center(1, buffer);
	}


	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
		break;
	}


	switch (screen_is_color()) {
	case true:
		screen_show_string_on_center(2, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));
		break;
	case false:
		screen_show_string_on_center(3, TR_CP1256("حذف خواهند شد", "Ask Confirmed"));
		break;
	}
	




	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 15 SECONDS);

	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_create_delay(100);
	}
	return false;
}
bool ui_show_swipe_magnet(void) {
	if (!net_preconnect(true)) {
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			show_message_box(TR("تغییر خودکار", "Can Not Connect"), NULL, MB_WARRNING, TOP, NULL);
			timer_start(&menuTimer);
			while (!(keyboard_get_key())) {
				if (timer_is_timed_out(&menuTimer)) {
					net_post_disconnect();
					return false;
				}
				timer_create_delay(100);
				continue;
			}
			net_post_disconnect();
			return false;
		}
		else if (terminal_config_get_connection_type() != CONNECTION_TYPE_WIFI)
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
		net_post_disconnect();
		return false;
	}
	screen_clear();
	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "swipe_card.bmp");
		break;
	case false:
		screen_show_string_on_center(1, TR_CP1256("تلاش مجدد", "Swipe Your Card"));
		screen_show_string_on_center(2, TR_CP1256("لطفا کارت خود", "Swipe Your Card"));
		screen_show_string_on_center(3, TR_CP1256("استعلام ایساکو", "Contactless Or Mobile"));
		screen_show_string_on_center(4, TR_CP1256("کارت  غیر تماسی یا موبایل", "Approximate"));
		break;
	}
	return true;
}
void ui_show_pick_your_receipt_up(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("دستگاه", "Take Your Receipt Up"));
	screen_show_string_on_center(2, TR_CP1256("لطفا رسید خود", "Take Your Receipt Up"));
}
bool ui_show_out_of_paper_retry(void) {
	screen_clear();
	screen_show_string_on_center(0, TR_CP1256("کارمزد: 0441 ریال", "Out of Paper"));
	screen_show_string_on_center(2, TR_CP1256("کاغذ تمام شد", "Try Again"));
	do {
		switch (keyboard_wait_for_pressing_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
	} while (1);
}








menu_result_t ui_show_menu(menu_t *menu) {
	timer_start(&menuTimer);
	//=============================================================================================================================
	screen_clear();
	display_show_menu(menu);
	//=============================================================================================================================
	while (!timer_is_timed_out(&menuTimer)) {
		//--------------------------------------------------------------------
		char key_pressed_by_user;
		if (!(key_pressed_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		//--------------------------------------------------------------------
		switch (key_pressed_by_user) {

		case KBD_DOWN:menu_traverse_down(menu);break;

		case KBD_UP:menu_traverse_up(menu);break;

		case KBD_MENU:menu_next_group(menu);break;

		case KBD_KEY1:case KBD_KEY2:case KBD_KEY3:
		case KBD_KEY4:case KBD_KEY5:case KBD_KEY6:
		case KBD_KEY7:case KBD_KEY8:case KBD_KEY9:
			menu_go_to_index(menu, key_pressed_by_user);break;

		case KBD_ENTER: {
			//menu_result_t mnu_rsult = MENU_STAY;
			menu_t* sub_menu = menu_get_submenu(menu);
			if (menu_validate_gaurd(sub_menu)) {
				if (sub_menu->submenu.length) {
					menu_result_t mnu_rsult = ui_show_menu(sub_menu);
					if (mnu_rsult == MENU_EXIT_ALL) {
						return MENU_EXIT_ALL;
					}
				}
				else if (sub_menu->action) {
					//screen_clear();
					//mnu_rsult = (*sub_menu->action)();
					menu_result_t mnu_rsult = menu_action(sub_menu);
					if (mnu_rsult == MENU_EXIT_ALL) {
						return MENU_EXIT_ALL;
					}
				}
				else {//Added by Moslehi
					screen_clear();
					return MENU_EXIT_ALL;
				}//Added by Moslehi
			}
		} break;

		case KBD_CANCEL: {
			return MENU_STAY;
		} break;
		}


		timer_start(&menuTimer);
		screen_color_clear_line(0, 23);
		display_show_menu(menu);
	}
	return MENU_EXIT_ALL;
}
bool ui_get_amount_bonus(char* pAmount) {
	char sz_amount[13] = { 0 };
	int nl = 0;

	keyboard_clear_buffer();
	screen_clear();
	switch (screen_is_color()) {
	case true:
		display_show_text_center_new(3, TR_CP1256("شماره ترمینال ناشناخته", "Enter Bonus Number"));
		bmp_draw_icon_image("money.jpg", 0);
		nl = 4;
		break;
	case false:
		show_message_box(TR("ورود رمز:", "Notice"), TR("شارژ", "Enter Amount Rial"), NULL, UNKHOWN, NULL);
		nl = 2;
		break;
	}
	//displayShowText(1, 0, TR_CP1256("شماره ترمینال ناشناخته", "Enter Bonus Number"));
	while (true) {
		if (ui_get_number(sz_amount, 9, nl, false, true, false, 0)) {
			int len = strlen(sz_amount);
			strcpy(pAmount, "000000000000");
			if (len > 0)
				memcpy(pAmount + (12 - len), sz_amount, len);
			return true;
		}
		else {
			break;
		}
	}
	return false;
}
bool ui_get_volum(char* pVolum, int in_type) {
	char sz_volum[13] = { 0 };
	int n_l = 0;
	int n_title = 0;

	keyboard_clear_buffer();
	screen_clear();
	{
		szTitle = TR("مقدار را وارد کنید", "Enter Volume");
	}
	switch (screen_is_color()) {
	case true:
		display_show_text_center_new(0, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
		display_show_text_center_new(2, TR_CP1256(szTitle, szTitle));
		n_l = 3;
		break;
	case false:
		show_message_box(TR("توجه", "Notice"), szTitle, NULL, UNKHOWN, NULL);
		n_l = 2;
		break;
	}


	switch (screen_is_color()) {
	case true:
		
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD));
		break;
	case false:
		break;
	}
	while (true) {
		if (ui_get_number_new(sz_volum, 12, n_l, false, false, true, true)) {
			int len = strlen(sz_volum);
			//strcpy(pVolum, "000000000000");
			if (len > 0)
				//memcpy(pVolum + (12 - len), szVolum, len);
				memcpy(pVolum, sz_volum, len);
			

			switch (screen_is_color()) {
			case true:
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
				break;
			case false:
				break;
			}
			return true;
		}
		else {
			break;
		}
	}
	switch (screen_is_color()) {
	case true:
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		break;
	case false:
		break;
	}
	return false;
}
bool ui_get_amount(char* pAmount, bool is_market) {
	char sz_amount[12 + 1] = { 0 };
	int n_l = 0;
	if (0) {}
	else {

	getAmount:
		
		keyboard_clear_buffer();

		screen_clear();

		switch (screen_is_color()) {
		case true:
			display_show_text_center_new(2, TR_CP1256("شارژ", "Enter Amount Rial"));
			bmp_draw_icon_image("money.jpg", 0);
			n_l = 3;
			break;
		case false:
			show_message_box(TR("ورود رمز:", "Notice"), TR("شارژ", "Enter Amount Rial"), NULL, UNKHOWN, NULL);
			n_l = 2;
			break;
		}
		switch (screen_is_color()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD));
			break;
		case false:
			break;
		}

		while (true) {
			//if (ui_GetNumber(szAmount, terminalConfig.reserved[10] ? 11 : 9, nL, false, true, true, true)) {
			if (ui_get_number_new(sz_amount, terminalConfig.reserved[10] ? 11 : 12, n_l, false, true, true, true)) {
				int len = strlen(sz_amount);
				strcpy(pAmount, "000000000000");
				if (len > 0) {
					memcpy(pAmount + (12 - len), sz_amount, len);
				}
				switch (screen_is_color()) {
				case true:
					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
					break;
				case false:
					break;
				}
				return true;
			}
			else {
				break;
			}
		}

		switch (screen_is_color()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			break;
		case false:
			break;
		}
		return false;
	}
}
bool ui_get_merchant_host_ip(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, terminalConfig.netSetting.gprs.host_ip);
	screen_clear();
	show_message_box(TR("شماره تلفن مرکز:", "Host Ip"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.gprs.host_ip, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_get_merchant_host_port(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	sprintf(sz_data, "%d", terminalConfig.netSetting.gprs.host_port);
	screen_clear();
	show_message_box(TR("آدرس آی پی سرور", "Host Port"), NULL, NULL, UNKHOWN, NULL);
	// displayShowText(1, 0, TR_CP1256("آدرس آی پی سرور", "Host Port"));
	if (ui_get_number(sz_data, 16, ln, false, false, true, true)) {
		terminalConfig.netSetting.gprs.host_port = (short)atoi(sz_data);
		return true;
	}
	else {
		return false;
	}
}

bool ui_support_get_test_ip(char *ip_buf, size_t ip_cap) {
	char sz_data[17];
	int ln = (screen_is_color() == true) ? 3 : 2;
	uint8_t octets[4];

	if (!ip_buf || ip_cap < 16u) {
		return false;
	}
	memset(sz_data, 0, sizeof(sz_data));
	strncpy(sz_data, ip_buf, sizeof(sz_data) - 1u);

	screen_clear();
	show_message_box(TR("شماره تلفن مرکز:", "Host Ip"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 15, ln, 0x01, false, false, true)) {
		if (hps_net_ipv4_parse(sz_data, octets) == HPS_NET_OK) {
			strncpy(ip_buf, sz_data, ip_cap - 1u);
			ip_buf[ip_cap - 1u] = '\0';
			LOG_INFO(LOG_MOD_NET, "Support test IP set: %s", ip_buf);
			return true;
		}
		screen_clear();
		display_show_text(1, 0, "Invalid IPv4!");
		display_show_text(2, 0, sz_data);
		keyboard_wait_for_pressing_key();
	}
	return false;
}

bool ui_support_get_test_port(unsigned short *out_port) {
	char sz_data[8];
	int ln = (screen_is_color() == true) ? 3 : 2;
	unsigned long val;

	if (!out_port) {
		return false;
	}
	memset(sz_data, 0, sizeof(sz_data));
	sprintf(sz_data, "%u", (unsigned int)(*out_port));

	screen_clear();
	show_message_box(TR("آدرس آی پی سرور", "Host Port"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 5, ln, false, false, true, true)) {
		val = (unsigned long)atol(sz_data);
		if (val >= 1ul && val <= 65535ul) {
			*out_port = (unsigned short)val;
			LOG_INFO(LOG_MOD_NET, "Support test Port set: %u", (unsigned int)(*out_port));
			return true;
		}
		screen_clear();
		display_show_text(1, 0, "Invalid Port!");
		display_show_text(2, 0, "Range: 1..65535");
		keyboard_wait_for_pressing_key();
	}
	return false;
}

void ui_support_run_ping_test(const char *ip) {
	char lineBuf[64];
	char w_ip[20] = { 0 }, wMask[20] = { 0 }, wGw[20] = { 0 }, wDns[20] = { 0 };
	unsigned char connType = terminal_config_get_connection_type();
	int r_ping = -1;
	int r_gw = -99;
	int ok_count = 0;
	int i;

	if (!ip || ip[0] == '\0') {
		return;
	}

	screen_clear();
	display_show_text(0, 0, "Ping Test...");
	sprintf(lineBuf, "Dst: %s", ip);
	display_show_text(1, 0, lineBuf);

	if (connType == CONNECTION_TYPE_WIFI) {
		RouteSetDefault(WIFI_ROUTE_NUM);
		NetDevGet(WIFI_ROUTE_NUM, w_ip, wMask, wGw, wDns);
		if (wGw[0] != '\0') {
			r_gw = NetPing(wGw, 1500, 32);
		}
	} else if (connType == CONNECTION_TYPE_LAN) {
		RouteSetDefault(0);
	} else if (connType == CONNECTION_TYPE_GPRS) {
		RouteSetDefault(GPRS_ROUTE_NUM);
	}

	for (i = 0; i < 3; ++i) {
		r_ping = NetPing((char *)ip, 2000, 32);
		if (r_ping >= 0) {
			++ok_count;
		}
		LOG_INFO(LOG_MOD_NET, "Support Ping[%d/3] dst=%s ret=%d (conn=%d gw=%s rGw=%d)",
		         i + 1, ip, r_ping, (int)connType, wGw, r_gw);
	}

	screen_clear();
	sprintf(lineBuf, "Ping: %s", ip);
	display_show_text(0, 0, lineBuf);
	if (ok_count > 0) {
		sprintf(lineBuf, "OK %d/3 (RTT=%dms)", ok_count, r_ping);
	} else {
		sprintf(lineBuf, "FAIL 0/3 (err=%d)", r_ping);
	}
	display_show_text(1, 0, lineBuf);
	if (connType == CONNECTION_TYPE_WIFI) {
		sprintf(lineBuf, "IP:%s", w_ip[0] ? w_ip : "-");
		display_show_text(2, 0, lineBuf);
		sprintf(lineBuf, "GW:%s (%d)", wGw[0] ? wGw : "-", r_gw);
		display_show_text(3, 0, lineBuf);
	}
	display_show_text(5, 0, "Press any key...");
	keyboard_wait_for_pressing_key();
}

void ui_support_run_tcp_test(const char *ip, unsigned short port) {
	char lineBuf[64];
	unsigned char connType = terminal_config_get_connection_type();
	int ret;

	if (!ip || ip[0] == '\0' || port == 0u) {
		return;
	}

	screen_clear();
	display_show_text(0, 0, "TCP Connect Test...");
	sprintf(lineBuf, "%s:%u", ip, (unsigned int)port);
	display_show_text(1, 0, lineBuf);

	ret = net_connect_tcp(ip, port, (connType == CONNECTION_TYPE_LAN));
	if (ret == 0 && _netSock >= 0) {
		NetCloseSocket(_netSock);
		_netSock = -1;
	}

	LOG_INFO(LOG_MOD_NET, "Support TCP test dst=%s:%u conn=%d ret=%d",
	         ip, (unsigned int)port, (int)connType, ret);

	screen_clear();
	sprintf(lineBuf, "%s:%u", ip, (unsigned int)port);
	display_show_text(0, 0, lineBuf);
	if (ret == 0) {
		display_show_text(1, 0, "TCP: CONNECTED OK");
	} else {
		sprintf(lineBuf, "TCP: FAIL (ret=%d)", ret);
		display_show_text(1, 0, lineBuf);
	}
	display_show_text(3, 0, "Press any key...");
	keyboard_wait_for_pressing_key();
}

char ui_show_not_implemented(void) {
	//	char buff1[32], buff2[32];
	screen_clear();

	screen_show_string_on_center(1, TR_CP1256("سریال", "Setting Not Imaplemented"));
	screen_show_string_on_center(2, TR_CP1256("این امکان", "Setting Not Imaplemented"));

	return keyboard_wait_for_pressing_key();
}

/* ==========================================================================
 * PAX Prolin Adapter for Brand-Agnostic `hps_ui_ops_t` (Thread-Safe)
 * ========================================================================== */
#include "hps/ui/hps_menu.h"

static void pal_ui_clear_screen(void *ctx) {
	(void)ctx;
	screen_clear();
}
static void pal_ui_clear_line(int32_t line, void *ctx) {
	(void)ctx;
	screen_clear_line((int)line);
}
static void pal_ui_draw_title(const char *title, void *ctx) {
	(void)ctx;
	display_show_menu_title(title);
}
static void pal_ui_draw_line(int32_t line, const char *text, bool highlight, bool rtl, void *ctx) {
	(void)ctx;
	(void)rtl;
	if (highlight) {
		display_show_text_hightlight((int)line, 0, text);
	} else {
		display_show_text((int)line, 0, text);
	}
}
static void pal_ui_draw_center(int32_t line, const char *text, void *ctx) {
	int style = ctx ? *(const int *)ctx : 0;
	if (style == 1) {
		display_get_text_center_new((int)line, text);
	} else {
		display_get_text_center((int)line, text);
	}
}
static int32_t pal_ui_max_visible(void *ctx) {
	(void)ctx;
	return (int32_t)screen_get_maximum_menu_items_which_can_be_showed();
}
static bool pal_ui_is_rtl(void *ctx) {
	(void)ctx;
	return lang_is_rtl(lang_get());
}
static void pal_ui_clear_keys(void *ctx) {
	(void)ctx;
	keyboard_clear_buffer();
}
static int32_t pal_ui_poll_key(void *ctx) {
	char k = keyboard_get_key();
	(void)ctx;
	if (!k) return HPS_KEY_NONE;
	if (k >= KBD_KEY0 && k <= KBD_KEY9) {
		return HPS_KEY_0 + (k - KBD_KEY0);
	}
	switch (k) {
	case KBD_KEY00:  return HPS_KEY_00;
	case KBD_ENTER:  return HPS_KEY_ENTER;
	case KBD_CANCEL: return HPS_KEY_CANCEL;
	case KBD_CLEAR:  return HPS_KEY_CLEAR;
	case KBD_UP:     return HPS_KEY_UP;
	case KBD_DOWN:   return HPS_KEY_DOWN;
	case KBD_MENU:   return HPS_KEY_MENU;
	case KEYALPHA:   return HPS_KEY_ALPHA;
	default:         return HPS_KEY_NONE;
	}
}
static void pal_ui_delay_ms(uint32_t ms, void *ctx) {
	(void)ctx;
	timer_create_delay((unsigned short)ms);
}
static uint32_t pal_ui_now_ms(void *ctx) {
	(void)ctx;
	return pal_timer_get_count();
}

static const hps_ui_ops_t s_pal_ui_ops = {
	pal_ui_clear_screen,
	pal_ui_clear_line,
	pal_ui_draw_title,
	pal_ui_draw_line,
	pal_ui_draw_center,
	pal_ui_max_visible,
	pal_ui_is_rtl,
	pal_ui_clear_keys,
	pal_ui_poll_key,
	pal_ui_delay_ms,
	pal_ui_now_ms
};

const hps_ui_ops_t *pal_ui_ops_get(void) {
	return &s_pal_ui_ops;
}

static bool ui_get_number_core(char *buffer,
                               int n_max_length,
                               int n_line,
                               int b_get_dot,
                               bool b_group_number,
                               bool b_no_first_zero,
                               bool b_not_empty,
                               int center_style) {
	hps_input_spec_t spec;
	if (!buffer || n_max_length <= 0) return false;
	if (strcmp(buffer, "_") == 0) {
		buffer[0] = '\0';
	}
	memset(&spec, 0, sizeof(spec));
	spec.mode = (b_get_dot != 0) ? HPS_INPUT_DECIMAL : (b_group_number ? HPS_INPUT_AMOUNT : HPS_INPUT_DIGITS);
	spec.min_len            = b_not_empty ? 1u : 0u;
	spec.max_len            = (size_t)n_max_length;
	spec.line               = (int32_t)n_line;
	spec.timeout_ms			= UINT32_C(2000);
	spec.allow_leading_zero = !b_no_first_zero;
	spec.group_thousands    = b_group_number;
	spec.auto_dot_3         = (b_get_dot == 0x01);
	return (hps_ui_read_input(&s_pal_ui_ops, &center_style, &spec, buffer, (size_t)n_max_length + 1u, (size_t *)0) == HPS_OK);
}

bool ui_get_number_range(char *buffer, size_t minLen, size_t maxLen, int n_line,
                        bool b_get_dot, bool b_group_number, bool b_no_first_zero) {
	hps_input_spec_t spec;
	int center_style = 1;
	if (!buffer || minLen > maxLen || maxLen == 0u) return false;
	memset(&spec, 0, sizeof(spec));
	spec.mode               = b_get_dot ? HPS_INPUT_DECIMAL
	                        : (b_group_number ? HPS_INPUT_AMOUNT : HPS_INPUT_DIGITS);
	spec.min_len            = minLen;
	spec.max_len            = maxLen;
	spec.line               = (int32_t)n_line;
	spec.timeout_ms         = 20000u;
	spec.allow_leading_zero = !b_no_first_zero;
	spec.group_thousands    = b_group_number;
	return (hps_ui_read_input(&s_pal_ui_ops, &center_style, &spec, buffer, maxLen + 1u, (size_t *)0) == HPS_OK);
}

bool ui_get_alpha_range(char *buffer, size_t minLen, size_t maxLen, int n_line,
                       bool alnum, bool uppercase) {
	int center_style = 1;
	if (!buffer || minLen > maxLen || maxLen == 0u) return false;
	return (hps_ui_read_alpha_range(&s_pal_ui_ops, &center_style, (int32_t)n_line,
	                                minLen, maxLen, alnum, uppercase, 20000u,
	                                buffer, maxLen + 1u) == HPS_OK);
}

bool ui_get_number(char* buffer, int n_max_length, int n_line, int b_get_dot, bool b_group_number, bool b_no_first_zero, bool b_not_empty) {
	return ui_get_number_core(buffer, n_max_length, n_line, b_get_dot, b_group_number, b_no_first_zero, b_not_empty, 0);
}
static bool ui_get_number_legacy_unused(char* buffer, int n_max_length, int n_line, int b_get_dot, bool b_group_number, bool b_no_first_zero, bool b_not_empty) {
	int n_length;
	char key_pressed_by_user;
	char sz_display_number[20] = { 0 };
	char sz_display_number2[20] = { 0 };
	char sz_space[20];
	int n_last_display_length = 0;
	int n_last_display_length2 = 0;
	int n_display_length;
	int n_display_length2;

	char buffer2[50] = { 0 };

	Timer timer;

	timer_set_timer_number(&timer, 0);
	timer_set_time_out(&timer, 20 SECONDS);
	timer_start(&timer);


	memset(sz_space, ' ', sizeof(sz_space));

	screen_clear_line(n_line);
	while (!timer_is_timed_out(&timer)) {
		n_length = strlen(buffer);
		if (b_group_number) {
			if (n_length > 18)
				common_thousands_group(buffer2, sz_display_number2);
			else
				common_thousands_group(buffer, sz_display_number);
		}
		else {
			if (n_length > 18)
				strcpy(sz_display_number2, buffer2);
			else
				strcpy(sz_display_number, buffer);
		}

		n_display_length = strlen(sz_display_number);
		n_display_length2 = strlen(sz_display_number2);

		if (n_last_display_length > n_display_length) {
			strncat(sz_display_number, sz_space, n_last_display_length - n_display_length);
		}
		if (n_last_display_length2 > n_display_length2) {
			strncat(sz_display_number2, sz_space, n_last_display_length2 - n_display_length2);
		}

		if (n_length > 18) {
			display_get_text_center(n_line + 0, sz_display_number);
			display_get_text_center(n_line + 1, sz_display_number2);
		}
		else {
			display_get_text_center(n_line + 0, sz_display_number);
			display_get_text_center(n_line + 1, "");
		}

		n_last_display_length = n_display_length;
		n_last_display_length2 = n_display_length2;

		while (!(key_pressed_by_user = keyboard_get_key())) {
			if (timer_is_timed_out(&timer)) {
				return false;
			}
			timer_create_delay(100);
			continue;
		}

		timer_start(&timer);

		if (strcmp(buffer, "_") == 0)
			buffer[0] = ' ';

		switch (key_pressed_by_user) {
		case KBD_KEY0:
			if (b_no_first_zero && (n_length == 0)) {
				break;
			}
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_length < n_max_length) {
				if (b_get_dot == 0x01) {
					int len = strlen(buffer);
					char* p = strrchr(buffer, '.');
					if (!p) {
						if (len >= 3) {
							buffer[len + 0] = '.';
							buffer[len + 1] = '\0';
							n_length++;
						}
					}
					else if (len - (p + 1 - buffer) >= 3) {
						buffer[len + 0] = '.';
						buffer[len + 1] = '\0';
						n_length++;
					}
				}
				buffer[n_length] = key_pressed_by_user - KBD_KEY0 + '0';
				buffer[n_length + 1] = '\0';

				if (n_length >= 18) {
					buffer2[n_length - 18] = key_pressed_by_user - KBD_KEY0 + '0';
					buffer2[n_length - 17] = '\0';
				}
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			if (b_get_dot) {
				if (n_length < n_max_length) {
					buffer[n_length] = ((b_get_dot == 0x01) ? '.' : ',');
					buffer[n_length + 1] = '\0';
				}
			}
			break;
		case KBD_KEY00:
			if (n_length < n_max_length - 1) {
				buffer[n_length] = '0';
				buffer[n_length + 1] = '0';
				buffer[n_length + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (n_length > 0) {
				buffer[n_length - 1] = '\0';

				if (n_length > 18) {
					buffer2[n_length - 19] = '\0';
				}
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (n_length > 0 || b_not_empty == false) {
				return true;
			}
			break;
		}
	}
	return false;
}

bool ui_display_number_without_editable(char* buffer, int n_max_length, int n_line, bool b_get_dot, bool b_group_number, bool b_no_first_zero, bool b_not_empty) {
	int n_length;
	char key_pressed_by_user;
	char sz_display_number[20] = { 0 };
	char sz_display_number2[20] = { 0 };
	char sz_space[20];
	int n_last_display_length = 0, n_last_display_length2 = 0, n_display_length, n_display_length2;
	Timer ts;
	char buffer2[50] = { 0 };


	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts,20 SECONDS);
	timer_start(&ts);


	memset(sz_space, ' ', sizeof(sz_space));

	screen_clear_line(n_line);
	while (!timer_is_timed_out(&ts)) {
		n_length = strlen(buffer);
		if (b_group_number) {
			if (n_length > 18)
				common_thousands_group(buffer2, sz_display_number2);
			else
				common_thousands_group(buffer, sz_display_number);
		}
		else {
			if (n_length > 18)
				strcpy(sz_display_number2, buffer2);
			else
				strcpy(sz_display_number, buffer);
		}

		n_display_length = strlen(sz_display_number);
		n_display_length2 = strlen(sz_display_number2);

		if (n_last_display_length > n_display_length) {
			strncat(sz_display_number, sz_space, n_last_display_length - n_display_length);
		}
		if (n_last_display_length2 > n_display_length2) {
			strncat(sz_display_number2, sz_space, n_last_display_length2 - n_display_length2);
		}

		if (n_length > 18) {
			display_get_text_center(n_line, sz_display_number);
			display_get_text_center(n_line + 1, sz_display_number2);
		}
		else {
			display_get_text_center(n_line, sz_display_number);
			display_get_text_center(n_line + 1, "");
		}

		n_last_display_length = n_display_length;
		n_last_display_length2 = n_display_length2;

		while (!(key_pressed_by_user = keyboard_get_key())) {
			if (timer_is_timed_out(&ts)) {
				return false;
			}
			timer_create_delay(100);
			continue;
		}

		timer_start(&ts);

		if (strcmp(buffer, "_") == 0)
			buffer[0] = ' ';

		switch (key_pressed_by_user) {
			/*
		case KBD_KEY0:
			if (bNoFirstZero && (nLength == 0)) {
				break;
			}
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (nLength < nMaxLength) {
				if (bGetDot == 0x01) {
					int len = strlen(buffer);
					char* p = strrchr(buffer, '.');
					if (!p) {
						if (len >= 3) {
							buffer[len] = '.';
							buffer[len + 1] = '\0';
							nLength++;
						}
					}
					else if (len - (p + 1 - buffer) >= 3) {
						buffer[len] = '.';
						buffer[len + 1] = '\0';
						nLength++;
					}
				}
				buffer[nLength] = keyPressedByUser - KBD_KEY0 + '0';
				buffer[nLength + 1] = '\0';

				if (nLength >= 18) {
					buffer2[nLength - 18] = keyPressedByUser - KBD_KEY0 + '0';
					buffer2[nLength - 17] = '\0';
				}
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			if (bGetDot) {
				if (nLength < nMaxLength) {
					buffer[nLength] = ((bGetDot == 0x01) ? '.' : ',');
					buffer[nLength + 1] = '\0';
				}
			}
			break;
		case KBD_KEY00:
			if (nLength < nMaxLength - 1) {
				buffer[nLength] = '0';
				buffer[nLength + 1] = '0';
				buffer[nLength + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (nLength > 0) {
				buffer[nLength - 1] = '\0';

				if (nLength > 18) {
					buffer2[nLength - 19] = '\0';
				}
			}
			break;
			*/
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (n_length > 0 || b_not_empty == false) {
				return true;
			}
			break;
		}
	}
	return false;
}
bool ui_get_number_new(char* buffer, int n_max_length, int n_line, bool b_get_dot, bool b_group_number, bool b_no_first_zero, bool b_not_empty) {
	(void)ui_get_number_legacy_unused;
	return ui_get_number_core(buffer, n_max_length, n_line, b_get_dot ? 1 : 0, b_group_number, b_no_first_zero, b_not_empty, 1);
}
static bool ui_get_number_new_legacy_unused(char* buffer, int n_max_length, int n_line, bool b_get_dot, bool b_group_number, bool b_no_first_zero, bool b_not_empty) {

	int n_length;
	char c;
	char sz_display_number[20] = { 0 };
	char sz_space[20];
	int n_display_length, n_last_display_length = 0;
	Timer ts;


	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 20 SECONDS);
	timer_start(&ts);


	memset(sz_space, ' ', sizeof(sz_space));

	screen_clear_line(n_line);
	while (!timer_is_timed_out(&ts)) {
		if (b_group_number) {
			common_thousands_group(buffer, sz_display_number);
		}
		else {
			strcpy(sz_display_number, buffer);
		}

		n_length = strlen(buffer);
		n_display_length = strlen(sz_display_number);

		if (n_last_display_length > n_display_length) {
			strncat(sz_display_number, sz_space, n_last_display_length - n_display_length);
		}

		display_get_text_center_new(n_line, sz_display_number);
		n_last_display_length = n_display_length;

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&ts)) {
				return false;
			}
			timer_create_delay(100);
			continue;
		}

		timer_start(&ts);

		if (strcmp(buffer, "_") == 0)
			buffer[0] = ' ';

		switch (c) {
		case KBD_KEY0:
			if (b_no_first_zero && (n_length == 0))
				break;
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_length < n_max_length) {
				if (b_get_dot == 0x01) {
					int len = strlen(buffer);
					char* p = strrchr(buffer, '.');
					if (!p) {
						if (len >= 3) {
							buffer[len] = '.';
							buffer[len + 1] = '\0';
							n_length++;
						}
					}
					else if (len - (p + 1 - buffer) >= 3) {
						buffer[len] = '.';
						buffer[len + 1] = '\0';
						n_length++;
					}
				}
				buffer[n_length] = c - KBD_KEY0 + '0';
				buffer[n_length + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			if (b_get_dot) {
				if (n_length < n_max_length) {
					buffer[n_length] = ((b_get_dot == 0x01) ? '.' : ',');
					buffer[n_length + 1] = '\0';
				}
			}
			break;
		case KBD_KEY00:
			if (n_length < n_max_length - 1) {
				buffer[n_length] = '0';
				buffer[n_length + 1] = '0';
				buffer[n_length + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (n_length > 0) {
				buffer[n_length - 1] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (n_length > 0 || b_not_empty == false)
			{
				return true;
			}
			break;
		}
	}
	return false;
}
void ui_show_doing_transaction(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("چاپ شود", "Processing Transaction"));
	screen_show_string_on_center(2, TR_CP1256("در حال انجام", "Processing Transaction"));
}
//main function
bool ui_show_transaction_error2(Transaction* trans, int b_print) {
	int n_error = trans->actionCode;
	int n_message;
	switch (trans->c_iso_msg_type)	{
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
		szMessage = msg_get_error_message2(n_error);
		if (n_message == TR("تراکنش اصلاحیه", "Tran Error Unknown Error")) {
			szMessage = msg_get_error_message2(n_error);
		}
		break;
	default:
		szMessage = msg_get_error_message2(n_error);
		break;
	}
	//=============================================================================================================================
	screen_clear();
	if (szMessage != NULL) {
		char buffer[64];
		screen_show_string_on_center(0, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		screen_show_string_on_center(1, TR_CP1256(szMessage, szMessage));
		sprintf(buffer, "%s: %02d", TR_CP1256("تراکنش انجام نگردید", "Error Number"), n_error);
		screen_show_string_on_center(3, buffer);
		//if (bPrint) {
		//	screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
		//}
	}
	//=============================================================================================================================
	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		case '\0':
			break;
		default:
			if (0 == b_print) {
				return false;
			}
			break;
		}
		timer_create_delay(100);
	}
	return false;
}

bool ui_show_transaction_error_with_timeout(Transaction* thisTransaction, bool print_status, uint16_t timeout) {
	int n_error = thisTransaction->actionCode;
	int n_message;
	switch (thisTransaction->c_iso_msg_type) {
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
		szMessage = msg_get_error_message2(n_error);
		if (n_message == TR("تراکنش اصلاحیه", "Tran Error Unknown Error")) {
			szMessage = msg_get_error_message2(n_error);
		}
		break;
	default:
		szMessage = msg_get_error_message2(n_error);
		break;
	}
	//=============================================================================================================================
	screen_clear();
	if (szMessage != NULL) {
		char buffer[64];
		screen_show_string_on_center(0, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		screen_show_string_on_center(1, TR_CP1256(szMessage, szMessage));
		sprintf(buffer, "%s: %02d", TR_CP1256("تراکنش انجام نگردید", "Error Number"), n_error);
		screen_show_string_on_center(3, buffer);
		//if (bPrint) {
		//	screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
		//}
	}
	//=============================================================================================================================
	Timer timer = { 0 };
	switch (keyboard_get_key_with_timer(timer_timer(&timer, 2, timeout))) {
	case KBD_ENTER:
		return true;
	case KBD_CANCEL:
		return false;
	case '\0':
		break;
	default:
		if (!print_status) {
			return false;
		}
		break;
	}
	return false;
}
void ui_show_transaction_error(int n_error) {
	int n_message1 = -1;
	char buffer[64];
	n_message1 = msg_get_error_message2(n_error);
	screen_clear();
	if (szMessage1 != NULL) {
		sprintf(buffer, "%s\n%d", TR_CP1256(szMessage1, szMessage1), n_error);
		screen_show_string_on_center(1, buffer);
	}
	keyboard_wait_for_pressing_key();
}
bool ui_print_customer_receipt(void) {
	char c;
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("محل امضای مشتری", "Print Merchant Receipt"));
	screen_show_string_on_center(2, TR_CP1256("آیا رسید فروشگاه", "Print Merchant Receipt"));
	while (true) {
		c = keyboard_wait_for_pressing_key();
		if (c == KBD_ENTER) {
			return true;
		}
		else if (c == KBD_CANCEL) {
			return false;
		}
	}
}
void ui_show_text_with_alignment(int n_line, enum TEXT_ALIGNMENT alignment, char* sz_text) {
	switch (alignment) {
	case ALIGN_LEFT:
		display_show_text(n_line, 0, sz_text);
		break;
	case ALIGN_CENTER:
		screen_show_string_on_center(n_line, sz_text);
		break;
	case ALIGN_RIGHT:
		display_show_text_from_right(n_line, 0, sz_text);
		break;
	}
}
void ui_show_page(struct UI_PAGE* lpPages, int n_count) {
	int n_page_index = 0;
	bool b_change_flag;
	while (true) {
		struct UI_PAGE* lpCurrentPage = lpPages + n_page_index;
		screen_clear();
		{
			int i;
			for (i = 0; i < 3; i++) {
				ui_show_text_with_alignment(i, lpCurrentPage->m_LineAlignment[i], lpCurrentPage->sz_line[i]);
			}
		}

		if (n_page_index != 0) {
			ui_show_text_with_alignment(3, ALIGN_RIGHT, TR_CP1256("اطلاعات ترمینال", "Previous"));
		}
		if (n_page_index != n_count - 1) {
			ui_show_text_with_alignment(3, ALIGN_LEFT, TR_CP1256("قبلی", "Next"));
		}

		b_change_flag = false;
		while (!b_change_flag) {
			char c = keyboard_wait_for_pressing_key();
			switch (c) {
			case KBD_FORWARD:
				if (n_page_index != n_count - 1) {
					n_page_index++;
					b_change_flag = true;
				}
				break;
			case KBD_BACKWARD:
				if (n_page_index != 0) {
					n_page_index--;
					b_change_flag = true;
				}
				break;
			case KBD_CANCEL:
				return;
			}
		}
	}
}
void ui_show_terminal_info(void) {
	struct UI_PAGE info[4];
	memset(info, 0, sizeof(info));

	// Terminal Name
	strcpy(info[0].sz_line[0], TR_CP1256("بعدی", "Terminal Name"));
	info[0].m_LineAlignment[0] = ALIGN_RIGHT;

	strcpy(info[0].sz_line[1], terminal_config_get_main_merchant_name());
	info[0].m_LineAlignment[1] = ALIGN_CENTER;

	// Terminal ID
	strcpy(info[1].sz_line[0], TR_CP1256("شماره پذیرنده", "Terminal"));
	info[1].m_LineAlignment[0] = ALIGN_RIGHT;

	sprintf(info[1].sz_line[1], "%s", terminal_config_get_main_terminal_id());
	info[1].m_LineAlignment[1] = ALIGN_CENTER;

	// Marchant ID
	strcpy(info[2].sz_line[0], TR_CP1256("تراکنش", "Merchant"));
	info[2].m_LineAlignment[0] = ALIGN_RIGHT;

	sprintf(info[2].sz_line[1], "%s", terminal_config_get_main_merchant_id());
	info[2].m_LineAlignment[1] = ALIGN_CENTER;

	// Tel Number
	strcpy(info[3].sz_line[0], TR_CP1256("نام ترمینال", "Phone Number"));
	info[3].m_LineAlignment[0] = ALIGN_RIGHT;
	
	strcpy(info[3].sz_line[1], terminal_config_get_main_merchant_phone_number());
	info[3].m_LineAlignment[1] = ALIGN_CENTER;
	ui_show_page(info, sizeof(info) / sizeof(struct UI_PAGE));
}
void ui_show_secondary_receipt_error(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("شماره تلفن", "Receipt Error Line"));
	screen_show_string_on_center(2, TR_CP1256("اطلاعاتی برای چاپ", "Receipt Error Line"));
	keyboard_wait_for_pressing_key();
}
void ui_show_waitfor_information(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("رسید مجدد", "Read Information Line"));
	screen_show_string_on_center(2, TR_CP1256("منتظر دریافت", "Read Information Line"));
}
void ui_process_information_was_successfull(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("اطلاعات...", "Process Information Successful Line"));
	screen_show_string_on_center(2, TR_CP1256("پردازش اطلاعات با", "Process Information Successful Line"));
	keyboard_wait_for_pressing_key();
}
void ui_process_information_was_not_successfull(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("موفقیت انجام شد", "Process Information Not Successful Line"));
	screen_show_string_on_center(2, TR_CP1256("خطا در", "Process Information Not Successful Line"));
	keyboard_wait_for_pressing_key();
}

bool ui_show_communication_error(int n_error, int b_print) {
	const char* szMessage1 = NULL;
	const char* szMessage2 = NULL;
	const char* szMessage3 = NULL;
	com_get_error_message(n_error, &szMessage1, &szMessage2, &szMessage3);
		screen_clear();
	if (szMessage1 != NULL) {
		screen_show_string_on_center(0, TR_CP1256(szMessage1, szMessage1));
	}
	if (szMessage2 != NULL) {
		screen_show_string_on_center(1, TR_CP1256(szMessage2, szMessage2));
	}
	if (szMessage3 != NULL) {
		screen_show_string_on_center(2, TR_CP1256(szMessage3, szMessage3));
	}
	if (n_error == -1) {
		screen_show_string_on_center(0, TR_CP1256("ش پرداخت", "Mainerror"));
	}
	//if (bPrint) {
	//	screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
	//}

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		case '\0':
			break;
		default:
			if (b_print == false) {
				return false;
			}
		break;
		}
		timer_create_delay(100);
	}
	return false;
}
bool ui_show_communication_error_with_timeout(int error_number, bool print_status, uint32_t timout) {
	const char* szMessage1 = NULL;
	const char* szMessage2 = NULL;
	const char* szMessage3 = NULL;
	com_get_error_message(error_number, &szMessage1, &szMessage2, &szMessage3);
	screen_clear();
	if (szMessage1 != NULL) {
		screen_show_string_on_center(0, TR_CP1256(szMessage1, szMessage1));
	}
	if (szMessage2 != NULL) {
		screen_show_string_on_center(1, TR_CP1256(szMessage2, szMessage2));
	}
	if (szMessage3 != NULL) {
		screen_show_string_on_center(2, TR_CP1256(szMessage3, szMessage3));
	}
	if (error_number == -1) {
		screen_show_string_on_center(0, TR_CP1256("ش پرداخت", "Mainerror"));
	}
	//if (bPrint) {
	//	screen_showStringOnCenter(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
	//}


	Timer timer = { 0 };
	switch (keyboard_get_key_with_timer(timer_timer(&timer, 2, timout))) {
	case KBD_ENTER:
		return true;
	case KBD_CANCEL:
		return false;
	case '\0':
		break;
	default:
		if (!print_status) {
			return false;
		}
		break;
	}
	return false;
}


int ui_get_factor_number(void) {
	char sz_temp[7] = { 0 };
	screen_clear();
	screen_show_string_on_center(0, TR_CP1256("شماره فاکتور", "Please Enter Invoice Number"));
	screen_show_string_on_center(1, TR_CP1256("شماره فاکتور را", "Please Enter Invoice Number"));
	if (ui_get_number(sz_temp, 6, 2, false, false, false, true)) {
		return common_atol(sz_temp);
	}
	else {
		return -1;
	}
}
void ui_showl_not_found(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("وارد نمایید", "Invoice Number Not Found"));
	screen_show_string_on_center(2, TR_CP1256("شماره فاکتور", "Invoice Number Not Found"));
	keyboard_wait_for_pressing_key();
}
void ui_show_transaction_not_found(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("یافت نشد", "Transaction Not Found"));
	screen_show_string_on_center(2, TR_CP1256("هیچ تراکنشی", "Transaction Not Found"));
	keyboard_wait_for_pressing_key();
}
void ui_show_settlement_successful(void) {
	keyboard_wait_for_pressing_key();
}
void ui_this_device_does_not_support() {
	screen_clear();
	switch (screen_is_color()) {
	case true:
		show_message_box(TR("توجه", "Warning"), TR("پانزده دقیقه بعد تلاش کنید", "This Device Does Not Support"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;
	case false:
		show_message_box(TR("گزارش بر اساس تاریخ", "Null"), TR("پانزده دقیقه بعد تلاش کنید", "This Device Does Not Support"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;

	}
	//keyboard_waitForPressingKey();
}
void ui_show_try_after15_minutes() {
	screen_clear();
	switch (screen_is_color()) {
	case true:
		show_message_box(TR("توجه", "Warning"), TR("رول کاغذ را قرار دهید", "Try After 15 Minutes"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;
	case false:
		show_message_box(TR("گزارش بر اساس تاریخ", "Null"), TR("رول کاغذ را قرار دهید", "Try After 15 Minutes"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;

	}
	//keyboard_waitForPressingKey();
}
void ui_show_terminal_has_no_config() {
	switch (screen_is_color()) {
	case true:
		show_message_box(TR("عدم پاسخ ازصادرکننده", "Term No Setting"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	case false:
		show_message_box(TR("گزارش بر اساس تاریخ", "Null"), TR("عدم پاسخ ازصادرکننده", "Term No Setting"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	}
	return;
}
void ui_show_shift_not_active() {
	switch (screen_is_color()) {
	case true:
		show_message_box(TR("وضعیت شیفت", "Shift Not Active"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	case false:
		show_message_box(TR("گزارش بر اساس تاریخ", "Null"), TR("وضعیت شیفت", "Shift Not Active"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	}
	return;
}
void ui_show_invalid_pin(void) {
	screen_clear();
	switch (screen_is_color()) {
	case true:
		show_message_box(TR("توجه", "Warning"), TR("شناسه پرداخت:", "Merchant Password Failed"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;
	case false:
		show_message_box(TR("گزارش بر اساس تاریخ", "Null"), TR("شناسه پرداخت:", "Merchant Password Failed"), MB_ERROR, TOP, DIALOG_SHOW_SLEEP);
		break;
	}
	//keyboard_waitForPressingKey();
}
void ui_show_pay_id(void) {
	screen_clear();
	display_show_text_from_right(1, 0, TR_CP1256("شناسه قبض:", "Customer Bill Payment Pardakht"));
}
bool ui_get_national_code(char* outputNationalCodeString) {
	int ln = (screen_is_color() == true) ? 3 : 2;
	//==================================================================================================================
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("ثبت کارت", "Enter National Code"), NULL, UNKHOWN, NULL);
	//==================================================================================================================
	memset(outputNationalCodeString, 0, 11);
	//==================================================================================================================
	if (ui_get_number(outputNationalCodeString, 10, ln, false, false, false, true)) {

		if (common_check_national_code(outputNationalCodeString)) {
			return true;
		}
		ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("کد ملی را وارد کنید:", "National Code Is Wrong"));
	}
	return false;
}
bool ui_get_sale_id(char* buffer) {
	int ln = (screen_is_color() == true) ? 3 : 2;
	//==================================================================================================================
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("قبض قبلاباموفقیت پرداخت شده", "Enter Sale ID"), NULL, UNKHOWN, NULL);
	//==================================================================================================================
	if (terminalConfig.reserved[10]) {
		memset(buffer, 0, 11);
		if (ui_get_number(buffer, 10, ln, false, false, false, true)) {

			if (common_check_national_code(buffer)) {
				return true;
			}
			ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("ستونی با مرجع", "Wrong National Code"));
		}
		return false;
	}
	//==================================================================================================================
	if (0) {}
	//=============================================================================================
	if (0) {}
	//=============================================================================================
	if (0) {}
	//=============================================================================================
	if (0) {}
	//=============================================================================================
	if (0) {}
	else {
		return ui_get_number(buffer, 30, ln, false, false, false, true);
	}
}
bool ui_get_bill_id(char* buffer) {
	bool check_bill_id = false;
	int ln = (screen_is_color() == true) ? 3 : 2;


	screen_clear();
	show_message_box(TR("کاربران تعریف شده", "Billpaymnt Receipt"), TR("000002  ریال", "Customer Bill Payment Ghabz"), NULL, UNKHOWN, NULL);
	if (!ui_get_number(buffer, 18, ln, false, false, false, true)) {
		return false;
	}

	//	common_PadLeft(buffer, 13, '0');
	//	common_trimLeft(buffer, '0');
		check_bill_id = common_check_bill_id_new(buffer);
		//CheckBillID = common_CheckBillID(buffer);
	//CheckBillID = true;	// No Checking Bill ID
	if (check_bill_id) {
		return true;
	}
	else {
		char c;

		screen_clear();
		screen_show_string_on_center(1, TR_CP1256("پیکربندی", "Customer Bill Payment Billid Nok"));
		screen_show_string_on_center(2, TR_CP1256("شناسه قبض", "Customer Bill Payment Billid Nok"));

		keyboard_clear_buffer();
		timer_start(&menuTimer);

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&menuTimer))
				break;
			timer_create_delay(100);
		}
		return false;
	}
}
bool ui_get_bill_amount(char* bufferID, char* bufferAmount) {
	bool check_bill_amount;
	int ln = (screen_is_color() == true) ? 3 : 2;

	screen_clear();
	show_message_box(TR("کاربران تعریف شده", "Billpaymnt Receipt"), TR("شناسه قبض:", "Customer Bill Payment Pardakht"), NULL, UNKHOWN, NULL);
	if (!ui_get_number(bufferAmount, 18, ln, false, false, false, true))
		return false;
	//    common_PadLeft(bufferAmount, 13, '0');
	//	common_trimLeft(bufferAmount, '0');
		check_bill_amount=common_check_bill_amount_new(bufferID, bufferAmount);
		//CheckBillAmount=common_CheckBillAmount(bufferID, bufferAmount);
	//CheckBillAmount = true;	// No Checking Bill Amount
	if (check_bill_amount) {
		return true;
	}
	else {
		char c;

		screen_clear();
		screen_show_string_on_center(1, TR_CP1256("نا معتبر است", "Customer Bill Payment Billamount Nok"));
		screen_show_string_on_center(2, TR_CP1256("شناسه قبض", "Customer Bill Payment Billid Nok"));

		keyboard_clear_buffer();
		timer_start(&menuTimer);

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&menuTimer))
				break;
			timer_create_delay(100);
		}
		return false;
	}
}
ui_showBillPaymentType(char* billID, int nline) {

	char sz_bill_id[128];
	char service_code;

	strcpy(sz_bill_id, billID);

	service_code = sz_bill_id[strlen(sz_bill_id) - 2];

	switch (screen_is_color()) {
	case true: {
		switch (service_code)
		{
		case WATER_BILLS_ID: // water
			show_message_box(TR("بدون سیگنال", "Water Bills"), NULL, NULL, UNKHOWN, NULL);
			///screen_showStringOnCenter(nline,TR_CP1256("بدون سیگنال", "Water Bills"));
			break;
		case ELECT_BILLS_ID:// electricity
			show_message_box(TR("قبض آب", "Electricity Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض آب", "Electricity Bills"));
			break;
		case GAS_BILLS_ID:// gas
			show_message_box(TR("قبض جریمه", "Gas Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض جریمه", "Gas Bills"));
			break;
		case PHONE_BILLS_ID://phone
			show_message_box(TR("قبض برق", "Phone Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض برق", "Phone Bills"));
			break;
		case MOBILE_BILLS_ID:// mobile
			show_message_box(TR("قبض تلفن", "Mobile Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض تلفن", "Mobile Bills"));
			break;
		case SHAHR_BILLS_ID://SHAHRDARI
			show_message_box(TR("قبض موبایل ", "Municipality Bills"), NULL, NULL, UNKHOWN, NULL);
			//screen_showStringOnCenter(nline, TR_CP1256("قبض موبایل ", "Municipality Bills"));
			break;
			//case '8':
			//case '9':
		default:
			break;
		}
	}
	case false: {
		screen_arabic_font_set_reverse_mode(true, true);
		switch (service_code)
		{
		case WATER_BILLS_ID: // water
			screen_show_string_on_center(0, TR_CP1256("بدون سیگنال", "Water Bills"));
			///screen_showStringOnCenter(nline,TR_CP1256("بدون سیگنال", "Water Bills"));
			break;
		case ELECT_BILLS_ID:// electricity
			screen_show_string_on_center(0, TR_CP1256("قبض آب", "Electricity Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض آب", "Electricity Bills"));
			break;
		case GAS_BILLS_ID:// gas
			screen_show_string_on_center(0, TR_CP1256("قبض جریمه", "Gas Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض جریمه", "Gas Bills"));
			break;
		case PHONE_BILLS_ID://phone
			screen_show_string_on_center(0, TR_CP1256("قبض برق", "Phone Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض برق", "Phone Bills"));
			break;
		case MOBILE_BILLS_ID:// mobile
			screen_show_string_on_center(0, TR_CP1256("قبض تلفن", "Mobile Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض تلفن", "Mobile Bills"));
			break;
		case SHAHR_BILLS_ID://SHAHRDARI
			screen_show_string_on_center(0, TR_CP1256("قبض موبایل ", "Municipality Bills"));
			//screen_showStringOnCenter(nline, TR_CP1256("قبض موبایل ", "Municipality Bills"));
			break;
			//case '8':
			//case '9':
		default:
			break;
		}
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
	}


	}
}
bool ui_show_bill_details(char* bufferID, char* bufferAmount) {
	char buffer[64];
	char sz_amount[13] = { 0 };
	char buff2[32] = { 0 };
	int message_feild = 0;
	char* p = bufferAmount;

	screen_clear();
	//   screen_showStringOnCenter(0, fontManagement_utf8ToPaxPSRing(messageFeild));

	while (*p == '0') p++;
	strcpy(buffer, *p ? p : "0");
	common_thousands_group(buffer, buff2);
	sprintf(buffer, "%s %s ", TR_CP1256("ریال", "Customer Bill Payment Amount"), buff2);

	//sprintf(buffer, "%s %s ", TR_CP1256("ریال", "Customer Bill Payment Amount"), *p ? p : "0");
	strcat(buffer, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));

	show_message_box(TR("همراه اول", "Customer Bill Payment"), NULL, NULL, UNKHOWN, NULL);
	ui_showBillPaymentType(bufferID, 1);

	ui_show_text_with_alignment(2, ALIGN_CENTER, buffer);
	ui_show_text_with_alignment(3, ALIGN_CENTER, TR_CP1256("مبلغ:", "Customer Bill Payment Agree"));

	

	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
		//screen_arabicFont_setReverseMode(true, true);
		//screen_showStringOnCenter(0, TR_CP1256("ورود رمز:", "Notice"));
		//dmgShowImage(Question_Image, 0, 0, 0, 0);
		//screen_arabicFont_setReverseMode(0, 0);
		break;
	}




	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return true;
		case KBD_CANCEL:
			return false;
		}
		timer_create_delay(100);
	}
	return false;
}
void ui_bill_inq_failed(int i_code) {
	char buffer[8];
	screen_clear();
	screen_show_string_on_center(0, TR_CP1256("0000001 ریال", "Bill Info Not Verified"));
	screen_show_string_on_center(1, TR_CP1256("اطلاعات قبض تایید نشد", "Failure Code"));
	sprintf(buffer, "%02d", i_code);
	screen_show_string_on_center(2, buffer);
	keyboard_wait_for_pressing_key();
}
void ui_show_amount(unsigned long amountpass, int line_num) {
	char sz_amount[13];
	common_convert_amount2_string(amountpass, sz_amount);
	ui_show_text_with_alignment(line_num, ALIGN_LEFT, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));
	display_show_text(line_num, 0, sz_amount);
}
void ui_show_reversal_successful(void) {
	screen_clear();
	show_message_box(TR("اخطار", "Transaction Response"), TR("تراکنش اصلاحیه", "Merchant Reversal Success"), MB_REVERSAL_SUCCESSFULL, TOP, NULL);
}
void ui_show_reversal_not_done(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
}
void ui_show_approximate_smart_card_or_mobile(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("خریدموبایلی", "Smart Card Or Mobile"));
	screen_show_string_on_center(2, TR_CP1256("کارت  غیر تماسی یا موبایل", "Approximate"));
}
void ui_show_doing_verify(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("دریافت موجودی اعتباری", "Merchant Verify Processing"));
	screen_show_string_on_center(2, TR_CP1256("در حال انجام", "Merchant Verify Processing"));
}
void ui_show_verify_successful(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("تراکنش تایید", "Merchant Verify Success"));
	screen_show_string_on_center(2, TR_CP1256("تراکنش تایید", "Merchant Verify Success"));
}
void ui_show_verify_not_done(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("انجام شد", "Merchant Verify Not Done"));
}
bool ui_get_shamsi_date(DateTime* dtGreg, int szline1, const char* szline2) {

	LOG_MARK(LOG_MOD_TERMINAL);
	DateTime dtShamsi;
	char date_s[10+1] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	LOG_MARK(LOG_MOD_TERMINAL);
	screen_clear();
	show_message_box(TR("تراکنشها", "Merchant Reports"), szline1, NULL, UNKHOWN, NULL);
	screen_show_string_on_center(ln - 1, fontManagement_utf8ToPaxPSRing(szline2));
	if (ui_get_date(date_s, ln, Report_TIME, NULL)) {		
		LOG_MARK(LOG_MOD_TERMINAL);
		date_time_convert_string_shamsi_to_miladi(date_s, &dtShamsi);
		memcpy(dtGreg, &dtShamsi, sizeof(dtShamsi));
		return true;
	}

	return false;
}
bool ui_get_shamsi_time(DateTime* dtGreg, int szline1, const char* szline2) {
	LOG_MARK(LOG_MOD_TERMINAL);

	DateTime dtTime = { 0 };
	char date_s[5 + 1] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	screen_clear();
	show_message_box(TR("تراکنشها", "Merchant Reports"), szline1, NULL, UNKHOWN, NULL);
	screen_show_string_on_center(ln - 1, fontManagement_utf8ToPaxPSRing(szline2));
	if (ui_get_time(date_s, ln, szline2,Report_TIME)) {

		date_time_convert_hhmm_string_time_to_date_time(&dtTime, date_s);

		memcpy(dtGreg, &dtTime, sizeof(dtTime));
		return true;
	}

	return false;
}
int ui_get_numberof_report(bool b_no_first_zero) {
	//char data[5] = "_";
	//TODO: Added by Moslehi for handling exception
	char data[21] = "_";
	int ln = (screen_is_color() == true) ? 3 : 2;

	screen_clear();
	show_message_box(TR("تراکنشها", "Merchant Reports"), NULL, NULL, UNKHOWN, NULL);
	screen_show_string_on_center(1, TR_CP1256("مبلغ کل خرید", "Reports Transaction Number"));
	screen_show_string_on_center(2, TR_CP1256("خاموش شود", "Reports Transaction Number"));

	//if (ui_GetNumber(data, 6 + 1, ln, false, false, bNoFirstZero, true)) {
	//TODO: Added by Moslehi for handling exception because length of data has been increased to 21 characters
	if (ui_get_number(data, (21) + 1, ln, false, false, b_no_first_zero, true)) {
		return atoi(data);
	}
	else {
		return -1;
	}
}
bool ui_get_customer_id(char* buffer) {
	int ln = 0;
	screen_clear();
	keyboard_clear_buffer();

	switch (screen_is_color()) {
	case true:
		show_messaege_caption(TR_CP1256("کد موزع", "Purchase Parmiss"));
		screen_show_string_on_center(3, TR_CP1256("شماره فاکتور(حداقل5رقم)", "Enter Customer No"));
		bmp_draw_icon_image("customer.jpg", 2);
		ln = 4;
		break;
	case false:
		show_message_box(TR("کد موزع", "Purchase Parmiss"), TR("شماره فاکتور(حداقل5رقم)", "Enter Customer No"), NULL, UNKHOWN, NULL);
		ln = 2;
		break;
	}
	memset(buffer, 0, sizeof(buffer));
	while (true) {
	getData:
		if (ui_get_number(buffer, 8, ln, false, false, false, true)) {
			if (strlen(buffer) < 7) {
				show_message_box(TR("توجه", "Warning"), TR("تاریخ - ساعت", "Invalid"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
				screen_clear();

				switch (screen_is_color()) {
				case true:
					show_messaege_caption(TR_CP1256("کد موزع", "Purchase Parmiss"));
					screen_show_string_on_center(3, TR_CP1256("شماره فاکتور(حداقل5رقم)", "Enter Customer No"));
					bmp_draw_icon_image("customer.jpg", 2);
					ln = 4;
					break;
				case false:
					show_message_box(TR("کد موزع", "Purchase Parmiss"), TR("شماره فاکتور(حداقل5رقم)", "Enter Customer No"), NULL, UNKHOWN, NULL);
					ln = 2;
					break;
				}
				goto getData;
			}

			return true;
		}
		else
			break;
	}
	return false;
}
bool ui_get_user_id(char* buffer) {
	int ln = 0;
	screen_clear();
	keyboard_clear_buffer();

	switch (screen_is_color()) {
	case true:
		show_messaege_caption(TR_CP1256("کد موزع", "Purchase Parmiss"));
		screen_show_string_on_center(3, TR_CP1256("کد مشتری(7 رقم)", "Enter User"));
		bmp_draw_icon_image("seller.jpg", 2);
		ln = 4;
		break;
	case false:
		show_message_box(TR("کد موزع", "Purchase Parmiss"), TR("کد مشتری(7 رقم)", "Enter User"), NULL, UNKHOWN, NULL);
		ln = 2;
		break;
	}
	memset(buffer, 0, sizeof(buffer));
	while (true) {
	getData:
		if (ui_get_number(buffer, 8, ln, false, false, false, true)) {
			if (strlen(buffer) < 7) {
				show_message_box(TR("توجه", "Warning"), TR("تاریخ - ساعت", "Invalid"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
				screen_clear();

				switch (screen_is_color()) {
				case true:
					show_messaege_caption(TR_CP1256("کد موزع", "Purchase Parmiss"));
					screen_show_string_on_center(3, TR_CP1256("کد مشتری(7 رقم)", "Enter User"));
					bmp_draw_icon_image("seller.jpg", 2);
					ln = 4;
					break;
				case false:
					show_message_box(TR("کد موزع", "Purchase Parmiss"), TR("کد مشتری(7 رقم)", "Enter User"), NULL, UNKHOWN, NULL);
					ln = 2;
					break;
				}
				goto getData;
			}

			return true;
		}
		else
			break;
	}
	return false;
}
bool ui_get_factor_no(char* buffer) {
	int ln = 0;

	keyboard_clear_buffer();
	screen_clear();

	switch (screen_is_color()) {
	case true:
		show_messaege_caption(TR_CP1256("کد موزع", "Purchase Parmiss"));
		screen_show_string_on_center(3, TR_CP1256("کد نامعتبر می باشد", "Enter Factor No"));
		bmp_draw_icon_image("factor.jpg", 2);
		ln = 4;
		break;
		case false:
		show_message_box(TR("کد موزع", "Purchase Parmiss"), TR("کد نامعتبر می باشد", "Enter Factor No"), NULL, UNKHOWN, NULL);
		ln = 2;
		break;
	}
	memset(buffer, 0, sizeof(buffer));
	while (true) {
	getData:
		if (ui_get_number(buffer, 7, ln, false, false, false, true)) {
			if (strlen(buffer) < 5) {
				show_message_box(TR("توجه", "Warning"), TR("تاریخ - ساعت", "Invalid"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
				screen_clear();

				switch (screen_is_color()) {
				case true:
					show_messaege_caption(TR_CP1256("کد موزع", "Purchase Parmiss"));
					screen_show_string_on_center(3, TR_CP1256("کد نامعتبر می باشد", "Enter Factor No"));
					bmp_draw_icon_image("factor.jpg", 2);
					ln = 4;
					break;
				case false:
					show_message_box(TR("کد موزع", "Purchase Parmiss"), TR("کد نامعتبر می باشد", "Enter Factor No"), NULL, UNKHOWN, NULL);
					ln = 2;
					break;
				}
				goto getData;
			}
			return true;
		}
		else
			break;
	}
	return false;
}
int ui_get_numberof_charges(void) {
	char data[3] = "1";
	int ln = (screen_is_color() == true) ? 3 : 2;


	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("شماره پذیرنده وچر", "Number Of Req Charges"), NULL, UNKHOWN, NULL);

	if (ui_get_number(data, 1, ln, false, false, true, true)) {
		return atoi(data);
	}
	else {
		return 0;
	}
}
operator ui_get_mobile_no_1(char * o_mobile_no) {
	char data[11 + 1] = "09", tmp[4 + 1] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

getData:
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("شارژ مستقیم", "Charge Mobile No"), NULL, UNKHOWN, NULL);

	if (ui_get_number(data, 11, ln, false, false, false, true)) {
		if (data[0] != '0' || data[1] != '9') {
			ui_show_dialog(DIALOG_OK_CANCEL, 1, TR("شگفت انگیز(ایرانسل)", "Direct Charge Invalid No"));
		}
		if (strlen(data) < 11)
			goto getData;




		memcpy(o_mobile_no, data, 11);

		memset(tmp, 0, sizeof(tmp));
		memcpy(tmp, o_mobile_no, 4);

		if (strcmp(tmp, "0919") == 0)
			return OPERATOR_MCI;

		else if (strcmp(tmp, "0935") == 0)
			return OPERATOR_MTN;

		else if (strcmp(tmp, "0920") == 0)
			return OPERATOR_RTL;

		else
			return OPERATOR_UNKHOWN;
	}
	else {
		return OPERATOR_INVALID;
	}
}
operator ui_get_mobile_no(char* o_mobile_no) {
	char data[11 + 1] = "09";
	char tmp[4 + 1] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

getData:
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("شارژ مستقیم", "Charge Mobile No"), NULL, UNKHOWN, NULL);

	if (ui_get_number(data, 11, ln, false, false, false, true)) {
		if (data[0] != '0' || data[1] != '9') {
			ui_show_dialog(DIALOG_SHOW_ANY_KEY/*DIALOG_OK_CANCEL*/, 1, TR("شگفت انگیز(ایرانسل)", "Direct Charge Invalid No"));
			return OPERATOR_INVALID;
		}
		if (strlen(data) < 11) {
			goto getData;
		}
		else {
			memcpy(o_mobile_no, data, 11);
			memset(tmp, 0, sizeof(tmp));
			memcpy(tmp, o_mobile_no, 4);
			if (strcmp(tmp, "0919") == 0)
				return OPERATOR_MCI;
			else if (strcmp(tmp, "0935") == 0)
				return OPERATOR_MTN;
			else if (strcmp(tmp, "0920") == 0)
				return OPERATOR_RTL;
			else
				return OPERATOR_UNKHOWN;
		}
	}
	else {
		return OPERATOR_INVALID;
	}
}
bool ui_get_trace_numberfor_rep(char* buffer) {
	char data[7] = "";
	
	int ln = (screen_is_color() == true) ? 3 : 2;

	screen_clear();
	if (deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
		display_show_text(1, 0, TR_CP1256("گزارش بر اساس تعداد", "Reports Enter Tracenumber"));
	}
	else
		show_message_box(TR("تراکنشها", "Merchant Reports"), TR("گزارش بر اساس تعداد", "Reports Enter Tracenumber"), NULL, UNKHOWN, NULL);

	if (ui_get_number(data, 6, ln, false, false, false, true)) {
		strcpy(buffer, data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_get_rerefence_numberfor_rep(char* buffer) {
	char data[13] = "";

	int ln = (screen_is_color() == true) ? 3 : 2;

	screen_clear();
	//TODO: This block must be eddited
	if (deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
		display_show_text(1, 0, TR_CP1256("شماره پیگیری وارد شود:", "Reports Enter Referencenumber"));
	}
	else
		show_message_box(TR("تراکنشها", "Merchant Reports"), TR("شماره پیگیری وارد شود:", "Reports Enter Referencenumber"), NULL, UNKHOWN, NULL);

	if (ui_get_number(data, 12, ln, false, false, false, true)) {
		strcpy(buffer, data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_get_rerefence_number(int n_field, char* buffer) {
	char data[13] = "";
	int ln = (screen_is_color() == true) ? 3 : 2;

	

	screen_clear();
	if (deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);
		display_show_text(1, 0, TR_CP1256("شماره پیگیری وارد شود:", "Reports Enter Referencenumber"));
	}
	else {
		show_message_box(n_field, TR("شماره پیگیری وارد شود:", "Reports Enter Referencenumber"), NULL, UNKHOWN, NULL);
	}

	if (ui_get_number(data, 12, ln, false, false, false, true)) {
		strcpy(buffer, data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_get_date_1(char* buffer, int n_line) {
	int	n_max_length = 10;
	char sz_temp[3] = { 0 };
	int n_length;
	char sz_shamsi[10+1] = { 0 };
	DateTime dtMiladi;
	DateTime dtShamsi;
	char sz_display_number[20] = { 0 };
	char c;
	Timer ts;
	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 1 MINUTES);

	terminal_get_date_time(&dtMiladi);
	date_time_convert_date_from_gregorian_to_persian(&dtShamsi,&dtMiladi);
	date_time_convert_date_to_string_format_yymmdd(&dtShamsi, sz_shamsi);
	strcpy(buffer, sz_shamsi);

	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		strcpy(sz_display_number, buffer);
		n_length = strlen(buffer);
		// screen_showStringOnCenter(nLine,  szDisplayNumber);//must
		display_get_text_center(n_line, sz_display_number);

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&ts))
				return false;
			timer_create_delay(100);
		}

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_length < n_max_length) {
				buffer[n_length] = c - KBD_KEY0 + '0';
				buffer[n_length + 1] = '\0';
			}
			if (n_length == 6) {
				strncpy(sz_temp, buffer + 5, 2);
				if (strncmp(sz_temp, "01", 2) < 0 || strncmp("12", sz_temp, 2) < 0) {
					display_show_text_from_right(n_line, n_length - 1, " ");
					buffer[n_length - 1] = '\0';
				}
			}

			if (n_length == 9) {
				char s_month[3] = "";
				strncpy(s_month, buffer + 5, 2);
				strncpy(sz_temp, buffer + 8, 2);
				if (strncmp(s_month, "07", 2) < 0) {
					if (strncmp(sz_temp, "01", 2) < 0 || strncmp("31", sz_temp, 2) < 0) {
						display_show_text_from_right(n_line, n_length - 1, " ");
						buffer[n_length - 1] = '\0';
					}
				}
				else {
					if (strncmp(sz_temp, "01", 2) < 0 || strncmp("30", sz_temp, 2) < 0) {
						display_show_text_from_right(n_line, n_length - 1, " ");
						buffer[n_length - 1] = '\0';
					}
				}
			}
			if (n_length == 3 || n_length == 6) {
				++n_length;
				buffer[n_length] = '.';
				buffer[n_length + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			break;
		case KBD_KEY00:
			if (n_length < n_max_length - 1) {
				buffer[n_length] = '0';
				buffer[n_length + 1] = '0';
				buffer[n_length + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (n_length > 0) {
				display_show_text_from_right(n_line, n_length - 1, " ");
				buffer[n_length - 1] = '\0';
			}
			if (n_length == 5 || n_length == 8) {
				display_show_text_from_right(n_line, n_length - 2, " ");
				buffer[n_length - 2] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (n_length == n_max_length)
				return true;
			break;
		}
	}
	return false;
}
bool ui_get_date(char* buffer, int n_line, int flag, int* timeTypeOutput) {
	int	n_max_length = 10;
	char sz_temp[3] = { 0 };
	int n_length;
	char sz_shamsi[10 + 1] = { 0 };
	char sz_miladi[10 + 1] = { 0 };
	DateTime dtMiladi;
	DateTime dtShamsi;
	char sz_display_number[20] = { 0 };
	char c;
	Timer ts;
	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 1 MINUTES);

	//0 is shamsi and 1 is miladi
	int timeType = 0;

	terminal_get_date_time(&dtMiladi);
	date_time_convert_date_from_gregorian_to_persian(&dtShamsi, &dtMiladi);
	date_time_convert_date_to_string_format_yymmdd(&dtShamsi, sz_shamsi);
	strcpy(buffer, sz_shamsi);

	date_time_convert_date_to_string_format_yymmdd(&dtMiladi, sz_miladi);


	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		strcpy(sz_display_number, buffer);
		n_length = strlen(buffer);
		// screen_showStringOnCenter(nLine,  szDisplayNumber);//must
		display_get_text_center(n_line, sz_display_number);

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&ts))
				return false;
			timer_create_delay(100);
		}

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			if (n_length < n_max_length) {
				buffer[n_length] = c - KBD_KEY0 + '0';
				buffer[n_length + 1] = '\0';
			}
			if (n_length == 6) {
				strncpy(sz_temp, buffer + 5, 2);
				if (strncmp(sz_temp, "01", 2) < 0 || strncmp("12", sz_temp, 2) < 0) {
					display_show_text_from_right(n_line, n_length - 1, " ");
					buffer[n_length - 1] = '\0';
				}
			}

			if (n_length == 9) {
				char s_month[3] = "";
				strncpy(s_month, buffer + 5, 2);
				strncpy(sz_temp, buffer + 8, 2);
				if (strncmp(s_month, "07", 2) < 0) {
					if (strncmp(sz_temp, "01", 2) < 0 || strncmp("31", sz_temp, 2) < 0) {
						display_show_text_from_right(n_line, n_length - 1, " ");
						buffer[n_length - 1] = '\0';
					}
				}
				else {
					if (strncmp(sz_temp, "01", 2) < 0 || strncmp("30", sz_temp, 2) < 0) {
						display_show_text_from_right(n_line, n_length - 1, " ");
						buffer[n_length - 1] = '\0';
					}
				}
			}
			if (n_length == 3 || n_length == 6) {
				++n_length;
				buffer[n_length] = '.';
				buffer[n_length + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			break;
		case KBD_KEY00:
			if (n_length < n_max_length - 1) {
				buffer[n_length] = '0';
				buffer[n_length + 1] = '0';
				buffer[n_length + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (n_length > 0) {
				display_show_text_from_right(n_line, n_length - 1, " ");
				buffer[n_length - 1] = '\0';
			}
			if (n_length == 5 || n_length == 8) {
				display_show_text_from_right(n_line, n_length - 2, " ");
				buffer[n_length - 2] = '\0';
			}
			break;
		case KBD_CANCEL:
			if (timeTypeOutput) {
				*timeTypeOutput = -1;
			}
			return false;
		case KBD_ENTER:
			if (n_length == n_max_length) {
				if (timeTypeOutput) {
					*timeTypeOutput = timeType;
				}
				return true;
			}
			break;
		case KBD_ALPHA:
			if (flag == SYSTEM_TIME) {
				//toggle between 0 and 1
				timeType = timeType ^ 1;
				if (timeType == 0) {
					strcpy(buffer, sz_shamsi);
				}
				else {
					strcpy(buffer, sz_miladi);
				}
			}
			break;
		}
	}
	if (timeTypeOutput) {
		*timeTypeOutput = -1;
	}
	return false;
}
bool ui_get_time_1(char* buffer, int n_line, int line2) {
	int	n_max_length = 5;
	char sz_temp[3] = { 0 };
	int n_length;
	char sz_time[5+1] = { 0 };
	DateTime dt;
	char sz_display_number[20] = { 0 };
	char c;
	Timer ts;
	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 1 MINUTES);




	if (line2 == TR("کارت را خارج نمایید", "Merchant Reportsarttime"))
		strcpy(buffer, "00:00");
	else if (line2 == TR("گزارش از ساعت", "Merchant Reportendtime"))
		strcpy(buffer, "23:59");
	else {
		terminal_get_date_time(&dt);
		date_time_convert_time_to_string_format_hhmm(&dt, sz_time);


		strcpy(buffer, sz_time);


	}

	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		strcpy(sz_display_number, buffer);
		n_length = strlen(buffer);
		// screen_showStringOnCenter(nLine,  szDisplayNumber);//must
		display_get_text_center(n_line, sz_display_number);

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&ts))
				return false;
			timer_create_delay(100);
		}

		switch (c) {
		case KBD_KEY0:case KBD_KEY1:case KBD_KEY2:case KBD_KEY3:case KBD_KEY4:case KBD_KEY5:case KBD_KEY6:
		case KBD_KEY7:case KBD_KEY8:case KBD_KEY9:
			if (n_length < n_max_length) {
				buffer[n_length] = c - KBD_KEY0 + '0';
				buffer[n_length + 1] = '\0';
			}
			if (n_length == 1) {
				strncpy(sz_temp, buffer, 2);
				if (strncmp(sz_temp, "00", 1) < 0 || strncmp("23", sz_temp, 2) < 0) {
					display_show_text_from_right(n_line, n_length - 1, " ");
					buffer[n_length - 1] = '\0';
				}
			}
			if (n_length == 4) {
				strncpy(sz_temp, buffer + 3, 2);
				if (strncmp(sz_temp, "00", 2) < 0 || strncmp("59", sz_temp, 2) < 0) {
					display_show_text_from_right(n_line, n_length - 1, " ");
					buffer[n_length - 1] = '\0';
				}
			}

			if (n_length == 1) {
				++n_length;
				buffer[n_length] = ':';
				buffer[n_length + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			break;
		case KBD_KEY00:
			if (n_length < n_max_length - 1) {
				buffer[n_length] = '0';
				buffer[n_length + 1] = '0';
				buffer[n_length + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (n_length > 0) {
				display_show_text_from_right(n_line, n_length - 1, " ");
				buffer[n_length - 1] = '\0';
			}
			if (n_length == 3) {
				display_show_text_from_right(n_line, n_length - 2, " ");
				buffer[n_length - 2] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (n_length == n_max_length)
				return true;
			break;
		}
	}
	return false;
}

bool ui_get_time(char* buffer, int n_line, int line2, int timeType) {
	int n_max_lenght;
	char sz_temp[3] = { 0 };
	int n_length;
	char sz_time[5 + 1] = { 0 };
	DateTime dt;
	char sz_display_number[20] = { 0 };
	char c;
	Timer ts;
	timer_set_timer_number(&ts, 0);
	timer_set_time_out(&ts, 1 MINUTES);

	if (timeType == SYSTEM_TIME) {
		n_max_lenght = 8;
	}
	else {
		n_max_lenght = 5;
	}



	if (line2 == TR("کارت را خارج نمایید", "Merchant Reportsarttime"))
		strcpy(buffer, "00:00");
	else if (line2 == TR("گزارش از ساعت", "Merchant Reportendtime"))
		strcpy(buffer, "23:59");
	else {
		terminal_get_date_time(&dt);
		if (timeType == SYSTEM_TIME) {
			date_time_convert_time_to_string_format_hhmmss(&dt, sz_time);
		}
		else {
			date_time_convert_time_to_string_format_hhmm(&dt, sz_time);
		}
		strcpy(buffer, sz_time);
	}

	timer_start(&ts);
	while (!timer_is_timed_out(&ts)) {
		strcpy(sz_display_number, buffer);
		n_length = strlen(buffer);
		// screen_showStringOnCenter(nLine,  szDisplayNumber);//must
		display_get_text_center(n_line, sz_display_number);

		while (!(c = keyboard_get_key())) {
			if (timer_is_timed_out(&ts))
				return false;
			timer_create_delay(100);
		}

		switch (c) {
		case KBD_KEY0:case KBD_KEY1:case KBD_KEY2:case KBD_KEY3:case KBD_KEY4:case KBD_KEY5:case KBD_KEY6:
		case KBD_KEY7:case KBD_KEY8:case KBD_KEY9:
			if (n_length < n_max_lenght) {
				buffer[n_length] = c - KBD_KEY0 + '0';
				buffer[n_length + 1] = '\0';
			}
			if (n_length == 1) {
				strncpy(sz_temp, buffer, 2);
				if (strncmp(sz_temp, "00", 1) < 0 || strncmp("23", sz_temp, 2) < 0) {
					display_show_text_from_right(n_line, n_length - 1, " ");
					buffer[n_length - 1] = '\0';
				}
			}
			if (n_length == 4) {
				strncpy(sz_temp, buffer + 3, 2);
				if (strncmp(sz_temp, "00", 2) < 0 || strncmp("59", sz_temp, 2) < 0) {
					display_show_text_from_right(n_line, n_length - 1, " ");
					buffer[n_length - 1] = '\0';
				}
			}
			if (timeType == SYSTEM_TIME) {
				if (n_length == 8) {
					strncpy(sz_temp, buffer + 3, 2);
					if (strncmp(sz_temp, "00", 2) < 0 || strncmp("59", sz_temp, 2) < 0) {
						display_show_text_from_right(n_line, n_length - 1, " ");
						buffer[n_length - 1] = '\0';
					}
				}
			}

			if (n_length == 1 || n_length == 4) {
				++n_length;
				buffer[n_length] = ':';
				buffer[n_length + 1] = '\0';
			}
			break;
		case KBD_UP:
		case KBD_DOWN:
			break;
		case KBD_KEY00:
			if (n_length < n_max_lenght - 1) {
				buffer[n_length] = '0';
				buffer[n_length + 1] = '0';
				buffer[n_length + 2] = '\0';
			}
			break;
		case KBD_CLEAR:
			if (n_length > 0) {
				display_show_text_from_right(n_line, n_length - 1, " ");
				buffer[n_length - 1] = '\0';
			}
			if (n_length == 3) {
				display_show_text_from_right(n_line, n_length - 2, " ");
				buffer[n_length - 2] = '\0';
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			if (n_length == n_max_lenght)
				return true;
			break;
		}
	}
	return false;
}

void ui_transaction_not_found(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("یافت نشد", "Transaction Not Found"));
	screen_show_string_on_center(2, TR_CP1256("هیچ تراکنشی", "Transaction Not Found"));
	keyboard_wait_for_pressing_key();
}
void ui_show_service_inactive(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("شماره فاکتور", "Customer Serviceunavilble"));
	keyboard_wait_for_pressing_key();
}
void ui_show_receiving_data(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("تراکنش باموفقیتانجامشد", "Com Receiving Data"));
	screen_show_string_on_center(2, TR_CP1256("در حال دریافت", "Com Receiving Data"));
}
void ui_show_sending_data(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("اطلاعات", "Com Send Data"));
	screen_show_string_on_center(2, TR_CP1256("در حال ارسال", "Com Send Data"));
}
void ui_show_connecting(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("اطلاعات", "Com Connecting Data"));
	screen_show_string_on_center(2, TR_CP1256("در حال برقراری", "Com Connecting Data"));
}
void ui_show_dialing(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("ارتباط", "Com Dialing Data"));
	screen_show_string_on_center(2, TR_CP1256("در حال", "Com Dialing Data"));
}
void ui_show_settlement_success(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("تعداد", "Merchant Settlement Successful"));
	screen_show_string_on_center(2, TR_CP1256("تسویه حساب", "Merchant Settlement Successful"));
	keyboard_wait_for_pressing_key();
}
void ui_show_password_changed(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("ندارند", "Merchant Password Changed"));
	screen_show_string_on_center(2, TR_CP1256("رمز عبور با", "Merchant Password Changed"));
	keyboard_wait_for_pressing_key();
}
bool ui_get_pin(char* sz_pin, bool b_sec, char* amt) {
	return pv_get_pin_prompt(sz_pin, TR("لطفا رمز خودرا واردکنید", "Please Enter Pin"), b_sec ? TR("لطفا رمز خودرا واردکنید", "Please Enter Pin") : NULL, amt);
}
bool ui_get_terminal_pin(char* sz_pin, int n_field) {
	return pv_get_pin_prompt_show_box(sz_pin, n_field, TR("مغایرت مانده سرفصل", "Enter Terminal PIN"), TR("رمز پذیرنده", "Enter Terminal PIN"));
}
bool ui_get_manager_pin_for_dynamic_password(char* sz_pin, int n_field) {
	return pv_get_dynamic_password_from_user(sz_pin, n_field, TR("تغییر رمز مدیر", "Enter Manager PIN"), TR("رمز مدیر", "Enter Manager PIN"));
}
bool ui_get_manager_pin(char* sz_pin, int n_field) {
	return pv_get_pin_prompt_show_box(sz_pin, n_field, TR("تغییر رمز مدیر", "Enter Manager PIN"), TR("رمز مدیر", "Enter Manager PIN"));;
}
bool ui_get_private_pin(char* sz_pin) {
	return pv_get_pin_prompt_new(sz_pin, TR("دوازده خطی", "Enter Service PIN"), TR("رمز مدیر", "Enter Manager PIN"));
}
bool ui_get_new_pin(char* sz_pin) {
	return pv_get_pin_prompt(sz_pin, TR("تغییر رمز", "Please Enter New PIN"), TR("لطفا رمز", "Please Enter New PIN"), 0);
}
bool ui_reget_new_pin(char* sz_pin) {
	return pv_get_pin_prompt(sz_pin, TR("تسویه حساب", "Please Reenter New PIN"), TR("رمز جدید خود را", "Please Reenter New PIN"), 0);
}
bool ui_get_s_hift_user_pin(char* sz_pin) {
	return pv_get_pin_prompt_admin(sz_pin, TR("رمز مسدود می باشد.", "Please Enter User PIN"), TR("شماره فاکتور را", "Please Enter Invoice Number"), 0);
}
bool ui_get_new_pin_admin(char* sz_pin, int step) {
	return pv_get_pin_prompt_admin(sz_pin, TR("تغییر رمز", "Please Enter New PIN"), TR("لطفا رمز", "Please Enter New PIN"), step);
}
void ui_show_password_does_not_match(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("مجددا وارد کنید", "Passwords Does Not Match"));
	screen_show_string_on_center(2, TR_CP1256("رمزها همخوانی", "Passwords Does Not Match"));
	keyboard_wait_for_pressing_key();
}
void ui_show_refound_success(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("برگشت کالا", "Merchant Refound Success"));
	screen_show_string_on_center(2, TR_CP1256("برگشت کالا", "Merchant Refound Success"));
	keyboard_wait_for_pressing_key();
}
void ui_show_refound_failed(void) {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("انجام گردید", "Merchant Refound Not Success"));
	screen_show_string_on_center(2, TR_CP1256("برگشت کالا", "Merchant Refound Not Success"));
	keyboard_wait_for_pressing_key();
}
void ui_show_max_file_count(void) {
	screen_clear();
	screen_show_string_on_center(0, TR_CP1256("می کنیدŒ", "Merchant Maxfilecount"));
	screen_show_string_on_center(1, TR_CP1256("تعداد فایل", "Merchant Maxfilecount"));
	screen_show_string_on_center(2, TR_CP1256("به حدنصاب", "Merchant Maxfilecount"));
	keyboard_wait_for_pressing_key();
}
void ui_show_menu_second(void) {
	////////    char szShamsi[9] = {0};
	////////    DateTime dtMiladi;
	////////    DateTime dtShamsi;
	////////    terminal_getDateTime(&dtMiladi);
	////////    dateTime_convertDateFromGregorianToPersian(&dtShamsi, &dtMiladi);
	////////    dateTime_convertDateToStringFormatYYMMDD(&dtShamsi, szShamsi);
	////////    char szTime[7] = {0};
	////////    //char szDate[10] = {0};
	////////    //screen_clear();
	////////    sprintf(szTime, "%2.2d:%2.2d", dtMiladi.Hour, dtMiladi.Minute);
	////////    displayShowTextFromRight(0, 0, szTime);
	////////    //displayShowTextFromRight(0,7,szShamsi);
	////////    ui_ShowTextWithAlignment(0, ALIGN_LEFT, szShamsi);
	////////    //screen_showStringOnCenter(1, TR_CP1256("تلاش مجدد", "Swipe Your Card"));
	////////    //screen_showStringOnCenter(2, TR_CP1256("لطفا کارت خود", "Swipe Your Card"));
	////////    //ui_ShowTextWithAlignment(3,ALIGN_RIGHT,fontManagement_utf8ToPaxPSRing(TR("کلید", "Key")));
}
bool ui_is_settlement(void) {
	//bool bRet;
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("مبلغ کل بستانکار", "Merchant Issettlement"));
	screen_show_string_on_center(2, TR_CP1256("تسویه حساب", "Merchant Issettlement"));
	if (keyboard_wait_for_pressing_key() == KBD_ENTER) {
		return true;
	}
	else {
		return false;
	}
}
char ui_show_menu_reversal(void) {
	screen_clear();
	screen_show_string_on_center(0, TR_CP1256("=منو  فهرست", "Reversal Bt"));
	screen_show_string_on_center(1, TR_CP1256("رسیده است", "Reversal Bt"));
	timer_create_delay(800);
	return keyboard_wait_for_pressing_key();
}
bool ui_get_peyment_count(char* sz_peyment_count) {
	char sz_temp[7] = { 0 };
	screen_clear();
	screen_show_string_on_center(0, TR_CP1256("میزان خرج کرد", "Customer Peyments Count"));
	screen_show_string_on_center(1, TR_CP1256("لطفا تعداد اقساط", "Customer Peyments Count"));
	if (ui_get_number(sz_temp, 2, 2, false, false, true, true)) {
		strncpy(sz_peyment_count, sz_temp, 2);
		return true;
	}
	else {
		return false;
	}
}
bool ui_change_merchant_tel_number(void) {
	char sz_data[20] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminal_config_get_main_merchant_phone_number());
	screen_clear();
	show_message_box(TR("نام پذیرنده", "Manager Merchant Phone"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 19, ln, false, false, false, false)) {
			terminal_config_set_main_merchant_phone_number(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_merchant_information_change_zip(void) {
	char sz_data[11] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminal_config_get_main_merchant_postal_code());
	screen_clear();
	show_message_box(TR("شماره تلفن پذیرنده", "Manager Merchant Postal Code"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 10, ln, false, false, false, false)) {
				terminal_config_set_main_merchant_postal_code(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_change_merchant_name(void) {
	char sz_data[33] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminal_config_get_main_merchant_name());
	fontManagement_arabic_convertStringToPaxPS(sz_data, -1, 1);
	screen_clear();
	show_message_box(TR("تنظیمات پذیرنده", "Manager Merchant Name"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_text_farsi(sz_data, 32, ln)) {
		fontManagement_arabic_convertStringToAscii(sz_data, -1, 1);
		terminal_config_set_main_merchant_name(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_change_merchant_address(void) {
	char sz_data[33] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminal_config_get_main_merchant_address());
	fontManagement_arabic_convertStringToPaxPS(sz_data, -1, 1);
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("کد پستی پذیرنده", "Manager Merchant Address"), NULL, UNKHOWN, NULL);
	if (ui_get_text_farsi(sz_data, 32, ln)) {
		fontManagement_arabic_convertStringToAscii(sz_data, -1, 1);
		terminal_config_set_main_merchant_address( sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_change_voucher_number(void) {
	char sz_data[9] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminal_config_get_charge_terminal_id());
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("شماره ترمینال", "Manager Terminal Voucher Terminal ID"), NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("شماره ترمینال", "Manager Terminal Voucher Terminal ID"));
	if (ui_get_number(sz_data, 8, ln, false, false, false, true)) {
				terminal_config_set_charge_terminal_id(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_change_merchant_number(void) {
	char sz_data[16] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminal_config_get_main_merchant_id());
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("شماره ترمینال وچر", "Manager Terminal Merchant ID"), NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 15, ln, false, false, false, true)) {
		
		terminal_config_set_main_merchant_id(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_change_vouch_merchant_number(void) {
	char sz_data[16] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminal_config_get_charge_merchant_id());
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("برای چاپ:", "Manager Terminal Voucher Merchant ID"), NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 15, ln, false, false, false, true)) {
				terminal_config_set_charge_merchant_id(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_change_terminal_number(void) {
	char sz_data[9] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminal_config_get_main_terminal_id());
	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("تنظیمات ترمینال", "Manager Terminal Terminal ID"), NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 8, ln, false, false, false, true)) {
		terminal_config_set_main_terminal_id(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_ente_wifi_pass(char * sz_data) {
	bool f_ret = false;
	memset(sz_data, 0, sizeof(sz_data));
	screen_color_gif_stop(0);
	screen_clear();
	show_message_box(TR("شورانگیز(رایتل)", "Connection WiFi Password"), NULL, NULL, UNKHOWN, NULL);
	f_ret = ui_get_text(sz_data, 16, 2, 1);
	return f_ret;
}
bool ui_change_connection_apn(void) {
	char sz_data[17] = { 0 };
	strcpy(sz_data, terminalConfig.netSetting.gprs.apn);
	screen_clear();
	show_message_box(TR("پورت محلی", "Manager Connection APN"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_text(sz_data, 16, 2, 1)) {
		if (strcmp(terminalConfig.netSetting.gprs.apn, sz_data) != 0) {
			strcpy(terminalConfig.netSetting.gprs.apn, sz_data);
			return true;
		}
	}
	return false;
}
bool ui_change_connection_ssl(void) {
	char c;
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;


	screen_clear();
	show_message_box(TR("ای پی ان", "Manager Connection SSL"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("ای پی ان", "Manager Connection SSL"));
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminal_config_get_ssl_status())
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminal_config_get_ssl_status())
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (!terminal_config_get_ssl_status()) {
				terminal_config_set_ssl_status(true);
				ssl_init();
			}
			return true;
		case KBD_KEY2:
			if (terminal_config_get_ssl_status()) {
				terminal_config_set_ssl_status(false);
				ssl_disconnect();
			}
			return true;


		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("ای پی ان", "Manager Connection SSL"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("ای پی ان", "Manager Connection SSL"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:

			if (line_select == 1) {
				if (!terminal_config_get_ssl_status()) {
					terminal_config_set_ssl_status(true);
					ssl_init();
				}
			}
			else if (line_select == 2) {
				if (terminal_config_get_ssl_status()) {
					terminal_config_set_ssl_status(false);
					ssl_disconnect();
				}
			}
			

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_change_show_transaction(const char* szTitleUtf8, int index) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;


	screen_clear();
	show_message_box(szTitleUtf8, NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, fontManagement_utf8ToPaxPSRing(id));
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig.menu_status[index])
		display_show_text(2, 0, buffer1);
	else
		display_show_text_hightlight(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig.menu_status[index])
		display_show_text_hightlight(3, 0, buffer2);
	else
		display_show_text(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.menu_status[index] = 0;
			return true;
		case KBD_KEY2:
			terminalConfig.menu_status[index] = 1;
			return true;


		case KBD_DOWN:
			screen_clear();
			show_message_box(szTitleUtf8, NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(szTitleUtf8, NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:

			if (line_select == 1) {
				terminalConfig.menu_status[index] = 0;
			}
			else if (line_select == 2) {
				terminalConfig.menu_status[index] = 1;
			}

			return true;


		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_change_two_line(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;


	screen_clear();

	screen_arabic_font_set_reverse_mode(1, 1);
	screen_show_string_on_center(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
	screen_arabic_font_set_reverse_mode(0, 0);

	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.two_line_status == 0)
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.two_line_status == 0)
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.two_line_status = 0;//off
			return true;
		case KBD_KEY2:
			terminalConfig.two_line_status = 1;//on
			return true;


		case KBD_DOWN:
			screen_clear();
			screen_arabic_font_set_reverse_mode(1, 1);
			screen_show_string_on_center(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
			screen_arabic_font_set_reverse_mode(0, 0);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			screen_arabic_font_set_reverse_mode(1, 1);
			screen_show_string_on_center(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
			screen_arabic_font_set_reverse_mode(0, 0);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				terminalConfig.two_line_status = 0;//off
			} else if (line_select == 2) {
				terminalConfig.two_line_status = 1;//on
			}

			return true;


		case KBD_CANCEL:
			return false;
		}
	}

	return false;
}
bool ui_change_receipt_sign(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;


	screen_clear();

	screen_arabic_font_set_reverse_mode(1, 1);
	screen_show_string_on_center(0, TR_CP1256("نوع پروتکل به", "Receipt Sign"));
	screen_arabic_font_set_reverse_mode(0, 0);

	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.receipt_sign_status == 0)
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.receipt_sign_status == 0)
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.receipt_sign_status = 0;//off
			return true;
		case KBD_KEY2:
			terminalConfig.receipt_sign_status = 1;//on
			return true;


		case KBD_DOWN:
			screen_clear();
			screen_arabic_font_set_reverse_mode(1, 1);
			screen_show_string_on_center(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
			screen_arabic_font_set_reverse_mode(0, 0);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			screen_arabic_font_set_reverse_mode(1, 1);
			screen_show_string_on_center(0, TR_CP1256("نوع ارتباطی نامشخص ", "Two Line Print Ref Trc"));
			screen_arabic_font_set_reverse_mode(0, 0);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:

			if (line_select == 1) {
				terminalConfig.receipt_sign_status = 0;//off
			}
			else if (line_select == 2) {
				terminalConfig.receipt_sign_status = 1;//on
			}

			return true;


		case KBD_CANCEL:
			return false;
		}
	}

	return false;
}
bool ui_change_keyboard_beep(void) {
	char c;
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	screen_clear();
	show_message_box(TR("غیرفعال شود", "Kb Beep On Off"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminal_config_get_key_beep_status() == false)
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminal_config_get_key_beep_status() == false)
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminal_config_set_key_beep_status(false);//off
			keyboard_set_key_beep_status(terminal_config_get_key_beep_status());
			return true;
		case KBD_KEY2:
			terminal_config_set_key_beep_status(true);//on
			keyboard_set_key_beep_status(terminal_config_get_key_beep_status());
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("غیرفعال شود", "Kb Beep On Off"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("غیرفعال شود", "Kb Beep On Off"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				terminal_config_set_key_beep_status(false);//off
				keyboard_set_key_beep_status(terminal_config_get_key_beep_status());
			}
			else if (line_select == 2) {
				terminal_config_set_key_beep_status(true);//on
				keyboard_set_key_beep_status(terminal_config_get_key_beep_status());
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_change_sleep(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	screen_clear();
	show_message_box(TR("سایر", "Sleep On Off"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.sleep_status == 0)
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.sleep_status == 0)
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.sleep_status = false;//off
			return true;
		case KBD_KEY2:
			terminalConfig.sleep_status = true;//on
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("سایر", "Sleep On Off"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("سایر", "Sleep On Off"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				terminalConfig.sleep_status = false;//off
			}
			else if (line_select == 2) {
				terminalConfig.sleep_status = true;//on
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_auto_change_connection(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;


	if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS)
		RouteSetDefault(GPRS_ROUTE_NUM);

	if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI)
		RouteSetDefault(WIFI_ROUTE_NUM);

	screen_clear();
	show_message_box(TR("تغییر ارتباطی خودکار", "Auto Chng Cnn On Off"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminal_config_get_auto_change_connection_type_status() == false)
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminal_config_get_auto_change_connection_type_status()== false)
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminal_config_set_auto_change_connection_type_status(false);
			return true;
		case KBD_KEY2:
			terminal_config_set_auto_change_connection_type_status(true);
			return true;


		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("تغییر ارتباطی خودکار", "Auto Chng Cnn On Off"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("تغییر ارتباطی خودکار", "Auto Chng Cnn On Off"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:

			if (line_select == 1) {
				terminal_config_set_auto_change_connection_type_status(false);
			}
			else if (line_select == 2) {
				terminal_config_set_auto_change_connection_type_status(true);
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_change_print_current_shift(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	if (terminal_config_get_shift_status() == false) {
		ui_show_shift_not_active();
		screen_clear();
		return false;

	}

	screen_clear();
	show_message_box(TR("چاپ شماره شیفت جاری", "Print Currentshift Short"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("پس از رسید", "Turn On"));//sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminal_config_get_shift_printing_status()==true)
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("روشن شود", "Turn Off"));//sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminal_config_get_shift_printing_status()==true)
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminal_config_set_shift_printing_status(true);//Enable
			return true;
		case KBD_KEY2:
			terminal_config_set_shift_printing_status(false);//Disable
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("چاپ شماره شیفت جاری", "Print Currentshift Short"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("چاپ شماره شیفت جاری", "Print Currentshift Short"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:

			if (line_select == 1) {
				terminal_config_set_shift_printing_status(true);//Enable
			}
			else if (line_select == 2) {
				terminal_config_set_shift_printing_status(false);//Disable
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_change_connection_local_port(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	sprintf(sz_data, "%d", terminalConfig.netSetting.gprs.localPort);
	screen_clear();
	show_message_box(TR("پورت سرور", "Manager Connection Local Port"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("پورت سرور", "Manager Connection Local Port"));
	if (ui_get_number(sz_data, 16, ln, false, false, false, true)) {
		terminalConfig.netSetting.gprs.localPort = (short)atoi(sz_data);
		return true;
	}
	else {
		return false;
	}
}

bool ui_change_connection_wifi_local_port(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	sprintf(sz_data, "%d", terminalConfig.netSetting.wifi.localPort);
	screen_clear();
	show_message_box(TR("پورت سرور", "Manager Connection Local Port"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("پورت سرور", "Manager Connection Local Port"));
	if (ui_get_number(sz_data, 16, ln, false, false, false, true)) {
		terminalConfig.netSetting.wifi.localPort = (short)atoi(sz_data);
		return true;
	}
	else {
		return false;
	}
}

#define _UP_CHAR(c) (('a' <= (c) && (c) <= 'z') ? ((c) - 32) : (c))

bool ui_get_text(char* buffer, int n_max_length, int n_line, int bShiftOn) {
	//const char cAlphas[][22] = { "0_@:+-*!#%$^&~?(),\/ ", "1Qqz.", "2abc", "3def", "4ghi", "5jkl", "6mno", "7prs", "8tuv", "9wxy" };
	const char c_alphas[][22] = { "0_@:+-*!#%$^&~?(),\\/ ", "1Qqz.", "2abc", "3def", "4ghi", "5jkl", "6mno", "7prs", "8tuv", "9wxy" };
	const char c_alpha_lens[] = { 21, 5, 4, 4, 4, 4, 4, 4, 4, 4 };
	int n_length = strlen(buffer);
	uchar c;
	unsigned char c_last = -1;
	int idx = 0;
	int c_index;
	int bShift_On = bShiftOn;

	ScrFontSet(0x40);
	(void)ui_get_number_new_legacy_unused;
	if (n_length > n_max_length)
		return 0;

	keyboard_clear_buffer();
	timer_start(&menuTimer);

	switch (screen_is_color()) {
	case true:
		screen_color_clear_line((n_line * 2) - 1, (n_line * 2) + 2);
		CLcdTextOut(8 * screen_get_character_width() + 15, n_line* screen_get_row_height(), buffer);
		break;
	case false:
		break;
	}


	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			c_index = c - KBD_KEY0;
			if (c == c_last &&
				pal_timer_remaining_ticks(0) > 0) { // twice pressed
				idx = (++idx%c_alpha_lens[c_index]);

				buffer[n_length - 1] = bShift_On ? _UP_CHAR(c_alphas[c_index][idx]) : c_alphas[c_index][idx];

				pal_timer_set(0, 500 MILISECONDS);
			}
			else {
				if (n_length < n_max_length) {
					idx = 0;
					buffer[n_length] = bShift_On ? _UP_CHAR(c_alphas[c_index][idx]) : c_alphas[c_index][idx];
					buffer[n_length + 1] = '\0';

					n_length++;
					pal_timer_set(0, 500 MILISECONDS);
				}
			}
			c_last = c;
			break;
		case KBD_CLEAR:
			if (n_length > 0) {
				buffer[n_length - 1] = '\0';
				n_length--;
				c_last = -1;
			}
			break;
		case KEYALPHA:
			bShift_On = (bShift_On ? 0 : 1);
			break;
		case KBD_FUNC:
			if (n_length < n_max_length) {
				buffer[n_length] = '%';
				n_length++;
			}
			else
				buffer[n_length + 1] = '\0';
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			return true;
		}
		/*if(deviceModel == DEVICE_MODEL_S910_COLOR)
		{
			screen_showStringOnCenter(2 , buffer);
		}
		else*/
		{
			screen_color_clear_line((n_line * 2) - 1, (n_line * 2) + 2);
			CLcdTextOut((8 * screen_get_character_width()) + 15, n_line* screen_get_row_height(), buffer);
		}

	}
	return false;
}

bool ui_get_text_farsi(char* buffer, int n_max_length, int n_line) {
	const char c_alphas[][7] = {
		TR_CP1256("0 ، ؛ ؟", "0 , ; ?"),
	TR_CP1256("1 ج چ ح خ", "1 J H Kh"),
	TR_CP1256("2 ب پ ت ث", "2 B P T"),
	TR_CP1256("3 آ ا ئ", "3 A"),
	TR_CP1256("4 ط ظ ع غ", "4 T Z E"),
	TR_CP1256("5 س ش ص ض", "5 S Sh"),
	TR_CP1256("6 د ذ ر ز ژ", "6 D R Z"),
	TR_CP1256("7 و ه ی", "7 V H Y"),
	TR_CP1256("8 ل م ن", "8 L M N"),
	TR_CP1256("9 ف ق ک گ", "9 F Q K G")
	};
	const char c_alpha_lens[] = { 5, 5, 5, 4, 5, 5, 6, 4, 4, 5 };
	int n_length = strlen(buffer);
	uchar c, c_last = -1;
	int idx = 0;
	int c_index;

	if (n_length > n_max_length)
		return 0;

	keyboard_clear_buffer();
	timer_start(&menuTimer);

	screen_clear_line(n_line);
	display_show_text(n_line, 0, buffer);

	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY0:
		case KBD_KEY1:
		case KBD_KEY2:
		case KBD_KEY3:
		case KBD_KEY4:
		case KBD_KEY5:
		case KBD_KEY6:
		case KBD_KEY7:
		case KBD_KEY8:
		case KBD_KEY9:
			c_index = c - KBD_KEY0;
			if (c == c_last &&
				pal_timer_remaining_ticks(0) > 0) { // twice pressed
				idx = (++idx%c_alpha_lens[c_index]);

				buffer[n_length - 1] = c_alphas[c_index][idx];

				pal_timer_set(0, 500 MILISECONDS);
			}
			else {
				if (n_length < n_max_length) {
					idx = 0;
					buffer[n_length] = c_alphas[c_index][idx];
					buffer[n_length + 1] = '\0';

					n_length++;
					pal_timer_set(0, 500 MILISECONDS);
				}
			}
			c_last = c;
			break;
		case KBD_CLEAR:
			if (n_length > 0) {
				buffer[n_length - 1] = '\0';
				n_length--;
				c_last = -1;
			}
			break;
		case KBD_CANCEL:
			return false;
		case KBD_ENTER:
			return true;
		}
		screen_clear_line(n_line);
		display_show_text(n_line, 0, buffer);
	}
	return false;
}

void ui_show_transaction_successfull() {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("صادرکننده", "Transaction Successful"));
}
void ui_show_transaction_un_successfull() {
	screen_clear();
	screen_show_string_on_center(1, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
}

bool ui_show_balance(const Transaction* transaction) {
	LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 1");
	bool result = false;
	switch (transaction->c_iso_msg_type) {
	case isoBalanceInquiry:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	{
		LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 2");
		char buffer[64] = { 0 };
		char buff2[64] = { 0 };
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_clear();
		//----------------------------------------------title----------------------------------------------------------------------
		if (transaction->c_iso_msg_type == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 3");
			show_message_box(TR("سوخت", "Show Balance Volum"), NULL, NULL, UNKHOWN, NULL);
		}
		else if (transaction->c_iso_msg_type == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 4");
			//showMessageBox(TR("استعلام خرید", "Customer Oil Estelam"), NULL, NULL, UNKHOWN, NULL);
			show_message_box(TR("حذف تراکنش ها می باشد", "Customer Estelam"), NULL, NULL, UNKHOWN, NULL);
		}
		else {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 5");
			show_message_box(TR("ش.خرید", "Show Balance Rial"), NULL, NULL, UNKHOWN, NULL);
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		switch (screen_is_color()) {
		case true:
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 6");
			bmp_draw_bg_image(0, 0, "Question.jpg");
			break;
		case false:
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 7");
			screen_arabic_font_set_reverse_mode(1, 1);
			screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
			dmg_show_image(Question_Image, 0, 0, 0, 0);
			screen_arabic_font_set_reverse_mode(0, 0);
			if (transaction->c_iso_msg_type == isoSale) {
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 8");
				screen_show_string_on_center(1, TR_CP1256("سوخت", "Show Balance Volum"));
			}
			else if (transaction->c_iso_msg_type == isoSale) {
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 9");
				char sz_text[32] = { 0 }; strcpy(sz_text, TR_CP1256("خرید موفق", "Purchase Successful"));
				/* already CP1256 */
				screen_show_string_on_center(1, sz_text);
			}
			else {
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 10");
				screen_show_string_on_center(1, TR_CP1256("ش.خرید", "Show Balance Rial"));
			}
			break;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		const char* p = transaction->balance;
		while (*p == '0') {
			p++;
		}
		strcpy(buffer, *p ? p : "0");

		if (transaction->c_iso_msg_type == isoBalanceInquiry || transaction->c_iso_msg_type == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 11");
			common_thousands_group(buffer, buff2);
		}
		else if (transaction->c_iso_msg_type == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 12");
			strcpy(buff2, buffer);
		}


		if (transaction->c_iso_msg_type == isoSale) {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 13");
			const char* oilType = NULL;
			char sz_text[128] = { 0 };
			char sz_temp[20] = { 0 };

					LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 14");
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(sz_text, "\x20\x20");
					strcat(sz_text, sz_temp);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
					LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 15");
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else {//Oil
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 16");
				strcat(sz_text, "\x20");
				strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(sz_text, "\x20\x20");
			strcat(sz_text, fontManagement_utf8ToPaxPSRing(oilType));

				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 17");
				screen_show_string_on_center(1, sz_text); //not suitable for  DEVICE_MODEL_S90_MONO DEVICE_MODEL_S80_MONO and DEVICE_MODEL_OTHERS
			}
			else {
				LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 18");
				screen_show_string_on_center(2, sz_text);
			}
		}
		else {
			LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 19");
			screen_show_string_on_center(2, buff2);
		}
		//-------------------------------------------------------------------------------------------------------------------------
		screen_show_string_on_center(3, TR_CP1256("موجودی (ریال):", "Show Want To Print"));
		//-------------------------------------------------------------------------------------------------------------------------
		result = ui_get_confirm_from_user(30 SECONDS);
	}
	break;
	default:
		break;
	}
	//this function must be return true based on management politics, that is why result has no usage	
	LOG_DBG(LOG_MOD_CUSTOMER, "ui_ShowBalance() 20, result: %hhd", result);
	return result;// (result = true);
}


#include "pal/sdk/arabic_farsi_api.h"
void ui_show_about() {
	if (font_special_device_model()) {
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
	}
	else {
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
	}
	char* s[] = { TR_CP1256("نرم افزار پوز دستگاه D210", "D210 POS Software"),
				 TR_CP1256("نسخه نرم افزار: 2.0 تولید: 1397", "Software Version: 2.0 Build: 1397"),
				 "",
				 TR_CP1256("پایانه:", "Terminal:"),
				 TR_CP1256("پذیرنده:", "Merchant:"),
				 TR_CP1256("سریال:", "Serial:"),
				 TR_CP1256("کارتخوان:", "Reader:")
	};


	char sn[32] = { 0 };
	char buffer[128];
	char title[128] = { 0 };
	char _verbuff[/*16*/20] = {0};
	char _temp_ver[16] = { 0 };

#ifdef _TEST_NEW_OS

	strcpy(_verbuff, VERSION_GENERAL);
	strcat(_verbuff, ", ");
	strcat(_verbuff, VERSION_APN);

		
	_str_rev(_verbuff, _verbuff);
	snprintf(_temp_ver, sizeof(_temp_ver), "%s %s", TR_CP1256("نسخه نرم افزار :", "Software Version :"), _verbuff);
#else
#ifdef _PARMISS
	strcpy(_temp_ver, TR_CP1256("نسخه نرم افزار: 2.0", "Software Version: 2.0"));
#else
	strcpy(_temp_ver, TR_CP1256("نسخه نرم افزار: 1.9", "Software Version: 1.9"));
#endif
#endif

	screen_clear();
	switch (screen_is_color()) {
	case true:
	{
		char tmp[32 + 1] = { 0 };
		{//Header (Merchant_Name)
			if (strlen(terminal_config_get_main_merchant_name()) > 30) {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
				memcpy(tmp, terminal_config_get_main_merchant_name(), strlen(terminal_config_get_main_merchant_name()));
				memset(title, 0, sizeof(title));
				strncpy(title, "...", 3);
				strncat(title, &tmp[strlen(terminal_config_get_main_merchant_name()) - 30], 30);
				fontManagement_arabic_convertStringToPaxPS(title, -1, 1);
				screen_arabic_font_set_reverse_mode(1, 1);
				screen_show_string_on_center(0, title);
				screen_arabic_font_set_reverse_mode(0, 1);
			}
			else if (strlen(terminal_config_get_main_merchant_name()) == 0){
				strcpy(title, " ");
				screen_arabic_font_set_reverse_mode(1, 1);
				screen_show_string_on_center(0, title);
				screen_arabic_font_set_reverse_mode(0, 1);
			}
			else {
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
				strncpy(title, terminal_config_get_main_merchant_name(), strlen(terminal_config_get_main_merchant_name()));
				fontManagement_arabic_convertStringToPaxPS(title, -1, 1);
				screen_arabic_font_set_reverse_mode(1, 1);
				screen_show_string_on_center(0, title);
				screen_arabic_font_set_reverse_mode(0, 1);
			}
		}

		{
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_12_DOTS_HEIGHT));
			strcpy(buffer, s[3]);
			/* already CP1256 */
			strcat(buffer, terminal_config_get_main_terminal_id());
			display_show_text(1, 0, buffer);
		}

		{
			strcpy(buffer, s[4]);
			/* already CP1256 */
			strcat(buffer, terminal_config_get_main_merchant_id());
			display_show_text(2, 0, buffer);
		}

		//{
		//	if (strlen(terminalConfig_getPosId()) != 0) {
		//		strcpy(buffer, s[6]);
		//		/* already CP1256 */
		//		strcat(buffer, terminalConfig_getPosId());
		//		displayShowText(3, 0, buffer);
		//	}
		//}

		{
			fontManagement_arabic_convertStringToPaxPS(_temp_ver, -1, 1);
			display_show_text(3, 0, _temp_ver);
		}

		{
			pal_system_read_sn((uchar*)sn);
			memset(buffer, 0x00, sizeof(buffer));
			strcpy(buffer, "Serial:");
			strcat(buffer, sn);
			ScrGotoxy(0, 8);
			ScrFontSet(0);
			Lcdprintf(buffer);
		}

	
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
	}
		break;
	case false:
//fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));
		if (font_special_device_model()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
	
		///* already CP1256 */
		//screen_arabicFont_setReverseMode(1, 1);
		//screen_showStringOnCenter(0, buffer);
		//screen_arabicFont_setReverseMode(0, 1);
		if (strlen(terminal_config_get_main_merchant_name()) == 0) {
			strcpy(title, " ");
			screen_arabic_font_set_reverse_mode(1, 1);
			screen_show_string_on_center(0, title);
			screen_arabic_font_set_reverse_mode(0, 1);

		}
		else {
			strcpy(buffer, s[2]);
			/* already CP1256 */
			strcpy(title, terminal_config_get_main_merchant_name());
			fontManagement_arabic_convertStringToPaxPS(title, -1, 1);
			strcat(buffer, title);
			screen_arabic_font_set_reverse_mode(1, 1);
			screen_show_string_on_center(0, buffer);
			screen_arabic_font_set_reverse_mode(0, 1);
		}
		strcpy(buffer, s[3]);
		/* already CP1256 */
		strcat(buffer, terminal_config_get_main_terminal_id());
		display_show_text(1, 0, buffer);		
		
		//if (strlen(terminalConfig_getPosId()) != 0) {
		//	strcpy(buffer, s[6]);
		//	/* already CP1256 */
		//	strcat(buffer, terminalConfig_getPosId());
		//	displayShowText(2, 0, buffer);
		//}
	
	
		{
			fontManagement_arabic_convertStringToPaxPS(_temp_ver, -1, 1);
			display_show_text(2, 0, _temp_ver);
		}

		pal_system_read_sn((unsigned char*)sn);
		memset(buffer, 0x00, sizeof(buffer));
		strcpy(buffer, "Serial:");
		strcat(buffer, sn);
		ScrGotoxy(0, 6);
		ScrFontSet(0);
		Lcdprintf(buffer);


		if (font_special_device_model()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}
		break;
	}

	//keyboard_waitForPressingKey();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			return;
		case KBD_CANCEL:
			return;
		}
		timer_create_delay(100);
	}
}

bool ui_show_change_active_sim() {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	screen_clear();
	display_show_text(1, 0, TR_CP1256("مبلغ بیش از حد مجاز", "Select Active SIM"));

	sprintf(buffer1, "%d - %s", 1, TR_CP1256("سیمکارت فعال", "SIM Card"));
	if (terminalConfig.netSetting.simcard_status == 1)
		display_show_text(2, 0, buffer1);
	else
		display_show_text_hightlight(2, 0, buffer1);


	sprintf(buffer2, "%d - %s", 2, TR_CP1256("سیمکارت اول", "SIM Card"));
	if (terminalConfig.netSetting.simcard_status == 1)
		display_show_text_hightlight(3, 0, buffer2);
	else
		display_show_text(3, 0, buffer2);


	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (terminalConfig.netSetting.simcard_status == 1) {
				terminalConfig.netSetting.simcard_status = 0;
				return true;
			}
			return false;
		case KBD_KEY2:
			if (terminalConfig.netSetting.simcard_status == 0) {
				terminalConfig.netSetting.simcard_status = 1;
				return true;
			}
			return false;


		case KBD_DOWN:
			screen_clear();
			display_show_text(1, 0, TR_CP1256("مبلغ بیش از حد مجاز", "Select Active SIM"));

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			display_show_text(1, 0, TR_CP1256("مبلغ بیش از حد مجاز", "Select Active SIM"));

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:

			if (line_select == 1) {
				if (terminalConfig.netSetting.simcard_status == 1) {
					terminalConfig.netSetting.simcard_status = 0;
				}
			}
			else if (line_select == 2) {
				if (terminalConfig.netSetting.simcard_status == 0) {
					terminalConfig.netSetting.simcard_status = 1;
				}
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

void ui_show_no_sim_card() {
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 3, TR("سیمکارت دوم", "Error No SIM Card"), TR("سیمکارت وجود ندارد", "Error No SIM Card"), TR("سیمکارت را وارد کنید یا", "Error No SIM Card"));
}

#include "pal/sdk/arabic_farsi_api.h"

//This function has been defined by Moslehi
bool ui_display_string(const char* ids_string) {
	keyboard_clear_buffer();
	screen_clear();
	if (ids_string != -1) 
		screen_show_string_on_center(0, fontManagement_utf8ToPaxPSRing(ids_string));
	//screen_clear();
	return true;
}
bool ui_show_dialog_internal(int n_dlg_type, const char* szLine0, const char* szLine1, const char* szLine2, const char* szLine3, const char* szLine4) {
	keyboard_clear_buffer();
	screen_clear();
	if (szLine0 && szLine0[0] != '') screen_show_string_on_center(0, TR_CP1256(szLine0, szLine0));
	if (szLine1 && szLine1[0] != '') screen_show_string_on_center(1, TR_CP1256(szLine1, szLine1));
	if (szLine2 && szLine2[0] != '') screen_show_string_on_center(2, TR_CP1256(szLine2, szLine2));
	if (szLine3 && szLine3[0] != '') screen_show_string_on_center(3, TR_CP1256(szLine3, szLine3));
	if (szLine4 && szLine4[0] != '') screen_show_string_on_center(4, TR_CP1256(szLine4, szLine4));
	//===============================================================================================
	switch (n_dlg_type) {
	case DIALOG_SHOW_NO_SLEEP:
		return true;

	case DIALOG_SHOW_SLEEP:
		timer_create_delay(500);
		return true;
	case DIALOG_PLS_WAIT:
		timer_create_delay(15000);
		return true;
	case DIALOG_SHOW_ANY_KEY:
		for (timer_start(&menuTimer); !timer_is_timed_out(&menuTimer); timer_create_delay(100)) {
			if (keyboard_get_key()) {
				break;
			}
		}
		return true;
	default:
		break;
	}
	
	//if (nDlgType == DIALOG_SHOW_NO_SLEEP) {
	//	return true;
	//}
	//if (nDlgType == DIALOG_SHOW_SLEEP) {
	//	timer_createDelay(500);
	//	return true;
	//}
	//if (nDlgType == DIALOG_PLS_WAIT) {
	//	timer_createDelay(15000);
	//	return true;
	//}
	//if (nDlgType == DIALOG_SHOW_ANY_KEY) {
	//	timer_start(&menuTimer);
	//	while (!timer_isTimedOut(&menuTimer)) {
	//		if (keyboard_getKey()) {
	//			break;
	//		}
	//		timer_createDelay(100);
	//	}
	//	return true;
	//}
	
	//===============================================================================================
	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
	{
		uint8_t yes[8];
		uint8_t no[8];
		uint8_t buffer[256];

		int32_t n_yes;
		int32_t n_no;
		int32_t n_space;

		int32_t n_width = 0;
		int32_t n_height;

		int32_t n_spaces = 0;

		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);

		strcpy(yes, TR_CP1256("بله", "Yes"));
		strcpy(no, TR_CP1256("خیر", "No"));

		fontManagement_arabic_convertStringToPaxPS(yes, -1, 1);
		fontManagement_arabic_convertStringToPaxPS(no, -1, 1);

		n_yes = screen_arabic_font_get_string_width((uint8_t*)yes);
		n_no = screen_arabic_font_get_string_width((uint8_t*)no);
		n_space = screen_arabic_font_get_string_width((uint8_t*)"\x20");


		switch (screen_is_color()) {
		case true:
			n_width = 300;
			break;
		case false:
			ScrGetLcdSize(&n_width, &n_height);
			break;
		}

		strcpy(buffer, yes);
		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			strcat(buffer, "\x20");
			n_spaces++;
		}

		strcat(buffer, no);

		switch (screen_is_color()) {
		case true:
			screen_show_string_on_center(4, buffer);
			break;
		case false:
			screen_show_string_on_center(3, buffer);
			break;
		}
	}
	break;
	}
	//===============================================================================================
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			screen_clear();
			return true;

		case KBD_CANCEL:
			screen_clear();
			return false;

		}
		timer_create_delay(100);
	}
	screen_clear();
	
	return (n_dlg_type == DIALOG_OK_CANCEL);
}
bool ui_show_dialog(int n_dlg_type, int n_args, ...) {
	const char* args[5] = { NULL, NULL, NULL, NULL, NULL };
	{
		va_list vl;
		int i;
		va_start(vl, n_args);
		if (n_args > 5) {
			va_end(vl);
			return false;
		}
		if (n_args == 5) {
			for (i = 0; i < n_args; i++) {
				args[i] = va_arg(vl, const char*);
			}
		}
		else {
			for (i = 0; i < n_args; i++) {
				args[i + 1] = va_arg(vl, const char*);
			}
		}
		va_end(vl);
	}
	return ui_show_dialog_internal(n_dlg_type, args[0], args[1], args[2], args[3], args[4]);
}
//=================================================================================================================
bool ui_merhant_qr_change_mobile_numbers(int index) {
	char sz_data[12] = { 0 };
	char* p = (index == 1 ? terminalConfig.qr.mobile_number1 : terminalConfig.qr.mobile_number2);
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, p);
	screen_clear();
	show_message_box(index == 1 ? TR("تنظیمات شماره موبایل", "Merchant Qr Settings Mobilenumbers Settings Mobilenumber") : TR("شماره موبایل اول", "Merchant Qr Settings Mobilenumbers Settings Mobilenumber"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 11, ln, 0x02, false, false, false)) {
		strcpy(p, sz_data);
		return true;
	}
	else
		return false;
}
//=================================================================================================================
bool ui_merhant_qr_change_receipt_kind(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;


	screen_clear();
	show_message_box(TR("تولید شماره فاکتور", "Merchant Qr Settings Receiptgeneration Settings Smallcaption"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("تولید فاکتور", "Merchant Qr Settings Receiptgeneration Settings Auto"));
	if (0)
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("بصورت اتومات", "Merchant Qr Settings Receiptgeneration Settings Manual"));
	if (0)
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			return true;
		case KBD_KEY2:
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("تولید شماره فاکتور", "Merchant Qr Settings Receiptgeneration Settings Smallcaption"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("تولید شماره فاکتور", "Merchant Qr Settings Receiptgeneration Settings Smallcaption"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:
			if (line_select == 1) {
			}
			else if (line_select == 2) {
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
//=================================================================================================================
bool ui_customer_qr_change_mobile_numbers(int index, char *_mobile_number) {
	char sz_data[12] = { 0 };

	char* p = (index == 1 ? terminalConfig.qr.mobile_number1 : terminalConfig.qr.mobile_number2);

	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, p);
	if (strlen(sz_data) == 0)
		strcpy(sz_data, "0");
	screen_clear();
	show_message_box(index == 1 ? TR("تنظیمات شماره موبایل", "Merchant Qr Settings Mobilenumbers Settings Mobilenumber") : TR("شماره موبایل اول", "Merchant Qr Settings Mobilenumbers Settings Mobilenumber"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 11, ln, 0x02, false, false, false)) {
		strcpy(_mobile_number, sz_data);
		return true;
	}
	else
		return false;
}
//=================================================================================================================
bool ui_customer_qr_get_invoice_number(char *_invoice_number) {
	char sz_data[17] = { 0 };
	char* p = _invoice_number;
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, p);
	screen_clear();
	show_message_box(TR("بصورت دستی", "Customer Qr Invoicenumber"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 16, ln, 0x02, false, false, true)) {
		strcpy(p, sz_data);
		return true;
	}
	else
		return false;
}
//=================================================================================================================
//=============================================================================================================
//=============================================================================================================

bool ui_net_setting_hdlc_change_tel_number(int index) {
	char sz_data[17] = { 0 };
	char* p = (index == 1 ? terminalConfig.netSetting.hdlc.telephone_number1 : terminalConfig.netSetting.hdlc.telephone_number2);
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, p);
	screen_clear();
	show_message_box(index == 1 ? TR("تغییر یافت", "Manager Connection Dialup Phone Number") : TR("شماره تلفن 1", "Manager Connection Dialup Phone Number"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, fontManagement_utf8ToPaxPSRing(index == 1 ? TR("تغییر یافت", "Manager Connection Dialup Phone Number") : TR("شماره تلفن 1", "Manager Connection Dialup Phone Number")));
	if (ui_get_number(sz_data, 16, ln, 0x02, false, false, false)) {
		strcpy(p, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_net_setting_hdlc_change_nii() {
	char sz_data[9] = { 0 };
	int n_dst = terminalConfig.netSetting.hdlc.nii[1] * 256 + terminalConfig.netSetting.hdlc.nii[2];
	int n_src = terminalConfig.netSetting.hdlc.nii[3] * 256 + terminalConfig.netSetting.hdlc.nii[4];
	int ln = (screen_is_color() == true) ? 3 : 2;

	sprintf(sz_data, "%04d%04d", n_dst, n_src);
	screen_clear();
	show_message_box(TR("شماره تلفن 2", "Manager Connection Dialup NII"), NULL, NULL, UNKHOWN, NULL);

	while (1) {
		if (ui_get_number(sz_data, 8, ln, false, false, false, true)) {
			char s[5];
			memset(s, 0, 5);
			if (strlen(sz_data) != 8) {
				continue;
			}
			strncpy(s, sz_data, 4);
			n_dst = atoi(s);
			strncpy(s, sz_data + 4, 4);
			n_src = atoi(s);

			terminalConfig.netSetting.hdlc.nii[1] = n_dst / 256;
			terminalConfig.netSetting.hdlc.nii[2] = n_dst % 256;
			terminalConfig.netSetting.hdlc.nii[3] = n_src / 256;
			terminalConfig.netSetting.hdlc.nii[4] = n_src % 256;
			return true;
		}
		else {
			return false;
		}
	}
}
bool ui_net_setting_hdlc_change_tone() {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;


	screen_clear();
	show_message_box(TR("IIN", "Manager Connection Dialup Tone"), NULL, NULL, UNKHOWN, NULL);

	sprintf(buffer1, "%d - %s", 1, TR_CP1256("الگوی زیرشبکه", "Dialup Tone"));
	if (!terminalConfig.netSetting.hdlc.tone_status)
		display_show_text(2, 0, buffer1);
	else
		display_show_text_hightlight(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("تون", "Dialup Pulse"));
	if (!terminalConfig.netSetting.hdlc.tone_status)
		display_show_text_hightlight(3, 0, buffer2);
	else
		display_show_text(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (!terminalConfig.netSetting.hdlc.tone_status) {
				terminalConfig.netSetting.hdlc.tone_status = true;
			}
			return true;
		case KBD_KEY2:
			if (terminalConfig.netSetting.hdlc.tone_status) {
				terminalConfig.netSetting.hdlc.tone_status = false;
			}
			return true;


		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("IIN", "Manager Connection Dialup Tone"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("IIN", "Manager Connection Dialup Tone"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				if (!terminalConfig.netSetting.hdlc.tone_status) {
					terminalConfig.netSetting.hdlc.tone_status = true;
				}
			}
			else if (line_select == 2) {
				if (terminalConfig.netSetting.hdlc.tone_status) {
					terminalConfig.netSetting.hdlc.tone_status = false;
				}
			}

			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_net_setting_hdlc_change_baudrate(void) {
	//char buffer[32] = {0};
	char c;
	char* Baudrates[] = { "1200", "2400", "9600", "14400" };
	//int i;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	char buffer3[32] = { 0 };
	int line_select = 0;
	int i = 0;



	screen_clear();
	//showMessageBox(TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), NULL, NULL, UNKHOWN, NULL);
	screen_show_string_on_center(0, TR_CP1256("مهلت برگشت خریدتمام شده", "Set Baud Rate"));
	//displayShowText(0, 0, TR_CP1256("مهلت برگشت خریدتمام شده", "Set Baud Rate"));


	/*
	for (i = 0; i < 3; i++) {
	sprintf(buffer, "%d - %s", i + 1, Baudrates[i]);
	if (i == terminalConfig.hdlc.baudrate) {
	displayShowTextHightlight(i + 1, 0, buffer);
	} else {
	displayShowText(i + 1, 0, buffer);
	}
	}

	keyboard_clearBuffer();
	timer_start(&menuTimer);
	while (!timer_isTimedOut(&menuTimer)) {
	if (!(c = keyboard_getKey())) {
	timer_createDelay(100);
	continue;
	}

	switch (c) {
	case KBD_KEY1:
	case KBD_KEY2:
	case KBD_KEY3:
	//			case KBD_KEY4:
	if (c - KBD_KEY1 == terminalConfig.hdlc.baudrate)
	return false;
	terminalConfig.hdlc.baudrate = c - KBD_KEY1;
	return true;
	case KBD_CANCEL:
	return false;
	}
	}

	*/




	sprintf(buffer1, " %d - %s", 1, Baudrates[0]);
	if (terminalConfig.netSetting.hdlc.baudrate == 0x00) {
		display_show_text_hightlight(1, 0, buffer1);
		line_select = 1;
	}
	else
		display_show_text(1, 0, buffer1);

	sprintf(buffer2, " %d - %s", 2, Baudrates[1]);
	if (terminalConfig.netSetting.hdlc.baudrate == 0x01) {
		display_show_text_hightlight(2, 0, buffer2);
		line_select = 2;
	}
	else
		display_show_text(2, 0, buffer2);

	sprintf(buffer3, "%d - %s", 3, Baudrates[2]);
	if (terminalConfig.netSetting.hdlc.baudrate == 0x02) {
		display_show_text_hightlight(3, 0, buffer3);
		line_select = 3;
	}
	else
		display_show_text(3, 0, buffer3);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.netSetting.hdlc.baudrate = 0x00;
			return true;
		case KBD_KEY2:
			terminalConfig.netSetting.hdlc.baudrate = 0x01;
			return true;
		case KBD_KEY3:
			terminalConfig.netSetting.hdlc.baudrate = 0x02;
			return true;


		case KBD_DOWN:
			screen_clear();
			//showMessageBox(TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), NULL, NULL, UNKHOWN, NULL);
			screen_show_string_on_center(0, TR_CP1256("مهلت برگشت خریدتمام شده", "Set Baud Rate"));

			if (line_select == 1) {
				display_show_text(1, 0, buffer1);
				display_show_text_hightlight(2, 0, buffer2);
				display_show_text(3, 0, buffer3);
				line_select = 2;
			}
			else if (line_select == 2) {
				display_show_text(1, 0, buffer1);
				display_show_text(2, 0, buffer2);
				display_show_text_hightlight(3, 0, buffer3);
				line_select = 3;
			}
			else if (line_select == 3) {
				display_show_text(1, 0, buffer1);
				display_show_text(2, 0, buffer2);
				display_show_text_hightlight(3,0, buffer3);
			}
			break;

		case KBD_UP:
			screen_clear();
		//	showMessageBox(TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), NULL, NULL, UNKHOWN, NULL);
			screen_show_string_on_center(0, TR_CP1256("مهلت برگشت خریدتمام شده", "Set Baud Rate"));

			if (line_select == 1) {
				display_show_text_hightlight(1, 0, buffer1);
				display_show_text(2, 0, buffer2);
				display_show_text(3, 0, buffer3);
			}
			else if (line_select == 2) {
				display_show_text_hightlight(1, 0, buffer1);
				display_show_text(2, 0, buffer2);
				display_show_text(3, 0, buffer3);
				line_select = 1;
			}
			else if (line_select == 3) {
				display_show_text(1, 0, buffer1);
				display_show_text_hightlight(2, 0, buffer2);
				display_show_text(3, 0, buffer3);
				line_select = 2;
			}
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				terminalConfig.netSetting.hdlc.baudrate = 0x00;
			}
			else if (line_select == 2) {
				terminalConfig.netSetting.hdlc.baudrate = 0x01;
			}
			else if (line_select == 3) {
				terminalConfig.netSetting.hdlc.baudrate = 0x02;
			}

			DEBUG("terminalConfig.netSetting.hdlc.baudrate");
			DEBUGDWORD(terminalConfig.netSetting.hdlc.baudrate);
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
//=========================================================================================================================
bool ui_net_setting_wifi_change_dhcp(void) {
	char buffer[32] = { 0 };
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	screen_clear();
	show_message_box(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

	//enable
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig.netSetting.wifi.dhcp_flag == DHCP_IP)
		display_show_text_hightlight(2, 0, buffer1);
	else
		display_show_text(2, 0, buffer1);
	//disable
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig.netSetting.wifi.dhcp_flag == DHCP_IP)
		display_show_text(3, 0, buffer2);
	else
		display_show_text_hightlight(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (terminalConfig.netSetting.wifi.dhcp_flag == STATIC_IP) {
				terminalConfig.netSetting.wifi.dhcp_flag = DHCP_IP;
				DhcpStart();
				return true;
			}
		case KBD_KEY2:
			if (terminalConfig.netSetting.wifi.dhcp_flag == DHCP_IP) {
				strcpy(terminalConfig.netSetting.wifi.subnet_mask, "255.255.255.0");
				strcpy(terminalConfig.netSetting.wifi.local_ip, "192.168.1.130");
				strcpy(terminalConfig.netSetting.wifi.gate_way, "192.168.1.1");
				strcpy(terminalConfig.netSetting.wifi.dns1, "192.168.1.1");
				terminalConfig.netSetting.wifi.dhcp_flag = STATIC_IP;
				DhcpStop();
				return true;
			}


		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				if (terminalConfig.netSetting.wifi.dhcp_flag == STATIC_IP) {
					terminalConfig.netSetting.wifi.dhcp_flag = DHCP_IP;
					DhcpStart();
				}
			}
			else if (line_select == 2) {
				if (terminalConfig.netSetting.wifi.dhcp_flag == DHCP_IP) {
					strcpy(terminalConfig.netSetting.wifi.subnet_mask, "255.255.255.0");
					strcpy(terminalConfig.netSetting.wifi.local_ip, "192.168.1.130");
					strcpy(terminalConfig.netSetting.wifi.gate_way, "192.168.1.1");
					strcpy(terminalConfig.netSetting.wifi.dns1, "192.168.1.1");
					terminalConfig.netSetting.wifi.dhcp_flag = STATIC_IP;
					DhcpStop();
				}
			}
			return true;
		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
//=========================================================================================================================
bool ui_get_merchant_wifi_ip(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminalConfig.netSetting.wifi.local_ip);
	screen_clear();
	show_message_box(TR("تون یا پالس", "Manager Connection LAN Host IP"), NULL, NULL, UNKHOWN, NULL);
	// displayShowText(1, 0, TR_CP1256("تون یا پالس", "Manager Connection LAN Host IP"));
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.wifi.local_ip, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_get_merchant_wifi_mask(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminalConfig.netSetting.wifi.subnet_mask);

	screen_clear();
	show_message_box(TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("درگاه اتصال", "Manager Connection LAN Subnet Mask"));
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.wifi.subnet_mask, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_get_merchant_wifi_gat(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	strcpy(sz_data, terminalConfig.netSetting.wifi.gate_way);

	screen_clear();
	show_message_box(TR("آی پی محلی", "Manager Connection LAN Gateway"), NULL, NULL, UNKHOWN, NULL);
	// displayShowText(1, 0, TR_CP1256("آی پی محلی", "Manager Connection LAN Gateway"));
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.wifi.gate_way, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_get_merchant_broadcast_ip_ip(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, terminalConfig.netSetting.lan.broadcast_ip_address);
	screen_clear();
	show_message_box(TR("برگشت خرید اقساطی", "Broadcast Ip"), NULL, NULL, UNKHOWN, NULL);
	//displayShowTextFromRight(1, 0, TR_CP1256("برگشت خرید اقساطی", "Broadcast Ip"));
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.broadcast_ip_address, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_get_merchant_sub_network_mask(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, terminalConfig.netSetting.lan.sub_network_mask);
	screen_clear();
	show_message_box(TR("boardcast", "Subnet Mask Ip"), NULL, NULL, UNKHOWN, NULL);
	//displayShowTextFromRight(1, 0, TR_CP1256("boardcast", "Subnet Mask Ip"));
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.sub_network_mask, sz_data);
		return true;
	}
	else {
		return false;
	}
}
//=========================================================================================================================
bool ui_get_merchant_local_ip(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, terminalConfig.netSetting.lan.local_ip);
	screen_clear();
	show_message_box(TR("آی پی محلی", "Local Ip"), NULL, NULL, UNKHOWN, NULL);
	//displayShowTextFromRight(1, 0, TR_CP1256("آی پی محلی", "Local Ip"));
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.local_ip, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_net_setting_lan_change_dhcp(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	screen_clear();
	show_message_box(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") != 0)  //dhcp off
		display_show_text(2, 0, buffer1);
	else
		display_show_text_hightlight(2, 0, buffer1);  //if dhcp is on highlight it

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") != 0)
		display_show_text_hightlight(3, 0, buffer2);
	else
		display_show_text(3, 0, buffer2);


	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			if (strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") != 0) {
				strcpy(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255");
				DhcpStart();
			}
			return true;
		case KBD_KEY2:
			if (strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") == 0) {
				strcpy(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.0");
				DhcpStop();
			}
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				if (strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") != 0) {
					strcpy(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255");
					DhcpStart();
				}
			}
			else if (line_select == 2) {
				if (strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") == 0) {
					strcpy(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.0");
					DhcpStop();
				}
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_net_setting_lan_change_host_ip(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, terminalConfig.netSetting.lan.host_ip);
	screen_clear();
	show_message_box(TR("تون یا پالس", "Manager Connection LAN Host IP"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.host_ip, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_net_setting_lan_change_port_number(void) {
	char sz_data[7] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	sprintf(sz_data, "%u", terminalConfig.netSetting.lan.host_port);
	screen_clear();
	show_message_box(TR("آی پی سرور", "Manager Connection LAN Portno"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 6, ln, false, false, true, true)) {
		terminalConfig.netSetting.lan.host_port = (unsigned short)atoi(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_net_setting_lan_change_local_port_number(void) {
	char sz_data[7] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	sprintf(sz_data, "%u", terminalConfig.netSetting.lan.localPort);
	screen_clear();
	show_message_box(TR("سیم لن متصل نمیباشد", "Manager Connection LAN Localportno"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 6, ln, false, false, true, true)) {
		terminalConfig.netSetting.lan.localPort = (unsigned short)atoi(sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_net_setting_lan_change_local_ip(void) {

	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	if (EthGet(ip_get, NULL, NULL, NULL, NULL) == NET_OK)
		strcpy(terminalConfig.netSetting.lan.local_ip, ip_get);

	strcpy(sz_data, terminalConfig.netSetting.lan.local_ip);
	screen_clear();
	show_message_box(TR("دی اچ سی پی", "Manager Connection LAN Local IP"), NULL, NULL, UNKHOWN, NULL);

	if (ui_get_number_new(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.local_ip, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_net_setting_lan_change_gateway_ip(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	if (EthGet(NULL, NULL, NULL, gw_get, NULL) == NET_OK)
		strcpy(terminalConfig.netSetting.lan.broadcast_ip_address, gw_get);

	strcpy(sz_data, terminalConfig.netSetting.lan.broadcast_ip_address);
	screen_clear();
	show_message_box(TR("آی پی محلی", "Manager Connection LAN Gateway"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.broadcast_ip_address, sz_data);
		return true;
	}
	else {
		return false;
	}
}
bool ui_net_setting_lan_change_subnet_mask_ip(void) {
	char sz_data[17] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;

	if (EthGet(NULL, mask_get, NULL, NULL, NULL) == NET_OK)
		strcpy(terminalConfig.netSetting.lan.sub_network_mask, mask_get);

	strcpy(sz_data, terminalConfig.netSetting.lan.sub_network_mask);
	screen_clear();
	show_message_box(TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 16, ln, 0x01, false, false, true)) {
		strcpy(terminalConfig.netSetting.lan.sub_network_mask, sz_data);
		return true;
	}
	else {
		return false;
	}
}
//=========================================================================================================================
bool ui_business_setting_turning_ratings_enable(void) {
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;
	char key_pressed_by_user;

	screen_clear();
	show_message_box(TR("ریست نوبتدهی", "Enable Turning Business"), NULL, NULL, UNKHOWN, NULL);
	//==================================================================================================================
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("فعال شود", "Disable"));
	if (terminalConfig.businessSetting.turningRatingsSetting.status == false) {
		line_select = 2;
		display_show_text_hightlight(2, 0, buffer1);
	}
	else {
		display_show_text(2, 0, buffer1);
	}
	//==================================================================================================================
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminalConfig.businessSetting.turningRatingsSetting.status == true) {
		line_select = 3;
		display_show_text_hightlight(3, 0, buffer2);
	}
	else {
		display_show_text(3, 0, buffer2);
	}
	//==================================================================================================================

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(key_pressed_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);


		switch (key_pressed_by_user) {
		case KBD_KEY1:
		{
			terminalConfig.businessSetting.turningRatingsSetting.status = false;
			terminalConfig.businessSetting.turningRatingsSetting.current_turn = 0;
			terminal_config_save_file();
			return true;
		}
		case KBD_KEY2:
		{
			switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
			case true:
				return true;
			case false:
				terminalConfig.businessSetting.turningRatingsSetting.status = true;
				terminalConfig.businessSetting.turningRatingsSetting.current_turn = 0;
				terminal_config_save_file();
				return true;
			}
		}
		case KBD_DOWN:
		{
			screen_clear();
			show_message_box(TR("ریست نوبتدهی", "Enable Turning Business"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);

			line_select = 3;
		}
		break;

		case KBD_UP:
		{
			screen_clear();
			show_message_box(TR("ریست نوبتدهی", "Enable Turning Business"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);

			line_select = 2;
		}
		break;

		case KBD_ENTER:
		{
			if (line_select == 2) {
				terminalConfig.businessSetting.turningRatingsSetting.status = false;
				terminalConfig.businessSetting.turningRatingsSetting.current_turn = 0;
			}
			else if (line_select == 3) {
				terminalConfig.businessSetting.turningRatingsSetting.status = true;
				terminalConfig.businessSetting.turningRatingsSetting.current_turn = 0;
			}
			terminal_config_save_file();


			return true;
		}
		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
//=========================================================================================================================

bool ui_get_management_code(void) {
	char sz_data[12] = { 0 };
	int ln = (screen_is_color() == true) ? 3 : 2;
	strcpy(sz_data, m_managementCenter.management_code);
	screen_clear();
	show_message_box(TR("خط متصل نمیباشد", "Connect To Management Code"), NULL, NULL, UNKHOWN, NULL);
	if (ui_get_number(sz_data, 11, ln, false, false, false, false)) {
		strcpy(m_managementCenter.management_code, sz_data);
		return true;
	}
	else {
		return false;
	}
}

void ui_show_space_separated(const char* sText1, const char* sText2, char* pout) {
	int n_yes, n_no, n_space;
	int n_spaces = 0;
	int n_width = 0; 
	int n_height;

	switch (screen_is_color()) {
	case true:
		n_width = 300;
		break;
	case false:
		ScrGetLcdSize(&n_width, &n_height);
		break;
	}
	//ScrGetLcdSize(&nWidth, &nHeight);
	strcpy(pout, sText1);
	n_yes = screen_arabic_font_get_string_width((uchar*)pout);
	n_no = screen_arabic_font_get_string_width((uchar*)sText2);
	n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

	while (n_yes + n_no + (n_spaces + 1)*n_space < n_width) {
		strcat(pout, "\x20");
		n_spaces++;
	}
	strcat(pout, sText2);
}
bool ui_change_auto_merchant_receipt(void) {
	char key_pressed_by_user;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	char buffer3[32] = { 0 };
	int line_select = 0;
	//int bChangeFlag;
	//int i = 0;

	//==================================================================================================================
	screen_clear();
	show_message_box(TR("تغییر شیفت انجام شود", "Auto Sec Receipte"), NULL, NULL, UNKHOWN, NULL);
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer1, " %d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminal_config_get_merchant_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_OFF) {
		display_show_text_hightlight(1, 0, buffer1);
		line_select = 1;
	}
	else {
		display_show_text(1, 0, buffer1);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer2, " %d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminal_config_get_merchant_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON) {
		display_show_text_hightlight(2, 0, buffer2);
		line_select = 2;
	}
	else {
		display_show_text(2, 0, buffer2);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer3, "%d - %s", 3, TR_CP1256("ذخیره انرژی", "Eliminate Sec Receipt"));
	if (terminal_config_get_merchant_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED) {
		display_show_text_hightlight(3, 0, buffer3);
		line_select = 3;
	}
	else {
		display_show_text(3, 0, buffer3);
	}
	//==================================================================================================================






	//==================================================================================================================
	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(key_pressed_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (key_pressed_by_user) {

		case KBD_KEY1:
			terminal_config_set_merchant_reciept_status( SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_OFF);
			return true;

		case KBD_KEY2:
			terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON);
			return true;

		case KBD_KEY3:
			terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
			return true;


		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("تغییر شیفت انجام شود", "Auto Sec Receipte"), NULL, NULL, UNKHOWN, NULL);

			if (line_select == 1) {
				display_show_text(1, 0, buffer1);
				display_show_text_hightlight(2, 0, buffer2);
				display_show_text(3, 0, buffer3);
				line_select = 2;
			}
			else if (line_select == 2) {
				display_show_text(1, 0, buffer1);
				display_show_text(2, 0, buffer2);
				display_show_text_hightlight(3, 0, buffer3);
				line_select = 3;
			}
			else if (line_select == 3) {
				display_show_text(1, 0, buffer1);
				display_show_text(2, 0, buffer2);
				display_show_text_hightlight(3, 0, buffer3);
			}
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("تغییر شیفت انجام شود", "Auto Sec Receipte"), NULL, NULL, UNKHOWN, NULL);

			if (line_select == 1) {
				display_show_text_hightlight(1, 0, buffer1);
				display_show_text(2, 0, buffer2);
				display_show_text(3, 0, buffer3);
			}
			else if (line_select == 2) {
				display_show_text_hightlight(1, 0, buffer1);
				display_show_text(2, 0, buffer2);
				display_show_text(3, 0, buffer3);
				line_select = 1;
			}
			else if (line_select == 3) {
				display_show_text(1, 0, buffer1);
				display_show_text_hightlight(2, 0, buffer2);
				display_show_text(3, 0, buffer3);
				line_select = 2;
			}
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_OFF);
			}
			else if (line_select == 2) {
				terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON);
			}
			else if (line_select == 3) {
				terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
			}
			//DEBUG("terminalConfig_getMerchantRecieptStatus()");
			//DEBUGDWORD(terminalConfig_getMerchantRecieptStatus());
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

//bool ui_ChangeFirstReceipte(void) {
bool ui_change_customer_receipt(void) {
	char pressed_key_by_user;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	//==================================================================================================================
	screen_clear();
	show_message_box(TR("تنظیمات رسید ", "Receipt Setting R"), NULL, NULL, UNKHOWN, NULL);
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer1, " %d - %s", 1, TR_CP1256("نمایش رسید اول", "Receipt1 Paper"));
	if (terminal_config_get_customer_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING) {
		display_show_text_hightlight(2, 0, buffer1);
		line_select = 2;
	}
	else {
		display_show_text(2, 0, buffer1);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer2, " %d - %s", 2, TR_CP1256("تنظیمات رسید دوم", "Receipt1 Image"));
	if (terminal_config_get_customer_reciept_status()== SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
		display_show_text_hightlight(3, 0, buffer2);
		line_select = 3;
	}
	else {
		display_show_text(3, 0, buffer2);
	}
	//==================================================================================================================





	//==================================================================================================================
	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {

		if (!(pressed_key_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (pressed_key_by_user) {
		case KBD_KEY1:
			terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
			return true;

		case KBD_KEY2:
			terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("تنظیمات رسید ", "Receipt Setting R"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);

			line_select = 3;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("تنظیمات رسید ", "Receipt Setting R"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);

			line_select = 2;
			break;

		case KBD_ENTER:
			if (line_select == 2) {
				terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
			}
			else if (line_select == 3) {
				terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
			}
			return true;



		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
bool ui_change_confirmation_transaction_status(void) {
	char pressed_key_by_user;
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;
	//==================================================================================================================
	screen_clear();
	show_message_box(TR("کد سرویس", "Sending Confirmation Transaction"), NULL, NULL, UNKHOWN, NULL);
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer1, " %d - %s", 1, TR_CP1256("ارسال تاییدیه", "Before Paper Receipt"));
	if (terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status == true) {
		display_show_text_hightlight(2, 0, buffer1);
		line_select = 2;
	}
	else {
		display_show_text(2, 0, buffer1);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer2, " %d - %s", 2, TR_CP1256("قبل از رسید", "After Paper Receipt"));
	if (terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status == false) {
		display_show_text_hightlight(3, 0, buffer2);
		line_select = 3;
	}
	else {
		display_show_text(3, 0, buffer2);
	}
	//==================================================================================================================





	//==================================================================================================================
	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(pressed_key_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (pressed_key_by_user) {
		case KBD_KEY1:
			terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status = true;
			return true;

		case KBD_KEY2:
			terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status = false;
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("کد سرویس", "Sending Confirmation Transaction"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("کد سرویس", "Sending Confirmation Transaction"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:
			if (line_select == 1) {
				terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status = true;
				//terminalConfig.settingsOfPaperReciept.customer = SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING;
			}
			else if (line_select == 2) {
				terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status = false;
				//terminalConfig.settingsOfPaperReciept.customer = SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING;
			}
			return true;


		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_change_bill_sec_receipte(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	screen_clear();
	show_message_box(TR("چاپ خودکار رسید دوم", "Bill Merch Receipt"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("چاپ خودکار رسید دوم", "Bill Merch Receipt"));
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminal_config_get_bill_reciept_status())
		display_show_text(2, 0, buffer1);
	else
		display_show_text_hightlight(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminal_config_get_bill_reciept_status())
		display_show_text_hightlight(3, 0, buffer2);
	else
		display_show_text(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminal_config_set_bill_reciept_status(SETTINGS_OF_PAPER_RECIEPT_BILL_IS_OFF);
			return true;
		case KBD_KEY2:
			terminal_config_set_bill_reciept_status(SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON);
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("چاپ خودکار رسید دوم", "Bill Merch Receipt"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("چاپ خودکار رسید دوم", "Bill Merch Receipt"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:

			if (line_select == 1) {
				terminal_config_set_bill_reciept_status(SETTINGS_OF_PAPER_RECIEPT_BILL_IS_OFF);
			}
			else if (line_select == 2) {
				terminal_config_set_bill_reciept_status(SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON);
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}

bool ui_change_reciept_paper_highlight(void) {
	char c;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	screen_clear();
	show_message_box(TR("غیرفعال شد", "Paper Receipt Highlight"), NULL, NULL, UNKHOWN, NULL);
	//displayShowText(1, 0, TR_CP1256("چاپ خودکار رسید دوم", "Bill Merch Receipt"));
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	//if (terminalConfig_getBillRecieptStatus())
	//	displayShowText(2, 0, buffer1);
	//else
	//	displayShowTextHightlight(2, 0, buffer1);
	if (terminal_config_get_paper_reciept_high_light_status() == SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON)
		display_show_text(2, 0, buffer1);
	else
		display_show_text_hightlight(2, 0, buffer1);

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminal_config_get_paper_reciept_high_light_status() == SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON)
		display_show_text_hightlight(3, 0, buffer2);
	else
		display_show_text(3, 0, buffer2);

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminal_config_set_paper_reciept_high_light_status(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF);
			return true;
		case KBD_KEY2:
			terminal_config_set_paper_reciept_high_light_status(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);
			return true;


		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("غیرفعال شد", "Paper Receipt Highlight"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("غیرفعال شد", "Paper Receipt Highlight"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 1;
			break;

		case KBD_ENTER:

			if (line_select == 1) {
				terminal_config_set_paper_reciept_high_light_status(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF);
			}
			else if (line_select == 2) {
				terminal_config_set_paper_reciept_high_light_status(SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON);
			}
			return true;

		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}


bool ui_change_get_pin_remotely(void) { //FARROKHI-pinpad
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;
	char key_pressed_by_user;

	screen_clear();
	show_message_box(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);
	//==================================================================================================================
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE) {
		line_select = 1;//lineSelect = 2;
		display_show_text_hightlight(1, 0, buffer1);//displayShowTextHightlight(2, 0, buffer1);
	}
	else {
		display_show_text(1, 0, buffer1);//displayShowText(2, 0, buffer1);
	}
	//==================================================================================================================
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.reserved[15] == SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE) {
		line_select = 2;//lineSelect = 3;
		display_show_text_hightlight(2, 0, buffer2);//displayShowTextHightlight(3, 0, buffer2);
	}
	else {
		display_show_text(2, 0, buffer2);//displayShowText(3, 0, buffer2);
	}
	//==================================================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S90_COLOR:
		break;
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		display_show_text(4, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
		break;
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S58_MONO:
		display_show_text(3, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
		break;
	}

	//==================================================================================================================
	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(key_pressed_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (key_pressed_by_user) {
		case KBD_KEY1:
		{
			terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
			terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;
			terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;
			terminal_config_save_file();
			return true;
		}
		case KBD_KEY2:
		{
			if (false) {
				terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
				terminal_config_save_file();
				return true;
			}
			else {
				terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
				terminal_config_save_file();
				return true;
			}
		}
		case KBD_DOWN:
		{
			screen_clear();
			show_message_box(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(1, 0, buffer1);//displayShowText(2, 0, buffer1);
			display_show_text_hightlight(2, 0, buffer2);//displayShowTextHightlight(3, 0, buffer2);
			line_select = 2;//lineSelect = 3;

			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S58_MONO:
				break;
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_COLOR_GPRS:
				display_show_text(4, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
				break;
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S58_COLOR:
				display_show_text(3, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
				break;
			}
		}
		break;

		case KBD_UP:
		{
			screen_clear();
			show_message_box(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);


			display_show_text_hightlight(1, 0, buffer1);//displayShowTextHightlight(2, 0, buffer1);
			display_show_text(2, 0, buffer2);//displayShowText(3, 0, buffer2);
			line_select = 1;//lineSelect = 2;
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S58_MONO:
				break;
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_COLOR_GPRS:
				display_show_text(4, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
				break;
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S58_COLOR:
				display_show_text(3, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
				break;
			}
		}
		break;

		case KBD_ENTER:
		{
			if (line_select == 1) {//if (lineSelect == 2) {
				terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
				terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;
				terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;
			}
			else if (line_select == 2) {//else if (lineSelect == 3) {
				if (false) {
					terminalConfig.reserved[15] = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_ACTIVE;
				}
			}
			terminal_config_save_file();
			return true;
		}
		case KBD_CANCEL:
		{
			return false;
		}

		}
	}
	return false;
	//return uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
}
//=========================================================================================================================

bool ui_change_claculator_status(void) { //FARROKHI-pinpad
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;
	char c;

	screen_clear();
	show_message_box(TR("لیتر", "Device Type Calc"), NULL, NULL, UNKHOWN, NULL);//showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);
	//==================================================================================================================
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.external_device != _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		line_select = 1;//lineSelect = 2;
		display_show_text_hightlight(1, 0, buffer1);//displayShowTextHightlight(2, 0, buffer1);
	}
	else {
		display_show_text(1, 0, buffer1);//displayShowText(2, 0, buffer1);
	}
	//==================================================================================================================
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.external_device == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		line_select = 2;//lineSelect = 3;
		display_show_text_hightlight(2, 0, buffer2);//displayShowTextHightlight(3, 0, buffer2);
	}
	else {
		display_show_text(2, 0, buffer2);//displayShowText(3, 0, buffer2);
	}
	//==================================================================================================================
	//switch (deviceModel) {
	//case DEVICE_MODEL_D210:
	//case DEVICE_MODEL_S910_COLOR:
	//case DEVICE_MODEL_S910_MONO:
	//case DEVICE_MODEL_S90_MONO:
	//case DEVICE_MODEL_S90_COLOR:
	//case DEVICE_MODEL_S58_MONO:
	//	break;
	//case DEVICE_MODEL_S80_COLOR:
	//	displayShowText(4, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
	//	break;
	//case DEVICE_MODEL_S80_MONO:
	//case DEVICE_MODEL_S58_COLOR:
	//	displayShowText(3, 0, TR_CP1256("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
	//	break;
	//}
	//==================================================================================================================
	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);




		switch (c) {
		case KBD_KEY1://mikhad calculator ro gheyre faal kone
			return true;

		case KBD_KEY2://mikhad calculator ro gheyre gheyre faal kone
			
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("لیتر", "Device Type Calc"), NULL, NULL, UNKHOWN, NULL);//showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(1, 0, buffer1);//displayShowText(2, 0, buffer1);
			display_show_text_hightlight(2, 0, buffer2);//displayShowTextHightlight(3, 0, buffer2);
			line_select = 2;//lineSelect = 3;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("لیتر", "Device Type Calc"), NULL, NULL, UNKHOWN, NULL);//showMessageBox(TR("جی پی آر اس تغییر دهید", "Get PIN From Pinpad"), NULL, NULL, UNKHOWN, NULL);


			display_show_text_hightlight(1, 0, buffer1);//displayShowTextHightlight(2, 0, buffer1);
			display_show_text(2, 0, buffer2);//displayShowText(3, 0, buffer2);
			line_select = 1;//lineSelect = 2;
			break;

		case KBD_ENTER:
			if (line_select == 1) {//if (lineSelect == 2) {
			}
			else if (line_select == 2) {//else if (lineSelect == 3) {
			}
			return true;
		case KBD_CANCEL:
			return false;
		}
	}
	return false;
	//return uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تا ساعت", "Pinpad Has No Support In Oil Transaction"));
}
bool ui_pinpad_card_swipe(void) {
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;
	char key_pressed_by_user;
	bool ret = false;

	screen_clear();
	screen_arabic_font_set_align(AR_ALIGN_CENTER);
	//showMessageBox(TR("فعالسازی", "Pinpad Enable Cardswipe"), NULL, NULL, UNKHOWN, NULL); // for long titles
	display_show_text_hightlight(0, 0, TR_CP1256("فعالسازی", "Pinpad Enable Cardswipe"));


	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE){//0x00) {
		line_select = 2;
		display_show_text_hightlight(2, 0, buffer1);
	}
	else {
		display_show_text(2, 0, buffer1);
	}

	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.reserved[19] == SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE){//0x01) {
		line_select = 3;
		display_show_text_hightlight(3, 0, buffer2);
	}
	else {
		display_show_text(3, 0, buffer2);
	}


	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(key_pressed_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (key_pressed_by_user) {
		case KBD_KEY1:
			terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;// 0x00;
			terminal_config_save_file();
			ret = true;
			goto End;
		case KBD_KEY2:
			terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;//0x01;
			if (terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
				terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), TR("خطا در ارتباط با پین پد", "Disable Successful"));
			}
			terminal_config_save_file();
			ret = true;
			goto End;
		case KBD_DOWN:
			screen_clear();
			display_show_text_hightlight(0, 0, TR_CP1256("فعالسازی", "Pinpad Enable Cardswipe"));

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 3;
			break;

		case KBD_UP:
			screen_clear();
			display_show_text_hightlight(0, 0, TR_CP1256("فعالسازی", "Pinpad Enable Cardswipe"));

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_ENTER:
			if (line_select == 2) {
				terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;// 0x00;
			}
			else if (line_select == 3) {
				terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;// 0x01;
				if (terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS) {
					terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;
					ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), TR("خطا در ارتباط با پین پد", "Disable Successful"));
				}
			}
			terminal_config_save_file();
			ret = true;
			goto End;
		case KBD_CANCEL:
			ret = false;
			goto End;
		}
	}

End:
	screen_arabic_font_set_align(AR_ALIGN_RIGHT);
	return ret;
}
bool ui_pinpad_simul_password(void) {
	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;
	char c;

	screen_clear();
	show_message_box(TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), NULL, NULL, UNKHOWN, NULL);
	sprintf(buffer1, "%d - %s", 1, TR_CP1256("روشن شود", "Option Off"));
	if (terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS){//0x00) {
		line_select = 2;
		display_show_text_hightlight(2, 0, buffer1);
	}
	else
		display_show_text(2, 0, buffer1);
	sprintf(buffer2, "%d - %s", 2, TR_CP1256("صدای صفحه کلید", "Option On"));
	if (terminalConfig.reserved[20] == SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS){//0x01) {
		line_select = 3;
		display_show_text_hightlight(3, 0, buffer2);
	}
	else {
		display_show_text(3, 0, buffer2);
	}

	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_KEY1:
			terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;
			terminal_config_save_file();
			return true;
		case KBD_KEY2:
			terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x01;
			if (terminalConfig.reserved[19]) {
				terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;// 0x00;
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("فعالسازی", "Pinpad Enable Cardswipe"), TR("خطا در ارتباط با پین پد", "Disable Successful"));
			}
			terminal_config_save_file();
			return true;
		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);
			line_select = 3;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("کشیدن کارت روی پین پد", "Pinpad Enable Simultaneous Password"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);
			line_select = 2;
			break;

		case KBD_ENTER:
			if (line_select == 2) {
				terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x00;
			}
			else if (line_select == 3) {
				terminalConfig.reserved[20] = SETTING_OF_PINPAD_GET_PIN_1_IS_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;// 0x01;
				if (terminalConfig.reserved[19]) {
					terminalConfig.reserved[19] = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_NOT_ACTIVE;// 0x00;
					ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("فعالسازی", "Pinpad Enable Cardswipe"), TR("خطا در ارتباط با پین پد", "Disable Successful"));
				}
			}
			terminal_config_save_file();
			return true;
		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
int ui_get_numberof_shift_user(void) {
	char data[3] = "_";
	int ln = (screen_is_color() == true) ? 3 : 2;

	screen_clear();
	show_message_box(TR("ورود رمز:", "Notice"), TR("شماره فاکتور را", "Please Enter Invoice Number"), NULL, UNKHOWN, NULL);
	screen_show_string_on_center(1, TR_CP1256("تغییر کرد.", "Shift Count User"));

	if (ui_get_number(data, 3, ln, false, false, false, true))
		return atoi(data);
	else
		return 0;
}
int ui_get_numberof_shift(char * Buffer) {
	char data[2] = "";
	int ln = (screen_is_color() == true) ? 3 : 2;

	screen_clear();
	show_message_box(TR("تراکنشها", "Merchant Reports"), TR("شیفت جاری", "Shift No"), NULL, UNKHOWN, NULL);

	if (ui_get_number(data, 2, ln, false, false, false, true)) {
		strcpy(Buffer, data);
		return true;
	}
	else {
		return false;
	}
}
int ui_get_idof_shift_user(const char* txt ,char * o_data) {
	char data[10 + 1] = "";
	int ln = (screen_is_color() == true) ? 3 : 2;
	
	screen_clear();
	screen_arabic_font_set_reverse_mode(1, 1);
	screen_show_string_on_center(0 , fontManagement_utf8ToPaxPSRing(txt));
	screen_arabic_font_set_reverse_mode(0, 1);
	screen_show_string_on_center(1 , TR_CP1256("لطفا تعداد کاربران را", "Shif User"));
	screen_show_string_on_center(2 , TR_CP1256("شماره فاکتور را", "Please Enter Invoice Number"));
	if (ui_get_number(data, 10, ln, false, false, false, true)) 	{
		memcpy(o_data , data , sizeof(data));
		return true;
	}

	return false;
}




bool ui_is_finished_get_business_id_by_user(char* outputTerminalId, char* outputMerchantId, char b_pass) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 1, bPass: %d", (int)(b_pass));
#endif
	switch (b_pass) {
	case 0x00:
		if ((terminal_config_get_sub_length_business_id() > 0)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 2");
#endif
		}
		else {
			strcpy(outputTerminalId, terminal_config_get_main_terminal_id());
			strcpy(outputMerchantId, terminal_config_get_main_merchant_id());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
			LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 3, outputTerminalId: %s", (const char*)(outputTerminalId));
			LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 4, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
			return true;
		}
		break;
	case 0x01:
		strcpy(outputTerminalId, terminal_config_get_main_terminal_id());
		strcpy(outputMerchantId, terminal_config_get_main_merchant_id());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 5, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 6, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
		return true;
	case 0x02:
		strcpy(outputTerminalId, terminal_config_get_charge_terminal_id());
		strcpy(outputMerchantId, terminal_config_get_charge_merchant_id());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 7, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 8, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
		return true;
	case 0x03:
		//strcpy(szTerminalID, _AGHSAT_TERMID);
		//strcpy(szMerchantID, _AGHSAT_MERCHID);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 9, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 10, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
		return true;
	default:
		strcpy(outputTerminalId, terminal_config_get_main_terminal_id());
		strcpy(outputMerchantId, terminal_config_get_main_merchant_id());
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 11, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_isFinishedGetBusinessIdByUser() 12, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
		return true;
	}

	return false;
}
bool ui_get_merchant_id_and_terminal_id_from_user(char* outputTerminalId, char* outputMerchantId, char b_pass) {
	//BusinessId* outputBusinessId;
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 1");
#endif
	int i;
	//-------------------------------------------------------------------------------------------------------------------------------------------
	char text[(1/*main*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT)][24 + 1] = { 0 };
	//-------------------------------------------------------------------------------------------------------------------------------------------
	BusinessId businessId[1/*main*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT];
	int business_id_length = 0;
	//-------------------------------------------------------------------------------------------------------------------------------------------
	business_id_array_reset(businessId, ARRAY_LENGTH(businessId));
	//-------------------------------------------------------------------------------------------------------------------------------------------
	if (terminal_has_business_id() == false) {
		ui_show_terminal_has_no_config();
		screen_clear();
		return false;
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	if (ui_is_finished_get_business_id_by_user(outputTerminalId, outputMerchantId, b_pass) == true) {
		return true;
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	terminal_config_get_current_main_and_sub_business_id(businessId, &business_id_length);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 13, businessIdLength: %d", (int)(business_id_length));
	for (i = 0; i < business_id_length; i++) {
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 14, terminalId[%d]: %s", (int)(i), (const char*)(business_id_get_terminal_id(&businessId[i])));
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 15, merchantId[%d]: %s", (int)(i), (const char*)(business_id_get_merchant_id(&businessId[i])));
	}
#endif
	//-------------------------------------------------------------------------------------------------------------------------------------------
	for (i = 0; i < business_id_length; i++) {
		if (strlen(business_id_get_merchant_name(&businessId[i])) <= 15) {
			sprintf(text[i], "%s - %d", business_id_get_merchant_name(&businessId[i]), i + 1);
		}
		else {
			char temporary[20 + 1] = { 0 };
			strncpy(temporary,
				business_id_get_merchant_name(&businessId[i]) + (strlen(business_id_get_merchant_name(&businessId[i])) - (sizeof(temporary) - 1)),
				(sizeof(temporary) - 1));
			sprintf(text[i], "%s - %d", temporary, i + 1);
		}
		fontManagement_arabic_convertStringToPaxPS(text[i], -1, 1);
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	menu_result menuFunction;
	Menu* businessIdMenu = NULL;
	char title[24 + 1] = { 0 };
	//strcpy(title, TR_CP1256("دریافت پذیرندگان", "Ui Select Merchant"));	
	strcpy(title, TR("انتخاب پذیرنده", "Select Merchant"));
	if (!(businessIdMenu = menu_create_menu(title, NULL, NULL))) {
		return MENU_EXIT_ALL;
	}
	for (i = 0; i < business_id_length; i++) {
		menu_add_sub_legacy_cp1256(businessIdMenu, business_id_get_merchant_name(&businessId[i]), NULL, NULL);
	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	menuFunction = ui_show_menu(businessIdMenu);
	if (menuFunction == MENU_EXIT_ALL) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 17, businessIdMenu->selected_index: %d", (int)(businessIdMenu->selected_index));
#endif

		strcpy(outputTerminalId, business_id_get_terminal_id(&businessId[businessIdMenu->selected_index - 1]));
		strcpy(outputMerchantId, business_id_get_merchant_id(&businessId[businessIdMenu->selected_index - 1]));

		//*outputBusinessId = businessId[businessIdMenu->selected_index - 1];
#ifdef DEBUG_LEVEL_ON_CUSTOMER
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 18, outputTerminalId: %s", (const char*)(outputTerminalId));
		LOG_DBG(LOG_MOD_UI, "ui_getMerchantIdAndTerminalIdFromUser() 19, outputMerchantId: %s", (const char*)(outputMerchantId));
#endif
	}
	return menuFunction;
}


//-------------------------------------------------------------------------------------------------------------
bool ui_get_amount_editable(char* pAmount, bool is_market) {
	char sz_amount[12 + 1] = { 0 };
	int n_l = 0;
	if (0) {}
	else {

	getAmount:

		keyboard_clear_buffer();

		screen_clear();

		switch (screen_is_color()) {
		case true:
			display_show_text_center_new(2, TR_CP1256("شارژ", "Enter Amount Rial"));
			bmp_draw_icon_image("money.jpg", 0);
			n_l = 3;
			break;
		case false:
			show_message_box(TR("ورود رمز:", "Notice"), TR("شارژ", "Enter Amount Rial"), NULL, UNKHOWN, NULL);
			n_l = 2;
			break;
		}
		switch (screen_is_color()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD));
			break;
		case false:
			break;
		}

		while (true) {
			//if (ui_GetNumber(szAmount, terminalConfig.reserved[10] ? 11 : 9, nL, false, true, true, true)) {
			if (ui_get_number_new(pAmount, terminalConfig.reserved[10] ? 11 : 12, n_l, false, true, true, true)) {
				int len = strlen(pAmount);
				strcpy(sz_amount, "000000000000");
				if (len > 0) {
					memcpy(sz_amount + (12 - len), pAmount, len);
					strcpy(pAmount, sz_amount);
				}
				switch (screen_is_color()) {
				case true:
					fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
					break;
				case false:
					break;
				}
				return true;
			}
			else {
				break;
			}
		}

		switch (screen_is_color()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
			break;
		case false:
			break;
		}
		return false;
	}
}
bool ui_select_shift_status() {
	char pressed_key_by_user;

	char buffer1[32] = { 0 };
	char buffer2[32] = { 0 };
	int line_select = 0;

	//==================================================================================================================
	screen_clear();
	show_message_box(TR("حداقل مبلغ چاپ رسید ", "Shift Status"), NULL, NULL, UNKHOWN, NULL);
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer1, " %d - %s", 1, TR_CP1256("شماره مرجع وارد شود:", "Enable"));
	if (terminal_config_get_shift_status() == true) {
		display_show_text_hightlight(2, 0, buffer1);
		line_select = 2;
	}
	else {
		display_show_text(2, 0, buffer1);
	}
	//------------------------------------------------------------------------------------------------------------------
	sprintf(buffer2, " %d - %s", 2, TR_CP1256("فعال شود", "Disable"));
	if (terminal_config_get_shift_status() == false) {
		display_show_text_hightlight(3, 0, buffer2);
		line_select = 3;
	}
	else {
		display_show_text(3, 0, buffer2);
	}
	//==================================================================================================================





	//==================================================================================================================
	keyboard_clear_buffer();
	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {

		if (!(pressed_key_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}

		timer_start(&menuTimer);

		switch (pressed_key_by_user) {
		case KBD_KEY1:
			terminal_config_set_shift_status(true);
			//terminal_startAllshifts();
			return true;

		case KBD_KEY2:
			terminal_config_set_shift_status(false);
			terminal_config_set_shift_printing_status(false);
			return true;

		case KBD_DOWN:
			screen_clear();
			show_message_box(TR("حداقل مبلغ چاپ رسید ", "Shift Status"), NULL, NULL, UNKHOWN, NULL);

			display_show_text(2, 0, buffer1);
			display_show_text_hightlight(3, 0, buffer2);

			line_select = 3;
			break;

		case KBD_UP:
			screen_clear();
			show_message_box(TR("حداقل مبلغ چاپ رسید ", "Shift Status"), NULL, NULL, UNKHOWN, NULL);

			display_show_text_hightlight(2, 0, buffer1);
			display_show_text(3, 0, buffer2);

			line_select = 2;
			break;

		case KBD_ENTER:
			if (line_select == 2) {
				terminal_config_set_shift_status(true);
				//terminal_startAllshifts();
			}
			else if (line_select == 3) {
				terminal_config_set_shift_status(false);
				terminal_config_set_shift_printing_status(false);
			}
			return true;



		case KBD_CANCEL:
			return false;
		}
	}
	return false;
}
void ui_show_terminal_has_no_shift() {
	switch (screen_is_color()) {
	case true:
		show_message_box(TR("رویت تراکنش ها", "Shift Not Exist"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	case false:
		show_message_box(TR("گزارش بر اساس تاریخ", "Null"), TR("رویت تراکنش ها", "Shift Not Exist"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	}
	screen_clear();
	return;
}


bool ui_show_battery_percentage() {
	int batteryLevel;
	char c;

	show_message_box(TR("گزارش تراکنشها", "Battery Percentage"), NULL, NULL, UNKHOWN, NULL);

	batteryLevel = battery_get_level();
	LOG_DBG(LOG_MOD_BATTERY, "ui_showBatteryPercentage() batteryLevel: %d", batteryLevel);
	switch (batteryLevel) {
	case BATTERY_LEVEL_IS_LOW_BATTERY_AND_NEED_TO_RECHARGING:
	{
		display_show_text(2, 0, TR_CP1256("درصد باتری", "Battery Level Is Low Battery And Need To Recharging"));
	}
	break;
	case BATTERY_LEVEL_IS_LESS_THAN_025_PERCENT: {
		display_show_text(2, 0, TR_CP1256("در حال خاموش شدن ", "Battery Level Is Less Than 025 Percent"));
	}
											   break;
	case BATTERY_LEVEL_IS_LESS_THAN_050_PERCENT: {
		display_show_text(2, 0, TR_CP1256("کمتر از 52 درسد", "Battery Level Is Less Than 050 Percent"));
	}
											   break;
	case BATTERY_LEVEL_IS_LESS_THAN_075_PERCENT: {
		display_show_text(2, 0, TR_CP1256("بین 52 و 05 درصد", "Battery Level Is Less Than 075 Percent"));
	}
											   break;
	case BATTERY_LEVEL_IS_LESS_THAN_100_PERCENT: {
		display_show_text(2, 0, TR_CP1256("بین 05 تا 57 درسد", "Battery Level Is Less Than 100 Percent"));
	}
											   break;
	case BATTERY_LEVEL_IS_CHARGING_BY_EXTERNAL_RESOURCE: {
		display_show_text(2, 0, TR_CP1256("بین 57 تا 001 درصد", "Battery Level Is Charging By External Resource"));
		break;
	}
	case BATTERY_LEVEL_IS_100_PERCENT_AND_IS_CHARGING_BY_EXTERNAL_RESOURCE: {
		display_show_text(2, 0, TR_CP1256("در حال شارژ", "Battery Level Is 100 Percent And Is Charging By External Resource"));
	}
																		  break;
	default:
		break;
	}

	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_ENTER:
		case KBD_CANCEL:
			screen_clear();
			return true;
		}
	}
	return true;
}





bool ui_set_system_date_time1() {
	char date[64];
	char time[64];
	char dateTime[128];
	char t[4 + 1];

	int line = (screen_is_color() == true) ? 3 : 2;

	DateTime datetime;
	DateTime gregorian;
	DateTime dt;

	screen_clear();
	screen_arabic_font_set_reverse_mode(1, 1);
	screen_show_string_on_center(0, TR_CP1256("نمایش نسخه برنامه نویس", "Change System Date"));
	screen_arabic_font_set_reverse_mode(0, 0);
	if (!ui_get_date(date, line, SYSTEM_TIME,NULL)) {
		return false;
	}
	LOG_DBG(LOG_MOD_TERM_CHG, "DATE: %s", date);


	screen_clear();
	screen_arabic_font_set_reverse_mode(1, 1);
	screen_show_string_on_center(0, TR_CP1256("تغییر تاریخ دستگاه", "Change System Time"));
	screen_arabic_font_set_reverse_mode(0, 0);
	if (!ui_get_time(time, line, " ", SYSTEM_TIME)) {
		return false;
	}
	LOG_DBG(LOG_MOD_TERM_CHG, "TIME: %s", time);


	sprintf(dateTime, "%s%s", date, time);
	LOG_DBG(LOG_MOD_TERM_CHG, "DATE_TIME: %s", dateTime);


	memset(t, 0, 5);
	strncpy(t, dateTime + 0, 4);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_year: %s", t);
	date_time_set_year(&dt, atoi(t));

	memset(t, 0, 5);
	strncpy(t, dateTime + 5, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Month: %s", t);
	date_time_set_month(&dt, atoi(t));

	strncpy(t, dateTime + 8, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Day: %s", t);
	date_time_set_day(&dt, atoi(t));

	strncpy(t, dateTime + 10, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Hours: %s", t);
	date_time_set_hours(&dt, atoi(t));

	strncpy(t, dateTime + 13, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Minutes: %s", t);
	date_time_set_minutes(&dt, atoi(t));

	strncpy(t, dateTime + 16, 2);
	LOG_DBG(LOG_MOD_TERM_CHG, "t_Second: %s", t);
	date_time_set_second(&dt, atoi(t));

	LOG_DBG(LOG_MOD_TERM_CHG, " dt.day: %d", dt.day);
	LOG_DBG(LOG_MOD_TERM_CHG, " dt.month: %d", dt.month);
	LOG_DBG(LOG_MOD_TERM_CHG, " dt.year: %d", dt.year);
	LOG_DBG(LOG_MOD_TERM_CHG, " dt.hour: %d", dt.hour);
	LOG_DBG(LOG_MOD_TERM_CHG, " dt.minutes: %d", dt.minutes);

	date_time_convert_date_from_persian_to_gregorian(&dt, &gregorian);

	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.day: %d", gregorian.day);
	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.month: %d", gregorian.month);
	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.year: %d", gregorian.year);
	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.hour: %d", gregorian.hour);
	LOG_DBG(LOG_MOD_TERM_CHG, " gregorian.minutes: %d", gregorian.minutes);
	terminal_set_date_time(&gregorian);
	return true;
}

bool ui_set_system_date_time() {
	char date[16];
	char time[16];
	char t[4 + 1];
	//char tmpTime[] = "14021005110535";
	char tmp_time[14 + 1] = {0};
	memset(tmp_time, 0, sizeof tmp_time);

	DateTime temporaryDateTime = { 0 };
	terminal_config_configuration_server_is_the_first_time()
		?
		NULL
		:
		memcpy(&temporaryDateTime, terminal_config_configuration_server_get_last_connection_date_time(), sizeof(temporaryDateTime));

	date_time_to_string_in_format_yyyy_mm_dd_hh_mm_ss(&temporaryDateTime, tmp_time, ARRAY_LENGTH(tmp_time));



	int line = (screen_is_color() == true) ? 3 : 2;
	int timeType = 0;

	DateTime gregorian;
	DateTime dt;
	DateTime DefaultDatetime;



	screen_clear();
	if (ui_show_default_date_time(tmp_time, &DefaultDatetime)) {
		dt = DefaultDatetime;
	}
	else {
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("نمایش نسخه برنامه نویس", "Change System Date"));
		screen_arabic_font_set_reverse_mode(0, 0);
		if (!ui_get_date(date, line, SYSTEM_TIME, &timeType)) {
			return false;
		}


		screen_clear();
		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("تغییر تاریخ دستگاه", "Change System Time"));
		screen_arabic_font_set_reverse_mode(0, 0);
		if (!ui_get_time(time, line, " ", SYSTEM_TIME)) {
			return false;
		}



		memset(t, 0, 5);
		strncpy(t, date + 0, 4);
		date_time_set_year(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, date + 5, 2);
		date_time_set_month(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, date + 8, 2);
		date_time_set_day(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, time + 0, 2);
		date_time_set_hours(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, time + 3, 2);
		date_time_set_minutes(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, time + 6, 2);
		date_time_set_second(&dt, atoi(t));
	}

	LOG_DBG(LOG_MOD_TERM_CHG, "DT: %04d/%02d%/%02d  , %02d:%02d:%02d ", dt.year, dt.month, dt.day, dt.hour, dt.minutes, dt.seconds);

	if (timeType == 0) {
		//shamsi
		date_time_convert_date_from_persian_to_gregorian(&gregorian, &dt);

	}
	else {
		//miladi
		gregorian = dt;
	}
	

	LOG_DBG(LOG_MOD_TERM_CHG, "Gregorian: %04d/%02d%/%02d  , %02d:%02d:%02d ", gregorian.year, gregorian.month, gregorian.day, gregorian.hour, gregorian.minutes, gregorian.seconds);


	terminal_set_date_time(&gregorian);
	return true;
}

bool ui_show_developer_version() {
	char c;

	show_message_box(TR("تست اسکجول", "Developer Version"), NULL, NULL, UNKHOWN, NULL);
	display_show_text(2, 0, VERSION_DETTAIL);

	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		if (!(c = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}
		timer_start(&menuTimer);

		switch (c) {
		case KBD_ENTER:
		case KBD_CANCEL:
			screen_clear();
			return true;
		}
	}
	return true;

}

bool ui_show_default_date_time(char* dateTime, DateTime* dt) {
	char t[4 + 1];
	char formatted_date_time[64];

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 0, 4);
	date_time_set_year(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 4, 2);
	date_time_set_month(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 6, 2);
	date_time_set_day(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 8, 2);
	date_time_set_hours(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 10, 2);
	date_time_set_minutes(dt, atoi(t));

	memset(t, 0, sizeof(t));
	strncpy(t, dateTime + 12, 2);
	date_time_set_second(dt, atoi(t));



	sprintf(formatted_date_time, " %d:%02d:%02d  %d/%02d/%02d", dt->hour, dt->minutes, dt->seconds, dt->day, dt->month, dt->year);
	display_show_text_title(TR_CP1256("نسخه برنامه نویس", "Do You Agree"));
	screen_show_string_on_center(2, formatted_date_time);
	switch (screen_is_color()) {
	case true:
		bmp_draw_bg_image(0, 0, "Question.jpg");
		break;
	case false:
	{
		char yes[8];
		char no[8];
		char buffer[256];
		int n_yes, n_no, n_space;
		int n_width = 0;
		int n_height;
		int n_spaces = 0;


		screen_arabic_font_set_reverse_mode(1, 1);
		screen_show_string_on_center(0, TR_CP1256("ورود رمز:", "Notice"));
		dmg_show_image(Question_Image, 0, 0, 0, 0);
		screen_arabic_font_set_reverse_mode(0, 0);

		strcpy(yes, TR_CP1256("بله", "Yes"));
		strcpy(no, TR_CP1256("خیر", "No"));

		fontManagement_arabic_convertStringToPaxPS(yes, -1, 1);
		fontManagement_arabic_convertStringToPaxPS(no, -1, 1);

		n_yes = screen_arabic_font_get_string_width((uchar*)yes);
		n_no = screen_arabic_font_get_string_width((uchar*)no);
		n_space = screen_arabic_font_get_string_width((uchar*)"\x20");

		switch (screen_is_color()) {
		case true:
			n_width = 300;
			break;
		case false:
			ScrGetLcdSize(&n_width, &n_height);
			break;
		}


		strcpy(buffer, yes);
		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			strcat(buffer, "\x20");
			n_spaces++;
		}
		strcat(buffer, no);


		screen_show_string_on_center(((screen_is_color() == true) ? 4 : 3), buffer);
	}
	break;
	}

	timer_start(&menuTimer);
	while (!timer_is_timed_out(&menuTimer)) {
		switch (keyboard_get_key()) {
		case KBD_ENTER:
			screen_clear();
			return true;
		case KBD_CANCEL:
			screen_clear();
			return false;
		}
		timer_create_delay(100);
	}
	screen_clear();
	return false;
}


