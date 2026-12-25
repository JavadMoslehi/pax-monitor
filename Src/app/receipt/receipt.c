#include "app/menu/raster_view.h"
#include "app/i18n/text.h"
#include "service/card_data.h"
#include "service/payment_switch.h"
#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"
#include "pal/ui/pal_screen_io.h"
#include "app/base/primitive_types.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/ascii.h"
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
#include "app/receipt/receipt.h"
#include "pal/device/pal_system.h"
#include "pal/device/pal_keyboard.h"
#include "hps/memory/hps_mempool.h"
//=============================================================================================================
//#include "../Inc/cnv_chr.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"

void reciept_paper_print_title_and_response_code(transaction_t *transaction, int n_print_number);
void printform_print72_hours(transaction_t *transaction);

/* Forward declarations in receipt.c */
bool printform_print_purchase_successful(transaction_t* pTranInfo, int n_print_number);
bool printform_print_purchase(transaction_t* pTranInfo, int n_print_number);
bool printform_print_billpayment(transaction_t* transaction, char b_store);
bool reciept_paper_print_normal_charge(transaction_t* transaction, int n_print_number);
bool reciept_paper_print_direct_charge(transaction_t* transaction, int n_print_number);
bool reciept_paper_print_account_balance(transaction_t* pTranInfo);
bool printform_print_balance(transaction_t* pTranInfo);
bool printform_print_reversal(transaction_t* lpTran);
bool pv_is_printing_header(transaction_t* transaction);
bool pv_is_printing_remnent(transaction_t* transaction);
void printform_print_response_code(transaction_t* transaction);
void printform_print_brand_footer(void);





int prePrintFlag = false;
bool repscroll_HeaderMustPrint = false ;
void reciept_paper_print_signal_strength() {
	wl_status_t mobile_status;
	char bars[2];
	//int wifiSignal;
	hps_cstr_field(Result, 63);
	hps_cstr_copy(Result, sizeof(Result), TXT(SIGNAL_STRENGTH));
	switch (terminal_config_get_connection_type())	{
	case CONNECTION_TYPE_GPRS:
		wl_get_status(&mobile_status);
		if (!mobile_status.signal_valid || mobile_status.signal_bars > 5u) break;
        bars[0] = (char)('0' + mobile_status.signal_bars);
        bars[1] = '\0';
        hps_cstr_append(Result, sizeof(Result), bars);
        printer_print_line(Result, 'C');
        break;

	//case CONNECTION_TYPE_WIFI:
	//	wifiSignal=WifiCheck(NULL);
	//	switch (wifiSignal)
	//	{
	//	case 1:
	//		strcat(Result, "1");
	//		printer_PrintLine(Result, 'C');
	//		break;
	//	case 2:
	//		strcat(Result, "2");
	//		printer_PrintLine(Result, 'C');
	//		break;
	//	case 3:
	//		strcat(Result, "3");
	//		printer_PrintLine(Result, 'C');
	//		break;
	//	default:
	//		break;
	//	}

	//	break;
	default:
		break;
	}


}
void reciept_paper_print_battery_status(void) {

	hps_cstr_field(BatteryLevel, 95);
	unsigned char battery_status;

	hps_cstr_copy(BatteryLevel, sizeof(BatteryLevel), TXT(BATTERY_LEVEL));
	battery_status = pal_system_battery_level();
	switch (battery_status) {
	case 0:
		hps_cstr_append(BatteryLevel, sizeof(BatteryLevel), TXT(LOW_BATTERY));
		hps_cstr_append(BatteryLevel, sizeof(BatteryLevel), TXT(TERMINAL_BATTERY));
		printer_print_line(BatteryLevel, 'C');
		break;
	case 1:
		hps_cstr_append(BatteryLevel, sizeof(BatteryLevel), "%25");
		printer_print_line(BatteryLevel, 'C');
		break;
	case 2:
		hps_cstr_append(BatteryLevel, sizeof(BatteryLevel), "%50");
		printer_print_line(BatteryLevel, 'C');
		break;
	case 3:
		hps_cstr_append(BatteryLevel, sizeof(BatteryLevel), "%75");
		printer_print_line(BatteryLevel, 'C');
		break;
	case 4:
	case 6:
		hps_cstr_append(BatteryLevel, sizeof(BatteryLevel), "%100");
		printer_print_line(BatteryLevel, 'C');
		break;
	case 5:
		hps_cstr_append(BatteryLevel, sizeof(BatteryLevel), TXT(BATTERY_CHARGING));
		printer_print_line(BatteryLevel, 'C');
		break;
	default:
		break;
	}
}
void reciept_paper_print_connection_type(void) {
	hps_cstr_field(conection_type, 127);

	hps_cstr_copy(conection_type, sizeof(conection_type), TXT(CONNECT_USING));
	switch (terminal_config_get_connection_type())
	{
	case CONNECTION_TYPE_GPRS:

		hps_cstr_append(conection_type, sizeof(conection_type), TXT(MOBILE_DATA));
		printer_print_line(conection_type, 'C');
		break;
	case CONNECTION_TYPE_HDLC:
		hps_cstr_append(conection_type, sizeof(conection_type), TXT(DIAL_UP));
		printer_print_line(conection_type, 'C');
		break;
	case CONNECTION_TYPE_LAN:
		hps_cstr_append(conection_type, sizeof(conection_type), TXT(ETHERNET));
		//strcat(conectionType, "Connection Type LAN");
		printer_print_line(conection_type, 'C');
		break;
	case CONNECTION_TYPE_WIFI:
		hps_cstr_append(conection_type, sizeof(conection_type), TXT(WI_FI_2));
		printer_print_line(conection_type, 'C');
		break;
	default:
		break;
	}
}
void reciept_paper_print_pin_requirement(transaction_t*current_transaction) {
	hps_vec_storage(buffer, uint8_t, 128) = { 0 };
	if (transaction_is_kahroba(current_transaction)) {
		hps_cstr_copy_unbounded(buffer, TXT(TRANSACTION));
		hps_cstr_append_unbounded(buffer, " ");
		hps_cstr_append_unbounded(buffer, TXT(CONTACTLESS));
		hps_cstr_append_unbounded(buffer, " ");
		if (transaction_kahroba_get_pin_requirement(current_transaction)) {
		hps_cstr_append_unbounded(buffer, TXT(WITH_PIN));
		}
		else {
			hps_cstr_append_unbounded(buffer, TXT(WITHOUT_PIN));
		}
	}
	else {
		hps_cstr_copy_unbounded(buffer, TXT(TRANSACTION));
		hps_cstr_append_unbounded(buffer, " ");
		hps_cstr_append_unbounded(buffer, TXT(MAGNETIC));
		hps_cstr_append_unbounded(buffer, " ");
			hps_cstr_append_unbounded(buffer, TXT(WITH_PIN));
	}


	
	printer_print_line(buffer, 'C');
}

void reciept_paper_print_picc_status(int PiccStatus) {
	hps_cstr_field(picc_result, 127);
	
	hps_cstr_copy(picc_result, sizeof(picc_result), TXT(CONTACTLESS_CARD_TEST));
	switch (PiccStatus)
	{
	case PICC_OK:
		hps_cstr_append(picc_result, sizeof(picc_result), TXT(CARD_DETECTED));
		printer_print_line(picc_result, 'C');
		break;
	case PICC_NOT_OK:
		hps_cstr_append(picc_result, sizeof(picc_result), TXT(CARD_NOT_DETECTED));
		printer_print_line(picc_result, 'C');
		break;
	case PICC_CANCELED:
		hps_cstr_append(picc_result, sizeof(picc_result), TXT(TEST_CANCELED));
		printer_print_line(picc_result, 'C');
		break;
	case PICC_NOT_EXIST:
		hps_cstr_append(picc_result, sizeof(picc_result), TXT(NO_CONTACTLESS_READER));
		printer_print_line(picc_result, 'C');
		break;
	default:
		break;
	}
}

int print_init_font(void) {
	uint32_t id = font_open_file("PRNFONT.FONT");
	if (pal_font_handle_is_valid(id)) {
		font_select_raw(FONT_TARGET_PRINTER, id, FONT_SIZE_08);
	} else if (g_printer_font_handle != 0u) {
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
	}
	printer_arabic_font_initialize();
	printer_arabic_set_align(PAL_TEXT_ALIGN_CENTER);
	return 1;
}

bool printform_print_force(bool b_ui, bool b_feed) {
	int b_ret = false;
	unsigned char result = 0;
	print_init_font();
	while (!b_ret) {
		if (b_ui) {
			ui_show_pick_your_receipt_up();
		}
		if (b_feed) {
			printer_feed_paper();
			b_feed = false;
		}
		b_ret = printer_flush(&result);
		if (!b_ret) {
			switch (result) {
			case 0x02:
				if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TXT(OUT_OF_PAPER), TXT(TRY_AGAIN))) {
					printer_initialize();
					return b_ret;
				}
				break;
			case 0x08:
				if (!ui_show_dialog(DIALOG_PLS_WAIT, 2, TXT(PRINTER_OVERHEATED), TXT(PLEASE_WAIT))) {
					printer_initialize();
					return b_ret;
				}
				break;
			default:
				if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TXT(RECEIPT_PRINT_FAILED), TXT(TRY_AGAIN))) {
					printer_initialize();
					return b_ret;
				}
				break;
			}
		}
	}
	printer_initialize();
	return b_ret;
}
void reciept_paper_print_rrn_and_trace_number(const transaction_t* pti) {
	hps_cstr_define(buffer, 99);
	//int err = pti->CommunicationError;
	int err = 0;

	if (hps_cstr_length(pti->reference.rrn) > 0) {
		int i = 0;
		hps_cstr_define(ref_temp, 12);
		hps_cstr_copy(ref_temp, sizeof(ref_temp), pti->reference.rrn);
		while (ref_temp[i] == '0') {
			i++;
			if (i == hps_cstr_length(ref_temp) || i == 13) {
				err = -1;
				break;
			}
		}
	}
	else
		err = -1;

	if (err != 0) {
		hps_zero_obj(buffer);
		hps_cstr_format(buffer, sizeof(buffer), "%d", pti->reference.stan);
		printform_print_field(TXT(TRACE_2), buffer);
	}
	else {
		if (g_terminal_two_line_status == 0x00) {
			hps_zero_obj(buffer);
			hps_cstr_format(buffer, sizeof(buffer), "%d / %s", pti->reference.stan, pti->reference.rrn);
			printform_print_field(TXT(TRACE_NUMBER), buffer);
		}
		else if (g_terminal_two_line_status == 0x01) {
			printform_print_field(TXT(REFERENCE_NUMBER), (char *)pti->reference.rrn);
			hps_zero_obj(buffer);
			hps_cstr_format(buffer, sizeof(buffer), "%d", pti->reference.stan);
			printform_print_field(TXT(TRACE_2), buffer);
		}
	}
}
void printform_print_current_date_time() {
	hps_cstr_field(buffer, 255);
	hps_cstr_field(time_text, 63);
	hps_cstr_field(date_text, 63);
	int len;
	int len2;
	int len3;


	//char buffTime[32];
	//char buffDate[128];
	//char tmp[3] = { 0 };



	hps_datetime_t gregorianDateTime;
	hps_datetime_t persianDateTime;

	

	hps_zero_obj(gregorianDateTime);
	hps_zero_obj(persianDateTime);

	terminal_get_date_time(&gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&persianDateTime, &gregorianDateTime);
	//sprintf(buffDate, "%2.2d/%2.2d/%4.4d", persianDateTime.Day, persianDateTime.Month, persianDateTime.Year);
	//sprintf(buffTime, "%2.2d:%2.2d", gregorianDateTime.Hour, gregorianDateTime.Minute);

	//sprintf(szTime, "%2.2d:%2.2d", gregorianDateTime.hour, gregorianDateTime.minute);
	hps_cstr_format(time_text, sizeof(time_text), "%2.2d:%2.2d:%2.2d", gregorianDateTime.hour, gregorianDateTime.minute, gregorianDateTime.second);
	hps_cstr_format(date_text, sizeof(date_text), "%2.2d/%2.2d/%4.4d", persianDateTime.day, persianDateTime.month, persianDateTime.year);
	len =  printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)date_text);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)time_text);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	hps_cstr_copy(buffer, sizeof(buffer), date_text);
	while (len + len2 + len3 < 380) {
		hps_cstr_append(buffer, sizeof(buffer), "\x20");
		len += len3;
	}
	hps_cstr_append(buffer, sizeof(buffer), time_text);

	printer_print_line(buffer, 'C');
}
void reciept_paper_print_date_time(const transaction_t* pti) {
	hps_cstr_field(buffer, 255);
	hps_cstr_field(time, 63);
	hps_cstr_field(date, 63);
	int len1;
	int len2;
	int len3;

	hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d:%2.2d", pti->date_time.gregorian.hour, pti->date_time.gregorian.minute, pti->date_time.gregorian.second);
	hps_cstr_format(date, sizeof(date), "%2.2d/%2.2d/%4.4d", pti->date_time.solar.day, pti->date_time.solar.month, pti->date_time.solar.year);
	len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)date);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)time);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	hps_cstr_copy(buffer, sizeof(buffer), date);
	while (len1 + len2 + len3 < 380) {
		hps_cstr_append(buffer, sizeof(buffer), "\x20");
		len1 += len3;
	}
	hps_cstr_append(buffer, sizeof(buffer), time);
	printer_print_line(buffer, 'C');
}
void printform_print_current_date_time_legacy(void) {
	hps_cstr_field(buffer, 255);
	hps_cstr_field(time_text, 63);
	hps_cstr_field(date_text, 63);
	int len1;
	int len2;
	int len3;



	hps_datetime_t gregorianDataTime;
	hps_datetime_t solarDateTime;

	terminal_get_date_time(&gregorianDataTime);
	date_time_convert_date_from_gregorian_to_persian(&solarDateTime, &gregorianDataTime);

	hps_cstr_format(time_text, sizeof(time_text), "%2.2d:%2.2d:%2.2d", gregorianDataTime.hour, gregorianDataTime.minute, gregorianDataTime.second);
	hps_cstr_format(date_text, sizeof(date_text), "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year);
	len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)date_text);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)time_text);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	hps_cstr_copy(buffer, sizeof(buffer), date_text);
	while (len1 + len2 + len3 < 380) {
		hps_cstr_append(buffer, sizeof(buffer), "\x20");
		len1 += len3;
	}
	hps_cstr_append(buffer, sizeof(buffer), time_text);

	printer_print_line(buffer, 'C');
}
void printform_print_line_resource(const char *text, char align) {
	if (text && text[0] != '\0') {
		printer_print_line(text, align);
	}
}

void printform_print_solid_line(void) {
	hps_cstr_field(sz_line, 49);
	hps_memset(sz_line, '-', 50);
	sz_line[printer_get_length_width()] = '\0';
	printer_print_line(sz_line, 'C');
}
void printform_print_field2(const char *label, char *value) {
    hps_cstr_field(text, 127);
    const char *name = label ? label : "";
    size_t width = (size_t)printer_get_length_width();
    size_t length = printer_text_columns(name) + printer_text_columns(value) + 1u;
    char separator = name[0] ? ':' : ' ';

    if (length > width || hps_cstr_length(name) + hps_cstr_length(value) + (width - length) + 2u > sizeof(text)) {
        printform_print_field(label, "");
        printform_print_field(NULL, value);
        return;
    }
    hps_cstr_format(text, sizeof(text), "%s%c%*s%s", name, separator, (int)(width - length), "", value);
    printer_print_line(text, 'R');
}

static void printform_print_aligned_field(const char *label, const char *value, bool reverse) {
    hps_cstr_field(text, 511);
    const char *name = label ? label : "";
    int width = reverse ? 370 : 380;
    int space_width = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)" ");
    int text_width = printer_arabic_get_string_width_based_on_current_printer_font((const unsigned char *)name)
        + printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)":")
        + printer_arabic_get_string_width_based_on_current_printer_font((const unsigned char *)value);
    int spaces = 0;

    if (space_width > 0 && text_width + space_width < width) {
        spaces = (width - text_width - 1) / space_width;
    }
    hps_cstr_format(text, sizeof(text), "%s:%*s%s", name, spaces, "", value);
    if (reverse) {
        printer_print_line_rev(text);
    } else {
        printer_print_line(text, 'R');
    }
}

void printform_print_field(const char *label, char *value) {
    printform_print_aligned_field(label, value, false);
}

static void receipt_print_time_terminal(char *value)
{
    const char *label = TXT(TIME_TERM);
    hps_cstr_define(line, 127);
    font_select(FONT_TARGET_PRINTER, FONT_SIZE_32);
    hps_cstr_format(line, sizeof(line), "%s: %s", label, value);
    if (printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)line) > 370)
        font_select(FONT_TARGET_PRINTER, FONT_SIZE_24);
    printform_print_aligned_field(label, value, false);
    font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
}

void printform_print_field_reverse(const char *label, char *value) {
    printform_print_aligned_field(label, value, true);
}

void str_pad_with_space(char* io_lpszText, uint16_t i_wLen) {
	hps_cstr_define(tmp, 31);
	int len = hps_cstr_length(io_lpszText);
	if ((len >= i_wLen) || (i_wLen == 0))
		return;
	hps_memset(tmp, ' ', i_wLen);
	hps_memcpy(tmp + (i_wLen - len), io_lpszText, len);
	tmp[i_wLen] = 0;
	hps_cstr_copy_unbounded(io_lpszText, tmp);
}

static void receipt_merchant_text(char *out, size_t capacity, const char *raw)
{
    if (!payment_switch.merchant_utf8(raw, out, capacity)) {
        hps_cstr_copy(out, capacity, raw ? raw : "");
        font_convert_legacy_text(out, -1, true);
    }
    str_trim_space(out);
}

void printform_print_header(const char* terminal_id_text) {
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintHeader()");
	hps_cstr_define(buffer, 255);
	hps_cstr_define(tmp1, 99);
	hps_cstr_define(tmp2, 99);

	const char* szFieldUtf8 = NULL;
	int n_field = -1;


	switch ((terminal_config_get_sub_length_business_id() > 0)) {
	case true:
	{
		//if (strcmp(terminalConfig.terminal1Id, szTerminalID)
		//	&&
		//	strcmp(terminalConfig.voucherId, szTerminalID)) {
		//	strcpy(buffer, terminalConfig.merchant1Name);
		//	/* already CP1256 */
		//	printer_PrintLine(buffer, 'C');
		//}


		receipt_merchant_text(tmp2, sizeof(tmp2), terminal_config_get_merchant_name(terminal_id_text));
		if (*terminal_config_get_merchant_phone_number(terminal_id_text)) {
			hps_cstr_copy(tmp1, sizeof(tmp1), terminal_config_get_merchant_phone_number(terminal_id_text));
			str_trim_space(tmp1);
			font_convert_legacy_text(tmp1, -1, false);
			if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) < 30) {
				hps_cstr_format(buffer, sizeof(buffer), "%s-%s", tmp2, tmp1);
			}
			else {
				hps_cstr_format(buffer, sizeof(buffer), "%s", tmp2);
				//sprintf(buffer, "%s-%s", tmp2  + (30 - strlen(tmp1) - strlen("-")), tmp1);
			}
		}
		else {
			//sprintf(buffer, "%s", tmp2);

			hps_cstr_define(temporary, 99);
			
			hps_cstr_copy(temporary, sizeof(temporary), terminal_config_get_main_merchant_phone_number());
			str_trim_space(temporary);
			font_convert_legacy_text(temporary, -1, false);




			if ((hps_cstr_length(tmp2) + hps_cstr_length(temporary)) < 30) {
				hps_cstr_format(buffer, sizeof(buffer), "%s-%s", tmp2, temporary);
			}
			else {
				hps_cstr_format(buffer, sizeof(buffer), "%s", tmp2);
				//sprintf(buffer, "%s-%s", tmp2  + (30 - strlen(tmp1) - strlen("-")), tmp1);
			}
		}
		//=========================================================================================================================
		printer_print_line(buffer, 'C');
		//=========================================================================================================================
		if (*terminal_config_get_merchant_phone_number(terminal_id_text)) {
			if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) >= 30) {
				hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_phone_number(terminal_id_text));

				szFieldUtf8 = TXT(MERCHANT_PHONE);
			}
		}
		else if (*terminal_config_get_merchant_postal_code(terminal_id_text)) {
			hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_postal_code(terminal_id_text));

			szFieldUtf8 = TXT(POSTAL_CODE);
		}
		//else if (*terminalConfig_getMerchantAdderss(szTerminalID)) {
		//	strcpy(buffer, terminalConfig_getMerchantAdderss(szTerminalID));
		//	/* already CP1256 */
		//	szFieldUtf8 = "Address";
		//}
		if (szFieldUtf8 != NULL) {
		printform_print_field(szFieldUtf8, buffer);
	}
	}
	break;
	case false:
	{
		if (hps_cstr_compare(terminal_config_get_main_terminal_id(), terminal_id_text)
			&&
			hps_cstr_compare(terminal_config_get_charge_terminal_id(), terminal_id_text)) {
			receipt_merchant_text(buffer, sizeof(buffer), terminal_config_get_main_merchant_name());

			printer_print_line(buffer, 'C');
		}

		receipt_merchant_text(tmp2, sizeof(tmp2), terminal_config_get_merchant_name(terminal_id_text));

		if (*terminal_config_get_merchant_phone_number(terminal_id_text)) {
			hps_cstr_copy(tmp1, sizeof(tmp1), terminal_config_get_merchant_phone_number(terminal_id_text));
			str_trim_space(tmp1);
			font_convert_legacy_text(tmp1, -1, false);
			if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) < 30) {
				hps_cstr_format(buffer, sizeof(buffer), "%s-%s", tmp2, tmp1);
			}
			else {
				hps_cstr_format(buffer, sizeof(buffer), "%s", tmp2);
			}
		}
		else {
			hps_cstr_format(buffer, sizeof(buffer), "%s", tmp2);
		}

		//strcpy(tmp1, terminalConfig.merchant1TelePhoneNumber);
		//strTrimSpace(tmp1);
		//font_convert_legacy_text(tmp1, -1, false);

		//=========================================================================================================================
		printer_print_line(buffer, 'C');
		//=========================================================================================================================
		if (*terminal_config_get_merchant_phone_number(terminal_id_text)) {
			if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) >= 30) {
				hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_phone_number(terminal_id_text));

				szFieldUtf8 = TXT(MERCHANT_PHONE);
			}
		}
		else if (*terminal_config_get_merchant_postal_code(terminal_id_text)) {
			hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_postal_code(terminal_id_text));

			szFieldUtf8 = TXT(POSTAL_CODE);
		}
		else if (*terminal_config_get_merchant_adderss(terminal_id_text)) {
			hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_adderss(terminal_id_text));

			szFieldUtf8 = TXT(ADDRESS);
		}
		if (szFieldUtf8 != NULL) {
		printform_print_field(szFieldUtf8, buffer);
	}
	}
	break;
	}
}

