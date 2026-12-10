#include "hps/encoding/hps_hex.h"
#include "app/terminal.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "pal/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "protocol/monitor_ecd_bridge.h"

HPS_BUFFER_POOL_DEFINE(term_hex_pool, 512u, 4u)

bool terminal_connect_to_tms(void) {	
	LOG_DBG(LOG_MOD_TMS, "Go to Tms");
	int n_ret;
	while (true) {
		if ((n_ret = tms_remote_download()) == 0) {
			m_managementCenter.update_status = false;
			terminal_save_management();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("عملیات TMS انجام شد", "TMS operation completed"));
			pal_system_reboot();
		}
		else if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("عملیات TMS ناموفق بود", "TMS operation failed"), TR("دوباره تلاش کنید", "Try again"))) {
			break;
		}
	}
	return (0 == n_ret);
}
bool terminal_connect_to_tms_and_downloading_and_installing(void) {
	LOG_DBG(LOG_MOD_TMS, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.update_status));
	int32_t result = false;
	//uint8_t tryNumber = 3;
	uint8_t try_number = (terminal_config_configuration_server_get_today_try_count() > 0) ? terminal_config_configuration_server_get_today_try_count() : 0;
	LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
	//while (tryNumber--/*true*/) {
	while (try_number--/*true*/) {
		result = tms_download();
		LOG_DBG(LOG_MOD_TMS, "tms_download() result: %d", result);
		switch (result) {
		case TMS_RESULT_DOWNLOAD_SUCCESS:
			LOG_DBG(LOG_MOD_TMS, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.update_status));
			m_managementCenter.update_status = false;
			LOG_DBG(LOG_MOD_TMS, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.update_status));
			terminal_save_management();
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("عملیات TMS انجام شد", "TMS operation completed"));
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
			pal_system_reboot();
			break;

		case TMS_RESULT_USER_CANCELED:
			LOG_DBG(LOG_MOD_TMS, "Canceled by user for continuting, m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.update_status));
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
			try_number = 0;
			LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
			terminal_config_configuration_server_set_today_try_count(0);
			terminal_config_save_file();
			break;

		default:
			if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TR("عملیات TMS ناموفق بود", "TMS operation failed"), TR("دوباره تلاش کنید", "Try again"))) {
				LOG_MARK(LOG_MOD_TMS);
				LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
				try_number = 0;
				LOG_DBG(LOG_MOD_TMS, "tryNumber: %hhu", try_number);
				return result;
			}
			break;
		}
	}
	LOG_DBG(LOG_MOD_TMS, "tms_download() result: %d", result);
	LOG_DBG(LOG_MOD_TMS, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.update_status));
	return result;
}

char* pv_read_param(char* p, int index, char* buffer) {
	char *p1;
	char *p2;
	int i;

	p1 = p;

	for (i = 0; i < index; i++) {
		if ((p2 = strchr(p1, '\\')) == 0) {
			return 0;
		}
		p1 = p2 + 1;
	}

	if ((p2 = strchr(p1, '\\')) == 0) {
		strcpy(buffer, p1);
	}
	else {
		int len = (int)(p2 - p1);
		strncpy(buffer, p1, len);
		buffer[len] = '\0';
	}
	return buffer;
}
char* pv_read_param3(char* input_string, int index, char* output_string, char seprator_character) {
	char	*p1;
	char	*p2;
	int i;

	p1 = input_string;

	for (i = 0; i < index; i++) {
		if ((p2 = strchr(p1, seprator_character)) == 0) {
			return 0;
		}
		p1 = p2 + 1;
	}

	if ((p2 = strchr(p1, seprator_character)) == 0) {
		strcpy(output_string, p1);
	}
	else {
		int len = (int)(p2 - p1);
		strncpy(output_string, p1, len);
		output_string[len] = '\0';
	}


	return output_string;
}
char* pv_read_param4(char* input_string, int index, char* output_string, char* separatorString) {
	char* p1;
	char* p2;
	int i;

	p1 = input_string;

	for (i = 0; i < index; i++) {
		if ((p2 = strstr(p1, separatorString)) == NULL) {
			LOG_DBG(LOG_MOD_TERMINAL, "Separator not found");
			return NULL;
		}
		p1 = p2 + strlen(separatorString);
	}

	if ((p2 = strstr(p1, separatorString)) == NULL) {
		strcpy(output_string, p1);
	}
	else {
		int len = (int)(p2 - p1);
		strncpy(output_string, p1, len);
		output_string[len] = '\0';
	}

	return output_string;
}
bool pv_hex2bin(char* pHex, char* pBin) {
	int i;
	int len = strlen(pHex);
	char ch;

	for (i = 0; i < len; i++) {
		ch = -1;
		if ('0' <= pHex[i] && pHex[i] <= '9')
			ch = pHex[i] - '0';
		else if ('A' <= pHex[i] && pHex[i] <= 'F')
			ch = 10 + (pHex[i] - 'A');
		else if ('a' <= pHex[i] && pHex[i] <= 'f')
			ch = 10 + (pHex[i] - 'a');
		else
			return false;

		if (0 == (i % 2)) {
			pBin[i / 2] = ch * 16;
		}
		else {
			pBin[i / 2] += ch;
		}
	}
	return true;
}
char* pv_read_param2(char* p, char* buffer) {
	char* p1, *p2;

	if (!p)
		return 0;
	p1 = p;


	if ((p2 = strchr(p1, '|'))) {
		int len = (int)(p2 - p1);
		strncpy(buffer, p1, len);
		buffer[len] = '\0';
		return p2 + 1;
	}
	else {
		strcpy(buffer, p1);
		return 0;
	}
}


//=============================================================================================================
bool terminal_parse_additional_data(void) { return true; }
//=========================================================================================================================

