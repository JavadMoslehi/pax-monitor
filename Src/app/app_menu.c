
#include "app/menu.h"
#include "pal/pal_system.h"
#include "hps/container/hps_containers.h"

hps_cstr_define(g_DirectChargeMobileNo, 12);
hps_cstr_define(g_DirectChargeAmount, 12);
simcard_operator g_OperatorType;
int  g_oil_type = 0;
hps_cstr_define(g_testUnitPassword, 5);
hps_cstr_define_from_ex(const, testUnitPassword, 5, "0852");
topup_type g_TopUptype;

/* ==========================================================================
 * Zero-Heap Static Memory Pool for Menu Tree Nodes (replaces malloc/free)
 * ========================================================================== */
#define MENU_POOL_CAPACITY  128u
HPS_MEMPOOL_DEFINE(menu_pool, Menu, MENU_POOL_CAPACITY)

static Menu* menu_alloc_node(menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = (Menu*)menu_pool_malloc(sizeof(Menu));
	if (!menu) {
		hps_mempool_stats st = menu_pool_stats();
		LOG_ERR(LOG_MOD_UI,
			"menu_pool exhausted! used=%u/%u peak=%u",
			st.used,
			st.capacity,
			st.peak_used);
		return NULL;
	}
	menu->selected_index = 1;
	menu->top_index = 1;
	menu->submenu.length = 0;
	menu->i18n.has_text = false;
	lang_set(LANG_FA);
	menu->action = action;
	menu->guard = guard;
	return menu;
}

static Menu* menu_attach_sub_node(Menu* pMenu, Menu* child) {
	if (!pMenu || !child) {
		if (child) {
			menu_destroy_menu(child);
		}
		return NULL;
	}
	if (pMenu->submenu.length >= MENU_MAXIMUM_NUMBER_OF_SUB_MENU) {
		LOG_WARN(LOG_MOD_UI, "menu subMenu full (%d/%d)", pMenu->submenu.length, MENU_MAXIMUM_NUMBER_OF_SUB_MENU);
		menu_destroy_menu(child);
		return NULL;
	}
	pMenu->submenu.data[pMenu->submenu.length++] = child;
	return child;
}

const char* menu_get_rendered_title(const Menu* menu, char* outBuf, unsigned int outCap) {
	if (!menu || !outBuf || outCap == 0u) {
		return "";
	}
	if (menu->i18n.has_text) {
		const char* utf8 = lang_resolve(&menu->i18n.text);
		fontManagement_utf8ToPaxPS(utf8, outBuf, outCap);
		return outBuf;
	}
	strncpy(outBuf, menu->title, outCap - 1u);
	outBuf[outCap - 1u] = '\0';
	return outBuf;
}
//====================================================================
void menu_traverse_down(menu_t* menu) {
	if (++menu->selected_index > menu->submenu.length) {
		menu->selected_index = 1;
	}
}
void menu_traverse_up(menu_t* menu) {
	if (--menu->selected_index <= 0) {
		menu->selected_index = menu->submenu.length;
	}
}
void menu_next_group(menu_t* menu) {
	menu->top_index += MENU_BATCH_IN_PAGE_FOR_MONITOR;
	if (menu->top_index > menu->submenu.length) {
		menu->top_index = 1;
	}
	menu->selected_index = menu->top_index;
}
void menu_go_to_index(menu_t* menu, char key_pressed) {
	if (key_pressed - KBD_KEY0 <= menu->submenu.length) {
		menu->selected_index = key_pressed - KBD_KEY0;
	}
}
bool menu_validate_guard(const menu_t* menu) {
	return (menu && menu->guard) ? menu->guard() : true;
}
bool menu_validate_gaurd(menu_t* menu) {
	return menu_validate_guard(menu);
}
menu_result_t menu_action(menu_t* menu) {
	return (menu->action) ? ((*menu->action)()) : MENU_STAY;
}
menu_t* menu_get_submenu(menu_t* menu) {
	return menu ? (menu->submenu.data[menu->selected_index - 1]) : NULL;

}
//=====================================================================


static menu_result menu_set_lang_persian(void) {
	lang_set(LANG_FA);
	terminalConfig.reserved[21] = (char)LANG_FA;
	terminal_config_save_file();
	LOG_INFO(LOG_MOD_CONFIG, "Language switched to Persian (fa)");
	return MENU_STAY;
}

static menu_result menu_set_lang_english(void) {
	lang_set(LANG_EN);
	terminalConfig.reserved[21] = (char)LANG_EN;
	terminal_config_save_file();
	LOG_INFO(LOG_MOD_CONFIG, "Language switched to English (en)");
	return MENU_STAY;
}

menu_result menu_change_language(void) {
	menu_result res = MENU_STAY;
	Menu* langMenu = menu_create_i18n(I18N_FA_EN("تغییر زبان", "Language"), NULL, NULL);
	if (!langMenu) return MENU_STAY;
	langMenu->selected_index = (lang_get() == LANG_EN) ? 2 : 1;
	menu_add_sub_text(langMenu, "فارسی",   menu_set_lang_persian, NULL);
	menu_add_sub_text(langMenu, "English", menu_set_lang_english, NULL);
	res = ui_show_menu(langMenu);
	menu_destroy_menu(langMenu);
	return res;
}

bool ui_change_minimum_amount_for_print(void) {
	hps_cstr_define(sz_amount, 12);
	hps_cstr_define(pAmount, 12);
	hps_cstr_define(input, 12);
	int n_l = 0;

    
	while (true) {

		terminal_config_get_minimum_amount_for_print(pAmount);
		if (atoi(pAmount) != 0) {
			sprintf(input, "%d", atoi(pAmount));
		}
		keyboard_clear_buffer();

		screen_clear();
	

		switch (screen_is_color()) {
		case true:
			show_message_box(TR("وضعیت رسید اول", "Minimum Print Amount"), NULL, NULL, UNKHOWN, NULL);
			display_show_text_center_new(2, TR_CP1256("حذف تراکنشها انجام شود", "Minimum Print Amount"));
			display_show_text_center_new(3, TR_CP1256("ورود حداقل مبلغ چاپ", "Rials"));
			n_l = 4;
			break;
		case false:
			show_message_box(TR("وضعیت رسید اول", "Minimum Print Amount"), TR("ورود حداقل مبلغ چاپ", "Rials"), NULL, UNKHOWN, NULL);
			n_l = 3;
			break;
		}
		switch (screen_is_color()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD));
			break;
		case false:
			break;
		}

		if (ui_get_number_new(input, 12, n_l, false, true, false, false)) {
			int len = strlen(input);
			strcpy(sz_amount, "000000000000");
			if (len > 0) {
				memcpy(sz_amount + (12 - len), input, len);
				strcpy(input, sz_amount);
			}
			switch (screen_is_color()) {
			case true:
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
				break;
			case false:
				break;
			}
			if (atoi(input) < MINIMUM_AMOUNT_TO_PRINT) {
				show_message_box(TR("شیفتی وجود ندارد", "Amount Under Minimum Level"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
				screen_clear();
				continue;
			}
			terminal_config_set_minimum_amount_for_print(input);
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

void menu_display_main_menu_for_mono_devices(void) {
	Menu* menu = NULL;
    menu = menu_create_menu(TR("را بکشید", "منو"), NULL, NULL);
	if (menu == NULL)
		return;
	{
		menu_create_sub_menu(menu, TR("منو", "Customer"), menu_show_customer_menu_before_getting_card_track2, NULL);
		menu_create_sub_menu(menu, TR("شماره پایانه", "Merchant"), menu_merchant, &get_terminal_password);
		menu_create_sub_menu(menu, TR("تغییر رمز پذیرنده", "Manager"),  menu_supporter , &get_manager_password);
	}
	ui_show_menu(menu);
	menu_destroy_menu(menu);
}
void menu_display_main_menu_for_color_devices(void) {
	menu_result menuFunction = MENU_STAY;

GoBack:
	timer_start(&menuTimer);
	screen_clear();
	bmp_draw_bg_image(0, 0, "Menu.jpg");
	while (!timer_is_timed_out(&menuTimer)) {
		char key_pressed_by_user = -1;
		if (!(key_pressed_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}

		switch (key_pressed_by_user) {
		case KBD_KEY1:
		{
			menuFunction = menu_show_customer_menu_before_getting_card_track2();
			if (menuFunction == MENU_STAY) {
				goto GoBack;
			}
		}
		break;

		case KBD_KEY2:
		{
			if (menu_check_terminal_password(-1)) {
				menuFunction = menu_merchant();
				if (menuFunction == MENU_STAY) {
					goto GoBack;
				}
			}
			else {
				goto GoBack;
			}
		}
		break;

		case KBD_KEY3:
		{
			if (menu_check_manager_dynamic_password(-1)) {
					menuFunction = menu_supporter();
					if (menuFunction == MENU_STAY) {
						goto GoBack;
					}
				//}
			}
			else {
				goto GoBack;
			}
		}
		break;

		case KBD_KEY4:
		{
			switch (screen_is_color()) {
			case true:
				if (ui_show_dialog(DIALOG_CANCEL_OK, 1, TR("چاپ رسید دوم", "Ask Poweroff"))) {
					pal_system_power_off();
				}
				else {
					goto GoBack;
				}
				break;
			case false:
				break;
			}
			////SysSleep(NULL);
			break;
		case KBD_CANCEL:
			return;
		}
		}
		//timer_start(&menuTimer);
		//displayShowMenu(menu);
	}
}
void menu_main_menu() {
	screen_clear();
	(screen_is_color()) ?
		menu_display_main_menu_for_color_devices()
		:
		menu_display_main_menu_for_mono_devices();
}
Menu* menu_create_i18n(i18n_text_t title, menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = menu_alloc_node(action, guard);
	if (!menu) return NULL;
	menu->i18n.text = title;
	menu->i18n.has_text = true;
	lang_set(lang_get());
	fontManagement_utf8ToPaxPS(lang_resolve(&menu->i18n.text), menu->title, sizeof(menu->title));
	return menu;
}
Menu* menu_add_sub_i18n(Menu* parent, i18n_text_t title, menu_action_fn_t action, menu_guard_fn_t guard) {
	return menu_attach_sub_node(parent, menu_create_i18n(title, action, guard));
}
Menu* menu_create_text(const char* utf8Title, menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = menu_alloc_node(action, guard);
	if (!menu) return NULL;
	menu->i18n.has_text = false;
	if (utf8Title) {
		fontManagement_utf8ToPaxPS(utf8Title, menu->title, sizeof(menu->title));
	}
	return menu;
}
Menu* menu_add_sub_text(Menu* parent, const char* utf8Title, menu_action_fn_t action, menu_guard_fn_t guard) {
	return menu_attach_sub_node(parent, menu_create_text(utf8Title, action, guard));
}
Menu* menu_create_menu(const char* title, menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = menu_alloc_node(action, guard);
	intptr_t code = (intptr_t)title;
	int line = 5;
	if (!menu) return NULL;
	if ((-line) <= code && code <= (-1)) {
		strncpy(menu->title, (char*)terminalConfig.sharings[-1 - (int)code].u_name, MENU_TITLE_LENGTH);
		fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 1);
	}
	else if ((-(line * 2)) <= code && code <= (-(line + 1))) {
		fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 1);
	}
	else if ((-(line * 7)) <= code && code <= (-((line * 2) + 1))) {
		fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 1);
	}
	else if ((-120) <= code && code <= (-100)) {
		char amount_market[12 + 1] = { 0 };
		char sz_display_number[32] = { 0 };
		char tmp_utf8[48] = { 0 };
		common_thousands_group(amount_market, sz_display_number);
		sprintf(tmp_utf8, "%s %s", sz_display_number, TR("ریال", "Rial"));
		fontManagement_utf8ToPaxPS(tmp_utf8, menu->title, sizeof(menu->title));
	}
	else if (title != NULL) {
		fontManagement_utf8ToPaxPS(title, menu->title, sizeof(menu->title));
	}
	menu->title[MENU_TITLE_LENGTH] = '\0';
	return menu;
}
void menu_destroy_sub_menu(Menu* menu) {
	menu_pool_free(menu);
}
void menu_destroy_menu(Menu* pMenu) {
	if (!pMenu) return;
	for (int i = 0; i < pMenu->submenu.length; i++) {
		menu_destroy_menu(pMenu->submenu.data[i]);
	}
	menu_pool_free(pMenu);
}
Menu* menu_create_sub_menu(Menu* parent, const char* title, menu_action_fn_t action, menu_guard_fn_t guard) {
	return menu_attach_sub_node(parent, menu_create_menu(title, action, guard));
}
Menu* menu_create_legacy_cp1256(char* title, menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = menu_alloc_node(action, guard);
	if (!menu) return NULL;
	if (title) {
		fontManagement_arabic_convertStringToPaxPS(title, -1, true);
		strncpy(menu->title, title, MENU_TITLE_LENGTH);
		menu->title[MENU_TITLE_LENGTH] = '\0';
	}
	return menu;
}
Menu* menu_add_sub_legacy_cp1256(Menu* parent, char* title, menu_action_fn_t action, menu_guard_fn_t guard) {
	return menu_attach_sub_node(parent, menu_create_legacy_cp1256(title, action, guard));
}
//==================================================================================================
void menu_show_customer_menu_after_getting_card_track2(char* inputMagneticCardTrack2) {
	int input_magnetic_card_track2_length = strlen(inputMagneticCardTrack2);
	if (0 > input_magnetic_card_track2_length || input_magnetic_card_track2_length > 37) {
		return;
	}
	_netConnect2Management = 0;//danger
	strcpy(customer_magnetic_card_track2, inputMagneticCardTrack2);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_TERM_CHG, "customer_magneticCard_track2: %s", (const char*)(customer_magnetic_card_track2));
#endif
	menu_customer_show_menu();
	magnetic_card_reader_read_without_waitting(NULL);
}

