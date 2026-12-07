#include "app/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "merchant/business_id.h"
#include "app/transaction_types.h"
#include "app/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "pal/sdk/Display.h"
#include "hal/card/hal_magcard_reader.h"
#include "receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "config/shift.h"
#include "pal/sdk/FileManagement.h"
#include "pal/pal_bitmap.h"
#include "app/menu.h"
#include "app/customer.h"
#include "pal/sdk/UI.h"
#include "protocol/messaging.h"
#include "app/transaction.h"
#include "receipt/receipt.h"
#include "app/terminal.h"
#include "hal/hal_net.h"
#include "crypto/des.h"
#include "protocol/iso8583_message.h"
#include "config/terminal_config.h"
#include "pal/sdk/BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pal_font.h"
#include "app/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/version.h"
#include "receipt/receipt.h"
#include "pal/pal_system.h"
#include "pal/pal_keyboard.h"
#include "hps/memory/hps_mempool.h"
//=============================================================================================================
#include "pal/sdk/arabic_farsi_api.h"
//#include "../Inc/cnv_chr.h"
#include "pal/pal_font.h"
#include "app/language.h"




int prePrintFlag = false;
bool repscroll_HeaderMustPrint = false ;
void reciept_paper_print_signal_strength() {
	unsigned char signal = 5;
	//int wifiSignal;
	char Result[64];
	strcpy(Result, TR_CP1256("شارژ باتری تکمیل است", "Connection Strength"));
	switch (terminal_config_get_connection_type())	{
	case CONNECTION_TYPE_GPRS:
		WlGetSignal(&signal);
		switch (signal)		{
		case 0x00:
			strcat(Result, "5");
			printer_print_line(Result, 'C');
			break;
		case 0x01:
			strcat(Result, "4");
			printer_print_line(Result, 'C');
			break;
		case 0x02:
			strcat(Result,"3");
			printer_print_line(Result, 'C');
			break;
		case 0x03:
			strcat(Result,"2");
			printer_print_line(Result, 'C');
			break;
		case 0x04:
			strcat(Result, "1");
			printer_print_line(Result, 'C');
			break;
		case 0x05:
			strcat(Result, "0");
			printer_print_line(Result, 'C');
			break;
		default:
			break;
		}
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

	char BatteryLevel[64];
	unsigned char battery_status;

	strcpy(BatteryLevel, TR_CP1256("تست کارت غیر تماسی: ", "Battery Level"));
	battery_status = pal_system_battery_level();
	switch (battery_status) {
	case 0:
		strcat(BatteryLevel, TR_CP1256("دستگاه فاقدپیکربندی است", "Err1 Low Battery"));
		strcat(BatteryLevel, TR_CP1256("باتری پایانه ", "Err1 Low Battery"));
		printer_print_line(BatteryLevel, 'C');
		break;
	case 1:
		strcat(BatteryLevel, "%25");
		printer_print_line(BatteryLevel, 'C');
		break;
	case 2:
		strcat(BatteryLevel, "%50");
		printer_print_line(BatteryLevel, 'C');
		break;
	case 3:
		strcat(BatteryLevel, "%75");
		printer_print_line(BatteryLevel, 'C');
		break;
	case 4:
	case 6:
		strcat(BatteryLevel, "%100");
		printer_print_line(BatteryLevel, 'C');
		break;
	case 5:
		strcat(BatteryLevel, TR_CP1256("درصد باتری: ", "Battery Is Charging"));
		printer_print_line(BatteryLevel, 'C');
		break;
	default:
		break;
	}
}
void reciept_paper_print_connection_type(void) {
	char conection_type[128];

	strcpy(conection_type, TR_CP1256("شناسه غیرمجاز", "Connect With"));
	switch (terminal_config_get_connection_type())
	{
	case CONNECTION_TYPE_GPRS:

		strcat(conection_type, TR_CP1256("تلفن", "Connection Type GPRS"));
		printer_print_line(conection_type, 'C');
		break;
	case CONNECTION_TYPE_HDLC:
		strcat(conection_type, TR_CP1256("نوع اتصال", "Connection Type Modem"));
		printer_print_line(conection_type, 'C');
		break;
	case CONNECTION_TYPE_LAN:
		strcat(conection_type, TR_CP1256("جی پی آر اس", "Connection Type LAN"));
		//strcat(conectionType, TR_CP1256("ارتباط از طریق ", "Connection Type LAN"));
		printer_print_line(conection_type, 'C');
		break;
	case CONNECTION_TYPE_WIFI:
		strcat(conection_type, TR_CP1256("شناسه اشتباه است", "Connection Type WiFi"));
		printer_print_line(conection_type, 'C');
		break;
	default:
		break;
	}
}
void reciept_paper_print_pin_requirement(Transaction*thisTransaction) {
	uint8_t buffer[128] = { 0 };
	if (transaction_is_kahroba(thisTransaction)) {
		strcpy(buffer, TR_CP1256("تنظیمات مخفی", "Transaction"));
		strcat(buffer, " ");
		strcat(buffer, TR_CP1256("تراکنش", "Contactless"));
		strcat(buffer, " ");
		if (transaction_kahroba_get_pin_requirement(thisTransaction)) {
		strcat(buffer, TR_CP1256("بدون رمز", "With PIN"));
		}
		else {
			strcat(buffer, TR_CP1256("کیوآر", "Without PIN"));
		}
	}
	else {
		strcpy(buffer, TR_CP1256("تنظیمات مخفی", "Transaction"));
		strcat(buffer, " ");
		strcat(buffer, TR_CP1256("تماسی", "Magnetic"));
		strcat(buffer, " ");
			strcat(buffer, TR_CP1256("بدون رمز", "With PIN"));
	}


	
	printer_print_line(buffer, 'C');
}

void reciept_paper_print_picc_status(int PiccStatus) {
	char picc_result[64];
	
	strcpy(picc_result, TR_CP1256("شناسایی ناموفق", "Picc Test"));
	switch (PiccStatus)
	{
	case PICC_OK:
		strcat(picc_result, TR_CP1256("فاقد ماژول غیر تماسی", "Picc Detected"));
		printer_print_line(picc_result, 'C');
		break;
	case PICC_NOT_OK:
		strcat(picc_result, TR_CP1256("لغو توسط کاربر", "Picc Not Detected"));
		printer_print_line(picc_result, 'C');
		break;
	case PICC_CANCELED:
		strcat(picc_result, TR_CP1256("شناسایی موفق", "Picc Canceled"));
		printer_print_line(picc_result, 'C');
		break;
	case PICC_NOT_EXIST:
		strcat(picc_result, TR_CP1256(" کارت خود را مقابل دستگاه بگیرید", "Picc Not Exist"));
		printer_print_line(picc_result, 'C');
		break;
	default:
		break;
	}
}

int print_init_font(void) {
	uint32_t id = font_open_file("PRNFONT.FONT");
	if (id != (uint32_t)AR_OPENFILE_ERROR && id != (uint32_t)AR_PARA_ERROR) {
		font_select_raw(FONT_TARGET_PRINTER, id, FONT_SIZE_08);
	} else if (g_printer_font_handle != 0u) {
		font_select(FONT_TARGET_PRINTER, FONT_PRINTER_DEFAULT_SIZE);
	}
	printer_arabic_font_initialize();
	printer_arabic_set_align(AR_ALIGN_CENTER);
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
				if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("کارمزد: 0441 ریال", "Out of Paper"), TR("کاغذ تمام شد", "Try Again"))) {
					PrnInit();
					return b_ret;
				}
				break;
			case 0x08:
				if (!ui_show_dialog(DIALOG_PLS_WAIT, 2, TR("چاپ با مشکل مواجه شده است.", "Printer Is Printer Overheated"), TR("در حال بارگذاری ...", "Please Wait"))) {
					PrnInit();
					return b_ret;
				}
				break;
			default:
				if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("اخذ رسید با کلید تایید", "Print Has Error"), TR("کاغذ تمام شد", "Try Again"))) {
					PrnInit();
					return b_ret;
				}
				break;
			}
		}
	}
	PrnInit();
	return b_ret;
}
void reciept_paper_print_rrn_and_trace_number(const Transaction* pti) {
	char buffer[100] = { 0 };
	//int err = pti->CommunicationError;
	int err = 0;

	if (strlen(pti->reference_number) > 0) {
		int i = 0;
		char ref_temp[13] = { 0 };
		strcpy(ref_temp, pti->reference_number);
		while (ref_temp[i] == '0') {
			i++;
			if (i == strlen(ref_temp) || i == 13) {
				err = -1;
				break;
			}
		}
	}
	else
		err = -1;

	if (err != 0) {
		memset(buffer, 0, sizeof(buffer));
		sprintf(buffer, "%d", pti->trace_number);
		printform_print_field(TR("تغییر بستر ارتباطی", "Trace"), buffer);
	}
	else {
		if (terminalConfig.two_line_status == 0x00) {
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "%d / %s", pti->trace_number, pti->reference_number);
			printform_print_field(TR("تراکنش موفق", "Trace Number"), buffer);
		}
		else if (terminalConfig.two_line_status == 0x01) {
			printform_print_field(TR("شماره پیگیری", "Refno"), (char *)pti->reference_number);
			memset(buffer, 0, sizeof(buffer));
			sprintf(buffer, "%d", pti->trace_number);
			printform_print_field(TR("تغییر بستر ارتباطی", "Trace"), buffer);
		}
	}
}
void printform_print_current_date_time() {
	char buffer[256];
	char sz_time[64];
	char sz_date[64];
	int len;
	int len2;
	int len3;


	//char buffTime[32];
	//char buffDate[128];
	//char tmp[3] = { 0 };



	DateTime gregorianDateTime;
	DateTime persianDateTime;

	

	memset(&gregorianDateTime, 0, sizeof(gregorianDateTime));
	memset(&persianDateTime, 0, sizeof(persianDateTime));

	terminal_get_date_time(&gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&persianDateTime, &gregorianDateTime);
	//sprintf(buffDate, "%2.2d/%2.2d/%4.4d", persianDateTime.Day, persianDateTime.Month, persianDateTime.Year);
	//sprintf(buffTime, "%2.2d:%2.2d", gregorianDateTime.Hour, gregorianDateTime.Minute);

	//sprintf(szTime, "%2.2d:%2.2d", gregorianDateTime.hour, gregorianDateTime.minutes);
	sprintf(sz_time, "%2.2d:%2.2d:%2.2d", gregorianDateTime.hour, gregorianDateTime.minutes, gregorianDateTime.seconds);
	sprintf(sz_date, "%2.2d/%2.2d/%4.4d", persianDateTime.day, persianDateTime.month, persianDateTime.year);
	len =  printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_date);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_time);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	strcpy(buffer, sz_date);
	while (len + len2 + len3 < 380) {
		strcat(buffer, "\x20");
		len += len3;
	}
	strcat(buffer, sz_time);

	printer_print_line(buffer, 'C');
}
void reciept_paper_print_date_time(const Transaction* pti) {
	char buffer[256];
	char time[64];
	char date[64];
	int len1;
	int len2;
	int len3;

	sprintf(time, "%2.2d:%2.2d:%2.2d", pti->gregorianDateTime.hour, pti->gregorianDateTime.minutes, pti->gregorianDateTime.seconds);
	sprintf(date, "%2.2d/%2.2d/%4.4d", pti->solarDateTime.day, pti->solarDateTime.month, pti->solarDateTime.year);
	len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)date);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)time);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	strcpy(buffer, date);
	while (len1 + len2 + len3 < 380) {
		strcat(buffer, "\x20");
		len1 += len3;
	}
	strcat(buffer, time);
	printer_print_line(buffer, 'C');
}
void printform_print_current_date_time_legacy(void) {
	char buffer[256];
	char sz_time[64];
	char sz_date[64];
	int len1;
	int len2;
	int len3;



	DateTime gregorianDataTime;
	DateTime solarDateTime;

	terminal_get_date_time(&gregorianDataTime);
	date_time_convert_date_from_gregorian_to_persian(&solarDateTime, &gregorianDataTime);

	sprintf(sz_time, "%2.2d:%2.2d:%2.2d", gregorianDataTime.hour, gregorianDataTime.minutes, gregorianDataTime.seconds);
	sprintf(sz_date, "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year);
	len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_date);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_time);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	strcpy(buffer, sz_date);
	while (len1 + len2 + len3 < 380) {
		strcat(buffer, "\x20");
		len1 += len3;
	}
	strcat(buffer, sz_time);

	printer_print_line(buffer, 'C');
}
void printform_print_line_resource(const char* szTextUtf8, char Align) {
	char cp_buf[128] = { 0 };
	if (!szTextUtf8 || szTextUtf8[0] == '\0') return;
	fontManagement_utf8ToPaxPS(szTextUtf8, cp_buf, sizeof(cp_buf));
	printer_print_line(cp_buf, Align);
}
void printform_print_solid_line(void) {
	char sz_line[50];
	memset(sz_line, '-', 50);
	sz_line[printer_get_length_width()] = '\0';
	printer_print_line(sz_line, 'C');
}
void printform_print_field2(const char* szFieldNameUtf8, char *sz_data) {
    char sz_text[50] = {0};
    char sz_space[50] = {0};
    int n_field_name_length, n_data_length;
    char cp_field[96] = { 0 };
    const char *sz_field_name = "";
    char c_colon = (szFieldNameUtf8 == NULL || szFieldNameUtf8[0] == '\0') ? ' ' : ':';
    if (szFieldNameUtf8 && szFieldNameUtf8[0] != '\0') { fontManagement_utf8ToPaxPS(szFieldNameUtf8, cp_field, sizeof(cp_field)); sz_field_name = cp_field; }
    n_field_name_length = strlen(sz_field_name);
	n_data_length = strlen(sz_data);
    if ((n_field_name_length + n_data_length + 1) > printer_get_length_width()) {
        printform_print_field(szFieldNameUtf8, "");
        printform_print_field(NULL, sz_data);
    } else if ((n_field_name_length + n_data_length + 1) == printer_get_length_width()) {
		sprintf(sz_text, "%s%c%s", sz_field_name, c_colon, sz_data);
        printer_print_line(sz_text, 'R');
	} else {
        memset(sz_space, ' ', printer_get_length_width() - (n_field_name_length + n_data_length + 1));
        sprintf(sz_text, "%s%c%s%s", sz_field_name, c_colon, sz_space, sz_data);
        printer_print_line(sz_text, 'R');
    }
}
void printform_print_field(const char* szFieldNameUtf8, char *sz_data) {
    char sz_text[256] = {0};
	char buffer[64];
    int n_field_name_length, n_data_length, n_space_len;

	char cp_field[96] = { 0 };
	const char *sz_field_name = "";
	if (szFieldNameUtf8 && szFieldNameUtf8[0] != '\0') { fontManagement_utf8ToPaxPS(szFieldNameUtf8, cp_field, sizeof(cp_field)); sz_field_name = cp_field; }

	sprintf(buffer, "%s:", sz_field_name);
	n_field_name_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)buffer);
	n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sz_data);
	n_space_len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)"\x20");

	strcpy(sz_text, buffer);

	while (n_field_name_length + n_data_length + n_space_len < 380) {
		strcat(sz_text, "\x20");
		n_field_name_length += n_space_len;
	}
	strcat(sz_text, sz_data);

	printer_print_line(sz_text, 'R');
}
void printform_print_field_reverse(const char* szFieldNameUtf8, char *sz_data) {
	char sz_text[256] = { 0 };
	char buffer[64];
	int n_field_name_length, n_data_length, n_space_len;

	char cp_field[96] = { 0 };
	const char *sz_field_name = "";
	if (szFieldNameUtf8 && szFieldNameUtf8[0] != '\0') { fontManagement_utf8ToPaxPS(szFieldNameUtf8, cp_field, sizeof(cp_field)); sz_field_name = cp_field; }

	sprintf(buffer, "%s:", sz_field_name);
	n_field_name_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)buffer);
	n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sz_data);
	n_space_len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)"\x20");

	strcpy(sz_text, buffer);

	while (n_field_name_length + n_data_length + n_space_len < 370) {
		strcat(sz_text, "\x20");
		n_field_name_length += n_space_len;
	}
	strcat(sz_text, sz_data);

	printer_print_line_rev(sz_text);
}
void str_pad_with_space(char* io_lpszText, WORD i_wLen) {
	char tmp[32] = { 0 };
	int len = strlen(io_lpszText);
	if ((len >= i_wLen) || (i_wLen == 0))
		return;
	memset(tmp, ' ', i_wLen);
	memcpy(tmp + (i_wLen - len), io_lpszText, len);
	tmp[i_wLen] = 0;
	strcpy(io_lpszText, tmp);
}
void printform_print_header(const char* sz_terminal_id) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintHeader()");
#endif
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };

	const char* szFieldUtf8 = NULL;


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


		strcpy(tmp2, terminal_config_get_merchant_name(sz_terminal_id));
		str_trim_space(tmp2);
		fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);
		if (*terminal_config_get_merchant_phone_number(sz_terminal_id)) {
			strcpy(tmp1, terminal_config_get_merchant_phone_number(sz_terminal_id));
			str_trim_space(tmp1);
			fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);
			if ((strlen(tmp2) + strlen(tmp1)) < 30) {
				sprintf(buffer, "%s-%s", tmp2, tmp1);
			}
			else {
				sprintf(buffer, "%s", tmp2);
				//sprintf(buffer, "%s-%s", tmp2  + (30 - strlen(tmp1) - strlen("-")), tmp1);
			}
		}
		else {
			//sprintf(buffer, "%s", tmp2);

			char temporary[100] = { 0 };
			
			strcpy(temporary, terminal_config_get_main_merchant_phone_number());
			str_trim_space(temporary);
			fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);




			if ((strlen(tmp2) + strlen(temporary)) < 30) {
				sprintf(buffer, "%s-%s", tmp2, temporary);
			}
			else {
				sprintf(buffer, "%s", tmp2);
				//sprintf(buffer, "%s-%s", tmp2  + (30 - strlen(tmp1) - strlen("-")), tmp1);
			}
		}
		//=========================================================================================================================
		printer_print_line(buffer, 'C');
		//=========================================================================================================================
		if (*terminal_config_get_merchant_phone_number(sz_terminal_id)) {
			if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
				strcpy(buffer, terminal_config_get_merchant_phone_number(sz_terminal_id));
				/* already CP1256 */
				szFieldUtf8 = TR("تلفن پذیرنده", "Merchant Phone");
			}
		}
		else if (*terminal_config_get_merchant_postal_code(sz_terminal_id)) {
			strcpy(buffer, terminal_config_get_merchant_postal_code(sz_terminal_id));
			/* already CP1256 */
			szFieldUtf8 = TR("کدپستی", "Postal Code");
		}
		//else if (*terminalConfig_getMerchantAdderss(szTerminalID)) {
		//	strcpy(buffer, terminalConfig_getMerchantAdderss(szTerminalID));
		//	/* already CP1256 */
		//	szFieldUtf8 = TR("آدرس", "Address");
		//}
		if (szFieldUtf8 != NULL) {
		printform_print_field(szFieldUtf8, buffer);
	}
	}
	break;
	case false:
	{
		if (strcmp(terminal_config_get_main_terminal_id(), sz_terminal_id)
			&&
			strcmp(terminal_config_get_charge_terminal_id(), sz_terminal_id)) {
			strcpy(buffer, terminal_config_get_main_merchant_name());
			/* already CP1256 */
			printer_print_line(buffer, 'C');
		}

		strcpy(tmp2, terminal_config_get_merchant_name(sz_terminal_id));
		str_trim_space(tmp2);
		fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

		if (*terminal_config_get_merchant_phone_number(sz_terminal_id)) {
			strcpy(tmp1, terminal_config_get_merchant_phone_number(sz_terminal_id));
			str_trim_space(tmp1);
			fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);
			if ((strlen(tmp2) + strlen(tmp1)) < 30) {
				sprintf(buffer, "%s-%s", tmp2, tmp1);
			}
			else {
				sprintf(buffer, "%s", tmp2);
			}
		}
		else {
			sprintf(buffer, "%s", tmp2);
		}

		//strcpy(tmp1, terminalConfig.merchant1TelePhoneNumber);
		//strTrimSpace(tmp1);
		//fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

		//=========================================================================================================================
		printer_print_line(buffer, 'C');
		//=========================================================================================================================
		if (*terminal_config_get_merchant_phone_number(sz_terminal_id)) {
			if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
				strcpy(buffer, terminal_config_get_merchant_phone_number(sz_terminal_id));
				/* already CP1256 */
				szFieldUtf8 = TR("تلفن پذیرنده", "Merchant Phone");
			}
		}
		else if (*terminal_config_get_merchant_postal_code(sz_terminal_id)) {
			strcpy(buffer, terminal_config_get_merchant_postal_code(sz_terminal_id));
			/* already CP1256 */
			szFieldUtf8 = TR("کدپستی", "Postal Code");
		}
		else if (*terminal_config_get_merchant_adderss(sz_terminal_id)) {
			strcpy(buffer, terminal_config_get_merchant_adderss(sz_terminal_id));
			/* already CP1256 */
			szFieldUtf8 = TR("آدرس", "Address");
		}
		if (szFieldUtf8 != NULL) {
		printform_print_field(szFieldUtf8, buffer);
	}
	}
	break;
	}
}

