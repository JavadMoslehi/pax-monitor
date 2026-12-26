#include "app/i18n/text.h"
#include "pal/ui/pal_screen_io.h"
#include "app/ui/utility.h"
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
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"
//==================================================================================================

unsigned char s_rev1[] = {
0x03,
0x00,0x18, 
   0xfe,0xff,0x07,0x03,0x03,0x03,0x03,0x03,0x83,0xc3,0xc3,0xc0,0xe0,0xe0,0xe0,0xe0,
   0xfe,0xfe,0xfc,0xf8,0xf0,0xe0,0xc0,0x80,
0x00,0x18, 
   0xff,0xff,0x00,0x00,0x00,0x18,0x0e,0x0f,0x07,0x07,0x03,0x03,0x03,0x03,0x03,0x03,
   0x3b,0x3f,0x1f,0x0f,0xc7,0xc3,0x01,0x00,
0x00,0x18, 
   0x1f,0x3f,0x3c,0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
   0x30,0x30,0x30,0x38,0x3f,0x3f,0x00,0x00 
};
unsigned char s_success[] = {
0x05,
0x00,0x26,
   0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0xc0,0xe0,0xe0,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x26,
   0x00,0x00,0xfe,0xff,0x03,0x03,0x03,0x83,0x83,0x83,0x03,0x03,0x03,0x03,0x03,0x03,
   0x03,0x83,0xc0,0xf0,0xf8,0xfc,0x7e,0x1f,0x0f,0xe7,0xf3,0x01,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x26,
   0x00,0x00,0xff,0xff,0x00,0x00,0x00,0x07,0x0f,0x1f,0x3f,0xfe,0xfc,0xf8,0xe0,0xf8,
   0xfe,0xff,0x7f,0x1f,0x07,0x01,0x00,0x00,0x00,0xff,0xff,0x00,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x26,
   0x00,0x00,0xff,0xff,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x81,0x9f,0x9f,0x9f,0x9f,
   0x87,0x81,0x80,0x80,0x80,0x80,0x80,0x80,0xc0,0xff,0x7f,0x00,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x26,
   0x00,0x00,0x00,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
   0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
   0x00,0x00,0x00,0x00,0x00,0x00
};

unsigned char sConnect[] = {
	0x02,
	0x00,0x14, 
	0x00,0x00,0x00,0x00,0xfe,0x82,0x82,0x82,0x82,0x82,0x82,0x82,0x82,0x82,0xfe,0x00,
	0x00,0x00,0x00,0x00,
	0x00,0x14, 
	0x00,0x00,0x30,0x30,0x30,0x30,0x00,0x78,0x7b,0x7b,0x7b,0x78,0x00,0x30,0x30,0x30,
	0x30,0x00,0x00,0x00 
};
unsigned char s_saf_full_image[] = {
	0x02,
	0x00,0x0f, 
	0x00,0x00,0x00,0x00,0x20,0x30,0xf8,0xfc,0xf8,0x30,0x20,0x00,0x00,0x00,0x00,
	0x00,0x0f, 
	0x00,0x1e,0x10,0x10,0x10,0x10,0x17,0x17,0x17,0x10,0x10,0x10,0x10,0x1e,0x00 
};

unsigned char Question_Image[] = {
	0x02,
0x00,0x14, 
   0xff,0x01,0x01,0x01,0x01,0x01,0x01,0x79,0x7d,0xe5,0x85,0x35,0x39,0x01,0x01,0x01,
   0x01,0x01,0x01,0xff,
0x00,0x14, 
   0xff,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x80,0x98,0x9b,0x80,0x80,0x80,0x80,0x80,
   0x80,0x80,0x80,0xff 
};

unsigned char Cancle_Image[]={
   0x02,
   0x00,0x13, 
   0xff,0x01,0x01,0x01,0x01,0x19,0x39,0x71,0xe1,0xc1,0xe1,0x71,0x39,0x19,0x01,0x01,
   0x01,0x01,0xff,
   0x00,0x13, 
   0xff,0x80,0x80,0x80,0x80,0x8c,0x8e,0x87,0x83,0x81,0x83,0x87,0x8e,0x8c,0x80,0x80,
   0x80,0x80,0xff 
};

unsigned char message_image[]={
	0x02,
	0x00,0x14, 
	0xff,0x03,0x05,0x09,0x11,0x21,0x41,0x81,0x01,0x01,0x01,0x01,0x81,0x41,0x21,0x11,
	0x09,0x05,0x03,0xff,
	0x00,0x14, 
	0xff,0xe0,0xd0,0xc8,0xc4,0xc2,0xc1,0xc0,0xc1,0xc2,0xc2,0xc1,0xc0,0xc1,0xc2,0xc4,
    0xc8,0xd0,0xe0,0xff 
};