menu_result menu_show_customer_menu_before_getting_card_track2() {
	//-----------------------------------------------------------------------------------------------------------------------------
	{
		bool send_reversal_status = true;
		if (terminal_check_is_there_any_transaction_for_sending()) {
			int i;
			send_reversal_status = false;
			for (i = 0; i < 3; i++) {
				if (terminal_send_the_remaining_transaction(true)) {
					transaction_set_ok_last_transaction();
					timer_create_delay(500);
					send_reversal_status = true;
					break;
				}
			}
		}
		if (send_reversal_status == false) {
			return MENU_STAY;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	magnetic_card_reader_reset();
	//-----------------------------------------------------------------------------------------------------------------------------
	return menu_customer_show_menu();
}
//=================================================================================================================================
//==================================================================================================
menu_result menu_customer_purchase_charity1(void) {
	_CharityIndex = 1;
	_CharityParentIndex = 1;
    _CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchase_charity2(void) {
	_CharityIndex = 2;
	_CharityParentIndex = 1;
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchase_charity3(void) {
	_CharityIndex = 3;
	_CharityParentIndex = 1;
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchase_charity4(void) {
	_CharityIndex = 4;
	_CharityParentIndex = 1;
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchase_charity5(void) {
	_CharityIndex = 5;
	_CharityParentIndex = 1;
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
//===================================================================================================
//==================================================================================================
//1
//2


//3
//4
//5
//6

//7
//==================================================================================================
menu_result menu_customer_show_menu(void) {	
	menu_result menuFunctionResult = MENU_EXIT_ALL;
	int ret = -1;
	Menu* customerMenu = NULL;
	//-----------------------------------------------------------------------------------------------------------------------------
	g_oil_type = 0;
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminal_has_business_id() == false) {
		ui_show_terminal_has_no_config();
		switch (terminal_has_business_id()) {
		case false:
			LOG_MARK(LOG_MOD_EVENT);
			menu_terminal_config_change_business_id();
			LOG_MARK(LOG_MOD_EVENT);
			break;
		case true:
			break;
		}
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (battery_is_ready_for_transaction())	{
	case true:
		break;
	case false:
		show_message_box(TR("دستگاه فاقدپیکربندی است", "Err1 Low Battery"), TR("باتری پایانه ", "Err1 Low Battery"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (deviceModel) {
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
		screen_icon_set(SCREEN_ICON_BATTERY, SCREEN_ICON_DISABLE);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!net_preconnect(true)) {
		switch (terminal_config_get_connection_type()) {
		case CONNECTION_TYPE_GPRS:
			show_message_box(TR("تغییر خودکار", "Can Not Connect"), NULL, MB_WARRNING, TOP, NULL);
			timer_start(&menuTimer);
			while (!(keyboard_get_key())) {
				if (timer_is_timed_out(&menuTimer)) {
					goto cleanup;
				}
				timer_create_delay(100);
				continue;
			}
			goto cleanup;
			break;

		case CONNECTION_TYPE_HDLC:
		case CONNECTION_TYPE_LAN:
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
			break;

		case CONNECTION_TYPE_WIFI:
			break;

		default:
			break;
		}

		//if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		//	showMessageBox(TR("تغییر خودکار", "Can Not Connect"), NULL, MB_WARRNING, TOP, NULL   );
		//	timer_start(&menuTimer);
		//	while (!(keyboard_getKey())) {
		//		if (timer_isTimedOut(&menuTimer)) {
		//			goto cleanup;
		//		}
		//		timer_createDelay(100);
		//		continue;
		//	}
		//	goto cleanup;
		//}
		//else if (terminalConfig_getConnectionType() != CONNECTION_TYPE_WIFI) {
		//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
		//}

		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!(customerMenu = menu_create_menu(TR("منو", "Customer"), NULL, NULL))) {
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
#ifdef _PARMISS
	if (!terminalConfig.menu_status[MENU_PRIVILEGE_OF_SALE_INDEX]) {
	}
#else
	if (terminalConfig.menu_status[MENU_PRIVILEGE_OF_SALE_INDEX] == MENU_STATUS_SALE_ACTIVE || terminalConfig.menu_status[MENU_PRIVILEGE_OF_SALE_INDEX] == 3) {
		if (0) {}
		else if (0) {}
		else if (0) {}
		else if (0) {} else {
			menu_create_sub_menu(customerMenu, TR("مشتری", "Customer Purchase"), menu_customer_purchase_normal, NULL);
		}
	}
#endif
	//-----------------------------------------------------------------------------------------------------------------------------

	if (terminalConfig.menu_status[MENU_PRIVILEGE_OF_SHARING_INDEX] == MENU_STATUS_SHARING_ACTIVE) {
		if (0) {}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menu_status[MENU_PRIVILEGE_OF_SPECIAL_PROJECTS_INDEX] == MENU_STATUS_SPECIAL_SERVICES_ACTIVE) {
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menu_status[MENU_PRIVILEGE_OF_BALANCE_INDEX] == MENU_STATUS_BALANCE_ACTIVE) {
		menu_create_sub_menu(customerMenu, TR("شماره پایانه", "Customer Balance"), menu_customer_get_balance, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menu_status[MENU_PRIVILEGE_OF_BILL_INDEX] == MENU_STATUS_BILL_PAYMENT_ACTIVE) {
		menu_create_sub_menu(customerMenu, TR("همراه اول", "Customer Bill Payment"), menu_customer_pay_bill, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menu_status[MENU_PRIVILEGE_OF_CHARGE_INDEX] == MENU_STATUS_CHARGE_ACTIVE) {
		Menu* chargeMenu = NULL;
		if (!(chargeMenu = menu_create_sub_menu(customerMenu, TR("انجام گردید", "Customer Mobile Top-Up"), NULL, NULL))) {
			goto cleanup;
		}
		//=========================================================================================================================
		{
			Menu* directChargeMenu;
			if (!(directChargeMenu = menu_create_sub_menu(chargeMenu, TR("نوع گزارش", "Customer Mobile Direct Charge"), NULL, NULL))) {
				goto cleanup;
			}
			{
				{
					Menu* directChargeOfMciMenu = NULL;
					if (!(directChargeOfMciMenu = menu_create_sub_menu(directChargeMenu, TR("ایرانسل", "Customer Mobile Top-Up MCI"), NULL, NULL))) {
						goto cleanup;
					}
					menu_create_sub_menu(directChargeOfMciMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_show_customer_direct_charge_normal_mci, NULL);

				}
				{
					Menu* directChargeOfMtnMenu = NULL;
					if (!(directChargeOfMtnMenu = menu_create_sub_menu(directChargeMenu, TR("خرید شارژ", "Customer Mobile Top-Up Irancell"), NULL, NULL))) {
						goto cleanup;
					}
					menu_create_sub_menu(directChargeOfMtnMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_show_customer_direct_charge_normal_mtn, NULL);
					menu_create_sub_menu(directChargeOfMtnMenu, TR("معمولی", "Charge Direct Wonderful"), menu_show_customer_direct_charge_wonderful, NULL);

				}
				{
					Menu* directChargeOfRightelMenu = NULL;
					if (!(directChargeOfRightelMenu = menu_create_sub_menu(directChargeMenu, TR("نمایش تراکنشها", "Customer Rightel"), NULL, NULL))) {
						goto cleanup;
					}
					menu_create_sub_menu(directChargeOfRightelMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_show_customer_direct_charge_normal_rtl, NULL);
					menu_create_sub_menu(directChargeOfRightelMenu, TR("شماره نادرست می باشد.", "Charge Direct Sensational"), menu_show_customer_direct_charge_sensational, NULL);
				}
			}
		}
		//=========================================================================================================================
		{		
			Menu* normalChargeMenu;
			if (!(normalChargeMenu = menu_create_sub_menu(chargeMenu, TR("انجام گردید", "Customer Mobile Top-Up"), NULL, NULL))) {
				goto cleanup;
			}
			{
				{
					Menu* normalChargeOfMciMenu = NULL;
					if (!(normalChargeOfMciMenu = menu_create_sub_menu(normalChargeMenu, TR("ایرانسل", "Customer Mobile Top-Up MCI"), NULL, NULL))) {
						goto cleanup;
					}
					{
						////1000 and 2000 tomans charge has removed by MCI operator, therefore this menu must be removed
						//menu_createSubMenu(normalChargeOfMciMenu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_normalChargeOfMci10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMciMenu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_normalChargeOfMci20000Rials, NULL);
						menu_create_sub_menu(normalChargeOfMciMenu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_normal_charge_of_mci50000_rials, NULL);
						menu_create_sub_menu(normalChargeOfMciMenu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_normal_charge_of_mci100000_rials, NULL);
						menu_create_sub_menu(normalChargeOfMciMenu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_normal_charge_of_mci200000_rials, NULL);
						menu_create_sub_menu(normalChargeOfMciMenu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_normal_charge_of_mci500000_rials, NULL);
						menu_create_sub_menu(normalChargeOfMciMenu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_normal_charge_of_mci1000000_rials, NULL);
					}
				}
				{
					Menu* normalChargeOfMtnMenu = NULL;
					if (!(normalChargeOfMtnMenu = menu_create_sub_menu(normalChargeMenu, TR("خرید شارژ", "Customer Mobile Top-Up Irancell"), NULL, NULL))) {
						goto cleanup;
					}
					{
						//menu_createSubMenu(normalChargeOfMtnMenu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_normalChargeOfMtn10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_normalChargeOfMtn20000Rials, NULL);
						menu_create_sub_menu(normalChargeOfMtnMenu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_normal_charge_of_mtn50000_rials, NULL);
						menu_create_sub_menu(normalChargeOfMtnMenu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_normal_charge_of_mtn100000_rials, NULL);
						menu_create_sub_menu(normalChargeOfMtnMenu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_normal_charge_of_mtn200000_rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_normalChargeOfMtn500000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_normalChargeOfMtn1000000Rials, NULL);
					}
				}
				{
					Menu* normalChargeOfRightelMenu = NULL;
					if (!(normalChargeOfRightelMenu = menu_create_sub_menu(normalChargeMenu, TR("نمایش تراکنشها", "Customer Rightel"), NULL, NULL))) {
						goto cleanup;
					}
					{
						//menu_createSubMenu(normalChargeOfRightelMenu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_normalChargeOfRightel10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfRightelMenu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_normalChargeOfRightel20000Rials, NULL);
						menu_create_sub_menu(normalChargeOfRightelMenu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_normal_charge_of_rightel50000_rials, NULL);
						menu_create_sub_menu(normalChargeOfRightelMenu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_normal_charge_of_rightel100000_rials, NULL);
						menu_create_sub_menu(normalChargeOfRightelMenu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_normal_charge_of_rightel200000_rials, NULL);
						menu_create_sub_menu(normalChargeOfRightelMenu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_normal_charge_of_rightel500000_rials, NULL);
					}
				}
				//=================================================================================================================
			}
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menu_status[MENU_PRIVILEGE_OF_PURCHASE_WITH_ID_INDEX] == MENU_STATUS_PURCHASE_WITH_ID_ACTIVE) {
		int string_id = -1;
		menu_create_sub_menu(customerMenu, string_id, menu_customer_purchase_with_id, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (0) {}
	//-----------------------------------------------------------------------------------------------------------------------------
	{
		int index_title = -6;
		int i = 0;
		int count = 5;
		int j = 0;

		Menu* charityMenu = NULL;

		for (i = 0; i < count; i++) {
			j = (count * i) * -1;
			if (0) {}
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	menuFunctionResult = ui_show_menu(customerMenu);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (m_auto_change_connection == true && terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
		terminal_config_set_connection_type(CONNECTION_TYPE_WIFI);
		RouteSetDefault(WIFI_ROUTE_NUM);
		terminal_config_save_file();
		m_auto_change_connection = false;
	}
	else if (m_auto_change_connection == true && terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
		RouteSetDefault(GPRS_ROUTE_NUM);
		terminal_config_save_file();
		m_auto_change_connection = false;
	}
	return menuFunctionResult;
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
	net_post_disconnect();
	if (customerMenu) {
		menu_destroy_menu(customerMenu);
	}
	return menuFunctionResult;
}
//==================================================================================================
//==================================================================================================

//===============================================================================================
//added
menu_result menu_change_connection_type_modem_test_unit(void) {
	//backup_connectionType
	unsigned char connectionType;
	bool connection_should_change = true;


	connectionType = terminal_config_get_connection_type();
	
	if (connectionType == CONNECTION_TYPE_HDLC) {
		connection_should_change = false;
	}

	if (connection_should_change == true) {
		merchant_change_connection_type(CONNECTION_TYPE_HDLC);
	}

	beh_reset_status_bar();
    test_unit_purchase(true, false);


	if (connection_should_change == true) {
		terminal_config_set_connection_type(connectionType);
	}

	terminal_config_save_file();
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_lan_test_unit(void)  {
	//backup_connectionType
	unsigned char connectionType;
	bool connection_should_change = true;

	connectionType = terminal_config_get_connection_type();

	if (connectionType == CONNECTION_TYPE_LAN) {
		connection_should_change = false;
	}

	if (connection_should_change == true) {
		merchant_change_connection_type(CONNECTION_TYPE_LAN);
	}

	beh_reset_status_bar();
	test_unit_purchase(true, false);

	if (connection_should_change == true) {
		terminal_config_set_connection_type(connectionType);
	}

	terminal_config_save_file();
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_gprs_test_unit(void) {
	//backup_connectionType
	unsigned char connectionType;
	int route_default;
	bool connection_should_change = true;

	connectionType = terminal_config_get_connection_type();
	route_default = RouteGetDefault();


	if (connectionType == CONNECTION_TYPE_GPRS || route_default == GPRS_ROUTE_NUM) {
		connection_should_change = false;
	}

	if (connection_should_change == true) {
		terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
		screen_show_string_on_center(2, TR_CP1256("در حال بارگذاری ...", "Please Wait"));
		m_force_disconnect = true;
		if (net_init() == -1) {
		    goto cleanup;
		}
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 3, TR("اینترنت", "Change Connection Type Succeeded"), TR("تلفن", "Connection Type GPRS"), TR("نوع ارتباط به", "Change Connection Type Succeeded"));
		RouteSetDefault(GPRS_ROUTE_NUM);
	}


	beh_reset_status_bar();
	test_unit_purchase(true, false);

	cleanup:
	if (connection_should_change == true) {
		terminal_config_set_connection_type(connectionType);
		RouteSetDefault(route_default);
	}
	terminal_config_save_file();
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_wifi_test_unit(void) {
	//backup_connectionType
	unsigned char connectionType;
	int route_default;
	bool connection_should_change = true;
	wifi_connection_config wifisetting;

	connectionType = terminal_config_get_connection_type();
	route_default = RouteGetDefault();

	if (connectionType == CONNECTION_TYPE_WIFI || route_default == WIFI_ROUTE_NUM) {
		connection_should_change = false;
	}

	if (connection_should_change == true) {
		wifi_get_wifi_connection_config(&wifisetting);
		merchant_change_connection_type(CONNECTION_TYPE_WIFI);
		RouteSetDefault(WIFI_ROUTE_NUM);
	}

	beh_reset_status_bar();
	test_unit_purchase(true, false);

	if (connection_should_change == true) {
		terminal_config_set_connection_type(connectionType);
		RouteSetDefault(route_default);
		wifi_set_wifi_connection_config(&wifisetting);
		wifi_dis_connect_from_current_wifi_information();
		wifi_close_wifi_module();
		screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
	}

	terminal_config_save_file();
	return MENU_EXIT_ALL;
}


menu_result menu2_manager_connection_type_test_unit(void) {
	menu_result res = MENU_EXIT_ALL;
	
	Menu* connectionTypeMenu = NULL;


	//===============================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs_test_unit, NULL);
			{
				unsigned char s_term_info[32] = { 0 };
				pal_system_get_term_info(s_term_info);
				if (s_term_info[11] != 0) {
					menu_create_sub_menu(connectionTypeMenu, TR("شناسه اشتباه است", "Connection Type WiFi"), menu_change_connection_type_wifi_test_unit, NULL);
				}
			}
		}
	}
	break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = 1;
			menu_create_sub_menu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs_test_unit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				connectionTypeMenu->selected_index = 1;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				connectionTypeMenu->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				connectionTypeMenu->selected_index = 3;
			}

			menu_create_sub_menu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs_test_unit, NULL);
			menu_create_sub_menu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem_test_unit, NULL);
			menu_create_sub_menu(connectionTypeMenu, TR("جی پی آر اس", "Connection Type LAN"), menu_change_connection_type_lan_test_unit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem_test_unit, NULL);
			menu_create_sub_menu(connectionTypeMenu, TR("جی پی آر اس", "Connection Type LAN"), menu_change_connection_type_lan_test_unit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem_test_unit, NULL);
			menu_create_sub_menu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs_test_unit, NULL);
		}
	}
	break;
	}
	//===============================================================================================
	res = ui_show_menu(connectionTypeMenu);
	menu_destroy_menu(connectionTypeMenu);
	return MENU_STAY;
}

menu_result menu_test(void) {
	bool b_res=true;
	if (terminal_check_is_there_any_transaction_for_sending()) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERM_CHG, "menu_terminalConfig_changeBusinessId() 1-3");
#endif
		int i;
		b_res = false;
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
			net_post_disconnect_new();
		}
		//else if(terminalConfig.connectionType == CONNECTION_TYPE_LAN) {
			//net_cleanup();
		//}
		for (i = 0; i < 2; i++) {
			if (terminal_send_the_remaining_transaction(true)) {
				b_res = true;
				break;
			}
		}
	}
	if (b_res) {
		return menu2_manager_connection_type_test_unit();
	}
	else {

		return MENU_STAY;
	}
}
//===============================================================================================
//=============================================================================================================
menu_result menu_customer_purchase_with_id(void) {
	customer_purchase(true, false);
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchase_normal(void) {
	customer_purchase(false, false);
	return MENU_EXIT_ALL;
}



menu_result menu_customer_get_balance_terme_card(void) {
	customer_terme_card_get_balance();
	return MENU_EXIT_ALL;
}


































menu_result menu_customer_quick_purchase_normal() {
	if (terminal_has_business_id() == false) {
		ui_show_terminal_has_no_config();
		return MENU_STAY;
	}
	else {
		if (terminal_is_successful_sending_remain_transaction() == false) {
			return MENU_STAY;
		}
		else {
			;
		}
		//=======================================================================================
		{
			if (terminalConfig.menu_status[0] == MENU_STATUS_SALE_ACTIVE) {
#ifdef _PARMISS
				if (!terminalConfig.menu_status[0]) {
					menu_customer_purchaseParmiss();
				}
#else
				if (terminalConfig.menu_status[0] == MENU_STATUS_SALE_ACTIVE || terminalConfig.menu_status[0] == 3) {					
					if (0) {}
					else {
						//magneticCardReader_reset();
						//ui_ShowSwipeMagnet();
						//if (!magneticCardReader_read(customer_magneticCard_track2)) {
						//	return MENU_STAY;
						//}
						//return menu_customer_purchaseNormal();
						return menu_customer_purchase_normal();
					}
				}

#endif

			}
		}
	}
	return MENU_STAY;
}
menu_result menu_customer_get_balance(void) {
	customer_account_get_balance();
	return MENU_EXIT_ALL;
}
menu_result menu_customer_pay_bill(void) {
	customer_bill_pay(false);
	return MENU_EXIT_ALL;
}
menu_result menu_terminal_setting_host_ip(void) {
	merchant_change_host_ip();
	return MENU_STAY;
}
menu_result menu_terminal_setting_host_port(void) {
	merchant_change_host_port();
	return MENU_STAY;
}
menu_result menu_terminal_setting_boarcast_ip(void) {
	merchant_change_broadcast_ip_address();
	return MENU_STAY;
}
menu_result menu_terminal_setting_subnet_mask_ip(void) {
	merchant_change_sub_network_mask();
	return MENU_STAY;
}
menu_result menu_terminal_setting_local_ip(void) {
	merchant_change_local_ip();
	return MENU_STAY;
}
menu_result menu_terminal_setting_wifi_ip(void) {
	merchant_change_wifi_ip();
	return MENU_STAY;
}
menu_result menu_terminal_setting_wifi_mask(void) {
	merchant_change_wifi_mask();
	return MENU_STAY;
}
menu_result menu_terminal_setting_wifi_gat(void) {
    merchant_change_wifi_gat();
    return MENU_STAY;
}
menu_result menu_terminal_secondary_receipt(void) {
    merchant_print_secondary_receipt();
    return MENU_STAY;
}
menu_result menu_terminal_show_info(void) {
	merchant_show_terminal_info();
	return MENU_STAY;
}
bool menu_check_terminal_password(int n_field) {
	hps_cstr_define(sz_password, 4);
	bool ok = false;

	if (n_field == -1) {
		n_field = TR("را بردارید", "Terminal");
	}

	if (ui_get_terminal_pin(sz_password, n_field)) {
		if (atol(sz_password) == terminalConfig.merchant_password) {
			ok = true;
		} else {
			ui_show_invalid_pin();
		}
	}
	hps_cstr_wipe(sz_password);
	return ok;
}
bool get_terminal_password() {
	return menu_check_terminal_password(TR("را بردارید", "Terminal"));
}
char* get_first_three_digits_of_dynamic_password() {
	return " ";
}
char* get_fourth_digits_of_dynamic_password() {
	return " ";
}
char* get_fifth_digits_of_dynamic_password() {
	return " ";
}
char* get_dynamic_password(char *support_password) {
	DateTime gregorianDateTime;
	DateTime solarDateTime;

	int spent_days_to_end_of_year;
	int integer_of_two_last_digits_of_serial_number;
	//==================================================================================================================
	memset(support_password, 0, sizeof(support_password));
	memset(&gregorianDateTime, 0, sizeof(gregorianDateTime));
	memset(&solarDateTime, 0, sizeof(gregorianDateTime));

	spent_days_to_end_of_year = 0;
	integer_of_two_last_digits_of_serial_number = 0;
	//==================================================================================================================
	terminal_get_date_time(&gregorianDateTime);
	date_time_convert_date_from_gregorian_to_persian(&solarDateTime, &gregorianDateTime);

	spent_days_to_end_of_year = date_time_get_spent_days_from_start_of_solar_year(&solarDateTime);
	//==================================================================================================================
	{
		int remain_days_to_end_of_year_temporary = spent_days_to_end_of_year;
		switch (remain_days_to_end_of_year_temporary % 3) {
		case 0:
			remain_days_to_end_of_year_temporary += 100;
			break;
		case 1:
			remain_days_to_end_of_year_temporary = 366 - remain_days_to_end_of_year_temporary + 100;
			break;
		case 2:
			remain_days_to_end_of_year_temporary = remain_days_to_end_of_year_temporary * 2 + 100;
			break;
		}
		sprintf(support_password + 0, "%03d", remain_days_to_end_of_year_temporary);
	}
	{
		char serialNumber[32 + 1] = { 0 };
		char two_last_digits_of_serial_number[2 + 1];
		char summation_of_integer_of_two_last_digits_of_serial_number;

		memset(two_last_digits_of_serial_number, 0, sizeof(two_last_digits_of_serial_number));
		memset(serialNumber, 0, sizeof(serialNumber));
		//--------------------------------------------------------------------------------------------------------------		
		pal_system_read_sn((unsigned char *)serialNumber);
		//--------------------------------------------------------------------------------------------------------------
		common_sub_string(two_last_digits_of_serial_number, serialNumber, strlen(serialNumber) - 2, 2);
		//--------------------------------------------------------------------------------------------------------------
		integer_of_two_last_digits_of_serial_number = atoi(two_last_digits_of_serial_number);

		summation_of_integer_of_two_last_digits_of_serial_number = ((integer_of_two_last_digits_of_serial_number % 100) / 10) + ((integer_of_two_last_digits_of_serial_number % 10) / 1);

		sprintf(support_password + 3, "%01d", ((summation_of_integer_of_two_last_digits_of_serial_number % 10) / 1));
	}
	{
		char digits_weight[4] = { 12, 14, 13, 15 };
		char digits_of_integer[4];
		int i;
		int summation = 0;

		memset(digits_of_integer, 0, sizeof(digits_of_integer));

		digits_of_integer[3] = integer_of_two_last_digits_of_serial_number;
		digits_of_integer[0] = (spent_days_to_end_of_year % 1000) / 100;
		digits_of_integer[1] = (spent_days_to_end_of_year % 100) / 10;
		digits_of_integer[2] = (spent_days_to_end_of_year % 10) / 1;

		for (i = 0; i < 4; i++) {
			int result = digits_of_integer[i] * digits_weight[i];
			summation += result;
		}
		sprintf(support_password + 4, "%01d", summation % 9);

	}
	return support_password;
}


bool menu_check_manager_static_password(char* n_field) {
	hps_cstr_define(enteredPassword, 4);
	bool ok = false;

	if (atoi(n_field) == -1) {
		sprintf(n_field, "%d", TR("ماشین حساب", "Supporter"));
	}
	if (ui_get_manager_pin(enteredPassword, atoi(n_field))) {
		if (strcmp(enteredPassword, "1356") == 0) {
			ok = true;
		}
		else if (strcmp(enteredPassword, testUnitPassword) == 0) {
			strcpy(n_field, enteredPassword);
			ok = true;
		}
		else {
			ui_show_invalid_pin();
		}
	}
	hps_cstr_wipe(enteredPassword);
	return ok;
}
void reset_support_dynamic_password() {
	terminalConfig.supportSetting.dynamicPassword.has_been_entered_wrong_by_user = false;
	terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user = 0;
	memset(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.startingLockDateTime));
	memset(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.endingLockDateTime));
	terminal_config_save_file();
}

void reverse_string(char* str) {
    int len = strlen(str);
    int i, j;
    char temp;

    for (i = 0, j = len - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}
void get_develope_password(char* developUnitPassword) {
	DateTime dateTime;
	char sn[32 + 1] = { 0 };
	char develope_pass[5 + 1] = { 0 };
	unsigned int sn_len = 0;
	unsigned int j = 0;
	int i = 0;
	char minute[2 + 1] = {0};

	terminal_get_date_time(&dateTime);
	pal_system_read_sn((uchar*)sn);

	sn_len = strlen(sn);

	for (i = sn_len - 4; i < sn_len ; i++) {
		develope_pass[j] = sn[i];
		j++;
	}

	sprintf(minute, "%d", dateTime.minutes%10);
	strcat(develope_pass, minute);

	strcpy(developUnitPassword, develope_pass);
}
void get_testing_unit_password(char* testingUnitPassword) {
	DateTime dateTime;
	char sn[32 + 1] = { 0 };
	char develope_pass[5 + 1] = { 0 };
	char serial_last_digits[3 + 1] = { 0 };
	unsigned int sn_len = 0;
	int i = 0;
	int j = 0;
	char minute[2 + 1] = { 0 };

	terminal_get_date_time(&dateTime);
	pal_system_read_sn((uchar*)sn);

	sn_len = strlen(sn);

	for (i = sn_len - 3; i < sn_len; i++) {
		serial_last_digits[j] = sn[i];
		j++;
	}

	sprintf(minute, "%02d", dateTime.minutes);

	reverse_string(serial_last_digits);
	reverse_string(minute);

	strcat(develope_pass, serial_last_digits);
	strcat(develope_pass, minute);

	strcpy(testingUnitPassword, develope_pass);
}

bool menu_check_manager_dynamic_password(int n_field) {
#ifndef RELEASE
	hps_cstr_define_from(debugPassword, 5, "54321");
#endif
	hps_cstr_define(dynamicPassword, 5);
	hps_cstr_define(develpmentUnitPass, 5);
	hps_cstr_define(testingUnitPassword, 5);
	hps_cstr_define(enteredPasswordByUser, 5);
	hps_cstr_wipe(g_testUnitPassword);
	get_dynamic_password(dynamicPassword);
	get_develope_password(develpmentUnitPass);
	get_testing_unit_password(testingUnitPassword);
	
	LOG_INFO(LOG_MOD_TERM_CHG, 
		"dyn='%s' "
		"dev='%s' "
		"test='%s'",
		dynamicPassword, 
		develpmentUnitPass,
		testingUnitPassword);

	if (n_field == -1) {
		n_field = TR("ماشین حساب", "Supporter");
	}



	//Akharin bar ramz eshtebah zade nashode
	if (terminalConfig.supportSetting.dynamicPassword.has_been_entered_wrong_by_user == false) {
		
		if (ui_get_manager_pin_for_dynamic_password(enteredPasswordByUser, n_field)) {
			//Password has been entered by User
#ifndef RELEASE

			if (strcmp(enteredPasswordByUser, debugPassword) == 0) {
				reset_support_dynamic_password();
				return true;
			}
#endif
			if (strcmp(enteredPasswordByUser, develpmentUnitPass) == 0) {
				reset_support_dynamic_password();
				return true;
			}		

			if (strcmp(enteredPasswordByUser, testingUnitPassword) == 0) {
				reset_support_dynamic_password();
				return true;
			}

			if (strcmp(enteredPasswordByUser, testUnitPassword) == 0) {
				strcpy(g_testUnitPassword, enteredPasswordByUser);
				reset_support_dynamic_password();
				return true;
			}


			if (strcmp(enteredPasswordByUser, dynamicPassword) == 0) {
				reset_support_dynamic_password();
				return true;
			}


			else {
				//------------------------------------------------------------------------------------------------------
				terminalConfig.supportSetting.dynamicPassword.has_been_entered_wrong_by_user = true;
				terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user++;
				terminal_config_save_file();
				//------------------------------------------------------------------------------------------------------
				//agar yek bar shtebah zade shode bashad
				if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 1) {
					ui_show_invalid_pin();
					return false;
				}
				//agar do bar shtebah zade shode bashad
				else if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 2) {
					ui_show_invalid_pin();
					return false;
				}
				//agar do bar shtebah zade shode bashad
				else if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 3) {
					//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

					ui_show_try_after15_minutes();

					{
						DateTime currentGregorianDateTime;
						DateTime currentPersianDateTime;

						memset(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.startingLockDateTime));
						memset(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.endingLockDateTime));

						terminal_get_date_time(&currentGregorianDateTime);
						date_time_convert_date_from_gregorian_to_persian(&currentPersianDateTime,&currentGregorianDateTime);
						date_time_copy_time_from_gregorian_to_persian(&currentGregorianDateTime, &currentPersianDateTime);

						memcpy(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, &currentPersianDateTime, sizeof(currentPersianDateTime));
						memcpy(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, &currentPersianDateTime, sizeof(currentPersianDateTime));
						{
							int minutes = currentPersianDateTime.minutes + 15;
							if (minutes < 45) {
								terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.minutes += 15;
							}
							else if (minutes >= 45) {
								terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.hour += 1;
								terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.minutes = ((minutes + 15) - 60);
							}
						}
						terminal_config_save_file();
					}
					return false;
				}
				//----------------------------------------------------------------------------------------------------------
			}
		}
		else {
			//Password has not been entered by User and Cancelled by User
			return false;
		}
	}
	//Akharin bar ramz eshtebah zade shode
	else if (terminalConfig.supportSetting.dynamicPassword.has_been_entered_wrong_by_user == true) {

		//agar barhaye eshtebah zadan barabar ba 3 hast,
		//payame in ra namayesh bede ke shoma ramz ra 3 bar eshtebah zadid 15 daghigheye bad talash konid
		if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 3) {

			DateTime currentGregorianDateTime;
			hps_cstr_define(stringOfCurrentGregorianDateTimeString, 20);

			DateTime currentPersianDateTime;
			hps_cstr_define(stringOfCurrentPersianDateTimeString, 20);

			char string_of_ending_lock_date_time[20 + 1];

			memset(&currentGregorianDateTime, 0, sizeof(currentGregorianDateTime));
			memset(&stringOfCurrentGregorianDateTimeString, 0, sizeof(stringOfCurrentGregorianDateTimeString));

			memset(&currentPersianDateTime, 0, sizeof(currentPersianDateTime));
			memset(&stringOfCurrentPersianDateTimeString, 0, sizeof(stringOfCurrentPersianDateTimeString));

			memset(&string_of_ending_lock_date_time, 0, sizeof(string_of_ending_lock_date_time));
			//----------------------------------------------------------------------------------------------------------
			terminal_get_date_time(&currentGregorianDateTime);
			date_time_convert_date_from_gregorian_to_persian(&currentPersianDateTime, &currentGregorianDateTime);
			date_time_copy_time_from_gregorian_to_persian(&currentGregorianDateTime, &currentPersianDateTime);
			sprintf(stringOfCurrentPersianDateTimeString, "%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d",
				currentPersianDateTime.year,
				currentPersianDateTime.month,
				currentPersianDateTime.day,
				currentPersianDateTime.hour,
				currentPersianDateTime.minutes,
				currentPersianDateTime.seconds);
			//----------------------------------------------------------------------------------------------------------
			sprintf(string_of_ending_lock_date_time, "%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d",
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.year,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.month,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.day,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.hour,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.minutes,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.seconds);






			////agarzamane konooni az 15 daghighe bad az sevomin bar eshtebah zadan bishtar bashad ejaze bede ta dobare ramz ra vared konad
			if (strcmp(stringOfCurrentPersianDateTimeString, string_of_ending_lock_date_time) > 0) {
				reset_support_dynamic_password();


				if (ui_get_manager_pin_for_dynamic_password(enteredPasswordByUser, n_field)) {
					//Password has been entered by User


#ifndef RELEASE
					if (strcmp(enteredPasswordByUser, debugPassword) == 0) {
						reset_support_dynamic_password();
						return true;
					}
#endif 



					if (strcmp(enteredPasswordByUser, develpmentUnitPass) == 0) {
						reset_support_dynamic_password();
						return true;
					}

					if (strcmp(enteredPasswordByUser, testingUnitPassword) == 0) {
						reset_support_dynamic_password();
						return true;
					}

					if (strcmp(enteredPasswordByUser, testUnitPassword) == 0) {
						strcpy(g_testUnitPassword, enteredPasswordByUser);
						reset_support_dynamic_password();
						return true;
					}

					if (strcmp(enteredPasswordByUser, dynamicPassword) == 0) {
						reset_support_dynamic_password();
						return true;
					}
					else {
						//------------------------------------------------------------------------------------------------------
						terminalConfig.supportSetting.dynamicPassword.has_been_entered_wrong_by_user = true;
						terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user++;
						terminal_config_save_file();
						//------------------------------------------------------------------------------------------------------
						//agar yek bar shtebah zade shode bashad
						if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 1) {
							ui_show_invalid_pin();
							return false;
						}
						//agar do bar shtebah zade shode bashad
						else if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 2) {
							ui_show_invalid_pin();
							return false;
						}
						//agar do bar shtebah zade shode bashad
						else if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 3) {
							//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

							ui_show_try_after15_minutes();

							{
								DateTime currentGregorianDateTime;
								DateTime currentPersianDateTime;


								memset(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.startingLockDateTime));
								memset(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.endingLockDateTime));

								terminal_get_date_time(&currentGregorianDateTime);
								date_time_convert_date_from_gregorian_to_persian(&currentPersianDateTime,&currentGregorianDateTime);
								date_time_copy_time_from_gregorian_to_persian(&currentGregorianDateTime, &currentPersianDateTime);

								memcpy(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, &currentPersianDateTime, sizeof(currentPersianDateTime));
								memcpy(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, &currentPersianDateTime, sizeof(currentPersianDateTime));
								{
									int minutes = currentPersianDateTime.minutes + 15;
									if (minutes < 45) {
										terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.minutes += 15;
									}
									else if (minutes >= 45) {
										terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.hour += 1;
										terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.minutes = ((minutes + 15) - 60);
									}
								}
								terminal_config_save_file();
							}
							return false;
						}
						//----------------------------------------------------------------------------------------------------------
					}
				}
				else {
					//Password has not been entered by User and Cancelled by User
					return false;
				}
			}
			//agarzamane konooni az 15 daghighe bad az sevomin bar eshtebah zadan kamtar bashad begu 15 daghighe bad talash konid
			else {
				ui_show_try_after15_minutes();
				return false;
			}
		}//agar barhaye eshtebah zadan kamtar az 3 hast ejaze bede dobare bezane
		else if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user < 3) {
			if (ui_get_manager_pin_for_dynamic_password(enteredPasswordByUser, n_field)) {
				//Password has been entered by User


#ifndef RELEASE
				if (strcmp(enteredPasswordByUser, debugPassword) == 0) {
					reset_support_dynamic_password();
					return true;
				}
#endif

				if (strcmp(enteredPasswordByUser, develpmentUnitPass) == 0) {
					reset_support_dynamic_password();
					return true;
				}

				if (strcmp(enteredPasswordByUser, testingUnitPassword) == 0) {
					reset_support_dynamic_password();
					return true;
				}

				if (strcmp(enteredPasswordByUser, testUnitPassword) == 0) {
					strcpy(g_testUnitPassword, enteredPasswordByUser);
					reset_support_dynamic_password();
					return true;
				}

				if (strcmp(enteredPasswordByUser, dynamicPassword) == 0) {
					reset_support_dynamic_password();
					return true;
				}
				else {
					//------------------------------------------------------------------------------------------------------
					terminalConfig.supportSetting.dynamicPassword.has_been_entered_wrong_by_user = true;
					terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user++;
					terminal_config_save_file();
					//------------------------------------------------------------------------------------------------------
					//agar yek bar shtebah zade shode bashad
					if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 1) {
						ui_show_invalid_pin();
						return false;
					}
					//agar do bar shtebah zade shode bashad
					else if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 2) {
						ui_show_invalid_pin();
						return false;
					}
					//agar do bar shtebah zade shode bashad
					else if (terminalConfig.supportSetting.dynamicPassword.wrong_times_by_user == 3) {
						//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

						ui_show_try_after15_minutes();

						{
							DateTime currentGregorianDateTime;
							DateTime currentPersianDateTime;


							memset(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.startingLockDateTime));
							memset(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.endingLockDateTime));

							terminal_get_date_time(&currentGregorianDateTime);
							date_time_convert_date_from_gregorian_to_persian(&currentPersianDateTime,&currentGregorianDateTime);
							date_time_copy_time_from_gregorian_to_persian(&currentGregorianDateTime, &currentPersianDateTime);

							memcpy(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, &currentPersianDateTime, sizeof(currentPersianDateTime));
							memcpy(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, &currentPersianDateTime, sizeof(currentPersianDateTime));
							{
								int minutes = currentPersianDateTime.minutes + 15;
								if (minutes < 45) {
									terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.minutes += 15;
								}
								else if (minutes >= 45) {
									terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.hour += 1;
									terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.minutes = ((minutes + 15) - 60);
								}
							}
							terminal_config_save_file();
						}
						return false;
					}
					//----------------------------------------------------------------------------------------------------------
				}
			}
			else {
				//Password has not been entered by User and Cancelled by User
				return false;
			}
		}
	}
	return true;
}