void printer_print_transaction_title(char* sz_text) {
	switch (terminal_config_get_paper_reciept_high_light_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_print_line_rev(sz_text);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		printer_print_line(sz_text, 'C');
		break;
	}
}
void reciept_paper_print_terminal_id(Transaction* pti) {
	char sz_term_id[64] = { 0 };
	char sz_temp[64] = { 0 };
	short n_shift = pti->n_shift;

	if (pti)
		strcpy(sz_term_id, pti->terminalId);
	else
		strcpy(sz_term_id, terminal_config_get_main_terminal_id());

	strcpy(sz_temp, sz_term_id);
	fontManagement_arabic_convertStringToPaxPS(sz_temp, -1, 0);
	if (terminal_config_get_shift_printing_status() == true) {
		char buffer[64] = { 0 };
		if (!n_shift) {
			//if (0 == terminalConfig_getMerchantCurrentShift(szTermId)->shiftNumber)
			//	merchant_LoadCurrentShift(szTermId);
			n_shift = terminal_config_get_merchant_current_shift(sz_term_id)->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			sprintf(buffer, "%s/%d", sz_temp, n_shift);
		}
		printform_print_field(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
	}
	else
		printform_print_field(TR("شماره پذیرنده", "Terminal"), sz_temp);
}
void reciept_paper_print_terminal_id_and_date_time_1(Transaction* transaction) {
	DateTime gregorianDateTime = { 0 };
	DateTime solarDateTime = { 0 };
	(transaction == NULL) ? (terminal_get_date_time(&gregorianDateTime), date_time_convert_date_from_gregorian_to_persian(&solarDateTime, &gregorianDateTime)) : (false);
	//================================================================================================================
	char temporary[100 + 1] = { 0 };
	//================================================================================================================
	char terminalId[64];
	memset(terminalId, NULL, sizeof(terminalId));
	(transaction == NULL) ? (strcpy(terminalId, terminal_config_get_main_terminal_id())) : (strcpy(terminalId, transaction->terminalId));
	strcpy(temporary, terminalId);
	fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
	//================================================================================================================
	char time[64] = { 0 };
	memset(time, NULL, sizeof(time));
	switch (terminal_config_get_shift_printing_status()) {
	case true:
		(transaction == NULL) ?
			(sprintf(time, "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes))
			:
			(sprintf(time, "%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes))
			;
		break;
	case false:
		(transaction == NULL) 
			?
			(sprintf(time, "%2.2d:%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes, solarDateTime.seconds))
			:
			(sprintf(time, "%2.2d:%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes, transaction->solarDateTime.seconds));
		
		break;
	}
	//===========================================================================================================================================
	char date[64] = { 0 };
	memset(date, NULL, sizeof(date));
	(transaction == NULL) 
		?
		(sprintf(date, "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year))
		:
		(sprintf(date, "%2.2d/%2.2d/%4.4d", transaction->solarDateTime.day, transaction->solarDateTime.month, transaction->solarDateTime.year));
	;
	//================================================================================================================

	//================================================================================================================
	if (terminal_config_get_shift_printing_status()==true) {
		char buffer[64] = { 0 };
		//-------------------------------------------print terminlId---------------------------------------------------
		memset(buffer, NULL, sizeof(buffer));
		short n_shift = (transaction == NULL) ? (0) : (transaction->n_shift);
		if (!n_shift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			n_shift = terminal_config_get_merchant_current_shift(terminalId)->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			sprintf(buffer, "%s/%d", temporary, n_shift);
		}
		printform_print_field(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
		//-------------------------------------------print dateTime----------------------------------------------------
		memset(buffer, NULL, sizeof(buffer));
		int len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)date);
		int len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)time);
		int len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)"\x20");

		strcpy(buffer, date);
		while (len1 + len2 + len3 < 380) {
			strcat(buffer, "\x20");
			len1 += len3;
		}
		strcat(buffer, time);

		printer_print_line(buffer, 'C');
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		char buffer[64];
		memset(buffer, NULL, sizeof(buffer));
		sprintf(buffer, "%s-%s-%s", time, date, terminalId);//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		printform_print_field(TR("پذیرنده/شیفت", "Terminal Date Time"), buffer);
	}
}
void reciept_paper_print_terminal_id_and_date_time(Transaction* transaction) {
	DateTime gregorianDateTime = { 0 };
	DateTime solarDateTime = { 0 };
	(transaction == NULL) ? (terminal_get_date_time(&gregorianDateTime), date_time_convert_date_from_gregorian_to_persian(&solarDateTime, &gregorianDateTime)) : (false);
	//================================================================================================================
	char temporary[100 + 1] = { 0 };
	//================================================================================================================
	char terminalId[64];
	memset(terminalId, NULL, sizeof(terminalId));
	(transaction == NULL) ? (strcpy(terminalId, terminal_config_get_main_terminal_id())) : (strcpy(terminalId, transaction->terminalId));
	strcpy(temporary, terminalId);
	fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
	//================================================================================================================
	char time[64] = { 0 };
	memset(time, NULL, sizeof(time));
	switch (terminal_config_get_shift_printing_status()) {
	case true:
		(transaction == NULL) ?
			(sprintf(time, "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes))
			:
			(sprintf(time, "%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes))
			;
		break;
	case false:
		(transaction == NULL) 
			?
			//(sprintf(time, "%2.2d:%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes, solarDateTime.seconds))
			(sprintf(time, "%2.2d:%2.2d", solarDateTime.hour, solarDateTime.minutes))
			:
			//(sprintf(time, "%2.2d:%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes, transaction->solarDateTime.seconds));
			(sprintf(time, "%2.2d:%2.2d", transaction->solarDateTime.hour, transaction->solarDateTime.minutes));
		
		break;
	}
	//===========================================================================================================================================
	char date[64] = { 0 };
	memset(date, NULL, sizeof(date));
	(transaction == NULL) 
		?
		(sprintf(date, "%2.2d/%2.2d/%4.4d", solarDateTime.day, solarDateTime.month, solarDateTime.year))
		:
		(sprintf(date, "%2.2d/%2.2d/%4.4d", transaction->solarDateTime.day, transaction->solarDateTime.month, transaction->solarDateTime.year));
	;
	//================================================================================================================

	//================================================================================================================
	if (terminal_config_get_shift_printing_status()==true) {
		char buffer[64] = { 0 };
		//-------------------------------------------print terminlId---------------------------------------------------
		memset(buffer, NULL, sizeof(buffer));
		short n_shift = transaction->n_shift;
		if (!n_shift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			n_shift = terminal_config_get_merchant_current_shift(terminalId)->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			sprintf(buffer, "%s/%d", temporary, n_shift);
		}
		printform_print_field(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
		//-------------------------------------------print dateTime----------------------------------------------------
		reciept_paper_print_date_time(transaction);
		//------------------------------------------------------------------------------------------------------------
	}
	else {
		char buffer[64];
		memset(buffer, NULL, sizeof(buffer));
		sprintf(buffer, "%s/%s-%s", terminalId, time, date );//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		printform_print_field(TR("پذیرنده/شیفت", "Terminal Date Time"), buffer);
	}
}
//This is better
void reciept_paper_print_merchant_id(Transaction* transaction) {
	char merchantId[64] = { 0 };
	char temporary[64] = { 0 };
	short n_shift = transaction->n_shift;

	if (transaction != NULL)
		strcpy(merchantId, transaction->merchantId);
	else
		strcpy(merchantId, terminal_config_get_main_merchant_id());

	strcpy(temporary, merchantId);
	fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
	if (terminal_config_get_shift_printing_status()==true) {
		char buffer[64] = { 0 };
		if (!n_shift) {
			//if (0 == terminalConfig_getMerchantCurrentShift(merchantId)->shiftNumber)
			//	merchant_LoadCurrentShift(merchantId);
			n_shift = terminal_config_get_merchant_current_shift(merchantId)->shift_number;
		}
		sprintf(buffer, "%s/%d", temporary, n_shift);
		printform_print_field(TR("ش.پرداخت", "Merchant Shift"), buffer);
	}
	else {
		printform_print_field(TR("تراکنش", "Merchant"), temporary);
	}
}

//This is main function for voucher id in isoNormalCharge
void reciept_paper_print_voucher_id(Transaction* transaction) {
	char sz_temp[64] = { 0 };

	strcpy(sz_temp, terminal_config_get_charge_terminal_id());
	fontManagement_arabic_convertStringToPaxPS(sz_temp, -1, 0);
	if (terminal_config_get_shift_printing_status()==true) {
		char buffer[64] = { 0 };
		if (!transaction->n_shift) {
			//if (0 == terminalConfig_getMerchantCurrentShift(terminalConfig_getChargeTerminalId())->shiftNumber)
			//	merchant_LoadCurrentShift(terminalConfig_getChargeTerminalId());
			transaction->n_shift = terminal_config_get_merchant_current_shift(terminal_config_get_charge_terminal_id())->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			sprintf(buffer, "%s/%d", sz_temp, transaction->n_shift);
		}
		printform_print_field(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
	}
	else {
		printform_print_field(TR("شماره پذیرنده", "Terminal"), sz_temp);
	}
}
void reciept_paper_print_voucher_id_and_date_time(Transaction* thisTransaction) {
	char temporary[100 + 1] = { 0 };	
	//=============================================================================================================================
	char terminalId[64] = { 0 };
	memset(terminalId, NULL, sizeof(terminalId));
	strcpy(terminalId, terminal_config_get_charge_terminal_id());
	strcpy(temporary, terminalId);
	fontManagement_arabic_convertStringToPaxPS(temporary, -1, 0);
	//=============================================================================================================================
	char time[64] = { 0 };
	char date[64] = { 0 };
	memset(time, NULL, sizeof(time));
	if (terminal_config_get_shift_printing_status() == true) {
		sprintf(time, "%2.2d:%2.2d", thisTransaction->solarDateTime.hour, thisTransaction->solarDateTime.minutes);
	}
	else {
		//sprintf(time, "%2.2d:%2.2d:%2.2d", thisTransaction->solarDateTime.hour, thisTransaction->solarDateTime.minutes, thisTransaction->solarDateTime.seconds);
		sprintf(time, "%2.2d:%2.2d", thisTransaction->solarDateTime.hour, thisTransaction->solarDateTime.minutes);
	}
	memset(date, NULL, sizeof(date));
	sprintf(date, "%2.2d/%2.2d/%4.4d", thisTransaction->solarDateTime.day, thisTransaction->solarDateTime.month, thisTransaction->solarDateTime.year);
	//=============================================================================================================================
	if (terminal_config_get_shift_printing_status() == true) {
		char buffer[64] = { 0 };
		//-------------------------------------------print terminlId---------------------------------------------------
		memset(buffer, NULL, sizeof(buffer));
		short n_shift = thisTransaction->n_shift;


		if (!n_shift) {
			//if (terminalConfig_getMerchantCurrentShift(terminalId)->shiftNumber == 0) {
			//	merchant_LoadCurrentShift(terminalId);
			//}
			n_shift/*thisTransaction->nShift*/ = terminal_config_get_merchant_current_shift(terminalId)->shift_number;
		}
		if (terminal_config_get_shift_status() == true) {
			sprintf(buffer, "%s/%d", temporary, n_shift);
		}
		printform_print_field(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
		//-------------------------------------------print dateTime----------------------------------------------------------------
		reciept_paper_print_date_time(thisTransaction);
		//-------------------------------------------------------------------------------------------------------------------------
	}
	else {
		char buffer[64];
		memset(buffer, NULL, sizeof(buffer));
		sprintf(buffer, "%s-%s-%s", time, date, terminalId);//sprintf(buffer, "%s-%s/%s",  time, date, terminalId);
		printform_print_field(TR("پذیرنده/شیفت", "Terminal Date Time"), buffer);
	}
}
void reciept_paper_print_card_number(Transaction *transaction) {
	char sz_temp[17] = { 0 };
	char sz_temp2[255 + 1] = { 0 };
	int len;
	int len2;
	int len3;
	
	if (transaction_is_kahroba(transaction) && transaction->c_iso_msg_type == isoSale) {

		//strncat(szTemp, transaction->kahroba.last4DigitsOfPan, strlen(transaction->kahroba.last4DigitsOfPan));
		strncat(sz_temp, transaction_kahroba_get_last4_digits_of_pan(transaction), 4);
		strcat(sz_temp, " ** ");
		strncat(sz_temp, transaction_kahroba_get_bin(transaction), 6);


		//strcpy(szTemp2,TR_CP1256("کارت اعتباری ایران کیش", "Card Number"));
		strcpy(sz_temp2, card_get_issuer_bank_name_cp1256(transaction_kahroba_get_bin(transaction)));
	}
	else {
		//6395991062245534
		strncat(sz_temp, transaction->track2 + 12, 4);
		strcat(sz_temp, " ** ");
		strncat(sz_temp, transaction->track2, 6);


		strcpy(sz_temp2, card_get_issuer_bank_name_cp1256(transaction->track2));
	}
	len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_temp);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_temp2);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	while (len + len2 + len3 < 380) {
		strcat(sz_temp2, "\x20");
		len2 += len3;
	}
	strcat(sz_temp2, sz_temp);
	printer_print_line(sz_temp2, 'r');
}
void reciept_paper_print_string_of_card_number(char* szTrack2Data) {
	char sz_temp[17] = { 0 };
	char sz_temp2[255 + 1] = { 0 };
	int len;
	int len2;
	int len3;

	//6395991062245534
	strncat(sz_temp, szTrack2Data + 12, 4);
	strcat(sz_temp, " ** ");
	strncat(sz_temp, szTrack2Data, 6);

	strcpy(sz_temp2, card_get_issuer_bank_name_cp1256(szTrack2Data));
	len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_temp);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_temp2);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	while (len + len2 + len3 < 380) {
		strcat(sz_temp2, "\x20");
		len2 += len3;
	}
	strcat(sz_temp2, sz_temp);
	printer_print_line(sz_temp2, 'r');
}

void printform_print_amount(const char* szFieldNameUtf8, char* amount, int b_rev) {
	char sz_temp[24 + 1] = { 0 };
	char sz_thousands_number[40] = { 0 };
	int len, len2, len3;
	char* p = amount;
	while (*p == '0') p++;
	strcpy(sz_temp, *p ? p : "0");

	if (0) {}
	else {
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD);
	}
	common_thousands_group(sz_temp, sz_thousands_number);

	len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)sz_thousands_number);
	char cp_field_amt[96] = { 0 };
	if (szFieldNameUtf8 && szFieldNameUtf8[0] != '\0') { fontManagement_utf8ToPaxPS(szFieldNameUtf8, cp_field_amt, sizeof(cp_field_amt)); }
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)cp_field_amt);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char *)"\x20");

	if (len + len2 + len3 > 380) {
		switch (b_rev) {
		case 1:
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);//index 4:font size 48 - index 5:font size 36
			break;
		case 0:
		case 2:
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);//index 4:font size 48 - index 5:font size 36*/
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
	
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
}
void printform_print_volum(const char* szFieldNameUtf8, char* amount, int b_rev) {
	char sz_temp[25] = { 0 };

	char* p = amount;
	while (*p == '0') p++;
	strcpy(sz_temp, *p ? p : "0");

	if (b_rev == 1)
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle,FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD);//index 4:font size 48 - index 5:font size 36
	else if (b_rev == 0 || b_rev == 2)
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle,FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);//index 4:font size 48 - index 5:font size 36


	switch (deviceModel) {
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
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
}
bool reciept_paper_print_transaction(Transaction* transaction, int n_print_number) {
	LOG_DBG(LOG_MOD_PRINTER, "transaction->cIsoMsgType: %hhd, nPrintNumber: %d", transaction->c_iso_msg_type, n_print_number);
	bool b_res = false;
	if (transaction->c_iso_msg_type != isoSalewID) {
		LOG_MARK(LOG_MOD_PRINTER);
		transaction->test_status = false;
	}

	switch (transaction->c_iso_msg_type) {
	case isoBalanceInquiry:
		LOG_MARK(LOG_MOD_PRINTER);
		reciept_paper_print_account_balance(transaction);
		break;
		//case isoBalanceInquiry:
	case isoSale:
	case isoSale:
	case isoSale:
		LOG_MARK(LOG_MOD_PRINTER);
		b_res = printform_print_balance(transaction);
		break;
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSalewID:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
		if (transaction->actionCode == 0 && !transaction->communication_error) {
			LOG_MARK(LOG_MOD_PRINTER);
			b_res = printform_print_purchase_successful(transaction, n_print_number);
		}
		else {
			LOG_MARK(LOG_MOD_PRINTER);
			b_res = printform_print_purchase(transaction, n_print_number);
		}
		break;

	case isoSale:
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
		//#ifdef DEBUG_LEVEL_ON_PRINTER
		//			communicationPort_usb_string_send("reciept_paper_printTransaction() 13", "", "");
		//#endif
		//
		//			if (terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON) {
		//#ifdef DEBUG_LEVEL_ON_PRINTER
		//				communicationPort_usb_string_send("reciept_paper_printTransaction() 14", "", "");
		//#endif
		//				timer_setTimeOut(&menuTimer, 5 SECONDS);
		//			}
		//
		//			if (uiShowDialog(
		//				//terminalConfig_getMerchantRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ON ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK,
		//				terminalConfig_getBillRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_BILL_IS_ON ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK,
		//				2, //				TR("محل امضای مشتری", "Print Merchant Receipt"), //				TR("آیا رسید فروشگاه", "Print Merchant Receipt"))
		//				) {
		//#ifdef DEBUG_LEVEL_ON_PRINTER
		//				communicationPort_usb_string_send("reciept_paper_printTransaction() 15", "", "");
		//#endif
		//				transaction->nPrintType = PRINT_TYPE_FULL;
		//				timer_setTimeOut(&menuTimer, 15 SECONDS);
		//				//bRes = printform_PrintBillpayment(transaction, 0x01);
		//				bRes = printform_PrintBillpayment(transaction, nPrintNumber);
		//			}
		//#ifdef DEBUG_LEVEL_ON_PRINTER
		//			communicationPort_usb_string_send("reciept_paper_printTransaction() 16", "", "");
		//#endif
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
	if (pv_is_printing_remnent(transaction) && transaction->b_secondary_print == false) {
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
//				fontManagement_arabic_convertStringToPaxPS(buf, -1, 1);
//				strcpy(buffer, buf);
//			}
//			else {
//				if (pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoSale) {
//					strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
//				}
//				else if (pTranInfo->cIsoMsgType == isoSale) {
//					strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
//				}
//				else {
//					if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
//						strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
//					}
//					else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//						strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
//					}
//					else {
//						strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
//					}
//				}
//			}
//			strcat(buffer, " - ");
//			strcat(buffer, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("مبلغ(ریال)", "Customer Receipt") : TR("رسید مشتری", "Merchant Receipt")));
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
//			else {if (pTranInfo->cIsoMsgType == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
//					int nDataLength = printer_arabic_getStringWidthBasedOnCurrentPrinterFont((unsigned char *)pTranInfo->saleId);
//					if (nDataLength > 377) {
//						char szData[64] = { 0 };
//						strncpy(szData, pTranInfo->saleId, 15);
//						printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), szData);
//
//						strcpy(szData, pTranInfo->saleId + 15);
//						printer_PrintLine(szData, 'l');
//					}
//					else {
//							printform_PrintField(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
//					}
//				}
//			}
//			//=====================================================================================================================
//			reciept_paper_printRrnAndTraceNumber(pTranInfo);
//			//=====================================================================================================================
//			if (pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoSale) {
//				const char* oilType = NULL;
//				char szText[128] = { 0 };
//				char szTemp[20] = { 0 };
//
//				if (pTranInfo->cIsoMsgType == isoSale) {//Gas 
//						strcat(szText, "\x20");
//						strcat(szText, TR_CP1256("کیلوگرمی", "Silandr"));
//						strcat(szText, "\x20\x20");
//						strcat(szText, szTemp);
//						strcat(szText, "\x20");
//						strcat(szText, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
//					}
//						strcat(szText, "\x20");
//						strcat(szText, TR_CP1256("لیست سیلندر", "Kilogram"));
//					}
//				}
//				else if (pTranInfo->cIsoMsgType == isoSale) {//Oil
//					strcat(szText, "\x20\x20");
//					strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
//				}
//				strcat(szText, "\x20\x20");
//				strcat(szText, fontManagement_utf8ToPaxPSRing(oilType));
//
//				if (pTranInfo->cIsoMsgType == isoSale) {
//					if (strlen(pTranInfo->balance) > 0) {
//						strcat(szText, "\x20");
//						strcat(szText, "-");
//						strcat(szText, TR_CP1256("پایانه/شیفت", "Reports Oil Remaining"));
//						strcat(szText, "\x20");
//						strcat(szText, pTranInfo->balance);
//						strcat(szText, "\x20");
//						strcat(szText, TR_CP1256("مرجع خرید سوخت", "Liter"));
//					}
//				}
//
//				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
//				printer_PrintLine(szText, 'c');
//				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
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
//					printform_PrintAmount(TR("تنظیم بادریت", "Print Total Amount"), sAmtDis, 0);
//					sprintf(sAmtDis, "%012d", amtDis);
//
//					printform_PrintAmount(TR("تنظیمات تسهیم", "Print Discount Amt"), sAmtDis, 0);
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
//						printform_PrintAmount(TR("تنظیم بادریت", "Print Total Amount"), sAmtDis, 0);
//					}
//					sprintf(sAmtDis, "%012d", _nMerchantAmt);
//
//					printform_PrintAmount(TR("مبلغ کل(ریال)", "Print Share Amount"), sAmtDis, 0);
//				}
//				sprintf(szAmt, "%012d", atoi(pTranInfo->amount) - _nMerchantAmt);
//				printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), szAmt, 1);
//			}
//			else if ((nPrintNumber != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
//				char amt[12 + 1];
//				common_AddAmounts(pTranInfo->amount, pTranInfo->balance, amt);
//				printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), amt, 1);
//			}
//			else {
//				if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
//					reciept_paper_printSubsidyAmount(pTranInfo);
//				}
//				else {
//					printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
//				}
//			}
//			//=====================================================================================================================
//			printform_PrintResponseCode(pTranInfo);
//			//=====================================================================================================================
//			if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
//				if (terminalConfig.receiptSignStatus == 1) {
//					int i = 0;
//					strcpy(buffer, TR_CP1256("نوع پروتکل به", "Receipt Sign"));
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
//			if (uiShowDialog(terminalConfig_getMerchantRecieptStatus() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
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
void reciept_print_trans_type_and_owner_and_result(Transaction* pTranInfo ,int n_print_number) {
	char buffer[64];
	char result[256] = { 0 };
	if (0) {}
	else {
		if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
			strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
			LOG_MARK(LOG_MOD_PRINTER);
		}
		else if (pTranInfo->c_iso_msg_type == isoSale) {
			strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
			LOG_MARK(LOG_MOD_PRINTER);
		}
		else {
			//if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
			//	strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
			//}
			//else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
			//	strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
			//}
			//else {
			//	strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			//}
			if (0) {}
			else if (0) {}
			else if (pTranInfo->c_iso_msg_type == isoSale) {
				strcpy(buffer, TR_CP1256("ارتباط با مرکز مقدور نمیباشد", "Purchase With Emv"));
			}
			else if (0) {}
			else if (pTranInfo->c_iso_msg_type == isoSalewID && pTranInfo->test_status == true) {
				strcpy(buffer, TR_CP1256("خرید جهاد کالا", "Test Unit Purchase"));
			}
			else {
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			}

		}
	}



	if (pTranInfo->test_status == false) {
		if(n_print_number!=-2){
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintPurchase() 17");
#endif
		strcat(buffer, " - ");
		strcat(buffer, fontManagement_utf8ToPaxPSRing(n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("مبلغ(ریال)", "Customer Receipt") : TR("رسید مشتری", "Merchant Receipt")));
		}
		else {
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
		}
	}

		char value[32] = { 0 };
		sprintf(value, "-%s", TR_CP1256("صادرکننده", "Transaction Successful"));
		strcat(buffer, value);
		sprintf(result, "*%s*", buffer);

		printer_print_line(result, 'c');
}
//This is test function for shortenning recipt in 4 main operations(purchase, balance, billpayment, charge)
bool printform_print_purchase_successful(Transaction* pTranInfo, int n_print_number) {
	LOG_DBG(LOG_MOD_PRINTER, "pTranInfo->cIsoMsgType: %hhd, nPrintNumber: % d", pTranInfo->c_iso_msg_type, n_print_number);
		//=============================================================================================================================
	char buffer[64];
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	bool ret = false;
	bool b_no_ask = false;
	//=============================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//=============================================================================================================================
	if (n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER || n_print_number == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		LOG_MARK(LOG_MOD_PRINTER);
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
		printform_print_header(pTranInfo->terminalId);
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
				printform_print_header(pTranInfo->terminalId);
				LOG_MARK(LOG_MOD_PRINTER);
			}


            reciept_paper_print_terminal_id_and_date_time(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			if (strlen(pTranInfo->pos_id) != 0) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			//reciept_paper_printTerminalId(pTranInfo);			


			//reciept_paper_printMerchantId(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_print_card_number(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);

			//=====================================================================================================================
			if (pTranInfo->test_status) {
				if (pTranInfo->c_iso_msg_type == isoSalewID){
					//|| ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
					int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->saleId);
					if (n_data_length > 377) {
						char sz_data[64] = { 0 };
						strncpy(sz_data, pTranInfo->saleId, 15);
						printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), sz_data);

						strcpy(sz_data, pTranInfo->saleId + 15);
						printer_print_line(sz_data, 'l');
						LOG_MARK(LOG_MOD_PRINTER);
					}
					else {
						printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
						LOG_MARK(LOG_MOD_PRINTER);
					}
				}
			
			}
			else {
				if (0) {}
				else {
					if (pTranInfo->c_iso_msg_type == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ub_w_sale_id)) {
						int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->saleId);
						if (n_data_length > 377) {
							char sz_data[64] = { 0 };
							strncpy(sz_data, pTranInfo->saleId, 15);
							printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), sz_data);

							strcpy(sz_data, pTranInfo->saleId + 15);
							printer_print_line(sz_data, 'l');
							LOG_MARK(LOG_MOD_PRINTER);						
						}
						else {
							printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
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
			if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
				LOG_MARK(LOG_MOD_PRINTER);
				const char* oilType = NULL;
				char sz_text[128] = { 0 };
				char sz_temp[20] = { 0 };

				if (pTranInfo->c_iso_msg_type == isoSale) {//Gas 
						strcat(sz_text, "\x20");
						strcat(sz_text, TR_CP1256("کیلوگرمی", "Silandr"));
						strcat(sz_text, "\x20\x20");
						strcat(sz_text, sz_temp);
						strcat(sz_text, "\x20");
						strcat(sz_text, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
					}
						strcat(sz_text, "\x20");
						strcat(sz_text, TR_CP1256("لیست سیلندر", "Kilogram"));
					}
				}
				else if (pTranInfo->c_iso_msg_type == isoSale) {//Oil
					strcat(sz_text, "\x20\x20");
					strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
				}
				strcat(sz_text, "\x20\x20");
				strcat(sz_text, fontManagement_utf8ToPaxPSRing(oilType));

				if (pTranInfo->c_iso_msg_type == isoSale) {
					if (strlen(pTranInfo->balance) > 0) {
						strcat(sz_text, "\x20");
						strcat(sz_text, "-");
						strcat(sz_text, TR_CP1256("پایانه/شیفت", "Reports Oil Remaining"));
						strcat(sz_text, "\x20");
						strcat(sz_text, pTranInfo->balance);
						strcat(sz_text, "\x20");
						strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
					}
				}

				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
				printer_print_line(sz_text, 'c');
				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
			}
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
				int amt_dis = _nOriginalAmount - atoi(pTranInfo->amount);
				LOG_MARK(LOG_MOD_PRINTER);
				if (amt_dis > 0) {
					char s_amt_dis[12 + 1] = { 0 };
					sprintf(s_amt_dis, "%012d", _nOriginalAmount);

					printform_print_amount(TR("تنظیم بادریت", "Print Total Amount"), s_amt_dis, 0);
					sprintf(s_amt_dis, "%012d", amt_dis);

					printform_print_amount(TR("تنظیمات تسهیم", "Print Discount Amt"), s_amt_dis, 0);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			if (0) {}
			else if ((n_print_number != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[12 + 1];
				common_add_amounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), amt, 1);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				if (0) {}
				else if (0) {}
				else if (0) {}
				else {
					printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			//=====================================================================================================================
			if (transaction_is_kahroba(pTranInfo) && pTranInfo->c_iso_msg_type == isoSale) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_print_field(TR("کریپتوگرام", "Kahroba Application Label"), pTranInfo->kahroba.application_lable);
				printform_print_field(TR("کد کارتخوان", "Kahroba Application"), pTranInfo->kahroba.application_id);
				printform_print_field(TR("شناسه برنامه", "Kahroba Cryptogram"), pTranInfo->kahroba.application_cryptogram);
				reciept_paper_print_pin_requirement(pTranInfo);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			//=====================================================================================================================
			if (pTranInfo->test_status) {
				printer_feed_paper();
				reciept_paper_print_signal_strength();
				switch (deviceModel) {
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
				reciept_paper_print_picc_status(pTranInfo->piccStatus);

				reciept_paper_print_connection_type();

				printer_arabic_set_reverse_mode_printing(1, 1);
				printer_print_line("  ", 'L');
				printer_print_line("  ", 'L');
				printer_arabic_set_reverse_mode_printing(0, 0);
			}
			//=====================================================================================================================
			if (n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
				LOG_MARK(LOG_MOD_PRINTER);
				if (terminalConfig.receipt_sign_status == 1) {
					LOG_MARK(LOG_MOD_PRINTER);
					int i = 0;
					strcpy(buffer, TR_CP1256("نوع پروتکل به", "Receipt Sign"));
					printer_print_line(buffer, 'C');
					if (terminalConfig.receipt_sign_lines == 4) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
					}
					else if (terminalConfig.receipt_sign_lines == 8) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
					}
					else if (terminalConfig.receipt_sign_lines == 12) {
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
				timer_set_time_out(&menuTimer, 5 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			if (ui_show_dialog(terminal_config_get_merchant_reciept_status() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
				pTranInfo->n_print_type = PRINT_TYPE_FULL;
				timer_set_time_out(&menuTimer, 15 SECONDS);
				ret = false;
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				//sendtrans:
				timer_set_time_out(&menuTimer, 15 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
				return true;
			}
		}
		//=========================================================================================================================
	}
	LOG_MARK(LOG_MOD_PRINTER);
	return ret;
}
bool printform_print_purchase(Transaction* pTranInfo, int n_print_number) {
		LOG_DBG(LOG_MOD_PRINTER, "pTranInfo->cIsoMsgType: %hhd, nPrintNumber: %d", pTranInfo->c_iso_msg_type, n_print_number);
			//=============================================================================================================================
	char buffer[64];
	//int nPrintNumber = RECIEPT_PAPER_IS_FOR_CUSTOMER;
	bool ret = false;
	bool b_no_ask = false;
	//=============================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//=============================================================================================================================
	if (n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER || n_print_number == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		LOG_MARK(LOG_MOD_PRINTER);
		//if (terminalConfig_getCustomerRecieptStatus() == SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING) {
			printform_print_header(pTranInfo->terminalId);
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
				printform_print_header(pTranInfo->terminalId);
			}
			if (0) {}
			else {
				if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
					strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
					LOG_MARK(LOG_MOD_PRINTER);
				}
				else if (pTranInfo->c_iso_msg_type == isoSale) {
					strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
					LOG_MARK(LOG_MOD_PRINTER);
				}
				else {
					//if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
					//	strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
					//}
					//else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
					//	strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
					//}
					//else {
					//	strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
					//}
					if (0) {}
					else if (0) {}
					else if (pTranInfo->c_iso_msg_type == isoSale) {
						strcpy(buffer, TR_CP1256("ارتباط با مرکز مقدور نمیباشد", "Purchase With Emv"));
					}
					else if (0) {}
					else if (pTranInfo->c_iso_msg_type == isoSalewID && pTranInfo->test_status == true) {
						strcpy(buffer, TR_CP1256("خرید جهاد کالا", "Test Unit Purchase"));
					}
					else {
						strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
					}

				}
			}
			if (pTranInfo->test_status == false) {
				LOG_MARK(LOG_MOD_PRINTER);
				strcat(buffer, " - ");
				strcat(buffer, fontManagement_utf8ToPaxPSRing(n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("مبلغ(ریال)", "Customer Receipt") : TR("رسید مشتری", "Merchant Receipt")));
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

//			if (pTranInfo->cIsoMsgType != isoSale) {
//				reciept_paper_printTerminalId(pTranInfo);
//#ifdef DEBUG_LEVEL_ON_PRINTER
//				communicationPort_usb_string_send("printform_PrintPurchase() 20", "", "");
//#endif
//			}
//			else {
//				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
//				reciept_paper_printTerminalIdAndDateTime(pTranInfo);
//				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
//#ifdef DEBUG_LEVEL_ON_PRINTER
//				communicationPort_usb_string_send("printform_PrintPurchase() 21", "", "");
//#endif
//			}
			reciept_paper_print_terminal_id(pTranInfo);
			if (strlen(pTranInfo->pos_id) != 0) {
				printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
			}


			//reciept_paper_printMerchantId(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			reciept_paper_print_card_number(pTranInfo);
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (pTranInfo->test_status) {
				if (pTranInfo->c_iso_msg_type == isoSalewID) {
					//|| ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ubWSaleID)) {
					int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->saleId);
					if (n_data_length > 377) {
						char sz_data[64] = { 0 };
						strncpy(sz_data, pTranInfo->saleId, 15);
						printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), sz_data);

						strcpy(sz_data, pTranInfo->saleId + 15);
						printer_print_line(sz_data, 'l');
						LOG_MARK(LOG_MOD_PRINTER);
					}
					else {
						printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
						LOG_MARK(LOG_MOD_PRINTER);
					}
				}

			}
			else {
				if (0) {}
				else {
					if (pTranInfo->c_iso_msg_type == isoSalewID || ((_discountIndex > 0) && terminalConfig.sharings[_discountIndex - 1].ub_w_sale_id)) {
						int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->saleId);
						if (n_data_length > 377) {
							char sz_data[64] = { 0 };
							strncpy(sz_data, pTranInfo->saleId, 15);
							printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), sz_data);

							strcpy(sz_data, pTranInfo->saleId + 15);
							printer_print_line(sz_data, 'l');
							LOG_MARK(LOG_MOD_PRINTER);
						}
						else {
							printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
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
			if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
				LOG_MARK(LOG_MOD_PRINTER);
				const char* oilType = NULL;
				char sz_text[128] = { 0 };
				char sz_temp[20] = { 0 };

				if (pTranInfo->c_iso_msg_type == isoSale) {//Gas 
						strcat(sz_text, "\x20");
						strcat(sz_text, TR_CP1256("کیلوگرمی", "Silandr"));
						strcat(sz_text, "\x20\x20");
						strcat(sz_text, sz_temp);
						strcat(sz_text, "\x20");
						strcat(sz_text, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
					}
						strcat(sz_text, "\x20");
						strcat(sz_text, TR_CP1256("لیست سیلندر", "Kilogram"));
					}
				}
				else if (pTranInfo->c_iso_msg_type == isoSale) {//Oil
					strcat(sz_text, "\x20\x20");
					strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
				}
				strcat(sz_text, "\x20\x20");
				strcat(sz_text, fontManagement_utf8ToPaxPSRing(oilType));

				if (pTranInfo->c_iso_msg_type == isoSale) {
					if (strlen(pTranInfo->balance) > 0) {
						strcat(sz_text, "\x20");
						strcat(sz_text, "-");
						strcat(sz_text, TR_CP1256("پایانه/شیفت", "Reports Oil Remaining"));
						strcat(sz_text, "\x20");
						strcat(sz_text, pTranInfo->balance);
						strcat(sz_text, "\x20");
						strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
					}
				}

				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
				printer_print_line(sz_text, 'c');
				//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 9);
			}
			//=====================================================================================================================

//			if (pTranInfo->cIsoMsgType != isoSale) {
//#ifdef DEBUG_LEVEL_ON_PRINTER
//				communicationPort_usb_string_send("printform_PrintPurchase() 26", "", "");
//#endif
//				reciept_paper_printDateTime(pTranInfo);
//			}
//			else {
//				;//if isoSale exists, datetime has been printed in terminal id line
//
//#ifdef DEBUG_LEVEL_ON_PRINTER
//				communicationPort_usb_string_send("printform_PrintPurchase() 27", "", "");
//#endif
//
//			}
			reciept_paper_print_date_time(pTranInfo);
		}
		//=========================================================================================================================
		if (pv_is_printing_remnent(pTranInfo)) {
			LOG_MARK(LOG_MOD_PRINTER);
			//=====================================================================================================================
			if (_discountIndex > 0 && _nOriginalAmount > 0) {
				int amt_dis = _nOriginalAmount - atoi(pTranInfo->amount);
				LOG_MARK(LOG_MOD_PRINTER);
				if (amt_dis > 0) {
					char s_amt_dis[12 + 1] = { 0 };
					sprintf(s_amt_dis, "%012d", _nOriginalAmount);

					printform_print_amount(TR("تنظیم بادریت", "Print Total Amount"), s_amt_dis, 0);
					sprintf(s_amt_dis, "%012d", amt_dis);

					printform_print_amount(TR("تنظیمات تسهیم", "Print Discount Amt"), s_amt_dis, 0);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			//=====================================================================================================================
			if (0) {}
			else if ((n_print_number != RECIEPT_PAPER_IS_FOR_MERCHANT) && (terminalConfig.reserved[17] == 0x01)) {
				char amt[12 + 1];
				common_add_amounts(pTranInfo->amount, pTranInfo->balance, amt);
				printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), amt, 1);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				if (0) {}
				else if (0) {}
				else if (0) {}
				else {
					printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
					LOG_MARK(LOG_MOD_PRINTER);
				}
			}
			//=====================================================================================================================
			if (transaction_is_kahroba(pTranInfo) && pTranInfo->c_iso_msg_type == isoSale) {
				LOG_MARK(LOG_MOD_PRINTER);
				printform_print_field(TR("کریپتوگرام", "Kahroba Application Label"), pTranInfo->kahroba.application_lable);
				printform_print_field(TR("کد کارتخوان", "Kahroba Application"), pTranInfo->kahroba.application_id);
				printform_print_field(TR("شناسه برنامه", "Kahroba Cryptogram"), pTranInfo->kahroba.application_cryptogram);
				reciept_paper_print_pin_requirement(pTranInfo);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			//=====================================================================================================================
			printform_print_response_code(pTranInfo);
			//=====================================================================================================================
			if (pTranInfo->test_status) {
				printer_feed_paper();
				reciept_paper_print_signal_strength();
				switch (deviceModel) {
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
				reciept_paper_print_picc_status(pTranInfo->piccStatus);

				reciept_paper_print_connection_type();

				printer_arabic_set_reverse_mode_printing(1, 1);
				printer_print_line("  ", 'L');
				printer_print_line("  ", 'L');
				printer_arabic_set_reverse_mode_printing(0, 0);
			}
			//=====================================================================================================================
			if (n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER) {
				LOG_MARK(LOG_MOD_PRINTER);
				if (terminalConfig.receipt_sign_status == 1) {
					LOG_MARK(LOG_MOD_PRINTER);
					int i = 0;
					strcpy(buffer, TR_CP1256("نوع پروتکل به", "Receipt Sign"));
					printer_print_line(buffer, 'C');
					if (terminalConfig.receipt_sign_lines == 4) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
					}
					else if (terminalConfig.receipt_sign_lines == 8) {
						LOG_MARK(LOG_MOD_PRINTER);
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
						printer_feed_paper();
					}
					else if (terminalConfig.receipt_sign_lines == 12) {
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
				timer_set_time_out(&menuTimer, 5 SECONDS);
				LOG_MARK(LOG_MOD_PRINTER);
			}
			if (ui_show_dialog(terminal_config_get_merchant_reciept_status() ? DIALOG_OK_CANCEL : DIALOG_CANCEL_OK, 2, TR("محل امضای مشتری", "Print Merchant Receipt"), TR("آیا رسید فروشگاه", "Print Merchant Receipt"))) {
				pTranInfo->n_print_type = PRINT_TYPE_FULL;
				timer_set_time_out(&menuTimer, 15 SECONDS);
				ret = false;
				LOG_MARK(LOG_MOD_PRINTER);
			}
			else {
				//sendtrans:
				timer_set_time_out(&menuTimer, 15 SECONDS);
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
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
	{
		char buffer[64];
		char sn_buff[32];
		memset(buffer, 0, 64);
		memset(sn_buff, 0, 32);


		//===================================================================================================
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		strcpy(sn_buff, TR_CP1256("نوبت شما", "Your Turn"));
		/* already CP1256 */
		sprintf(buffer, "%s:  %d", sn_buff, terminalConfig.businessSetting.turningRatingsSetting.current_turn);
		//==================================================================================================

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 5);
		//strcpy(snBuff, TR_CP1256("نوبت شما", "Your Turn"));
		///* already CP1256 */
		//sprintf(buffer, "%s:  %d", TR_CP1256("نوبت شما", "Your Turn"), algorithmTypeForBakery.currentTurn);

		//==================================================================================================
		printer_print_line_rev(buffer);
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	}
	break;

	case false:
		break;
	}
}
bool printform_print_current_turn_of_business_turning(Transaction* pTranInfo, int n_print_number) {
	printform_print_header(terminal_config_get_main_terminal_id());
	PrnStr("\n");
	printform_print_turning_customer_current_turn();
	PrnStr("\n\n");
	printform_print_current_date_time();
	PrnStr("\n");
	terminalConfig.businessSetting.turningRatingsSetting.printing_turn_status = true;
	printform_print_brand_footer();
	terminalConfig.businessSetting.turningRatingsSetting.printing_turn_status = false;
		return true;
}

void reciept_bill_payment_type(char* billID, char* outputBillType) {

	char sz_bill_id[128];
	char service_code;

	strcpy(sz_bill_id, billID);

	service_code = sz_bill_id[strlen(sz_bill_id) - 2];

	switch (service_code)
	{
	case WATER_BILLS_ID: // water
		strcpy(outputBillType, TR_CP1256("بدون سیگنال", "Water Bills"));
		break;
	case ELECT_BILLS_ID:// electricity
		strcpy(outputBillType, TR_CP1256("قبض آب", "Electricity Bills"));

		break;
	case GAS_BILLS_ID:// gas
		strcpy(outputBillType, TR_CP1256("قبض جریمه", "Gas Bills"));

		break;
	case PHONE_BILLS_ID://phone	
		strcpy(outputBillType, TR_CP1256("قبض برق", "Phone Bills"));

		break;
	case MOBILE_BILLS_ID:// mobile
		strcpy(outputBillType, TR_CP1256("قبض تلفن", "Mobile Bills"));

		break;
	case SHAHR_BILLS_ID://SHAHRDARI	
		strcpy(outputBillType, TR_CP1256("قبض موبایل ", "Municipality Bills"));
		break;
		//case '8':
		//case '9':
	default:
		break;
	}
}
bool printform_print_billpayment(Transaction* transaction, char b_store) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 1"); 
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 2, bStore: %d", (int)(b_store));
#endif
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);
	
	char bill_type[32] = { 0 };
	char buffer[64] = { 0 };
	printform_print_header(transaction->terminalId);
	if (pv_is_printing_header(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 4");
#endif
		reciept_bill_payment_type(transaction->billId, bill_type);
		strcpy(buffer, bill_type);
		strcat(buffer, " - ");
		switch (b_store) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 5");
#endif
			strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
			break;
		case RECIEPT_PAPER_FOR_AGAIN:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 6");
#endif
			strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 7");
#endif
			strcat(buffer, TR_CP1256("رسید مشتری", "Merchant Receipt"));
			break;
		}
		

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		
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
		if (strlen(transaction->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->pos_id);
		}
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTerminalIdAndDateTime(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

		//reciept_paper_printMerchantId(transaction);
		printform_print_field(TR("شماره خطا", "Print Billid"), transaction->billId);
		printform_print_field(TR("شماره تلفن پشتیبانی", "Print Billamount"), transaction->payId);
		reciept_paper_print_card_number(transaction);
		reciept_paper_print_rrn_and_trace_number(transaction);
		reciept_paper_print_date_time(transaction);

	}
	if (pv_is_printing_remnent(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 8");
#endif
		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 1);

		
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTitleAndResponseCode(transaction, bStore);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_print_response_code(transaction);
		printform_print_brand_footer();
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		return printform_print_force(pv_is_printing_remnent(transaction), false);
	}
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintBillpayment() 9");
#endif
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//reciept_paper_printTitleAndResponseCode(transaction, bStore);
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	printform_print_response_code(transaction);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	return printform_print_force(false, false);
}
void printform_print_issuer_name(const char* szBin) {
	char sz_temp[64], sz_temp2[256];
	int len, len2, len3;
	strcpy(sz_temp, card_get_issuer_bank_name_cp1256(szBin));
	sprintf(sz_temp2, "%s:", TR_CP1256("لطفا منتظر بمانید", "Card Issuer"));

	len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sz_temp);
	len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sz_temp2);
	len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)"\x20");

	while (len + len2 + len3 < 380) {
		strcat(sz_temp2, "\x20");
		len2 += len3;
	}
	strcat(sz_temp2, sz_temp);
	printer_print_line(sz_temp2, 'r');
}
bool reciept_paper_print_normal_charge(Transaction* transaction, int n_print_number) {

	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);
		printform_print_header(transaction->terminalId);
    if (pv_is_printing_header(transaction)){
		reciept_paper_print_title_of_charge_type(transaction, n_print_number);
		//if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		//}
		reciept_paper_print_voucher_id(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printVoucherIdAndDateTime(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_amount_and_operator(transaction);
		reciept_paper_print_card_number(transaction);
		reciept_paper_print_rrn_and_trace_number(transaction);
		reciept_paper_print_date_time(transaction);
		//printform_PrintResponseCode(pTranInfo);
    }
    if (pv_is_printing_remnent(transaction)) {
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_32_DOTS_HEIGHT_BOLD);


		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 1);


		switch (n_print_number) {
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			break;
		default:
			printform_print_field(TR("مبلغ شارژ (ریال)", "Print Charge Code"), transaction->charge_code);
			break;
		}

		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
        printform_print_field(TR("رمز شارژ", "Print Charge Serial"), transaction->serial_code);
		
		switch (transaction->OperatorType) {
		case OPERATOR_MTN:
			printer_print_line(TR_CP1256("نحوه شارژ:   #رمز#*041*", "Print Charge Code Irancell"), 'C');
			break;
		case OPERATOR_MCI:
			printer_print_line(TR_CP1256("رایتل", "Print Charge Code Hamrah Avval"), 'C');
			break;
		case OPERATOR_RTL:
			printer_print_line(TR_CP1256("نحوه شارژ:   #رمز*141*", "Print Charge Code Rightel"), 'C');
			break;
		}

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTitleAndResponseCode(transaction, nPrintNumber);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_print_response_code(transaction);
		printform_print_brand_footer();
		return printform_print_force(pv_is_printing_remnent(transaction), false);
    }
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//reciept_paper_printTitleAndResponseCode(transaction, nPrintNumber);
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	printform_print_response_code(transaction);
    return printform_print_force(false,false);
}