void printer_print_transaction_title(const char* sz_text) {
	switch (terminal_config_get_paper_reciept_high_light_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_print_line_rev(sz_text);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printer_print_line(sz_text, 'C');
		break;
	}
}
void reciept_paper_print_terminal_id(transaction_t* pti) {
	hps_cstr_define(sz_term_id, 63);
	hps_cstr_define(sz_temp, 63);
	short n_shift = pti->receipt.shift_number;

	if (pti)
		hps_cstr_copy(sz_term_id, sizeof(sz_term_id), pti->terminal_id);
	else
		hps_cstr_copy(sz_term_id, sizeof(sz_term_id), terminal_config_get_main_terminal_id());

	hps_cstr_copy(sz_temp, sizeof(sz_temp), sz_term_id);
	font_convert_legacy_text(sz_temp, -1, false);
	if (terminal_config_get_shift_printing_status() == true) {
		hps_cstr_define(buffer, 63);
		if (!n_shift) {
			//if (0 == terminalConfig_getMerchantCurrentShift(szTermId)->shiftNumber)
			//	merchant_LoadCurrentShift(szTermId);
			n_shift = terminal_config_get_merchant_current_shift(sz_term_id)->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			hps_cstr_format(buffer, sizeof(buffer), "%s/%d", sz_temp, n_shift);
		}
		printform_print_field(TXT(TERMINAL_SHIFT), buffer);
	}
	else
		printform_print_field(TXT(TERMINAL), sz_temp);
}
void reciept_paper_print_terminal_id_and_date_time_1(transaction_t* transaction) {
	hps_datetime_t gregorianDateTime = { 0 };
	hps_datetime_t solarDateTime = { 0 };
	(transaction == NULL) ? (terminal_get_date_time(&gregorianDateTime), date_time_convert_date_from_gregorian_to_persian(&solarDateTime, &gregorianDateTime)) : (false);
	//================================================================================================================
	hps_cstr_define(temporary, 100);
	//================================================================================================================
	hps_cstr_field(terminal_id, 63);
	hps_zero_obj(terminal_id);
	(transaction == NULL) ? (hps_cstr_copy(terminal_id, sizeof(terminal_id), terminal_config_get_main_terminal_id())) : (hps_cstr_copy(terminal_id, sizeof(terminal_id), transaction->terminal_id));
	hps_cstr_copy(temporary, sizeof(temporary), terminal_id);
	font_convert_legacy_text(temporary, -1, false);
	//================================================================================================================
	hps_cstr_define(time, 63);
	hps_zero_obj(time);
	switch (terminal_config_get_shift_printing_status()) {
	case true:
		(transaction == NULL) ?
			(hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minute))
			:
			(hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d", transaction->date_time.solar.hour, transaction->date_time.solar.minute))
			;
		break;
	case false:
		(transaction == NULL) 
			?
			(hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minute, solarDateTime.second))
			:
			(hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d:%2.2d", transaction->date_time.solar.hour, transaction->date_time.solar.minute, transaction->date_time.solar.second));
		
		break;
	}
	//===========================================================================================================================================
	hps_cstr_define(date, 63);
	hps_zero_obj(date);
	(transaction == NULL) 
		?
		(hps_cstr_format(date, sizeof(date), "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year))
		:
		(hps_cstr_format(date, sizeof(date), "%2.2d/%2.2d/%4.4d", transaction->date_time.solar.day, transaction->date_time.solar.month, transaction->date_time.solar.year));
	;
	//================================================================================================================

	//================================================================================================================
	if (terminal_config_get_shift_printing_status()==true) {
		hps_cstr_define(buffer, 63);
		//-------------------------------------------print terminlId---------------------------------------------------
		hps_zero_obj(buffer);
		short n_shift = (transaction == NULL) ? (0) : (transaction->receipt.shift_number);
		if (!n_shift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			n_shift = terminal_config_get_merchant_current_shift(terminal_id)->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			hps_cstr_format(buffer, sizeof(buffer), "%s/%d", temporary, n_shift);
		}
		printform_print_field(TXT(TERMINAL_SHIFT), buffer);
		//-------------------------------------------print dateTime----------------------------------------------------
		hps_zero_obj(buffer);
		int len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)date);
		int len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)time);
		int len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)"\x20");

		hps_cstr_copy(buffer, sizeof(buffer), date);
		while (len1 + len2 + len3 < 380) {
			hps_cstr_append(buffer, sizeof(buffer), "\x20");
			len1 += len3;
		}
		hps_cstr_append(buffer, sizeof(buffer), time);

		printer_print_line(buffer, 'C');
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		hps_cstr_field(buffer, 63);
		hps_zero_obj(buffer);
		hps_cstr_format(buffer, sizeof(buffer), "%s-%s-%s", time, date, terminal_id);//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		receipt_print_time_terminal(buffer);
	}
}
void reciept_paper_print_terminal_id_and_date_time(transaction_t* transaction) {
	hps_datetime_t gregorianDateTime = { 0 };
	hps_datetime_t solarDateTime = { 0 };
	(transaction == NULL) ? (terminal_get_date_time(&gregorianDateTime), date_time_convert_date_from_gregorian_to_persian(&solarDateTime, &gregorianDateTime)) : (false);
	//================================================================================================================
	hps_cstr_define(temporary, 100);
	//================================================================================================================
	hps_cstr_field(terminal_id, 63);
	hps_zero_obj(terminal_id);
	(transaction == NULL) ? (hps_cstr_copy(terminal_id, sizeof(terminal_id), terminal_config_get_main_terminal_id())) : (hps_cstr_copy(terminal_id, sizeof(terminal_id), transaction->terminal_id));
	hps_cstr_copy(temporary, sizeof(temporary), terminal_id);
	font_convert_legacy_text(temporary, -1, false);
	//================================================================================================================
	hps_cstr_define(time, 63);
	hps_zero_obj(time);
	switch (terminal_config_get_shift_printing_status()) {
	case true:
		(transaction == NULL) ?
			(hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minute))
			:
			(hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d", transaction->date_time.solar.hour, transaction->date_time.solar.minute))
			;
		break;
	case false:
		(transaction == NULL) 
			?
			//(sprintf(time, "%2.2d:%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minute, solarDateTime.second))
			(hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minute))
			:
			//(sprintf(time, "%2.2d:%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minute, transaction->solarDateTime.second));
			(hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d", transaction->date_time.solar.hour, transaction->date_time.solar.minute));
		
		break;
	}
	//===========================================================================================================================================
	hps_cstr_define(date, 63);
	hps_zero_obj(date);
	(transaction == NULL) 
		?
		(hps_cstr_format(date, sizeof(date), "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year))
		:
		(hps_cstr_format(date, sizeof(date), "%2.2d/%2.2d/%4.4d", transaction->date_time.solar.day, transaction->date_time.solar.month, transaction->date_time.solar.year));
	;
	//================================================================================================================

	//================================================================================================================
	if (terminal_config_get_shift_printing_status()==true) {
		hps_cstr_define(buffer, 63);
		//-------------------------------------------print terminlId---------------------------------------------------
		hps_zero_obj(buffer);
		short n_shift = transaction->receipt.shift_number;
		if (!n_shift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			n_shift = terminal_config_get_merchant_current_shift(terminal_id)->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			hps_cstr_format(buffer, sizeof(buffer), "%s/%d", temporary, n_shift);
		}
		printform_print_field(TXT(TERMINAL_SHIFT), buffer);
		//-------------------------------------------print dateTime----------------------------------------------------
		reciept_paper_print_date_time(transaction);
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		hps_cstr_field(buffer, 63);
		hps_zero_obj(buffer);
		hps_cstr_format(buffer, sizeof(buffer), "%s/%s-%s", terminal_id, time, date );//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		receipt_print_time_terminal(buffer);
	}
}
//This is better
void reciept_paper_print_merchant_id(transaction_t* transaction) {
	hps_cstr_define(merchant_id, 63);
	hps_cstr_define(temporary, 63);
	short n_shift = transaction->receipt.shift_number;

	if (transaction != NULL)
		hps_cstr_copy(merchant_id, sizeof(merchant_id), transaction->merchant_id);
	else
		hps_cstr_copy(merchant_id, sizeof(merchant_id), terminal_config_get_main_merchant_id());

	hps_cstr_copy(temporary, sizeof(temporary), merchant_id);
	font_convert_legacy_text(temporary, -1, false);
	if (terminal_config_get_shift_printing_status()==true) {
		hps_cstr_define(buffer, 63);
		if (!n_shift) {
			//if (0 == terminalConfig_getMerchantCurrentShift(merchantId)->shiftNumber)
			//	merchant_LoadCurrentShift(merchantId);
			n_shift = terminal_config_get_merchant_current_shift(merchant_id)->shift_number;
		}
		hps_cstr_format(buffer, sizeof(buffer), "%s/%d", temporary, n_shift);
		printform_print_field(TXT(SHIFT_REPORT_2), buffer);
	}
	else {
		printform_print_field(TXT(MERCHANT), temporary);
	}
}

//This is main function for voucher id in isoNormalCharge
void reciept_paper_print_voucher_id(transaction_t* transaction) {
	hps_cstr_define(sz_temp, 63);

	hps_cstr_copy(sz_temp, sizeof(sz_temp), terminal_config_get_charge_terminal_id());
	font_convert_legacy_text(sz_temp, -1, false);
	if (terminal_config_get_shift_printing_status()==true) {
		hps_cstr_define(buffer, 63);
		if (!transaction->receipt.shift_number) {
			//if (0 == terminalConfig_getMerchantCurrentShift(terminalConfig_getChargeTerminalId())->shiftNumber)
			//	merchant_LoadCurrentShift(terminalConfig_getChargeTerminalId());
			transaction->receipt.shift_number = terminal_config_get_merchant_current_shift(terminal_config_get_charge_terminal_id())->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			hps_cstr_format(buffer, sizeof(buffer), "%s/%d", sz_temp, transaction->receipt.shift_number);
		}
		printform_print_field(TXT(TERMINAL_SHIFT), buffer);
	}
	else {
		printform_print_field(TXT(TERMINAL), sz_temp);
	}
}
void reciept_paper_print_voucher_id_and_date_time(transaction_t* current_transaction) {
	hps_cstr_define(temporary, 100);	
	//=============================================================================================================================
	hps_cstr_define(terminal_id, 63);
	hps_zero_obj(terminal_id);
	hps_cstr_copy(terminal_id, sizeof(terminal_id), terminal_config_get_charge_terminal_id());
	hps_cstr_copy(temporary, sizeof(temporary), terminal_id);
	font_convert_legacy_text(temporary, -1, false);
	//=============================================================================================================================
	hps_cstr_define(time, 63);
	hps_cstr_define(date, 63);
	hps_zero_obj(time);
	if (terminal_config_get_shift_printing_status() == true) {
		hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d", current_transaction->date_time.solar.hour, current_transaction->date_time.solar.minute);
	}
	else {
		//sprintf(time, "%2.2d:%2.2d:%2.2d", thisTransaction->solarDateTime.hour, thisTransaction->solarDateTime.minute, thisTransaction->solarDateTime.second);
		hps_cstr_format(time, sizeof(time), "%2.2d:%2.2d", current_transaction->date_time.solar.hour, current_transaction->date_time.solar.minute);
	}
	hps_zero_obj(date);
	hps_cstr_format(date, sizeof(date), "%2.2d/%2.2d/%4.4d", current_transaction->date_time.solar.day, current_transaction->date_time.solar.month, current_transaction->date_time.solar.year);
	//=============================================================================================================================
	if (terminal_config_get_shift_printing_status() == true) {
		hps_cstr_define(buffer, 63);
		//-------------------------------------------print terminlId---------------------------------------------------
		hps_zero_obj(buffer);
		short n_shift = current_transaction->receipt.shift_number;


		if (!n_shift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			n_shift/*thisTransaction->nShift*/ = terminal_config_get_merchant_current_shift(terminal_id)->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			hps_cstr_format(buffer, sizeof(buffer), "%s/%d", temporary, n_shift);
		}
		printform_print_field(TXT(TERMINAL_SHIFT), buffer);
		//-------------------------------------------print dateTime----------------------------------------------------------------
		reciept_paper_print_date_time(current_transaction);
		//-------------------------------------------------------------------------------------------------------------------------
	}
	else {
		hps_cstr_field(buffer, 63);
		hps_zero_obj(buffer);
		hps_cstr_format(buffer, sizeof(buffer), "%s-%s-%s", time, date, terminal_id);//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		receipt_print_time_terminal(buffer);
	}
}
void reciept_paper_print_card_number(transaction_t *transaction) {
	hps_cstr_define(sz_temp, 16);
	hps_cstr_define(sz_temp2, 255);
	int len;
	int len2;
	int len3;
	
	if (transaction_is_kahroba(transaction) && transaction->c_iso_msg_type == isoSale) {

		//strncat(szTemp, transaction->kahroba.last4DigitsOfPan, strlen(transaction->kahroba.last4DigitsOfPan));
		hps_cstr_append_prefix(sz_temp, transaction_kahroba_get_last4_digits_of_pan(transaction), 4);
		hps_cstr_append(sz_temp, sizeof(sz_temp), " ** ");
		hps_cstr_append_prefix(sz_temp, transaction_kahroba_get_bin(transaction), 6);


		//strcpy(szTemp2,"Card Number");
		hps_cstr_copy(sz_temp2, sizeof(sz_temp2), card_get_issuer_bank_name_utf8(transaction_kahroba_get_bin(transaction)));
	}
	else {
		//6395991062245534
		hps_cstr_append_prefix(sz_temp, transaction->card.track2 + 12, 4);
		hps_cstr_append(sz_temp, sizeof(sz_temp), " ** ");
		hps_cstr_append_prefix(sz_temp, transaction->card.track2, 6);


		hps_cstr_copy(sz_temp2, sizeof(sz_temp2), card_get_issuer_bank_name_utf8(transaction->card.track2));
	}
	len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_temp);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_temp2);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	while (len + len2 + len3 < 380) {
		hps_cstr_append(sz_temp2, sizeof(sz_temp2), "\x20");
		len2 += len3;
	}
	hps_cstr_append(sz_temp2, sizeof(sz_temp2), sz_temp);
	printer_print_line(sz_temp2, 'r');
}
void reciept_paper_print_string_of_card_number(char* szTrack2Data) {
	hps_cstr_define(sz_temp, 16);
	hps_cstr_define(sz_temp2, 255);
	int len;
	int len2;
	int len3;

	//6395991062245534
	hps_cstr_append_prefix(sz_temp, szTrack2Data + 12, 4);
	hps_cstr_append(sz_temp, sizeof(sz_temp), " ** ");
	hps_cstr_append_prefix(sz_temp, szTrack2Data, 6);

	hps_cstr_copy(sz_temp2, sizeof(sz_temp2), card_get_issuer_bank_name_utf8(szTrack2Data));
	len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_temp);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_temp2);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	while (len + len2 + len3 < 380) {
		hps_cstr_append(sz_temp2, sizeof(sz_temp2), "\x20");
		len2 += len3;
	}
	hps_cstr_append(sz_temp2, sizeof(sz_temp2), sz_temp);
	printer_print_line(sz_temp2, 'r');
}

void printform_print_amount(const char* szFieldNameUtf8, char* amount, int b_rev) {
	hps_cstr_define(sz_temp, 24);
	hps_cstr_define(sz_thousands_number, 39);
	int len, len2, len3;
	char* p = amount;
	while (*p == '0') p++;
	hps_cstr_copy(sz_temp, sizeof(sz_temp), *p ? p : "0");

	{
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_32_BOLD);
	}
	common_thousands_group(sz_temp, sz_thousands_number);

	len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_thousands_number);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((const unsigned char *)szFieldNameUtf8);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	if (len + len2 + len3 > 380) {
		switch (b_rev) {
		case 1:
			font_select(FONT_TARGET_PRINTER, FONT_SIZE_40);//index 4:font size 48 - index 5:font size 36
			break;
		case 0:
		case 2:
			font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);//index 4:font size 48 - index 5:font size 36*/
			break;
		}
	}



	
	switch (terminal_config_get_paper_reciept_high_light_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printform_print_field_reverse(szFieldNameUtf8, sz_thousands_number);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printform_print_field(szFieldNameUtf8, sz_thousands_number);
		break;
	}
	
	font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
}
void printform_print_volum(const char* szFieldNameUtf8, char* amount, int b_rev) {
	hps_cstr_define(sz_temp, 24);
	const char* nFieldName = szFieldNameUtf8;

	char* p = amount;
	while (*p == '0') p++;
	hps_cstr_copy(sz_temp, sizeof(sz_temp), *p ? p : "0");

	if (b_rev == 1)
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_32_BOLD);//index 4:font size 48 - index 5:font size 36
	else if (b_rev == 0 || b_rev == 2)
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_40);//index 4:font size 48 - index 5:font size 36


	switch (g_device_model) {
	case DEVICE_MODEL_D210_COLOR:
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	case DEVICE_MODEL_S910_MONO:
	//{
	//	int Battery_check = 0;
	//	Battery_check = BatteryCheck();
	//	if (Battery_check < 2)
	//		bRev = false;
	//}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
		break;
	}
	
	////TODO: This if-else expression has been commented by Moslehi for deleting highlighting amount line
	//if (bRev)
	//	printform_PrintFieldReverse(nFieldName, szTemp);
	//else
	//	printform_PrintField(nFieldName, szTemp);
	

	switch (terminal_config_get_paper_reciept_high_light_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printform_print_field_reverse(nFieldName, sz_temp);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printform_print_field(nFieldName, sz_temp);
		break;
	}
	font_select(FONT_TARGET_PRINTER, FONT_SIZE_40);
}
static bool print_venon_registration(transaction_t *transaction)
{
    if (!transaction_is_successful(transaction)) return false;
    printform_print_header(transaction->terminal_id);
    printer_print_line(TXT(VENON_REG_TITLE), 'C');
    reciept_paper_print_terminal_id_and_date_time(transaction);
    reciept_paper_print_card_number(transaction);
    reciept_paper_print_rrn_and_trace_number(transaction);
    printer_print_line(TXT(VENON_REGISTERED), 'C');
    printform_print_brand_footer();
    return printform_print_force(false, false);
}

bool receipt_print_transaction(transaction_t* transaction, int n_print_number) {
	LOG_DBG(LOG_MOD_PRINTER, "transaction->cIsoMsgType: %hhd, nPrintNumber: %d", transaction->c_iso_msg_type, n_print_number);
	bool b_res = false;
	if (transaction->c_iso_msg_type != isoSalewID) {
		LOG_MARK(LOG_MOD_PRINTER);
		transaction->receipt.is_test = false;
	}

	switch (transaction->c_iso_msg_type) {
	case isoVenonRegister:
		b_res = print_venon_registration(transaction);
		break;
	case isoBalanceInquiry:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = reciept_paper_print_account_balance(transaction);
		break;
		//case isoBalanceInquiry:
	case isoVerifyCharge:
	case isoReversalCharge:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = printform_print_balance(transaction);
		break;
	case isoManagement:
	case isoVerify:
// 	case isoSale:
    case isoSale:
    case isoVenonPurchase:
    case isoSalewID:
// 	case isoSale:
// 	case isoSale:
// 	case isoSale:
// 	case isoSale:
// 	case isoSale:
		if (transaction->result.action_code == 0 && !transaction->result.communication_error) {
			LOG_MARK(LOG_MOD_PRINTER);
			b_res = printform_print_purchase_successful(transaction, n_print_number);
		}
		else {
			LOG_MARK(LOG_MOD_PRINTER);
			b_res = printform_print_purchase(transaction, n_print_number);
		}
		break;

// 	case isoSale:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = false;
		break;

	case isoNormalCharge:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = reciept_paper_print_normal_charge(transaction, n_print_number);
		break;

	case isoDirectCharge:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = reciept_paper_print_direct_charge(transaction, n_print_number);
		break;

	case isoBillPayment:
	case isoBillPaymentInq:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = printform_print_billpayment(transaction, n_print_number);

		//		if (bRes && terminalConfig_getBillRecieptStatus() && (transaction_isSuccessful(transaction)/*transaction->actionCode == 0*/)) {
		//			communicationPort_usb_string_send("reciept_paper_printTransaction() 13", "", "");
		//
		//			if (terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON) {
		//				communicationPort_usb_string_send("reciept_paper_printTransaction() 14", "", "");
		//				timer_setTimeOut(&menuTimer, 5 SECONDS);
		//			}
		//
		//			if (uiShowDialog(
		//				//terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK,
		//				terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK,
		//				2, //				"Print Merchant Receipt", //				"Print Merchant Receipt")
		//				) {
		//				communicationPort_usb_string_send("reciept_paper_printTransaction() 15", "", "");
		//				transaction->nPrintType = PRINT_TYPE_FULL;
		//				timer_setTimeOut(&menuTimer, 15 SECONDS);
		//				//bRes = printform_PrintBillpayment(transaction, 0x01);
		//				bRes = printform_PrintBillpayment(transaction, nPrintNumber);
		//			}
		//			communicationPort_usb_string_send("reciept_paper_printTransaction() 16", "", "");
		//			timer_setTimeOut(&menuTimer, 15 SECONDS);
		//		}
		break;
		/*BUGGY*/

	case isoReversal:
		//case isoReversalCharge:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = printform_print_reversal(transaction);
		break;

	default:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = false;
		break;
	}
	if (pv_is_printing_remnent(transaction) && transaction->receipt.secondary_print == false) {
		LOG_MARK(LOG_MOD_PRINTER);
		merchant_save_secondary_receipt(transaction);
	}
	LOG_DBG(LOG_MOD_PRINTER, "bRes: %hhd", b_res);
	return b_res;
}
//This is main function
//bool printform_PrintPurchase_1(Transaction* pTranInfo, int nPrintNumber) {
//	//int nPrintNumber = CUSTOMER_PRINT;
//	char buffer[64];
//	bool ret = false;
//	bool bNoAsk = false;
//
//	if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
//		if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING)
//			printform_PrintHeader(pTranInfo->terminalId);
//	}
//
//	if (nPrintNumber == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
//		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
//		goto skipCust;
//	}
//	else if (nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
//		bNoAsk = true;
//		nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
//	}
//
//	for (; nPrintNumber < 2; nPrintNumber++) {
//		if (pv_IsPrintingHeader(pTranInfo)) {
//			if (nPrintNumber == 1)
//				printform_PrintHeader(pTranInfo->terminalId);
//
//			if (_CharityIndex > 0 && _CharityParentIndex > 0) {
//				char buf[64] = { 0 };
//				strcpy(buf, (char *)projectOfCharity[_CharityParentIndex - 1].c[_CharityIndex - 1].uName);
//				font_convert_legacy_text(buf, -1, true);
//				strcpy(buffer, buf);
//			}
//			else {
//				if (pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoSale) {
//					strcpy(buffer, "Oil Sale");
//				}
//				else if (pTranInfo->cIsoMsgType == isoSale) {
//					strcpy(buffer, "Purchase Terme");
//				}
//				else {
//					if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
//						strcpy(buffer, pTranInfo->cIsoMsgType == isoSale ? "Customer Purchase" : "Customer Payment Service");
//					}
//					else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//						strcpy(buffer, "Customer Purchase");
//					}
//					else {
//						strcpy(buffer, pTranInfo->cIsoMsgType == isoSale ? "Customer Purchase" : "Customer Sale with ID");
//					}
//				}
//			}
//			strcat(buffer, " - ");
//			strcat(buffer, nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? "Customer Receipt" : "Merchant Receipt");
//			//////TODO: These line has been commented by Moslehi for deleting highlighting
//			////printer_PrintLineRev(buffer);
//			//printer_PrintLine(buffer, 'c');
//			switch (terminalConfig_getPaperRecieptHighLightStatus()) {
//			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
//				printer_PrintLineRev(buffer);
//				break;
//			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
//				printer_PrintLine(buffer, 'c');
//				break;
//			}
//			//=====================================================================================================================
//			reciept_paper_printTerminalId(pTranInfo); 
//			//reciept_paper_printTerminalIdAndDateTime(pTranInfo);
//			//=====================================================================================================================
//			//reciept_paper_printMerchantId(pTranInfo);
//			//=====================================================================================================================
//			reciept_paper_printCardNumber(pTranInfo);			
//			//=====================================================================================================================
//			if (projectOfPurchaseWithId.status == ALGORITHM_TYPE_IS_EXIST && projectOfPurchaseWithId.type == 2) {
//				;
//			}
//			else {if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && g_terminal_sharings[_discountIndex - 1].ubWSaleID)) {
//					int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)pTranInfo->saleId);
//					if (nDataLength > 377) {
//						char szData[64] = { 0 };
//						strncpy(szData, pTranInfo->saleId, 15);
//						printform_PrintField("Print Sale ID Number", szData);
//
//						strcpy(szData, pTranInfo->saleId + 15);
//						printer_PrintLine(szData, 'l');
//					}
//					else {
//							printform_PrintField("Print Sale ID Number", pTranInfo->saleId);
//					}
//				}
//			}
//			//=====================================================================================================================
//			reciept_paper_printRrnAndTraceNumber(pTranInfo);
//			//=====================================================================================================================
//			if (pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoSale) {
//				const char* oilType = "Fuel";
//				char szText[128] = { 0 };
//				char szTemp[20] = { 0 };
//
//				if (pTranInfo->cIsoMsgType == isoSale) {//Gas 
//						strcat(szText, "\x20");
//						strcat(szText, "Silandr");
//						strcat(szText, "\x20\x20");
//						strcat(szText, szTemp);
//						strcat(szText, "\x20");
//						strcat(szText, "Gas Kilogrami");
//					}
//						strcat(szText, "\x20");
//						strcat(szText, "Kilogram");
//					}
//				}
//				else if (pTranInfo->cIsoMsgType == isoSale) {//Oil
//					strcat(szText, "\x20\x20");
//					strcat(szText, "Liter");
//				}
//				strcat(szText, "\x20\x20");
//				strcat(szText, oilType);
//
//				if (pTranInfo->cIsoMsgType == isoSale) {
//					if (strlen(pTranInfo->balance) > 0) {
//						strcat(szText, "\x20");
//						strcat(szText, "-");
//						strcat(szText, "Reports Oil Remaining");
//						strcat(szText, "\x20");
//						strcat(szText, pTranInfo->balance);
//						strcat(szText, "\x20");
//						strcat(szText, "Liter");
//					}
//				}
//