void terminal_erase_all_services_and_transactions(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	transaction_set_ok_last_transaction();
	memset(&terminalConfig.options, 0, sizeof(terminalConfig.options));

	terminalConfig.merchant_password = 0;
	terminal_config_set_shift_printing_status(false); //print shift number on receipt
	terminal_config_set_key_beep_status(false);
	terminalConfig.sleep_status = true;
	terminalConfig.two_line_status = false;
	terminalConfig.receipt_sign_status = false;
	terminalConfig.receipt_sign_lines = 12;
	terminal_config_set_auto_change_connection_type_status(false);
	terminal_config_set_merchant_reciept_status(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
	terminal_config_set_customer_reciept_status(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);

	char minimum_amount_to_print[12 + 1] = { 0 };
	sprintf(minimum_amount_to_print, "%d", MINIMUM_AMOUNT_TO_PRINT);
	terminal_config_set_minimum_amount_for_print(minimum_amount_to_print);
	terminal_config_set_shift_status(false);
	//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
	//v2.2.30-PF990624
	terminalConfig.options.pinpad.pin_entry_mode = SETTING_OF_PINPAD_GET_PIN_1_FROM_PINPAD_IS_NOT_ACTIVE;
	terminalConfig.options.pinpad.magstripe_enabled = SETTING_OF_PINPAD_SWIPE_MAGNETIC_CARD_IS_ACTIVE;
	terminalConfig.options.pinpad.pin_entry_on_both_devices = SETTING_OF_PINPAD_GET_PIN_1_IS_NOT_ACTIVE_SIMULTANEOUS_ON_PINPAD_AND_POS;
	terminalConfig.transactionSetting.sending_confirmation_before_paper_recipt_status = false;

	switch (screen_is_color()) {
	case true:
		break;
	case false:
		terminalConfig.options.display.compact_mode = 0x01;
		break;
	}
	//=========================================================================================================
	memset(&terminalConfig.menu_status, 0, sizeof(terminalConfig.menu_status));
	//=========================================================================================================
	//terminalConfig_resetPosId();
	//=========================================================================================================
	//=========================================================================================================
	terminal_shifts_reset(false, terminal_config_get_main_terminal_id());
	if ((terminal_config_get_sub_length_business_id() > 0)) {
		int i;
		for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
			if (terminal_config_get_sub_terminal_id(i)) {
				terminal_shifts_reset(false, terminal_config_get_sub_terminal_id(i));
			}
		}
	}
	//=========================================================================================================
	{
		file_management_delete_file_by_name((char*)terminal_config_get_all_transactions_file_name(terminal_config_get_main_terminal_id()));
		int i;
		for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
			if (terminal_config_get_sub_terminal_id(i)) {
				file_management_delete_file_by_name((char*)terminal_config_get_all_transactions_file_name(terminal_config_get_sub_terminal_id(i)));
			}
		}
	}
	//=========================================================================================================
	{
		terminal_config_reset_main_terminal_id();
		terminal_config_reset_charge_terminal_id();
		int i;
		for (i = 0; i < terminal_config_get_total_sub_length_business_id(); i++) {
			terminal_config_reset_sub_terminal_id(i);
		}
	}
	//=========================================================================================================
	{
		////Is it true????
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_ISACO_LAST_TRANSACTION);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_ALL_FUEL_TRANSACTION);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_LAST_TRANSACTION);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_SECONDARY_PRINT);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_TEMPORARY_ALL_TRANSACTIONS);
		////fileManagement_deleteFileByName((char *)FILE_NAME_OF_MANAGEMENT_CENTER);
		//fileManagement_deleteFileByName((char *)FILE_NAME_OF_QR_LAST_TRANSACTION);
	}
	//=========================================================================================================
}
//=========================================================================================================================
bool merchant_do_management_check_terminal_change(bool* hasChangedMerchantId, bool* hasChangedTerminalId) {
	char* p;
	char* buffer;
	char tmp[192];
	int i;
	int n_cmd[2];
	char* pos_id;
	char main_terminal_id[8 + 1];
	*hasChangedMerchantId = false;
	*hasChangedTerminalId = false;

	buffer = m_managementCenter.response;



	if ((p = pv_read_param(buffer, 0, tmp)) == 0) {
		//free(posId);
		return false;
	}
	n_cmd[0] = atoi(p);
	if (0 == (p = pv_read_param(buffer, 1, tmp))) {
		n_cmd[1] = 99;
	}
	else {
		n_cmd[1] = atoi(p);
	}

	if (n_cmd[0] == n_cmd[1]) {
		n_cmd[1] = 99;
	}

	for (i = 0; i < 2; i++) {
		if (n_cmd[i] == 11) {

			if (0 == (p = pv_read_param(buffer, 12, tmp))) {
				//free(posId);
				return false;
			}
			if (strcmp(terminal_config_get_main_merchant_id(), p)) {
				*hasChangedMerchantId = true;
			}

			


			if (0 == (p = pv_read_param(buffer, 13, tmp))) {
				//free(posId);
				return false;
			}
			pos_id = pv_read_param2(p, main_terminal_id);

			if (strcmp(terminal_config_get_main_terminal_id(), main_terminal_id)) {
				*hasChangedTerminalId = true;
			}

			//if (posId) {
			//	communicationPort_usb_string_send("here 1", posId, "");
			//	if (strcmp(terminalConfig_getPosId(), posId) != 0) {
			//		*hasChangedTerminalId = true;
			//	}
			//}
			//else {
			//	char currentPosId[9 + 1];
			//	strcpy(currentPosId, terminalConfig_getPosId());
			//	communicationPort_usb_string_send("here 2", "", "");
			//	if (strlen(currentPosId) != 0) {
			//		communicationPort_usb_string_send("here 2.2", "", "");
			//		*hasChangedTerminalId = true;
			//	}
			//}

		}
	}

	//free(posId);
	return true;
}
bool merchant_do_management_adv_min_amt(unsigned char update_status) {
	switch (update_status)	{
	case 0x00:
	case 0x01:
		break;
	default:
		return true;
	}
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 1, updateStatus: %d", (int)(update_status));
	char* p;
	char* buffer;
	char tmp[192];
	int i;
	int n_cmd[2];
	int tmp_min_amount[30 + 1];

	buffer = m_managementCenter.response;
	//DEBUG(buffer);
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 2, m_managementCenter.response: %s", (const char*)(m_managementCenter.response));

	if (0 == (p = pv_read_param(buffer, 0, tmp))) {
		return false;
	}
	n_cmd[0] = atoi(p);
	LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 3, p: %s", (const char*)(p));
	if (0 == (p = pv_read_param(buffer, 1, tmp))) {
		LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 4, p: %s", (const char*)(p));
		n_cmd[1] = 99;
	}
	else {
		n_cmd[1] = atoi(p);
		LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 5, p: %s", (const char*)(p));
	}

	if (n_cmd[0] == n_cmd[1]) {
		n_cmd[1] = 99;
	}

	
	
	for (i = 0; i < 2; i++) {
		if (n_cmd[i] == 11) { //temp
			if (0 == (p = pv_read_param(buffer, 34, tmp))) {  //34
				LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 6, p: %s", (const char*)(p));
				return false;
			}
			strcpy(m_managementCenter.advertising_text, p);
			strcpy(terminalConfig.advertising_text, p);

			{//parsing Adv to get MinAmount
				pv_read_param3(p, 4, tmp_min_amount, '|');
				font_str_to_pax_ps(tmp_min_amount, -1, true);
				strcpy(m_managementCenter.tmp_min_amount, tmp_min_amount);
			}

			LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 7, p: %s", (const char*)(p));
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 8, m_managementCenter.advertisingText: %s", (const char*)(m_managementCenter.advertising_text));
			LOG_DBG(LOG_MOD_TERMINAL, "merchant_doManagement_Adv_MinAmt() 8, terminalConfig.advertisingText: %s", (const char*)(terminalConfig.advertising_text));
		}
	}
	return true;
}
void ascii_to_hex(const char* input, char* hexstring) {
	size_t input_length = strlen(input);
	size_t i = 0;
	char* hex_string = (char*)term_hex_pool_malloc(sizeof(char) * (input_length * 2 + 1));
	if (hex_string == NULL) {
		printf("Memory allocation failed.\n");
		return NULL;
	}

	for (i ; i < input_length; i++) {
		sprintf(hex_string + (i * 2), "%02X", (unsigned int)input[i]);
	}
	hex_string[input_length * 2] = '\0';
	(void)term_hex_pool_free_ptr(hex_string);

	//return hexString;
}