bool reciept_paper_print_direct_charge(Transaction* transaction, int n_print_number) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printDirectCharge() 1");
#endif

	char buffer[64] = { 0 };
	char mobileNumber[11 + 1] = { 0 };
	printform_print_header(transaction->terminalId);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT);
	if (pv_is_printing_header(transaction)) {

		//if (nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER || nPrintNumber == RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING) {
		//}
		reciept_paper_print_title_of_charge_type(transaction, n_print_number);
		reciept_paper_print_terminal_id(transaction);
		if (strlen(transaction->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->pos_id);
		}
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTerminalIdAndDateTime(transaction);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//reciept_paper_printMerchantId(transaction);
		reciept_paper_print_card_number(transaction);
		reciept_paper_print_rrn_and_trace_number(transaction);
		reciept_paper_print_date_time(transaction);
		////printform_PrintResponseCode(transaction);
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printDirectCharge() 2");
#endif
	}
	if (pv_is_printing_remnent(transaction)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printDirectCharge() 3");
#endif
		memset(mobileNumber, 0, sizeof(mobileNumber));
		memcpy(mobileNumber, transaction->saleId, 11);
		printform_print_field(TR("خرید شارژ مستقیم", "Charge Mobile No"), mobileNumber);

		memset(buffer, 0, sizeof(buffer));
		strcpy(buffer, TR_CP1256("شماره موبایل", "Direct Charge Type"));
		switch (transaction->OperatorType) {
		case OPERATOR_MTN:
			strcat(buffer, TR_CP1256("معمولی", "Charge Direct Wonderful"));
			break;
		case OPERATOR_MCI:
			strcat(buffer, TR_CP1256("نوع شارژمستقیم", "Charge Direct Normal"));
			break;
		case OPERATOR_RTL:
			strcat(buffer, TR_CP1256("شماره نادرست می باشد.", "Charge Direct Sensational"));
			break;
		}
		printer_print_line(buffer, 'C');

		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 1);

		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		//reciept_paper_printTitleAndResponseCode(transaction,nPrintNumber);
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_print_response_code(transaction);
		printform_print_brand_footer();
		return printform_print_force(pv_is_printing_remnent(transaction), false);
	}
	
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	//reciept_paper_printTitleAndResponseCode(transaction, nPrintNumber);
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	
	printform_print_response_code(transaction);
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printDirectCharge() 4");
#endif
	return printform_print_force(false, false);
}
//This is test  function for get balance
bool reciept_paper_print_account_balance(Transaction* pTranInfo) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 1");
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 2, transaction->cIsoMsgType: %d", (int)(pTranInfo->c_iso_msg_type));
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 3, transaction->actionCode: %d", (int)(pTranInfo->actionCode));
#endif



	//----------------------------------------------------------------------------------------------------------------
	if (pv_is_printing_header(pTranInfo)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 3");
#endif
		printform_print_header(pTranInfo->terminalId);


		//switch (pTranInfo->cIsoMsgType)	{
		//case isoSale:
		//	strcpy(buffer, TR_CP1256("خرید سوخت", "Customer Oil Balance"));
		//	break;
		//case isoSale:
		//	strcpy(buffer, TR_CP1256("استعلام خرید", "Customer Oil Estelam"));
		//	break;
		//case isoSale:
		//	strcpy(buffer, TR_CP1256("خرید(ترمه)", "Balance Terme"));
		//	break;
		//default:
		//	strcpy(buffer, TR_CP1256("شماره پایانه", "Customer Balance"));
		//	break;
		//}
		//
		//strcat(buffer, " - ");
		//strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
		////fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		//
		////////TODO: This below line has been commented by Moslehi for deleting highlighting amount line
		//////printer_PrintLineRev(buffer);
		////printer_PrintLine(buffer, 'c');
		//switch (terminalConfig_getPaperRecieptHighLightStatus()) {
		//case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		//	printer_PrintLineRev(buffer);
		//	break;
		//case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		//	printer_PrintLine(buffer, 'c');
		//	break;
		//}

		
		
		if (pTranInfo->c_iso_msg_type != isoBalanceInquiry) {
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 4");
#endif
			reciept_paper_print_terminal_id(pTranInfo);
			if (strlen(pTranInfo->pos_id) != 0) {
				printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
			}
		}
		else {
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 5");
#endif
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_print_terminal_id_and_date_time(pTranInfo);
			if (strlen(pTranInfo->pos_id) != 0) {
				printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
			}
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		}
		//reciept_paper_printTerminalId(pTranInfo);
		

		//reciept_paper_printMerchantId(pTranInfo);

		reciept_paper_print_card_number(pTranInfo);

		reciept_paper_print_rrn_and_trace_number(pTranInfo);

		if (pTranInfo->c_iso_msg_type != isoBalanceInquiry) {
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 6");
#endif
			reciept_paper_print_date_time(pTranInfo);
		}
		else {
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 7");
#endif
		}
		
		//reciept_paper_printDateTime(pTranInfo);
		////printform_PrintResponseCode(pTranInfo);
	}
	//----------------------------------------------------------------------------------------------------------------
	if (pv_is_printing_remnent(pTranInfo)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 8");
#endif
		switch (pTranInfo->c_iso_msg_type) {
		case isoBalanceInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 9");
#endif
			printform_print_amount(TR("با تشکر", "Print Balance"), pTranInfo->balance, 2);
			break;
		case isoSale:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 10");
#endif
			printform_print_amount(TR("با تشکر", "Print Balance"), pTranInfo->balance, 2);
			break;
		case isoSale:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 11");
#endif
			printform_print_volum(TR("موجودی (کیلوگرم):", "Print Balance Volum"), pTranInfo->balance, 2);
			break;
		case isoSale:
		{
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 12");
#endif
			const char* oilType = NULL;
			char sz_text[128] = { 0 };
			char sz_temp[20] = { 0 };

					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(sz_text, "\x20\x20");
					strcat(sz_text, sz_temp);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else {//Oil			
				strcat(sz_text, "\x20");
				strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(sz_text, "\x20\x20\x20\x20");
			strcat(sz_text, fontManagement_utf8ToPaxPSRing(oilType));

			//if(printer_arabic_getStringWidthBasedOnCurrentPrinterFont(szText) < 380)
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);

			//////TODO: These lines has been commented by Moslehi for deleting highlighting amount line
			////printer_PrintLineRev(szText);
			//printer_PrintLine(szText, 'C');
			switch (terminal_config_get_paper_reciept_high_light_status()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_print_line_rev(sz_text);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_print_line(sz_text, 'C');
				break;
			}


			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		}
		break;
		}
		//=========================================================================================================================
		switch (pTranInfo->c_iso_msg_type) {
		case isoBalanceInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 13");
#endif
			

			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_print_title_and_response_code(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);


			break;
		default:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 14");
#endif
			printform_print_response_code(pTranInfo);
			break;
		}
		//printform_PrintResponseCode(pTranInfo);
		 
		//=========================================================================================================================
		switch (pTranInfo->c_iso_msg_type) {
		case isoBalanceInquiry:
		case isoSale:
			printer_print_line(TR_CP1256("خرید شارژ", "Print Balance Wage"), 'C');
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 15");
#endif
			break;
		}//=========================================================================================================================
		printform_print_brand_footer();
		//=========================================================================================================================
		return printform_print_force(false, false);
	}
	else {
		//printform_PrintResponseCode(pTranInfo);
		switch (pTranInfo->c_iso_msg_type) {
		case isoBalanceInquiry:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 16");
#endif
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
			reciept_paper_print_title_and_response_code(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);

			break;
		default:
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printAccountBalance() 17");
#endif
			printform_print_response_code(pTranInfo);
			break;
		}


		//return true;
	}

	return printform_print_force(false, false);
}
//This is mainfunction for shortenning reciept paper