//				printer_PrintLine(szText, 'c');

//			}
//			//=====================================================================================================================
//			reciept_paper_printDateTime(pTranInfo);
//			//=====================================================================================================================
//			//printform_PrintResponseCode(pTranInfo);
//			//=====================================================================================================================
//		}
//		if (pv_IsPrintingRemnent(pTranInfo)) {
//			//=====================================================================================================================
//			if (_discountIndex > 0 && _nOriginalAmount > 0) {
//				int amtDis = _nOriginalAmount - atoi(pTranInfo->amount);
//
//				if (amtDis > 0) {
//					char sAmtDis[13];
//					sprintf(sAmtDis, "%012d", _nOriginalAmount);
//
//					printform_PrintAmount("Print Total Amount", sAmtDis, 0);
//					sprintf(sAmtDis, "%012d", amtDis);
//
//					printform_PrintAmount("Print Discount Amt", sAmtDis, 0);
//				}
//			}
//			//=====================================================================================================================
//			if ((nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) && _discountIndex > 0 && _nMerchantAmt > 0) {
//				char szAmt[13];
//				if (_nMerchantAmt > 0) {
//					char sAmtDis[13];
//
//					if (atoi(pTranInfo->amount) == _nOriginalAmount) {
//						sprintf(sAmtDis, "%012d", _nOriginalAmount);
//						printform_PrintAmount("Print Total Amount", sAmtDis, 0);
//					}
//					sprintf(sAmtDis, "%012d", _nMerchantAmt);
//
//					printform_PrintAmount("Print Share Amount", sAmtDis, 0);
//				}
//				sprintf(szAmt, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
//				printform_PrintAmount("Print Amount Rial", szAmt, 1);
//			}
//			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (g_terminal_options.sales.purchase_mode == TERMINAL_PURCHASE_WITH_TIP)) {
//				char amt[12 + 1];
//				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
//				printform_PrintAmount("Print Amount Rial", amt, 1);
//			}
//			else {
//				if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//					reciept_paper_printSubsidyAmount(pTranInfo);
//				}
//				else {
//					printform_PrintAmount("Print Amount Rial", pTranInfo->amount, 1);
//				}
//			}
//			//=====================================================================================================================
//			printform_PrintResponseCode(pTranInfo);
//			//=====================================================================================================================
//			if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
//				if (terminalConfig.receiptSignStatus == 1) {
//					int i = 0;
//					strcpy(buffer, "Receipt Sign");
//					printer_PrintLine(buffer, 'C');
//					if (terminalConfig.ReceiptSignLines == 4) {
//						printer_feedPaper();
//						printer_feedPaper();
//					}
//					else if (terminalConfig.ReceiptSignLines == 8) {
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//					}
//					else if (terminalConfig.ReceiptSignLines == 12) {
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//						printer_feedPaper();
//					}
//				}
//			}
//			//=====================================================================================================================
//			printform_printBrandFooter();
//			//=====================================================================================================================
//		}
//		else {
//			printform_PrintResponseCode(pTranInfo);
//			return true;
//			//return printform_printForce(false,false);
//		}
//		//=========================================================================================================================
//		printform_printForce(false, false);
//		//=========================================================================================================================
//		if (nPrintNumber == RECIEPT_PAPER_IS_FOR_MERCHANT) {
//			return true;
//		}
//		else {
//		skipCust:
//			if (terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || bNoAsk)
//				return true;
//			if (terminalConfig_getMerchantRecieptStatus())
//				timer_setTimeOut(&menuTimer, 5 SECONDS);
//			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, "Merchant receipt", "Print receipt?")) {
//				pTranInfo->nPrintType = PRINT_TYPE_FULL;
//				timer_setTimeOut(&menuTimer, 15 SECONDS);
//				ret = false;
//			}
//			else {
//			//sendtrans:
//				timer_setTimeOut(&menuTimer, 15 SECONDS);
//				return true;
//			}
//		}
//	}
//	return ret;
//}
static const char *receipt_purchase_title(const transaction_t *transaction)
{
    if (transaction->c_iso_msg_type == isoVenonPurchase) return TXT(VENON_PURCHASE);
    if (transaction->receipt.is_test) return TXT(TEST_PURCHASE);
    return transaction->c_iso_msg_type == isoSalewID
        ? TXT(PURCHASE_WITH_ID) : TXT(PURCHASE);
}

void receipt_purchase_amount(const transaction_t *transaction, bool customer_copy, char *amount)
{
    if (customer_copy && transaction->c_iso_msg_type != isoVenonPurchase &&
        g_terminal_options.sales.purchase_mode == TERMINAL_PURCHASE_WITH_TIP) {
        common_add_amounts(transaction->amount, transaction->service.purchase.tip, amount);
    } else {
        hps_cstr_copy(amount, sizeof(transaction->amount), transaction->amount);
    }
}

void reciept_print_trans_type_and_owner_and_result(transaction_t* pTranInfo ,int n_print_number) {
	hps_cstr_field(buffer, 127);
	hps_cstr_define(result, 255);
	{
        hps_cstr_copy(buffer, sizeof(buffer), receipt_purchase_title(pTranInfo));
	}



	if (pTranInfo->receipt.is_test == false) {
		if(n_print_number!=-2){
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintPurchase() 17");
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TXT(CUSTOMER_RECEIPT_2) : TXT(MERCHANT_RECEIPT_2));
		}
		else {
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(PRINT_SECOND_RECEIPT));
		}
	}

		hps_cstr_define(value, 31);
		hps_cstr_format(value, sizeof(value), "-%s", TXT(TRANSACTION_SUCCESSFUL));
		hps_cstr_append(buffer, sizeof(buffer), value);
		hps_cstr_format(result, sizeof(result), "*%s*", buffer);

		printer_print_line(result, 'c');
}
//This is test function for shortenning recipt in 4 main operations(purchase, balance, billpayment, charge)
bool printform_print_purchase_successful(transaction_t* pTranInfo, int n_print_number) {
	LOG_DBG(LOG_MOD_PRINTER, "pTranInfo->cIsoMsgType: %hhd, nPrintNumber: % d", pTranInfo->c_iso_msg_type, n_print_number);
		//=============================================================================================================================
	hps_cstr_field(buffer, 63);
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	bool ret = false;
	bool b_no_ask = false;
	//=============================================================================================================================
	font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
	//=============================================================================================================================
	if (n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER || n_print_number == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		LOG_MARK(LOG_MOD_PRINTER);
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
		printform_print_header(pTranInfo->terminal_id);
		//}
	}
	//=============================================================================================================================
	if (n_print_number == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		n_print_number = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		LOG_MARK(LOG_MOD_PRINTER);
		goto skipCust;
	}
	else if (n_print_number == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		b_no_ask = true;
		n_print_number = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		LOG_MARK(LOG_MOD_PRINTER);
	}
	
	//=============================================================================================================================
	for (; n_print_number < 2; n_print_number++) {
		LOG_MARK(LOG_MOD_PRINTER);
		//=========================================================================================================================
		if (pv_is_printing_header(pTranInfo)) {
			LOG_MARK(LOG_MOD_PRINTER);
			if (n_print_number == 1) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_print_header(pTranInfo->terminal_id);
				LOG_MARK(LOG_MOD_PRINTER);
			}


            reciept_paper_print_terminal_id_and_date_time(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			//reciept_paper_printTerminalId(pTranInfo);			


			//reciept_paper_printMerchantId(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_print_card_number(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);

			//=====================================================================================================================
			if (pTranInfo->receipt.is_test) {
				if (pTranInfo->c_iso_msg_type == isoSalewID){
					//|| ((_discountIndex > 0) && g_terminal_sharings[_discountIndex - 1].ubWSaleID)) {
					int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->service.purchase.sale_id);
					if (n_data_length > 377) {
						hps_cstr_define(sz_data, 63);
						hps_cstr_copy_padded(sz_data, pTranInfo->service.purchase.sale_id, 15);
						printform_print_field(TXT(PURCHASE_ID), sz_data);

						hps_cstr_copy(sz_data, sizeof(sz_data), pTranInfo->service.purchase.sale_id + 15);
						printer_print_line(sz_data, 'l');
						LOG_MARK(LOG_MOD_PRINTER);
					}
					else {
						printform_print_field(TXT(PURCHASE_ID), pTranInfo->service.purchase.sale_id);
						LOG_MARK(LOG_MOD_PRINTER);
					}
				}
			
			}
			else {
				{
					if (pTranInfo->c_iso_msg_type == isoSalewID || ((_discountIndex > 0) && g_terminal_sharings[_discountIndex - 1].ub_w_sale_id)) {
						int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->service.purchase.sale_id);
						if (n_data_length > 377) {
							hps_cstr_define(sz_data, 63);
							hps_cstr_copy_padded(sz_data, pTranInfo->service.purchase.sale_id, 15);
							printform_print_field(TXT(PURCHASE_ID), sz_data);

							hps_cstr_copy(sz_data, sizeof(sz_data), pTranInfo->service.purchase.sale_id + 15);
							printer_print_line(sz_data, 'l');
							LOG_MARK(LOG_MOD_PRINTER);						
						}
						else {
							printform_print_field(TXT(PURCHASE_ID), pTranInfo->service.purchase.sale_id);
							LOG_MARK(LOG_MOD_PRINTER);
						}
					}
				}
			}
			//=====================================================================================================================
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_print_rrn_and_trace_number(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			//=====================================================================================================================



		}
		//=========================================================================================================================
		if (pv_is_printing_remnent(pTranInfo)) {
			//=====================================================================================================================
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_print_trans_type_and_owner_and_result(pTranInfo, n_print_number);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amt_dis = _nOriginalAmount - hps_cstr_to_int(pTranInfo->amount);
				LOG_MARK(LOG_MOD_PRINTER);
				if (amt_dis > 0) {
					hps_cstr_define(s_amt_dis, 12);
					hps_cstr_format(s_amt_dis, sizeof(s_amt_dis), "%012d", _nOriginalAmount);

					printform_print_amount(TXT(TOTAL_AMOUNT), s_amt_dis, 0);
					hps_cstr_format(s_amt_dis, sizeof(s_amt_dis), "%012d", amt_dis);

					printform_print_amount(TXT(DISCOUNT_RIAL), s_amt_dis, 0);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
            {
                hps_cstr_define(amount, MAXIMUM_NUMBER_OF_AMOUNT);
                receipt_purchase_amount(pTranInfo, n_print_number != RECIEPT_PAPER_IS_FOR_MERCHANT, amount);
                if (pTranInfo->c_iso_msg_type == isoVenonPurchase &&
                    pTranInfo->service.venon.market == '2') {
                    char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1];
                    if (venon_paid_amount(&pTranInfo->service.venon, amount, paid)) {
                        printform_print_amount(TXT(VENON_CREDIT), pTranInfo->service.venon.credit, 0);
                        printform_print_amount(TXT(VENON_CARD), paid, 0);
                    }
                }
                printform_print_amount(TXT(AMOUNT_RIAL), amount, 1);
                LOG_MARK(LOG_MOD_PRINTER);
            }
			//=====================================================================================================================
			if (transaction_is_kahroba(pTranInfo) && pTranInfo->c_iso_msg_type == isoSale) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_print_field(TXT(KAHROBA_APP_LABEL), pTranInfo->kahroba.application_lable);
				printform_print_field(TXT(KAHROBA_APPLICATION), pTranInfo->kahroba.application_id);
				printform_print_field(TXT(KAHROBA_CRYPTOGRAM), pTranInfo->kahroba.application_cryptogram);
				reciept_paper_print_pin_requirement(pTranInfo);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			//=====================================================================================================================
			if (pTranInfo->receipt.is_test) {
				printer_feed_paper();
				reciept_paper_print_signal_strength();
				switch (g_device_model) {
				case DEVICE_MODEL_S80_COLOR:
				case DEVICE_MODEL_S80_MONO:
				case DEVICE_MODEL_S58_COLOR:
				case DEVICE_MODEL_S58_MONO:
				case DEVICE_MODEL_S80_MONO_GPRS:
				case DEVICE_MODEL_S80_COLOR_GPRS:
					break;
				default:
					reciept_paper_print_battery_status();

				}
				reciept_paper_print_picc_status(pTranInfo->receipt.picc_status);

				reciept_paper_print_connection_type();

				printer_arabic_set_reverse_mode_printing(1, 1);
				printer_print_line("  ", 'L');
				printer_print_line("  ", 'L');
				printer_arabic_set_reverse_mode_printing(0, 0);
			}
			//=====================================================================================================================
			if (n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
				LOG_MARK(LOG_MOD_PRINTER);
				if (g_terminal_receipt_sign_status == 1) {
					LOG_MARK(LOG_MOD_PRINTER);
					int i = 0;
					hps_cstr_copy(buffer, sizeof(buffer), TXT(RECEIPT_SIGNATURE));
					printer_print_line(buffer, 'C');
					if (g_terminal_receipt_sign_lines == 4) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
					}
					else if (g_terminal_receipt_sign_lines == 8) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
					}
					else if (g_terminal_receipt_sign_lines == 12) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
					}
				}
			}
			//=====================================================================================================================
			printform_print_brand_footer();
			//=====================================================================================================================
		}
		else {
			LOG_MARK(LOG_MOD_PRINTER);
			printform_print_response_code(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			return true;
			//return printform_printForce(false,false);
		}
		//=========================================================================================================================
		printform_print_force(false, false);
		//=========================================================================================================================
		if (n_print_number == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			LOG_MARK(LOG_MOD_PRINTER);
			return true;
		}
		else {
		skipCust:
			LOG_MARK(LOG_MOD_PRINTER);
			if (terminal_config_get_merchant_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || b_no_ask) {
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
			if (terminal_config_get_merchant_reciept_status()) {
				timer_set_time_out(&g_menu_timer, 5 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			if (ui_show_dialog(terminal_config_get_merchant_reciept_status() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, TXT(MERCHANT_RECEIPT_2), TXT(PRINT_RECEIPT))) {
				pTranInfo->receipt.print_type = PRINT_TYPE_FULL;
				timer_set_time_out(&g_menu_timer, 15 SECONDS);
				ret = false;
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				//sendtrans:
				timer_set_time_out(&g_menu_timer, 15 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
		}
		//=========================================================================================================================
	}
	LOG_MARK(LOG_MOD_PRINTER);
	return ret;
}
bool printform_print_purchase(transaction_t* pTranInfo, int n_print_number) {
		LOG_DBG(LOG_MOD_PRINTER, "pTranInfo->cIsoMsgType: %hhd, nPrintNumber: %d", pTranInfo->c_iso_msg_type, n_print_number);
			//=============================================================================================================================
	hps_cstr_field(buffer, 127);
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	bool ret = false;
	bool b_no_ask = false;
	//=============================================================================================================================
	font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
	//=============================================================================================================================
	if (n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER || n_print_number == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		LOG_MARK(LOG_MOD_PRINTER);
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
			printform_print_header(pTranInfo->terminal_id);
		//}
	}
	//=============================================================================================================================
	if (n_print_number == RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED) {
		n_print_number = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		LOG_MARK(LOG_MOD_PRINTER);
		goto skipCust;
	}
	else if (n_print_number == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		b_no_ask = true;
		n_print_number = RECIEPT_PAPER_IS_FOR_CUSTOMER;
		LOG_MARK(LOG_MOD_PRINTER);
	}

	//=============================================================================================================================
	for (; n_print_number < 2; n_print_number++) {
		LOG_MARK(LOG_MOD_PRINTER);
		//=========================================================================================================================
		if (pv_is_printing_header(pTranInfo)) {
			LOG_MARK(LOG_MOD_PRINTER);
			if (n_print_number == 1) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_print_header(pTranInfo->terminal_id);
			}
			{
                hps_cstr_copy(buffer, sizeof(buffer), receipt_purchase_title(pTranInfo));
			}
			if (pTranInfo->receipt.is_test == false) {
				LOG_MARK(LOG_MOD_PRINTER);
				hps_cstr_append(buffer, sizeof(buffer), " - ");
				hps_cstr_append(buffer, sizeof(buffer), n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TXT(CUSTOMER_RECEIPT_2) : TXT(MERCHANT_RECEIPT_2));
			}
			switch (terminal_config_get_paper_reciept_high_light_status()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_print_line_rev(buffer);
				LOG_MARK(LOG_MOD_PRINTER);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_print_line(buffer, 'c');
				LOG_MARK(LOG_MOD_PRINTER);
				break;
			}

			//=====================================================================================================================
			reciept_paper_print_terminal_id(pTranInfo);
			if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
				printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
			}


			//reciept_paper_printMerchantId(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_print_card_number(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (pTranInfo->receipt.is_test) {
				if (pTranInfo->c_iso_msg_type == isoSalewID) {
					//|| ((_discountIndex > 0) && g_terminal_sharings[_discountIndex - 1].ubWSaleID)) {
					int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->service.purchase.sale_id);
					if (n_data_length > 377) {
						hps_cstr_define(sz_data, 63);
						hps_cstr_copy_padded(sz_data, pTranInfo->service.purchase.sale_id, 15);
						printform_print_field(TXT(PURCHASE_ID), sz_data);

						hps_cstr_copy(sz_data, sizeof(sz_data), pTranInfo->service.purchase.sale_id + 15);
						printer_print_line(sz_data, 'l');
						LOG_MARK(LOG_MOD_PRINTER);
					}
					else {
						printform_print_field(TXT(PURCHASE_ID), pTranInfo->service.purchase.sale_id);
						LOG_MARK(LOG_MOD_PRINTER);
					}
				}

			}
			else {
				{
					if (pTranInfo->c_iso_msg_type == isoSalewID || ((_discountIndex > 0) && g_terminal_sharings[_discountIndex - 1].ub_w_sale_id)) {
						int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->service.purchase.sale_id);
						if (n_data_length > 377) {
							hps_cstr_define(sz_data, 63);
							hps_cstr_copy_padded(sz_data, pTranInfo->service.purchase.sale_id, 15);
							printform_print_field(TXT(PURCHASE_ID), sz_data);

							hps_cstr_copy(sz_data, sizeof(sz_data), pTranInfo->service.purchase.sale_id + 15);
							printer_print_line(sz_data, 'l');
							LOG_MARK(LOG_MOD_PRINTER);
						}
						else {
							printform_print_field(TXT(PURCHASE_ID), pTranInfo->service.purchase.sale_id);
							LOG_MARK(LOG_MOD_PRINTER);
						}
					}
				}
			}
			//=====================================================================================================================
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_print_rrn_and_trace_number(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			//=====================================================================================================================

			reciept_paper_print_date_time(pTranInfo);
		}
		//=========================================================================================================================
		if (pv_is_printing_remnent(pTranInfo)) {
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amt_dis = _nOriginalAmount - hps_cstr_to_int(pTranInfo->amount);
				LOG_MARK(LOG_MOD_PRINTER);
				if (amt_dis > 0) {
					hps_cstr_define(s_amt_dis, 12);
					hps_cstr_format(s_amt_dis, sizeof(s_amt_dis), "%012d", _nOriginalAmount);

					printform_print_amount(TXT(TOTAL_AMOUNT), s_amt_dis, 0);
					hps_cstr_format(s_amt_dis, sizeof(s_amt_dis), "%012d", amt_dis);

					printform_print_amount(TXT(DISCOUNT_RIAL), s_amt_dis, 0);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			//=====================================================================================================================
            {
                hps_cstr_define(amount, MAXIMUM_NUMBER_OF_AMOUNT);
                receipt_purchase_amount(pTranInfo, n_print_number != RECIEPT_PAPER_IS_FOR_MERCHANT, amount);
                printform_print_amount(TXT(AMOUNT_RIAL), amount, 1);
                LOG_MARK(LOG_MOD_PRINTER);
            }
			//=====================================================================================================================
			if (transaction_is_kahroba(pTranInfo) && pTranInfo->c_iso_msg_type == isoSale) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_print_field(TXT(KAHROBA_APP_LABEL), pTranInfo->kahroba.application_lable);
				printform_print_field(TXT(KAHROBA_APPLICATION), pTranInfo->kahroba.application_id);
				printform_print_field(TXT(KAHROBA_CRYPTOGRAM), pTranInfo->kahroba.application_cryptogram);
				reciept_paper_print_pin_requirement(pTranInfo);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			//=====================================================================================================================
			printform_print_response_code(pTranInfo);
			//=====================================================================================================================
			if (pTranInfo->receipt.is_test) {
				printer_feed_paper();
				reciept_paper_print_signal_strength();
				switch (g_device_model) {
				case DEVICE_MODEL_S80_COLOR:
				case DEVICE_MODEL_S80_MONO:
				case DEVICE_MODEL_S80_MONO_GPRS:
				case DEVICE_MODEL_S80_COLOR_GPRS:
				case DEVICE_MODEL_S58_COLOR:
				case DEVICE_MODEL_S58_MONO:
					break;
				default:
					reciept_paper_print_battery_status();

				}
				reciept_paper_print_picc_status(pTranInfo->receipt.picc_status);

				reciept_paper_print_connection_type();

				printer_arabic_set_reverse_mode_printing(1, 1);
				printer_print_line("  ", 'L');
				printer_print_line("  ", 'L');
				printer_arabic_set_reverse_mode_printing(0, 0);
			}
			//=====================================================================================================================
			if (n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
				LOG_MARK(LOG_MOD_PRINTER);
				if (g_terminal_receipt_sign_status == 1) {
					LOG_MARK(LOG_MOD_PRINTER);
					int i = 0;
					hps_cstr_copy(buffer, sizeof(buffer), TXT(RECEIPT_SIGNATURE));
					printer_print_line(buffer, 'C');
					if (g_terminal_receipt_sign_lines == 4) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
					}
					else if (g_terminal_receipt_sign_lines == 8) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
					}
					else if (g_terminal_receipt_sign_lines == 12) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
					}
				}
			}
			//=====================================================================================================================
			printform_print_brand_footer();
			//=====================================================================================================================
		}
		else {
			LOG_MARK(LOG_MOD_PRINTER);
			printform_print_response_code(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			return true;
			//return printform_printForce(false,false);
		}
		//=========================================================================================================================
		printform_print_force(false, false);
		//=========================================================================================================================
		if (n_print_number == RECIEPT_PAPER_IS_FOR_MERCHANT) {
			LOG_MARK(LOG_MOD_PRINTER);
			return true;
		}
		else {
		skipCust:
			LOG_MARK(LOG_MOD_PRINTER);
			if (terminal_config_get_merchant_reciept_status() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED || b_no_ask) {
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
			if (terminal_config_get_merchant_reciept_status()) {
				timer_set_time_out(&g_menu_timer, 5 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			if (ui_show_dialog(terminal_config_get_merchant_reciept_status() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, TXT(MERCHANT_RECEIPT_2), TXT(PRINT_RECEIPT))) {
				pTranInfo->receipt.print_type = PRINT_TYPE_FULL;
				timer_set_time_out(&g_menu_timer, 15 SECONDS);
				ret = false;
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				//sendtrans:
				timer_set_time_out(&g_menu_timer, 15 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
		}
		//=========================================================================================================================
	}
	LOG_MARK(LOG_MOD_PRINTER);
	return ret;
}
bool print_form_bakery_print_header() {
	return true;
}
bool print_form_bakery_print_body() {
	return true;
}
bool print_form_bakery_print_footer() {
	return true;
}
void printform_print_turning_customer_current_turn() {
	switch (g_terminal_business_settings.turningRatingsSetting.status) {
	case true:
	{
		hps_cstr_field(buffer, 63);
		hps_cstr_field(sn_buff, 63);
		hps_memset(buffer, 0, 64);
		hps_memset(sn_buff, 0, 32);


		//===================================================================================================
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_32_BOLD);
		hps_cstr_copy(sn_buff, sizeof(sn_buff), TXT(YOUR_TURN));

		hps_cstr_format(buffer, sizeof(buffer), "%s:  %d", sn_buff, g_terminal_business_settings.turningRatingsSetting.current_turn);
		//==================================================================================================

		//strcpy(snBuff, "Your Turn");

		//sprintf(buffer, "%s:  %d", "Your Turn", algorithmTypeForBakery.currentTurn);

		//==================================================================================================
		printer_print_line_rev(buffer);
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
	}
	break;

	case false:
		break;
	}
}
bool printform_print_current_turn_of_business_turning(transaction_t* pTranInfo, int n_print_number) {
	printform_print_header(terminal_config_get_main_terminal_id());
	pal_printer_write_text("\n");
	printform_print_turning_customer_current_turn();
	pal_printer_write_text("\n\n");
	printform_print_current_date_time();
	pal_printer_write_text("\n");
	g_terminal_business_settings.turningRatingsSetting.printing_turn_status = true;
	printform_print_brand_footer();
	g_terminal_business_settings.turningRatingsSetting.printing_turn_status = false;
		return true;
}

void reciept_bill_payment_type(char* billID, char* outputBillType) {

	hps_cstr_field(sz_bill_id, 127);
	char service_code;

	hps_cstr_copy(sz_bill_id, sizeof(sz_bill_id), billID);

	hps_cstr_copy_unbounded(outputBillType, TXT(BILL));
    if (hps_cstr_length(sz_bill_id) < 2u) return;
    service_code = sz_bill_id[hps_cstr_length(sz_bill_id) - 2u];

	switch (service_code)
	{
	case WATER_BILLS_ID: // water
		hps_cstr_copy_unbounded(outputBillType, TXT(WATER_BILL));
		break;
	case ELECT_BILLS_ID:// electricity
		hps_cstr_copy_unbounded(outputBillType, TXT(ELECTRICITY_BILL));

		break;
	case GAS_BILLS_ID:// gas
		hps_cstr_copy_unbounded(outputBillType, TXT(GAS_BILL));

		break;
	case PHONE_BILLS_ID://phone	
		hps_cstr_copy_unbounded(outputBillType, TXT(TELEPHONE_BILL));

		break;
	case MOBILE_BILLS_ID:// mobile
		hps_cstr_copy_unbounded(outputBillType, TXT(MOBILE_PHONE_BILL));

		break;
	case SHAHR_BILLS_ID://SHAHRDARI	
		hps_cstr_copy_unbounded(outputBillType, TXT(MUNICIPALITY_BILL));
		break;
		//case '8':
		//case '9':
	default:
		break;
	}
}
bool printform_print_billpayment(transaction_t* transaction, char b_store) {

	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 1"); 
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 2, bStore: %d", (int)(b_store));
	font_select(FONT_TARGET_PRINTER, FONT_SIZE_40);
	
	hps_cstr_define(bill_type, 31);
	hps_cstr_define(buffer, 127);
	printform_print_header(transaction->terminal_id);
	if (pv_is_printing_header(transaction)) {
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 4");
		reciept_bill_payment_type(transaction->service.bill.bill_id, bill_type);
		hps_cstr_copy(buffer, sizeof(buffer), bill_type);
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		switch (b_store) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 5");
			hps_cstr_append(buffer, sizeof(buffer), TXT(CUSTOMER_RECEIPT_2));
			break;
		case RECIEPT_PAPER_FOR_AGAIN:
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 6");

			hps_cstr_append(buffer, sizeof(buffer), TXT(PRINT_SECOND_RECEIPT));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 7");
			hps_cstr_append(buffer, sizeof(buffer), TXT(MERCHANT_RECEIPT_2));
			break;
		}

		
		////TODO: This line has been commented by Moslehi for deleting highlighting
		////printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'c');
		switch (terminal_config_get_paper_reciept_high_light_status()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_print_line_rev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_print_line(buffer, 'c');
			break;
		}

		
		reciept_paper_print_terminal_id(transaction);
		if (hps_cstr_length(transaction->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), transaction->receipt.pos_id);
		}

		//reciept_paper_printTerminalIdAndDateTime(transaction);


		//reciept_paper_printMerchantId(transaction);
		printform_print_field(TXT(BILL_ID), transaction->service.bill.bill_id);
		printform_print_field(TXT(PAYMENT_ID), transaction->service.bill.payment_id);
		reciept_paper_print_card_number(transaction);
		reciept_paper_print_rrn_and_trace_number(transaction);
		reciept_paper_print_date_time(transaction);

	}
	if (pv_is_printing_remnent(transaction)) {
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 8");
		printform_print_amount(TXT(AMOUNT_RIAL), transaction->amount, 1);

		//reciept_paper_printTitleAndResponseCode(transaction, bStore);

		printform_print_response_code(transaction);
		printform_print_brand_footer();
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
		return printform_print_force(pv_is_printing_remnent(transaction), false);
	}
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 9");

	//reciept_paper_printTitleAndResponseCode(transaction, bStore);

	printform_print_response_code(transaction);
	font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
	return printform_print_force(false, false);
}
void printform_print_issuer_name(const char* szBin) {
	hps_cstr_field(sz_temp, 63);
	hps_cstr_field(sz_temp2, 255);
	int len, len2, len3;
	hps_cstr_copy(sz_temp, sizeof(sz_temp), card_get_issuer_bank_name_utf8(szBin));
	hps_cstr_format_unbounded(sz_temp2, "%s:", TXT(CARD_ISSUER));

	len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sz_temp);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sz_temp2);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)"\x20");

	while (len + len2 + len3 < 380) {
		hps_cstr_append_unbounded(sz_temp2, "\x20");
		len2 += len3;
	}
	hps_cstr_append_unbounded(sz_temp2, sz_temp);
	printer_print_line(sz_temp2, 'r');
}
static const char *receipt_operator(const transaction_t *transaction)
{
    switch (transaction->service.recharge.operator_type) {
    case OPERATOR_MTN: return TXT(IRANCELL);
    case OPERATOR_MCI: return TXT(MCI);
    case OPERATOR_RTL: return TXT(RIGHTEL);
    default: return TXT(UNKNOWN);
    }
}