bool get_manager_password() {
	return menu_check_manager_dynamic_password(TR("تغییر رمز پذیرنده", "Manager"));
}

bool menu_check_manager_private_password(void) {
	hps_cstr_define(sz_password, 4);
	bool ok = false;

	if (ui_get_private_pin(sz_password)) {
		if (atol(sz_password) == 3201) {
			ok = true;
		}
		else {
			ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("شناسه پرداخت:", "Merchant Password Failed"));
		}
	}
	hps_cstr_wipe(sz_password);
	return ok;
}
bool menu_check_manager_secret_password(void) {
	hps_cstr_define(secretPassword, 4);
	bool ok = false;

	if (ui_get_private_pin(secretPassword)) {
		if (strcmp(secretPassword, "1367") == 0) {
			ok = true;
		}
		else {
			ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TR("شناسه پرداخت:", "Merchant Password Failed"));
		}
	}
	hps_cstr_wipe(secretPassword);
	return ok;
}
//==================================================================================================
menu_result menu2_inject_key() {
	smrt_getd_pin_blk();
    return MENU_STAY;
}

menu_result menu_merchant_password_change(void) {
	merchant_change_pass(1);
	screen_clear();
    return MENU_STAY;
}
menu_result menu2_change_pass_manager() {
	merchant_change_pass(2);
	return MENU_STAY;
}
menu_result menu2_reset_pass(void) {
	merchant_reset_pass(1);
	return MENU_STAY;
}
//==================================================================================================
menu_result menu_customer_normal_charge(simcard_operator topupType, char* inputAmount) {
	unsigned long amount;
	common_convert_string2_amount(inputAmount, &amount);
	switch (customer_normal_charge(topupType, amount)) {
	case CUSTOMER_NOK:
		return MENU_EXIT_ALL;
	case CUSTOMER_OK:
	case CUSTOMER_FAIL:
		return MENU_EXIT_ALL;
	default:
		return MENU_EXIT_ALL;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------
menu_result menu_normal_charge_of_mci1000000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MCI, "1000000");
}
menu_result menu_normal_charge_of_mci500000_rials(void) {
    return menu_customer_normal_charge(OPERATOR_MCI, "500000");
}
menu_result menu_normal_charge_of_mci200000_rials(void) {
    return menu_customer_normal_charge(OPERATOR_MCI, "200000");
}
menu_result menu_normal_charge_of_mci100000_rials(void) {
    return menu_customer_normal_charge(OPERATOR_MCI, "100000");
}
menu_result menu_normal_charge_of_mci50000_rials(void) {
    return menu_customer_normal_charge(OPERATOR_MCI, "50000");
}
menu_result menu_normal_charge_of_mci20000_rials(void) {
    return menu_customer_normal_charge(OPERATOR_MCI, "20000");
}
menu_result menu_normal_charge_of_mci10000_rials(void) {
    return menu_customer_normal_charge(OPERATOR_MCI, "10000");
}
//---------------------------------------------------------------------------------------------------------------------------------
menu_result menu_normal_charge_of_mtn1000000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "1000000");
}
menu_result menu_normal_charge_of_mtn500000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "500000");
}
menu_result menu_normal_charge_of_mtn200000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "200000");
}
menu_result menu_normal_charge_of_mtn100000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "100000");
}
menu_result menu_normal_charge_of_mtn50000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "50000");
}
menu_result menu_normal_charge_of_mtn20000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "20000");
}
menu_result menu_normal_charge_of_mtn10000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "10000");
}
//---------------------------------------------------------------------------------------------------------------------------------
menu_result menu_normal_charge_of_rightel500000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_RTL, "500000");
}
menu_result menu_normal_charge_of_rightel200000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_RTL, "200000");
}
menu_result menu_normal_charge_of_rightel100000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_RTL, "100000");
}
menu_result menu_normal_charge_of_rightel50000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_RTL, "50000");
}
menu_result menu_normal_charge_of_rightel20000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_RTL, "20000");
}
menu_result menu_normal_charge_of_rightel10000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_RTL, "10000");
}
//--------------------------------------------------------------------------------------------------