bool printform_print_balance(Transaction* pTranInfo) {
	LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 1, pTranInfo->cIsoMsgType: %hhd", pTranInfo->c_iso_msg_type);

	printform_print_header(pTranInfo->terminalId);
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
	char buffer[64];
	char tmp[32];
	//----------------------------------------------------------------------------------------------------------------
	if (pv_is_printing_header(pTranInfo)) {
		LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 2");
		switch (pTranInfo->c_iso_msg_type) {
		case isoSale:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 3");
			break;
		case isoSale:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 4");
			strcpy(buffer, TR_CP1256("استعلام خرید", "Customer Oil Estelam"));
			break;
		case isoSale:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 5");
			strcpy(buffer, TR_CP1256("خرید(ترمه)", "Balance Terme"));
			break;
		default:
			LOG_DBG(LOG_MOD_PRINTER, "printform_PrintBalance() 6");
			strcpy(buffer, TR_CP1256("شماره پایانه", "Customer Balance"));
			break;
		}

		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);


		switch (terminal_config_get_paper_reciept_high_light_status()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_print_line_rev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_print_line(buffer, 'c');
			break;
		}



		reciept_paper_print_terminal_id(pTranInfo);
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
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
			printform_print_amount(TR("با تشکر", "Print Balance"), pTranInfo->balance, 2);
			break;
		case isoSale:
			printform_print_volum(TR("موجودی (کیلوگرم):", "Print Balance Volum"), pTranInfo->balance, 2);
			break;
		case isoSale:
		{
			const char* oilType = NULL;
			char sz_text[128] = { 0 };
			char sz_temp[20] = { 0 };

					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(sz_text, "\x20\x20");
					strcat(sz_text, sz_temp);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else {//Oil			
				strcat(sz_text, "\x20");
				strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(sz_text, "\x20\x20\x20\x20");
			strcat(sz_text, fontManagement_utf8ToPaxPSRing(oilType));

			//if(printer_arabic_getStringWidthBasedOnCurrentPrinterFont(szText) < 380)
			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);

			//////TODO: These lines has been commented by Moslehi for deleting highlighting amount line
			////printer_PrintLineRev(szText);
			//printer_PrintLine(szText, 'C');
			switch (terminal_config_get_paper_reciept_high_light_status()) {
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
				printer_print_line_rev(sz_text);
				break;
			case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
				printer_print_line(sz_text, 'C');
				break;
			}


			fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		}
		break;
		}
		printform_print_response_code(pTranInfo);

		switch (pTranInfo->c_iso_msg_type) {
		case isoBalanceInquiry:
		case isoSale:
			printer_print_line(TR_CP1256("خرید شارژ", "Print Balance Wage"), 'C');
			break;
		}
		printform_print_brand_footer();
		return printform_print_force(false, false);
	}
	else {
		printform_print_response_code(pTranInfo);
		return true;
	}

	return printform_print_force(false, false);
}
void reciept_paper_print_title_of_charge_type(Transaction* transaction, int b_sec) {
	char buffer[64] = { 0 };
	//=============================================================================================================================
	if (transaction->c_iso_msg_type == isoDirectCharge) {
		strcpy(buffer, TR_CP1256("نوع گزارش", "Customer Mobile Direct Charge"));
	}
	else {
		strcpy(buffer, TR_CP1256("نحوه شارژ:   #رمز*141*", "Print Charge Purchase"));
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (b_sec) {
	case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
	case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
		break;
	case RECIEPT_PAPER_FOR_AGAIN:
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
		break;
	case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
	case RECIEPT_PAPER_IS_FOR_MERCHANT:
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("رسید مشتری", "Merchant Receipt"));
		break;
	}
	//if (bSec) {
	//	strcat(buffer, " - ");
	//	strcat(buffer, fontManagement_utf8ToPaxPSRing((bSec == 1) ? TR("وجود ندارد", "Print Secondary Receipt") : TR("مبلغ(ریال)", "Customer Receipt")));
	//}
	//-----------------------------------------------------------------------------------------------------------------------------
	
	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
	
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
	 //fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);
}

void reciept_paper_print_amount_and_operator(Transaction* pTranInfo) {
	char buffer[64];
	char buff_amt[16];
	char buff_amt2[16];
	int n_message_id = 0;
	char* p = pTranInfo->balance;

	switch (pTranInfo->OperatorType) {
	case OPERATOR_MTN:
		n_message_id = TR("همراه اول", "Print Charge Irancell");
		break;
	case OPERATOR_MCI:
		n_message_id = TR("نوع شارژ", "Print Charge Hamrah Avval");
		break;
	default:
		n_message_id = TR("ایرانسل", "Print Charge Rightel");
		break;
	}

	while (*p == '0') p++;
	strcpy(buff_amt, *p ? p : "0");

	common_thousands_group(buff_amt, buff_amt2);
	sprintf(buffer, "%s %s", buff_amt2, TR_CP1256("شهرداری", "Customer Bill Payment Rial"));
	{
		int n_field_name_length;
		int n_data_length;
		int n_space_len;
		char *sz_field_name = fontManagement_utf8ToPaxPSRing(szMessageUtf8);
		char sz_temp[256];

		n_field_name_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sz_field_name);
		n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)buffer);
		n_space_len = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)"\x20");

		strcpy(sz_temp, buffer);

		while (n_field_name_length + n_data_length + n_space_len < 380) {
			strcat(sz_temp, "\x20");
			n_field_name_length += n_space_len;
		}
		strcat(sz_temp, sz_field_name);

		printer_print_line(sz_temp, 'R');
	}
}
void printform_print_factor_number(int factor_number) {
	char sz_temp[25] = { 0 };
	sprintf(sz_temp, "%d", factor_number);
	printform_print_field(TR("چاپ ریز گردش ها", "Factor Number"), sz_temp);
}
bool printform_print_peyment_reversal( Transaction* lpTran) {
	if (pv_is_printing_remnent(lpTran)) {
		memset(m_PrintText, NULL, sizeof(m_PrintText));

		printform_print_header(lpTran->terminalId);

		printform_print_line_resource(TR("برگشت خرید اعتباری", "Print Custormer Peyment Refound"), 'C');

		printform_print_line_resource(TR("مبلغ(ریال)", "Customer Receipt"), 'C');

		//printform_PrintSolidLine();

		reciept_paper_print_date_time(lpTran);

		//printform_PrintSolidLine();

		reciept_paper_print_card_number(lpTran);

		//reciept_paper_printMerchantId(lpTran);

		reciept_paper_print_terminal_id(lpTran);

		if (strlen(lpTran->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), lpTran->pos_id);
		}

		printform_print_factor_number(lpTran->trace_number);

		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), lpTran->amount, 0);

		printform_print_line_resource(TR("شناسه قبض", "Print Reversal Success"), 'C');

		//printform_PrintSolidLine();

		printform_print_line_resource(TR("دریافت موجودی", "Print Thank You"), 'C');

		return printform_print_force(true, true);
	}
	else {
		return true;
	}
}

bool printform_print_credit_reversal( Transaction* lpTran) {
	if (pv_is_printing_remnent(lpTran)) {
		memset(m_PrintText, NULL, sizeof(m_PrintText));

		printform_print_header(lpTran->terminalId);

		printform_print_line_resource(TR("به پایان رسیده", "Print Custormer Credit Refound"), 'C');

		printform_print_line_resource(TR("مبلغ(ریال)", "Customer Receipt"), 'C');

		//printform_PrintSolidLine();

		reciept_paper_print_date_time(lpTran);

		//printform_PrintSolidLine();

		reciept_paper_print_card_number(lpTran);

		//reciept_paper_printMerchantId(lpTran);

		reciept_paper_print_terminal_id(lpTran);

		if (strlen(lpTran->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), lpTran->pos_id);
		}

		printform_print_factor_number(lpTran->trace_number);

		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), lpTran->amount, 0);

		printform_print_line_resource(TR("شناسه قبض", "Print Reversal Success"), 'C');

		//printform_PrintSolidLine();

		printform_print_line_resource(TR("دریافت موجودی", "Print Thank You"), 'C');

		return printform_print_force(true, true);
	}
	else {
		return true;
	}
}

bool printform_print_reversal(Transaction* lpTran) {
	if (pv_is_printing_remnent(lpTran)) {
		memset(m_PrintText, NULL, sizeof(m_PrintText));

		printform_print_header(lpTran->terminalId);

		printform_print_line_resource(TR("تراکنش اصلاحیه", "Merchant Reversal Success"), 'C');

		printform_print_line_resource(TR("مبلغ(ریال)", "Customer Receipt"), 'C');

		////printform_PrintSolidLine();

		reciept_paper_print_date_time(lpTran);

		////printform_PrintSolidLine();

		reciept_paper_print_card_number(lpTran);

		reciept_paper_print_terminal_id(lpTran);

		if (strlen(lpTran->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), lpTran->pos_id);
		}


		//reciept_paper_printMerchantId(lpTran);
		printform_print_factor_number(lpTran->trace_number);

		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), lpTran->amount, 1);

		printform_print_line_resource(TR("شناسه قبض", "Print Reversal Success"), 'C');

		//printform_PrintSolidLine();

		printform_print_line_resource(TR("دریافت موجودی", "Print Thank You"), 'C');

		return printform_print_force(true, true);
	}
	else {
		return true;
	}
}