static bool receipt_approved(const transaction_t *transaction)
{
    return transaction->result.communication_error == COMM_ERR_SUCCESSFUL &&
           transaction->result.action_code == 0;
}

static bool receipt_print_recharge(transaction_t *transaction, int copy)
{
    const bool voucher = transaction->c_iso_msg_type == isoNormalCharge;
    const bool customer = copy == RECIEPT_PAPER_IS_FOR_CUSTOMER ||
                          copy == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING;
    const bool complete = pv_is_printing_remnent(transaction);
    hps_cstr_define(operator_name, 31);
    hps_cstr_copy(operator_name, sizeof(operator_name), receipt_operator(transaction));
    font_select(FONT_TARGET_PRINTER, FONT_SIZE_40);
    printform_print_header(transaction->terminal_id);
    if (pv_is_printing_header(transaction)) {
        reciept_paper_print_title_of_charge_type(transaction, copy);
        reciept_paper_print_terminal_id(transaction);
        if (transaction->receipt.pos_id[0])
            printform_print_field(TXT(POS_ID), transaction->receipt.pos_id);
        reciept_paper_print_card_number(transaction);
        reciept_paper_print_rrn_and_trace_number(transaction);
        reciept_paper_print_date_time(transaction);
    }
    if (complete) {
        printform_print_field(TXT(OPERATOR), operator_name);
        if (!voucher)
            printform_print_field(TXT(MOBILE_NUMBER), transaction->service.recharge.mobile_number);
        printform_print_amount(TXT(AMOUNT_RIAL), transaction->amount, 1);
        font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
        if (voucher && receipt_approved(transaction)) {
            if (customer && !transaction->receipt.secondary_print) {
                if (transaction->service.recharge.voucher_pin[0])
                    printform_print_field(TXT(VOUCHER_PIN), transaction->service.recharge.voucher_pin);
                else
                    printer_print_line(TXT(VOUCHER_PIN_UNAVAILABLE), 'C');
            }
            if (transaction->service.recharge.voucher_serial[0])
                printform_print_field(TXT(VOUCHER_SERIAL), transaction->service.recharge.voucher_serial);
        }
    }
    printform_print_response_code(transaction);
    if (complete) printform_print_brand_footer();
    return printform_print_force(complete, false);
}

bool reciept_paper_print_normal_charge(transaction_t *transaction, int copy)
{
    return receipt_print_recharge(transaction, copy);
}

bool reciept_paper_print_direct_charge(transaction_t *transaction, int copy)
{
    return receipt_print_recharge(transaction, copy);
}

bool reciept_paper_print_account_balance(transaction_t *transaction)
{
    if (pv_is_printing_header(transaction)) {
        printform_print_header(transaction->terminal_id);
        reciept_paper_print_terminal_id_and_date_time(transaction);
        if (transaction->receipt.pos_id[0])
            printform_print_field(TXT(POS_ID), transaction->receipt.pos_id);
        reciept_paper_print_card_number(transaction);
        reciept_paper_print_rrn_and_trace_number(transaction);
    }
    if (pv_is_printing_remnent(transaction) && receipt_approved(transaction)) {
        if (transaction->service.balance.available[0])
            printform_print_amount(TXT(AVAILABLE_RIAL), transaction->service.balance.available, 2);
        if (transaction->service.balance.ledger[0])
            printform_print_amount(TXT(LEDGER_RIAL), transaction->service.balance.ledger, 2);
        if (!transaction->service.balance.available[0] && !transaction->service.balance.ledger[0])
            printer_print_line(TXT(BALANCE_UNAVAILABLE), 'C');
    }
    reciept_paper_print_title_and_response_code(transaction, RECIEPT_PAPER_IS_FOR_CUSTOMER);
    if (pv_is_printing_remnent(transaction)) printform_print_brand_footer();
    return printform_print_force(false, false);
}

bool printform_print_balance(transaction_t* pTranInfo) {
	LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 1, pTranInfo->cIsoMsgType: %hhd", pTranInfo->c_iso_msg_type);

	printform_print_header(pTranInfo->terminal_id);
	font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
	hps_cstr_field(buffer, 127);
	hps_cstr_field(tmp, 31);
	//----------------------------------------------------------------------------------------------------------------
	if (pv_is_printing_header(pTranInfo)) {
		LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 2");
		switch (pTranInfo->c_iso_msg_type) {
		case isoSale:
			hps_cstr_copy(buffer, sizeof(buffer), TXT(PURCHASE));
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 3");
			break;
		case isoSalewID:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 4");
			hps_cstr_copy(buffer, sizeof(buffer), TXT(FUEL_PURCHASE_INQUIRY));
			break;
		case isoBillPaymentInq:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 5");
			hps_cstr_copy(buffer, sizeof(buffer), TXT(TERME_BALANCE));
			break;
		default:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 6");
			hps_cstr_copy(buffer, sizeof(buffer), TXT(BALANCE_INQUIRY));
			break;
		}

		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(CUSTOMER_RECEIPT_2));



		switch (terminal_config_get_paper_reciept_high_light_status()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_print_line_rev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_print_line(buffer, 'c');
			break;
		}



		reciept_paper_print_terminal_id(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}


		//reciept_paper_printMerchantId(pTranInfo);

		reciept_paper_print_card_number(pTranInfo);

		reciept_paper_print_rrn_and_trace_number(pTranInfo);

		reciept_paper_print_date_time(pTranInfo);
		//printform_PrintResponseCode(pTranInfo);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (pv_is_printing_remnent(pTranInfo)) {
		switch (pTranInfo->c_iso_msg_type) {
		case isoBalanceInquiry:
		case isoSale:
			printform_print_amount(TXT(BALANCE), pTranInfo->service.balance.available, 2);
			break;
		case isoSalewID:
			printform_print_volum(TXT(PRINT_BALANCE_VOLUM), pTranInfo->service.balance.available, 2);
			break;
		}
		printform_print_response_code(pTranInfo);

		switch (pTranInfo->c_iso_msg_type) {
		case isoBalanceInquiry:
		case isoSale:
			printer_print_line(TXT(BALANCE_INQUIRY_FEE), 'C');
			break;
		}
		printform_print_brand_footer();
		return printform_print_force(false, false);
	} else {
		printform_print_response_code(pTranInfo);
		return true;
	}

	return printform_print_force(false, false);
}

void reciept_paper_print_title_of_charge_type(transaction_t* transaction, int b_sec) {
	hps_cstr_define(buffer, 127);
	//=============================================================================================================================
	if (transaction->c_iso_msg_type == isoDirectCharge) {
		hps_cstr_copy(buffer, sizeof(buffer), TXT(DIRECT_TOP_UP));
	}
	else {
		hps_cstr_copy(buffer, sizeof(buffer), TXT(VOUCHER_PURCHASE));
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (b_sec) {
	case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
	case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(CUSTOMER_RECEIPT_2));
		break;
	case RECIEPT_PAPER_FOR_AGAIN:
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(PRINT_SECOND_RECEIPT));
		break;
	case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
	case RECIEPT_PAPER_IS_FOR_MERCHANT:
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(MERCHANT_RECEIPT_2));
		break;
	}
	//if (bSec) {
	//	strcat(buffer, " - ");
	//	strcat(buffer, (bSec == 1) ? "Print Secondary Receipt" : "Customer Receipt");
	//}
	//-----------------------------------------------------------------------------------------------------------------------------

	
	//////TODO: These lines has been commented by Moslehi for deleting highlighting 
	////printer_PrintLineRev(buffer);
	//printer_PrintLine(buffer, 'c');
	switch (terminal_config_get_paper_reciept_high_light_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_print_line_rev(buffer);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printer_print_line(buffer, 'c');
		break;
	}
	//=============================================================================================================================
	
	// printer_PrintLine(buffer, 'C');

}

void reciept_paper_print_amount_and_operator(transaction_t *transaction)
{
    hps_cstr_define(operator_name, 31);
    hps_cstr_copy(operator_name, sizeof(operator_name), receipt_operator(transaction));
    printform_print_field(TXT(OPERATOR), operator_name);
    printform_print_amount(TXT(AMOUNT_RIAL), transaction->amount, 1);
}
void printform_print_factor_number(int factor_number) {
	hps_cstr_define(sz_temp, 24);
	hps_cstr_format(sz_temp, sizeof(sz_temp), "%d", factor_number);
	printform_print_field(TXT(INVOICE_NUMBER), sz_temp);
}
bool printform_print_peyment_reversal( transaction_t* lpTran) {
	if (pv_is_printing_remnent(lpTran)) {
		hps_memset(g_print_text, 0, sizeof(g_print_text));

		printform_print_header(lpTran->terminal_id);

		printform_print_line_resource(TXT(PRINT_CUSTORMER_PEYMENT_REFOUND), 'C');

		printform_print_line_resource(TXT(CUSTOMER_RECEIPT_2), 'C');

		//printform_PrintSolidLine();

		reciept_paper_print_date_time(lpTran);

		//printform_PrintSolidLine();

		reciept_paper_print_card_number(lpTran);

		//reciept_paper_printMerchantId(lpTran);

		reciept_paper_print_terminal_id(lpTran);

		if (hps_cstr_length(lpTran->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), lpTran->receipt.pos_id);
		}

		printform_print_factor_number(lpTran->reference.stan);

		printform_print_amount(TXT(AMOUNT_RIAL), lpTran->amount, 0);

		printform_print_line_resource(TXT(REVERSAL_SUCCESSFUL), 'C');

		//printform_PrintSolidLine();

		printform_print_line_resource(TXT(THANK_YOU), 'C');

		return printform_print_force(true, true);
	}
	else {
		return true;
	}
}

bool printform_print_credit_reversal( transaction_t* lpTran) {
	if (pv_is_printing_remnent(lpTran)) {
		hps_memset(g_print_text, 0, sizeof(g_print_text));

		printform_print_header(lpTran->terminal_id);

		printform_print_line_resource(TXT(CUSTOMER_CREDIT_REFUND), 'C');

		printform_print_line_resource(TXT(CUSTOMER_RECEIPT_2), 'C');

		//printform_PrintSolidLine();

		reciept_paper_print_date_time(lpTran);

		//printform_PrintSolidLine();

		reciept_paper_print_card_number(lpTran);

		//reciept_paper_printMerchantId(lpTran);

		reciept_paper_print_terminal_id(lpTran);

		if (hps_cstr_length(lpTran->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), lpTran->receipt.pos_id);
		}

		printform_print_factor_number(lpTran->reference.stan);

		printform_print_amount(TXT(AMOUNT_RIAL), lpTran->amount, 0);

		printform_print_line_resource(TXT(REVERSAL_SUCCESSFUL), 'C');

		//printform_PrintSolidLine();

		printform_print_line_resource(TXT(THANK_YOU), 'C');

		return printform_print_force(true, true);
	}
	else {
		return true;
	}
}

bool printform_print_reversal(transaction_t* lpTran) {
	if (pv_is_printing_remnent(lpTran)) {
		hps_memset(g_print_text, 0, sizeof(g_print_text));

		printform_print_header(lpTran->terminal_id);

		printform_print_line_resource(TXT(REVERSAL_SUCCESSFUL_2), 'C');

		printform_print_line_resource(TXT(CUSTOMER_RECEIPT_2), 'C');

		////printform_PrintSolidLine();

		reciept_paper_print_date_time(lpTran);

		////printform_PrintSolidLine();

		reciept_paper_print_card_number(lpTran);

		reciept_paper_print_terminal_id(lpTran);

		if (hps_cstr_length(lpTran->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), lpTran->receipt.pos_id);
		}


		//reciept_paper_printMerchantId(lpTran);
		printform_print_factor_number(lpTran->reference.stan);

		printform_print_amount(TXT(AMOUNT_RIAL), lpTran->amount, 1);

		printform_print_line_resource(TXT(REVERSAL_SUCCESSFUL), 'C');

		//printform_PrintSolidLine();

		printform_print_line_resource(TXT(THANK_YOU), 'C');

		return printform_print_force(true, true);
	}
	else {
		return true;
	}
}