bool merchant_do_management(bool* pbMerchantChanged, bool pb_force_update_term_id) {//terminal_getBusinessIdFromManagement
	LOG_DBG(LOG_MOD_MGMT, "pbMerchantChanged: %s", string_boolalpha(*pbMerchantChanged));
	LOG_DBG(LOG_MOD_MGMT, "pbForceUpdateTermId: %s", string_boolalpha(pb_force_update_term_id));
	char* p;
	char buffer[512];
	char tmp[256];
	char sz_date_time[16];
	int index = 0;
	int i;
	int n_cmd[2] = { 0 };
	bool changed = false;
	//=====================================================================================================================
	//Today on 1400/07/14, this field must not be recieved from Switch, because of this field is for user and must be
	//recieved from user, only saving place is in merchant struct. If terminal has no config, this field get garbage value
	//and for 1st time show garbage, therefore it must be set to 0 here.
	//=====================================================================================================================
	if (*pbMerchantChanged) {
		changed = true; //not currently used
		*pbMerchantChanged = false;
		LOG_MARK(LOG_MOD_MGMT);
	}
	//*pbMerchantChanged = 0x00; 
	strcpy(buffer, m_managementCenter.response);
	//==================================================================================================================
	if ((p = pv_read_param(buffer, 0, tmp)) == 0) {
		LOG_MARK(LOG_MOD_MGMT);
		return false;
	}
	//==================================================================================================================
	n_cmd[0] = atoi(p);
	//==================================================================================================================
	if ((p = pv_read_param(buffer, 1, tmp)) == 0) {
		LOG_MARK(LOG_MOD_MGMT);
		n_cmd[1] = 99;
	}
	else {
		LOG_MARK(LOG_MOD_MGMT);
		n_cmd[1] = atoi(p);
	}
	//==================================================================================================================
	if (n_cmd[0] == n_cmd[1]) {
		LOG_MARK(LOG_MOD_MGMT);
		n_cmd[1] = 99;
	}
	//==================================================================================================================
	if ((p = pv_read_param(buffer, 2, tmp)) == 0) {
		LOG_MARK(LOG_MOD_MGMT);
		return false;
	}
	else {
		LOG_MARK(LOG_MOD_MGMT);
		strcpy(sz_date_time, tmp);
	}
	//==================================================================================================================
	if ((p = pv_read_param(buffer, 3, tmp)) == 0) {
		LOG_MARK(LOG_MOD_MGMT);
		return false;
	}
	else {
		DateTime dt;
		char t[5];

		strcat(sz_date_time, tmp);

		memset(t, 0, 5);
		strncpy(t, sz_date_time + 0, 4);
		dt.year = atoi(t);
		memset(t, 0, 5);
		strncpy(t, sz_date_time + 4, 2);
		dt.month = atoi(t);
		strncpy(t, sz_date_time + 6, 2);
		dt.day = atoi(t);
		strncpy(t, sz_date_time + 8, 2);
		dt.hour = atoi(t);
		strncpy(t, sz_date_time + 10, 2);
		dt.minutes = atoi(t);
		strncpy(t, sz_date_time + 12, 2);
		dt.seconds = atoi(t);
		terminal_set_date_time(&dt);
	}
	//==================================================================================================================
	index = 4;
	LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
	//==================================================================================================================
	for (i = 0; i < 2; i++) {
		//==============================================================================================================
		if (n_cmd[i] == 11) {
			//----------------------------------------------------------------------------------------------------------
			int c_merchants = 0;
			char main_terminal_id[8 + 1] = { 0 };
			char* pos_id;
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (((cMerchants = atoi(p)) > 1)) {
			//	terminalConfig_setSubLengthBusinessId(cMerchants - 1);
			//}



			c_merchants = atoi(p);
			terminal_config_set_sub_length_business_id(c_merchants - 1);
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "cMerchants: %d", c_merchants);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig_getSubLengthBusinessId(): %d", terminal_config_get_sub_length_business_id());
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			if (strcmp(terminal_config_get_main_merchant_id(), p) != 0) {
				LOG_MARK(LOG_MOD_MGMT);
				changed = true;
			}
			if (pb_force_update_term_id) {
				LOG_MARK(LOG_MOD_MGMT);
				if (changed) {
					LOG_MARK(LOG_MOD_MGMT);
					terminal_erase_all_services_and_transactions();
					*pbMerchantChanged = true;
				}
				LOG_MARK(LOG_MOD_MGMT);
				changed = false;
				terminal_config_set_main_merchant_id(p);
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.id: %s", p);
#ifdef _CFG_TST
			strcpy(terminalConfig.merchant1Id, "000000000000");
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			pos_id = pv_read_param2(p, main_terminal_id);
			LOG_MARK(LOG_MOD_MGMT);
			if (pos_id) {
				LOG_MARK(LOG_MOD_MGMT);
				if (strcmp(terminal_config_get_pos_id(), pos_id) != 0) {
					LOG_MARK(LOG_MOD_MGMT);
					terminal_config_set_pos_id(pos_id);
				}
			}
			else {
				LOG_MARK(LOG_MOD_MGMT);
				terminal_config_reset_pos_id();
			}
			if (strcmp(terminal_config_get_main_terminal_id(), main_terminal_id) != 0) {
				LOG_MARK(LOG_MOD_MGMT);
				changed = true;
			}
			if (pb_force_update_term_id) {
				LOG_MARK(LOG_MOD_MGMT);
				if (changed) {
					LOG_MARK(LOG_MOD_MGMT);
					terminal_erase_all_services_and_transactions();
					*pbMerchantChanged = true;
					LOG_MARK(LOG_MOD_MGMT);
				}
				LOG_MARK(LOG_MOD_MGMT);
				changed = false;
				terminal_config_set_main_terminal_id(main_terminal_id);
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.terminalId: %s", p);

#ifdef _CFG_TST
			strcpy(terminalConfig.terminal1Id, "00000000");
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (pbForceUpdateTermId) {			
			terminal_config_reset_main_merchant_name();
			terminal_config_set_main_merchant_name(p);
			//}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.name: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			if (pb_force_update_term_id) {
				LOG_MARK(LOG_MOD_MGMT);
				terminal_config_reset_main_merchant_address();
				terminal_config_set_main_merchant_address(p);
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.address: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminal_config_reset_main_merchant_phone_number();
			terminal_config_set_main_merchant_phone_number(p);
			//}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.phoneNumber: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			if (pb_force_update_term_id) {
				LOG_MARK(LOG_MOD_MGMT);
				terminal_config_reset_main_merchant_postal_code();
				terminal_config_set_main_merchant_postal_code(p);
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.main.merchant.postalCode: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_read_param(buffer, index++, tmp))) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminal_config_set_charge_merchant_id(p);
			//}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.charge.merchant.id: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_read_param(buffer, index++, tmp))) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			//if (pbForceUpdateTermId) {
			terminal_config_set_charge_terminal_id(p);
			//}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			LOG_DBG(LOG_MOD_MGMT, "terminalConfig.businessId.charge.terminalId: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_read_param(buffer, index++, tmp))) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
				LOG_MARK(LOG_MOD_MGMT);
				strcpy(terminalConfig.netSetting.gprs.host_ip, p);
#ifdef _CFG_TST
				//strcpy(terminalConfig.gprs.hostIP, "212.80.31.132");
				//terminalConfig.sslStatus = 0x00;
#endif
				//terminalConfig.sslStatus = 0x01;



				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.gprs.hostIp: %s", p);
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
				strcpy(terminalConfig.netSetting.wifi.local_ip, p);
				//terminalConfig.sslStatus = 0x01;
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.wifi.localIP: %s", p);
			}
			else {
				LOG_MARK(LOG_MOD_MGMT);
				strcpy(terminalConfig.netSetting.lan.host_ip, p);
#ifdef _CFG_TST
				strcpy(terminalConfig.netSetting.lan.host_ip, "212.80.31.132");
				terminalConfig.ssl_status = 0x00;
#endif
				//strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
				//terminalConfig.sslStatus = 0x01;

				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.lan.hostIP: %s", p);
			}
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS || terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig.netSetting.gprs.host_port = (unsigned short)atoi(p);
#ifdef _CFG_TST
				//terminalConfig.gprs.hostPort = 8020;
#endif
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);


			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig.netSetting.wifi.localPort = (unsigned short)atoi(p);
			}
			else {
				LOG_MARK(LOG_MOD_MGMT);
				terminalConfig.netSetting.lan.host_port = (unsigned short)atoi(p);
#ifdef _CFG_TST
				terminalConfig.netSetting.lan.host_port = 8020;
#endif
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			}
			//----------------------------------------------------------------------------------------------------------
			if (0 == (p = pv_read_param(buffer, index++, tmp))) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			strcpy(terminalConfig.netSetting.hdlc.telephone_number1, p);
#ifdef _CFG_TST
			strcpy(terminalConfig.netSetting.hdlc.telephone_number1, "81094000");
#endif
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			strcpy(terminalConfig.netSetting.hdlc.telephone_number2, p);
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			//----------------------------------------------------------------------------------------------------------
			//change for updating managment
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else {
				char tmp_ver[256] = { 0 };
				p = pv_read_param2(p, tmp_ver);
				LOG_DBG(LOG_MOD_MGMT, "app apn: %s, switch apn: %s", VERSION_APN, tmp_ver);
				if (strcmp(VERSION_APN, tmp_ver) != 0) {// Version
					LOG_MARK(LOG_MOD_MGMT);
					m_managementCenter.update_status = true;
					*terminalConfig.config_update_date_time = '\0';// Update immediately
					terminal_config_configuration_server_set_today_try_count(3);
					DateTime dt = { 0 };
					terminal_config_tms_server_set_last_connecting_date_time(&dt);
					terminal_config_tms_server_set_today_try_count(3);
					LOG_DBG(LOG_MOD_MGMT, "Need to be update");
				}
				else {
					LOG_MARK(LOG_MOD_MGMT);
					m_managementCenter.update_status = false;
					*terminalConfig.config_update_date_time = '\0';
					//strncpy(terminalConfig.configUpdateDateTime, szDateTime + 2, sizeof(terminalConfig.configUpdateDateTime) - 1);
					LOG_DBG(LOG_MOD_MGMT, "No need to be update");
				}
				LOG_DBG(LOG_MOD_MGMT, "m_managementCenter.updateStatus: %s", string_boolalpha(m_managementCenter.update_status));
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.configUpdateDateTime: %s", terminalConfig.config_update_date_time);
				//----------------------------------------------------------------------------------------------------------
				//change for nikookari managment
				LOG_MARK(LOG_MOD_MGMT);
				LOG_MARK(LOG_MOD_MGMT);
			}
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			if (p) {
				char tmp_ver[128] = { 0 };
				p = pv_read_param2(p, tmp_ver);
				const size_t tpdu_capacity = sizeof(terminalConfig.transactionSetting.tpdu.sale_and_balance);
				if (tmp_ver[0] != '\0' &&
				    (strlen(tmp_ver) != tpdu_capacity * 2u ||
				     hps_hex_decode(tmp_ver, tpdu_capacity * 2u, (uint8_t *)terminalConfig.transactionSetting.tpdu.sale_and_balance, tpdu_capacity) != HPS_OK))
					return false;
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.saleAndBalance: %s", tmp_ver);
			}
			if (p) {
				char tmp_ver[128] = { 0 };
				p = pv_read_param2(p, tmp_ver);
				const size_t tpdu_capacity = sizeof(terminalConfig.transactionSetting.tpdu.vas);
				if (tmp_ver[0] != '\0' &&
				    (strlen(tmp_ver) != tpdu_capacity * 2u ||
				     hps_hex_decode(tmp_ver, tpdu_capacity * 2u, (uint8_t *)terminalConfig.transactionSetting.tpdu.vas, tpdu_capacity) != HPS_OK))
					return false;
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.vas: %s", tmp_ver);
			}
			if (p) {
				char tmp_ver[64] = { 0 };
				p = pv_read_param2(p, tmp_ver);
				const size_t tpdu_capacity = sizeof(terminalConfig.transactionSetting.tpdu.bill_payment);
				if (tmp_ver[0] != '\0' &&
				    (strlen(tmp_ver) != tpdu_capacity * 2u ||
				     hps_hex_decode(tmp_ver, tpdu_capacity * 2u, (uint8_t *)terminalConfig.transactionSetting.tpdu.bill_payment, tpdu_capacity) != HPS_OK))
					return false;
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.billPayment: %s", tmp_ver);
			}
#ifdef _CFG_TST
			memcpy(terminalConfig.tpduForSaleAndBalance, "\x60\x00\x19\x00\x01", 5);
#endif
			//----------------------------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
			if (p) {
				char tmp_ver[64] = { 0 };
				p = pv_read_param2(p, tmp_ver);
				const size_t tpdu_capacity = sizeof(terminalConfig.transactionSetting.tpdu.charge);
				if (tmp_ver[0] != '\0' &&
				    (strlen(tmp_ver) != tpdu_capacity * 2u ||
				     hps_hex_decode(tmp_ver, tpdu_capacity * 2u, (uint8_t *)terminalConfig.transactionSetting.tpdu.charge, tpdu_capacity) != HPS_OK))
					return false;
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.charge: %s", tmp_ver);
			}
			if (p) {
				char tmp_ver[64] = { 0 };
				p = pv_read_param2(p, tmp_ver);
				const size_t tpdu_capacity = sizeof(terminalConfig.transactionSetting.tpdu.topup);
				if (tmp_ver[0] != '\0' &&
				    (strlen(tmp_ver) != tpdu_capacity * 2u ||
				     hps_hex_decode(tmp_ver, tpdu_capacity * 2u, (uint8_t *)terminalConfig.transactionSetting.tpdu.topup, tpdu_capacity) != HPS_OK))
					return false;
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.tpdu.topup: %s", tmp_ver);
			}
			//---------------------------------------------------------------------------------------
#ifdef _CFG_TST
			memcpy(terminalConfig.tpduForCharge, "\x60\x00\x19\x00\x01", 5);
#endif
			//---------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else {
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				int lc = 0;
				while (lc < (int)strlen(tmp)) {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.menu_status[lc] = ((tmp[lc] == '1') ? 1 : 0);
					lc++;
					LOG_DBG(LOG_MOD_TERMINAL, "MenuPrivilege[%d]:%c, ", (int)(lc), (char)(tmp[lc]));
					//communicationPort_usb_integerArray_sendElementAsDecimal("MenuPrivilege[", lc, "]:", tmp[lc], ", ");
				}
				if (tmp[0] == '2') {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.options.sales.purchase_mode = TERMINAL_PURCHASE_WITH_TIP;
				}
				else if (tmp[0] == '3') {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.options.sales.purchase_mode = TERMINAL_PURCHASE_UP50;
				}
				else if (tmp[0] == '4') {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.options.sales.purchase_mode = TERMINAL_PURCHASE_FIXED_AMOUNT;
				}
				else {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.options.sales.purchase_mode = TERMINAL_PURCHASE_STANDARD;
				}
				if (tmp[4] == '2') {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.options.sales.purchase_id_is_national_id = 0x01;
				}
				else {
					LOG_MARK(LOG_MOD_MGMT);
					terminalConfig.options.sales.purchase_id_is_national_id = 0x00;
				}
			}
			LOG_DBG(LOG_MOD_MGMT, "menuStatus: %s", p);
			//----------------------------------------------------------------------------------------------------------
			if (n_cmd[0] != 11) {
				LOG_MARK(LOG_MOD_MGMT);
				if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				else if (deviceModel == DEVICE_MODEL_S80_COLOR || deviceModel == DEVICE_MODEL_S80_MONO || deviceModel == DEVICE_MODEL_S58_COLOR || deviceModel == DEVICE_MODEL_S58_MONO) {
					LOG_MARK(LOG_MOD_MGMT);
					if (pb_force_update_term_id) {
						switch (atoi(p)) {
						case 0://0 from Switch means GPRS
							//terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);//for these device if gprs connection set, ti will be crashed
							terminal_config_set_connection_type(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						case 1://1 from Switch means HDLC
							terminal_config_set_connection_type(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						case 2://2 from Switch means LAN
							terminal_config_set_connection_type(CONNECTION_TYPE_LAN);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						default:
							terminal_config_set_connection_type(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						}
					}
				}
				else if (deviceModel == DEVICE_MODEL_S80_COLOR_GPRS || deviceModel == DEVICE_MODEL_S80_MONO_GPRS) {
					if (pb_force_update_term_id) {
						switch (atoi(p)) {
						case 0://0 from Switch means GPRS
							terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						case 1://1 from Switch means HDLC
							terminal_config_set_connection_type(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						case 2://2 from Switch means LAN
							terminal_config_set_connection_type(CONNECTION_TYPE_LAN);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						default:
							terminal_config_set_connection_type(CONNECTION_TYPE_HDLC);
							LOG_MARK(LOG_MOD_MGMT);
							break;
						}
					}
				}
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "connectionType from switch: %s", p);
				//------------------------------------------------------------------------------------
				if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				else {
					LOG_MARK(LOG_MOD_MGMT);
					terminal_config_set_ssl_status((strcmp(p, "0") != 0));
				}
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "sslStatus: %s", p);
				//------------------------------------------------------------------------------------
				if (0 == (p = pv_read_param(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				else {
					bool bDHCP = (strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") == 0);
					if (strcmp(p, "0") != 0) {
						LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
						LOG_DBG(LOG_MOD_MGMT, "p: %s", p);
						if (!bDHCP) {
							strcpy(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255");
							DhcpStart();
							LOG_MARK(LOG_MOD_MGMT);
						}
						index += 3;
					}
					else {
						if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
							LOG_MARK(LOG_MOD_MGMT);
							return false;
						}
						else {
							LOG_MARK(LOG_MOD_MGMT);
							strcpy(terminalConfig.netSetting.lan.local_ip, p);
						}
						LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
						LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.lan.localIP: %s", p);
						//----------------------------------------------------------------------------
						if (0 == (p = pv_read_param(buffer, index++, tmp))) {
							LOG_MARK(LOG_MOD_MGMT);
							return false;
						}
						else {
							LOG_MARK(LOG_MOD_MGMT);
							strcpy(terminalConfig.netSetting.lan.broadcast_ip_address, p);
						}
						LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
						LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.lan.broadcastIpAddress: %s", p);
						//----------------------------------------------------------------------------
						if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
							LOG_MARK(LOG_MOD_MGMT);
							return false;
						}
						else {
							LOG_MARK(LOG_MOD_MGMT);
							strcpy(terminalConfig.netSetting.lan.sub_network_mask, p);
						}

						if (bDHCP) {
							LOG_MARK(LOG_MOD_MGMT);
							DhcpStop();
						}
						LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
						LOG_DBG(LOG_MOD_MGMT, "terminalConfig.netSetting.lan.subNetworkMask: %s", p);
					}
				}
				//------------------------------------------------------------------------------------
				if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.advertising_text, p);
				strcpy(terminalConfig.advertising_text, p);
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "m_managementCenter.advertisingText: %s", m_managementCenter.advertising_text);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.advertisingText: %s", terminalConfig.advertising_text);
				LOG_DBG(LOG_MOD_MGMT, "p: %s", p);
			}
			//----------------------------------------------------------------------------------------
			if ((p = pv_read_param(buffer, index++, tmp)) == 0) {
				LOG_MARK(LOG_MOD_MGMT);
				return false;
			}
			else {
				strcpy(terminalConfig.additional_data, p);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.additionalData: %s", terminalConfig.additional_data);
				if (terminal_parse_additional_data() == false) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				LOG_DBG(LOG_MOD_MGMT, "index: %d", index);
				LOG_DBG(LOG_MOD_MGMT, "terminalConfig.additionalData: %s", p);
			}
			//----------------------------------------------------------------------------------------------------------
			LOG_MARK(LOG_MOD_MGMT);
			terminal_save_management();
			LOG_MARK(LOG_MOD_MGMT);
			//----------------------------------------------------------------------------------------------------------			
		}
		//============================================================================================
		else if (n_cmd[i] == 12) {
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				LOG_MARK(LOG_MOD_MGMT);
				index += 2;
				if (0 == (p = pv_read_param(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tms_telephone, p);

				if (0 == (p = pv_read_param(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tms_ip, p);

				if (0 == (p = pv_read_param(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				m_managementCenter.tms_port = atoi(p);

				if (0 == (p = pv_read_param(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tms_username, p);

				if (0 == (p = pv_read_param(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tms_password, p);
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS
				||
				terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI
				||
				terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				if (0 == (p = pv_read_param(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				strcpy(m_managementCenter.tms_ip, p);

				if (0 == (p = pv_read_param(buffer, index++, tmp))) {
					LOG_MARK(LOG_MOD_MGMT);
					return false;
				}
				m_managementCenter.tms_port = atoi(p);
				index += 5;
			}
		}
		else if (n_cmd[i] == 13) {
			LOG_MARK(LOG_MOD_MGMT);
		}
	}
	return true;
}
void management_center_initialize() {
	unsigned char connection = terminal_config_get_connection_type();
	const char *host = terminalConfig.netSetting.gprs.host_ip;
	unsigned short port = terminalConfig.netSetting.gprs.host_port;
	const char *telephone = terminalConfig.netSetting.hdlc.telephone_number1;

	if (connection == CONNECTION_TYPE_LAN) {
		host = terminalConfig.netSetting.lan.host_ip;
		port = terminalConfig.netSetting.lan.host_port;
	}
	strcpy(m_managementCenter.transaction_ip, host[0] ? host : SERVER_IP_CSTR);
	sprintf(m_managementCenter.transaction_port, "%u", (unsigned)(port ? port : SERVER_PORT_U16));
	snprintf(m_managementCenter.transaction_telephone, sizeof(m_managementCenter.transaction_telephone),
	         "%.*s", (int)(sizeof(m_managementCenter.transaction_telephone) - 1u),
	         telephone[0] ? telephone : "81094000");
	memcpy(m_managementCenter.tpdu, "\x60\x08\x00\x00\x01", 5);
}
bool terminal_minimum_amount_for_print_change(unsigned char update_status) {
	char default_min_amount[12 + 1] = { 0 };
	char tmp[12 + 1] = { 0 };
	switch (update_status) {
	case 0x00:
	case 0x01:
		break;
	default:
		return false;
	}

	if (terminalConfig.advertising_text) {

		if (strlen(m_managementCenter.tmp_min_amount) == 0 || strcmp(m_managementCenter.tmp_min_amount, "0") == 0 || atoi(m_managementCenter.tmp_min_amount) < 1) {
	        sprintf(default_min_amount, "%d", MINIMUM_AMOUNT_TO_PRINT);
			//communicationPort_usb_string_send("terminal_minimumAmountForPrint_change() 1: ", defaultMinAmount, "");
			terminal_config_set_minimum_amount_for_print(default_min_amount);
			return false;
		}

		else {
			//communicationPort_usb_string_send("terminal_minimumAmountForPrint_change() 2: ", m_managementCenter.tmpMinAmount, "");
			terminal_config_set_minimum_amount_for_print(m_managementCenter.tmp_min_amount);
			return true;
		}
	}
	else {
		return false;
	}

}
static bool terminal_exchange_management(Transaction *transaction, unsigned function_code, const char *stage) {
	const char *error;
	const char *failure_phase;

	LOG_INFO(LOG_MOD_TERM_CHG, "0800 connecting: function=%u stan=%d", function_code, transaction->trace_number);

	if (!net_connect()) {
		transaction->communication_error = COMM_ERR_NOSERVER;
		error = TR("اتصال به سرور برقرار نشد", "Could not connect to server");
		failure_phase = "connect";
	} else {
		LOG_INFO(LOG_MOD_TERM_CHG, "0800 transport connected: function=%u stan=%d; starting message exchange",
		         function_code, transaction->trace_number);
		if (net_send(transaction)) {
			if (transaction->actionCode == 0) {
				LOG_INFO(LOG_MOD_TERM_CHG, "0800 response accepted: function=%u stan=%d response_code=%02d",
				         function_code, transaction->trace_number, transaction->actionCode);
				return true;
			}
			failure_phase = "response";
			error = TR("درخواست توسط سرور رد شد", "Server rejected the request");
		} else {
			failure_phase = "exchange";
			if (transaction->communication_error == COMM_ERR_RECEIVETIMEOUT) {
				failure_phase = "receive_timeout";
				error = TR("مهلت دریافت پاسخ تمام شد", "Server response timed out");
			} else {
				error = TR("تبادل پیام با سرور ناموفق بود", "Server message exchange failed");
			}
		}
	}

	LOG_ERR(LOG_MOD_TERM_CHG, "0800 stopped: function=%u stan=%d stage=%s comm_error=%d response_code=%d",
	        function_code, transaction->trace_number, failure_phase,
	        (int)transaction->communication_error, transaction->actionCode);
	(void)failure_phase;
	(void)function_code;
	net_disconnect();
	_netConnect2Management = 0;
	net_post_disconnect();
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, stage, error);
	return false;
}

int terminal_connect_to_management(unsigned char updating_mode, bool b_do_print) {
	Transaction trInfo;
	Transaction trKeys;
	(void)updating_mode;
	(void)b_do_print;

	memset(&trInfo, 0, sizeof(trInfo));
	memset(&trKeys, 0, sizeof(trKeys));

	m_force_disconnect = true;
	management_center_initialize();
	_netConnect2Management = 1;

	if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
		LOG_INFO(LOG_MOD_TERM_CHG, "Terminal configuration started: network=dialup");
	} else {
		LOG_INFO(LOG_MOD_TERM_CHG, "Terminal configuration started: network=%s transport=%s endpoint=%s:%s",
		         net_connection_type_name(terminal_config_get_connection_type()),
		         terminal_config_get_ssl_status() ? "tls" : "tcp",
		         m_managementCenter.transaction_ip, m_managementCenter.transaction_port);
	}
	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("آماده سازی اتصال شبکه", "Preparing network connection"));
	if (!net_preconnect(false)) {
		LOG_ERR(LOG_MOD_TERM_CHG, "0800 stopped: function=995 stage=network_prepare network=%s",
		        net_connection_type_name(terminal_config_get_connection_type()));
		_netConnect2Management = 0;
		net_post_disconnect();
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("شبکه آماده اتصال نیست", "Network is not ready"));
		return false;
	}

	/* Step 1: 0800 Get Terminal Info (Func 995, MAC with TestKey 1C1C...1C) */
	trInfo.c_iso_msg_type = isoManagement;
	trInfo.process_code = ECD_MGMT_PROC_GET_INFO;
	trInfo.actionCode  = -1;
	trInfo.trace_number = ++terminalConfig.transactionSetting.current_trace_number;
	terminal_get_date_time(&trInfo.gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&trInfo.solarDateTime, &trInfo.gregorianDateTime);

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("دریافت اطلاعات پایانه", "Get terminal information"));
	if (!terminal_exchange_management(&trInfo, 995u, TR("دریافت اطلاعات پایانه", "Get terminal information"))) {
		return false;
	}
	net_disconnect();

	if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC && !net_preconnect(false)) {
		LOG_ERR(LOG_MOD_TERM_CHG, "0800 stopped: function=996 stage=network_prepare network=dialup");
		_netConnect2Management = 0;
		net_post_disconnect();
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("دریافت کلیدهای پایانه", "Get terminal keys"),
		               TR("تماس با مرکز برقرار نشد", "Could not dial the server"));
		return false;
	}

	/* Step 2: 0800 Get Terminal Keys (Func 996, MAC with TestKey 1C1C...1C, 3DES decrypt tags 45/46/47) */
	trKeys.c_iso_msg_type = isoManagement;
	trKeys.process_code = ECD_MGMT_PROC_GET_KEYS;
	trKeys.actionCode  = -1;
	trKeys.trace_number = ++terminalConfig.transactionSetting.current_trace_number;
	strncpy(trKeys.terminalId, trInfo.terminalId, sizeof(trKeys.terminalId) - 1);
	terminal_get_date_time(&trKeys.gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&trKeys.solarDateTime, &trKeys.gregorianDateTime);

	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 1, TR("دریافت کلیدهای پایانه", "Get terminal keys"));
	if (!terminal_exchange_management(&trKeys, 996u, TR("دریافت کلیدهای پایانه", "Get terminal keys"))) {
		return false;
	}

	net_disconnect();
	_netConnect2Management = 0;
	net_post_disconnect();
	if (!terminal_config_save_file()) {
		LOG_ERR(LOG_MOD_TERM_CHG, "Terminal configuration stopped: stage=save_settings");
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("ذخیره تنظیمات انجام نشد", "Could not save settings"));
		return false;
	}
	LOG_INFO(LOG_MOD_TERM_CHG, "Terminal configuration complete: responses accepted for 995 and 996; settings saved");
	show_message_box(TR("راه اندازی پایانه انجام شد", "Terminal setup complete"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_ANY_KEY);
	return true;
}

bool terminal_load_management(void) {
	file_management* fileManagement = (file_management*)NULL;
	bool b_read = false;
	fileManagement = file_management_open_file(FILE_NAME_OF_MANAGEMENT_CENTER);
	if (fileManagement != NULL) {
		if (file_management_read_from_file(fileManagement, &m_managementCenter, sizeof(m_managementCenter)) == sizeof(m_managementCenter)) {
			LOG_DBG(LOG_MOD_CONFIG, "file %s read successfully", FILE_NAME_OF_MANAGEMENT_CENTER);
			b_read = true;
		}
		file_management_close_file(fileManagement);
	}

	if (b_read == false) {
		memset(&m_managementCenter, 0, sizeof(m_managementCenter));
	}
	return b_read;
}

void terminal_save_management(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	file_management* fileManagement = (file_management*)NULL;

	file_management_delete_file_by_name(FILE_NAME_OF_MANAGEMENT_CENTER);
	if ((fileManagement = file_management_create_file(FILE_NAME_OF_MANAGEMENT_CENTER)) != NULL) {
		LOG_MARK(LOG_MOD_TERMINAL);
		file_management_write_in_file(fileManagement, &m_managementCenter, sizeof(m_managementCenter));
		file_management_close_file(fileManagement);
	}
	LOG_MARK(LOG_MOD_TERMINAL);
}
void merchant_reset_app_all(void) {
	transaction_set_ok_last_transaction();
	m_force_disconnect = true;
	ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TR("تراکنش موفق", "Transaction successful"));
}
void merchant_print_cnn_settings(void) {
	char sz_buffer[1000 + 1];
	char tmp[10] = { 0 };
	char tmp_baudrate[10] = { 0 };
	DEBUGDWORD(terminal_config_get_connection_type());

	switch (deviceModel) {
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		char sz_subnet[17];
		char sz_gateway[17];
		char sz_local_ip[17];

		bool bDHCP = strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") == 0;
		if (bDHCP) {
			EthGet(sz_local_ip, sz_subnet, sz_gateway, 0, 0);
		}
		//=========================================================================================
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
			strcpy(tmp, "Dial");
		}
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
			strcpy(tmp, "LAN");
		}
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			strcpy(tmp, "GPRS");
		}
		else {
			strcpy(tmp, "UNKHOWN!");
		}

		switch (terminalConfig.netSetting.hdlc.baudrate) {
		case 0:
			strcpy(tmp_baudrate, "1200");
			break;
		case 1:
			strcpy(tmp_baudrate, "2400");
			break;
		case 2:
			strcpy(tmp_baudrate, "9600");
			break;
		default:
			strcpy(tmp_baudrate, "UNKHOWN");
			break;

		}
		//sprintf(szBuffer,
		//	"Dial Settings\n			\
		//	Tel Number 1: %s\n			\
		//	Tel Number 2: %s\n			\
		//	Centre Code: %s\n			\
		//	Baudrate: %s\n				\
		//								\
		//	GPRS Settings\n				\
		//	Host IP: %s\n				\
		//	Host Port: %d\n				\
		//	SSL: %s\n					\
		//	APN: %s\n					\
		//								\
		//	Active Connection: %s \n\n\n",
		//	//======================================================================================================
		//	terminalConfig.hdlc.telephoneNumber1,
		//	terminalConfig.hdlc.telephoneNumber2,
		//	m_managementCenter.managementCode,
		//	tmp_baudrate,
		//	//======================================================================================================
		//	terminalConfig.gprs.hostIP,
		//	terminalConfig.gprs.hostPort,
		//	terminalConfig.sslStatus ? "Yes" : "No",
		//	terminalConfig.gprs.apn,
		//	//======================================================================================================
		//	tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "GPRS"*/);




		//Lan Settings\nHost IP : %s\nHost Port : %d\nSSL : %s\nDHCP : %s\nLocal IP : %s\nLocal Port : %d\nGateway : %s\nSubnet : %s\n

		sprintf(sz_buffer,
			"Dial Settings\n			\
			Tel Number 1: %s\n			\
			Tel Number 2: %s\n			\
			Centre Code: %s\n			\
			Baudrate: %s\n				\
										\
			Lan Settings\n				\
			Host IP : %s\n				\
			Host Port : %d\n			\
			SSL : %s\n					\
			DHCP : %s\n					\
			Local IP : %s\n				\
			Local Port : %d\n			\
			Gateway : %s\n				\
			Subnet : %s\n				\
										\
			GPRS Settings\n				\
			Host IP: %s\n				\
			Host Port: %d\n				\
			SSL: %s\n					\
			APN: %s\n					\
										\
			Active Connection: %s \n\n\n",
			//======================================================================================================
			terminalConfig.netSetting.hdlc.telephone_number1,
			terminalConfig.netSetting.hdlc.telephone_number2,
			m_managementCenter.management_code,
			tmp_baudrate,
			//======================================================================================================
			terminalConfig.netSetting.lan.host_ip,
			terminalConfig.netSetting.lan.host_port,
			terminal_config_get_ssl_status() ? "Yes" : "No",
			bDHCP ? "Yes" : "No",
			bDHCP ? sz_local_ip : terminalConfig.netSetting.lan.local_ip,
			terminalConfig.netSetting.lan.localPort,
			bDHCP ? sz_gateway : terminalConfig.netSetting.lan.broadcast_ip_address,
			bDHCP ? sz_subnet : terminalConfig.netSetting.lan.sub_network_mask,
			//=====================================================================================
			terminalConfig.netSetting.gprs.host_ip,
			terminalConfig.netSetting.gprs.host_port,
			terminal_config_get_ssl_status() ? "Yes" : "No",
			terminalConfig.netSetting.gprs.apn,
			//======================================================================================================
			tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "GPRS"*/);
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		char sz_subnet[17];
		char sz_gateway[17];
		char sz_local_ip[17];
		
		bool bDHCP = strcmp(terminalConfig.netSetting.lan.sub_network_mask, "255.255.255.255") == 0;
		if (bDHCP) {
			EthGet(sz_local_ip, sz_subnet, sz_gateway, 0, 0);
		}
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC)
			strcpy(tmp, "Dial");
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN)
			strcpy(tmp, "LAN");
		else
			strcpy(tmp, "UNKHOWN!");
		
		switch (terminalConfig.netSetting.hdlc.baudrate) {
		case 0:
			strcpy(tmp_baudrate, "1200");
			break;
		case 1:
			strcpy(tmp_baudrate, "2400");
			break;
		case 2:
			strcpy(tmp_baudrate, "9600");
			break;
		default:
			strcpy(tmp_baudrate, "UNKHOWN");
			break;
		
		}
		
		sprintf(sz_buffer, "Lan Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nDHCP: %s\nLocal IP: %s\nLocal Port: %d\nGateway: %s\nSubnet: %s\nDial Settings\nTel Number 1: %s\nTel Number 2: %s\nCentre Code: %s\nBaudrate: %s\nActive Connection: %s\n\n\n",
			terminalConfig.netSetting.lan.host_ip, terminalConfig.netSetting.lan.host_port, terminal_config_get_ssl_status() ? "Yes" : "No", bDHCP ? "Yes" : "No", bDHCP ? sz_local_ip : terminalConfig.netSetting.lan.local_ip, terminalConfig.netSetting.lan.localPort,
			bDHCP ? sz_gateway : terminalConfig.netSetting.lan.broadcast_ip_address, bDHCP ? sz_subnet : terminalConfig.netSetting.lan.sub_network_mask, terminalConfig.netSetting.hdlc.telephone_number1, terminalConfig.netSetting.hdlc.telephone_number2,
			m_managementCenter.management_code, tmp_baudrate, tmp/*terminalConfig.connectionType == CONNECTION_TYPE_HDLC ? "Dial" : "Lan"*/);
	}
	break;
	case DEVICE_MODEL_D210_COLOR:
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
			sprintf(sz_buffer, "WIFI Settings \nSSL: %s\nlocal IP: %s\nActive Connection: WIFI",
				terminal_config_get_ssl_status() ? "Yes" : "No", terminalConfig.netSetting.wifi.local_ip);
		}
		else if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			sprintf(sz_buffer, "GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s\nActive Connection: GPRS",
				terminalConfig.netSetting.gprs.host_ip, terminalConfig.netSetting.gprs.host_port, terminal_config_get_ssl_status() ? "Yes" : "No", terminalConfig.netSetting.gprs.apn);
		}
		break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
			sprintf(sz_buffer, "GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s\nActive Connection: GPRS",
				terminalConfig.netSetting.gprs.host_ip, terminalConfig.netSetting.gprs.host_port, terminal_config_get_ssl_status() ? "Yes" : "No", terminalConfig.netSetting.gprs.apn);
		}
		break;
	default:
		sprintf(sz_buffer,
			"GPRS Settings\nHost IP: %s\nHost Port: %d\nSSL: %s\nAPN: %s",
			terminalConfig.netSetting.gprs.host_ip,
			terminalConfig.netSetting.gprs.host_port,
			terminal_config_get_ssl_status() ? "Yes" : "No",
			terminalConfig.netSetting.gprs.apn);
		break;
	}
	
	printer_print_line(sz_buffer, 'c');
	printer_print_shaparak_logo(true);
	printform_print_force(false, false);
}
bool terminal_get_sharing_config(void) {
	char *p;
	char *buffer;
	char tmp[64];
	char sz_date_time[16];
	int index;
	int i;
	int c_tashims;

	buffer = m_managementCenter.response;
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_getSharingConfig() 1, m_managementCenter.response: %s", (const char*)(m_managementCenter.response));



	if (0 == (p = pv_read_param(buffer, 2, tmp))) {
		return false;
	} else {
		strcpy(sz_date_time, tmp);
	}

	if (0 == (p = pv_read_param(buffer, 3, tmp))) {
		return false;
	} else {
		DateTime dt;
		
		char t[4 + 1];

		strcat(sz_date_time, tmp);

		memset(t, 0, 5);
		strncpy(t, sz_date_time + 0, 4);
		//dt.year = atoi(t);
		date_time_set_year(&dt, atoi(t));

		memset(t, 0, 5);
		strncpy(t, sz_date_time + 4, 2);
		//dt.month = atoi(t);
		date_time_set_month(&dt, atoi(t));

		strncpy(t, sz_date_time + 6, 2);
		//dt.day = atoi(t);
		date_time_set_day(&dt, atoi(t));

		strncpy(t, sz_date_time + 8, 2);
		//dt.hour = atoi(t);
		date_time_set_hours(&dt, atoi(t));

		strncpy(t, sz_date_time + 10, 2);
		//dt.minutes = atoi(t);
		date_time_set_minutes(&dt, atoi(t));

		strncpy(t, sz_date_time + 12, 2);
		//dt.seconds = atoi(t);
		date_time_set_second(&dt, atoi(t));

		terminal_set_date_time(&dt);
	}

	index = 4;
	if (0 == (p = pv_read_param(buffer, index++, tmp))) {
		return false;
	} else {
		c_tashims = atoi(p);
	}

	if (0 > c_tashims || c_tashims > ARRAY_LENGTH(terminalConfig.sharings)) {
		return false;
	}
	//===========================================================================================================================================
	memset(terminalConfig.sharings, 0, sizeof(sharing) * ARRAY_LENGTH(terminalConfig.sharings));
	//===========================================================================================================================================
	for (i = 0; i < c_tashims; i++) {
		int j;
		if (0 == (p = pv_read_param(buffer, index++, tmp))) {
			return false;
		} else {
			//strcpy((char*)terminalConfig.sharings[i].uName, p);
			
			//========================================================================================


			memset(terminalConfig.sharings[i].u_name, 0, sizeof(terminalConfig.sharings[i].u_name));
			if (strlen(p) <= MAXIMUM_OF_DISCOUNT_NAME_LENGTH) {
				memcpy(terminalConfig.sharings[i].u_name, p, MAXIMUM_OF_DISCOUNT_NAME_LENGTH);
			}
			else {
				memcpy(terminalConfig.sharings[i].u_name, p + (strlen(p) - MAXIMUM_OF_DISCOUNT_NAME_LENGTH), MAXIMUM_OF_DISCOUNT_NAME_LENGTH);
			}


			//========================================================================================
		}
		
		if (0 == (p = pv_read_param(buffer, index++, tmp))) {
			return false;
		} else if (*p) {
			terminalConfig.sharings[i].u_overall_discount = atoi(p);
		}

		if (0 == (p = pv_read_param(buffer, index++, tmp))) {
			return false;
		} else if (*p) {
			terminalConfig.sharings[i].u_mer_discount = atoi(p);
		}

		for (j = 0; j < 9; j++) {
			if (0 == (p = pv_read_param(buffer, index++, tmp))) {
				return false;
			} else if (*p) {
				terminalConfig.sharings[i].u_mer_dis_part[j] = atoi(p);
			}
		}

		if (0 == (p = pv_read_param(buffer, index++, tmp))) {
			return false;
		} else if (*p) {
			terminalConfig.sharings[i].ub_w_sale_id = atoi(p);
		}

		if (0 == (p = pv_read_param(buffer, index++, tmp))) {
			return false;
		} else if (*p) {
			strcpy((char *)terminalConfig.sharings[i].organization_code, p);
		} else {
			strcpy((char *)terminalConfig.sharings[i].organization_code, "11");
		}
	}
	return true;
}
bool terminal_connect_to_get_multi_merchant_config(void) {
	char* p;
	char* buffer, tmp[192];
	int index;
	int c_merchant;
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 1 m_managementCenter.response: %s", (const char*)(m_managementCenter.response));
	buffer = m_managementCenter.response;

	if (0 == (p = pv_read_param(buffer, 0, tmp))) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 2");
		return false;
	}
	c_merchant = atoi(p);
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 3 cMerchant: %d", (int)(c_merchant));
	
	//index = 1;//This is not true
	index = 7;

	//===========================================================================================================================================
	terminal_config_reset_all_sub_business_id();
	//===========================================================================================================================================
	if (c_merchant > terminal_config_get_total_sub_length_business_id()) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 4 cMerchant > terminalConfig_getTotalSubLengthBusinessId()");
		return false;
	}
	//===========================================================================================================================================
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 4-1, terminalConfig_getSubLengthBusinessId():%d", (int)(terminal_config_get_sub_length_business_id()));
	//===========================================================================================================================================
	
	int i;
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 5, in for loop, i: %d", (int)(i));

		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_read_param(buffer, index++, tmp)) == NULL) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 6 ");
			return false;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 7, p: %s", (const char*)(p));
		terminal_config_set_sub_merchant_id(p, i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 8 ");
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_read_param(buffer, index++, tmp)) == NULL) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 9 ");
			return false;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 10, p: %s", (const char*)(p));
		terminal_config_set_sub_terminal_id(p, i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 11 ");
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_read_param(buffer, index++, tmp)) == NULL) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 12 ");
			return false;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 13, p: %s", (const char*)(p));
		terminal_config_reset_sub_merchant_name(i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 14 ");
		char merchant_name[BUSINESS_ID_MAXIMUM_MERCHANT_NAME_LENGTH + 1] = { 0 };
		if (hps_hex_decode(p, strlen(p), (uint8_t *)merchant_name, sizeof(merchant_name) - 1u) != HPS_OK)
            return false;
		terminal_config_set_sub_merchant_name(merchant_name, i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 15 ");
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_read_param(buffer, index++, tmp)) == NULL) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 16 ");
			return false;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 17, p: %s", (const char*)(p));
		terminal_config_reset_sub_merchant_address(i);
		char merchant_address[BUSINESS_ID_MAXIMUM_MERCHANT_ADDRESS_LENGTH + 1] = { 0 };
		if (hps_hex_decode(p, strlen(p), (uint8_t *)merchant_address, sizeof(merchant_address) - 1u) != HPS_OK)
            return false;
		terminal_config_set_sub_merchant_address(merchant_address, i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 18");
	//--------------------------------------------------------------------------------
		if ((p = pv_read_param(buffer, index++, tmp)) == NULL) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 19");

			return false;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 20, p: %s", (const char*)(p));

		terminal_config_set_sub_merchant_phone_number(p, i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 21");
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if ((p = pv_read_param(buffer, index++, tmp)) == NULL) {
			LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 22");
			return false;
		}
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 23, p: %s", (const char*)(p));
		terminal_config_set_sub_merchant_postal_code(p, i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 24");

		//-------------------------------------------------------------------------------------------------------------------------------------------

		LOG_DBG(LOG_MOD_TERMINAL, "----------------------------------------------------------");

	}
	//-------------------------------------------------------------------------------------------------------------------------------------------
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 25, terminalConfig_getSubLengthBusinessId(): %d", (int)(terminal_config_get_sub_length_business_id()));
	for (i = 0; i < terminal_config_get_sub_length_business_id(); i++) {
		char string[1024] = { 0 };
		terminal_config_to_string_sub_business_id(string, i);
		LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 26, subBusinessId[%d]: %s", (int)(i), (const char*)(string));
		LOG_DBG(LOG_MOD_TERMINAL, "----------------------------------------------------------");
	}
	LOG_DBG(LOG_MOD_TERMINAL, "terminal_connectToGetMultiMerchantConfig() 27");

	//-------------------------------------------------------------------------------------------------------------------------------------------
	return true;
}
bool merchant_set_confirmation_transaction_status() {
	if (ui_change_confirmation_transaction_status()) {
		terminal_config_save_file();
		return true;
	}
	return false;	
}