unsigned char m_s_curved_arrow_1[] = {
0x02,
0x00,0x10, 
   0x02,0x02,0x02,0x02,0x06,0x0e,0x3c,0xfc,0xf8,0xf8,0xe0,0x00,0x00,0x00,0x00,0x00,
   
0x00,0x10, 
   0x00,0x00,0x00,0x01,0x03,0x07,0x0f,0x1f,0x3f,0x7f,0x3f,0x1f,0x0f,0x07,0x03,0x00 
   
};
unsigned char ok_image[]={
	0x02,
0x00,0x13, 
   0xff,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x81,0xc1,0xe1,0x71,0x39,0x19,0x01,
   0x01,0x01,0xff,
0x00,0x13, 
   0xff,0xc0,0xc0,0xc0,0xc7,0xce,0xdc,0xce,0xc7,0xc3,0xc1,0xc0,0xc0,0xc0,0xc0,0xc0,
   0xc0,0xc0,0xff 
};
void show_messaege_caption(const char *title) {
	display_show_text_title(title);
}

int	dmg_show_image(unsigned char* i_pbyImageData, unsigned long i_dw_image_width, unsigned long i_dw_image_height, unsigned long i_dw_x_offset, unsigned long i_dw_y_offset) {
	pal_screen_cursor((unsigned char)i_dw_x_offset, (unsigned char)i_dw_y_offset);
	pal_screen_draw_logo(i_pbyImageData);
	return SUCCESSFULL;
}

int show_message_box_main(const char* szTitle, const char* szMessage, unsigned char i_by_message_type, icon_position_t icon_position, int n_dlg_type) {

	int gif_no = 0;
	//=============================================================================================================================

	screen_clear();
	//=============================================================================================================================
	if (icon_position == TOP) {
		switch (screen_is_color()) {
		case true:
			screen_show_string_on_center(3, szTitle);
			if (szMessage && szMessage[0] != '\0') {
				screen_show_string_on_center(4, szMessage);
			}
			break;
		case false:
			////TODO: This below line added by Moslehi======================================
			//screen_showStringOnCenter(2, (char*)pTitleCp);
			screen_show_string_on_center(1, szTitle);
			////============================================================================
			if (szMessage && szMessage[0] != '\0') {
				screen_show_string_on_center(2, szMessage);
			}
			break;
		}
	}
	else if (icon_position == BOTTOM) {
		screen_show_string_on_center(0, szTitle);
		if (szMessage && szMessage[0] != '\0') {
			screen_show_string_on_center(1, szMessage);
		}
	}
	else if (icon_position == UNKHOWN) {
		show_messaege_caption(szTitle);
		if (szMessage && szMessage[0] != '\0') {
			switch (screen_is_color()) {
			case true:
				screen_show_string_on_center(2, szMessage);
				break;
			case false:
				screen_show_string_on_center(1, szMessage);
				break;
			}
		}
	}
	//=============================================================================================================================
	{
		int n_width = 0;
		int n_height = 0;
		screen_get_size(&n_width, &n_height);
		if (i_by_message_type & MB_SUCCESSFULL) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("ok.jpg", 0);
				break;
			case false:
				screen_show_string_on_center(1, szTitle);
				dmg_show_image(s_success, (n_width / 2) - 14, n_height, 55, 4);
				break;
			}

		}
		else if (i_by_message_type & MB_SUCCESSFULL_NEW) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("icon_tran_ok.jpg", 0);
				break;
			case false:
				screen_show_string_on_center(1, szTitle);
				dmg_show_image(s_success, (n_width / 2) - 14, n_height, 55, 4);
				break;
			}


		}
		else if (i_by_message_type & MB_DATA_ENTRY) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("DataEntry_orange.jpg", 0);
				break;
			case false:
				break;
			}
		}
		else if (i_by_message_type & MB_WARRNING) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("warrning.jpg", 0);
				break;
			case false:
				screen_arabic_font_set_reverse_mode(1, 1);
				screen_show_string_on_center(0, TXT(WARNING));
				dmg_show_image(Cancle_Image, 0, 0, 0, 0);
				screen_arabic_font_set_reverse_mode(0, 0);
				break;
			}

		}
		else if (i_by_message_type & MB_ERROR) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("NotOk_1.jpg", 0);
				break;
			case false:
				screen_arabic_font_set_reverse_mode(1, 1);
				screen_show_string_on_center(0, TXT(WARNING));
				dmg_show_image(Cancle_Image, 0, 0, 0, 0);
				screen_arabic_font_set_reverse_mode(0, 0);
				break;
			}




			//dmgShowImage(Cancle_Image, (nWidth / 2 ) - 8 ,  nHeight , 0 , 0);
		}
		else if (i_by_message_type & MB_WAITING) {
			switch (screen_is_color()) {
			case true:
				gif_no = pal_screen_start_animation((n_width / 2) - 14, n_height, "connecting.gif");
				break;
			case false:
				break;
			}


		}
		else if (i_by_message_type & MB_LOADING) {
			if (icon_position == BOTTOM) {
				gif_no = pal_screen_start_animation(n_width - 20, n_height, "loading.gif");
			}
		}
		else if (i_by_message_type & MB_REVERSAL_SUCCESSFULL) {
			bmp_draw_icon_image("ok.jpg", 0);
		}
	}
	//=============================================================================================================================
	if (n_dlg_type == DIALOG_SHOW_NO_SLEEP) {
		return (gif_no);
	}
	else if (n_dlg_type == DIALOG_SHOW_SLEEP) {
		timer_create_delay(1500);
		return (gif_no);
	}
	else if (n_dlg_type == DIALOG_SHOW_ANY_KEY) {
		(void)keyboard_get_key_with_timer(&g_menu_timer);
		return (gif_no);
	}
	return (gif_no);
}