void printform_print_serialand_version() {
	hps_cstr_field(buffer, 63);
	hps_cstr_field(sn_buff, 31);
	hps_cstr_field(pos_id, 31);
	hps_zero_obj(buffer);
	hps_zero_obj(sn_buff);
	pal_system_read_sn((unsigned char*)sn_buff);
	hps_cstr_format(buffer, sizeof(buffer), "SN: %s, VER: %s", sn_buff, VERSION_GENERAL);
	printer_print_line(buffer, 'c');



	//=============================================================================================================================
	if (g_terminal_business_settings.turningRatingsSetting.status == true
		&&
		g_terminal_business_settings.turningRatingsSetting.printing_turn_status == true) {
		printer_print_line("\n\n", 'c');
	}
	//=============================================================================================================================
	//=============================================================================================================================
}
bool printform_print_transaction_failed(transaction_t* transaction) {
	LOG_MARK(LOG_MOD_RECEIPT);
	switch (transaction->c_iso_msg_type) {
	case isoDirectCharge:
	{
		if (transaction->result.action_code == 91) {
			LOG_MARK(LOG_MOD_RECEIPT);
			printform_print72_hours(transaction);
		}
	}
		break;
	default:
	{
		LOG_MARK(LOG_MOD_RECEIPT);
		if (transaction_should_it_be_reversed(transaction)) {
			LOG_MARK(LOG_MOD_RECEIPT);
			printform_print72_hours(transaction);
		}
	}
	break;
	}

	LOG_MARK(LOG_MOD_RECEIPT);
	switch (transaction->c_iso_msg_type) {
}
	LOG_MARK(LOG_MOD_RECEIPT);

	if (transaction->receipt.is_test) {
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
		printer_feed_paper();
		reciept_paper_print_signal_strength();
		switch (g_device_model) {
		case DEVICE_MODEL_S80_COLOR:
		case DEVICE_MODEL_S80_MONO:
		case DEVICE_MODEL_S80_MONO_GPRS:
		case DEVICE_MODEL_S80_COLOR_GPRS:
		case DEVICE_MODEL_S58_COLOR:
		case DEVICE_MODEL_S58_MONO:
			break;
		default:
			reciept_paper_print_battery_status();

		}
		reciept_paper_print_picc_status(transaction->receipt.picc_status);

		reciept_paper_print_connection_type();

		printer_arabic_set_reverse_mode_printing(1, 1);
		printer_print_line("  ", 'L');
		printer_print_line("  ", 'L');
		printer_arabic_set_reverse_mode_printing(0, 0);
    }
	LOG_MARK(LOG_MOD_RECEIPT);
    printform_print_brand_footer();
	LOG_MARK(LOG_MOD_RECEIPT);
	return printform_print_force(false, false);
}
int reciept_title_and_response_code_get_string_of_unsuccessfull_transaction(char* output_string, int output_string_total_length, transaction_t* input_transaction, int n_print_number) {
	if (!output_string || output_string_total_length <= 0 || !input_transaction) return -1;
	switch (input_transaction->c_iso_msg_type) {
	case isoVenonPurchase:
	case isoSale:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "***");
		hps_cstr_append(output_string, (size_t)output_string_total_length,
                        input_transaction->c_iso_msg_type == isoVenonPurchase ? TXT(VENON_PURCHASE) : TXT(PURCHASE));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x28");
		hps_cstr_append(output_string, (size_t)output_string_total_length, n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TXT(CUSTOMER) : TXT(TERMINAL));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x29");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(OPERATION_FAILED));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "***");
		break;


	case isoBalanceInquiry:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "***");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(BALANCE_INQUIRY));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "-");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(OPERATION_FAILED));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "***");
		break;

	case isoBillPayment:
	case isoBillPaymentInq:
		if (input_transaction->c_iso_msg_type == isoBillPaymentInq && input_transaction->result.action_code == 48) {
			/* Preserve the existing prefix for response 48. */
		}
		else {
			hps_memset(output_string, 0, (size_t)output_string_total_length);
			hps_cstr_copy(output_string, (size_t)output_string_total_length, "*");
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(BILL_PAYMENT));
			hps_cstr_append(output_string, (size_t)output_string_total_length, "\x28");
			hps_cstr_append(output_string, (size_t)output_string_total_length, n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TXT(CUSTOMER) : TXT(TERMINAL));
			hps_cstr_append(output_string, (size_t)output_string_total_length, "\x29");
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(OPERATION_FAILED));
			hps_cstr_append(output_string, (size_t)output_string_total_length, "*");
		}
		break;

	case isoNormalCharge:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "**");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(VOUCHER_PURCHASE));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x28");
		switch (n_print_number) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(CUSTOMER));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TERMINAL));
			break;
		}

		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x29");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(OPERATION_FAILED));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "**");
		break;

	case isoDirectCharge:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "**");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(DIRECT_TOP_UP));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x28");
		switch (n_print_number) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(CUSTOMER));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TERMINAL));
			break;
		}

		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x29");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(OPERATION_FAILED));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "**");

		break;
	}
	return 0;
}
int reciept_title_and_response_code_get_string_of_successfull_transaction(char* output_string, int output_string_total_length, transaction_t* input_transaction, int n_print_number) {
	if (!output_string || output_string_total_length <= 0 || !input_transaction) return -1;
	switch (input_transaction->c_iso_msg_type) {
	case isoVenonPurchase:
	case isoSale:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "***");
		hps_cstr_append(output_string, (size_t)output_string_total_length,
                        input_transaction->c_iso_msg_type == isoVenonPurchase ? TXT(VENON_PURCHASE) : TXT(PURCHASE));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x28");
		hps_cstr_append(output_string, (size_t)output_string_total_length, n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TXT(CUSTOMER) : TXT(TERMINAL));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x29");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TRANSACTION_SUCCESSFUL));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "***");
		break;
	case isoBalanceInquiry:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "**");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(BALANCE_INQUIRY));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "-");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TRANSACTION_SUCCESSFUL));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "**");
		break;
	case isoBillPayment:
	case isoBillPaymentInq:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "*");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(BILL_PAYMENT));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x28");
		hps_cstr_append(output_string, (size_t)output_string_total_length, n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TXT(CUSTOMER) : TXT(TERMINAL));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x29");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TRANSACTION_SUCCESSFUL));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "*");
		break;
	case isoNormalCharge:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "**");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(VOUCHER_PURCHASE));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x28");
		switch (n_print_number) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(CUSTOMER));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TERMINAL));
			break;
		}

		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x29");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TRANSACTION_SUCCESSFUL));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "**");
		break;
	case isoDirectCharge:
		hps_memset(output_string, 0, (size_t)output_string_total_length);
		hps_cstr_copy(output_string, (size_t)output_string_total_length, "**");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(DIRECT_TOP_UP));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x28");
		switch (n_print_number) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(CUSTOMER));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
			hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TERMINAL));
			break;
		}

		hps_cstr_append(output_string, (size_t)output_string_total_length, "\x29");
		hps_cstr_append(output_string, (size_t)output_string_total_length, TXT(TRANSACTION_SUCCESSFUL));
		hps_cstr_append(output_string, (size_t)output_string_total_length, "**");


		break;
	}
	return 0;
}
void reciept_paper_print_title_and_response_code(transaction_t* transaction, int n_print_number) {
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode() 1: nPrintNumber: %d", (int)(n_print_number));
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode() 2: transaction->cIsoMsgType: %d", (int)(transaction->c_iso_msg_type));


	hps_cstr_define(un_succeful, 127);
	hps_cstr_define(value, 63);

	//Changed CommunicationError & ActionCode check orders
	if (transaction->result.communication_error) {
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 3");
		//=========================================================================================================================
		reciept_title_and_response_code_get_string_of_unsuccessfull_transaction(value, ARRAY_LENGTH(value), transaction, n_print_number);
		//=========================================================================================================================
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
		printer_print_line(value, 'c');
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
		//=========================================================================================================================
		switch (transaction->c_iso_msg_type) {
		case isoBillPayment:
		case isoNormalCharge:
		case isoDirectCharge:
		{
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 4");
			if (transaction->result.communication_error) {
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 5");

				if (transaction->result.communication_error == COMM_ERR_RECEIVETIMEOUT || transaction->result.communication_error == COMM_ERR_RECEIVEERROR) {
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 6");
					hps_cstr_define(buffer, 255);
					//sprintf(buffer, "***%s***", "Tran Error Unsucessfull Operation");
					//printer_PrintLine(buffer, 'c');
					
					if (transaction->c_iso_msg_type == isoDirectCharge || transaction->c_iso_msg_type == isoBillPayment) {
						LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 7");
						;
					}
					else {
						LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 8");
						hps_zero_obj(buffer);
						hps_cstr_copy(buffer, sizeof(buffer), TXT(IF_DEBITED_AMOUNT_WILL_BE_REFUNDED_WITHIN_72_HOURS_OTHERWI));

						printer_print_line(buffer, 'c');
					}
				}
				else {
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 9");
					//sprintf(buffer, "***%s***", "Tran Error Unsucessfull Connectin");
					//printer_PrintLine(buffer, 'c');
				}
			}
			else {
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 10");
				printform_print_response_code(transaction);
			}
		}
		break;
		//=========================================================================================================================
		default:
		{
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 11");

			{
				const char *n_message[3] = { NULL, NULL, NULL };
				hps_cstr_define(message_text, 127);
				int i;

				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 12");
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 3 10, transaction->communicationError %d", (int)(transaction->result.communication_error));

				//-----------------------------------------------------------------------------------------------------------------
				if ((transaction->c_iso_msg_type == isoSale) && (transaction->result.communication_error == COMM_ERR_RECEIVETIMEOUT || transaction->result.communication_error == COMM_ERR_RECEIVEERROR)) {
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 13");

				}
				else {
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 14");

					com_get_error_message(transaction->result.communication_error, &n_message[0], &n_message[1], &n_message[2]);

				}
				//-----------------------------------------------------------------------------------------------------------------
				font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
				for (i = 0; i < 3; i++) {
					if (n_message[i] != NULL) {
						//sprintf(messageText, "***%s***", nMessage[i]);
						hps_cstr_format(message_text, sizeof(message_text), "***%s***", n_message[i]);

						hps_cstr_format(un_succeful, sizeof(un_succeful), "*%s*", TXT(OPERATION_FAILED));
						printer_print_line(un_succeful, 'c');
						printer_print_line(message_text, 'c');
					}
				}
				font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
				//---------------------------------------------------------------------------------------------------------------------
			}


		}
		break;
		//=========================================================================================================================
	}
	}
	else if (transaction->result.action_code == 0) {
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 15");
		reciept_title_and_response_code_get_string_of_successfull_transaction(value, ARRAY_LENGTH(value), transaction, n_print_number);
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
		printer_print_line(value, 'c');
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
		//=========================================================================================================================
		{
			hps_cstr_field(buffer, 255);
			hps_cstr_define(buffer_hex, 127);
			int i = 0;

		}
		//=========================================================================================================================
		}
	else {
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 16");

		//=========================================================================================================================
		reciept_title_and_response_code_get_string_of_unsuccessfull_transaction(value, ARRAY_LENGTH(value), transaction, n_print_number);
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
		printer_print_line(value, 'c');
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
		//=========================================================================================================================
		
		const char* szErrorMsg = NULL;

		hps_cstr_format(un_succeful, sizeof(un_succeful), "*%s*", TXT(OPERATION_FAILED));
		printer_print_line(un_succeful, 'c');
		printer_print_line(value, 'c');


		
		if (transaction->c_iso_msg_type == isoBillPaymentInq && transaction->result.action_code == 48) {
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 18");

			hps_memset(value, 0, sizeof(value));
			hps_cstr_copy(value, ARRAY_LENGTH(value), "*");
			hps_cstr_append(value, ARRAY_LENGTH(value), TXT(BILL_PAYMENT));
			hps_cstr_append(value, ARRAY_LENGTH(value), "\x28");
			hps_cstr_append(value, ARRAY_LENGTH(value), n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TXT(CUSTOMER) : TXT(TERMINAL));
			hps_cstr_append(value, ARRAY_LENGTH(value), "\x29");
			hps_cstr_append(value, ARRAY_LENGTH(value), TXT(TRANSACTION_SUCCESSFUL));
			hps_cstr_append(value, ARRAY_LENGTH(value), "*");
			printer_print_line(value, 'c');
		}
		
	}
}
void printform_print_response_code(transaction_t* transaction) {

	hps_cstr_field(buffer, 255);
	hps_cstr_define(buffer_hex, 127);
	hps_cstr_define(un_succesful, 127);

	//Changed CommunicationError & ActionCode check orders
	if (transaction->result.communication_error) {
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 1");

		const char *n_message[3] = { NULL, NULL, NULL };
		hps_cstr_define(message_text, 127);
		int i;

		//=========================================================================================================================
		com_get_error_message(transaction->result.communication_error, &n_message[0], &n_message[1], &n_message[2]);
		//=========================================================================================================================

		for (i = 0; i < 3; i++) {
			if (n_message[i] != NULL) {
				hps_zero_obj(message_text);
				if (hps_cstr_compare(n_message[i], TXT(OPERATION_FAILED)) != 0) {
					hps_cstr_format(un_succesful, sizeof(un_succesful), "*%s*", TXT(OPERATION_FAILED));
				    printer_print_line(un_succesful, 'c');
				}

				hps_cstr_format(message_text, sizeof(message_text), "***%s***", n_message[i]);
				printer_print_line(message_text, 'c');

			}
		}
		
		//=========================================================================================================================
	}
	else if (transaction->result.action_code == 0) {
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 2");
		hps_cstr_define(value, 31);
		hps_cstr_format(value, sizeof(value), "***%s***", TXT(TRANSACTION_SUCCESSFUL));
		printer_print_line(value, 'c'); 
	}
	else{
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 3");
		hps_cstr_define(buffer, 63);
		const char* szErrorMsg = NULL;

		switch (transaction->c_iso_msg_type)
		{
		case isoSale:
		case isoSalewID:
		case isoBillPaymentInq:
		case isoBillPayment:
		case isoNormalCharge:
		case isoDirectCharge:
			break;
		default:
		if ((szErrorMsg = msg_get_error_message2(transaction->result.action_code)) != NULL) {
			if (transaction->result.action_code == 48) {
				hps_cstr_format(buffer, sizeof(buffer), "*%s %d*", szErrorMsg, transaction->result.action_code);
			}
			else {
				hps_cstr_format(buffer, sizeof(buffer), "***%s %d***", szErrorMsg, transaction->result.action_code);
			}
		}
		}
		hps_cstr_format(un_succesful, sizeof(un_succesful), "*%s*", TXT(OPERATION_FAILED));
		printer_print_line(un_succesful, 'c');
		printer_print_line(buffer, 'c');
	}
}

bool printform_print_receipt_header(transaction_t* lpTran) {
	LOG_MARK(LOG_MOD_RECEIPT);

	lpTran->receipt.print_type = PRINT_TYPE_HEADER;
	return receipt_print_transaction(lpTran, RECIEPT_PAPER_IS_FOR_CUSTOMER);
}

bool printform_print_receipt_remnent(transaction_t* lpTran) {
	lpTran->receipt.print_type = PRINT_TYPE_REMNENT;
	return receipt_print_transaction(lpTran, RECIEPT_PAPER_IS_FOR_CUSTOMER);
}

bool pv_is_printing_header(transaction_t* transaction) {
	return ((transaction->receipt.print_type & PRINT_TYPE_HEADER) == PRINT_TYPE_HEADER);
}
bool pv_is_printing_remnent(transaction_t* transaction) {
	return ((transaction->receipt.print_type & PRINT_TYPE_REMNENT) == PRINT_TYPE_REMNENT);
}
void printform_print_settlement_header(transaction_t* transaction) {
	printform_print_header(transaction->terminal_id);
	printform_print_line_resource(TXT(SETTLEMENT), 'C');
	//reciept_paper_printMerchantId(transaction);
	reciept_paper_print_terminal_id(transaction);
	if (hps_cstr_length(transaction->receipt.pos_id) != 0) {
		printform_print_field(TXT(TERMINAL), transaction->receipt.pos_id);
	}
}

void printform_print_print_settlemnet( transaction_t* transaction) {
	if (transaction->result.reversed == false) {
		printform_print_line_resource(common_get_res_value(transaction->process_code), 'C');
		reciept_paper_print_date_time(transaction);
		if (transaction->process_code == 0) {
			printform_print_amount(TXT(AMOUNT_RIAL), transaction->amount, 0);
		}
	}
}

void printform_print_settlement_header2( transaction_t* Tran_info) {
	hps_cstr_define(buffer, 255);
	hps_cstr_define(tmp1, 99);
	hps_cstr_define(tmp2, 99);
	const char* szFieldUtf8 = NULL;




	if (hps_cstr_compare(terminal_config_get_main_terminal_id(), Tran_info->terminal_id) && hps_cstr_compare(terminal_config_get_charge_terminal_id(), Tran_info->terminal_id)) {
		receipt_merchant_text(buffer, sizeof(buffer), terminal_config_get_main_merchant_name());

		printer_print_line(buffer, 'C');
	}

	receipt_merchant_text(tmp2, sizeof(tmp2), terminal_config_get_merchant_name(Tran_info->terminal_id));

	if (*terminal_config_get_merchant_phone_number(Tran_info->terminal_id)) {
		hps_cstr_copy(tmp1, sizeof(tmp1), terminal_config_get_merchant_phone_number(Tran_info->terminal_id));
		str_trim_space(tmp1);
		font_convert_legacy_text(tmp1, -1, false);

		if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) < 30)
			hps_cstr_format(buffer, sizeof(buffer), "%s-%s", tmp2, tmp1);
		else
			hps_cstr_format(buffer, sizeof(buffer), "%s", tmp2);
	}
	else
		hps_cstr_format(buffer, sizeof(buffer), "%s", tmp2);
	printer_print_line(buffer, 'C');

	if (*terminal_config_get_merchant_phone_number(Tran_info->terminal_id)) {
		if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) >= 30) {
			hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_phone_number(Tran_info->terminal_id));

			szFieldUtf8 = TXT(MERCHANT_PHONE);
		}
	}
	else if (*terminal_config_get_merchant_postal_code(Tran_info->terminal_id)) {
		hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_postal_code(Tran_info->terminal_id));

		szFieldUtf8 = TXT(POSTAL_CODE);
	}
	else if (*terminal_config_get_merchant_adderss(Tran_info->terminal_id)) {
		hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_adderss(Tran_info->terminal_id));

		szFieldUtf8 = TXT(ADDRESS);
	}
	if (szFieldUtf8 != NULL)
		printform_print_field(szFieldUtf8, buffer);

	printform_print_line_resource(TXT(SETTLEMENT), 'C');
	//reciept_paper_printMerchantId(Tran_info);
}