void printform_print_serialand_version() {
	char buffer[64];
	char sn_buff[32];
	char pos_id[32];
	memset(buffer, 0, sizeof(buffer));
	memset(sn_buff, 0, sizeof(sn_buff));
	pal_system_read_sn((unsigned char*)sn_buff);
	sprintf(buffer, "SN: %s, VER: %s", sn_buff, VERSION_GENERAL);
	printer_print_line(buffer, 'c');



	//=============================================================================================================================
	if (terminalConfig.businessSetting.turningRatingsSetting.status == true
		&&
		terminalConfig.businessSetting.turningRatingsSetting.printing_turn_status == true) {
		printer_print_line("\n\n", 'c');
	}
	//=============================================================================================================================
	if (0) {}
	//=============================================================================================================================
}
bool printform_print_transaction_failed(Transaction* transaction) {
	LOG_MARK(LOG_MOD_RECEIPT);
	switch (transaction->c_iso_msg_type) {
	case isoDirectCharge:
	{
		if (transaction->actionCode == 91) {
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

	if (transaction->test_status) {
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printer_feed_paper();
		reciept_paper_print_signal_strength();
		switch (deviceModel) {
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
		reciept_paper_print_picc_status(transaction->piccStatus);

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
int reciept_title_and_response_code_get_string_of_unsuccessfull_transaction(char* output_string, int output_string_total_length, Transaction* inputTransaction, int n_print_number) {
	switch (inputTransaction->c_iso_msg_type) {
	case isoSale:
		string_copy(output_string, output_string_total_length, "***");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("مشتری", "Customer Purchase"));
		string_concatenate(output_string, output_string_total_length, "\x28");
		string_concatenate(output_string, output_string_total_length, fontManagement_utf8ToPaxPSRing(n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(output_string, output_string_total_length, "\x29");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		string_concatenate(output_string, output_string_total_length, "***");
		break;


	case isoBalanceInquiry:
		string_copy(output_string, output_string_total_length, "***");
		string_concatenate(output_string,output_string_total_length, TR_CP1256("شماره پایانه", "Customer Balance"));
		string_concatenate(output_string,output_string_total_length, "-");
		string_concatenate(output_string,output_string_total_length, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		string_concatenate(output_string,output_string_total_length, "***");
		break;

	case isoBillPayment:
	case isoBillPaymentInq:
		if (inputTransaction->c_iso_msg_type == isoBillPaymentInq && inputTransaction->actionCode == 48) {
			//string_copy(value, ARRAY_LENGTH(value), "*");
			//string_concatenate(value, ARRAY_LENGTH(value), TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
			//string_concatenate(value, ARRAY_LENGTH(value), "\x28");
			//string_concatenate(value, ARRAY_LENGTH(value), fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
			//string_concatenate(value, ARRAY_LENGTH(value), "\x29");
			//string_concatenate(value, ARRAY_LENGTH(value), TR_CP1256("صادرکننده", "Transaction Successful"));
			//string_concatenate(value, ARRAY_LENGTH(value), "*");
		}
		else {
			string_copy(output_string, output_string_total_length, "*");
			string_concatenate(output_string, output_string_total_length, TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
			string_concatenate(output_string, output_string_total_length, "\x28");
			string_concatenate(output_string, output_string_total_length, fontManagement_utf8ToPaxPSRing(n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
			string_concatenate(output_string, output_string_total_length, "\x29");
			string_concatenate(output_string, output_string_total_length, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
			string_concatenate(output_string, output_string_total_length, "*");
		}
		break;

	case isoNormalCharge:
		string_copy(output_string, output_string_total_length, "**");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("نحوه شارژ:   #رمز*141*", "Print Charge Purchase"));
		string_concatenate(output_string, output_string_total_length, "\x28");
		switch (n_print_number) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(output_string, output_string_total_length, TR_CP1256("منو", "Customer"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(output_string, output_string_total_length, TR_CP1256("را بردارید", "Terminal"));
			break;
		}
		//string_concatenate(value, ARRAY_LENGTH(value), fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(output_string, output_string_total_length, "\x29");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		string_concatenate(output_string, output_string_total_length, "**");
		break;

	case isoDirectCharge:
		string_copy(output_string, output_string_total_length, "**");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("نوع گزارش", "Customer Mobile Direct Charge"));
		string_concatenate(output_string, output_string_total_length, "\x28");
		switch (n_print_number) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(output_string, output_string_total_length, TR_CP1256("منو", "Customer"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(output_string, output_string_total_length, TR_CP1256("را بردارید", "Terminal"));
			break;
		}
		//string_concatenate(outputString, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(output_string, output_string_total_length, "\x29");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		string_concatenate(output_string, output_string_total_length, "**");

		break;
	}
	return 0;
}
int reciept_title_and_response_code_get_string_of_successfull_transaction(char* output_string, int output_string_total_length, Transaction* inputTransaction, int n_print_number) {
	switch (inputTransaction->c_iso_msg_type) {
	case isoSale:
		string_copy(output_string, output_string_total_length, "***");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("مشتری", "Customer Purchase"));
		string_concatenate(output_string, output_string_total_length, "\x28");
		string_concatenate(output_string, output_string_total_length, fontManagement_utf8ToPaxPSRing(n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(output_string, output_string_total_length, "\x29");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(output_string, output_string_total_length, "***");
		break;
	case isoBalanceInquiry:
		string_copy(output_string, output_string_total_length, "**");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("شماره پایانه", "Customer Balance"));
		string_concatenate(output_string, output_string_total_length, "-");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(output_string, output_string_total_length, "**");
		break;
	case isoBillPayment:
	case isoBillPaymentInq:
		string_copy(output_string, output_string_total_length, "*");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
		string_concatenate(output_string, output_string_total_length, "\x28");
		string_concatenate(output_string, output_string_total_length, fontManagement_utf8ToPaxPSRing(n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(output_string, output_string_total_length, "\x29");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(output_string, output_string_total_length, "*");
		break;
	case isoNormalCharge:
		string_copy(output_string, output_string_total_length, "**");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("نحوه شارژ:   #رمز*141*", "Print Charge Purchase"));
		string_concatenate(output_string, output_string_total_length, "\x28");
		switch (n_print_number) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
			//case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(output_string, output_string_total_length, TR_CP1256("منو", "Customer"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
			string_concatenate(output_string, output_string_total_length, TR_CP1256("را بردارید", "Terminal"));
			break;
		}
		//string_concatenate(value, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(output_string, output_string_total_length, "\x29");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(output_string, output_string_total_length, "**");
		break;
	case isoDirectCharge:
		string_copy(output_string, output_string_total_length, "**");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("نوع گزارش", "Customer Mobile Direct Charge"));
		string_concatenate(output_string, output_string_total_length, "\x28");
		switch (n_print_number) {
		case RECIEPT_PAPER_IS_FOR_CUSTOMER:
		case RECIEPT_PAPER_FOR_AGAIN:
		case RECIEPT_PAPER_FOR_MERCHANT_SHOULD_BE_ASKED:
		case RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING:
			string_concatenate(output_string, output_string_total_length, TR_CP1256("منو", "Customer"));
			break;
		case RECIEPT_PAPER_IS_FOR_MERCHANT:
			string_concatenate(output_string, output_string_total_length, TR_CP1256("را بردارید", "Terminal"));
			break;
		}
		//string_concatenate(outputString, outputStringTotalLength, fontManagement_utf8ToPaxPSRing(nPrintNumber == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
		string_concatenate(output_string, output_string_total_length, "\x29");
		string_concatenate(output_string, output_string_total_length, TR_CP1256("صادرکننده", "Transaction Successful"));
		string_concatenate(output_string, output_string_total_length, "**");


		break;
	}
	return 0;
}
void reciept_paper_print_title_and_response_code(Transaction* transaction, int n_print_number) {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode() 1: nPrintNumber: %d", (int)(n_print_number));
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode() 2: transaction->cIsoMsgType: %d", (int)(transaction->c_iso_msg_type));
#endif

	char un_succeful[128] = { 0 };
	char value[64] = { 0 };

	//Changed CommunicationError & ActionCode check orders
	if (transaction->communication_error) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 3");
#endif
		//=========================================================================================================================
		reciept_title_and_response_code_get_string_of_unsuccessfull_transaction(value, ARRAY_LENGTH(value), transaction, n_print_number);
		//=========================================================================================================================
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printer_print_line(value, 'c');
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//=========================================================================================================================
		switch (transaction->c_iso_msg_type) {
		case isoBillPayment:
		case isoNormalCharge:
		case isoDirectCharge:
		{
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 4");
#endif
			if (transaction->communication_error) {
#ifdef DEBUG_LEVEL_ON_PRINTER
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 5");
#endif
				if (transaction->communication_error == COMM_ERR_RECEIVETIMEOUT || transaction->communication_error == COMM_ERR_RECEIVEERROR) {
#ifdef DEBUG_LEVEL_ON_PRINTER
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 6");
#endif
					char buffer[256] = { 0 };
					//sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
					//printer_PrintLine(buffer, 'c');
					
					if (transaction->c_iso_msg_type == isoDirectCharge || transaction->c_iso_msg_type == isoBillPayment) {
#ifdef DEBUG_LEVEL_ON_PRINTER
						LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 7");
#endif
						;
					}
					else {
#ifdef DEBUG_LEVEL_ON_PRINTER
						LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 8");
#endif
						memset(buffer, 0, sizeof(buffer));
						strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
						/* already CP1256 */
						printer_print_line(buffer, 'c');
					}
				}
				else {
#ifdef DEBUG_LEVEL_ON_PRINTER
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 9");
#endif
					//sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
					//printer_PrintLine(buffer, 'c');
				}
			}
			else {
#ifdef DEBUG_LEVEL_ON_PRINTER
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 10");
#endif
				printform_print_response_code(transaction);
			}
		}
		break;
		//=========================================================================================================================
		default:
		{
#ifdef DEBUG_LEVEL_ON_PRINTER
			LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 11");
#endif
			{
				int n_message[3];
				char message_text[128] = { 0 };
				int i;
				for (i = 0; i < 3; i++) {
					n_message[i] = -1;
				}
#ifdef DEBUG_LEVEL_ON_PRINTER
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 12");
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 3 10, transaction->communicationError %d", (int)(transaction->communication_error));
#endif
				//-----------------------------------------------------------------------------------------------------------------
				if ((transaction->c_iso_msg_type == isoSale) && (transaction->communication_error == COMM_ERR_RECEIVETIMEOUT || transaction->communication_error == COMM_ERR_RECEIVEERROR)) {
#ifdef DEBUG_LEVEL_ON_PRINTER
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 13");
#endif
				}
				else {
#ifdef DEBUG_LEVEL_ON_PRINTER
					LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 14");
#endif
					com_get_error_message(transaction->communication_error, &szNetMsg[0], &szNetMsg[1], &szNetMsg[2]);

				}
				//-----------------------------------------------------------------------------------------------------------------
				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
				for (i = 0; i < 3; i++) {
					if (n_message[i] != -1) {
						//sprintf(messageText, "***%s***", fontManagement_utf8ToPaxPSRing(nMessage[i]));
						sprintf(message_text, "***%s***", fontManagement_utf8ToPaxPSRing(n_message[i]));

						sprintf(un_succeful, "*%s*", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
						printer_print_line(un_succeful, 'c');
						printer_print_line(message_text, 'c');
					}
				}
				fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
				//---------------------------------------------------------------------------------------------------------------------
			}


		}
		break;
		}
		//=========================================================================================================================
	}
	else if (transaction->actionCode == 0) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 15");
#endif
		
		reciept_title_and_response_code_get_string_of_successfull_transaction(value, ARRAY_LENGTH(value), transaction, n_print_number);
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printer_print_line(value, 'c');
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//=========================================================================================================================
		{
			char buffer[256];
			char buffer_hex[128] = { 0 };
			int i = 0;

		}
		//=========================================================================================================================

		/*if(bAddData){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			//strTrimSpace(buffer);
			Hexstring_to_Hex(buffer , buffer_hex);
			strTrimSpace(buffer_hex);//
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}
		if(bAddData_2){
		if (0) {}
		if(bAddData_3){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			strcpy(buffer, lpTran->addData_3);
			Hexstring_to_Hex(buffer , buffer_hex);
			//strTrimSpace(buffer_hex);
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}*/
	}
	else {
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 16");
#endif
		//=========================================================================================================================
		reciept_title_and_response_code_get_string_of_unsuccessfull_transaction(value, ARRAY_LENGTH(value), transaction, n_print_number);
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printer_print_line(value, 'c');
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		//=========================================================================================================================
		
		const char* szErrorMsg = NULL;

		sprintf(un_succeful, "*%s*", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		printer_print_line(un_succeful, 'c');
		printer_print_line(value, 'c');


		{
			if (transaction->c_iso_msg_type == isoBillPaymentInq && transaction->actionCode == 48) {
#ifdef DEBUG_LEVEL_ON_PRINTER
				LOG_DBG(LOG_MOD_RECEIPT, "reciept_paper_printTitleAndResponseCode(): 18");
#endif
				string_copy(value, ARRAY_LENGTH(value), "*");
				string_concatenate(value, ARRAY_LENGTH(value), TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
				string_concatenate(value, ARRAY_LENGTH(value), "\x28");
				string_concatenate(value, ARRAY_LENGTH(value), fontManagement_utf8ToPaxPSRing(n_print_number == RECIEPT_PAPER_IS_FOR_CUSTOMER ? TR("منو", "Customer") : TR("را بردارید", "Terminal")));
				string_concatenate(value, ARRAY_LENGTH(value), "\x29");
				string_concatenate(value, ARRAY_LENGTH(value), TR_CP1256("صادرکننده", "Transaction Successful"));
				string_concatenate(value, ARRAY_LENGTH(value), "*");
				printer_print_line(value, 'c');
			}
		}
	}
}
void printform_print_response_code(Transaction* transaction) {

	char buffer[256];
	char buffer_hex[128] = { 0 };
	char un_succesful[128] = { 0 };

	//Changed CommunicationError & ActionCode check orders
	if (transaction->communication_error) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 1");
#endif

		int n_message[3];
		char message_text[128] = { 0 };
		int i;
		for (i = 0; i < 3; i++) {
			n_message[i] = -1;
		}
		//=========================================================================================================================
		com_get_error_message(transaction->communication_error, &szNetMsg[0], &szNetMsg[1], &szNetMsg[2]);
		//=========================================================================================================================

		for (i = 0; i < 3; i++) {
			if (n_message[i] != -1) {
				memset(message_text, 0, sizeof(message_text));
				if (n_message[i] != TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation")) {
					sprintf(un_succesful, "*%s*", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
				    printer_print_line(un_succesful, 'c');
				}

				sprintf(message_text, "***%s***", fontManagement_utf8ToPaxPSRing(n_message[i]));
				printer_print_line(message_text, 'c');

			}
		}
		
		//=========================================================================================================================
	}
	else if (transaction->actionCode == 0) {
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 2");
#endif
		char value[32] = { 0 };
		sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
		printer_print_line(value, 'c'); 

		{
			int i = 0;

		}


		/*if(bAddData){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			//strTrimSpace(buffer);
			Hexstring_to_Hex(buffer , buffer_hex);
			strTrimSpace(buffer_hex);//
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}
		if(bAddData_2){
		if (0) {}
		if(bAddData_3){
			memset(buffer,0,sizeof(buffer));
			memset(buffer_hex,0,sizeof(buffer_hex));

			strcpy(buffer, lpTran->addData_3);
			Hexstring_to_Hex(buffer , buffer_hex);
			//strTrimSpace(buffer_hex);
			fontManagement_arabic_convertStringToPaxPS(buffer_hex, -1, 1);
			printer_PrintLine(buffer_hex, 'c');
		}*/

	}
	else{
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "printform_PrintResponseCode() 3");
#endif
		char buffer[64] = { 0 };
		const char* szErrorMsg = NULL;

		switch (transaction->c_iso_msg_type)
		{
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
		case isoSale:
			break;
		default:
		if ((szErrorMsg = msg_get_error_message2(transaction->actionCode)) != NULL) {
			if (transaction->actionCode == 48) {
				sprintf(buffer, "*%s %d*", TR_CP1256(szErrorMsg, szErrorMsg), transaction->actionCode);
			}
			else {
				sprintf(buffer, "***%s %d***", TR_CP1256(szErrorMsg, szErrorMsg), transaction->actionCode);				
			}
		}
		}
		sprintf(un_succesful, "*%s*", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
		printer_print_line(un_succesful, 'c');
		printer_print_line(buffer, 'c');



		////If the billInquiry response is 48, there is no requirement for printing this below line
		//{
		//	if (transaction->cIsoMsgType == isoBillPaymentInq && transaction->actionCode == 48) {
		//		char value[32] = { 0 };
		//		sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
		//		printer_PrintLine(value, 'c');
		//	}
		//}
	}
}

bool printform_print_receipt_header(Transaction* lpTran) {
	LOG_MARK(LOG_MOD_RECEIPT);

	lpTran->n_print_type = PRINT_TYPE_HEADER;	
	return reciept_paper_print_transaction(lpTran, RECIEPT_PAPER_IS_FOR_CUSTOMER);
}

bool printform_print_receipt_remnent(Transaction* lpTran) {
	lpTran->n_print_type = PRINT_TYPE_REMNENT;
	return reciept_paper_print_transaction(lpTran, RECIEPT_PAPER_IS_FOR_CUSTOMER);
}

bool pv_is_printing_header(Transaction* transaction) {
	return ((transaction->n_print_type & PRINT_TYPE_HEADER) == PRINT_TYPE_HEADER);
}
bool pv_is_printing_remnent(Transaction* transaction) {
	return ((transaction->n_print_type & PRINT_TYPE_REMNENT) == PRINT_TYPE_REMNENT);
}
void printform_print_settlement_header(Transaction* transaction) {
	printform_print_header(transaction->terminalId);
	printform_print_line_resource(TR("خود را وارد کنید", "Settlement"), 'C');
	//reciept_paper_printMerchantId(transaction);
	reciept_paper_print_terminal_id(transaction);
	if (strlen(transaction->pos_id) != 0) {
		printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->pos_id);
	}
}

void printform_print_print_settlemnet( Transaction* transaction) {
	if (transaction->b_is_reversal == false) {
		printform_print_line_resource(common_get_res_value(transaction->process_code), 'C');
		reciept_paper_print_date_time(transaction);
		if (transaction->process_code == 0) {
			printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 0);
		}
	}
}

void printform_print_settlement_header2( Transaction* Tran_info) {
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };
	const char* szFieldUtf8 = NULL;




	if (strcmp(terminal_config_get_main_terminal_id(), Tran_info->terminalId) && strcmp(terminal_config_get_charge_terminal_id(), Tran_info->terminalId)) {
		strcpy(buffer, terminal_config_get_main_merchant_name());
		/* already CP1256 */
		printer_print_line(buffer, 'C');
	}

	strcpy(tmp2, terminal_config_get_merchant_name(Tran_info->terminalId));
	str_trim_space(tmp2);
	fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

	if (*terminal_config_get_merchant_phone_number(Tran_info->terminalId)) {
		strcpy(tmp1, terminal_config_get_merchant_phone_number(Tran_info->terminalId));
		str_trim_space(tmp1);
		fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

		if ((strlen(tmp2) + strlen(tmp1)) < 30)
			sprintf(buffer, "%s-%s", tmp2, tmp1);
		else
			sprintf(buffer, "%s", tmp2);
	}
	else
		sprintf(buffer, "%s", tmp2);
	printer_print_line(buffer, 'C');

	if (*terminal_config_get_merchant_phone_number(Tran_info->terminalId)) {
		if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
			strcpy(buffer, terminal_config_get_merchant_phone_number(Tran_info->terminalId));
			/* already CP1256 */
			szFieldUtf8 = TR("تلفن پذیرنده", "Merchant Phone");
		}
	}
	else if (*terminal_config_get_merchant_postal_code(Tran_info->terminalId)) {
		strcpy(buffer, terminal_config_get_merchant_postal_code(Tran_info->terminalId));
		/* already CP1256 */
		szFieldUtf8 = TR("کدپستی", "Postal Code");
	}
	else if (*terminal_config_get_merchant_adderss(Tran_info->terminalId)) {
		strcpy(buffer, terminal_config_get_merchant_adderss(Tran_info->terminalId));
		/* already CP1256 */
		szFieldUtf8 = TR("آدرس", "Address");
	}
	if (n_field != -1)
		printform_print_field(n_field, buffer);

	printform_print_line_resource(TR("خود را وارد کنید", "Settlement"), 'C');
	//reciept_paper_printMerchantId(Tran_info);
}

void printform_print_print_settlemnet2(Transaction* transaction) {
	char buffer[32];
	switch (transaction->c_iso_msg_type) {
	case isoSale:
	case isoSale:
	case isoSale:
		//printer_PrintLineRev(TR_CP1256("مشتری", "Customer Purchase"));
		////printer_PrintLine(TR_CP1256("مشتری", "Customer Purchase"), 'C');
		printer_print_transaction_title(TR_CP1256("مشتری", "Customer Purchase"));
		reciept_paper_print_terminal_id(transaction);
		if (strlen(transaction->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->pos_id);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoSale:
	case isoSale:
		//printer_PrintLineRev(TR_CP1256("گاز مایع خانوار", "Oil Sale"));
		////printer_PrintLine(TR_CP1256("مشتری", "Customer Purchase"), 'C');
		printer_print_transaction_title(TR_CP1256("گاز مایع خانوار", "Oil Sale"));
		reciept_paper_print_terminal_id(transaction);
		if (strlen(transaction->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->pos_id);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoSalewID:
		//printer_PrintLineRev(TR_CP1256("شناسه پرداخت:", "Customer Sale with ID"));
		////printer_PrintLine(TR_CP1256("شناسه پرداخت:", "Customer Sale with ID"), 'C');
		if (0)
			printer_print_transaction_title(TR_CP1256("یکشنبه", "Customer Payment Service"));
		else
			printer_print_transaction_title(TR_CP1256("شناسه پرداخت:", "Customer Sale with ID"));
		reciept_paper_print_terminal_id(transaction);
		if (strlen(transaction->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->pos_id);
		}
		//reciept_paper_printMerchantId(tran_info);
		break;
	case isoSale:
		//printer_PrintLineRev(TR_CP1256("کد موزع", "Purchase Parmiss"));
		////printer_PrintLine(TR_CP1256("کد موزع", "Purchase Parmiss"), 'C');
		printer_print_transaction_title(TR_CP1256("کد موزع", "Purchase Parmiss"));
		reciept_paper_print_terminal_id(transaction);
		if (strlen(transaction->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->pos_id);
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
		//printer_PrintLineRev(TR_CP1256("همراه اول", "Customer Bill Payment"));
		////printer_PrintLine(TR_CP1256("همراه اول", "Customer Bill Payment"), 'C');
		printer_print_transaction_title(TR_CP1256("همراه اول", "Customer Bill Payment"));
		reciept_paper_print_terminal_id(transaction);
		if (strlen(transaction->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), transaction->pos_id);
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
		if (0) {}
		else {

			int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((uchar*)transaction->saleId);
			if (n_data_length > 377) {
				char sz_data[64] = { 0 };
				strncpy(sz_data, transaction->saleId, 15);
				printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), sz_data);
				strcpy(sz_data, transaction->saleId + 15);
				printer_print_line(sz_data, 'l');
			}
			else {
				printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), transaction->saleId);
			}
		}
	}
	else if (transaction->c_iso_msg_type == isoSale) {
		printform_print_field(TR("سرویس پرداخت", "Enter Factor No"), transaction->factor_no);
		printform_print_field(TR("شماره فاکتور", "Enter Customer No"), transaction->customer_id);
		printform_print_field(TR("کد مشتری", "Enter User"), transaction->user_id);
	}
	//------------------------------------------------------------------------------------------------------------------
	memset(buffer, 0, sizeof(buffer));
	sprintf(buffer, "%d / %s", transaction->trace_number, transaction->reference_number);
	printform_print_field(TR("تراکنش موفق", "Trace Number"), buffer);
	//------------------------------------------------------------------------------------------------------------------
	if (transaction->c_iso_msg_type == isoSale || transaction->c_iso_msg_type == isoSale) {
		const char* oilType = NULL;
		char sz_text[128] = { 0 };
		char sz_temp[20] = { 0 };

		if (transaction->c_iso_msg_type == isoSale) {//Gas 
			if (atoi(transaction->billId) == 1) {//cylinder
				strcpy(sz_text, transaction->saleId);
				strcat(sz_text, "\x20");
				strcat(sz_text, TR_CP1256("کیلوگرمی", "Silandr"));
				strcat(sz_text, "\x20\x20");
				//strcat(szText, szTemp);
				strcat(sz_text, transaction->payId);
				strcat(sz_text, "\x20");
				strcat(sz_text, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
			}
			else if (atoi(transaction->billId) == 2) {//Bulk
				strcpy(sz_text, transaction->saleId);
				strcat(sz_text, "\x20");
				strcat(sz_text, TR_CP1256("لیست سیلندر", "Kilogram"));
			}
		}
		else if (transaction->c_iso_msg_type == isoSale) {//Oil
			strcpy(sz_text, transaction->saleId);
			strcat(sz_text, "\x20\x20");
			strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
		}
		strcat(sz_text, "\x20\x20\x20\x20");
		strcat(sz_text, fontManagement_utf8ToPaxPSRing(oilType));

		printer_print_line(sz_text, 'c');
	}
	//------------------------------------------------------------------------------------------------------------------
	switch (transaction->c_iso_msg_type) {
	case isoNormalCharge:
		printform_print_field(TR("رمز شارژ", "Print Charge Serial"), transaction->serial_code);
		break;
	case isoDirectCharge:
	{
		char tmp_value[12] = { 0 };
		memcpy(tmp_value, transaction->saleId, 11);
		printform_print_field(TR("خرید شارژ مستقیم", "Charge Mobile No"), tmp_value);
	}
	break;
	case isoBillPayment:
		printform_print_field(TR("شماره خطا", "Print Billid"), transaction->billId);
		printform_print_field(TR("شماره تلفن پشتیبانی", "Print Billamount"), transaction->payId);
		break;
	}
	////------------------------------------------------------------------------------------------------------------------
	
	//printform_PrintAmount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 0);
	switch (transaction->c_iso_msg_type) {
	case isoSale:
	case isoSale:
		break;
	default:
		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), transaction->amount, 0);
		break;
	}
}
void pv_print_serial_number(void) {
	char sz_temp[15];
	char sz_temp2[13];
	//strcpy(szTemp, "12345");
	terminal_config_get_serial_number(sz_temp);
	common_trim_left(sz_temp, '0');
	strncpy(sz_temp2, sz_temp, 10);
	printform_print_field(TR("تسویه حساب انجام گردید", "Print Serial"), sz_temp2);
}

void printform_print_report_date_header( Transaction* Tran_info) {
	printform_print_header(Tran_info->terminalId);
	printform_print_line_resource(TR("گزارش تا تاریخ", "Merchant Reportdate"), 'C');
	//reciept_paper_printMerchantId(Tran_info);
	reciept_paper_print_terminal_id(Tran_info);
	if (strlen(Tran_info->pos_id) != 0) {
		printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), Tran_info->pos_id);
	}
}
//bug
void printform_print_report_date_header2_1( Transaction* Tran_info, const char* szTitleUtf8) {
	char buffer[256] = { 0 };
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };

	const char* szFieldUtf8 = NULL;


	if (strcmp(terminal_config_get_main_terminal_id(), Tran_info->terminalId) && strcmp(terminal_config_get_charge_terminal_id(), Tran_info->terminalId)) {
		strcpy(buffer, terminal_config_get_main_merchant_name());
		/* already CP1256 */
		printer_print_line(buffer, 'C');
	}

	strcpy(tmp2, terminal_config_get_merchant_name(Tran_info->terminalId));
	str_trim_space(tmp2);
	fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

	if (*terminal_config_get_merchant_phone_number(Tran_info->terminalId)) {
		strcpy(tmp1, terminal_config_get_merchant_phone_number(Tran_info->terminalId));
		str_trim_space(tmp1);
		fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

		if ((strlen(tmp2) + strlen(tmp1)) < 30)
			sprintf(buffer, "%s-%s", tmp2, tmp1);
		else
			sprintf(buffer, "%s", tmp2);
	}
	else {
		sprintf(buffer, "%s", tmp2);
	}
	printer_print_line(buffer, 'C');

	
	if (*terminal_config_get_merchant_phone_number(Tran_info->terminalId)) {
		if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
			strcpy(buffer, terminal_config_get_merchant_phone_number(Tran_info->terminalId));
			/* already CP1256 */
			szFieldUtf8 = TR("تلفن پذیرنده", "Merchant Phone");
		}
	}
	else if (*terminal_config_get_merchant_postal_code(Tran_info->terminalId)) {
		strcpy(buffer, terminal_config_get_merchant_postal_code(Tran_info->terminalId));
		/* already CP1256 */
		szFieldUtf8 = TR("کدپستی", "Postal Code");
	}
	else if (*terminal_config_get_merchant_adderss(Tran_info->terminalId)) {
		strcpy(buffer, terminal_config_get_merchant_adderss(Tran_info->terminalId));
		/* already CP1256 */
		szFieldUtf8 = TR("آدرس", "Address");
	}
	
	if (szFieldUtf8 != NULL) {
		printform_print_field(szFieldUtf8, buffer);
	}
	


	if (szTitleUtf8 && strcmp(szTitleUtf8, TR("گزارش جامع", "Merchant Summary Report")) == 0) {
		reciept_paper_print_terminal_id(Tran_info);//TODO: Added by Moslehi
		if (strlen(Tran_info->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), Tran_info->pos_id);
		}
		//reciept_paper_printMerchantId(Tran_info);		
		printer_arabic_set_reverse_mode_printing(1, 1);
		printform_print_line_resource(szTitleUtf8, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);
		//printform_PrintCurrentDateTime();
		return;
	}
	if (szTitleUtf8 && (strcmp(szTitleUtf8, TR("گزارش بر اساس تاریخ و ساعت", "Report by Date & Time")) == 0 || strcmp(szTitleUtf8, TR("گزارش بر اساس تاریخ", "Report by Date")) == 0)) {
		reciept_paper_print_terminal_id(Tran_info);//TODO: Added by Moslehi
		if (strlen(Tran_info->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), Tran_info->pos_id);
		}
		//reciept_paper_printMerchantId(Tran_info);	
		printer_arabic_set_reverse_mode_printing(1, 1);
		printform_print_line_resource(szTitleUtf8, 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);
		return;
	}
	
	if (szTitleUtf8 != NULL) {
		reciept_paper_print_terminal_id(Tran_info);
		if (strlen(terminal_config_get_pos_id()) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), terminal_config_get_pos_id());
		}
	}
	//reciept_paper_printMerchantId(Tran_info);
	printer_arabic_set_reverse_mode_printing(1, 1);
	printform_print_line_resource(szTitleUtf8, 'C');
	printer_arabic_set_reverse_mode_printing(0, 0);
}
void printform_print_advertising_text() {
	//	if (*m_managementCenter.advertisingText) {
	//#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	//		communicationPort_usb_string_send("printform_printBrandFooter() m_managementCenter.advertisingText: ", m_managementCenter.advertisingText, "");
	//#endif
	//
	//		char buffer[192];
	//		char* p2;
	//		char* p = m_managementCenter.advertisingText;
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
	//				fontManagement_arabic_convertStringToPaxPS(p, -1, 1);
	//				printer_PrintLine(p, 'c');
	//			}
	//
	//			if ((p = p2) == 0) {
	//				break;
	//			}
	//			p++;
	//		}
	//	}
	if (*terminalConfig.advertising_text) {
		char buffer[192];
		char* p2;
		char* p = terminalConfig.advertising_text;
		int c = 0;
		//We dont print the (5th) section because its dedicated to the print minimum amount.
		while (c++ < 4) {
			memset(buffer, 0, 128);
			p2 = strchr(p, '|');//0x7C: '|'
			if (p2) {
				strncpy(buffer, p, (int)(p2 - p));
			}
			else {
				strcpy(buffer, p);
			}
			p = buffer;
			while (isspace(*p) && *p != '\0') {
				p++;
			}
			if (*p) {
				fontManagement_arabic_convertStringToPaxPS(p, -1, 1);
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
void printform_print_brand_footer() {
	printform_print_advertising_text();
	printform_print_serialand_version();
	printer_print_shaparak_logo(false);
	prePrintFlag = false;
	printer_print_shaparak_logo(true);
	printform_print_force(false, false);
}




void reciept_paper_print_transaction_again(Transaction* pTranInfo) {
	char buffer[64];

	switch (pTranInfo->c_iso_msg_type) {

	case isoNormalCharge:
	case isoDirectCharge:
	{
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_print_header(pTranInfo->terminalId);
		reciept_paper_print_title_of_charge_type(pTranInfo, 2);
		//printform_PrintResponseCode(pTranInfo);
		if (pTranInfo->c_iso_msg_type == isoNormalCharge) {
			reciept_paper_print_voucher_id(pTranInfo);
		}
		else if (pTranInfo->c_iso_msg_type == isoDirectCharge) {
			reciept_paper_print_terminal_id(pTranInfo);
			if (strlen(pTranInfo->pos_id) != 0) {
				printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
			}
		}

		//reciept_paper_printMerchantId(pTranInfo);

		reciept_paper_print_card_number(pTranInfo);

		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);

		if (pTranInfo->c_iso_msg_type == isoDirectCharge) {
			char buffer[64];
			char sz_mob[11 + 1] = { 0 };
			memset(sz_mob, 0, sizeof(sz_mob));
			memcpy(sz_mob, pTranInfo->saleId, 11);
			printform_print_field(TR("خرید شارژ مستقیم", "Charge Mobile No"), sz_mob);

			memset(buffer, 0, sizeof(buffer));
			strcpy(buffer, TR_CP1256("شماره موبایل", "Direct Charge Type"));
			switch (pTranInfo->OperatorType) {
			case OPERATOR_MTN:
				strcat(buffer, TR_CP1256("معمولی", "Charge Direct Wonderful"));
				break;
			case OPERATOR_MCI:
				strcat(buffer, TR_CP1256("نوع شارژمستقیم", "Charge Direct Normal"));
				break;
			case OPERATOR_RTL:
				strcat(buffer, TR_CP1256("شماره نادرست می باشد.", "Charge Direct Sensational"));
				break;
			}
			printer_print_line(buffer, 'C');
		}
		if (pTranInfo->c_iso_msg_type == isoNormalCharge) {
			printform_print_field(TR("رمز شارژ", "Print Charge Serial"), pTranInfo->serial_code);
		}
		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		printform_print_response_code(pTranInfo);
		printform_print_brand_footer();
		printform_print_force(false, false);
	}
	break;
	case isoSale:
	case isoSalewID:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	{
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printform_print_header(pTranInfo->terminalId);
		//if (pTranInfo->cIsoMsgType == isoSale) {
		//	strcpy(buffer, TR_CP1256("کد موزع", "Purchase Parmiss"));
		//}
		//else if (pTranInfo->cIsoMsgType == isoSale || pTranInfo->cIsoMsgType == isoSale) {
		//	strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
		//}
		//else {
		//	if (projectOfPaymentService.status == ALGORITHM_TYPE_IS_EXIST && projectOfPaymentService.type == ALGORITHM_TYPE_FOR_PAYMENT_SERVICE) {
		//		strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
		//	}
		//	else {
		//		strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->cIsoMsgType == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
		//	}
		//}
		//strcat(buffer, " - ");
		//strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
		//printer_PrintLineRev(buffer);
		
		//printer_PrintLine(buffer, 'C');
		//reciept_paper_printTerminalId(pTranInfo);
		reciept_paper_print_terminal_id_and_date_time(pTranInfo);
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_card_number(pTranInfo);

		if (pTranInfo->c_iso_msg_type == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			if (0) {}
			else {
				int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->saleId);
				if (n_data_length > 377) {
					char sz_data[64] = { 0 };
					strncpy(sz_data, pTranInfo->saleId, 15);
					printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), sz_data);
					strcpy(sz_data, pTranInfo->saleId + 15);
					printer_print_line(sz_data, 'l');
				}
				else {
					printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
				}

			}

		}
		else if (pTranInfo->c_iso_msg_type == isoSale) {
			printform_print_field(TR("سرویس پرداخت", "Enter Factor No"), pTranInfo->factor_no);
			printform_print_field(TR("شماره فاکتور", "Enter Customer No"), pTranInfo->customer_id);
			printform_print_field(TR("کد مشتری", "Enter User"), pTranInfo->user_id);
		}

		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		//reciept_paper_printDateTime(pTranInfo);
		reciept_print_trans_type_and_owner_and_result(pTranInfo,-2);
		if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
			const char* oilType = NULL;
			char sz_text[128] = { 0 };
			char sz_temp[20] = { 0 };

			if (pTranInfo->c_iso_msg_type == isoSale) {//Gas 
				if (atoi(pTranInfo->billId) == 1) {	//cylinder
					strcpy(sz_text, pTranInfo->saleId);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(sz_text, "\x20\x20");
					//strcat(szText, szTemp);
					strcat(sz_text, pTranInfo->payId);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
				else if (atoi(pTranInfo->billId) == 2) { //Bulk
					strcpy(sz_text, pTranInfo->saleId);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else if (pTranInfo->c_iso_msg_type == isoSale) {//Oil
				strcpy(sz_text, pTranInfo->saleId);
				strcat(sz_text, "\x20\x20");
				strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(sz_text, "\x20\x20\x20\x20");
			strcat(sz_text, fontManagement_utf8ToPaxPSRing(oilType));

			printer_print_line(sz_text, 'c');
		}

		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		//{
		//	char value[32] = { 0 };
		//	sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
		//	printer_PrintLine(value, 'c');
		//}

		printform_print_brand_footer();
		printform_print_force(false, false);
	}
	break;

	case isoBillPayment:
	{
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
		printform_print_header(pTranInfo->terminalId);
		strcpy(buffer, TR_CP1256("همراه اول", "Customer Bill Payment"));
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
		printer_print_line(buffer, 'C');
		reciept_paper_print_terminal_id(pTranInfo);
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		printform_print_field(TR("شماره خطا", "Print Billid"), pTranInfo->billId);
		printform_print_field(TR("شماره تلفن پشتیبانی", "Print Billamount"), pTranInfo->payId);
		reciept_paper_print_card_number(pTranInfo);

		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);
		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
			printer_print_line(value, 'c');
		}
		printform_print_brand_footer();
		printform_print_force(false, false);
	}
	break;

		//this case has been added by Moslehi for getting report from 0220 successfull (-999)
	case isoSale:
	{
		printform_print_header(pTranInfo->terminalId);

		switch (pTranInfo->c_iso_msg_type) {
		case isoSale:
			strcpy(buffer, TR_CP1256("کد موزع", "Purchase Parmiss"));
			break;
		case isoSale:
		case isoSale:
		case isoSale:
			strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
			break;
		default:
			if (0)
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
			else
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			break;
		}
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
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
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_card_number(pTranInfo);


		if (pTranInfo->c_iso_msg_type == isoSalewID) {
			//TODO: this is for sale with id for zzanjan what must not be displayed saleId
			if (0) {}
			else {
				int n_data_length = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)pTranInfo->saleId);
				if (n_data_length > 377) {
					char sz_data[64] = { 0 };
					strncpy(sz_data, pTranInfo->saleId, 15);
					printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), sz_data);
					strcpy(sz_data, pTranInfo->saleId + 15);
					printer_print_line(sz_data, 'l');
				}
				else {
					printform_print_field(TR("خرید با شناسه", "Print Sale ID Number"), pTranInfo->saleId);
				}

			}

		}
		else if (pTranInfo->c_iso_msg_type == isoSale) {
			printform_print_field(TR("سرویس پرداخت", "Enter Factor No"), pTranInfo->factor_no);
			printform_print_field(TR("شماره فاکتور", "Enter Customer No"), pTranInfo->customer_id);
			printform_print_field(TR("کد مشتری", "Enter User"), pTranInfo->user_id);
		}

		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);

		if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
			const char* oilType = NULL;
			char sz_text[128] = { 0 };
			char sz_temp[20] = { 0 };

			if (pTranInfo->c_iso_msg_type == isoSale) {//Gas 
				if (atoi(pTranInfo->billId) == 1) {	//cylinder
					strcpy(sz_text, pTranInfo->saleId);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرمی", "Silandr"));
					strcat(sz_text, "\x20\x20");
					//strcat(szText, szTemp);
					strcat(sz_text, pTranInfo->payId);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("کیلوگرم", "Gas Kilogrami"));
				}
				else if (atoi(pTranInfo->billId) == 2) { //Bulk
					strcpy(sz_text, pTranInfo->saleId);
					strcat(sz_text, "\x20");
					strcat(sz_text, TR_CP1256("لیست سیلندر", "Kilogram"));
				}
			}
			else if (pTranInfo->c_iso_msg_type == isoSale) {//Oil
				strcpy(sz_text, pTranInfo->saleId);
				strcat(sz_text, "\x20\x20");
				strcat(sz_text, TR_CP1256("مرجع خرید سوخت", "Liter"));
			}
			strcat(sz_text, "\x20\x20\x20\x20");
			strcat(sz_text, fontManagement_utf8ToPaxPSRing(oilType));

			printer_print_line(sz_text, 'c');
		}

		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
			printer_print_line(value, 'c');
		}

		printform_print_brand_footer();
		printform_print_force(false, false);
	}
	break;

	case isoSale:
	{
		fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
		printform_print_header(pTranInfo->terminalId);
		reciept_paper_print_terminal_id_and_date_time(pTranInfo);
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_card_number(pTranInfo);



		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		//reciept_paper_printDateTime(pTranInfo);
		reciept_print_trans_type_and_owner_and_result(pTranInfo, -2);

		printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		//{
		//	char value[32] = { 0 };
		//	sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
		//	printer_PrintLine(value, 'c');
		//}

		printform_print_brand_footer();
		printform_print_force(false, false);
	}
		break;
	case isoSale:
	case isoSale:
	{
		printform_print_header(pTranInfo->terminalId);

		switch (pTranInfo->c_iso_msg_type) {
		case isoSale:
			strcpy(buffer, TR_CP1256("کد موزع", "Purchase Parmiss"));
			break;
		case isoSale:
		case isoSale:
		case isoSale:
			strcpy(buffer, TR_CP1256("گزارش نازل(سوخت)", "Purchase Terme"));
			break;
		case isoSale:
		case isoSale:
			strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
			break;
		default:
			if (0)
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
			else
				strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoSale ? TR("مشتری", "Customer Purchase") : TR("شناسه پرداخت:", "Customer Sale with ID")));
			break;
		}
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("وجود ندارد", "Print Secondary Receipt"));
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
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
		}
		//reciept_paper_printMerchantId(pTranInfo);
		reciept_paper_print_card_number(pTranInfo);
		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);
		if (pTranInfo->c_iso_msg_type == isoSale) {
			printform_print_amount(TR("شماره مرجع", "Print Amount Rial"), pTranInfo->amount, 1);
		}
		else if (pTranInfo->c_iso_msg_type == isoSale) {
		}
		{
			char value[32] = { 0 };
			sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
			printer_print_line(value, 'c');
		}


		printform_print_brand_footer();
		printform_print_force(false, false);
	}
		break;
	}
}
void printform_print72_hours(Transaction* transaction) {
	char buffer[256];
	memset(buffer, 0, sizeof(buffer));
	strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
	/* already CP1256 */

	//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);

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
	case isoSale:
		strcpy(buffer, TR_CP1256("همچنین می توانید با استفاده از کد مرجع چاپ شده بر روی رسید از طریق استعلام خرید سوخت از خرید خود اطمینان حاصل فرمایید", "You may verify your fuel purchase using the printed reference number."));
		/* already CP1256 */
		printer_print_line(buffer, 'c');
		break;
	}
	//=============================================================================================================================
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_DEFAULT);
}
void printform_print_trans_col(Transaction* pTranInfo) {
	char buffer[256];

	if (!pTranInfo) {
		char s_temp1[16], sTemp2[16], sTemp3[16], s_space[200];
		int len1, len2, len3, len4;
		strcpy(s_temp1, TR_CP1256("مبلغ(ریال)", "Amount(Rial)"));
		/* already CP1256 */
		strcpy(sTemp2, TR_CP1256("ساعت          ", "Time          "));
		/* already CP1256 */
		strcpy(sTemp3, TR_CP1256("پیگیری", "Trace"));
		/* already CP1256 */
		strcpy(s_space, " ");

		len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_temp1);
		len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sTemp2);
		len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sTemp3);
		len4 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		while (len1 + len2 + len3 + len4 * 2 < 380) {
			strcat(s_space, " ");
			len4 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		}

		snprintf(buffer, sizeof(buffer), "%s%s%s%s%s", s_temp1, s_space, sTemp2, s_space, sTemp3);
		/* already CP1256 */
	}
	else {
		char s_amt[32];
		char s_space[200];
		char s_temp[64];
		int len1, len2, len3;
		char* p = pTranInfo->amount;

		while (*p == '0') p++;
		strcpy(s_temp, (*p) ? p : "0");
		common_thousands_group(s_temp, s_amt);
		sprintf(s_temp, "%06d\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20\x20%02d:%02d", pTranInfo->trace_number, pTranInfo->gregorianDateTime.hour, pTranInfo->gregorianDateTime.minutes);
		strcpy(s_space, " ");

		len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_temp);
		len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_amt);
		len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);

		while (len1 + len2 + len3 < 380) {
			strcat(s_space, " ");
			len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		}
		sprintf(buffer, "%s%s%s", s_temp, s_space, s_amt);
	}
	printer_print_line(buffer, 'C');
}
void printform_print_trans_col_reference( Transaction* pTranInfo) {
	char buffer[256];

	if (!pTranInfo) {
		char s_temp1[16], sTemp2[16], sTemp3[16], s_space[200];
		int len1, len2, len3, len4;
		strcpy(s_temp1, TR_CP1256("مبلغ(ریال)", "Amount(Rial)"));
		/* already CP1256 */
		strcpy(sTemp2, TR_CP1256("    ساعت      ", "    Time      "));
		/* already CP1256 */
		strcpy(sTemp3, TR_CP1256("مرجع", "Ref"));
		/* already CP1256 */
		strcpy(s_space, " ");

		len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_temp1);
		len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sTemp2);
		len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)sTemp3);
		len4 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);

		while (len1 + len2 + len3 + len4 * 2 < 380) {
			strcat(s_space, " ");
			len4 = printer_arabic_get_string_width_based_on_current_printer_font((uchar*)s_space);
		}

		snprintf(buffer, sizeof(buffer), "%s%s%s%s%s", s_temp1, s_space, sTemp2, s_space, sTemp3);
		/* already CP1256 */
	}
	else {
		char s_amt[32];
		char s_space[200];
		char s_temp[64];
		int len1, len2, len3;
		char* p = pTranInfo->amount;

		while (*p == '0') p++;
		strcpy(s_temp, (*p) ? p : "0");
		common_thousands_group(s_temp, s_amt);
		sprintf(s_temp, "%s\x20\x20\x20\x20\x20\x20%02d:%02d", pTranInfo->reference_number, pTranInfo->gregorianDateTime.hour, pTranInfo->gregorianDateTime.minutes);
		strcpy(s_space, " ");

		len1 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_temp);
		len2 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_amt);
		len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);

		while (len1 + len2 + len3 < 380) { //380 
			strcat(s_space, " ");
			len3 = printer_arabic_get_string_width_based_on_current_printer_font((unsigned char*)s_space);
		}
		sprintf(buffer, "%s%s%s", s_temp, s_space, s_amt);
	}
	printer_print_line(buffer, 'C');
}
void printform_print_merchants_report(bool b_updated, char* i_Merchant, char* i_TermId) {
	LOG_DBG(LOG_MOD_TERM_CHG, "i_Merchant: %s", i_Merchant);
	LOG_DBG(LOG_MOD_TERM_CHG, "i_TermId: %s", i_TermId);

	char b_buff[256];
	char tmp1[100] = { 0 };
	char tmp2[100] = { 0 };
	Transaction ti;
	//-----------------------------------------------------------------------------------------------------------------------------
	 terminal_get_date_time(&ti.gregorianDateTime);
	 date_time_convert_date_from_gregorian_to_persian(&ti.solarDateTime, &ti.gregorianDateTime);

	strcpy(tmp2, terminal_config_get_merchant_name(terminal_config_get_main_terminal_id()));
	str_trim_space(tmp2);
	fontManagement_arabic_convertStringToPaxPS(tmp2, -1, 1);

	strcpy(tmp1, terminal_config_get_merchant_phone_number(terminal_config_get_main_terminal_id()));
	str_trim_space(tmp1);
	fontManagement_arabic_convertStringToPaxPS(tmp1, -1, 0);

	if ((strlen(tmp2) + strlen(tmp1)) < 30) {
		LOG_MARK(LOG_MOD_TERM_CHG);
		sprintf(b_buff, "%s-%s", tmp2, tmp1);
	}
	else {
		LOG_MARK(LOG_MOD_TERM_CHG);
		sprintf(b_buff, "%s", tmp2);
	}
	printer_print_line(b_buff, 'C');
	//-----------------------------------------------------------------------------------------------------------------------------
	if (*terminal_config_get_merchant_phone_number(terminal_config_get_main_terminal_id())) {
		LOG_MARK(LOG_MOD_TERM_CHG);

		if ((strlen(tmp2) + strlen(tmp1)) >= 30) {
			LOG_MARK(LOG_MOD_TERM_CHG);
			strcpy(b_buff, terminal_config_get_merchant_phone_number(terminal_config_get_main_terminal_id()));
			fontManagement_arabic_convertStringToPaxPS(b_buff, -1, 0);
			printform_print_field(TR("چاپ شود", "Print Merchant Phone"), b_buff);
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (terminal_config_get_paper_reciept_high_light_status()) {
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
		printer_arabic_set_reverse_mode_printing(1, 1);
		printform_print_line_resource(TR("تنظیمات اولیه", "Change Merchant"), 'C');
		printer_arabic_set_reverse_mode_printing(0, 0);
		LOG_MARK(LOG_MOD_TERM_CHG);
		break;
	case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
		//printer_arabic_setReverseModePrinting(1, 1);
		printform_print_line_resource(TR("تنظیمات اولیه", "Change Merchant"), 'C');
		//printer_arabic_setReverseModePrinting(0, 0);
		LOG_MARK(LOG_MOD_TERM_CHG);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (b_updated) {
		if (strlen(i_Merchant) == 0) {
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		else {
			if (strlen(i_Merchant) <= 0) {
				LOG_MARK(LOG_MOD_TERM_CHG);

				strcpy(i_Merchant, "----------------");
			}
			strcpy(b_buff, i_Merchant);
			fontManagement_arabic_convertStringToPaxPS(b_buff, -1, 0);
			printform_print_field(TR("مغایرت شماره پایانه", "Old Merchant"), b_buff);
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		//-------------------------------------------------------------------------------------------------------------------------
		if (strlen(i_TermId) == 0) {
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		else {
			if (strlen(i_TermId) <= 0) {
				strcpy(i_TermId, "----------------");
				LOG_MARK(LOG_MOD_TERM_CHG);

			}
			strcpy(b_buff, i_TermId);
			fontManagement_arabic_convertStringToPaxPS(b_buff, -1, 0);
			printform_print_field(TR("پذیرنده قبلی", "Old Terminal"), b_buff);
			LOG_MARK(LOG_MOD_TERM_CHG);

		}
		//-------------------------------------------------------------------------------------------------------------------------
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	printform_print_field(TR("تراکنش", "Merchant"), terminal_config_get_main_merchant_id());
	LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getMainMerchantId(): %s", terminal_config_get_main_merchant_id());
	//-----------------------------------------------------------------------------------------------------------------------------
	printform_print_field(TR("شماره پذیرنده", "Terminal"), terminal_config_get_main_terminal_id());
	LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getMainTerminalId(): %s", terminal_config_get_main_terminal_id());
	//-----------------------------------------------------------------------------------------------------------------------------
	if (strlen(terminal_config_get_pos_id()) != 0) {
		printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), terminal_config_get_pos_id());
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	reciept_paper_print_date_time(&ti);
	//-----------------------------------------------------------------------------------------------------------------------------
	//printform_PrintSolidLine();
	//-----------------------------------------------------------------------------------------------------------------------------
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		if (terminal_config_get_sub_terminal_id(i)) {
			strcpy(b_buff, terminal_config_get_merchant_name(terminal_config_get_sub_terminal_id(i)));
			fontManagement_arabic_convertStringToPaxPS(b_buff, -1, 1);
			printer_print_line(b_buff, 'C');

			if (*terminal_config_get_merchant_phone_number(terminal_config_get_sub_terminal_id(i))) {
				strcpy(b_buff, terminal_config_get_merchant_phone_number(terminal_config_get_sub_terminal_id(i)));
				fontManagement_arabic_convertStringToPaxPS(b_buff, -1, 0);
				printform_print_field(TR("چاپ شود", "Print Merchant Phone"), b_buff);
			}
			printform_print_field(TR("تراکنش", "Merchant"), terminal_config_get_sub_merchant_id(i));
			printform_print_field(TR("شماره پذیرنده", "Terminal"), terminal_config_get_sub_terminal_id(i));
		}

	}



	//if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)) {
	//	strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)));
	//	fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 1);
	//	printer_PrintLine(bBuff, 'C');
	//
	//	if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0))) {
	//		strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)));
	//		fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
	//		printform_PrintField(TR("چاپ شود", "Print Merchant Phone"), bBuff);
	//	}
	//	printform_PrintField(TR("تراکنش", "Merchant"), terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_0));
	//	printform_PrintField(TR("شماره پذیرنده", "Terminal"), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0));
	//	//printform_PrintSolidLine();
	//	
	//	if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)) {
	//		strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)));
	//		fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 1);
	//		printer_PrintLine(bBuff, 'C');
	//
	//		if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1))) {
	//			strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)));
	//			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
	//			printform_PrintField(TR("چاپ شود", "Print Merchant Phone"), bBuff);
	//		}
	//		printform_PrintField(TR("تراکنش", "Merchant"), terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_1));
	//		printform_PrintField(TR("شماره پذیرنده", "Terminal"), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1));
	//		//printform_PrintSolidLine();
	//
	//		if (terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)) {
	//
	//			strcpy(bBuff, terminalConfig_getMerchantName(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)));
	//			fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 1);
	//			printer_PrintLine(bBuff, 'C');
	//
	//			if (*terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2))) {
	//				strcpy(bBuff, terminalConfig_getMerchantPhoneNumber(terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)));
	//				fontManagement_arabic_convertStringToPaxPS(bBuff, -1, 0);
	//				printform_PrintField(TR("چاپ شود", "Print Merchant Phone"), bBuff);
	//			}
	//			printform_PrintField(TR("تراکنش", "Merchant"), terminalConfig_getSubMerchantId(BUSINESS_ID_INDEX_OF_SUB_2));
	//			printform_PrintField(TR("شماره پذیرنده", "Terminal"), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2));
	//		}
	//	}
	//}
	
	//=============================================================================================================================
	printform_print_brand_footer();
	//=============================================================================================================================
	printform_print_force(0, 0);
	//=============================================================================================================================
}
bool printform_print_bonus(Transaction* pTranInfo) {
	if (pv_is_printing_header(pTranInfo)) {
		printform_print_header(pTranInfo->terminalId);
		char buffer[64];
		strcpy(buffer, TR_CP1256("مشتری", "Customer Purchase"));
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ انعام (ریال):", "Customer Bonus"));
		printer_print_line(buffer, 'C');
		reciept_paper_print_terminal_id(pTranInfo);
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
		}
		reciept_paper_print_card_number(pTranInfo);
		reciept_paper_print_rrn_and_trace_number(pTranInfo);
		reciept_paper_print_date_time(pTranInfo);
		LOG_MARK(LOG_MOD_RECEIPT);
	}
	if (pv_is_printing_remnent(pTranInfo)) {
		char value[32] = { 0 };
		sprintf(value, "***%s***", TR_CP1256("صادرکننده", "Transaction Successful"));
		printer_print_line(value, 'c');
		//TODO: Added by Moslehi
		printform_print_amount(TR("رسید انعام", "Print Bonus Amount"), pTranInfo->balance, 0);//printform_PrintAmount(TR("رسید انعام", "Print Bonus Amount"), pTranInfo->Balance, 1);
		printform_print_brand_footer();
		LOG_MARK(LOG_MOD_RECEIPT);
		return printform_print_force(false, false);
	}
	LOG_MARK(LOG_MOD_RECEIPT);
	return printform_print_force(false, false);
}
void pv_print_date_time_shift(const Shift* pti, int b_start) {
	char buffer[256];
    char sz_time[64], sz_date[64];

	if (b_start) {
		DateTime dt;
		sprintf(sz_time, "%2.2d:%2.2d", pti->startGregorianDateTime.hour, pti->startGregorianDateTime.minutes);
		date_time_convert_date_from_gregorian_to_persian(&dt,&pti->startGregorianDateTime);
		sprintf(sz_date, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);
	} else {
		DateTime dt;
		sprintf(sz_time, "%2.2d:%2.2d", pti->endGregorianDateTime.hour, pti->endGregorianDateTime.minutes);
		date_time_convert_date_from_gregorian_to_persian(&dt,&pti->endGregorianDateTime);
		sprintf(sz_date, "%2.2d/%2.2d/%4.4d", dt.day, dt.month, dt.year);
	}

	strcpy(buffer, sz_time);
	strcat(buffer, "\x20\x20\x20");
	strcat(buffer, sz_date);

    printform_print_field(b_start ? TR("تعداد کل شیفتها", "Shift Date Start") : TR("شروع", "Shift Date End"), buffer);
}
void printform_print_shift(Shift* shift,  Shift* currSH) {
	char buffer[32], user[32] = { 0 };

	snprintf(buffer, sizeof(buffer), "%s %u", TR_CP1256("شماره شیفت:", "Shift Number:"), shift->shift_number);
	/* already CP1256 */
	printer_print_line(buffer, 'C');

	pv_print_date_time_shift(shift, 1);
	if (shift->shift_number != currSH->shift_number)
		pv_print_date_time_shift(shift, 0);

	sprintf(buffer, "%u", shift->number_of_total_transactions);
	printform_print_amount(TR("جستجو با شماره مرجع", "Reports All Transactions"), buffer, 0);
	if (shift->number_of_purchase_transactions) {
		sprintf(buffer, "%u", shift->number_of_purchase_transactions);
		printform_print_amount(TR("تعداد کل تراکنشها", "Reports All Sales"), buffer, 0);
		printform_print_amount(TR("تراکنشهای پرداخت قبض", "Reports All Sale Amounts"), shift->amount_of_purchase_transactions, 0);
	}
	if (0) {}
	if (shift->number_of_charge_transactions) {
		sprintf(buffer, "%u", shift->number_of_charge_transactions);
		printform_print_amount(TR("تراکنشهای خرید", "Reports All Charges"), buffer, 0);
		printform_print_amount(TR("مبلغ کل قبض", "Reports All Charge Amounts"), shift->amount_of_charge_transactions, 0);
	}
	if (shift->number_of_bill_transactions) {
		sprintf(buffer, "%u", shift->number_of_bill_transactions);
		printform_print_amount(TR("تراکنشهای خرید شارژ", "Reports All Biilpayments"), buffer, 0);
		printform_print_amount(TR("گزارش شیفتها", "Reports All Bill Amounts"), shift->amount_of_bill_transactions, 0);
	}
}
void printform_pre_print(Transaction* lpTran) {
	fontManagement_arabic_selectPrinterFont(printerFontFileHandle, FONET_MANAGEMENT_PRINTER_INDEX_OF_40_DOTS_HEIGHT_BOLD);
	printform_print_header(lpTran->terminalId);
	printform_print_force(false, false);
	prePrintFlag = true;
}
void printform_pre_print_failed(Transaction* pTranInfo, int n_shift) { //Check for printing without amount bug
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 1");
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 2, pTranInfo->cIsoMsgType%d", (int)(pTranInfo->c_iso_msg_type));
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed() 3, nShift: %d", (int)(n_shift));
#endif

	char sz_temp[64] = { 0 };

	char buffer[64] = { 0 };

	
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
	if (strlen(pTranInfo->pos_id) != 0) {
		printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
	}
	////-----------------------------------------------------------------------------------------------------------------------------
	//switch (pTranInfo->cIsoMsgType) {
	//case isoSale:
	//	break;
	//case isoBalanceInquiry:
	//	break;
	//case isoBillPayment:
	//	printform_PrintField(TR("شماره خطا", "Print Billid"), pTranInfo->billId);
	//	printform_PrintField(TR("شماره تلفن پشتیبانی", "Print Billamount"), pTranInfo->payId);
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
		strcpy(buffer, TR_CP1256("کاربران تعریف شده", "Billpaymnt Receipt"));
		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		printer_print_line_rev(buffer);
		//printer_PrintLine(buffer, 'C');
		//fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);

		reciept_paper_print_terminal_id(pTranInfo);
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
		}
		printform_print_field(TR("شماره خطا", "Print Billid"), pTranInfo->billId);
		printform_print_field(TR("شماره تلفن پشتیبانی", "Print Billamount"), pTranInfo->payId);
	}
	else {
		if (0) {}
		else {
			if (pTranInfo->c_iso_msg_type == isoSale || pTranInfo->c_iso_msg_type == isoSale) {
				strcpy(buffer, TR_CP1256("گاز مایع خانوار", "Oil Sale"));
			}
			else if (pTranInfo->c_iso_msg_type == (-999)) {
				strcpy(buffer, TR_CP1256("ش.فاکتور/کدسرویس", "Sale Isaco"));
			}
			else if (pTranInfo->c_iso_msg_type == (-999)) {
				strcpy(buffer, TR_CP1256("آخرین تراکنش ایساکو", "Isaco Sale Inquiery"));
			}
			else {
				if (0)
					strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoSale ? TR("مشتری", "Customer Purchase") : TR("یکشنبه", "Customer Payment Service")));
				else
					strcpy(buffer, fontManagement_utf8ToPaxPSRing(pTranInfo->c_iso_msg_type == isoSalewID ? TR("شناسه پرداخت:", "Customer Sale with ID") : TR("مشتری", "Customer Purchase")));
			}
		}

		strcat(buffer, " - ");
		strcat(buffer, TR_CP1256("مبلغ(ریال)", "Customer Receipt"));
		////fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 7);
		//printer_PrintLineRev(buffer);
		////printer_PrintLine(buffer, 'C');
		////fontManagement_arabic_selectPrinterFont(printerFontFileHandle, 8);

		switch (terminal_config_get_paper_reciept_high_light_status()) {
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_ON:
			printer_print_line_rev(buffer);
			break;
		case SETTINGS_OF_PAPER_RECIEPT_HIGHLIGHT_IS_OFF:
			printer_print_line(buffer, 'c');
			break;
		}



		strcpy(sz_temp, pTranInfo->terminalId);
		fontManagement_arabic_convertStringToPaxPS(sz_temp, -1, 0);
		if (terminal_config_get_shift_printing_status() == true) {
			char buffer[64] = { 0 };
			if (!n_shift) {
				//if (0 == terminalConfig_getMerchantCurrentShift(pTranInfo->terminalId)->shiftNumber)
				//	merchant_LoadCurrentShift(pTranInfo->terminalId);
				n_shift = terminal_config_get_merchant_current_shift(pTranInfo->terminalId)->shift_number;
			}
			sprintf(buffer, "%s/%02d", sz_temp, n_shift); //%d //temp 
			printform_print_field(TR("تراکنشهای خرید سوخت", "Terminal Shift"), buffer);
		}
		else {
			printform_print_field(TR("شماره پذیرنده", "Terminal"), sz_temp);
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
	//				sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
	//				printer_PrintLine(buffer, 'c');
	//
	//				if (pTranInfo->cIsoMsgType != isoBillPayment && pTranInfo->cIsoMsgType != isoBillPaymentInq) {
	//					memset(buffer, 0x00, sizeof(buffer));
	//
	//					strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
	//					/* already CP1256 */
	//					printer_PrintLine(buffer, 'c');
	//				}
	//			}
	//			else {
	//				sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
	//				printer_PrintLine(buffer, 'c');
	//			}
	//		}
	//		else {
	//			printform_PrintResponseCode(pTranInfo);
	//		}
	//	}
	//	//sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
	//	//printer_PrintLine(buffer, 'c');
	//}
	//break;
	//}
	
	if (pTranInfo->actionCode == 0) {
		printform_print_response_code(pTranInfo);
	}
	else {
		if (pTranInfo->communication_error) {
			if (pTranInfo->communication_error == COMM_ERR_RECEIVETIMEOUT || pTranInfo->communication_error == COMM_ERR_RECEIVEERROR) {
				char buffer[256] = { 0 };
				sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
				printer_print_line(buffer, 'c');
	
				if (pTranInfo->c_iso_msg_type != isoBillPayment &&  pTranInfo->c_iso_msg_type != isoBillPaymentInq) {
					memset(buffer, 0x00, sizeof(buffer));
	
					strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
					/* already CP1256 */
					printer_print_line(buffer, 'c');
				}
			}
			else {
				sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
				printer_print_line(buffer, 'c');
			}
		}
		else {
			printform_print_response_code(pTranInfo);
		}
	}
	sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
	printer_print_line(buffer, 'c');
	
	//-----------------------------------------------------------------------------------------------------------------------------
	if (0) {}


	switch (pTranInfo->c_iso_msg_type) {
}


	printform_print_brand_footer();
	printform_print_force(false, false);
}
void printform_pre_print_failed_charge(Transaction* pTranInfo) {

#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 1");
#endif
	char buffer[64] = { 0 };

	if (!prePrintFlag)
		return;

#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 2");
#endif
	reciept_paper_print_title_of_charge_type(pTranInfo, RECIEPT_PAPER_FOR_CUSTOMER_WITHOUT_ASKING);
#ifdef DEBUG_LEVEL_ON_PRINTER
	LOG_DBG(LOG_MOD_RECEIPT, "printform_PrePrint_Failed_Charge() 3");
#endif

	switch (pTranInfo->c_iso_msg_type)	{
	case isoNormalCharge:
		reciept_paper_print_voucher_id(pTranInfo);
		//reciept_paper_printVoucherIdAndDateTime(pTranInfo);
		break;
	case isoDirectCharge:
		reciept_paper_print_terminal_id(pTranInfo);
		if (strlen(pTranInfo->pos_id) != 0) {
			printform_print_field(TR("باتری پر است. لطفا شارژر را جدا کنید.", "POS"), pTranInfo->pos_id);
		}
		//reciept_paper_printTerminalIdAndDateTime(pTranInfo);
		break;
	}



	reciept_paper_print_amount_and_operator(pTranInfo);

	reciept_paper_print_card_number(pTranInfo);

	reciept_paper_print_rrn_and_trace_number(pTranInfo);
	reciept_paper_print_date_time(pTranInfo);

	//reciept_paper_printTitleAndResponseCode(pTranInfo, RECIEPT_PAPER_IS_FOR_CUSTOMER);

	if (pTranInfo->actionCode == 0) {
		printform_print_response_code(pTranInfo);
	}
	else {
		if (pTranInfo->communication_error) {
			if (pTranInfo->communication_error == COMM_ERR_RECEIVETIMEOUT || pTranInfo->communication_error == COMM_ERR_RECEIVEERROR) {
				char buffer[256] = { 0 };
				sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
				printer_print_line(buffer, 'c');

				memset(buffer,0, sizeof(buffer));
				strcpy(buffer, TR_CP1256("درصورت کسروجه از حساب شما مبلغ مذکور ظرف 72 ساعت به حساب شما عودت خواهد شد درغیر اینصورت جهت پیگیری لطفا با شماره تلفن 1688 تماس حاصل فرمائید.", "If debited, amount will be refunded within 72 hours; otherwise call 1688."));
				/* already CP1256 */
				printer_print_line(buffer, 'c');
				
			}
			else {
				sprintf(buffer, "***%s***", TR_CP1256("گزارش ستونی با مرجع", "Tran Error Unsucessfull Connectin"));
				printer_print_line(buffer, 'c');
			}
		}
		else {
			printform_print_response_code(pTranInfo);
		}
	}

	if (0) {}
	printform_print_brand_footer();
	printform_print_force(false, false);
}
void printform_change_merchant(Transaction* pTranInfo, char* i_Merchant, char* i_TermId) {
	char sz_temp[64] = { 0 };
	char buffer[64];

	printform_print_header(pTranInfo->terminalId);

	sprintf(buffer, "%s", TR_CP1256("تنظیمات اولیه", "Change Merchant"));
	printer_arabic_set_reverse_mode_printing(1, 1);
	printer_print_line(buffer, 'c');
	printer_arabic_set_reverse_mode_printing(0, 0);

	if (strlen(i_Merchant) <= 0)
		strcpy(i_Merchant, "----------------");
	strcpy(sz_temp, i_Merchant);
	fontManagement_arabic_convertStringToPaxPS(sz_temp, -1, 0);
	printform_print_field(TR("مغایرت شماره پایانه", "Old Merchant"), sz_temp);

	if (strlen(i_TermId) <= 0)
		strcpy(i_TermId, "----------------");
	strcpy(sz_temp, i_TermId);
	fontManagement_arabic_convertStringToPaxPS(sz_temp, -1, 0);
	printform_print_field(TR("پذیرنده قبلی", "Old Terminal"), sz_temp);

	if (pTranInfo->actionCode == 0) {
		strcpy(sz_temp, terminal_config_get_main_merchant_id());
		fontManagement_arabic_convertStringToPaxPS(sz_temp, -1, 0);
		printform_print_field(TR("پایانه قبلی", "New Merchant"), sz_temp);

		strcpy(sz_temp, terminal_config_get_main_terminal_id());
		fontManagement_arabic_convertStringToPaxPS(sz_temp, -1, 0);
		printform_print_field(TR("پذیرنده جدید", "New Terminal"), sz_temp);
		printform_print_current_date_time_legacy();
		printform_print_response_code(pTranInfo);
	}
	else {
		printform_print_current_date_time_legacy();
		if (pTranInfo->communication_error) {
			sprintf(buffer, "***%s***", TR_CP1256("پیگیری/مرجع", "Tran Error Unsucessfull Operation"));
			printer_print_line(buffer, 'c');
		}
		else
			printform_print_response_code(pTranInfo);
	}

	printform_print_brand_footer();
	printform_print_force(false, false);
}
//======================================================================================
void printform_date_time_terminal( Transaction* pTranInfo) {
	//printform_DateTimeTerminal....	
	char sz_temp[64] = { 0 };
	char sz_terminal_id_trimed[9] = { 0 };

	strcpy(sz_terminal_id_trimed, pTranInfo->terminalId);
	//common_trimLeft(szTerminalID_Trimed, '0') ;

	sprintf(sz_temp, "%s/%2.2d:%2.2d-%2.2d/%2.2d/%4.4d", sz_terminal_id_trimed, pTranInfo->gregorianDateTime.hour, pTranInfo->gregorianDateTime.minutes,
		pTranInfo->solarDateTime.day, pTranInfo->solarDateTime.month, pTranInfo->solarDateTime.year);
	fontManagement_arabic_convertStringToPaxPS(sz_temp, -1, 0);
	printform_print_field(TR(" تولید کیوآر - ناموفق ", "Print Date Time Terminalid"), sz_temp);
}
//=========================================================================================================================
//=========================================================================================================================
//=========================================================================================================================
//=========================================================================================================================
//=========================================================================================================================
void print_rep_scroll_trans_details(Transaction* tran_info) {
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
void reciept_demo_show_transaction_1(Transaction* transaction) {
	int n_yes;
	int n_no;
	int n_space;
	int n_spaces = 0;
	char tmp_value[16] = { 0 };
	char sz_temp[25] = { 0 };
	char s_tmp[50] = { 0 };
	int n_width = 300;
	int line = 1;
	char sz_thousands_number[40] = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	//-----------------------------------------------------------------------------------------------------------------------------
	bmp_draw_bg_image(0, 0, "icon_tran_ok.jpg");
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_WHITE));
	memset(s_tmp, 0, sizeof(s_tmp));
	sprintf(s_tmp, "**%s**", TR_CP1256("صادرکننده", "Transaction Successful"));
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD);
	screen_show_string_on_center(0, s_tmp);
	//-----------------------------------------------------------------------------------------------------------------------------
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
	//-----------------------------------------------------------------------------------------------------------------------------
	{//traceNumber
		sprintf(tmp_value, "%d", transaction->trace_number);
		strcpy(s_tmp, TR_CP1256("ش پیگیری", "Trace No"));
		/* already CP1256 */
		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			strcat(s_tmp, "\x20");
			n_spaces++;
		}
		strcat(s_tmp, tmp_value);
		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{//rrn
		n_spaces = 0;
		memset(tmp_value, 0, sizeof(tmp_value));
		memset(s_tmp, 0, sizeof(s_tmp));

		memcpy(tmp_value, transaction->reference_number, strlen(transaction->reference_number));
		strcpy(s_tmp, TR_CP1256("مرجع", "Reference"));
		/* already CP1256 */
		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			strcat(s_tmp, "\x20");
			n_spaces++;
		}
		strcat(s_tmp, tmp_value);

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
		memset(tmp_value, 0, sizeof(tmp_value));
		memset(s_tmp, 0, sizeof(s_tmp));

		if (font_special_device_model()) {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT));

		}
		else {
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		}

		strcpy(sz_temp, *p ? p : "0");
		common_thousands_group(sz_temp, sz_thousands_number);
		strcpy(tmp_value, sz_thousands_number);
		strcpy(s_tmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			strcat(s_tmp, "\x20");
			n_spaces++;
		}
		strcat(s_tmp, tmp_value);

		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{//ask question
		screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_YELLOW));
		n_spaces = 0;
		memset(tmp_value, 0, sizeof(tmp_value));
		memset(s_tmp, 0, sizeof(s_tmp));

		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
		strcpy(tmp_value, TR_CP1256("(مغایرت)درز همکد", "(Mismatch)"));
		/* already CP1256 */
		strcpy(s_tmp, TR_CP1256("رسید تایید", "Confirm Receipt"));
		/* already CP1256 */
		n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
		n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
		n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");
		while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
			strcat(s_tmp, "\x20");
			n_spaces++;
		}
		strcat(s_tmp, tmp_value);

		screen_show_string_on_center(line, s_tmp);
		line++;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT);
	//-----------------------------------------------------------------------------------------------------------------------------


}
//This is test function
void reciept_demo_show_transaction_2(Transaction* transaction) {

	int n_yes;
	int n_no;
	int n_space;
	int n_spaces = 0;
	char tmp_value[16] = { 0 };
	char sz_temp[25] = { 0 };
	char s_tmp[50] = { 0 };
	int n_width = 300;
	int line = 1;
	char sz_thousands_number[40] = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (screen_is_color()) {
	case true:
	{
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_demo_showTransaction 1");
#endif
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		bmp_draw_bg_image(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_WHITE));
		memset(s_tmp, 0, sizeof(s_tmp));
		sprintf(s_tmp, "**%s**", TR_CP1256("صادرکننده", "Transaction Successful"));
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD);
		screen_show_string_on_center(0, s_tmp);
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//traceNumber
			sprintf(tmp_value, "%d", transaction->trace_number);
			strcpy(s_tmp, TR_CP1256("ش پیگیری", "Trace No"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//rrn
			n_spaces = 0;
			memset(tmp_value, 0, sizeof(tmp_value));
			memset(s_tmp, 0, sizeof(s_tmp));

			memcpy(tmp_value, transaction->reference_number, strlen(transaction->reference_number));
			strcpy(s_tmp, TR_CP1256("مرجع", "Reference"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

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
			memset(tmp_value, 0, sizeof(tmp_value));
			memset(s_tmp, 0, sizeof(s_tmp));

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));

			strcpy(sz_temp, *p ? p : "0");
			common_thousands_group(sz_temp, sz_thousands_number);
			strcpy(tmp_value, sz_thousands_number);
			strcpy(s_tmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//ask question
			screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_YELLOW));
			n_spaces = 0;
			memset(tmp_value, 0, sizeof(tmp_value));
			memset(s_tmp, 0, sizeof(s_tmp));

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
			strcpy(tmp_value, TR_CP1256("(مغایرت)درز همکد", "(Mismatch)"));
			/* already CP1256 */
			strcpy(s_tmp, TR_CP1256("رسید تایید", "Confirm Receipt"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");
			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT);
		//-----------------------------------------------------------------------------------------------------------------------------
	}
	break;
	case false:
	{
#ifdef DEBUG_LEVEL_ON_PRINTER
		LOG_DBG(LOG_MOD_RECEIPT, "reciept_demo_showTransaction 2");
#endif

		//-----------------------------------------------------------------------------------------------------------------------------
		//screen_clear();
		//-----------------------------------------------------------------------------------------------------------------------------
		//bmp_DrawBgImage(0, 0, "icon_tran_ok.jpg");
		//-----------------------------------------------------------------------------------------------------------------------------
		//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_WHITE));
		memset(s_tmp, 0, sizeof(s_tmp));
		sprintf(s_tmp, "**%s**", TR_CP1256("صادرکننده", "Transaction Successful"));
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_16_DOTS_HEIGHT);
		
		screen_show_string_on_center(0, s_tmp);
		
		timer_create_delay(1000);
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//traceNumber
			sprintf(tmp_value, "%d", transaction->trace_number);
			strcpy(s_tmp, TR_CP1256("ش پیگیری", "Trace No"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);
			screen_show_string_on_center(line, s_tmp);
			line++;
		}

		timer_create_delay(1000);
		//-----------------------------------------------------------------------------------------------------------------------------
		{//rrn
			n_spaces = 0;
			memset(tmp_value, 0, sizeof(tmp_value));
			memset(s_tmp, 0, sizeof(s_tmp));

			memcpy(tmp_value, transaction->reference_number, strlen(transaction->reference_number));
			strcpy(s_tmp, TR_CP1256("مرجع", "Reference"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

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
			memset(tmp_value, 0, sizeof(tmp_value));
			memset(s_tmp, 0, sizeof(s_tmp));

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));

			strcpy(sz_temp, *p ? p : "0");
			common_thousands_group(sz_temp, sz_thousands_number);
			strcpy(tmp_value, sz_thousands_number);
			strcpy(s_tmp, TR_CP1256("شماره مرجع", "Print Amount Rial"));
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");

			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		{//ask question
			//screen_color_setForeGroundColor(rgbColor_getColor(0xFF, RGB_COLOR_YELLOW));
			n_spaces = 0;
			memset(tmp_value, 0, sizeof(tmp_value));
			memset(s_tmp, 0, sizeof(s_tmp));

			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_24_DOTS_HEIGHT_BOLD));
			strcpy(tmp_value, TR_CP1256("(مغایرت)درز همکد", "(Mismatch)"));
			/* already CP1256 */
			strcpy(s_tmp, TR_CP1256("رسید تایید", "Confirm Receipt"));
			/* already CP1256 */
			n_yes = screen_arabic_font_get_string_width((unsigned char*)s_tmp);
			n_no = screen_arabic_font_get_string_width((unsigned char*)tmp_value);
			n_space = screen_arabic_font_get_string_width((unsigned char*)"\x20");
			while (n_yes + n_no + (n_spaces + 1) * n_space < n_width) {
				strcat(s_tmp, "\x20");
				n_spaces++;
			}
			strcat(s_tmp, tmp_value);

			screen_show_string_on_center(line, s_tmp);
			line++;
		}
		//-----------------------------------------------------------------------------------------------------------------------------
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT);
		//-----------------------------------------------------------------------------------------------------------------------------

	}
	break;
	}

}