int show_message_box(const char* szTitle, const char* szMessage, unsigned char i_by_message_type, icon_position_t icon_position, int n_dlg_type) {

	int gif_no = 0;
	//=============================================================================================================================

	screen_clear();
	//=============================================================================================================================
	if (icon_position == TOP) {
		switch (screen_is_color()) {
		case true:
			screen_show_string_on_center(3, szTitle);
			if (szMessage && szMessage[0] != '\0') {
				screen_show_string_on_center(4, szMessage);
			}
			break;
		case false:
			////TODO: This below line added by Moslehi======================================
			//screen_showStringOnCenter(2, (char*)pTitleCp);
			screen_show_string_on_center(1, szTitle);
			////============================================================================
			if (szMessage && szMessage[0] != '\0') {
				screen_show_string_on_center(2, szMessage);
			}
			break;
		}
	}
	else if (icon_position == BOTTOM) {
		screen_show_string_on_center(0, szTitle);
		if (szMessage && szMessage[0] != '\0') {
			screen_show_string_on_center(1, szMessage);
		}
	}
	else if (icon_position == UNKHOWN) {
		show_messaege_caption(szTitle);
		if (szMessage && szMessage[0] != '\0') {
			switch (screen_is_color()) {
			case true:
				screen_show_string_on_center(2, szMessage);
				break;
			case false:
				screen_show_string_on_center(1, szMessage);
				break;
			}
		}
	}
	//=============================================================================================================================
	{
		int n_width = 0;
		int n_height = 0;
		screen_get_size(&n_width, &n_height);
		if (i_by_message_type & MB_SUCCESSFULL) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("ok.jpg", 0);
				break;
			case false:
				screen_show_string_on_center(1, szTitle);
				dmg_show_image(s_success, (n_width / 2) - 14, n_height, 55, 4);
				break;
			}

		}
		else if (i_by_message_type & MB_SUCCESSFULL_NEW) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("icon_tran_ok.jpg", 0);
				break;
			case false:
				screen_show_string_on_center(1, szTitle);
				dmg_show_image(s_success, (n_width / 2) - 14, n_height, 55, 4);
				break;
			}


		}
		else if (i_by_message_type & MB_DATA_ENTRY) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("DataEntry_orange.jpg", 0);
				break;
			case false:
				break;
			}
		}
		else if (i_by_message_type & MB_WARRNING) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("warrning.jpg", 0);
				break;
			case false:
				screen_arabic_font_set_reverse_mode(1, 1);
				screen_show_string_on_center(0, TXT(WARNING));
				dmg_show_image(Cancle_Image, 0, 0, 0, 0);
				screen_arabic_font_set_reverse_mode(0, 0);
				break;
			}

		}
		else if (i_by_message_type & MB_ERROR) {
			switch (screen_is_color()) {
			case true:
				bmp_draw_icon_image("NotOk_1.jpg", 0);
				break;
			case false:
				screen_arabic_font_set_reverse_mode(1, 1);
				screen_show_string_on_center(0, TXT(WARNING));
				dmg_show_image(Cancle_Image, 0, 0, 0, 0);
				screen_arabic_font_set_reverse_mode(0, 0);
				break;
			}




			//dmgShowImage(Cancle_Image, (nWidth / 2 ) - 8 ,  nHeight , 0 , 0);
		}
		else if (i_by_message_type & MB_WAITING) {
			switch (screen_is_color()) {
			case true:
				gif_no = pal_screen_start_animation((n_width / 2) - 14, n_height, "connecting.gif");
				break;
			case false:
				break;
			}


		}
		else if (i_by_message_type & MB_LOADING) {
			if (icon_position == BOTTOM) {
				gif_no = pal_screen_start_animation(n_width - 20, n_height, "loading.gif");
			}
		}
		else if (i_by_message_type & MB_REVERSAL_SUCCESSFULL) {
			bmp_draw_icon_image("ok.jpg", 0);
		}
	}
	//=============================================================================================================================
	switch (n_dlg_type) {
	case DIALOG_SHOW_SLEEP:
		timer_create_delay(1500);
		break;
	case DIALOG_SHOW_ANY_KEY:
		(void)keyboard_get_key_with_timer(&g_menu_timer);
		break;
	case DIALOG_SHOW_NO_SLEEP:
	default:
		break;
	}
	return (gif_no);
}