void printform_print_print_settlemnet2(transaction_t* transaction) {
	hps_cstr_field(buffer, 31);
	switch (transaction->c_iso_msg_type) {
    case isoVenonPurchase:
        printer_print_transaction_title(TXT(VENON_PURCHASE));
        reciept_paper_print_terminal_id(transaction);
        break;
	case isoSale:
	case isoBillPaymentInq:
	case isoVerifyCharge:
		//printer_PrintLineRev("Customer Purchase");
		////printer_PrintLine("Customer Purchase", 'C');
		printer_print_transaction_title(TXT(PURCHASE));
		reciept_paper_print_terminal_id(transaction);
		if (hps_cstr_length(transaction->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), transaction->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoReversalCharge:
	case isoManagement:
		//printer_PrintLineRev("Oil Sale");
		////printer_PrintLine("Customer Purchase", 'C');
		printer_print_transaction_title(TXT(OIL_SALE));
		reciept_paper_print_terminal_id(transaction);
		if (hps_cstr_length(transaction->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), transaction->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoSalewID:
		//printer_PrintLineRev("Customer Sale with ID");
		////printer_PrintLine("Customer Sale with ID", 'C');
		if (0)
			printer_print_transaction_title(TXT(PAYMENT_SERVICES));
		else
			printer_print_transaction_title(TXT(PURCHASE_WITH_ID));
		reciept_paper_print_terminal_id(transaction);
		if (hps_cstr_length(transaction->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), transaction->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoVerify:
		//printer_PrintLineRev("Purchase Parmiss");
		////printer_PrintLine("Purchase Parmiss", 'C');
		printer_print_transaction_title(TXT(PARMISS_PURCHASE));
		reciept_paper_print_terminal_id(transaction);
		if (hps_cstr_length(transaction->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), transaction->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoNormalCharge:
		reciept_paper_print_title_of_charge_type(transaction, -1);
		reciept_paper_print_voucher_id(transaction);
		//reciept_paper_printMerchantId(transaction);
		break;
	case isoDirectCharge:
		reciept_paper_print_title_of_charge_type(transaction, -1);
		reciept_paper_print_terminal_id(transaction);
		//reciept_paper_printMerchantId(transaction);
		break;
	case isoBillPayment:
		//printer_PrintLineRev("Customer Bill Payment");
		////printer_PrintLine("Customer Bill Payment", 'C');
		printer_print_transaction_title(TXT(BILL_PAYMENT));
		reciept_paper_print_terminal_id(transaction);
		if (hps_cstr_length(transaction->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), transaction->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(transaction);
		break;
	}
	//------------------------------------------------------------------------------------------------------------------
	reciept_paper_print_date_time(transaction);
	//------------------------------------------------------------------------------------------------------------------
	reciept_paper_print_card_number(transaction);
	//------------------------------------------------------------------------------------------------------------------
	if (transaction->c_iso_msg_type == isoSalewID) {
		//TODO: For Zanjan saleWId, saleId must not be displayed
		{

			int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)transaction->service.purchase.sale_id);
			if (n_data_length > 377) {
				hps_cstr_define(sz_data, 63);
				hps_cstr_copy_padded(sz_data, transaction->service.purchase.sale_id, 15);
				printform_print_field(TXT(PURCHASE_ID), sz_data);
				hps_cstr_copy(sz_data, sizeof(sz_data), transaction->service.purchase.sale_id + 15);
				printer_print_line(sz_data, 'l');
			}
			else {
				printform_print_field(TXT(PURCHASE_ID), transaction->service.purchase.sale_id);
			}
		}
	}
	else if (transaction->c_iso_msg_type == isoSale) {
		printform_print_field(TXT(INVOICE_NUMBER), transaction->service.purchase.invoice_number);
		printform_print_field(TXT(CUSTOMER_ID), transaction->service.purchase.customer_id);
		printform_print_field(TXT(ENTER_USER_ID), transaction->service.purchase.user_id);
	}
	//------------------------------------------------------------------------------------------------------------------
	hps_zero_obj(buffer);
	hps_cstr_format(buffer, sizeof(buffer), "%d / %s", transaction->reference.stan, transaction->reference.rrn);
	printform_print_field(TXT(TRACE_NUMBER), buffer);
	//------------------------------------------------------------------------------------------------------------------
	if (transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSale) {
		const char* oilType = TXT(FUEL);
		hps_cstr_define(sz_text, 127);
		hps_cstr_define(sz_temp, 19);

		if (transaction->c_iso_msg_type == isoSale) {//Gas 
			if (hps_cstr_to_int(transaction->service.bill.bill_id) == 1) {//cylinder
				hps_cstr_copy(sz_text, sizeof(sz_text), transaction->service.purchase.sale_id);
				hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
				hps_cstr_append(sz_text, sizeof(sz_text), TXT(CYLINDER));
				hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20");
				//strcat(szText, szTemp);
				hps_cstr_append(sz_text, sizeof(sz_text), transaction->service.bill.payment_id);
				hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
				hps_cstr_append(sz_text, sizeof(sz_text), TXT(KG));
			}
			else if (hps_cstr_to_int(transaction->service.bill.bill_id) == 2) {//Bulk
				hps_cstr_copy(sz_text, sizeof(sz_text), transaction->service.purchase.sale_id);
				hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
				hps_cstr_append(sz_text, sizeof(sz_text), TXT(KILOGRAM));
			}
		}
		else if (transaction->c_iso_msg_type == isoSale) {//Oil
			hps_cstr_copy(sz_text, sizeof(sz_text), transaction->service.purchase.sale_id);
			hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20");
			hps_cstr_append(sz_text, sizeof(sz_text), TXT(LITER));
		}
		hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20\x20\x20");
		hps_cstr_append(sz_text, sizeof(sz_text), oilType);

		printer_print_line(sz_text, 'c');
	}
	//------------------------------------------------------------------------------------------------------------------
	switch (transaction->c_iso_msg_type) {
	case isoNormalCharge:
		printform_print_field(TXT(VOUCHER_SERIAL_2), transaction->service.recharge.voucher_serial);
		break;
	case isoDirectCharge:
	{
		hps_cstr_define(tmp_value, 11);
		hps_memcpy(tmp_value, transaction->service.recharge.mobile_number, 11);
		printform_print_field(TXT(DIRECT_TOP_UP), tmp_value);
	}
	break;
	case isoBillPayment:
		printform_print_field(TXT(BILL_ID), transaction->service.bill.bill_id);
		printform_print_field(TXT(PAYMENT_ID), transaction->service.bill.payment_id);
		break;
	}
	////------------------------------------------------------------------------------------------------------------------
	
	//printform_PrintAmount("Print Amount Rial", transaction->amount, 0);
	switch (transaction->c_iso_msg_type) {
	case isoSale:
	case isoSalewID:
		break;
	default:
		printform_print_amount(TXT(AMOUNT_RIAL), transaction->amount, 0);
		break;
	}
}
void pv_print_serial_number(void) {
	hps_cstr_field(sz_temp, 14);
	hps_cstr_field(sz_temp2, 12);
	//strcpy(szTemp, "12345");
	terminal_config_get_serial_number(sz_temp);
	common_trim_left(sz_temp, '0');
	hps_cstr_copy_padded(sz_temp2, sz_temp, 10);
	printform_print_field(TXT(SERIAL_NUMBER), sz_temp2);
}

void printform_print_report_date_header( transaction_t* Tran_info) {
	printform_print_header(Tran_info->terminal_id);
	printform_print_line_resource(TXT(MERCHANT_REPORTDATE), 'C');
	//reciept_paper_printMerchantId(Tran_info);
	reciept_paper_print_terminal_id(Tran_info);
	if (hps_cstr_length(Tran_info->receipt.pos_id) != 0) {
		printform_print_field(TXT(TERMINAL), Tran_info->receipt.pos_id);
	}
}
//bug
void printform_print_report_date_header2_1( transaction_t* Tran_info, const char* szTitleUtf8) {
	hps_cstr_define(buffer, 255);
	hps_cstr_define(tmp1, 99);
	hps_cstr_define(tmp2, 99);

	const char* szFieldUtf8 = NULL;


	if (hps_cstr_compare(terminal_config_get_main_terminal_id(), Tran_info->terminal_id) && hps_cstr_compare(terminal_config_get_charge_terminal_id(), Tran_info->terminal_id)) {
		receipt_merchant_text(buffer, sizeof(buffer), terminal_config_get_main_merchant_name());

		printer_print_line(buffer, 'C');
	}

	receipt_merchant_text(tmp2, sizeof(tmp2), terminal_config_get_merchant_name(Tran_info->terminal_id));

	if (*terminal_config_get_merchant_phone_number(Tran_info->terminal_id)) {
		hps_cstr_copy(tmp1, sizeof(tmp1), terminal_config_get_merchant_phone_number(Tran_info->terminal_id));
		str_trim_space(tmp1);
		font_convert_legacy_text(tmp1, -1, false);

		if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) < 30)
			hps_cstr_format(buffer, sizeof(buffer), "%s-%s", tmp2, tmp1);
		else
			hps_cstr_format(buffer, sizeof(buffer), "%s", tmp2);
	}
	else {
		hps_cstr_format(buffer, sizeof(buffer), "%s", tmp2);
	}
	printer_print_line(buffer, 'C');

	
	if (*terminal_config_get_merchant_phone_number(Tran_info->terminal_id)) {
		if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) >= 30) {
			hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_phone_number(Tran_info->terminal_id));

			szFieldUtf8 = TXT(MERCHANT_PHONE);
		}
	}
	else if (*terminal_config_get_merchant_postal_code(Tran_info->terminal_id)) {
		hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_postal_code(Tran_info->terminal_id));

		szFieldUtf8 = TXT(POSTAL_CODE);
	}
	else if (*terminal_config_get_merchant_adderss(Tran_info->terminal_id)) {
		hps_cstr_copy(buffer, sizeof(buffer), terminal_config_get_merchant_adderss(Tran_info->terminal_id));

		szFieldUtf8 = TXT(ADDRESS);
	}
	
	if (szFieldUtf8 != NULL) {
		printform_print_field(szFieldUtf8, buffer);
	}
	


	if (szTitleUtf8 && hps_cstr_compare(szTitleUtf8, TXT(MERCHANT_SUMMARY_REPORT)) == 0) {
		reciept_paper_print_terminal_id(Tran_info);//TODO: Added by Moslehi
		if (hps_cstr_length(Tran_info->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), Tran_info->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(Tran_info);		
		printer_arabic_set_reverse_mode_printing(1, 1);
		printform_print_line_resource(szTitleUtf8, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);
		//printform_PrintCurrentDateTime();
		return;
	}
	if (szTitleUtf8 && (hps_cstr_compare(szTitleUtf8, TXT(REPORT_BY_DATE_TIME)) == 0 || hps_cstr_compare(szTitleUtf8, TXT(REPORT_BY_DATE)) == 0)) {
		reciept_paper_print_terminal_id(Tran_info);//TODO: Added by Moslehi
		if (hps_cstr_length(Tran_info->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), Tran_info->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(Tran_info);	
		printer_arabic_set_reverse_mode_printing(1, 1);
		printform_print_line_resource(szTitleUtf8, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);
		return;
	}
	
	if (szTitleUtf8 != NULL) {
		reciept_paper_print_terminal_id(Tran_info);
		if (hps_cstr_length(terminal_config_get_pos_id()) != 0) {
			printform_print_field(TXT(TERMINAL), terminal_config_get_pos_id());
		}
	}
	//reciept_paper_printMerchantId(Tran_info);
	printer_arabic_set_reverse_mode_printing(1, 1);
	printform_print_line_resource(szTitleUtf8, 'C');
	printer_arabic_set_reverse_mode_printing(0, 0);
}
void printform_print_advertising_text() {
	//
	//		char buffer[192];
	//		char* p2;
	//		int c = 0;
	//
	//		while (c++ < 5) {
	//			memset(buffer, 0, 128);
	//			p2 = strchr(p, '|');//0x7C: '|'
	//			if (p2) {
	//				strncpy(buffer, p, (int)(p2 - p));
	//			}
	//			else {
	//				strcpy(buffer, p);
	//			}
	//
	//			p = buffer;
	//			while (isspace(*p) && *p != '\0') p++;
	//			if (*p) {
	//				font_convert_legacy_text(p, -1, true);
	//				printer_PrintLine(p, 'c');
	//			}
	//
	//			if ((p = p2) == 0) {
	//				break;
	//			}
	//			p++;
	//		}
	//	}
	if (*g_terminal_advertising_text) {
		hps_cstr_field(buffer, 191);
		char* p2;
		char* p = g_terminal_advertising_text;
		int c = 0;
		//We dont print the (5th) section because its dedicated to the print minimum amount.
		while (c++ < 4) {
			hps_memset(buffer, 0, 128);
			p2 = hps_cstr_find_char(p, '|');//0x7C: '|'
			if (p2) {
				hps_cstr_copy_padded(buffer, p, (int)(p2 - p));
			}
			else {
				hps_cstr_copy(buffer, sizeof(buffer), p);
			}
			p = buffer;
			while (hps_ascii_is_space(*p) && *p != '\0') {
				p++;
			}
			if (*p) {
				font_convert_legacy_text(p, -1, true);
				if (*p) {//V2.3.61
					printer_print_line(p, 'c');
				}
			}
			if ((p = p2) == 0) {
				break;
			}
			p++;
		}
	}
}
void printform_print_brand_footer(void) {
	printform_print_advertising_text();
	printform_print_serialand_version();
	printer_print_shaparak_logo(false);
	prePrintFlag = false;
	printer_print_shaparak_logo(true);
	printform_print_force(false, false);
}




void reciept_paper_print_transaction_again(transaction_t* pTranInfo) {
	hps_cstr_field(buffer, 63);

	switch (pTranInfo->c_iso_msg_type) {

	case isoNormalCharge:
	case isoDirectCharge:
	{
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
		printform_print_header(pTranInfo->terminal_id);
		reciept_paper_print_title_of_charge_type(pTranInfo, 2);
		//printform_PrintResponseCode(pTranInfo);
		if (pTranInfo->c_iso_msg_type == isoNormalCharge) {
			reciept_paper_print_voucher_id(pTranInfo);
		}
		else if (pTranInfo->c_iso_msg_type == isoDirectCharge) {
			reciept_paper_print_terminal_id(pTranInfo);
			if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
				printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
			}
		}

		//reciept_paper_printMerchantId(pTranInfo);

		reciept_paper_print_card_number(pTranInfo);

		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);

		if (pTranInfo->c_iso_msg_type == isoDirectCharge) {
			hps_cstr_field(buffer, 127);
			hps_cstr_define(sz_mob, 11);
			hps_zero_obj(sz_mob);
			hps_memcpy(sz_mob, pTranInfo->service.recharge.mobile_number, 11);
			printform_print_field(TXT(DIRECT_TOP_UP), sz_mob);

			hps_zero_obj(buffer);
			hps_cstr_copy(buffer, sizeof(buffer), TXT(DIRECT_TOP_UP_TYPE));
			switch (pTranInfo->service.recharge.operator_type) {
			case OPERATOR_MTN:
				hps_cstr_append(buffer, sizeof(buffer), TXT(IRANCELL_SPECIAL_TOP_UP));
				break;
			case OPERATOR_MCI:
				hps_cstr_append(buffer, sizeof(buffer), TXT(STANDARD_TOP_UP));
				break;
			case OPERATOR_RTL:
				hps_cstr_append(buffer, sizeof(buffer), TXT(RIGHTEL_SPECIAL_TOP_UP));
				break;
			}
			printer_print_line(buffer, 'C');
		}
		if (pTranInfo->c_iso_msg_type == isoNormalCharge) {
			printform_print_field(TXT(VOUCHER_SERIAL_2), pTranInfo->service.recharge.voucher_serial);
		}
		printform_print_amount(TXT(AMOUNT_RIAL), pTranInfo->amount, 1);
		printform_print_response_code(pTranInfo);
		printform_print_brand_footer();
		printform_print_force(false, false);
	}
	break;
	case isoSale:
	case isoSalewID:
	case isoBillPaymentInq:
	case isoVerifyCharge:
	case isoReversalCharge:
	case isoManagement:
	{
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
		printform_print_header(pTranInfo->terminal_id);
		//if (pTranInfo->cIsoMsgType == isoSale) {
		//	strcpy(buffer, "Purchase Parmiss");
		//}
		//else if (pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoSale) {
		//	strcpy(buffer, "Oil Sale");
		//}
		//else {
		//	if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
		//		strcpy(buffer, pTranInfo->cIsoMsgType == isoSale ? "Customer Purchase" : "Customer Payment Service");
		//	}
		//	else {
		//		strcpy(buffer, pTranInfo->cIsoMsgType == isoSale ? "Customer Purchase" : "Customer Sale with ID");
		//	}
		//}
		//strcat(buffer, " - ");
		//strcat(buffer, "Print Secondary Receipt");
		//printer_PrintLineRev(buffer);
		
		//printer_PrintLine(buffer, 'C');
		//reciept_paper_printTerminalId(pTranInfo);
		reciept_paper_print_terminal_id_and_date_time(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_card_number(pTranInfo);

		if (pTranInfo->c_iso_msg_type == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			{
				int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->service.purchase.sale_id);
				if (n_data_length > 377) {
					hps_cstr_define(sz_data, 63);
					hps_cstr_copy_padded(sz_data, pTranInfo->service.purchase.sale_id, 15);
					printform_print_field(TXT(PURCHASE_ID), sz_data);
					hps_cstr_copy(sz_data, sizeof(sz_data), pTranInfo->service.purchase.sale_id + 15);
					printer_print_line(sz_data, 'l');
				}
				else {
					printform_print_field(TXT(PURCHASE_ID), pTranInfo->service.purchase.sale_id);
				}

			}

		}
		else if (pTranInfo->c_iso_msg_type == isoSale) {
			printform_print_field(TXT(INVOICE_NUMBER), pTranInfo->service.purchase.invoice_number);
			printform_print_field(TXT(CUSTOMER_ID), pTranInfo->service.purchase.customer_id);
			printform_print_field(TXT(ENTER_USER_ID), pTranInfo->service.purchase.user_id);
		}

		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		//reciept_paper_printDateTime(pTranInfo);
		reciept_print_trans_type_and_owner_and_result(pTranInfo,-2);
		if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
			const char* oilType = TXT(FUEL);
			hps_cstr_define(sz_text, 127);
			hps_cstr_define(sz_temp, 19);

			if (pTranInfo->c_iso_msg_type == isoSale) {
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), TXT(CYLINDER));
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), sz_temp);
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), TXT(KG));
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), TXT(KILOGRAM));
				}
				else {
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), TXT(LITER));
				}
			hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20\x20\x20");
			hps_cstr_append(sz_text, sizeof(sz_text), oilType);

			printer_print_line(sz_text, 'c');
		}

		printform_print_amount(TXT(AMOUNT_RIAL), pTranInfo->amount, 1);
		//{
		//	char value[32] = { 0 };
		//	sprintf(value, "***%s***", "Transaction Successful");
		//	printer_PrintLine(value, 'c');
		//}

		printform_print_brand_footer();
		printform_print_force(false, false);
	}
	break;

	case isoBillPayment:
	{
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
		printform_print_header(pTranInfo->terminal_id);
		hps_cstr_copy(buffer, sizeof(buffer), TXT(BILL_PAYMENT));
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(PRINT_SECOND_RECEIPT));
		printer_print_line(buffer, 'C');
		reciept_paper_print_terminal_id(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		printform_print_field(TXT(BILL_ID), pTranInfo->service.bill.bill_id);
		printform_print_field(TXT(BILL_AMOUNT), pTranInfo->service.bill.payment_id);
		reciept_paper_print_card_number(pTranInfo);

		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);
		printform_print_amount(TXT(AMOUNT_RIAL), pTranInfo->amount, 1);
		{
			hps_cstr_define(value, 31);
			hps_cstr_format(value, sizeof(value), "***%s***", TXT(TRANSACTION_SUCCESSFUL));
			printer_print_line(value, 'c');
		}
		printform_print_brand_footer();
		printform_print_force(false, false);
	}
	break;

		//this case has been added by Moslehi for getting report from 0220 successfull (-999)
	case isoVerify:
	{
		printform_print_header(pTranInfo->terminal_id);

		switch (pTranInfo->c_iso_msg_type) {
		case isoReversal:
			hps_cstr_copy(buffer, sizeof(buffer), TXT(PARMISS_PURCHASE));
			break;
// 		case isoSale:
// 		case isoSale:
// 		case isoSale:
			hps_cstr_copy(buffer, sizeof(buffer), TXT(TERME_PURCHASE));
			break;
		default:
			if (0)
				hps_cstr_copy(buffer, sizeof(buffer), pTranInfo->c_iso_msg_type == isoSale ? TXT(PURCHASE) : TXT(PAYMENT_SERVICES));
			else
				hps_cstr_copy(buffer, sizeof(buffer), pTranInfo->c_iso_msg_type == isoSale ? TXT(PURCHASE) : TXT(PURCHASE_WITH_ID));
			break;
		}
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(PRINT_SECOND_RECEIPT));
		//////TODO: These line has been commented by Moslehi for deleting highlighting
		////printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'c');
		switch (terminal_config_get_paper_reciept_high_light_status()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_print_line_rev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_print_line(buffer, 'c');
			break;
		}
		reciept_paper_print_terminal_id(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_card_number(pTranInfo);


		if (pTranInfo->c_iso_msg_type == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			{
				int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->service.purchase.sale_id);
				if (n_data_length > 377) {
					hps_cstr_define(sz_data, 63);
					hps_cstr_copy_padded(sz_data, pTranInfo->service.purchase.sale_id, 15);
					printform_print_field(TXT(PURCHASE_ID), sz_data);
					hps_cstr_copy(sz_data, sizeof(sz_data), pTranInfo->service.purchase.sale_id + 15);
					printer_print_line(sz_data, 'l');
				}
				else {
					printform_print_field(TXT(PURCHASE_ID), pTranInfo->service.purchase.sale_id);
				}

			}

		}
		else if (pTranInfo->c_iso_msg_type == isoSale) {
			printform_print_field(TXT(INVOICE_NUMBER), pTranInfo->service.purchase.invoice_number);
			printform_print_field(TXT(CUSTOMER_ID), pTranInfo->service.purchase.customer_id);
			printform_print_field(TXT(ENTER_USER_ID), pTranInfo->service.purchase.user_id);
		}

		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);

		if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
			const char* oilType = TXT(FUEL);
			hps_cstr_define(sz_text, 127);
			hps_cstr_define(sz_temp, 19);

			if (pTranInfo->c_iso_msg_type == isoSale) {
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), TXT(CYLINDER));
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), sz_temp);
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), TXT(KG));
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), TXT(KILOGRAM));
				}
				else {
					hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20");
					hps_cstr_append(sz_text, sizeof(sz_text), TXT(LITER));
				}
			hps_cstr_append(sz_text, sizeof(sz_text), "\x20\x20\x20\x20");
			hps_cstr_append(sz_text, sizeof(sz_text), oilType);

			printer_print_line(sz_text, 'c');
		}

		printform_print_amount(TXT(AMOUNT_RIAL), pTranInfo->amount, 1);
		{
			hps_cstr_define(value, 31);
			hps_cstr_format(value, sizeof(value), "***%s***", TXT(TRANSACTION_SUCCESSFUL));
			printer_print_line(value, 'c');
		}

		printform_print_brand_footer();
		printform_print_force(false, false);
	}
	break;