void get_trans_type_to_print(Transaction *pTranInfo, char *output) {
	if (!output) return;
	output[0] = '\0';
	if (!pTranInfo) return;

	switch (pTranInfo->c_iso_msg_type) {
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSalewID:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoBillPayment:
	case isoBillPaymentInq:
		strncpy(output, TR_CP1256("شارژ", "Repscroll Selecttranskind Bill"), 63u);
		output[63] = '\0';
		break;
	case isoNormalCharge:
	case isoDirectCharge:
		strncpy(output, TR_CP1256("شماره موبایل", "Direct Charge Type"), 63u);
		output[63] = '\0';
		break;
	default:
		output[0] = '\0';
		break;
	}
}

static void reciept_demo_draw_key_value_line(int line, const char *label_pax_ps, const char *value_str, int max_width) {
	int w_label;
	int w_value;
	int w_space;
	int spaces = 0;
	char lineBuf[128] = { 0 };

	if (!label_pax_ps || !value_str) return;

	strncpy(lineBuf, label_pax_ps, sizeof(lineBuf) - 1u);
	lineBuf[sizeof(lineBuf) - 1u] = '\0';

	w_label = screen_arabic_font_get_string_width((unsigned char *)lineBuf);
	w_value = screen_arabic_font_get_string_width((unsigned char *)value_str);
	w_space = screen_arabic_font_get_string_width((unsigned char *)" ");

	while (w_space > 0 && (w_label + w_value + ((spaces + 1) * w_space) < max_width) && (strlen(lineBuf) + strlen(value_str) + 2u < sizeof(lineBuf))) {
		strcat(lineBuf, " ");
		spaces++;
	}
	if (strlen(lineBuf) + strlen(value_str) + 1u < sizeof(lineBuf)) {
		strcat(lineBuf, value_str);
	}
	screen_show_string_on_center(line, lineBuf);
}