menu_result menu_show_customer_direct_charge_normal_mci(void) {
	char mobile_no[12 + 1] = { 0 };
	simcard_operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_MCI;
	oprator_Type = ui_get_mobile_no(mobile_no);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, mobile_no, 11);
		menu = menu_create_menu(TR("ایرانسل", "Customer Mobile Top-Up MCI"), NULL, NULL);
		if (menu == NULL)
		return;
		menu_create_sub_menu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_direct_charge_of_mci50000_rials, NULL);
		menu_create_sub_menu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_direct_charge_of_mci100000_rials, NULL);
		menu_create_sub_menu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_direct_charge_of_mci200000_rials, NULL);
		menu_create_sub_menu(menu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_direct_charge_of_mci500000_rials, NULL);
		menu_create_sub_menu(menu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_direct_charge_of_mci1000000_rials, NULL);
		ui_show_menu(menu);
		menu_destroy_menu(menu);
	}
	else {
		keyboard_is_pressed_cancle_key();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_show_customer_direct_charge_normal_mtn(void) {
	char mobile_no[12 + 1] = { 0 };
	simcard_operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));
	memset(&g_TopUptype, 0, sizeof(g_TopUptype));

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_MCI;
	oprator_Type = ui_get_mobile_no(mobile_no);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, mobile_no, 11);
		menu = menu_create_menu(TR("خرید شارژ", "Customer Mobile Top-Up Irancell"), NULL, NULL);
		if (menu == NULL)
			return;
		menu_create_sub_menu(menu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_direct_charge_of_mtn10000_rials, NULL);
		menu_create_sub_menu(menu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_direct_charge_of_mtn20000_rials, NULL);
		menu_create_sub_menu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_direct_charge_of_mtn50000_rials, NULL);
		menu_create_sub_menu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_direct_charge_of_mtn100000_rials, NULL);
		menu_create_sub_menu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_direct_charge_of_mtn200000_rials, NULL);
		menu_create_sub_menu(menu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_direct_charge_of_mtn500000_rials, NULL);
		menu_create_sub_menu(menu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_direct_charge_of_mtn1000000_rials, NULL);
		ui_show_menu(menu);
		menu_destroy_menu(menu);
	}
	else {
		keyboard_is_pressed_cancle_key();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_show_customer_direct_charge_normal_rtl(void) {
	char mobile_no[12 + 1] = { 0 };
	simcard_operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_MCI;
	oprator_Type = ui_get_mobile_no(mobile_no);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, mobile_no, 11);
		menu = menu_create_menu(TR("رایتل", "Customer Mobile Top-Up Rightel"), NULL, NULL);
		if (menu == NULL)
			return;
		menu_create_sub_menu(menu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_direct_charge_of_rightel10000_rials, NULL);
		menu_create_sub_menu(menu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_direct_charge_of_rightel20000_rials, NULL);
		menu_create_sub_menu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_direct_charge_of_rightel50000_rials, NULL);
		menu_create_sub_menu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_direct_charge_of_rightel100000_rials, NULL);
		menu_create_sub_menu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_direct_charge_of_rightel200000_rials, NULL);
		menu_create_sub_menu(menu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_direct_charge_of_rightel500000_rials, NULL);
		menu_create_sub_menu(menu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_direct_charge_of_rightel1000000_rials, NULL);

		ui_show_menu(menu);
		menu_destroy_menu(menu);
	}
	else {
		keyboard_is_pressed_cancle_key();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_show_customer_direct_charge_wonderful(void) {
	char mobile_no[12 + 1] = { 0 };
	simcard_operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_WONDERFUL;
	oprator_Type = ui_get_mobile_no(mobile_no);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, mobile_no, 11);
		g_OperatorType = OPERATOR_MTN;
		menu = menu_create_menu(TR("خرید شارژ", "Customer Mobile Top-Up Irancell"), NULL, NULL);
		if (menu == NULL)
			return;

		menu_create_sub_menu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_direct_charge_of_mtn50000_rials, NULL);
		menu_create_sub_menu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_direct_charge_of_mtn100000_rials, NULL);
		menu_create_sub_menu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_direct_charge_of_mtn200000_rials, NULL);

		ui_show_menu(menu);
		menu_destroy_menu(menu);
	}
	else {
		keyboard_is_pressed_cancle_key();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_show_customer_direct_charge_sensational(void) {
	char mobile_no[12 + 1] = { 0 };
	simcard_operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_SENSATIONAL;
	oprator_Type = ui_get_mobile_no(mobile_no);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, mobile_no, 11);
		g_OperatorType = OPERATOR_RTL;
		menu = menu_create_menu(TR("رایتل", "Customer Mobile Top-Up Rightel"), NULL, NULL);
		if (menu == NULL)
			return;

		menu_create_sub_menu(menu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_direct_charge_of_rightel20000_rials, NULL);
		menu_create_sub_menu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_direct_charge_of_rightel50000_rials, NULL);
		menu_create_sub_menu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_direct_charge_of_rightel100000_rials, NULL);
		menu_create_sub_menu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_direct_charge_of_rightel200000_rials, NULL);
		menu_create_sub_menu(menu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_direct_charge_of_rightel500000_rials, NULL);
		menu_create_sub_menu(menu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_direct_charge_of_rightel1000000_rials, NULL);

		ui_show_menu(menu);
		menu_destroy_menu(menu);
	}
	else {
		keyboard_is_pressed_cancle_key();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_show_customer_direct_charge_normal(void) {
	g_OperatorType = OPERATOR_MTN;
	strcat(g_DirectChargeMobileNo, "n");
	switch (customer_direct_charge(TOPUP_TYPE_NORMAL, g_DirectChargeAmount, g_DirectChargeMobileNo, g_OperatorType)) {
	case CUSTOMER_NOK:
		return MENU_EXIT_ALL;
	case CUSTOMER_OK:
	case CUSTOMER_FAIL:
		return MENU_EXIT_ALL;
	default:
		return MENU_EXIT_ALL;
	}
}

menu_result menu_show_customer_direct_charge_type(char * i_amount) {
	memset(g_DirectChargeAmount, 0, sizeof(g_DirectChargeAmount));
	strncpy(g_DirectChargeAmount, i_amount, strlen(i_amount) + 1);
	strcat(g_DirectChargeMobileNo, "n");
	LOG_DBG(LOG_MOD_TERM_CHG, "g_TopUptype%d", (int)(g_TopUptype));
	switch (customer_direct_charge(g_TopUptype, g_DirectChargeAmount, g_DirectChargeMobileNo, g_OperatorType)) {
	case CUSTOMER_NOK:
		return MENU_EXIT_ALL;
	case CUSTOMER_OK:
	case CUSTOMER_FAIL:
		return MENU_EXIT_ALL;
	default:
		return MENU_EXIT_ALL;
	}
}
//menu_result menu_ShowCustomer_DirectCharge_Type(char * i_Amount) {
//	TopupType type = TOPUP_TYPE_NORMAL;
//	menu_result res = MENU_STAY;
//	Menu* directChargeMenu;
//	char MobileNo[12 + 1] = { 0 };
//	Operator oprator_Type = OPERATOR_INVALID;
//
//	memset(g_DirectChargeAmount, 0, sizeof(g_DirectChargeAmount));
//	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));
//
//	oprator_Type = ui_GetMobileNo(MobileNo);
//	if (oprator_Type != OPERATOR_INVALID) {
//		memcpy(g_DirectChargeAmount, i_Amount, strlen(i_Amount));
//		memcpy(g_DirectChargeMobileNo, MobileNo, 11);
//
//		directChargeMenu = menu_createMenu(TR("شماره موبایل :", "Direct Charge Type"), NULL, NULL);
//		{
//			if (g_OperatorType == OPERATOR_MCI) {
//				menu_createSubMenu(directChargeMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_ShowCustomer_DirectCharge_Normal, NULL);
//			}
//			if (g_OperatorType == OPERATOR_MTN) {
//				menu_createSubMenu(directChargeMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_ShowCustomer_DirectCharge_Normal, NULL);
//				menu_createSubMenu(directChargeMenu, TR("معمولی", "Charge Direct Wonderful"), menu_ShowCustomer_DirectCharge_Wonderful, NULL);
//			}
//			if (g_OperatorType == OPERATOR_RTL) {
//				menu_createSubMenu(directChargeMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_ShowCustomer_DirectCharge_Normal, NULL);
//				menu_createSubMenu(directChargeMenu, TR("شماره نادرست می باشد.", "Charge Direct Sensational"), menu_ShowCustomer_DirectCharge_Sensational, NULL);
//			}
//		}
//
//		ui_ShowMenu(directChargeMenu);
//		menu_destroyMenu(directChargeMenu);
//	}
//	else {
//		keyboard_isPressedCancleKey();
//	}
//	return MENU_EXIT_ALL;
//}

menu_result  menu_direct_charge_of_mci1000000_rials(void) {
	menu_show_customer_direct_charge_type("1000000");
	return MENU_EXIT_ALL;
}
menu_result  menu_direct_charge_of_mci500000_rials(void) {
	menu_show_customer_direct_charge_type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mci200000_rials(void) {
	menu_show_customer_direct_charge_type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mci100000_rials(void) {
	menu_show_customer_direct_charge_type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mci50000_rials(void) {
	menu_show_customer_direct_charge_type("50000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mci20000_rials(void) {
	menu_show_customer_direct_charge_type("20000");
	return MENU_EXIT_ALL;	
}
menu_result menu_direct_charge_of_mci10000_rials(void) {
	menu_show_customer_direct_charge_type("10000");
	return MENU_EXIT_ALL;
}
//==================================================================================================
menu_result  menu_direct_charge_of_mtn1000000_rials(void) {
	menu_show_customer_direct_charge_type("1000000");
	return MENU_EXIT_ALL;
}
menu_result  menu_direct_charge_of_mtn500000_rials(void) {
	menu_show_customer_direct_charge_type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn200000_rials(void) {
	menu_show_customer_direct_charge_type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn100000_rials(void) {
	menu_show_customer_direct_charge_type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn50000_rials(void) {
	menu_show_customer_direct_charge_type("50000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn20000_rials(void) {
	menu_show_customer_direct_charge_type("20000");
	return MENU_EXIT_ALL;	
}
menu_result menu_direct_charge_of_mtn10000_rials(void) {
	menu_show_customer_direct_charge_type("10000");
	return MENU_EXIT_ALL;
}
//==================================================================================================
menu_result  menu_direct_charge_of_rightel1000000_rials(void) {
	menu_show_customer_direct_charge_type("1000000");
	return MENU_EXIT_ALL;
}
menu_result  menu_direct_charge_of_rightel500000_rials(void) {
	menu_show_customer_direct_charge_type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel200000_rials(void) {
	menu_show_customer_direct_charge_type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel100000_rials(void) {
	menu_show_customer_direct_charge_type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel50000_rials(void) {
	menu_show_customer_direct_charge_type("50000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel20000_rials(void) {
	menu_show_customer_direct_charge_type("20000");
	return MENU_EXIT_ALL;	
}
menu_result menu_direct_charge_of_rightel10000_rials(void) {
	menu_show_customer_direct_charge_type("10000");
	return MENU_EXIT_ALL;
}
//==================================================================================================
void merchant_change_reciept_sign(void) {
	if (ui_change_receipt_sign()) {
		terminal_config_save_file();
    }
}
menu_result menu_merchant_format(void) {
    merchant_format();
    return MENU_STAY;
}
menu_result menu_terminal_secondary_receiptwithfactor(void) {
	merchant_show_transaction_by_factor_number();
	return MENU_STAY;
}
//==================================================================================================
//menu_result menu_Merchant_ChangePassword(void) {
//    merchant_ChangePassword();
//    return MENU_STAY;
//}
menu_result menu_manager_change_password(void) {
    merchant_change_manager_password();
    return MENU_STAY;
}
menu_result menu_terminal_receiptwith_date(void) {
	terminal_show_transactionby_date();
    return MENU_STAY;
}
//menu_result menu_TerminalRefound(void){
//    merchant_Refound();
//    return MENU_STAY;
//}
static menu_result menu_not_implemented(void) {
	ui_show_not_implemented();
	return MENU_STAY;
}
menu_result menu2_manager_merchant_name(void) {
	merchant_change_merchant_name();
    return MENU_STAY;
}
menu_result menu2_manager_merchant_address(void) {
	merchant_change_merchant_address();
    return MENU_STAY;
}
menu_result menu2_manager_merchant_tel(void) {
	terminal_change_merchant_tel();
    return MENU_STAY;
}
menu_result menu2_manager_merchant_zip(void) {
	terminal_change_merchant_zip();
    return MENU_STAY;
}

menu_result menu_shift_shift_status(void) {
	if (ui_select_shift_status()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}
menu_result menu_shift_change_shift(void) {
	merchant_change_shift();
	return MENU_STAY;
}
menu_result menu_shift_reset_current_shift(void) {
	merchant_reset_current_shift_report();
	return MENU_STAY;
}
menu_result menu2_manager_terminal_merchant_no(void) {
	terminal_change_merchant_number();
    return MENU_STAY;
}
menu_result menu2_manager_terminal_vouch_merchant_no(void) {
	terminal_change_merchant_number();
    return MENU_STAY;
}
menu_result menu2_manager_terminal_voucher_no(void) {
	merchant_change_voucher_number();
    return MENU_STAY;
}
menu_result menu2_manager_terminal_terminal_no(void) {
	merchant_change_terminal_number();
    return MENU_STAY;
}
menu_result menu2_manager_connection_apn(void) {
	if (terminal_config_get_connection_type() != CONNECTION_TYPE_GPRS) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("حذف همه تراکنشها", "Pls Change Conntype Togprs"), TR("لطفا نوع اتصال را به", "Pls Change Conntype Togprs"));
		return MENU_STAY;
	}
	menu_apn_set_apn();
	//terminal_changeConnectionAPN();
	return MENU_STAY;
}
menu_result menu2_manager_connection_local_port(void) {
	merchant_change_connection_local_port();
    return MENU_STAY;
}

menu_result menu_transaction_get_report_by_number(void) {
	terminal_show_transactionsby_number();
    return MENU_STAY;
}

menu_result menu_transaction_get_report_by_date_time(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	//terminal_showTransactionbyDate();
	menu_result res = MENU_STAY;
	Menu* reportsByDateTimeMenu;




	if (!ui_get_merchant_id_and_terminal_id_from_user(reportTerminalID, reportMerchantID, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return res;
	}



	{
		char s_date[10 + 1] = { 0 };
		char e_date[10 + 1] = { 0 };
		char s_time[5 + 1] = { 0 };
		char e_time[5 + 1] = { 0 };

	GettingDateTime:
		LOG_MARK(LOG_MOD_TERMINAL);
		//============================================================================================================
		if (!ui_get_shamsi_date(&reportStartDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش", "Merchant Reportsartdate"))) {
			return res;
		}
		if (!ui_get_shamsi_time(&reportStartTime, TR("گزارش بر اساس تاریخ", "Null"), TR("کارت را خارج نمایید", "Merchant Reportsarttime"))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		//============================================================================================================
		if (!ui_get_shamsi_date(&reportEndDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از تاریخ", "Merchant Reportenddate"))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		if (!ui_get_shamsi_time(&reportEndTime, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از ساعت", "Merchant Reportendtime"))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		//============================================================================================================

		////Check Date Orders
		{
			date_time_convert_date_to_string(&reportStartDate, s_date);
			date_time_convert_date_to_string(&reportEndDate, e_date);

			if (strcmp(s_date, e_date) > 0) {//check for date
				LOG_MARK(LOG_MOD_TERMINAL);
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("ریست شیفتها انجام شود", "Ui Wrong Timeperiod"), TR("تنظیمات ارتباطی", "Ppp Error Host Unreachable"));
				goto GettingDateTime;
			}
		}


		////Check Time Orders
		{
			date_time_convert_time_to_string(&reportStartTime, s_time);
			date_time_convert_time_to_string(&reportEndTime, e_time);

			if ((strcmp(s_date, e_date) == 0) && (strcmp(s_time, e_time) > 0)) {
				LOG_MARK(LOG_MOD_TERMINAL);
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TR("ریست شیفتها انجام شود", "Ui Wrong Timeperiod"), TR("تنظیمات ارتباطی", "Ppp Error Host Unreachable"));
				goto GettingDateTime;
			}

		}

	}
	
	reportsByDateTimeMenu = menu_create_menu(TR("گزارش سرجمع", "Merchant Reports By Date Andtime"), NULL, NULL);
	{
		menu_create_sub_menu(reportsByDateTimeMenu, TR("بازه زمانی", "Merchant Reports By Date Andtime Reports"), menu2_manager_merchant_show_date_time_report, NULL);
		menu_create_sub_menu(reportsByDateTimeMenu, TR("لغو توسط کاربر", "Merchant Reporttotally"), menu2_manager_merchant_report_totally, NULL);
		menu_create_sub_menu(reportsByDateTimeMenu, TR("پالس", "Merchant Reports Summary"), menu2_manager_merchant_report_column, NULL);
		menu_create_sub_menu(reportsByDateTimeMenu, TR("رسید دوم قبض", "Merchant Reports Summary Ref"), menu2_manager_merchant_report_column_ref, NULL);
	}

	res = ui_show_menu(reportsByDateTimeMenu);
	menu_destroy_menu(reportsByDateTimeMenu);
	return res;

	//return MENU_STAY;
}
menu_result menu2_manager_merchant_report_totally(void) {
	terminal_show_transaction_totally();
    return MENU_STAY;
}
menu_result menu_transaction_delete_transactions_totally(void) {
	terminal_shifts_reset_shifts_reports(true);
	return MENU_STAY;
}

menu_result menu_transaction_get_report_totally(void) {
	terminal_show_transactions_all(false);
	return MENU_STAY;
}
menu_result menu2_manager_merchant_show_date_time_report(void) { //menu2_Manager_Merchant_Report_ByDateTime 
	terminal_show_date_time_transaction();
    return MENU_STAY;
}		
menu_result menu_transaction_get_report_totally_day(void) {
	terminal_show_transaction_totally_current_date();
	return MENU_STAY;
}
menu_result menu_transaction_get_report_by_trace_number(void) {
	terminal_show_transactionby_trace();
    return MENU_STAY;
}
menu_result menu_transaction_get_report_by_reference_number(void) {
	terminal_show_transactionby_reference();
    return MENU_STAY;
}

menu_result menu_transaction_get_report_last_transaction(void) {
	terminal_show_transaction_last();
    return MENU_STAY;
}
menu_result menu2_manager_merchant_report_column(void) {
	merchant_show_transaction_column(0x00);
    return MENU_STAY;
}
menu_result menu2_manager_merchant_report_column_ref(void) {
	merchant_show_transaction_column(0x01);
    return MENU_STAY;
}
menu_result menu2_manager_merchant_transactions(void) {
	ui_show_not_implemented();
    return MENU_STAY;
}
menu_result menu2_manager_connection_ssl(void) {
	merchant_change_connection_ssl();
    return MENU_STAY;
}

menu_result menu_keyboard_sound_status(void) {
	merchant_change_keyboard_beep();
    return MENU_STAY;
}
menu_result menu2_two_line_on_off(void) {
	merchant_change_two_line();
    return MENU_STAY;
}
menu_result menu2_reciept_sign_4_lines(void) {
	merchant_change_receipt_sign_lines(4);
    return MENU_STAY;
}
menu_result menu2_reciept_sign_8_lines(void) {
	merchant_change_receipt_sign_lines(8);
    return MENU_STAY;
}
menu_result menu2_reciept_sign_12_lines(void) {
	merchant_change_receipt_sign_lines(12);
    return MENU_STAY;
}
menu_result menu2_reciept_sign_lines(void) {
	menu_result res = MENU_STAY;
	Menu* pManagerReceiptSignLines;
	screen_clear();

	pManagerReceiptSignLines = menu_create_menu(TR("امضا مشتری", "Receipt Sign Line"), NULL, NULL);
	{
		if(terminalConfig.receipt_sign_lines == 4)
			pManagerReceiptSignLines->selected_index = 1;
		else if(terminalConfig.receipt_sign_lines == 8)
			pManagerReceiptSignLines->selected_index = 2;
		else if(terminalConfig.receipt_sign_lines == 12)
			pManagerReceiptSignLines->selected_index = 3;
		menu_create_sub_menu(pManagerReceiptSignLines, TR("سطرهای تعریف شده", "Receipt Sign 4line"), menu2_reciept_sign_4_lines, NULL);
		menu_create_sub_menu(pManagerReceiptSignLines, TR("چهارخطی", "Receipt Sign 8line") , menu2_reciept_sign_8_lines, NULL);
		menu_create_sub_menu(pManagerReceiptSignLines, TR("هشت خطی", "Receipt Sign 12line") , menu2_reciept_sign_12_lines, NULL);
	}
	res = ui_show_menu(pManagerReceiptSignLines);
	menu_destroy_menu(pManagerReceiptSignLines);
    return res;
}
menu_result menu2_reciept_sign_on_off(void) {
	merchant_change_reciept_sign();
    return MENU_STAY;
}
menu_result menu2_manager_receipt_sign(void) {
	menu_result res = MENU_EXIT_ALL;
	Menu* pManagerReceiptSign;
	screen_clear();

	pManagerReceiptSign = menu_create_menu(TR("نوع پروتکل به", "Receipt Sign"), NULL, NULL);
	{
		menu_create_sub_menu(pManagerReceiptSign, TR("نوع پروتکل به", "Receipt Sign"), menu2_reciept_sign_on_off, NULL);
		menu_create_sub_menu(pManagerReceiptSign, TR("امضا مشتری", "Receipt Sign Line") , menu2_reciept_sign_lines, NULL);
	}
	res = ui_show_menu(pManagerReceiptSign);
	menu_destroy_menu(pManagerReceiptSign);
    return res;
}
menu_result menu_energy_saving_status(void) {
	terminal_change_sleep();
    return MENU_STAY;
}

menu_result menu_connection_auto_change_status(void) {
	terminal_auto_change_connection();
    return MENU_STAY;
}

menu_result menu_shift_current_shift_number_print_status(void) {

	if (ui_change_print_current_shift())
		terminal_config_save_file();
	return MENU_STAY;
}
menu_result menu2_show_transaction_sale(void) {
	merchant_change_show_transaction(0);
    return MENU_STAY;
}
menu_result menu2_show_transaction_salew_id(void) {
	merchant_change_show_transaction(4);
    return MENU_STAY;
}
menu_result menu2_show_transaction_balance(void) {
	merchant_change_show_transaction(1);
    return MENU_STAY;
}
menu_result menu2_show_transaction_charge(void) {
	merchant_change_show_transaction(3);
    return MENU_STAY;
}
menu_result menu2_show_transaction_bill_payment(void) {
	merchant_change_show_transaction(2);
    return MENU_STAY;
}
menu_result menu2_manager_choose_active_sim(void) {
	merchant_change_active_sim();
    return MENU_STAY;
}
menu_result menu2_connect2_tms(void) {
	terminal_connect_to_tms();
	return MENU_STAY;
}
menu_result menu_change_connection_type_modem(void) {
	merchant_change_connection_type(CONNECTION_TYPE_HDLC);
	return MENU_STAY;
}
menu_result menu_change_connection_type_modem_shortkey(void) {
	merchant_change_connection_type(CONNECTION_TYPE_HDLC);
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_gprs(void) {
	merchant_change_connection_type(CONNECTION_TYPE_GPRS);
	RouteSetDefault(GPRS_ROUTE_NUM);
	beh_reset_status_bar(); 
	return MENU_STAY;
}
menu_result menu_change_connection_type_gprs_shortkey(void) {
	merchant_change_connection_type(CONNECTION_TYPE_GPRS);
	RouteSetDefault(GPRS_ROUTE_NUM);
	beh_reset_status_bar();
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_lan(void) {
	merchant_change_connection_type(CONNECTION_TYPE_LAN);
	return MENU_STAY;
}
menu_result menu_change_connection_type_lan_shortkey(void) {
	merchant_change_connection_type(CONNECTION_TYPE_LAN);
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_wifi(void) {
	merchant_change_connection_type(CONNECTION_TYPE_WIFI);
	RouteSetDefault(WIFI_ROUTE_NUM);
	beh_reset_status_bar(); 
	return MENU_STAY;
}
menu_result menu_change_connection_type_wifi_shortkey(void) {
	merchant_change_connection_type(CONNECTION_TYPE_WIFI);
	RouteSetDefault(WIFI_ROUTE_NUM);
	beh_reset_status_bar();
	return MENU_EXIT_ALL;
}
menu_result menu_terminal_config_change_hdlc_tel1(void) {
	terminal_terminal_config_change_hdlc_tel1();
	return MENU_STAY;
}
menu_result menu_change_hdlc_tel2(void) {
	terminal_terminal_config_change_hdlc_tel2();
	return MENU_STAY;
}
menu_result menu_change_hdlc_nii(void) {
	merchant_change_hdlc_nii();
	return MENU_STAY;
}
menu_result menu_change_hdlc_tone(void) {
	merchant_change_hdlc_tone();
	return MENU_STAY;
}
menu_result menu_change_lan_host_ip(void) {
	merchant_change_lan_host_ip();
	return MENU_STAY;
}
menu_result menu_change_lan_port_no(void) {
	merchant_change_lan_port_no();
	return MENU_STAY;
}
menu_result menu_change_lan_local_port_no(void) {
	merchant_change_lan_local_port_no();
	return MENU_STAY;
}
menu_result menu_change_lan_dhcp(void) {
	merchant_change_lan_dhcp();
	return MENU_STAY;
}
menu_result menu_wifi_search_networks(void) {
	merchant_wifi_search();
    return MENU_STAY;
}

menu_result menu_wifi_turn_off(void) {
	merchant_wifi_off();
    return MENU_STAY;
}
menu_result menu2_wifi_on(void) {
	merchant_wifi_on();
    return MENU_STAY;
}
menu_result menu_change_wifi_dhcp(void) {
	Menu* pMenu;

	merchant_change_wifi_dhcp();
	if (terminalConfig.netSetting.wifi.dhcp_flag == STATIC_IP) {
		pMenu = menu_create_menu(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL);
		menu_create_sub_menu(pMenu, TR("تون یا پالس", "Manager Connection LAN Host IP"), menu_terminal_setting_wifi_ip, NULL);
		menu_create_sub_menu(pMenu, TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), menu_terminal_setting_wifi_mask, NULL);
		menu_create_sub_menu(pMenu, TR("آی پی محلی", "Manager Connection LAN Gateway"), menu_terminal_setting_wifi_gat, NULL);

		ui_show_menu(pMenu);
		menu_destroy_menu(pMenu);
	}

	//merchant_ChangeWifiDHCP();
	return MENU_STAY;
}
menu_result menu_change_lan_local_ip(void) {
	merchant_change_lan_local_ip();
	return MENU_STAY;
}
menu_result menu_change_lan_default_gateway(void) {
	merchant_change_lan_gateway();
	return MENU_STAY;
}
menu_result menu_change_lan_subnet_mask(void) {
	merchant_change_lan_subnet_mask();
	return MENU_STAY;
}
menu_result menu2_merchant_reset(void) {
	merchant_reset_app_all();
	return MENU_STAY;
}
menu_result menu_merchant_set_confirmation_transaction_status(void) {
	ui_change_confirmation_transaction_status();
	return MENU_STAY;
}
menu_result menu2_connect2_management(void) {
	terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
	if (terminal_config_get_sub_length_business_id() > 0) {
		management_center m = m_managementCenter;//V2.3.61
		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminal_config_save_file();//V2.3.61
	}
	if (terminalConfig.menu_status[8] == 1) {
		management_center m = m_managementCenter;//V2.3.61
		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminal_config_save_file();//V2.3.61

		//terminalConfig.menuStatus[8] = 0;
	}
	terminal_config_save_file();
	return MENU_STAY;
}
menu_result menu2_get_multi_merchant(void) {
	if (terminal_config_get_sub_length_business_id() > 0) {
		management_center m = m_managementCenter;//V2.3.61
		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminal_config_save_file();//V2.3.61

		//terminalConfig_saveFile();
	}
	return MENU_STAY;
}
int menu_terminal_config_change_business_id(void) {
	LOG_MARK(LOG_MOD_TERM_CHG);
	
	bool b_res = true;
	//bool res_ResetShift = false;
	unsigned char connectionType = 0;
	unsigned char new_connection_type = 0;

	//bool ret = false;
	int ret = false;
	hps_cstr_define(sz_merchant_id, BUSINESS_ID_MAXIMUM_MERCHANT_ID_LENGTH);
	hps_cstr_define(sz_terminal_id, BUSINESS_ID_MAXIMUM_TERMINAL_ID_LENGTH);
	bool b_updated = false;
	//=============================================================================================================================
	connectionType = terminal_config_get_connection_type();
	if (terminal_check_is_there_any_transaction_for_sending()) {
		int i;
		b_res = false;
		if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
			net_post_disconnect_new();
		}
		//else if(terminalConfig.connectionType == CONNECTION_TYPE_LAN) {
			//net_cleanup();
		//}
		for (i = 0; i < 2; i++) {
			if (terminal_send_the_remaining_transaction(true)) {
				b_res = true;
				break;
			}
		}
	}

	//================================================================================================
	strcpy(sz_terminal_id, terminal_config_get_main_terminal_id());
	strcpy(sz_merchant_id, terminal_config_get_main_merchant_id());
	LOG_DBG(LOG_MOD_TERM_CHG, "szMerchantID: %s", sz_merchant_id);
	LOG_DBG(LOG_MOD_TERM_CHG, "szMerchantID: %s", sz_terminal_id);
	//================================================================================================
	if (connectionType == CONNECTION_TYPE_HDLC) {
		int counter = 1;
		int ret = false;
		do {			
			ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true);
			LOG_DBG(LOG_MOD_TERM_CHG, "ret: %d", ret);
			if (ret == true) {
				LOG_MARK(LOG_MOD_TERM_CHG);
				break;
			}
			counter++;

		} while (counter < 1);
		if (ret == false) {
			LOG_MARK(LOG_MOD_TERM_CHG);
			_netConnect2Management = 0;
			screen_clear();
			return MENU_STAY;
		}
	}
	else {
				ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true);
		LOG_DBG(LOG_MOD_TERM_CHG, "ret: %d", ret);
		if (!ret) {
			LOG_MARK(LOG_MOD_TERM_CHG);
			_netConnect2Management = 0;//danger
			screen_clear();
			return MENU_STAY;
		}
		//if (!(ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true))) {
		//	_netConnect2Management = 0;//danger
		//	screen_clear();
		//	return MENU_STAY;
		//}
	}
	//=============================================================================================================================
	if (ret == 0x02) {
		LOG_MARK(LOG_MOD_TERM_CHG);
		b_updated = true;
	}
	LOG_DBG(LOG_MOD_TERM_CHG, "bUpdated: %d", b_updated);
	//=============================================================================================================================
	new_connection_type = terminal_config_get_connection_type();
	terminal_config_set_connection_type(connectionType);
	//=============================================================================================================================
	 if (terminal_config_get_sub_length_business_id() > 0) {
		management_center m = m_managementCenter;//V2.3.61
		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminal_config_save_file();//V2.3.61
	}
	else {
		terminal_config_reset_all_sub_business_id();
	}
	//================================================================================================
	printform_print_merchants_report(b_updated, sz_merchant_id, sz_terminal_id);
	//=============================================================================================================================

	{
		memset(terminalConfig.sharings, 0, sizeof(sharing) * ARRAY_LENGTH(terminalConfig.sharings));
	}
	{
	}

	if (terminalConfig.menu_status[8] == MENU_STATUS_SHARING_ACTIVE) {
		management_center m = m_managementCenter;//V2.3.61
		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminal_config_save_file();//V2.3.61
		//terminalConfig.menuStatus[8] = MENU_STATUS_SHARING_DEACTIVE;
	}
	else {//TODO: this else expression has been added by Moslehi for Noor Institute
		if (0) {}
	}
	terminal_config_set_connection_type(new_connection_type);
	terminal_config_save_file();
	//}

	if (new_connection_type == CONNECTION_TYPE_HDLC) {
		net_post_disconnect_new();
	}
	//else if(terminalConfig.connectionType == CONNECTION_TYPE_LAN) {
		//net_cleanup();
	//}
	
	
	
	
	

	{
		char output_string[1024];
		//-------------------------------------------------------------------------------------------------------------------------------------------
		memset(output_string, 0, sizeof(output_string));
		terminal_config_to_string_main_business_id(output_string);
		LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getMainTerminalId(): %s", output_string);
		//-------------------------------------------------------------------------------------------------------------------------------------------
		memset(output_string, 0, sizeof(output_string));
		terminal_config_to_string_charge_business_id(output_string);
		LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getChargeTerminalId(): %s", output_string);
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if (terminal_config_get_sub_length_business_id() > 0) {
			int i;
			for (i = 0; i < terminal_config_get_total_sub_length_business_id(); i++) {
				memset(output_string, 0, sizeof(output_string));
				terminal_config_to_string_sub_business_id(output_string, i);
				LOG_DBG(LOG_MOD_TERM_CHG, "businessId.sub[%d]: %s", i, output_string);
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------------------------
	}

	////TODO: Uncommnt or comment
	//screen_clear();
	return MENU_STAY;
}

menu_result menu2_connect2_management_code(void) {
	if (terminal_load_management() == false) {
		memset(&m_managementCenter, 0, sizeof(m_managementCenter));

		strcpy(m_managementCenter.transaction_ip, SERVER_IP_CSTR);
		strcpy(m_managementCenter.transaction_port, SERVER_PORT_CSTR);


		strcpy(m_managementCenter.transaction_telephone, "81094000");//danger
		//strcpy(m_managementCenter.transactionTelephone, "43685000");//danger
		//memcpy(m_managementCenter.tpdu, "\x60\x00\x19\x00\x01", 5);
		memcpy(m_managementCenter.tpdu, "\x60\x08\x00\x00\x01", 5); //danger
		terminal_save_management();
	}
	if (ui_get_management_code()) {
		terminal_save_management();
	}
	return MENU_STAY;
}
menu_result menu2_set_baudrate(void) {
	if (ui_net_setting_hdlc_change_baudrate())
		terminal_config_save_file();
		//terminal_saveManagement();
	return MENU_STAY;
}

menu_result menu_reciept_change_merchant_reciept_status(void) {	
	if (ui_change_auto_merchant_receipt()) {
		terminal_config_save_file();
	}
    return MENU_STAY;
}


menu_result menu_reciept_change_customer_reciept_status(void) {
	if (ui_change_customer_receipt()) {
		terminal_config_save_file();
	}
    return MENU_STAY;
}

menu_result menu_reciept_minumum_amount_for_print(void) {
	if (ui_change_minimum_amount_for_print()) {
		terminal_config_save_file();
	}
    return MENU_STAY;
}

menu_result menu_show_battery_percentage(void) {
	ui_show_battery_percentage();
	return MENU_STAY;
}

menu_result menu_connect_to_tms(void) {
	tms_connect(true);
	return MENU_STAY;
}


menu_result menu_reciept_change_bill_receipt_status(void) {
	if (ui_change_bill_sec_receipte()) {
		terminal_config_save_file();
	}
    return MENU_STAY;
}

menu_result menu_reciept_change_reciept_paper_high_light(void) {
	if (ui_change_reciept_paper_highlight()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}
menu_result menu_turning_business_change_status(void) {
	if (ui_business_setting_turning_ratings_enable()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}


menu_result menu_pinpad_get_pin_remotely_status(void) {
	if (ui_change_get_pin_remotely()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}

menu_result menu_pinpad_swipping_card_status(void) {
	if (ui_pinpad_card_swipe()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}

menu_result menu_pinpad_get_simultaneous_password_status(void) {
	if (ui_pinpad_simul_password()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}
menu_result menu_shift_delete_all_shifts(void) {
	terminal_shifts_reset_shifts_reports(false);
    return MENU_STAY;
}

menu_result menu_shift_get_report_by_date(void) {
	merchant_show_shiftsby_date();
    return MENU_STAY;
}

menu_result menu_shift_get_report_by_number(void) {
	merchant_show_shiftsby_number(0, NULL, NULL);
    return MENU_STAY;
}
menu_result menu_connection_settings(void) {
	menu_result res = MENU_STAY;
	Menu *pConnectionSettings;
	Menu *pConnectionSettingsTel;
	Menu *pConnectionSettingsLan;
	Menu *pConnectionSettingsWifi;
	Menu *pConnectionSettingsGprs;

	pConnectionSettings = menu_create_menu(TR("شماره پذیرنده", "Manager Connection"), NULL, NULL);

	switch (deviceModel) {
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		{
			pConnectionSettingsTel = menu_create_sub_menu(pConnectionSettings, TR("نوع اتصال", "Connection Type Modem"), NULL, NULL);
			{
				menu_create_sub_menu(pConnectionSettingsTel, TR("تغییر یافت", "Manager Connection Dialup Phone Number"), menu_terminal_config_change_hdlc_tel1, NULL);
				menu_create_sub_menu(pConnectionSettingsTel, TR("شماره تلفن 1", "Manager Connection Dialup Phone Number"), menu_change_hdlc_tel2, NULL);
				menu_create_sub_menu(pConnectionSettingsTel, TR("IIN", "Manager Connection Dialup Tone"), menu_change_hdlc_tone, NULL);
				menu_create_sub_menu(pConnectionSettingsTel, TR("خط متصل نمیباشد", "Connect To Management Code"), menu2_connect2_management_code, NULL);
				menu_create_sub_menu(pConnectionSettingsTel, TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), menu2_set_baudrate, NULL);
			}
		}
		{
			pConnectionSettingsLan = menu_create_sub_menu(pConnectionSettings, TR("تلفن", "Connection Type GPRS"), NULL, NULL);
			{
				menu_create_sub_menu(pConnectionSettingsLan, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_terminal_setting_host_ip, NULL);
				menu_create_sub_menu(pConnectionSettingsLan, TR("آی پی سرور", "Manager Connection Host Port"), menu_terminal_setting_host_port, NULL);
				menu_create_sub_menu(pConnectionSettingsLan, TR("پورت سرور", "Manager Connection Local Port"), menu2_manager_connection_local_port, NULL);
				menu_create_sub_menu(pConnectionSettingsLan, TR("پورت محلی", "Manager Connection APN"), menu2_manager_connection_apn, NULL);
				menu_create_sub_menu(pConnectionSettingsLan, TR("ای پی ان", "Manager Connection SSL"), menu2_manager_connection_ssl, NULL);
			}
		}
	}
	break;
	case DEVICE_MODEL_D210_COLOR:
	{
		unsigned char s_term_info[32] = { 0 };
		pal_system_get_term_info(s_term_info);
		if (s_term_info[11] != 0) {
			pConnectionSettingsWifi = menu_create_sub_menu(pConnectionSettings, TR("شناسه اشتباه است", "Connection Type WiFi"), NULL, NULL);
			menu_create_sub_menu(pConnectionSettingsWifi, TR("پورت سرور", "Manager Connection LAN DHCP"), menu_change_wifi_dhcp, NULL);
		}
	}
	{
		pConnectionSettingsGprs = menu_create_sub_menu(pConnectionSettings, TR("تلفن", "Connection Type GPRS"), NULL, NULL);
		{
			menu_create_sub_menu(pConnectionSettingsGprs, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_terminal_setting_host_ip, NULL);
			menu_create_sub_menu(pConnectionSettingsGprs, TR("آی پی سرور", "Manager Connection Host Port"), menu_terminal_setting_host_port, NULL);
			menu_create_sub_menu(pConnectionSettingsGprs, TR("پورت سرور", "Manager Connection Local Port"), menu2_manager_connection_local_port, NULL);
			menu_create_sub_menu(pConnectionSettingsGprs, TR("پورت محلی", "Manager Connection APN"), menu2_manager_connection_apn, NULL);
			menu_create_sub_menu(pConnectionSettingsGprs, TR("ای پی ان", "Manager Connection SSL"), menu2_manager_connection_ssl, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
		// pConnectionSettingsGprs = menu_CreateSubMenu(pConnectionSettings, TR("تلفن", "Connection Type GPRS"), NULL, NULL);
	{
		menu_create_sub_menu(pConnectionSettings, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_terminal_setting_host_ip, NULL);
		menu_create_sub_menu(pConnectionSettings, TR("آی پی سرور", "Manager Connection Host Port"), menu_terminal_setting_host_port, NULL);
		menu_create_sub_menu(pConnectionSettings, TR("پورت سرور", "Manager Connection Local Port"), menu2_manager_connection_local_port, NULL);
		menu_create_sub_menu(pConnectionSettings, TR("پورت محلی", "Manager Connection APN"), menu2_manager_connection_apn, NULL);
		menu_create_sub_menu(pConnectionSettings, TR("ای پی ان", "Manager Connection SSL"), menu2_manager_connection_ssl, NULL);
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		pConnectionSettingsGprs = menu_create_sub_menu(pConnectionSettings, TR("تلفن", "Connection Type GPRS"), NULL, NULL); {
			menu_create_sub_menu(pConnectionSettingsGprs, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_terminal_setting_host_ip, NULL);
			menu_create_sub_menu(pConnectionSettingsGprs, TR("آی پی سرور", "Manager Connection Host Port"), menu_terminal_setting_host_port, NULL);
			menu_create_sub_menu(pConnectionSettingsGprs, TR("پورت سرور", "Manager Connection Local Port"), menu2_manager_connection_local_port, NULL);
			menu_create_sub_menu(pConnectionSettingsGprs, TR("پورت محلی", "Manager Connection APN"), menu2_manager_connection_apn, NULL);
			menu_create_sub_menu(pConnectionSettingsGprs, TR("ای پی ان", "Manager Connection SSL"), menu2_manager_connection_ssl, NULL);
		}
		pConnectionSettingsTel = menu_create_sub_menu(pConnectionSettings, TR("نوع اتصال", "Connection Type Modem"), NULL, NULL);
		{
			menu_create_sub_menu(pConnectionSettingsTel, TR("تغییر یافت", "Manager Connection Dialup Phone Number"), menu_terminal_config_change_hdlc_tel1, NULL);
			menu_create_sub_menu(pConnectionSettingsTel, TR("شماره تلفن 1", "Manager Connection Dialup Phone Number"), menu_change_hdlc_tel2, NULL);
			menu_create_sub_menu(pConnectionSettingsTel, TR("IIN", "Manager Connection Dialup Tone"), menu_change_hdlc_tone, NULL);
			menu_create_sub_menu(pConnectionSettingsTel, TR("خط متصل نمیباشد", "Connect To Management Code"), menu2_connect2_management_code, NULL);
			menu_create_sub_menu(pConnectionSettingsTel, TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), menu2_set_baudrate, NULL);
		}
		pConnectionSettingsLan = menu_create_sub_menu(pConnectionSettings, TR("جی پی آر اس", "Connection Type LAN"), NULL, NULL);
		{
			menu_create_sub_menu(pConnectionSettingsLan, TR("تون یا پالس", "Manager Connection LAN Host IP"), menu_change_lan_host_ip, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("آی پی سرور", "Manager Connection LAN Portno"), menu_change_lan_port_no, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("پورت سرور", "Manager Connection LAN DHCP"), menu_change_lan_dhcp, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("دی اچ سی پی", "Manager Connection LAN Local IP"), menu_change_lan_local_ip, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("سیم لن متصل نمیباشد", "Manager Connection LAN Localportno"), menu_change_lan_local_port_no, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("آی پی محلی", "Manager Connection LAN Gateway"), menu_change_lan_default_gateway, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), menu_change_lan_subnet_mask, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("ای پی ان", "Manager Connection SSL"), menu2_manager_connection_ssl, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
		pConnectionSettingsTel = menu_create_sub_menu(pConnectionSettings, TR("نوع اتصال", "Connection Type Modem"), NULL, NULL);
		{
			menu_create_sub_menu(pConnectionSettingsTel, TR("تغییر یافت", "Manager Connection Dialup Phone Number"), menu_terminal_config_change_hdlc_tel1, NULL);
			menu_create_sub_menu(pConnectionSettingsTel, TR("شماره تلفن 1", "Manager Connection Dialup Phone Number"), menu_change_hdlc_tel2, NULL);
			menu_create_sub_menu(pConnectionSettingsTel, TR("IIN", "Manager Connection Dialup Tone"), menu_change_hdlc_tone, NULL);
			menu_create_sub_menu(pConnectionSettingsTel, TR("خط متصل نمیباشد", "Connect To Management Code"), menu2_connect2_management_code, NULL);
			menu_create_sub_menu(pConnectionSettingsTel, TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), menu2_set_baudrate, NULL);
		}
		pConnectionSettingsLan = menu_create_sub_menu(pConnectionSettings, TR("جی پی آر اس", "Connection Type LAN"), NULL, NULL);
		{
			menu_create_sub_menu(pConnectionSettingsLan, TR("تون یا پالس", "Manager Connection LAN Host IP"), menu_change_lan_host_ip, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("آی پی سرور", "Manager Connection LAN Portno"), menu_change_lan_port_no, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("پورت سرور", "Manager Connection LAN DHCP"), menu_change_lan_dhcp, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("دی اچ سی پی", "Manager Connection LAN Local IP"), menu_change_lan_local_ip, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("سیم لن متصل نمیباشد", "Manager Connection LAN Localportno"), menu_change_lan_local_port_no, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("آی پی محلی", "Manager Connection LAN Gateway"), menu_change_lan_default_gateway, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), menu_change_lan_subnet_mask, NULL);
			menu_create_sub_menu(pConnectionSettingsLan, TR("ای پی ان", "Manager Connection SSL"), menu2_manager_connection_ssl, NULL);
		}
		break;
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		menu_create_sub_menu(pConnectionSettings, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_terminal_setting_host_ip, NULL);
		menu_create_sub_menu(pConnectionSettings, TR("آی پی سرور", "Manager Connection Host Port"), menu_terminal_setting_host_port, NULL);
		menu_create_sub_menu(pConnectionSettings, TR("پورت سرور", "Manager Connection Local Port"), menu2_manager_connection_local_port, NULL);
		menu_create_sub_menu(pConnectionSettings, TR("پورت محلی", "Manager Connection APN"), menu2_manager_connection_apn, NULL);
		menu_create_sub_menu(pConnectionSettings, TR("ای پی ان", "Manager Connection SSL"), menu2_manager_connection_ssl, NULL);
	}
	break;
	}
	res = ui_show_menu(pConnectionSettings);
	menu_destroy_menu(pConnectionSettings);
	return res;
}
menu_result menu_merchant(void) {
	menu_result res = MENU_STAY;
	Menu* merchantMenu;
	screen_clear();
	merchantMenu = menu_create_i18n(I18N_FA_EN("پذیرنده", "Merchant"), NULL, NULL);
	if (!merchantMenu) return MENU_STAY;

	menu_add_sub_i18n(merchantMenu, I18N_FA_EN("گزارشات", "Reports"), menu_transaction_show_reports_menu, NULL);
	{
		Menu* receiptMenu = menu_add_sub_i18n(merchantMenu, I18N_FA_EN("تنظیمات رسید", "Receipt Settings"), NULL, NULL);
		if (receiptMenu) {
			menu_add_sub_i18n(receiptMenu, I18N_FA_EN("رسید مشتری",     "Customer Receipt"), menu_reciept_change_customer_reciept_status, NULL);
			menu_add_sub_i18n(receiptMenu, I18N_FA_EN("رسید پذیرنده",   "Merchant Receipt"), menu_reciept_change_merchant_reciept_status, NULL);
			menu_add_sub_i18n(receiptMenu, I18N_FA_EN("رسید قبض",       "Bill Receipt"),     menu_reciept_change_bill_receipt_status, NULL);
			menu_add_sub_i18n(receiptMenu, I18N_FA_EN("پررنگ کردن چاپ", "Print Contrast"),   menu_reciept_change_reciept_paper_high_light, NULL);
		}
	}
	{
		Menu* shiftMenu = menu_add_sub_i18n(merchantMenu, I18N_FA_EN("مدیریت شیفت", "Shift Management"), NULL, NULL);
		if (shiftMenu) {
			menu_add_sub_i18n(shiftMenu, I18N_FA_EN("وضعیت شیفت",     "Shift Status"),     menu_shift_shift_status, NULL);
			menu_add_sub_i18n(shiftMenu, I18N_FA_EN("چاپ شماره شیفت", "Print Shift No."),  menu_shift_current_shift_number_print_status, NULL);
			menu_add_sub_i18n(shiftMenu, I18N_FA_EN("تغییر شیفت",     "Change Shift"),     menu_shift_change_shift, NULL);
			menu_add_sub_i18n(shiftMenu, I18N_FA_EN("بستن شیفت",      "Reset Shift"),      menu_shift_reset_current_shift, NULL);
			menu_add_sub_i18n(shiftMenu, I18N_FA_EN("حذف کل شیفت‌ها",  "Delete All Shifts"),menu_shift_delete_all_shifts, NULL);
			menu_add_sub_i18n(shiftMenu, I18N_FA_EN("گزارش شیفت‌ها",   "Shift Reports"),    menu_shift_get_reports, NULL);
		}
	}
	menu_add_sub_i18n(merchantMenu, I18N_FA_EN("صدای کلیدها", "Keypad Sound"), menu_keyboard_sound_status, NULL);
	if (deviceModel == DEVICE_MODEL_D210_COLOR) {
		unsigned char terminal_information[32] = { 0 };
		menu_add_sub_i18n(merchantMenu, I18N_FA_EN("حالت خواب", "Sleep Mode"), menu_energy_saving_status, NULL);
		pal_system_get_term_info(terminal_information);
		if (terminal_information[11] != 0) {
			Menu* wifiSettingMenu;
			menu_add_sub_i18n(merchantMenu, I18N_FA_EN("تغییر خودکار شبکه", "Auto Switch Net"), menu_connection_auto_change_status, NULL);
			wifiSettingMenu = menu_add_sub_i18n(merchantMenu, I18N_FA_EN("تنظیمات وای‌فای", "Wi-Fi Settings"), NULL, NULL);
			if (wifiSettingMenu) {
				menu_add_sub_i18n(wifiSettingMenu, I18N_FA_EN("جستجوی شبکه", "Search Wi-Fi"), menu_wifi_search_networks, NULL);
				menu_add_sub_i18n(wifiSettingMenu, I18N_FA_EN("خاموش کردن",  "Turn Off Wi-Fi"), menu_wifi_turn_off, NULL);
			}
		}
	}
	switch (deviceModel) {
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO: {
		Menu* pinPadMenu = menu_add_sub_i18n(merchantMenu, I18N_FA_EN("پین‌پد خارجی", "External PinPad"), NULL, NULL);
		if (pinPadMenu) {
			menu_add_sub_i18n(pinPadMenu, I18N_FA_EN("فعال‌سازی پین‌پد",  "Enable PinPad"),     menu_pinpad_get_pin_remotely_status, NULL);
			menu_add_sub_i18n(pinPadMenu, I18N_FA_EN("کشیدن کارت پین‌پد", "PinPad Card Swipe"), menu_pinpad_swipping_card_status, NULL);
			menu_add_sub_i18n(pinPadMenu, I18N_FA_EN("ورود رمز همزمان",   "Dual PIN Entry"),    menu_pinpad_get_simultaneous_password_status, NULL);
		}
		{
			Menu* calcMenu = menu_add_sub_i18n(merchantMenu, I18N_FA_EN("ماشین حساب", "Calculator"), NULL, NULL);
			if (calcMenu) {
			}
		}
		break;
	}
	default:
		break;
	}
	menu_add_sub_i18n(merchantMenu, I18N_FA_EN("تغییر رمز پذیرنده", "Change Password"), menu_merchant_password_change, NULL);
	menu_add_sub_i18n(merchantMenu, I18N_FA_EN("تغییر زبان",        "Language"),        menu_change_language, NULL);
	{
		Menu* qrSettingMenu = menu_add_sub_i18n(merchantMenu, I18N_FA_EN("تنظیمات QR", "QR Settings"), NULL, NULL);
		if (qrSettingMenu) {
			Menu* qrMobMenu = menu_add_sub_i18n(qrSettingMenu, I18N_FA_EN("شماره موبایل‌ها", "Mobile Numbers"), NULL, NULL);
			if (qrMobMenu) {
			}
		}
	}
	if (0) {}
	{
		Menu* turningMenu = menu_add_sub_i18n(merchantMenu, I18N_FA_EN("نوبت‌دهی", "Queue System"), NULL, NULL);
		if (turningMenu) {
			menu_add_sub_i18n(turningMenu, I18N_FA_EN("وضعیت نوبت‌دهی", "Queue Status"), menu_turning_business_change_status, NULL);
			menu_add_sub_i18n(turningMenu, I18N_FA_EN("بازنشانی نوبت",  "Reset Queue"),  menu_turning_business_reset_turning, NULL);
		}
	}
	res = ui_show_menu(merchantMenu);
	menu_destroy_menu(merchantMenu);
	return res;
}
//===============================================================================================================================================

//===============================================================================================================================================
menu_result menu_supporter(void) {
	if (strcmp(g_testUnitPassword, testUnitPassword) == 0) {
		memset(g_testUnitPassword, 0, sizeof(g_testUnitPassword));
		return menu_test();
	}
	else {
		return menu_support();
	}
}
static char           s_support_test_ip[20] = "185.14.163.42";
static unsigned short s_support_test_port   = 60332;

static menu_result menu_support_set_test_ip(void) {
	ui_support_get_test_ip(s_support_test_ip, sizeof(s_support_test_ip));
	return MENU_STAY;
}

static menu_result menu_support_set_test_port(void) {
	ui_support_get_test_port(&s_support_test_port);
	return MENU_STAY;
}

static menu_result menu_support_run_ping_test(void) {
	ui_support_run_ping_test(s_support_test_ip);
	return MENU_STAY;
}

static menu_result menu_support_run_tcp_test(void) {
	ui_support_run_tcp_test(s_support_test_ip, s_support_test_port);
	return MENU_STAY;
}

menu_result menu_support(void) {
	menu_result res = MENU_STAY;
	Menu* managerMenu;

	screen_clear();
	managerMenu = menu_create_i18n(I18N_FA_EN("پشتیبانی", "Support"), NULL, NULL);
	if (!managerMenu) return MENU_STAY;

	{
		Menu* netDiagMenu = menu_add_sub_i18n(managerMenu, I18N_FA_EN("تست شبکه (پینگ)", "Network Test (Ping)"), NULL, NULL);
		if (netDiagMenu) {
			menu_add_sub_i18n(netDiagMenu, I18N_FA_EN("ورود IP تست",     "Set Test IP"),     menu_support_set_test_ip,   NULL);
			menu_add_sub_i18n(netDiagMenu, I18N_FA_EN("ورود پورت تست", "Set Test Port"),   menu_support_set_test_port, NULL);
			menu_add_sub_i18n(netDiagMenu, I18N_FA_EN("تست پینگ (Ping)",  "Run Ping Test"),   menu_support_run_ping_test, NULL);
			menu_add_sub_i18n(netDiagMenu, I18N_FA_EN("تست اتصال TCP", "Run TCP Test"),   menu_support_run_tcp_test,  NULL);
		}
	}
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("نوع ارتباط",           "Connection Type"),      menu2_manager_connection_type, NULL);
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("تنظیمات ارتباط",       "Connection Settings"),  menu_connection_settings, NULL);
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("پیکربندی",             "Terminal Config"),      menu2_connect2_management, NULL);
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("تغییر پذیرنده",        "Change Merchant"),      menu_terminal_config_change_business_id, NULL);
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("دریافت چند پذیرنده",   "Multi Merchant"),       menu2_get_multi_merchant, NULL);
#ifndef _CFG_TST
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("اتصال به TMS",         "Connect to TMS"),       menu2_connect2_tms, NULL);
#endif
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("بازنشانی برنامه",      "Reset Application"),    menu2_merchant_reset, NULL);
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("تغییر زبان",           "Language"),             menu_change_language, NULL);
	{
		Menu* otherSetting = menu_add_sub_i18n(managerMenu, I18N_FA_EN("سایر تنظیمات", "Other Settings"), NULL, NULL);
		if (otherSetting) {
#ifndef RELEASE
			menu_add_sub_i18n(otherSetting, I18N_FA_EN("حداقل مبلغ چاپ",   "Min Print Amount"),  menu_reciept_minumum_amount_for_print, NULL);
#endif
			menu_add_sub_i18n(otherSetting, I18N_FA_EN("بازنشانی رمز",         "Reset Merchant PIN"), menu2_reset_pass, NULL);
			menu_add_sub_i18n(otherSetting, I18N_FA_EN("چاپ دو خطی پیگیری",    "2-Line Trace Print"), menu2_two_line_on_off, NULL);
			menu_add_sub_i18n(otherSetting, I18N_FA_EN("امضای رسید",           "Receipt Signature"),  menu2_manager_receipt_sign, menu_check_manager_private_password);
			switch (deviceModel) {
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S80_COLOR_GPRS:
			case DEVICE_MODEL_S58_COLOR:
			case DEVICE_MODEL_S58_MONO:
				break;
			default:
				break;
			}
			{
				Menu* secretMenu = menu_add_sub_i18n(otherSetting, I18N_FA_EN("تنظیمات محرمانه", "Secret Settings"), NULL, menu_check_manager_secret_password);
				if (secretMenu) {
					menu_add_sub_i18n(secretMenu, I18N_FA_EN("درصد باتری",      "Battery Level"),     menu_show_battery_percentage, menu_check_manager_secret_password);
					menu_add_sub_i18n(secretMenu, I18N_FA_EN("تنظیم تاریخ و ساعت", "Date & Time"),    menu_change_system_date_time, menu_check_manager_secret_password);
					menu_add_sub_i18n(secretMenu, I18N_FA_EN("نسخه توسعه‌دهنده", "Developer Version"), menu_show_developer_version, menu_check_manager_secret_password);
				}
			}
		}
	}
	menu_add_sub_i18n(managerMenu, I18N_FA_EN("ارسال تاییدیه", "Send Confirmation"), menu_merchant_set_confirmation_transaction_status, NULL);
	if (0) {}

	res = ui_show_menu(managerMenu);
	menu_destroy_menu(managerMenu);
	return res;
}

menu_result menu_transaction_show_reports_menu(void) {
	menu_result res = MENU_STAY;
	Menu* reportsManagementMenu = NULL;
	screen_clear();

	if (terminal_has_business_id() == false) {
		ui_show_terminal_has_no_config();
		screen_clear();
		return res;
	}
	reportsManagementMenu = menu_create_i18n(I18N_FA_EN("گزارشات", "Reports"), NULL, NULL);
	if (!reportsManagementMenu) return res;

	menu_add_sub_i18n(reportsManagementMenu, I18N_FA_EN("آخرین تراکنش",      "Last Transaction"),   menu_transaction_get_report_last_transaction, NULL);
	menu_add_sub_i18n(reportsManagementMenu, I18N_FA_EN("بر اساس شماره",     "By Number"),          menu_transaction_get_report_by_number, NULL);
	menu_add_sub_i18n(reportsManagementMenu, I18N_FA_EN("بر اساس تاریخ",     "By Date & Time"),     menu_transaction_get_report_by_date_time, NULL);
	menu_add_sub_i18n(reportsManagementMenu, I18N_FA_EN("گزارش روزانه",      "Daily Summary"),      menu_transaction_get_report_totally_day, NULL);
	menu_add_sub_i18n(reportsManagementMenu, I18N_FA_EN("شماره پیگیری",      "By Trace Number"),    menu_transaction_get_report_by_trace_number, NULL);
	menu_add_sub_i18n(reportsManagementMenu, I18N_FA_EN("شماره مرجع",        "By Reference No."),   menu_transaction_get_report_by_reference_number, NULL);
	menu_add_sub_i18n(reportsManagementMenu, I18N_FA_EN("گزارش کلی",         "All Transactions"),   menu_transaction_get_report_totally, NULL);
	menu_add_sub_i18n(reportsManagementMenu, I18N_FA_EN("پاک کردن گزارشات",  "Clear All Reports"),  menu_transaction_delete_transactions_totally, NULL);

	res = ui_show_menu(reportsManagementMenu);
	menu_destroy_menu(reportsManagementMenu);
	return res;
}
menu_result menu2_manager_connection_type_short_key(void) {
	menu_result res = MENU_EXIT_ALL;
	Menu* connectionTypeMenu = NULL;
	//===============================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs_shortkey, NULL);
			{
				unsigned char s_term_info[32] = { 0 };
				pal_system_get_term_info(s_term_info);
				if (s_term_info[11] != 0) {
					menu_create_sub_menu(connectionTypeMenu, TR("شناسه اشتباه است", "Connection Type WiFi"), menu_change_connection_type_wifi_shortkey, NULL);
				}
			}
		}
	}
	break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = 1;
			menu_create_sub_menu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs_shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				connectionTypeMenu->selected_index = 1;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				connectionTypeMenu->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				connectionTypeMenu->selected_index = 3;
			}

			menu_create_sub_menu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs_shortkey, NULL);
			menu_create_sub_menu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem_shortkey, NULL);
			menu_create_sub_menu(connectionTypeMenu, TR("جی پی آر اس", "Connection Type LAN"), menu_change_connection_type_lan_shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem_shortkey, NULL);
			menu_create_sub_menu(connectionTypeMenu, TR("جی پی آر اس", "Connection Type LAN"), menu_change_connection_type_lan_shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	{
		connectionTypeMenu = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem_shortkey, NULL);
			menu_create_sub_menu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs_shortkey, NULL);
		}
	}
		break;
	}
	//===============================================================================================

	res = ui_show_menu(connectionTypeMenu);
	menu_destroy_menu(connectionTypeMenu);
	return MENU_EXIT_ALL;
}
menu_result menu2_manager_connection_type(void) {
	menu_result res = MENU_STAY;
	Menu* pManagerConnectionType=NULL;
	screen_clear();

	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
		pManagerConnectionType = menu_create_i18n(I18N_FA_EN("نوع ارتباط", "Connection Type"), NULL, NULL);
		if (pManagerConnectionType) {
			unsigned char s_term_info[32] = { 0 };
			pManagerConnectionType->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_add_sub_i18n(pManagerConnectionType, I18N_FA_EN("سیم‌کارت (GPRS)", "GPRS (SIM)"), menu_change_connection_type_gprs, NULL);
			pal_system_get_term_info(s_term_info);
			if (s_term_info[11] != 0) {
				menu_add_sub_i18n(pManagerConnectionType, I18N_FA_EN("وای‌فای (Wi-Fi)", "Wi-Fi"), menu_change_connection_type_wifi, NULL);
			}
		}
		break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		pManagerConnectionType = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			pManagerConnectionType->selected_index = 1;
			menu_create_sub_menu(pManagerConnectionType, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS: 
	{
		pManagerConnectionType = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				pManagerConnectionType->selected_index = 1;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				pManagerConnectionType->selected_index = 3;
			}

			menu_create_sub_menu(pManagerConnectionType, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs, NULL);
			menu_create_sub_menu(pManagerConnectionType, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem, NULL);
			menu_create_sub_menu(pManagerConnectionType, TR("جی پی آر اس", "Connection Type LAN"), menu_change_connection_type_lan, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		pManagerConnectionType = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 1;
			}
			else {
				pManagerConnectionType->selected_index = 1;//danger
			}
			menu_create_sub_menu(pManagerConnectionType, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem, NULL);
			menu_create_sub_menu(pManagerConnectionType, TR("جی پی آر اس", "Connection Type LAN"), menu_change_connection_type_lan, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
		pManagerConnectionType = menu_create_menu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 1;
			}
			else {
				pManagerConnectionType->selected_index = 1;//danger
			}
			menu_create_sub_menu(pManagerConnectionType, TR("نوع اتصال", "Connection Type Modem"), menu_change_connection_type_modem, NULL);
			menu_create_sub_menu(pManagerConnectionType, TR("تلفن", "Connection Type GPRS"), menu_change_connection_type_gprs, NULL);
		}
		break;
	}
	res = ui_show_menu(pManagerConnectionType);
	menu_destroy_menu(pManagerConnectionType);
	return res;
}


menu_result menu_shift_get_report_current_shift(void) {

	merchant_show_current_shift();
	return MENU_STAY;
}
menu_result menu_shift_get_reports(void) {
	menu_result res = MENU_STAY;
	Menu* shiftsReportsMenu;

	shiftsReportsMenu = menu_create_menu(TR("کاربری", "Shift Report Type"), NULL, NULL);
	{
		menu_create_sub_menu(shiftsReportsMenu, TR("پرداخت قبض", "Current Shift"), menu_shift_get_report_current_shift, NULL);
		menu_create_sub_menu(shiftsReportsMenu, TR("گزارش شیفت های قبلی", "Shift Report"), menu_shift_get_report_by_number, NULL);
		menu_create_sub_menu(shiftsReportsMenu, TR("عدم دسترسی مجاز", "Shift Report All"), menu_shift_get_report_by_date, NULL);
	}

	res = ui_show_menu(shiftsReportsMenu);
	menu_destroy_menu(shiftsReportsMenu);
	return res;
}
//==================================================================================================
menu_result menu_apn_set_apn_for_mci(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "MCINET");
	terminal_config_save_file();


	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
	net_cleanup();
	net_init();
	return MENU_EXIT_ALL;
}
menu_result menu_apn_set_apn_for_mtn(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "MTNIRANCELL");
	terminal_config_save_file();


	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
	net_cleanup();
	net_init();
	return MENU_EXIT_ALL;
}
menu_result menu_apnset_apn_for_rightel(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "RIGHTEL");
	terminal_config_save_file();


	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
	net_cleanup();
	net_init();
	return MENU_EXIT_ALL;
}
menu_result menu_apn_set_apn_for_iran_kish(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "KICCC");
	terminal_config_save_file();
	ui_show_dialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
	net_cleanup();
	net_init();
	return MENU_EXIT_ALL;
}
menu_result menu_apn_set_apn_from_user(void) {
	terminal_change_connection_apn();
	return MENU_EXIT_ALL;
}
void menu_apn_set_apn(void) {
	Menu* menuForSettingApn = menu_create_i18n(I18N_FA_EN("تنظیمات APN", "APN Settings"), NULL, NULL);
	if (!menuForSettingApn) return;
	menu_add_sub_i18n(menuForSettingApn, I18N_FA_EN("ایران کیش", "IranKish (KICCC)"), menu_apn_set_apn_for_iran_kish, NULL);
	menu_add_sub_i18n(menuForSettingApn, I18N_FA_EN("همراه اول", "MCI (mcinet)"),     menu_apn_set_apn_for_mci, NULL);
	menu_add_sub_i18n(menuForSettingApn, I18N_FA_EN("ایرانسل",   "Irancell (MTN)"),   menu_apn_set_apn_for_mtn, NULL);
	menu_add_sub_i18n(menuForSettingApn, I18N_FA_EN("رایتل",     "RighTel"),          menu_apnset_apn_for_rightel, NULL);
	menu_add_sub_i18n(menuForSettingApn, I18N_FA_EN("سایر",      "Other / Custom"),   menu_apn_set_apn_from_user, NULL);
	ui_show_menu(menuForSettingApn);
	menu_destroy_menu(menuForSettingApn);
}
//market=============================================================================================
menu_result menu_customer_market0(void) {
	memset(fixedAmount, 0, sizeof(fixedAmount));
	fixedOtherAmount = true;

	return MENU_EXIT_ALL;
}
//Gas==================================================
//============================================================================================================
//============================================================================================================
menu_result menu_customer_business_turning_turn_to_customer() {
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
		++terminalConfig.businessSetting.turningRatingsSetting.current_turn;
		terminal_config_save_file();
		customer_turning_print_current_turn_for_customer();
		break;
	case false:
		break;
	}
	return MENU_STAY;
}
menu_result menu_customer_business_turning_reset_turning() {
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
	{
		if (menu_check_terminal_password(TR("ریست نوبتدهی نانوایی", "Turning"))) {
			if (ui_confirm_reseting_turning() == true) {
				show_message_box(TR("نوبتدهی", "Reset Turning"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
				terminalConfig.businessSetting.turningRatingsSetting.current_turn = 0;
				terminal_config_save_file();
			}
		}
	}
	break;
	case false:
	{
	}
	break;
	}
	return MENU_STAY;
}
menu_result menu_turning_business_reset_turning(void) {
	
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
	{
		if (ui_confirm_reseting_turning() == true) {
			terminalConfig.businessSetting.turningRatingsSetting.current_turn = 0;
			terminal_config_save_file();
			show_message_box(TR("نوبتدهی", "Reset Turning"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_ANY_KEY);
		}
	}
	break;
	case false:
	{
	}
	break;
	}
	screen_clear();
	return MENU_STAY;
}
bool font_special_device_model() {
	if (deviceModel == DEVICE_MODEL_S910_MONO) {
		return true;
	}
	else {
		return false;
	}
}

menu_result menu_change_system_date_time(void) {
	//if (ui_setSystemDateTime()) {
	//	terminalConfig_saveFile();
	//}
	LOG_DBG(LOG_MOD_EVENT, "test");
	event_management_detect_time_connect_to_configuration_server(NULL, "{firstTimeStatus: true}");
	return MENU_STAY;
}

menu_result menu_show_developer_version(void) {
	ui_show_developer_version();
	return MENU_STAY;
}