// 	case isoSale:
	{
		font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
		printform_print_header(pTranInfo->terminal_id);
		reciept_paper_print_terminal_id_and_date_time(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_card_number(pTranInfo);



		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		//reciept_paper_printDateTime(pTranInfo);
		reciept_print_trans_type_and_owner_and_result(pTranInfo, -2);

		printform_print_amount(TXT(AMOUNT_RIAL), pTranInfo->amount, 1);
		//{
		//	char value[32] = { 0 };
		//	sprintf(value, "***%s***", "Transaction Successful");
		//	printer_PrintLine(value, 'c');
		//}

		printform_print_brand_footer();
		printform_print_force(false, false);
	}
		break;
// 	case isoSale:
// 	case isoSale:
	{
		printform_print_header(pTranInfo->terminal_id);

		switch (pTranInfo->c_iso_msg_type) {
// 		case isoSale:
			hps_cstr_copy(buffer, sizeof(buffer), TXT(PARMISS_PURCHASE));
			break;
// 		case isoSale:
// 		case isoSale:
// 		case isoSale:
			hps_cstr_copy(buffer, sizeof(buffer), TXT(TERME_PURCHASE));
			break;
// 		case isoSale:
// 		case isoSale:
			hps_cstr_copy(buffer, sizeof(buffer), TXT(PURCHASE));
			break;
		default:
			if (0)
				hps_cstr_copy(buffer, sizeof(buffer), pTranInfo->c_iso_msg_type == isoSale ? TXT(PURCHASE) : TXT(PAYMENT_SERVICES));
			else
				hps_cstr_copy(buffer, sizeof(buffer), pTranInfo->c_iso_msg_type == isoSale ? TXT(PURCHASE) : TXT(PURCHASE_WITH_ID));
			break;
		}
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(PRINT_SECOND_RECEIPT));
		//////TODO: These line has been commented by Moslehi for deleting highlighting
		////printer_PrintLineRev(buffer);
		//printer_PrintLine(buffer, 'c');
		switch (terminal_config_get_paper_reciept_high_light_status()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_print_line_rev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_print_line(buffer, 'c');
			break;
		}
		reciept_paper_print_terminal_id(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_card_number(pTranInfo);
		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);
		if (pTranInfo->c_iso_msg_type == isoSale) {
			printform_print_amount(TXT(AMOUNT_RIAL), pTranInfo->amount, 1);
		}
		else if (pTranInfo->c_iso_msg_type == isoSale) {
		}
		{
			hps_cstr_define(value, 31);
			hps_cstr_format(value, sizeof(value), "***%s***", TXT(TRANSACTION_SUCCESSFUL));
			printer_print_line(value, 'c');
		}


		printform_print_brand_footer();
		printform_print_force(false, false);
	}
		break;
	}
}
void printform_print72_hours(transaction_t* transaction) {
	hps_cstr_field(buffer, 255);
	hps_zero_obj(buffer);
	hps_cstr_copy(buffer, sizeof(buffer), TXT(IF_DEBITED_AMOUNT_WILL_BE_REFUNDED_WITHIN_72_HOURS_OTHERWI));


	switch (transaction->c_iso_msg_type) {


	case isoSale:
		break;
	default:
		printer_print_line(buffer, 'c');
		break;
	}

	//=============================================================================================================================
	switch (transaction->c_iso_msg_type) {
	case isoSale:
	case isoSalewID:
		hps_cstr_copy(buffer, sizeof(buffer), TXT(YOU_MAY_VERIFY_YOUR_FUEL_PURCHASE_USING_THE_PRINTED_REFERE));

		printer_print_line(buffer, 'c');
		break;
	}
	//=============================================================================================================================
	font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
}
void printform_print_trans_col(transaction_t* pTranInfo) {
	hps_cstr_field(buffer, 255);

	if (!pTranInfo) {
		hps_cstr_field(s_temp1, 31);
		hps_cstr_field(secondary_text, 31);
		hps_cstr_field(tertiary_text, 31);
		hps_cstr_field(s_space, 199);
		int len1, len2, len3, len4;
		hps_cstr_copy(s_temp1, sizeof(s_temp1), TXT(AMOUNT_RIAL_COMPACT));

		hps_cstr_copy_unbounded(secondary_text, TXT(TIME_2));

		hps_cstr_copy_unbounded(tertiary_text, TXT(TRACE_2));

		hps_cstr_copy_unbounded(s_space, " ");

		len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_temp1);
		len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)secondary_text);
		len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)tertiary_text);
		len4 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		while (len1 + len2 + len3 + len4 * 2 < 380) {
			hps_cstr_append_unbounded(s_space, " ");
			len4 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		}

		hps_cstr_format(buffer, sizeof(buffer), "%s%s%s%s%s", s_temp1, s_space, secondary_text, s_space, tertiary_text);

	}
	else {
		hps_cstr_field(s_amt, 31);
		hps_cstr_field(s_space, 199);
		hps_cstr_field(s_temp, 63);
		int len1, len2, len3;
		char* p = pTranInfo->amount;

		while (*p == '0') p++;
		hps_cstr_copy(s_temp, sizeof(s_temp), (*p) ? p : "0");
		common_thousands_group(s_temp, s_amt);
		hps_cstr_format(s_temp, sizeof(s_temp), "%06d\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20%02d:%02d", pTranInfo->reference.stan, pTranInfo->date_time.gregorian.hour, pTranInfo->date_time.gregorian.minute);
		hps_cstr_copy(s_space, sizeof(s_space), " ");

		len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_temp);
		len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_amt);
		len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);

		while (len1 + len2 + len3 < 380) {
			hps_cstr_append(s_space, sizeof(s_space), " ");
			len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		}
		hps_cstr_format(buffer, sizeof(buffer), "%s%s%s", s_temp, s_space, s_amt);
	}
	printer_print_line(buffer, 'C');
}
void printform_print_trans_col_reference(transaction_t* pTranInfo) {
	hps_cstr_field(buffer, 255);

	if (!pTranInfo) {
		hps_cstr_field(s_temp1, 31);
		hps_cstr_field(secondary_text, 31);
		hps_cstr_field(tertiary_text, 31);
		hps_cstr_field(s_space, 199);
		int len1, len2, len3, len4;
		hps_cstr_copy(s_temp1, sizeof(s_temp1), TXT(AMOUNT_RIAL_COMPACT));

		hps_cstr_copy_unbounded(secondary_text, TXT(TIME_3));

		hps_cstr_copy_unbounded(tertiary_text, TXT(REF));

		hps_cstr_copy_unbounded(s_space, " ");

		len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_temp1);
		len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)secondary_text);
		len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)tertiary_text);
		len4 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);

		while (len1 + len2 + len3 + len4 * 2 < 380) {
			hps_cstr_append_unbounded(s_space, " ");
			len4 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		}

		hps_cstr_format(buffer, sizeof(buffer), "%s%s%s%s%s", s_temp1, s_space, secondary_text, s_space, tertiary_text);

	}
	else {
		hps_cstr_field(s_amt, 31);
		hps_cstr_field(s_space, 199);
		hps_cstr_field(s_temp, 63);
		int len1, len2, len3;
		char* p = pTranInfo->amount;

		while (*p == '0') p++;
		hps_cstr_copy(s_temp, sizeof(s_temp), (*p) ? p : "0");
		common_thousands_group(s_temp, s_amt);
		hps_cstr_format(s_temp, sizeof(s_temp), "%s\x20\x20\x20\x20\x20\x20%02d:%02d", pTranInfo->reference.rrn, pTranInfo->date_time.gregorian.hour, pTranInfo->date_time.gregorian.minute);
		hps_cstr_copy(s_space, sizeof(s_space), " ");

		len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_temp);
		len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_amt);
		len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);

		while (len1 + len2 + len3 < 380) { //380 
			hps_cstr_append(s_space, sizeof(s_space), " ");
			len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		}
		hps_cstr_format(buffer, sizeof(buffer), "%s%s%s", s_temp, s_space, s_amt);
	}
	printer_print_line(buffer, 'C');
}
void printform_print_merchants_report(bool b_updated, char* i_Merchant, char* i_TermId) {
	LOG_DBG(LOG_MOD_TERM_CHG, "i_Merchant: %s", i_Merchant);
	LOG_DBG(LOG_MOD_TERM_CHG, "i_TermId: %s", i_TermId);

	hps_cstr_field(b_buff, 255);
	hps_cstr_define(tmp1, 99);
	hps_cstr_define(tmp2, 99);
	transaction_t ti;
	//-----------------------------------------------------------------------------------------------------------------------------
	 terminal_get_date_time(&ti.date_time.gregorian);
	 date_time_convert_date_from_gregorian_to_persian(&ti.date_time.solar, &ti.date_time.gregorian);

	receipt_merchant_text(tmp2, sizeof(tmp2), terminal_config_get_merchant_name(terminal_config_get_main_terminal_id()));

	hps_cstr_copy(tmp1, sizeof(tmp1), terminal_config_get_merchant_phone_number(terminal_config_get_main_terminal_id()));
	str_trim_space(tmp1);
	font_convert_legacy_text(tmp1, -1, false);

	if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) < 30) {
		LOG_MARK(LOG_MOD_TERM_CHG);
		hps_cstr_format(b_buff, sizeof(b_buff), "%s-%s", tmp2, tmp1);
	}
	else {
		LOG_MARK(LOG_MOD_TERM_CHG);
		hps_cstr_format(b_buff, sizeof(b_buff), "%s", tmp2);
	}
	printer_print_line(b_buff, 'C');
	//-----------------------------------------------------------------------------------------------------------------------------
	if (*terminal_config_get_merchant_phone_number(terminal_config_get_main_terminal_id())) {
		LOG_MARK(LOG_MOD_TERM_CHG);

		if ((hps_cstr_length(tmp2) + hps_cstr_length(tmp1)) >= 30) {
			LOG_MARK(LOG_MOD_TERM_CHG);
			hps_cstr_copy(b_buff, sizeof(b_buff), terminal_config_get_merchant_phone_number(terminal_config_get_main_terminal_id()));
			font_convert_legacy_text(b_buff, -1, false);
			printform_print_field(TXT(MERCHANT_PHONE_2), b_buff);
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminal_config_get_paper_reciept_high_light_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_arabic_set_reverse_mode_printing(1, 1);
		printform_print_line_resource(TXT(CHANGE_MERCHANT_2), 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);
		LOG_MARK(LOG_MOD_TERM_CHG);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		//printer_arabic_setReverseModePrinting(1, 1);
		printform_print_line_resource(TXT(CHANGE_MERCHANT_2), 'C');
		//printer_arabic_setReverseModePrinting(0, 0);
		LOG_MARK(LOG_MOD_TERM_CHG);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (b_updated) {
		if (hps_cstr_length(i_Merchant) == 0) {
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		else {
			if (hps_cstr_length(i_Merchant) <= 0) {
				LOG_MARK(LOG_MOD_TERM_CHG);

				hps_cstr_copy_unbounded(i_Merchant, "----------------");
			}
			hps_cstr_copy(b_buff, sizeof(b_buff), i_Merchant);
			font_convert_legacy_text(b_buff, -1, false);
			printform_print_field(TXT(PREVIOUS_MERCHANT), b_buff);
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		//-------------------------------------------------------------------------------------------------------------------------
		if (hps_cstr_length(i_TermId) == 0) {
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		else {
			if (hps_cstr_length(i_TermId) <= 0) {
				hps_cstr_copy_unbounded(i_TermId, "----------------");
				LOG_MARK(LOG_MOD_TERM_CHG);

			}
			hps_cstr_copy(b_buff, sizeof(b_buff), i_TermId);
			font_convert_legacy_text(b_buff, -1, false);
			printform_print_field(TXT(PREVIOUS_TERMINAL), b_buff);
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	printform_print_field(TXT(MERCHANT), terminal_config_get_main_merchant_id());
	LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getMainMerchantId(): %s", terminal_config_get_main_merchant_id());
	//-----------------------------------------------------------------------------------------------------------------------------
	printform_print_field(TXT(TERMINAL), terminal_config_get_main_terminal_id());
	LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getMainTerminalId(): %s", terminal_config_get_main_terminal_id());
	//-----------------------------------------------------------------------------------------------------------------------------
	if (hps_cstr_length(terminal_config_get_pos_id()) != 0) {
		printform_print_field(TXT(TERMINAL), terminal_config_get_pos_id());
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_print_date_time(&ti);
	//-----------------------------------------------------------------------------------------------------------------------------
	//printform_PrintSolidLine();
	//-----------------------------------------------------------------------------------------------------------------------------
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (terminal_config_get_sub_terminal_id(i)) {
			receipt_merchant_text(b_buff, sizeof(b_buff), terminal_config_get_merchant_name(terminal_config_get_sub_terminal_id(i)));
			printer_print_line(b_buff, 'C');

			if (*terminal_config_get_merchant_phone_number(terminal_config_get_sub_terminal_id(i))) {
				hps_cstr_copy(b_buff, sizeof(b_buff), terminal_config_get_merchant_phone_number(terminal_config_get_sub_terminal_id(i)));
				font_convert_legacy_text(b_buff, -1, false);
				printform_print_field(TXT(MERCHANT_PHONE_2), b_buff);
			}
			printform_print_field(TXT(MERCHANT), terminal_config_get_sub_merchant_id(i));
			printform_print_field(TXT(TERMINAL), terminal_config_get_sub_terminal_id(i));
		}

	}



	//if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)) {
	//	strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)));
	//	font_convert_legacy_text(bBuff, -1, true);
	//	printer_PrintLine(bBuff, 'C');
	//
	//	if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0))) {
	//		strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)));
	//		font_convert_legacy_text(bBuff, -1, false);
	//		printform_PrintField("Print Merchant Phone", bBuff);
	//	}
	//	printform_PrintField("Merchant", terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_0));
	//	printform_PrintField("Terminal", terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0));
	//	//printform_PrintSolidLine();
	//	
	//	if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)) {
	//		strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)));
	//		font_convert_legacy_text(bBuff, -1, true);
	//		printer_PrintLine(bBuff, 'C');
	//
	//		if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1))) {
	//			strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)));
	//			font_convert_legacy_text(bBuff, -1, false);
	//			printform_PrintField("Print Merchant Phone", bBuff);
	//		}
	//		printform_PrintField("Merchant", terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_1));
	//		printform_PrintField("Terminal", terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1));
	//		//printform_PrintSolidLine();
	//
	//		if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)) {
	//
	//			strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)));
	//			font_convert_legacy_text(bBuff, -1, true);
	//			printer_PrintLine(bBuff, 'C');
	//
	//			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2))) {
	//				strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)));
	//				font_convert_legacy_text(bBuff, -1, false);
	//				printform_PrintField("Print Merchant Phone", bBuff);
	//			}
	//			printform_PrintField("Merchant", terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_2));
	//			printform_PrintField("Terminal", terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2));
	//		}
	//	}
	//}
	
	//=============================================================================================================================
	printform_print_brand_footer();
	//=============================================================================================================================
	printform_print_force(0, 0);
	//=============================================================================================================================
}
bool printform_print_bonus(transaction_t* pTranInfo) {
	if (pv_is_printing_header(pTranInfo)) {
		printform_print_header(pTranInfo->terminal_id);
		hps_cstr_field(buffer, 127);
		hps_cstr_copy(buffer, sizeof(buffer), TXT(PURCHASE));
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(CUSTOMER_BONUS));
		printer_print_line(buffer, 'C');
		reciept_paper_print_terminal_id(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}
		reciept_paper_print_card_number(pTranInfo);
		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);
		LOG_MARK(LOG_MOD_RECEIPT);
	}
	if (pv_is_printing_remnent(pTranInfo)) {
		hps_cstr_define(value, 31);
		hps_cstr_format(value, sizeof(value), "***%s***", TXT(TRANSACTION_SUCCESSFUL));
		printer_print_line(value, 'c');
		//TODO: Added by Moslehi
		printform_print_amount(TXT(TIP_AMOUNT), pTranInfo->service.purchase.tip, 0);//printform_PrintAmount(TXT(PRINT_BONUS_AMOUNT), pTranInfo->Balance, 1);
		printform_print_brand_footer();
		LOG_MARK(LOG_MOD_RECEIPT);
		return printform_print_force(false, false);
	}
	LOG_MARK(LOG_MOD_RECEIPT);
	return printform_print_force(false, false);
}
void pv_print_date_time_shift(const terminal_shift_t* pti, int b_start) {
	hps_cstr_field(buffer, 255);
    hps_cstr_field(time_text, 63);
    hps_cstr_field(date_text, 63);

	if (b_start) {
		hps_datetime_t dt;
		hps_cstr_format(time_text, sizeof(time_text), "%2.2d:%2.2d", pti->startGregorianDateTime.hour, pti->startGregorianDateTime.minute);
		date_time_convert_date_from_gregorian_to_persian(&dt,&pti->startGregorianDateTime);
		hps_cstr_format_unbounded(date_text, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);
	} else {
		hps_datetime_t dt;
		hps_cstr_format(time_text, sizeof(time_text), "%2.2d:%2.2d", pti->endGregorianDateTime.hour, pti->endGregorianDateTime.minute);
		date_time_convert_date_from_gregorian_to_persian(&dt,&pti->endGregorianDateTime);
		hps_cstr_format_unbounded(date_text, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);
	}

	hps_cstr_copy(buffer, sizeof(buffer), time_text);
	hps_cstr_append(buffer, sizeof(buffer), "\x20\x20\x20");
	hps_cstr_append(buffer, sizeof(buffer), date_text);

    printform_print_field(b_start ? TXT(START) : TXT(END), buffer);
}
void printform_print_shift(terminal_shift_t* shift,  terminal_shift_t* currSH) {
	hps_cstr_field(buffer, 31);
	hps_cstr_define(user, 31);

	hps_cstr_format(buffer, sizeof(buffer), "%s %u", TXT(SHIFT_NUMBER), shift->shift_number);

	printer_print_line(buffer, 'C');

	pv_print_date_time_shift(shift, 1);
	if (shift->shift_number != currSH->shift_number)
		pv_print_date_time_shift(shift, 0);

	hps_cstr_format(buffer, sizeof(buffer), "%u", shift->number_of_total_transactions);
	printform_print_amount(TXT(ALL_TRANSACTIONS_2), buffer, 0);
	if (shift->number_of_purchase_transactions) {
		hps_cstr_format(buffer, sizeof(buffer), "%u", shift->number_of_purchase_transactions);
		printform_print_amount(TXT(ALL_PURCHASES), buffer, 0);
		printform_print_amount(TXT(TOTAL_PURCHASE_AMOUNT), shift->amount_of_purchase_transactions, 0);
	}
	if (shift->number_of_charge_transactions) {
		hps_cstr_format(buffer, sizeof(buffer), "%u", shift->number_of_charge_transactions);
		printform_print_amount(TXT(ALL_TOP_UPS), buffer, 0);
		printform_print_amount(TXT(TOTAL_TOP_UPS), shift->amount_of_charge_transactions, 0);
	}
	if (shift->number_of_bill_transactions) {
		hps_cstr_format(buffer, sizeof(buffer), "%u", shift->number_of_bill_transactions);
		printform_print_amount(TXT(ALL_BILL_PAYMENTS), buffer, 0);
		printform_print_amount(TXT(TOTAL_BILL_AMOUNT), shift->amount_of_bill_transactions, 0);
	}
}
void printform_pre_print(transaction_t* lpTran) {
	font_select(FONT_TARGET_PRINTER, FONT_SIZE_40_BOLD);
	printform_print_header(lpTran->terminal_id);
	printform_print_force(false, false);
	prePrintFlag = true;
}
void printform_pre_print_failed(transaction_t* pTranInfo, int n_shift) { //Check for printing without amount bug
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 1");
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 2, pTranInfo->cIsoMsgType%d", (int)(pTranInfo->c_iso_msg_type));
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 3, nShift: %d", (int)(n_shift));

	hps_cstr_define(sz_temp, 63);

	hps_cstr_define(buffer, 127);

	
	if (!prePrintFlag)
		return;

	////-----------------------------------------------------------------------------------------------------------------------------
	//switch (pTranInfo->cIsoMsgType) {
	//case isoSale:
	//case isoBalanceInquiry:
	//case isoBillPayment:
	//case isoNormalCharge:
	//case isoDirectCharge:
	//	reciept_paper_printTerminalIdAndDateTime(pTranInfo);
	//	break;
	//default:
	//	reciept_paper_printDateTime(pTranInfo);
	//	break;
	//}
	reciept_paper_print_terminal_id(pTranInfo);
	if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
		printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
	}
	////-----------------------------------------------------------------------------------------------------------------------------
	//switch (pTranInfo->cIsoMsgType) {
	//case isoSale:
	//	break;
	//case isoBalanceInquiry:
	//	break;
	//case isoBillPayment:
	//	printform_PrintField("Print Billid", pTranInfo->billId);
	//	printform_PrintField("Print Billamount", pTranInfo->payId);
	//	break;
	//case isoNormalCharge:
	//	break;
	//case isoDirectCharge:
	//	break;
	//default:
	//	break;
	//}
	////-----------------------------------------------------------------------------------------------------------------------------

	if (pTranInfo->c_iso_msg_type == isoBillPayment) {
		hps_cstr_copy(buffer, sizeof(buffer), TXT(BILL_PAYMENT));
		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(CUSTOMER_RECEIPT_2));

		printer_print_line_rev(buffer);
		//printer_PrintLine(buffer, 'C');


		reciept_paper_print_terminal_id(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}
		printform_print_field(TXT(BILL_ID), pTranInfo->service.bill.bill_id);
		printform_print_field(TXT(BILL_AMOUNT), pTranInfo->service.bill.payment_id);
	}
	else {
		{
			if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
				hps_cstr_copy(buffer, sizeof(buffer), TXT(OIL_SALE));
			}
			else if (pTranInfo->c_iso_msg_type == (-999)) {
				hps_cstr_copy(buffer, sizeof(buffer), TXT(ISACO_PURCHASE));
			}
			else if (pTranInfo->c_iso_msg_type == (-999)) {
				hps_cstr_copy(buffer, sizeof(buffer), TXT(ISACO_PURCHASE_INQUIRY));
			}
			else {
				if (0)
					hps_cstr_copy(buffer, sizeof(buffer), pTranInfo->c_iso_msg_type == isoSale ? TXT(PURCHASE) : TXT(PAYMENT_SERVICES));
				else
					hps_cstr_copy(buffer, sizeof(buffer), pTranInfo->c_iso_msg_type == isoSalewID ? TXT(PURCHASE_WITH_ID) : TXT(PURCHASE));
			}
		}

		hps_cstr_append(buffer, sizeof(buffer), " - ");
		hps_cstr_append(buffer, sizeof(buffer), TXT(CUSTOMER_RECEIPT_2));

		//printer_PrintLineRev(buffer);
		////printer_PrintLine(buffer, 'C');


		switch (terminal_config_get_paper_reciept_high_light_status()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_print_line_rev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_print_line(buffer, 'c');
			break;
		}



		hps_cstr_copy(sz_temp, sizeof(sz_temp), pTranInfo->terminal_id);
		font_convert_legacy_text(sz_temp, -1, false);
		if (terminal_config_get_shift_printing_status() == true) {
			hps_cstr_define(buffer, 63);
			if (!n_shift) {
				//if (0 == terminalConfig_getMerchantCurrentShift(pTranInfo->terminalId)->shiftNumber)
				//	merchant_LoadCurrentShift(pTranInfo->terminalId);
				n_shift = terminal_config_get_merchant_current_shift(pTranInfo->terminal_id)->shift_number;
			}
			hps_cstr_format(buffer, sizeof(buffer), "%s/%02d", sz_temp, n_shift); //%d //temp 
			printform_print_field(TXT(TERMINAL_SHIFT), buffer);
		}
		else {
			printform_print_field(TXT(TERMINAL), sz_temp);
		}


	}
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_print_card_number(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_print_rrn_and_trace_number(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	//reciept_paper_printDateTime(pTranInfo);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (pTranInfo->c_iso_msg_type == (-999) || pTranInfo->c_iso_msg_type == (-999)) {
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	
	//switch (pTranInfo->cIsoMsgType) {
	//case isoSale:
	//case isoBalanceInquiry:
	//case isoBillPayment:
	//case isoNormalCharge:
	//case isoDirectCharge:
	//	reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
	//	break;
	//
	//default:
	//{
	//	if (pTranInfo->actionCode == 0) {
	//		printform_PrintResponseCode(pTranInfo);
	//	}
	//	else {
	//		if (pTranInfo->communicationError) {
	//			if (pTranInfo->communicationError == COMM_ERR_RECEIVETIMEOUT || pTranInfo->communicationError == COMM_ERR_RECEIVEERROR) {
	//				char buffer[256] = { 0 };
	//				sprintf(buffer, "***%s***", "Tran Error Unsucessfull Operation");
	//				printer_PrintLine(buffer, 'c');
	//
	//				if (pTranInfo->cIsoMsgType != isoBillPayment && pTranInfo->cIsoMsgType != isoBillPaymentInq) {
	//					memset(buffer, 0x00, sizeof(buffer));
	//
	//					strcpy(buffer, "If debited, amount will be refunded within 72 hours; otherwise call 1688.");
	//					/* already CP1256 */
	//					printer_PrintLine(buffer, 'c');
	//				}
	//			}
	//			else {
	//				sprintf(buffer, "***%s***", "Tran Error Unsucessfull Connectin");
	//				printer_PrintLine(buffer, 'c');
	//			}
	//		}
	//		else {
	//			printform_PrintResponseCode(pTranInfo);
	//		}
	//	}
	//	//sprintf(buffer, "***%s***", "Tran Error Unsucessfull Connectin");
	//	//printer_PrintLine(buffer, 'c');
	//}
	//break;
	//}
	
	if (pTranInfo->result.action_code == 0) {
		printform_print_response_code(pTranInfo);
	}
	else {
		if (pTranInfo->result.communication_error) {
			if (pTranInfo->result.communication_error == COMM_ERR_RECEIVETIMEOUT || pTranInfo->result.communication_error == COMM_ERR_RECEIVEERROR) {
				hps_cstr_define(buffer, 255);
				hps_cstr_format(buffer, sizeof(buffer), "***%s***", TXT(OPERATION_FAILED));
				printer_print_line(buffer, 'c');
	
				if (pTranInfo->c_iso_msg_type != isoBillPayment &&  pTranInfo->c_iso_msg_type != isoBillPaymentInq) {
					hps_zero_obj(buffer);
	
					hps_cstr_copy(buffer, sizeof(buffer), TXT(IF_DEBITED_AMOUNT_WILL_BE_REFUNDED_WITHIN_72_HOURS_OTHERWI));

					printer_print_line(buffer, 'c');
				}
			}
			else {
				hps_cstr_format(buffer, sizeof(buffer), "***%s***", TXT(COULD_NOT_CONNECT_TO_HOST));
				printer_print_line(buffer, 'c');
			}
		}
		else {
			printform_print_response_code(pTranInfo);
		}
	}
	hps_cstr_format(buffer, sizeof(buffer), "***%s***", TXT(COULD_NOT_CONNECT_TO_HOST));
	printer_print_line(buffer, 'c');
	
	//-----------------------------------------------------------------------------------------------------------------------------


	switch (pTranInfo->c_iso_msg_type) {
}


	printform_print_brand_footer();
	printform_print_force(false, false);
}
void printform_pre_print_failed_charge(transaction_t* pTranInfo) {

	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 1");

	hps_cstr_define(buffer, 63);

	if (!prePrintFlag)
		return;

	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 2");
	reciept_paper_print_title_of_charge_type(pTranInfo, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 3");

	switch (pTranInfo->c_iso_msg_type)	{
	case isoNormalCharge:
		reciept_paper_print_voucher_id(pTranInfo);
		//reciept_paper_printVoucherIdAndDateTime(pTranInfo);
		break;
	case isoDirectCharge:
		reciept_paper_print_terminal_id(pTranInfo);
		if (hps_cstr_length(pTranInfo->receipt.pos_id) != 0) {
			printform_print_field(TXT(TERMINAL), pTranInfo->receipt.pos_id);
		}
		//reciept_paper_printTerminalIdAndDateTime(pTranInfo);
		break;
	}



	reciept_paper_print_amount_and_operator(pTranInfo);

	reciept_paper_print_card_number(pTranInfo);

	reciept_paper_print_rrn_and_trace_number(pTranInfo);
	reciept_paper_print_date_time(pTranInfo);

	//reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);

	if (pTranInfo->result.action_code == 0) {
		printform_print_response_code(pTranInfo);
	}
	else {
		if (pTranInfo->result.communication_error) {
			if (pTranInfo->result.communication_error == COMM_ERR_RECEIVETIMEOUT || pTranInfo->result.communication_error == COMM_ERR_RECEIVEERROR) {
				hps_cstr_define(buffer, 255);
				hps_cstr_format(buffer, sizeof(buffer), "***%s***", TXT(OPERATION_FAILED));
				printer_print_line(buffer, 'c');

				hps_zero_obj(buffer);
				hps_cstr_copy(buffer, sizeof(buffer), TXT(IF_DEBITED_AMOUNT_WILL_BE_REFUNDED_WITHIN_72_HOURS_OTHERWI));

				printer_print_line(buffer, 'c');
				
			}
			else {
				hps_cstr_format(buffer, sizeof(buffer), "***%s***", TXT(COULD_NOT_CONNECT_TO_HOST));
				printer_print_line(buffer, 'c');
			}
		}
		else {
			printform_print_response_code(pTranInfo);
		}
	}

	printform_print_brand_footer();
	printform_print_force(false, false);
}
void printform_change_merchant(transaction_t* pTranInfo, char* i_Merchant, char* i_TermId) {
	hps_cstr_define(sz_temp, 63);
	hps_cstr_field(buffer, 63);

	printform_print_header(pTranInfo->terminal_id);

	hps_cstr_format(buffer, sizeof(buffer), "%s", TXT(CHANGE_MERCHANT_2));
	printer_arabic_set_reverse_mode_printing(1, 1);
	printer_print_line(buffer, 'c');
	printer_arabic_set_reverse_mode_printing(0, 0);

	if (hps_cstr_length(i_Merchant) <= 0)
		hps_cstr_copy_unbounded(i_Merchant, "----------------");
	hps_cstr_copy(sz_temp, sizeof(sz_temp), i_Merchant);
	font_convert_legacy_text(sz_temp, -1, false);
	printform_print_field(TXT(PREVIOUS_MERCHANT), sz_temp);

	if (hps_cstr_length(i_TermId) <= 0)
		hps_cstr_copy_unbounded(i_TermId, "----------------");
	hps_cstr_copy(sz_temp, sizeof(sz_temp), i_TermId);
	font_convert_legacy_text(sz_temp, -1, false);
	printform_print_field(TXT(PREVIOUS_TERMINAL), sz_temp);

	if (pTranInfo->result.action_code == 0) {
		hps_cstr_copy(sz_temp, sizeof(sz_temp), terminal_config_get_main_merchant_id());
		font_convert_legacy_text(sz_temp, -1, false);
		printform_print_field(TXT(NEW_MERCHANT), sz_temp);

		hps_cstr_copy(sz_temp, sizeof(sz_temp), terminal_config_get_main_terminal_id());
		font_convert_legacy_text(sz_temp, -1, false);
		printform_print_field(TXT(NEW_TERMINAL), sz_temp);
		printform_print_current_date_time_legacy();
		printform_print_response_code(pTranInfo);
	}
	else {
		printform_print_current_date_time_legacy();
		if (pTranInfo->result.communication_error) {
			hps_cstr_format(buffer, sizeof(buffer), "***%s***", TXT(OPERATION_FAILED));
			printer_print_line(buffer, 'c');
		}
		else
			printform_print_response_code(pTranInfo);
	}

	printform_print_brand_footer();
	printform_print_force(false, false);
}
//======================================================================================
void printform_date_time_terminal( transaction_t* pTranInfo) {
	//printform_DateTimeTerminal....	
	hps_cstr_define(sz_temp, 63);
	hps_cstr_define(sz_terminal_id_trimed, 8);

	hps_cstr_copy(sz_terminal_id_trimed, sizeof(sz_terminal_id_trimed), pTranInfo->terminal_id);
	//common_trimLeft(szTerminalID_Trimed, '0') ;

	hps_cstr_format(sz_temp, sizeof(sz_temp), "%s/%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", sz_terminal_id_trimed, pTranInfo->date_time.gregorian.hour, pTranInfo->date_time.gregorian.minute,
		pTranInfo->date_time.solar.day, pTranInfo->date_time.solar.month, pTranInfo->date_time.solar.year);
	font_convert_legacy_text(sz_temp, -1, false);
	receipt_print_time_terminal(sz_temp);
}
//=========================================================================================================================
//=========================================================================================================================
//=========================================================================================================================
//=========================================================================================================================
//=========================================================================================================================
void print_rep_scroll_trans_details(transaction_t* tran_info) {
	//Print_RepScrollTransDetails ...

	printform_print_print_settlemnet2(tran_info);

	//TODO: Added by Moslehi
	printform_print_brand_footer();

	//TODO: These following lines has been commented by Moslehi
	//printform_printForce(false, false);
	//repscroll_HeaderMustPrint = true;
}
//=================================================================================================================================

//This is main function
void reciept_demo_show_transaction_1(transaction_t* transaction) {
	int n_yes;
	int n_no;
	int n_space;
	int n_spaces = 0;
	hps_cstr_define(tmp_value, 15);
	hps_cstr_define(sz_temp, 24);
	hps_cstr_define(s_tmp, 49);
	int n_width = 300;
	int line = 1;
	hps_cstr_define(sz_thousands_number, 39);
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	//-----------------------------------------------------------------------------------------------------------------------------
	bmp_draw_bg_image(0, 0, "icon_tran_ok.jpg");
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_WHITE));
	hps_zero_obj(s_tmp);
	hps_cstr_format(s_tmp, sizeof(s_tmp), "**%s**", TXT(TRANSACTION_SUCCESSFUL));
	font_select_display_raw(FONT_SIZE_32_BOLD);
	screen_show_string_on_center(0, s_tmp);
	//-----------------------------------------------------------------------------------------------------------------------------
	font_select_display_raw(FONT_SIZE_24_BOLD);
	//-----------------------------------------------------------------------------------------------------------------------------
	{//traceNumber
		hps_cstr_format(tmp_value, sizeof(tmp_value), "%d", transaction->reference.stan);
		hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(TRACE_NUMBER));

		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
			n_spaces++;
		}
		hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);
		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{//rrn
		n_spaces = 0;
		hps_zero_obj(tmp_value);
		hps_zero_obj(s_tmp);

		hps_memcpy(tmp_value, transaction->reference.rrn, hps_cstr_length(transaction->reference.rrn));
		hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(REFERENCE));

		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
			n_spaces++;
		}
		hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{//amount
		char* p = transaction->amount;
		while (*p == '0') {
			p++;
		}
		n_spaces = 0;
		hps_zero_obj(tmp_value);
		hps_zero_obj(s_tmp);

		font_select_default_screen();

		hps_cstr_copy(sz_temp, sizeof(sz_temp), *p ? p : "0");
		common_thousands_group(sz_temp, sz_thousands_number);
		hps_cstr_copy(tmp_value, sizeof(tmp_value), sz_thousands_number);
		hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(AMOUNT_RIAL));
		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
			n_spaces++;
		}
		hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{//ask question
		screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_YELLOW));
		n_spaces = 0;
		hps_zero_obj(tmp_value);
		hps_zero_obj(s_tmp);

		font_select_display_raw(FONT_SIZE_24_BOLD);
		hps_cstr_copy(tmp_value, sizeof(tmp_value), TXT(MISMATCH));

		hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(CONFIRM_RECEIPT));

		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");
		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
			n_spaces++;
		}
		hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	font_select_display_raw(FONT_SIZE_08);
	//-----------------------------------------------------------------------------------------------------------------------------


}
//This is test function
void reciept_demo_show_transaction_2(transaction_t* transaction) {

	int n_yes;
	int n_no;
	int n_space;
	int n_spaces = 0;
	hps_cstr_define(tmp_value, 15);
	hps_cstr_define(sz_temp, 24);
	hps_cstr_define(s_tmp, 49);
	int n_width = 300;
	int line = 1;
	hps_cstr_define(sz_thousands_number, 39);
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (screen_is_color()) {
	case true:
	{
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_demo_showTransaction 1");
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		bmp_draw_bg_image(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_WHITE));
		hps_zero_obj(s_tmp);
		hps_cstr_format(s_tmp, sizeof(s_tmp), "**%s**", TXT(TRANSACTION_SUCCESSFUL));
		font_select_display_raw(FONT_SIZE_32_BOLD);
		screen_show_string_on_center(0, s_tmp);
		//-----------------------------------------------------------------------------------------------------------------------------
		font_select_display_raw(FONT_SIZE_24_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//traceNumber
			hps_cstr_format(tmp_value, sizeof(tmp_value), "%d", transaction->reference.stan);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(TRACE_NUMBER));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//rrn
			n_spaces = 0;
			hps_zero_obj(tmp_value);
			hps_zero_obj(s_tmp);

			hps_memcpy(tmp_value, transaction->reference.rrn, hps_cstr_length(transaction->reference.rrn));
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(REFERENCE));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//amount
			char* p = transaction->amount;
			while (*p == '0') {
				p++;
			}
			n_spaces = 0;
			hps_zero_obj(tmp_value);
			hps_zero_obj(s_tmp);

			font_select_display_raw(FONT_SIZE_08);

			hps_cstr_copy(sz_temp, sizeof(sz_temp), *p ? p : "0");
			common_thousands_group(sz_temp, sz_thousands_number);
			hps_cstr_copy(tmp_value, sizeof(tmp_value), sz_thousands_number);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(AMOUNT_RIAL));
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//ask question
			screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_YELLOW));
			n_spaces = 0;
			hps_zero_obj(tmp_value);
			hps_zero_obj(s_tmp);

			font_select_display_raw(FONT_SIZE_24_BOLD);
			hps_cstr_copy(tmp_value, sizeof(tmp_value), TXT(MISMATCH));

			hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(CONFIRM_RECEIPT));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");
			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		font_select_display_raw(FONT_SIZE_08);
		//-----------------------------------------------------------------------------------------------------------------------------
	}
	break;
	case false:
	{
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_demo_showTransaction 2");

		//-----------------------------------------------------------------------------------------------------------------------------
		//screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		//bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
		hps_zero_obj(s_tmp);
		hps_cstr_format(s_tmp, sizeof(s_tmp), "**%s**", TXT(TRANSACTION_SUCCESSFUL));
		font_select_display_raw(FONT_SIZE_16);
		
		screen_show_string_on_center(0, s_tmp);
		
		timer_create_delay(1000);
		//-----------------------------------------------------------------------------------------------------------------------------
		font_select_display_raw(FONT_SIZE_24_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//traceNumber
			hps_cstr_format(tmp_value, sizeof(tmp_value), "%d", transaction->reference.stan);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(TRACE_NUMBER));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}

		timer_create_delay(1000);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//rrn
			n_spaces = 0;
			hps_zero_obj(tmp_value);
			hps_zero_obj(s_tmp);

			hps_memcpy(tmp_value, transaction->reference.rrn, hps_cstr_length(transaction->reference.rrn));
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(REFERENCE));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//amount
			char* p = transaction->amount;
			while (*p == '0') {
				p++;
			}
			n_spaces = 0;
			hps_zero_obj(tmp_value);
			hps_zero_obj(s_tmp);

			font_select_display_raw(FONT_SIZE_08);

			hps_cstr_copy(sz_temp, sizeof(sz_temp), *p ? p : "0");
			common_thousands_group(sz_temp, sz_thousands_number);
			hps_cstr_copy(tmp_value, sizeof(tmp_value), sz_thousands_number);
			hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(AMOUNT_RIAL));
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//ask question
			//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW));
			n_spaces = 0;
			hps_zero_obj(tmp_value);
			hps_zero_obj(s_tmp);

			font_select_display_raw(FONT_SIZE_24_BOLD);
			hps_cstr_copy(tmp_value, sizeof(tmp_value), TXT(MISMATCH));

			hps_cstr_copy(s_tmp, sizeof(s_tmp), TXT(CONFIRM_RECEIPT));

			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");
			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				hps_cstr_append(s_tmp, sizeof(s_tmp), "\x20");
				n_spaces++;
			}
			hps_cstr_append(s_tmp, sizeof(s_tmp), tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		font_select_display_raw(FONT_SIZE_08);
		//-----------------------------------------------------------------------------------------------------------------------------

	}
	break;
	}

}