void reciept_demo_show_transaction(Transaction *transaction) {
	char tmp_value[48] = { 0 };
	char sz_temp[32] = { 0 };
	char s_tmp[128] = { 0 };
	char sz_thousands_number[40] = { 0 };
	char trans_type[64] = { 0 };
	char label_buf[48] = { 0 };
	int n_width = 300;
	int n_height = 0;
	int line = 1;
	bool isColor = (screen_is_color() != 0);

	LOG_MARK(LOG_MOD_DEMO_RCPT);
	if (!transaction) return;

	screen_clear();

	if (isColor) {
		n_width = 300;
		bmp_draw_bg_image(0, 0, "icon_tran_ok.jpg");
		screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_WHITE));
	} else {
		ScrGetLcdSize(&n_width, &n_height);
		if (n_width <= 0) n_width = 128;
		font_select(FONT_TARGET_DISPLAY, font_special_device_model() ? FONT_SIZE_16 : FONT_SIZE_08);
	}

	get_trans_type_to_print(transaction, trans_type);

	if (trans_type[0] == '\0') {
		snprintf(s_tmp, sizeof(s_tmp), "**%s**", TR_CP1256("صادرکننده", "Transaction Successful"));
	} else {
		snprintf(s_tmp, sizeof(s_tmp), "*%s-%s*", TR_CP1256("صادرکننده", "Transaction Successful"), trans_type);
	}

	if (isColor) {
		font_select_raw(FONT_TARGET_DISPLAY, g_display_font_handle, FONT_SIZE_32_BOLD);
	}
	screen_show_string_on_center(0, s_tmp);

	if (isColor) {
		font_select_raw(FONT_TARGET_DISPLAY, g_display_font_handle, FONT_SIZE_24_BOLD);
	}

	/* 1) Terminal ID */
	snprintf(tmp_value, sizeof(tmp_value), "%s", transaction->terminalId);
	strcpy(label_buf, TR_CP1256("پایانه", "Terminal"));
	/* already CP1256 */
	reciept_demo_draw_key_value_line(line++, label_buf, tmp_value, n_width);

	/* 2) RRN (if available) */
	if (transaction->reference_number[0] != '\0') {
		snprintf(tmp_value, sizeof(tmp_value), "%s", transaction->reference_number);
		strcpy(label_buf, TR_CP1256("مرجع", "Reference"));
		/* already CP1256 */
		reciept_demo_draw_key_value_line(line++, label_buf, tmp_value, n_width);
	}

	/* 3) Amount */
	{
		const char *p = transaction->amount;
		while (*p == '0') {
			p++;
		}
		if (isColor) {
			font_select(FONT_TARGET_DISPLAY, font_special_device_model() ? FONT_SIZE_16 : FONT_SIZE_08);
		}
		strncpy(sz_temp, *p ? p : "0", sizeof(sz_temp) - 1u);
		sz_temp[sizeof(sz_temp) - 1u] = '\0';
		common_thousands_group(sz_temp, sz_thousands_number);
		snprintf(tmp_value, sizeof(tmp_value), "%s", sz_thousands_number);
		strncpy(label_buf, TR_CP1256("شماره مرجع", "Print Amount Rial"), sizeof(label_buf) - 1u);
		label_buf[sizeof(label_buf) - 1u] = '\0';
		reciept_demo_draw_key_value_line(line++, label_buf, tmp_value, n_width);
	}

	/* 4) Footer prompt */
	if (terminal_config_print_has_condition(transaction)) {
		if (isColor) {
			screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_BLACK));
			font_select(FONT_TARGET_DISPLAY, FONT_SIZE_12);
		}
		screen_show_string_on_center(line++, TR_CP1256("مبلغ کمتر از حد مجاز", "Get Receipt With Enter Key"));
	} else {
		if (isColor) {
			screen_color_set_fore_ground_color(rgb_color_get_color(0xFF, RGB_COLOR_YELLOW));
			font_select(FONT_TARGET_DISPLAY, FONT_SIZE_12);
		}
		screen_show_string_on_center(line++, TR_CP1256("دمای پرینتر بالا است.", "Demo Transaction Context"));
	}

	font_select_raw(FONT_TARGET_DISPLAY, g_display_font_handle, FONT_SIZE_08);
	LOG_MARK(LOG_MOD_DEMO_RCPT);
}

//===================================================================================================================================