static const char *receipt_service_title(const transaction_t *transaction)
{
    switch (transaction->c_iso_msg_type) {
    case isoSale:
    case isoVenonPurchase:
    case isoSalewID: return receipt_purchase_title(transaction);
    case isoBalanceInquiry: return TXT(BALANCE_INQUIRY);
    case isoBillPaymentInq: return TXT(BILL_INQUIRY);
    case isoBillPayment: return TXT(BILL_PAYMENT);
    case isoNormalCharge: return TXT(VOUCHER_PURCHASE_2);
    case isoDirectCharge: return TXT(DIRECT_TOP_UP);
    default: return "";
    }
}

void get_trans_type_to_print(transaction_t *transaction, char *output)
{
    if (output) hps_cstr_copy(output, 64u, transaction ? receipt_service_title(transaction) : "");
}

static void receipt_line(bool buffered, int row, const char *text)
{
    if (buffered) raster_page_line(row,text,row==0);
    else screen_show_string_on_center(row,text);
}

static void receipt_show_amount(bool buffered, int row, const char *label, const char *amount)
{
    hps_cstr_define(digits, MAXIMUM_NUMBER_OF_AMOUNT);
    hps_cstr_define(grouped, 23);
    hps_cstr_define(line, 95);
    while (*amount == '0' && amount[1]) ++amount;
    if (*amount) {
        hps_cstr_copy(digits, sizeof(digits), amount);
        common_thousands_group(digits, grouped);
    }
    hps_cstr_format(line, sizeof(line), "%s %s", label, *amount ? grouped : "-");
    receipt_line(buffered, row, line);
}

static void render_service(const transaction_t *transaction, bool allow_print, bool buffered)
{
    hps_cstr_define(line, 95);
    if (!transaction) return;
    if (!buffered) { screen_clear(); font_select_default_screen(); }
    receipt_line(buffered, 0, receipt_service_title(transaction));
    if (!receipt_approved(transaction)) {
        receipt_line(buffered, 1, TXT(TRANSACTION_FAILED));
        return;
    }
    switch (transaction->c_iso_msg_type) {
    case isoVenonPurchase:
    {
        char paid[MAXIMUM_NUMBER_OF_AMOUNT + 1];
        const venon_t *split = &transaction->service.venon;
        receipt_show_amount(buffered, 1, TXT(AMOUNT_RIAL), transaction->amount);
        if (venon_paid_amount(split, transaction->amount, paid)) {
            receipt_show_amount(buffered, 2, TXT(VENON_CREDIT), split->market == '2' ? split->credit : "0");
            receipt_show_amount(buffered, 3, TXT(VENON_CARD), paid);
        }
        break;
    }
    case isoBalanceInquiry:
        if (transaction->service.balance.available[0])
            receipt_show_amount(buffered, 1, TXT(AVAILABLE), transaction->service.balance.available);
        if (transaction->service.balance.ledger[0])
            receipt_show_amount(buffered, 2, TXT(LEDGER), transaction->service.balance.ledger);
        if (!transaction->service.balance.available[0] && !transaction->service.balance.ledger[0])
            receipt_line(buffered, 1, TXT(BALANCE_UNAVAILABLE));
        else receipt_line(buffered, 3, TXT(AMOUNTS_IN_RIAL));
        break;
    case isoBillPaymentInq:
    case isoBillPayment:
        hps_cstr_format(line, sizeof(line), "%s %s", TXT(BILL_ID), transaction->service.bill.bill_id);
        receipt_line(buffered, 1, line);
        hps_cstr_format(line, sizeof(line), "%s %s", TXT(PAYMENT_ID), transaction->service.bill.payment_id);
        receipt_line(buffered, 2, line);
        receipt_show_amount(buffered, 3, TXT(RIAL_2), transaction->amount);
        break;
    case isoDirectCharge:
    case isoNormalCharge:
        receipt_line(buffered, 1, receipt_operator(transaction));
        receipt_show_amount(buffered, 2, TXT(RIAL_2), transaction->amount);
        if (transaction->c_iso_msg_type == isoDirectCharge)
            receipt_line(buffered, 3, transaction->service.recharge.mobile_number);
        else if (!transaction->receipt.secondary_print && transaction->service.recharge.voucher_pin[0]) {
            hps_cstr_format(line, sizeof(line), "%s %s", TXT(PIN), transaction->service.recharge.voucher_pin);
            receipt_line(buffered, 3, line);
            hps_secure_zero(line, sizeof(line));
        } else if (!transaction->receipt.secondary_print)
            receipt_line(buffered, 3, TXT(PIN_UNAVAILABLE));
        break;
    default: return;
    }
    receipt_line(buffered, 4, allow_print ? TXT(ENTER_TO_PRINT) : TXT(SUCCESSFUL));
}


void receipt_show_service(const transaction_t *transaction, bool allow_print)
{
    if (!transaction) return;
    if (raster_page_open(5)) {
        render_service(transaction,allow_print,true);
        if (raster_page_show()) return;
    }
    render_service(transaction,allow_print,false);
}

static void reciept_demo_draw_key_value_line(int line, const char *label, const char *value_str, int max_width) {
	int w_label;
	int w_value;
	int w_space;
	int spaces = 0;
	hps_cstr_define(lineBuf, 127);

	if (!label || !value_str) return;

	hps_cstr_copy_padded(lineBuf, label, sizeof(lineBuf) - 1u);
	lineBuf[sizeof(lineBuf) - 1u] = '\0';

	w_label = screen_arabic_font_get_string_width((unsigned char *)lineBuf);
	w_value = screen_arabic_font_get_string_width((unsigned char *)value_str);
	w_space = screen_arabic_font_get_string_width((unsigned char *)" ");

	while (w_space > 0 && (w_label + w_value + ((spaces + 1) * w_space) < max_width) && (hps_cstr_length(lineBuf) + hps_cstr_length(value_str) + 2u < sizeof(lineBuf))) {
		hps_cstr_append(lineBuf, sizeof(lineBuf), " ");
		spaces++;
	}
	if (hps_cstr_length(lineBuf) + hps_cstr_length(value_str) + 1u < sizeof(lineBuf)) {
		hps_cstr_append(lineBuf, sizeof(lineBuf), value_str);
	}
	screen_show_string_on_center(line, lineBuf);
}

void reciept_demo_show_transaction(transaction_t *transaction) {
	hps_cstr_define(tmp_value, 47);
	hps_cstr_define(sz_temp, 31);
	hps_cstr_define(s_tmp, 127);
	hps_cstr_define(sz_thousands_number, 39);
	hps_cstr_define(trans_type, 63);
	hps_cstr_define(label_buf, 47);
	int n_width = 300;
	int n_height = 0;
	int line = 1;
	bool isColor = (screen_is_color() != 0);

	LOG_MARK(LOG_MOD_DEMO_RCPT);
	if (!transaction) return;
    if (transaction->c_iso_msg_type == isoVenonPurchase ||
        transaction->c_iso_msg_type == isoBillPayment || transaction->c_iso_msg_type == isoDirectCharge ||
        transaction->c_iso_msg_type == isoNormalCharge || transaction->c_iso_msg_type == isoBalanceInquiry ||
        transaction->c_iso_msg_type == isoBillPaymentInq) {
        receipt_show_service(transaction, terminal_config_print_has_condition(transaction));
        return;
    }

    if (receipt_approved(transaction) && raster_page_open(5)) {
        raster_page_line(0,TXT(TRANSACTION_SUCCESSFUL),true);
        hps_cstr_format(s_tmp,sizeof(s_tmp),"%s: %s",TXT(TERMINAL),transaction->terminal_id);
        raster_page_line(1,s_tmp,false);
        hps_cstr_format(s_tmp,sizeof(s_tmp),"%s: %s",TXT(REFERENCE),transaction->reference.rrn);
        raster_page_line(2,s_tmp,false);
        receipt_show_amount(true,3,TXT(AMOUNT_RIAL),transaction->amount);
        raster_page_line(4,terminal_config_print_has_condition(transaction) ?
                         TXT(PRESS_ENTER_FOR_RECEIPT) : TXT(DEMO_TRANSACTION),false);
        if (raster_page_show()) return;
    }
    screen_clear();

    if (isColor) {
		n_width = 300;
		bmp_draw_bg_image(0, 0, "icon_tran_ok.jpg");
		screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_WHITE));
	} else {
		screen_get_size(&n_width, &n_height);
		if (n_width <= 0) n_width = 128;
		font_select(FONT_TARGET_DISPLAY, font_default_screen_size());
	}

	get_trans_type_to_print(transaction, trans_type);

	if (trans_type[0] == '\0') {
		hps_cstr_format(s_tmp, sizeof(s_tmp), "**%s**", TXT(TRANSACTION_SUCCESSFUL));
	} else {
		hps_cstr_format(s_tmp, sizeof(s_tmp), "*%s-%s*", TXT(TRANSACTION_SUCCESSFUL), trans_type);
	}

	if (isColor) {
		font_select_display_raw(FONT_SIZE_32_BOLD);
	}
	screen_show_string_on_center(0, s_tmp);

	if (isColor) {
		font_select_display_raw(FONT_SIZE_24_BOLD);
	}

	/* 1) Terminal ID */
	hps_cstr_format(tmp_value, sizeof(tmp_value), "%s", transaction->terminal_id);
	hps_cstr_copy(label_buf, sizeof(label_buf), TXT(TERMINAL));

	reciept_demo_draw_key_value_line(line++, label_buf, tmp_value, n_width);

	/* 2) RRN (if available) */
	if (transaction->reference.rrn[0] != '\0') {
		hps_cstr_format(tmp_value, sizeof(tmp_value), "%s", transaction->reference.rrn);
		hps_cstr_copy(label_buf, sizeof(label_buf), TXT(REFERENCE));

		reciept_demo_draw_key_value_line(line++, label_buf, tmp_value, n_width);
	}

	/* 3) Amount */
	{
		const char *p = transaction->amount;
		while (*p == '0') {
			p++;
		}
		if (isColor) {
			font_select(FONT_TARGET_DISPLAY, font_default_screen_size());
		}
		hps_cstr_copy_padded(sz_temp, *p ? p : "0", sizeof(sz_temp) - 1u);
		sz_temp[sizeof(sz_temp) - 1u] = '\0';
		common_thousands_group(sz_temp, sz_thousands_number);
		hps_cstr_format(tmp_value, sizeof(tmp_value), "%s", sz_thousands_number);
		hps_cstr_copy_padded(label_buf, TXT(AMOUNT_RIAL), sizeof(label_buf) - 1u);
		label_buf[sizeof(label_buf) - 1u] = '\0';
		reciept_demo_draw_key_value_line(line++, label_buf, tmp_value, n_width);
	}

	/* 4) Footer prompt */
	if (terminal_config_print_has_condition(transaction)) {
		if (isColor) {
			screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLACK));
			font_select(FONT_TARGET_DISPLAY, FONT_SIZE_12);
		}
		screen_show_string_on_center(line++, TXT(PRESS_ENTER_FOR_RECEIPT));
	} else {
		if (isColor) {
			screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_YELLOW));
			font_select(FONT_TARGET_DISPLAY, FONT_SIZE_12);
		}
		screen_show_string_on_center(line++, TXT(DEMO_TRANSACTION));
	}

	font_select_display_raw(FONT_SIZE_08);
	LOG_MARK(LOG_MOD_DEMO_RCPT);
}

//===================================================================================================================================

