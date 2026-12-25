#include "app/menu/raster_view.h"
#include "app/i18n/text.h"
#include "app/terminal/followup_queue.h"
#include "app/customer/customer.h"
#include "app/startup/event_management.h"
#include "hps/string/hps_fixed_str.h"
#include "pal/net/pal_network_io.h"

#include "app/menu/menu.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/cstr.h"
#include "pal/device/pal_system.h"
#include "hps/container/hps_containers.h"

enum {
    MENU_INPUT_TEXT_CAP = 12,
    MENU_SERVICE_PIN_CAP = 5,
    MENU_USER_PIN_CAP = 4,
    MENU_DATETIME_TEXT_CAP = 20
};

hps_cstr_define(g_DirectChargeMobileNo, MENU_INPUT_TEXT_CAP);
hps_cstr_define(g_DirectChargeAmount, MENU_INPUT_TEXT_CAP);
simcard_operator g_OperatorType;
int g_oil_type = 0;
topup_type g_TopUptype;

/* ==========================================================================
 * Zero-Heap Static Memory Pool for Menu Tree Nodes (replaces malloc/free)
 * ========================================================================== */
#define MENU_POOL_CAPACITY  128u
HPS_MEMPOOL_DEFINE(menu_pool, Menu, MENU_POOL_CAPACITY)

static Menu* menu_alloc_node(menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	Menu *menu;
    if ((action_obj == NULL) != (action_size == 0u) ||
        (guard_obj == NULL) != (guard_size == 0u) ||
        (!action && action_obj) || (!guard && guard_obj)) {
        return NULL;
    }
    menu = (Menu *)menu_pool_malloc(sizeof(Menu));
	if (!menu) {
		hps_mempool_stats st = menu_pool_stats();
		LOG_ERR(LOG_MOD_CUSTOMER,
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
	menu->action = action;
	menu->guard = guard;
    menu->action_obj = action_obj;
    menu->action_size = action_size;
    menu->guard_obj = guard_obj;
    menu->guard_size = guard_size;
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
	hps_cstr_copy_padded(outBuf, menu->i18n.has_text ? lang_resolve(&menu->i18n.text) : menu->title,
	        outCap - 1u);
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
bool menu_validate_guard(const menu_t *menu)
{
    return menu && (!menu->guard || menu->guard(menu->guard_obj, menu->guard_size));
}
bool menu_validate_gaurd(menu_t *menu)
{
    return menu_validate_guard(menu);
}
menu_result_t menu_action(menu_t *menu)
{
    return (menu && menu->action)
        ? menu->action(menu->action_obj, menu->action_size) : MENU_STAY;
}
menu_t* menu_get_submenu(menu_t* menu) {
	if (!menu || menu->selected_index < 1 || menu->selected_index > menu->submenu.length)
        return NULL;
    return menu->submenu.data[menu->selected_index - 1];

}
//=====================================================================


static menu_result menu_set_lang_persian(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	lang_set(LANG_FA);
	g_terminal_options.display.language = (uint8_t)LANG_FA;
	terminal_config_save_file();
	LOG_INFO(LOG_MOD_CONFIG, "Language switched to Persian (fa)");
	return MENU_STAY;
}

static menu_result menu_set_lang_english(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	lang_set(LANG_EN);
	g_terminal_options.display.language = (uint8_t)LANG_EN;
	terminal_config_save_file();
	LOG_INFO(LOG_MOD_CONFIG, "Language switched to English (en)");
	return MENU_STAY;
}

menu_result menu_change_language(void *obj, size_t obj_size) {
	menu_result res = MENU_STAY;
	Menu* langMenu = menu_create_i18n(TXT_ITEM(LANGUAGE), NULL, NULL, 0u, NULL, NULL, 0u);
	if (!langMenu) return MENU_STAY;
	langMenu->selected_index = (lang_get() == LANG_EN) ? 2 : 1;
	menu_add_sub_text(langMenu, lang_native_name(LANG_FA),   menu_set_lang_persian, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_text(langMenu, lang_native_name(LANG_EN), menu_set_lang_english, obj, obj_size, NULL, NULL, 0u);
	res = ui_show_menu(langMenu);
	menu_destroy_menu(langMenu);
	return res;
}

bool ui_change_minimum_amount_for_print(void) {
	hps_cstr_define(sz_amount, MENU_INPUT_TEXT_CAP);
	hps_cstr_define(pAmount, MENU_INPUT_TEXT_CAP);
	hps_cstr_define(input, MENU_INPUT_TEXT_CAP);
	int n_l = 0;

    
	while (true) {

		terminal_config_get_minimum_amount_for_print(pAmount);
		if (hps_cstr_to_int(pAmount) != 0) {
			hps_cstr_format_unbounded(input, "%d", hps_cstr_to_int(pAmount));
		}
		keyboard_clear_buffer();

		screen_clear();
	

		switch (screen_is_color()) {
		case true:
			show_message_box(TXT(MINIMUM_RECEIPT_AMOUNT), NULL, NULL, UNKHOWN, NULL);
			display_show_text_center_new(2, TXT(MINIMUM_RECEIPT_AMOUNT));
			display_show_text_center_new(3, TXT(RIAL));
			n_l = 4;
			break;
		case false:
			show_message_box(TXT(MINIMUM_RECEIPT_AMOUNT), TXT(RIAL), NULL, UNKHOWN, NULL);
			n_l = 3;
			break;
		}
		switch (screen_is_color()) {
		case true:
			font_select_display_raw(FONT_SIZE_32_BOLD);
			break;
		case false:
			break;
		}

		if (ui_get_number_new(input, 12, n_l, false, true, false, false)) {
			int len = hps_cstr_length(input);
			hps_cstr_copy_unbounded(sz_amount, "000000000000");
			if (len > 0) {
				hps_memcpy(sz_amount + (12 - len), input, len);
				hps_cstr_copy_unbounded(input, sz_amount);
			}
			switch (screen_is_color()) {
			case true:
				font_select_display_raw(FONT_SIZE_08);
				break;
			case false:
				break;
			}
			if (hps_cstr_to_int(input) < MINIMUM_AMOUNT_TO_PRINT) {
				show_message_box(TXT(AMOUNT_IS_BELOW_THE_MINIMUM), NULL, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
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
		font_select_display_raw(FONT_SIZE_08);
		break;
	case false:
		break;
	}
	return false;
}

void menu_display_main_menu_for_mono_devices(void) {	
	Menu* menu = menu_create_menu(TXT(MAIN_MENU), NULL, NULL, 0u, NULL, NULL, 0u);
	if (menu != NULL) {
		{
			menu_create_sub_menu(menu, TXT(CUSTOMER), menu_show_customer_menu_before_getting_card_track2, NULL, 0u, NULL, NULL, 0u);
			menu_create_sub_menu(menu, TXT(MERCHANT), menu_merchant, NULL, 0u, &get_terminal_password, NULL, 0u);
			menu_create_sub_menu(menu, TXT(SUPPORT), menu_supporter, NULL, 0u, &get_manager_password, NULL, 0u);
		}
		ui_show_menu(menu);
		menu_destroy_menu(menu);
	}
}
void menu_display_main_menu_for_color_devices(void) {
	menu_result menuFunction = MENU_STAY;

GoBack:
	timer_start(&g_menu_timer);
	screen_clear();
	font_select_default_screen();
	ui_dialog_lines_t udl = ui_dialog_lines_make(0);
	screen_show_string_on_center(0, TXT(MAIN_MENU));
	screen_show_string_on_center(1, TXT(MSG_1_CUSTOMER));
	screen_show_string_on_center(2, TXT(MSG_2_MERCHANT));
	screen_show_string_on_center(3, TXT(MSG_3_SUPPORT));
	screen_show_string_on_center(4, TXT(MSG_4_POWER_OFF));
	//	ui_dialog_lines_add
	while (!timer_is_timed_out(&g_menu_timer)) {
		char key_pressed_by_user = -1;
		if (!(key_pressed_by_user = keyboard_get_key())) {
			timer_create_delay(100);
			continue;
		}

		switch (key_pressed_by_user) {
		case KBD_KEY1: 
			menuFunction = menu_show_customer_menu_before_getting_card_track2(NULL, 0u);
			if (menuFunction == MENU_STAY) {
				goto GoBack;
			}
		break;

		case KBD_KEY2:
			if (menu_check_terminal_password(NULL)) {
				menuFunction = menu_merchant(NULL, 0u);
				if (menuFunction == MENU_STAY) {
					goto GoBack;
				}
			}
			else {
				goto GoBack;
			}
			break;

		case KBD_KEY3:
			if (menu_check_manager_dynamic_password(NULL)) {
				menuFunction = menu_supporter(NULL, 0u);
				if (menuFunction == MENU_STAY) {
					goto GoBack;
				}
			}
			else {
				goto GoBack;
			}
			break;

		case KBD_KEY4:
			switch (screen_is_color()) {
			case true:
				if (ui_show_dialog(DIALOG_CANCEL_OK, 1, TXT(TURN_OFF_TERMINAL))) {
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
Menu* menu_create_i18n(i18n_text_t title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	Menu* menu = menu_alloc_node(action, action_obj, action_size, guard, guard_obj, guard_size);
	if (!menu) return NULL;
	menu->i18n.text = title;
	menu->i18n.has_text = true;
	hps_cstr_copy_padded(menu->title, lang_resolve(&menu->i18n.text), sizeof(menu->title) - 1u);
	return menu;
}
Menu* menu_add_sub_i18n(Menu* parent, i18n_text_t title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	return menu_attach_sub_node(parent, menu_create_i18n(title, action, action_obj, action_size, guard, guard_obj, guard_size));
}
Menu* menu_create_text(const char* utf8Title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	Menu* menu = menu_alloc_node(action, action_obj, action_size, guard, guard_obj, guard_size);
	if (!menu) return NULL;
	menu->i18n.has_text = false;
	if (utf8Title) {
		hps_cstr_copy_padded(menu->title, utf8Title, sizeof(menu->title) - 1u);
	}
	return menu;
}
Menu* menu_add_sub_text(Menu* parent, const char* utf8Title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	return menu_attach_sub_node(parent, menu_create_text(utf8Title, action, action_obj, action_size, guard, guard_obj, guard_size));
}
Menu* menu_create_menu(const char* title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	Menu* menu = menu_alloc_node(action, action_obj, action_size, guard, guard_obj, guard_size);
	intptr_t code = (intptr_t)title;
	int line = 5;
	if (!menu) return NULL;
	if ((-line) <= code && code <= (-1)) {
		hps_cstr_copy_padded(menu->title, (char*)g_terminal_sharings[-1 - (int)code].u_name, MENU_TITLE_LENGTH);
		font_convert_legacy_text(menu->title, -1, true);
	}
	else if ((-(line * 2)) <= code && code <= (-(line + 1))) {
		font_convert_legacy_text(menu->title, -1, true);
	}
	else if ((-(line * 7)) <= code && code <= (-((line * 2) + 1))) {
		font_convert_legacy_text(menu->title, -1, true);
	}
	else if ((-120) <= code && code <= (-100)) {
		hps_cstr_define(amount_market, 12);
		hps_cstr_define(sz_display_number, 31);
		hps_cstr_define(tmp_utf8, 47);
		common_thousands_group(amount_market, sz_display_number);
		hps_cstr_format(tmp_utf8, sizeof(tmp_utf8), "%s %s", sz_display_number, TXT(RIAL));
		hps_cstr_copy_padded(menu->title, tmp_utf8, sizeof(menu->title) - 1u);
	}
	else if (title != NULL) {
		hps_cstr_copy_padded(menu->title, title, sizeof(menu->title) - 1u);
	}
	menu->title[sizeof(menu->title) - 1u] = '\0';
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
Menu* menu_create_sub_menu(Menu* parent, const char* title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	return menu_attach_sub_node(parent, menu_create_menu(title, action, action_obj, action_size, guard, guard_obj, guard_size));
}
Menu* menu_create_legacy_cp1256(char* title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	Menu* menu = menu_alloc_node(action, action_obj, action_size, guard, guard_obj, guard_size);
	if (!menu) return NULL;
	if (title) {
		font_convert_legacy_text(title, -1, true);
		hps_cstr_copy_padded(menu->title, title, MENU_TITLE_LENGTH);
		menu->title[sizeof(menu->title) - 1u] = '\0';
	}
	return menu;
}
Menu* menu_add_sub_legacy_cp1256(Menu* parent, char* title, menu_action_fn_t action, void *action_obj, size_t action_size,
    menu_guard_fn_t guard, void *guard_obj, size_t guard_size) {
	return menu_attach_sub_node(parent, menu_create_legacy_cp1256(title, action, action_obj, action_size, guard, guard_obj, guard_size));
}
//==================================================================================================
void menu_show_customer_menu_after_getting_card_track2(char* inputMagneticCardTrack2) {
	int input_magnetic_card_track2_length = hps_cstr_length(inputMagneticCardTrack2);
	if (0 > input_magnetic_card_track2_length || input_magnetic_card_track2_length > 37) {
		return;
	}
	g_connect_to_management = 0;//danger
	hps_cstr_copy_unbounded(customer_magnetic_card_track2, inputMagneticCardTrack2);
	menu_customer_show_menu(NULL, 0u);
	magnetic_card_reader_try_read(NULL);
}

menu_result menu_show_customer_menu_before_getting_card_track2(void *obj, size_t obj_size) {
	//-----------------------------------------------------------------------------------------------------------------------------
	{
		bool send_reversal_status = true;
		if (terminal_has_pending_transactions()) {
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
	return menu_customer_show_menu(obj, obj_size);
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
static menu_result menu_venon_register(void *obj, size_t obj_size)
{
    (void)obj;
    (void)obj_size;
    (void)customer_venon_register();
    return MENU_EXIT_ALL;
}

static menu_result menu_venon_purchase(void *obj, size_t obj_size)
{
    (void)obj;
    (void)obj_size;
    timer_set_time_out(&g_menu_timer, 30 SECONDS);
    (void)customer_venon_purchase();
    return MENU_EXIT_ALL;
}

static menu_result menu_venon(void *obj, size_t obj_size)
{
    const unsigned short previous = timer_get_time_out(&g_menu_timer);
    menu_result result = MENU_STAY;
    Menu *menu = menu_create_menu(TXT(VENON), NULL, NULL, 0u, NULL, NULL, 0u);
    if (!menu ||
        !menu_create_sub_menu(menu, TXT(VENON_REGISTER), menu_venon_register, obj, obj_size, NULL, NULL, 0u) ||
        !menu_create_sub_menu(menu, TXT(PURCHASE), menu_venon_purchase, obj, obj_size, NULL, NULL, 0u)) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(MENU_MEMORY_FULL));
    } else {
        timer_set_time_out(&g_menu_timer, 5 SECONDS);
        result = ui_show_menu(menu);
        timer_set_time_out(&g_menu_timer, previous);
    }
    menu_destroy_menu(menu);
    return result;
}

menu_result menu_customer_show_menu(void *obj, size_t obj_size) {	
	menu_result menuFunctionResult = MENU_EXIT_ALL;
	int ret = -1;
	Menu* customerMenu = NULL;
	//-----------------------------------------------------------------------------------------------------------------------------
	g_oil_type = 0;
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!terminal_is_provisioned()) {
		LOG_WARN(LOG_MOD_EVENT, "Customer menu unavailable: main_ids=%d working_keys=%d",
		         (int)terminal_has_business_id(), (int)terminal_config_has_working_keys());
		ui_show_terminal_has_no_config();
		goto cleanup;
	}

	switch (battery_is_ready_for_transaction())	{
	case true:
		break;
	case false:
		show_message_box(TXT(LOW_BATTERY), TXT(TERMINAL_BATTERY), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
		break;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (g_device_model) {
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
			show_message_box(TXT(COULD_NOT_CONNECT), NULL, MB_WARRNING, TOP, NULL);
			timer_start(&g_menu_timer);
			if (keyboard_wait_for_pending_key(&g_menu_timer) == '\0') {
				goto cleanup;
			}
			goto cleanup;
			break;

		case CONNECTION_TYPE_HDLC:
		case CONNECTION_TYPE_LAN:
			ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC ? TXT(NO_TELEPHONE_LINE) : TXT(NETWORK_UNAVAILABLE));
			break;

		case CONNECTION_TYPE_WIFI:
            ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(WI_FI_DISCONNECTED));
            break;

		default:
			break;
		}

		//if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		//	showMessageBox("Can Not Connect", NULL, MB_WARRNING, TOP, NULL   );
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
		//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? "Error No Line Found" : "Error No Network Found");
		//}

		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!(customerMenu = menu_create_menu(TXT(CUSTOMER), NULL, NULL, 0u, NULL, NULL, 0u))) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(MENU_MEMORY_FULL));
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
#ifdef _PARMISS
	if (!g_terminal_menu_status[MENU_PRIVILEGE_OF_SALE_INDEX]) {
	}
#else
	if (g_terminal_menu_status[MENU_PRIVILEGE_OF_SALE_INDEX] == MENU_STATUS_SALE_ACTIVE || g_terminal_menu_status[MENU_PRIVILEGE_OF_SALE_INDEX] == 3) {
		{
			menu_create_sub_menu(customerMenu, TXT(PURCHASE), menu_customer_purchase_normal, obj, obj_size, NULL, NULL, 0u);
            if (!menu_create_sub_menu(customerMenu, TXT(VENON), menu_venon,
                                      obj, obj_size, NULL, NULL, 0u)) goto cleanup;
		}
	}
#endif
	//-----------------------------------------------------------------------------------------------------------------------------

	if (g_terminal_menu_status[MENU_PRIVILEGE_OF_SHARING_INDEX] == MENU_STATUS_SHARING_ACTIVE) {
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (g_terminal_menu_status[MENU_PRIVILEGE_OF_SPECIAL_PROJECTS_INDEX] == MENU_STATUS_SPECIAL_SERVICES_ACTIVE) {
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (g_terminal_menu_status[MENU_PRIVILEGE_OF_BALANCE_INDEX] == MENU_STATUS_BALANCE_ACTIVE) {
		menu_create_sub_menu(customerMenu, TXT(BALANCE_INQUIRY), menu_customer_get_balance, obj, obj_size, NULL, NULL, 0u);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (g_terminal_menu_status[MENU_PRIVILEGE_OF_BILL_INDEX] == MENU_STATUS_BILL_PAYMENT_ACTIVE) {
		menu_create_sub_menu(customerMenu, TXT(BILL_PAYMENT), menu_customer_pay_bill, obj, obj_size, NULL, NULL, 0u);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (g_terminal_menu_status[MENU_PRIVILEGE_OF_CHARGE_INDEX] == MENU_STATUS_CHARGE_ACTIVE) {
		Menu* chargeMenu = NULL;
		if (!(chargeMenu = menu_create_sub_menu(customerMenu, TXT(MOBILE_TOP_UP), NULL, NULL, 0u, NULL, NULL, 0u))) {
			goto cleanup;
		}
		//=========================================================================================================================
		{
			Menu* directChargeMenu;
			if (!(directChargeMenu = menu_create_sub_menu(chargeMenu, TXT(DIRECT_TOP_UP), NULL, NULL, 0u, NULL, NULL, 0u))) {
				goto cleanup;
			}
			{
				{
					Menu* directChargeOfMciMenu = NULL;
					if (!(directChargeOfMciMenu = menu_create_sub_menu(directChargeMenu, TXT(MCI), NULL, NULL, 0u, NULL, NULL, 0u))) {
						goto cleanup;
					}
					menu_create_sub_menu(directChargeOfMciMenu, TXT(STANDARD_TOP_UP), menu_show_customer_direct_charge_normal_mci, obj, obj_size, NULL, NULL, 0u);

				}
				{
					Menu* directChargeOfMtnMenu = NULL;
					if (!(directChargeOfMtnMenu = menu_create_sub_menu(directChargeMenu, TXT(IRANCELL), NULL, NULL, 0u, NULL, NULL, 0u))) {
						goto cleanup;
					}
					menu_create_sub_menu(directChargeOfMtnMenu, TXT(STANDARD_TOP_UP), menu_show_customer_direct_charge_normal_mtn, obj, obj_size, NULL, NULL, 0u);
					menu_create_sub_menu(directChargeOfMtnMenu, TXT(IRANCELL_SPECIAL_TOP_UP), menu_show_customer_direct_charge_wonderful, obj, obj_size, NULL, NULL, 0u);

				}
				{
					Menu* directChargeOfRightelMenu = NULL;
					if (!(directChargeOfRightelMenu = menu_create_sub_menu(directChargeMenu, TXT(RIGHTEL), NULL, NULL, 0u, NULL, NULL, 0u))) {
						goto cleanup;
					}
					menu_create_sub_menu(directChargeOfRightelMenu, TXT(STANDARD_TOP_UP), menu_show_customer_direct_charge_normal_rtl, obj, obj_size, NULL, NULL, 0u);
					menu_create_sub_menu(directChargeOfRightelMenu, TXT(RIGHTEL_SPECIAL_TOP_UP), menu_show_customer_direct_charge_sensational, obj, obj_size, NULL, NULL, 0u);
				}
			}
		}
		//=========================================================================================================================
		{		
			Menu* normalChargeMenu;
			if (!(normalChargeMenu = menu_create_sub_menu(chargeMenu, TXT(VOUCHER_RECHARGE), NULL, NULL, 0u, NULL, NULL, 0u))) {
				goto cleanup;
			}
			{
				{
					Menu* normalChargeOfMciMenu = NULL;
					if (!(normalChargeOfMciMenu = menu_create_sub_menu(normalChargeMenu, TXT(MCI), NULL, NULL, 0u, NULL, NULL, 0u))) {
						goto cleanup;
					}
					{
						////1000 and 2000 tomans charge has removed by MCI operator, therefore this menu must be removed
						//menu_createSubMenu(normalChargeOfMciMenu, "Customer Mobile Top-Up Irancell 10000", menu_normalChargeOfMci10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMciMenu, "Customer Mobile Top-Up Irancell 20000", menu_normalChargeOfMci20000Rials, NULL);
						menu_create_sub_menu(normalChargeOfMciMenu, TXT(MSG_50_000_RIAL), menu_normal_charge_of_mci50000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfMciMenu, TXT(MSG_100_000_RIAL), menu_normal_charge_of_mci100000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfMciMenu, TXT(MSG_200_000_RIAL), menu_normal_charge_of_mci200000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfMciMenu, TXT(MSG_500_000_RIAL), menu_normal_charge_of_mci500000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfMciMenu, TXT(MSG_1_000_000_RIAL), menu_normal_charge_of_mci1000000_rials, obj, obj_size, NULL, NULL, 0u);
					}
				}
				{
					Menu* normalChargeOfMtnMenu = NULL;
					if (!(normalChargeOfMtnMenu = menu_create_sub_menu(normalChargeMenu, TXT(IRANCELL), NULL, NULL, 0u, NULL, NULL, 0u))) {
						goto cleanup;
					}
					{
						//menu_createSubMenu(normalChargeOfMtnMenu, "Customer Mobile Top-Up Irancell 10000", menu_normalChargeOfMtn10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, "Customer Mobile Top-Up Irancell 20000", menu_normalChargeOfMtn20000Rials, NULL);
						menu_create_sub_menu(normalChargeOfMtnMenu, TXT(MSG_50_000_RIAL), menu_normal_charge_of_mtn50000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfMtnMenu, TXT(MSG_100_000_RIAL), menu_normal_charge_of_mtn100000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfMtnMenu, TXT(MSG_200_000_RIAL), menu_normal_charge_of_mtn200000_rials, obj, obj_size, NULL, NULL, 0u);
						//menu_createSubMenu(normalChargeOfMtnMenu, "Customer Mobile Top-Up Irancell 500000", menu_normalChargeOfMtn500000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, "Customer Mobile Top-Up Irancell 1000000", menu_normalChargeOfMtn1000000Rials, NULL);
					}
				}
				{
					Menu* normalChargeOfRightelMenu = NULL;
					if (!(normalChargeOfRightelMenu = menu_create_sub_menu(normalChargeMenu, TXT(RIGHTEL), NULL, NULL, 0u, NULL, NULL, 0u))) {
						goto cleanup;
					}
					{
						//menu_createSubMenu(normalChargeOfRightelMenu, "Customer Mobile Top-Up Irancell 10000", menu_normalChargeOfRightel10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfRightelMenu, "Customer Mobile Top-Up Irancell 20000", menu_normalChargeOfRightel20000Rials, NULL);
						menu_create_sub_menu(normalChargeOfRightelMenu, TXT(MSG_50_000_RIAL), menu_normal_charge_of_rightel50000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfRightelMenu, TXT(MSG_100_000_RIAL), menu_normal_charge_of_rightel100000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfRightelMenu, TXT(MSG_200_000_RIAL), menu_normal_charge_of_rightel200000_rials, obj, obj_size, NULL, NULL, 0u);
						menu_create_sub_menu(normalChargeOfRightelMenu, TXT(MSG_500_000_RIAL), menu_normal_charge_of_rightel500000_rials, obj, obj_size, NULL, NULL, 0u);
					}
				}
				//=================================================================================================================
			}
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (g_terminal_menu_status[MENU_PRIVILEGE_OF_PURCHASE_WITH_ID_INDEX] == MENU_STATUS_PURCHASE_WITH_ID_ACTIVE) {
		menu_create_sub_menu(customerMenu, TXT(PURCHASE_WITH_ID),
		                     menu_customer_purchase_with_id, obj, obj_size, NULL, NULL, 0u);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	//-----------------------------------------------------------------------------------------------------------------------------
	{
		int index_title = -6;
		int i = 0;
		int count = 5;
		int j = 0;

		Menu* charityMenu = NULL;

		for (i = 0; i < count; i++) {
			j = (count * i) * -1;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	screen_clear();
	menuFunctionResult = ui_show_menu(customerMenu);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (m_auto_change_connection == true && terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
		terminal_config_set_connection_type(CONNECTION_TYPE_WIFI);
		pal_net_set_route(PAL_NET_ROUTE_WIFI);
		terminal_config_save_file();
		m_auto_change_connection = false;
	}
	else if (m_auto_change_connection == true && terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) {
		terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
		pal_net_set_route(PAL_NET_ROUTE_CELLULAR);
		terminal_config_save_file();
		m_auto_change_connection = false;
	}
	menu_destroy_menu(customerMenu);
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
menu_result menu_change_connection_type_modem_test_unit(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	//backup_connectionType
	unsigned char connection_type;
	bool connection_should_change = true;


	connection_type = terminal_config_get_connection_type();
	
	if (connection_type == CONNECTION_TYPE_HDLC) {
		connection_should_change = false;
	}

	if (connection_should_change == true) {
		merchant_change_connection_type(CONNECTION_TYPE_HDLC);
	}

	beh_reset_status_bar();
    test_unit_purchase(true);


	if (connection_should_change == true) {
		terminal_config_set_connection_type(connection_type);
	}

	terminal_config_save_file();
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_lan_test_unit(void *obj, size_t obj_size)  {
    (void)obj; (void)obj_size;
	//backup_connectionType
	unsigned char connection_type;
	bool connection_should_change = true;

	connection_type = terminal_config_get_connection_type();

	if (connection_type == CONNECTION_TYPE_LAN) {
		connection_should_change = false;
	}

	if (connection_should_change == true) {
		merchant_change_connection_type(CONNECTION_TYPE_LAN);
	}

	beh_reset_status_bar();
	test_unit_purchase(true);

	if (connection_should_change == true) {
		terminal_config_set_connection_type(connection_type);
	}

	terminal_config_save_file();
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_gprs_test_unit(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	//backup_connectionType
	unsigned char connection_type;
	int route_default;
	bool connection_should_change = true;

	connection_type = terminal_config_get_connection_type();
	route_default = pal_net_get_route();


	if (connection_type == CONNECTION_TYPE_GPRS || route_default == PAL_NET_ROUTE_CELLULAR) {
		connection_should_change = false;
	}

	if (connection_should_change == true) {
		terminal_config_set_connection_type(CONNECTION_TYPE_GPRS);
		screen_show_string_on_center(2, TXT(PLEASE_WAIT));
		m_force_disconnect = true;
		if (net_init() == -1) {
		    goto cleanup;
		}
		ui_show_dialog(DIALOG_SHOW_ANY_KEY,
			3,
			TXT(CHANGED), 
			TXT(CONNECTION_TYPE_GPRS),
			TXT(CONNECTION_CHANGED_TO));


		pal_net_set_route(PAL_NET_ROUTE_CELLULAR);
	}


	beh_reset_status_bar();
	test_unit_purchase(true);

	cleanup:
	if (connection_should_change == true) {
		terminal_config_set_connection_type(connection_type);
		pal_net_set_route(route_default);
	}
	terminal_config_save_file();
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_wifi_test_unit(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	//backup_connectionType
	unsigned char connection_type;
	int route_default;
	bool connection_should_change = true;
	wifi_connection_config_t wifisetting;

	connection_type = terminal_config_get_connection_type();
	route_default = pal_net_get_route();

	if (connection_type == CONNECTION_TYPE_WIFI || route_default == PAL_NET_ROUTE_WIFI) {
		connection_should_change = false;
	}

	if (connection_should_change == true) {
		wifi_get_wifi_connection_config(&wifisetting);
		merchant_change_connection_type(CONNECTION_TYPE_WIFI);
		pal_net_set_route(PAL_NET_ROUTE_WIFI);
	}

	beh_reset_status_bar();
	test_unit_purchase(true);

	if (connection_should_change == true) {
		terminal_config_set_connection_type(connection_type);
		pal_net_set_route(route_default);
		wifi_set_wifi_connection_config(&wifisetting);
		wifi_dis_connect_from_current_wifi_information();
		wifi_close_wifi_module();
		screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
	}

	terminal_config_save_file();
	return MENU_EXIT_ALL;
}


//===============================================================================================
//=============================================================================================================
menu_result menu_customer_purchase_with_id(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	customer_purchase(true);
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchase_normal(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	customer_purchase(false);
	return MENU_EXIT_ALL;
}



menu_result menu_customer_get_balance_terme_card(void) {
	customer_terme_card_get_balance();
	return MENU_EXIT_ALL;
}


































menu_result menu_customer_quick_purchase_normal() {
	if (!terminal_is_provisioned()) {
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
			if (g_terminal_menu_status[0] == MENU_STATUS_SALE_ACTIVE) {
#ifdef _PARMISS
				if (!g_terminal_menu_status[0]) {
					menu_customer_purchaseParmiss();
				}
#else
				if (g_terminal_menu_status[0] == MENU_STATUS_SALE_ACTIVE || g_terminal_menu_status[0] == 3) {
					{
						//magneticCardReader_reset();
						//ui_ShowSwipeMagnet();
						//if (!magneticCardReader_read(customer_magneticCard_track2)) {
						//	return MENU_STAY;
						//}
						//return menu_customer_purchaseNormal();
						return menu_customer_purchase_normal(NULL, 0u);
					}
				}

#endif

			}
		}
	}
	return MENU_STAY;
}
menu_result menu_customer_get_balance(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	customer_account_get_balance();
	return MENU_EXIT_ALL;
}
menu_result menu_customer_pay_bill(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	customer_bill_pay();
	return MENU_EXIT_ALL;
}
menu_result menu_terminal_setting_host_ip(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_host_ip();
	return MENU_STAY;
}
menu_result menu_terminal_setting_host_port(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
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
menu_result menu_terminal_setting_wifi_ip(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_wifi_ip();
	return MENU_STAY;
}
menu_result menu_terminal_setting_wifi_mask(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_wifi_mask();
	return MENU_STAY;
}
menu_result menu_terminal_setting_wifi_gat(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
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
bool menu_check_terminal_password(const char *n_field) {
	hps_cstr_define(sz_password, MENU_USER_PIN_CAP);
	bool ok = false;

	if (n_field == NULL) {
		n_field = TXT(TERMINAL);
	}

	if (ui_get_terminal_pin(sz_password, n_field)) {
		if (hps_cstr_to_long(sz_password) == g_terminal_merchant_password) {
			ok = true;
		} else {
			ui_show_invalid_pin();
		}
	}
	hps_cstr_wipe(sz_password);
	return ok;
}
bool get_terminal_password(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_check_terminal_password(TXT(TERMINAL));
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
	hps_datetime_t gregorianDateTime;
	hps_datetime_t solarDateTime;

	int spent_days_to_end_of_year;
	int integer_of_two_last_digits_of_serial_number;
	//==================================================================================================================
	hps_memset(support_password, 0, sizeof(support_password));
	hps_zero_obj(gregorianDateTime);
	hps_memset(&solarDateTime, 0, sizeof(gregorianDateTime));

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
		hps_cstr_format_unbounded(support_password + 0, "%03d", remain_days_to_end_of_year_temporary);
	}
	{
		hps_cstr_define(serial_number, 32);
		hps_cstr_field(two_last_digits_of_serial_number, 2);
		char summation_of_integer_of_two_last_digits_of_serial_number;

		hps_zero_obj(two_last_digits_of_serial_number);
		hps_zero_obj(serial_number);
		//--------------------------------------------------------------------------------------------------------------		
		pal_system_read_sn((unsigned char *)serial_number);
		//--------------------------------------------------------------------------------------------------------------
		common_sub_string(two_last_digits_of_serial_number, serial_number, hps_cstr_length(serial_number) - 2, 2);
		//--------------------------------------------------------------------------------------------------------------
		integer_of_two_last_digits_of_serial_number = hps_cstr_to_int(two_last_digits_of_serial_number);

		summation_of_integer_of_two_last_digits_of_serial_number = ((integer_of_two_last_digits_of_serial_number % 100) / 10) + ((integer_of_two_last_digits_of_serial_number % 10) / 1);

		hps_cstr_format_unbounded(support_password + 3, "%01d", ((summation_of_integer_of_two_last_digits_of_serial_number % 10) / 1));
	}
	{
		char digits_weight[4] = { 12, 14, 13, 15 };
		hps_cstr_field(digits_of_integer, 3);
		int i;
		int summation = 0;

		hps_zero_obj(digits_of_integer);

		digits_of_integer[3] = integer_of_two_last_digits_of_serial_number;
		digits_of_integer[0] = (spent_days_to_end_of_year % 1000) / 100;
		digits_of_integer[1] = (spent_days_to_end_of_year % 100) / 10;
		digits_of_integer[2] = (spent_days_to_end_of_year % 10) / 1;

		for (i = 0; i < 4; i++) {
			int result = digits_of_integer[i] * digits_weight[i];
			summation += result;
		}
		hps_cstr_format_unbounded(support_password + 4, "%01d", summation % 9);

	}
	return support_password;
}


bool menu_check_manager_static_password(void) {
	hps_cstr_define(enteredPassword, MENU_USER_PIN_CAP);
	bool ok = false;


	if (ui_get_manager_pin(enteredPassword, TXT(TERMINAL_SETUP))) {
		if (hps_cstr_compare(enteredPassword, "1356") == 0) {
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
	g_terminal_support_settings.dynamicPassword.has_been_entered_wrong_by_user = false;
	g_terminal_support_settings.dynamicPassword.wrong_times_by_user = 0;
	hps_zero_obj(g_terminal_support_settings.dynamicPassword.startingLockDateTime);
	hps_zero_obj(g_terminal_support_settings.dynamicPassword.endingLockDateTime);
	terminal_config_save_file();
}

void reverse_string(char* str) {
    int len = hps_cstr_length(str);
    int i, j;
    char temp;

    for (i = 0, j = len - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}
void get_develope_password(char* developUnitPassword) {
	hps_datetime_t dateTime;
	hps_cstr_define(sn, 32);
	hps_cstr_define(develope_pass, 5);
	unsigned int sn_len = 0;
	unsigned int j = 0;
	int i = 0;
	hps_cstr_define(minute, 2);

	terminal_get_date_time(&dateTime);
	pal_system_read_sn((unsigned char*)sn);

	sn_len = hps_cstr_length(sn);

	for (i = sn_len - 4; i < sn_len ; i++) {
		develope_pass[j] = sn[i];
		j++;
	}

	hps_cstr_format(minute, sizeof(minute), "%d", dateTime.minute%10);
	hps_cstr_append(develope_pass, sizeof(develope_pass), minute);

	hps_cstr_copy_unbounded(developUnitPassword, develope_pass);
}
void get_testing_unit_password(char* testingUnitPassword) {
	hps_datetime_t dateTime;
	hps_cstr_define(sn, 32);
	hps_cstr_define(develope_pass, 5);
	hps_cstr_define(serial_last_digits, 3);
	unsigned int sn_len = 0;
	int i = 0;
	int j = 0;
	hps_cstr_define(minute, 2);

	terminal_get_date_time(&dateTime);
	pal_system_read_sn((unsigned char*)sn);

	sn_len = hps_cstr_length(sn);

	for (i = sn_len - 3; i < sn_len; i++) {
		serial_last_digits[j] = sn[i];
		j++;
	}

	hps_cstr_format(minute, sizeof(minute), "%02d", dateTime.minute);

	reverse_string(serial_last_digits);
	reverse_string(minute);

	hps_cstr_append(develope_pass, sizeof(develope_pass), serial_last_digits);
	hps_cstr_append(develope_pass, sizeof(develope_pass), minute);

	hps_cstr_copy_unbounded(testingUnitPassword, develope_pass);
}




/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
bool menu_check_manager_dynamic_password_1(const char *n_field) {
#ifndef RELEASE
	hps_cstr_define_from(debugPassword, MENU_SERVICE_PIN_CAP, "54321");
#endif
	hps_cstr_define(dynamicPassword, MENU_SERVICE_PIN_CAP);
	hps_cstr_define(develpmentUnitPass, MENU_SERVICE_PIN_CAP);
	hps_cstr_define(testingUnitPassword, MENU_SERVICE_PIN_CAP);
	hps_cstr_define(enteredPasswordByUser, MENU_SERVICE_PIN_CAP);
	get_dynamic_password(dynamicPassword);
	get_develope_password(develpmentUnitPass);
	get_testing_unit_password(testingUnitPassword);
	

	if (n_field == NULL) {
		n_field = TXT(SUPPORT);
	}



	//Akharin bar ramz eshtebah zade nashode
	if (g_terminal_support_settings.dynamicPassword.has_been_entered_wrong_by_user == false) {
		
		if (ui_get_manager_pin_for_dynamic_password(enteredPasswordByUser, n_field)) {
			//Password has been entered by User
#ifndef RELEASE
			if (hps_cstr_compare(enteredPasswordByUser, debugPassword) == 0) {
				reset_support_dynamic_password();
				return true;
			}
#endif
			if (hps_cstr_compare(enteredPasswordByUser, develpmentUnitPass) == 0) {
				reset_support_dynamic_password();
				return true;
			}
			if (hps_cstr_compare(enteredPasswordByUser, testingUnitPassword) == 0) {
				reset_support_dynamic_password();
				return true;
			}
			if (hps_cstr_compare(enteredPasswordByUser, dynamicPassword) == 0) {
				reset_support_dynamic_password();
				return true;
			}


			else {
				//------------------------------------------------------------------------------------------------------
				g_terminal_support_settings.dynamicPassword.has_been_entered_wrong_by_user = true;
				g_terminal_support_settings.dynamicPassword.wrong_times_by_user++;
				terminal_config_save_file();
				//------------------------------------------------------------------------------------------------------
				//agar yek bar shtebah zade shode bashad
				if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 1) {
					ui_show_invalid_pin();
					return false;
				}
				//agar do bar shtebah zade shode bashad
				else if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 2) {
					ui_show_invalid_pin();
					return false;
				}
				//agar do bar shtebah zade shode bashad
				else if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 3) {
					//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

					ui_show_try_after15_minutes();

					{
						hps_datetime_t currentGregorianDateTime;
						hps_datetime_t currentPersianDateTime;

						hps_zero_obj(g_terminal_support_settings.dynamicPassword.startingLockDateTime);
						hps_zero_obj(g_terminal_support_settings.dynamicPassword.endingLockDateTime);

						terminal_get_date_time(&currentGregorianDateTime);
						date_time_convert_date_from_gregorian_to_persian(&currentPersianDateTime,&currentGregorianDateTime);
						date_time_copy_time_from_gregorian_to_persian(&currentGregorianDateTime, &currentPersianDateTime);

						hps_copy_obj(g_terminal_support_settings.dynamicPassword.startingLockDateTime, currentPersianDateTime);
						hps_copy_obj(g_terminal_support_settings.dynamicPassword.endingLockDateTime, currentPersianDateTime);
						{
							int minutes = currentPersianDateTime.minute + 15;
							if (minutes < 45) {
								g_terminal_support_settings.dynamicPassword.endingLockDateTime.minute += 15;
							}
							else if (minutes >= 45) {
								g_terminal_support_settings.dynamicPassword.endingLockDateTime.hour += 1;
								g_terminal_support_settings.dynamicPassword.endingLockDateTime.minute = ((minutes + 15) - 60);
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
	else if (g_terminal_support_settings.dynamicPassword.has_been_entered_wrong_by_user == true) {

		//agar barhaye eshtebah zadan barabar ba 3 hast,
		//payame in ra namayesh bede ke shoma ramz ra 3 bar eshtebah zadid 15 daghigheye bad talash konid
		if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 3) {

			hps_datetime_t currentGregorianDateTime;
			hps_cstr_define(stringOfCurrentGregorianDateTimeString, MENU_DATETIME_TEXT_CAP);

			hps_datetime_t currentPersianDateTime;
			hps_cstr_define(stringOfCurrentPersianDateTimeString, MENU_DATETIME_TEXT_CAP);

			hps_cstr_field(string_of_ending_lock_date_time, 20);

			hps_zero_obj(currentGregorianDateTime);
			hps_zero_obj(stringOfCurrentGregorianDateTimeString);

			hps_zero_obj(currentPersianDateTime);
			hps_zero_obj(stringOfCurrentPersianDateTimeString);

			hps_zero_obj(string_of_ending_lock_date_time);
			//----------------------------------------------------------------------------------------------------------
			terminal_get_date_time(&currentGregorianDateTime);
			date_time_convert_date_from_gregorian_to_persian(&currentPersianDateTime, &currentGregorianDateTime);
			date_time_copy_time_from_gregorian_to_persian(&currentGregorianDateTime, &currentPersianDateTime);
			hps_cstr_format(stringOfCurrentPersianDateTimeString,
				sizeof(stringOfCurrentPersianDateTimeString),
				"%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d",
				currentPersianDateTime.year,
				currentPersianDateTime.month,
				currentPersianDateTime.day,
				currentPersianDateTime.hour,
				currentPersianDateTime.minute,
				currentPersianDateTime.second);
			//----------------------------------------------------------------------------------------------------------
			hps_cstr_format(string_of_ending_lock_date_time,
				sizeof(string_of_ending_lock_date_time), 
				"%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d",
				g_terminal_support_settings.dynamicPassword.endingLockDateTime.year,
				g_terminal_support_settings.dynamicPassword.endingLockDateTime.month,
				g_terminal_support_settings.dynamicPassword.endingLockDateTime.day,
				g_terminal_support_settings.dynamicPassword.endingLockDateTime.hour,
				g_terminal_support_settings.dynamicPassword.endingLockDateTime.minute,
				g_terminal_support_settings.dynamicPassword.endingLockDateTime.second);






			////agarzamane konooni az 15 daghighe bad az sevomin bar eshtebah zadan bishtar bashad ejaze bede ta dobare ramz ra vared konad
			if (hps_cstr_compare(stringOfCurrentPersianDateTimeString, string_of_ending_lock_date_time) > 0) {
				reset_support_dynamic_password();


				if (ui_get_manager_pin_for_dynamic_password(enteredPasswordByUser, n_field)) {
					//Password has been entered by User


#ifndef RELEASE
					if (hps_cstr_compare(enteredPasswordByUser, debugPassword) == 0) {
						reset_support_dynamic_password();
						return true;
					}
#endif 



					if (hps_cstr_compare(enteredPasswordByUser, develpmentUnitPass) == 0) {
						reset_support_dynamic_password();
						return true;
					}

					if (hps_cstr_compare(enteredPasswordByUser, testingUnitPassword) == 0) {
						reset_support_dynamic_password();
						return true;
					}


					if (hps_cstr_compare(enteredPasswordByUser, dynamicPassword) == 0) {
						reset_support_dynamic_password();
						return true;
					}
					else {
						//------------------------------------------------------------------------------------------------------
						g_terminal_support_settings.dynamicPassword.has_been_entered_wrong_by_user = true;
						g_terminal_support_settings.dynamicPassword.wrong_times_by_user++;
						terminal_config_save_file();
						//------------------------------------------------------------------------------------------------------
						//agar yek bar shtebah zade shode bashad
						if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 1) {
							ui_show_invalid_pin();
							return false;
						}
						//agar do bar shtebah zade shode bashad
						else if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 2) {
							ui_show_invalid_pin();
							return false;
						}
						//agar do bar shtebah zade shode bashad
						else if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 3) {
							//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

							ui_show_try_after15_minutes();

							{
								hps_datetime_t currentGregorianDateTime;
								hps_datetime_t currentPersianDateTime;


								hps_zero_obj(g_terminal_support_settings.dynamicPassword.startingLockDateTime);
								hps_zero_obj(g_terminal_support_settings.dynamicPassword.endingLockDateTime);

								terminal_get_date_time(&currentGregorianDateTime);
								date_time_convert_date_from_gregorian_to_persian(&currentPersianDateTime,&currentGregorianDateTime);
								date_time_copy_time_from_gregorian_to_persian(&currentGregorianDateTime, &currentPersianDateTime);

								hps_copy_obj(g_terminal_support_settings.dynamicPassword.startingLockDateTime, currentPersianDateTime);
								hps_copy_obj(g_terminal_support_settings.dynamicPassword.endingLockDateTime, currentPersianDateTime);
								{
									int minutes = currentPersianDateTime.minute + 15;
									if (minutes < 45) {
										g_terminal_support_settings.dynamicPassword.endingLockDateTime.minute += 15;
									}
									else if (minutes >= 45) {
										g_terminal_support_settings.dynamicPassword.endingLockDateTime.hour += 1;
										g_terminal_support_settings.dynamicPassword.endingLockDateTime.minute = ((minutes + 15) - 60);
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
		else if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user < 3) {
			if (ui_get_manager_pin_for_dynamic_password(enteredPasswordByUser, n_field)) {
				//Password has been entered by User


#ifndef RELEASE
				if (hps_cstr_compare(enteredPasswordByUser, debugPassword) == 0) {
					reset_support_dynamic_password();
					return true;
				}
#endif

				if (hps_cstr_compare(enteredPasswordByUser, develpmentUnitPass) == 0) {
					reset_support_dynamic_password();
					return true;
				}

				if (hps_cstr_compare(enteredPasswordByUser, testingUnitPassword) == 0) {
					reset_support_dynamic_password();
					return true;
				}


				if (hps_cstr_compare(enteredPasswordByUser, dynamicPassword) == 0) {
					reset_support_dynamic_password();
					return true;
				}
				else {
					//------------------------------------------------------------------------------------------------------
					g_terminal_support_settings.dynamicPassword.has_been_entered_wrong_by_user = true;
					g_terminal_support_settings.dynamicPassword.wrong_times_by_user++;
					terminal_config_save_file();
					//------------------------------------------------------------------------------------------------------
					//agar yek bar shtebah zade shode bashad
					if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 1) {
						ui_show_invalid_pin();
						return false;
					}
					//agar do bar shtebah zade shode bashad
					else if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 2) {
						ui_show_invalid_pin();
						return false;
					}
					//agar do bar shtebah zade shode bashad
					else if (g_terminal_support_settings.dynamicPassword.wrong_times_by_user == 3) {
						//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

						ui_show_try_after15_minutes();

						{
							hps_datetime_t currentGregorianDateTime;
							hps_datetime_t currentPersianDateTime;


							hps_zero_obj(g_terminal_support_settings.dynamicPassword.startingLockDateTime);
							hps_zero_obj(g_terminal_support_settings.dynamicPassword.endingLockDateTime);

							terminal_get_date_time(&currentGregorianDateTime);
							date_time_convert_date_from_gregorian_to_persian(&currentPersianDateTime,&currentGregorianDateTime);
							date_time_copy_time_from_gregorian_to_persian(&currentGregorianDateTime, &currentPersianDateTime);

							hps_copy_obj(g_terminal_support_settings.dynamicPassword.startingLockDateTime, currentPersianDateTime);
							hps_copy_obj(g_terminal_support_settings.dynamicPassword.endingLockDateTime, currentPersianDateTime);
							{
								int minutes = currentPersianDateTime.minute + 15;
								if (minutes < 45) {
									g_terminal_support_settings.dynamicPassword.endingLockDateTime.minute += 15;
								}
								else if (minutes >= 45) {
									g_terminal_support_settings.dynamicPassword.endingLockDateTime.hour += 1;
									g_terminal_support_settings.dynamicPassword.endingLockDateTime.minute = ((minutes + 15) - 60);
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
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/* Replace menu_check_manager_dynamic_password in app_menu.c with this block. */
enum { SUPPORT_FAILURE_LIMIT = 3, SUPPORT_LOCK_MINUTES = 15 };

typedef struct {
	hps_cstr_field(daily, MENU_SERVICE_PIN_CAP);
	hps_cstr_field(development, MENU_SERVICE_PIN_CAP);
	hps_cstr_field(testing, MENU_SERVICE_PIN_CAP);
} support_pin_set_t;

static bool support_pin_matches(const char* entered, const support_pin_set_t* pins) {
	//#ifndef RELEASE
	//	hps_cstr_define_from(debug_pin, MENU_SERVICE_PIN_CAP, "54321");
	//	if (hps_cstr_compare(entered, debug_pin) == 0) {
	//		return true;
	//	}
	//#endif


//#ifndef RELEASE
	hps_cstr_define_from(debug_pin, MENU_SERVICE_PIN_CAP, "54321");
	//#endif
	return hps_cstr_equals(entered, pins->development)
		|| hps_cstr_equals(entered, pins->testing)
		//#ifndef RELEASE
		|| hps_cstr_equals(entered, debug_pin)
		//#endif
		|| hps_cstr_equals(entered, pins->daily);

}

static void support_read_persian_time(hps_datetime_t* now)
{
	hps_datetime_t gregorian = { 0 };

	terminal_get_date_time(&gregorian);
	date_time_convert_date_from_gregorian_to_persian(now, &gregorian);
	date_time_copy_time_from_gregorian_to_persian(&gregorian, now);
}

static void support_format_time(char* text, size_t capacity, const hps_datetime_t* dt)
{
	hps_cstr_format(text, capacity, "%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d",
		dt->year, dt->month, dt->day, dt->hour, dt->minute, dt->second);
}

static bool support_lock_expired(const dynamic_password* state)
{
	hps_datetime_t now = { 0 };
	hps_cstr_define(current, MENU_DATETIME_TEXT_CAP);
	hps_cstr_define(end, MENU_DATETIME_TEXT_CAP);

	support_read_persian_time(&now);
	support_format_time(current, sizeof(current), &now);
	support_format_time(end, sizeof(end), &state->endingLockDateTime);
	return hps_cstr_compare(current, end) > 0;
}

static void support_start_lock(dynamic_password* state)
{
	hps_datetime_t now = { 0 };
	int minutes;

	hps_zero_obj(state->startingLockDateTime);
	hps_zero_obj(state->endingLockDateTime);
	support_read_persian_time(&now);
	hps_copy_obj(state->startingLockDateTime, now);
	hps_copy_obj(state->endingLockDateTime, now);

	/* Preserve the original threshold and rollover arithmetic for compatibility. */
	minutes = now.minute + SUPPORT_LOCK_MINUTES;
	if (minutes < 45) {
		state->endingLockDateTime.minute += SUPPORT_LOCK_MINUTES;
	}
	else {
		state->endingLockDateTime.hour += 1;
		state->endingLockDateTime.minute = (uint8_t)(minutes + SUPPORT_LOCK_MINUTES - 60);
	}
	terminal_config_save_file();
}

static void support_record_failure(dynamic_password* state)
{
	state->has_been_entered_wrong_by_user = true;
	++state->wrong_times_by_user;
	terminal_config_save_file();

	switch (state->wrong_times_by_user) {
	case 1:
	case 2:
		ui_show_invalid_pin();
		break;
	case SUPPORT_FAILURE_LIMIT:
		ui_show_try_after15_minutes();
		support_start_lock(state);
		break;
	default:
		break;
	}
}

static bool support_prompt_and_check(const char* field, const support_pin_set_t* pins,
	dynamic_password* state)
{
	hps_cstr_define(entered, MENU_SERVICE_PIN_CAP);

	if (!ui_get_manager_pin_for_dynamic_password(entered, field)) {
		return false;
	}
	if (support_pin_matches(entered, pins)) {
		reset_support_dynamic_password();
		return true;
	}
	support_record_failure(state);
	/* Preserve the original final return for out-of-range stored counters. */
	return state->wrong_times_by_user < 1 || state->wrong_times_by_user > SUPPORT_FAILURE_LIMIT;
}

bool menu_check_manager_dynamic_password(const char* n_field)
{
	dynamic_password* state = &g_terminal_support_settings.dynamicPassword;
	support_pin_set_t pins = { { 0 },{ 0 },{ 0 } };

	get_dynamic_password(pins.daily);
	get_develope_password(pins.development);
	get_testing_unit_password(pins.testing);

	if (n_field == NULL) {
		n_field = TXT(SUPPORT);
	}

	if (state->has_been_entered_wrong_by_user == true) {
		if (state->wrong_times_by_user == SUPPORT_FAILURE_LIMIT) {
			if (!support_lock_expired(state)) {
				ui_show_try_after15_minutes();
				return false;
			}
			reset_support_dynamic_password();
		}
		else if (state->wrong_times_by_user > SUPPORT_FAILURE_LIMIT) {
			return true; /* Legacy fallback. Review separately. */
		}
	}
	else if (state->has_been_entered_wrong_by_user != false) {
		return true; /* Legacy fallback. Review separately. */
	}

	return support_prompt_and_check(n_field, &pins, state);
}

/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/











bool get_manager_password(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_check_manager_dynamic_password(TXT(MANAGER));
}

bool menu_check_manager_private_password(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	hps_cstr_define(sz_password, MENU_USER_PIN_CAP);
	bool ok = false;

	if (ui_get_private_pin(sz_password)) {
		if (hps_cstr_to_long(sz_password) == 3201) {
			ok = true;
		}
		else {
			ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TXT(INCORRECT_MERCHANT_PIN));
		}
	}
	hps_cstr_wipe(sz_password);
	return ok;
}
bool menu_check_manager_secret_password(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	hps_cstr_define(secretPassword, MENU_USER_PIN_CAP);
	bool ok = false;

	if (ui_get_private_pin(secretPassword)) {
		if (hps_cstr_compare(secretPassword, "1367") == 0) {
			ok = true;
		}
		else {
			ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TXT(INCORRECT_MERCHANT_PIN));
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

menu_result menu_merchant_password_change(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_pass(1);
	screen_clear();
    return MENU_STAY;
}
menu_result menu2_change_pass_manager() {
	merchant_change_pass(2);
	return MENU_STAY;
}
menu_result menu2_reset_pass(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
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
menu_result menu_normal_charge_of_mci1000000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_customer_normal_charge(OPERATOR_MCI, "1000000");
}
menu_result menu_normal_charge_of_mci500000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
    return menu_customer_normal_charge(OPERATOR_MCI, "500000");
}
menu_result menu_normal_charge_of_mci200000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
    return menu_customer_normal_charge(OPERATOR_MCI, "200000");
}
menu_result menu_normal_charge_of_mci100000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
    return menu_customer_normal_charge(OPERATOR_MCI, "100000");
}
menu_result menu_normal_charge_of_mci50000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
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
menu_result menu_normal_charge_of_mtn200000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_customer_normal_charge(OPERATOR_MTN, "200000");
}
menu_result menu_normal_charge_of_mtn100000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_customer_normal_charge(OPERATOR_MTN, "100000");
}
menu_result menu_normal_charge_of_mtn50000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_customer_normal_charge(OPERATOR_MTN, "50000");
}
menu_result menu_normal_charge_of_mtn20000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "20000");
}
menu_result menu_normal_charge_of_mtn10000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_MTN, "10000");
}
//---------------------------------------------------------------------------------------------------------------------------------
menu_result menu_normal_charge_of_rightel500000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_customer_normal_charge(OPERATOR_RTL, "500000");
}
menu_result menu_normal_charge_of_rightel200000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_customer_normal_charge(OPERATOR_RTL, "200000");
}
menu_result menu_normal_charge_of_rightel100000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_customer_normal_charge(OPERATOR_RTL, "100000");
}
menu_result menu_normal_charge_of_rightel50000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_customer_normal_charge(OPERATOR_RTL, "50000");
}
menu_result menu_normal_charge_of_rightel20000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_RTL, "20000");
}
menu_result menu_normal_charge_of_rightel10000_rials(void) {
	return menu_customer_normal_charge(OPERATOR_RTL, "10000");
}
//--------------------------------------------------------------------------------------------------


menu_result menu_show_customer_direct_charge_normal_mci(void *obj, size_t obj_size) {
	hps_cstr_define(mobile_no, 12);
	simcard_operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	hps_memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_MCI;
    oprator_Type = ui_get_mobile_no(mobile_no);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		hps_memcpy(g_DirectChargeMobileNo, mobile_no, 11);
		menu = menu_create_menu(TXT(MCI), NULL, NULL, 0u, NULL, NULL, 0u);
		if (menu == NULL)
		return MENU_STAY;
		menu_create_sub_menu(menu, TXT(MSG_50_000_RIAL), menu_direct_charge_of_mci50000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_100_000_RIAL), menu_direct_charge_of_mci100000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_200_000_RIAL), menu_direct_charge_of_mci200000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_500_000_RIAL), menu_direct_charge_of_mci500000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_1_000_000_RIAL), menu_direct_charge_of_mci1000000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_result selection = ui_show_menu(menu);
        menu_destroy_menu(menu);
        hps_zero_obj(g_DirectChargeMobileNo);
        return selection;
	}
	return MENU_STAY;
}
menu_result menu_show_customer_direct_charge_normal_mtn(void *obj, size_t obj_size) {
	hps_cstr_define(mobile_no, 12);
	simcard_operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	hps_memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));
	hps_zero_obj(g_TopUptype);

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_MTN;
    oprator_Type = ui_get_mobile_no(mobile_no);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		hps_memcpy(g_DirectChargeMobileNo, mobile_no, 11);
		menu = menu_create_menu(TXT(IRANCELL), NULL, NULL, 0u, NULL, NULL, 0u);
		if (menu == NULL)
			return MENU_STAY;
		menu_create_sub_menu(menu, TXT(MSG_10_000_RIAL), menu_direct_charge_of_mtn10000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_20_000_RIAL), menu_direct_charge_of_mtn20000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_50_000_RIAL), menu_direct_charge_of_mtn50000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_100_000_RIAL), menu_direct_charge_of_mtn100000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_200_000_RIAL), menu_direct_charge_of_mtn200000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_500_000_RIAL), menu_direct_charge_of_mtn500000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_1_000_000_RIAL), menu_direct_charge_of_mtn1000000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_result selection = ui_show_menu(menu);
        menu_destroy_menu(menu);
        hps_zero_obj(g_DirectChargeMobileNo);
        return selection;
	}
	return MENU_STAY;
}
menu_result menu_show_customer_direct_charge_normal_rtl(void *obj, size_t obj_size) {
	hps_cstr_define(mobile_no, 12);
	simcard_operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	hps_memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_RTL;
    oprator_Type = ui_get_mobile_no(mobile_no);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		hps_memcpy(g_DirectChargeMobileNo, mobile_no, 11);
		menu = menu_create_menu(TXT(CUSTOMER_MOBILE_TOP_UP_RIGHTEL), NULL, NULL, 0u, NULL, NULL, 0u);
		if (menu == NULL)
			return MENU_STAY;
		menu_create_sub_menu(menu, TXT(MSG_10_000_RIAL), menu_direct_charge_of_rightel10000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_20_000_RIAL), menu_direct_charge_of_rightel20000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_50_000_RIAL), menu_direct_charge_of_rightel50000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_100_000_RIAL), menu_direct_charge_of_rightel100000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_200_000_RIAL), menu_direct_charge_of_rightel200000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_500_000_RIAL), menu_direct_charge_of_rightel500000_rials, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(menu, TXT(MSG_1_000_000_RIAL), menu_direct_charge_of_rightel1000000_rials, obj, obj_size, NULL, NULL, 0u);

		menu_result selection = ui_show_menu(menu);
        menu_destroy_menu(menu);
        hps_zero_obj(g_DirectChargeMobileNo);
        return selection;
	}
	return MENU_STAY;
}
/* ECD 284 currently encodes standard airtime only. */
static menu_result menu_special_topup_unsupported(void)
{
    ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TXT(SPECIAL_TOP_UP),
                   TXT(UNAVAILABLE_ON_THIS_SWITCH));
    return MENU_STAY;
}
menu_result menu_show_customer_direct_charge_wonderful(void *obj, size_t obj_size)
{
    (void)obj; (void)obj_size;
    return menu_special_topup_unsupported();
}
menu_result menu_show_customer_direct_charge_sensational(void *obj, size_t obj_size)
{
    (void)obj; (void)obj_size;
    return menu_special_topup_unsupported();
}
menu_result menu_show_customer_direct_charge_normal(void) {
	g_OperatorType = OPERATOR_MTN;
	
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
	hps_memset(g_DirectChargeAmount, 0, sizeof(g_DirectChargeAmount));
	hps_cstr_copy(g_DirectChargeAmount, sizeof(g_DirectChargeAmount), i_amount);
	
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
//		directChargeMenu = menu_createMenu("Direct Charge Type", NULL, NULL);
//		{
//			if (g_OperatorType == OPERATOR_MCI) {
//				menu_createSubMenu(directChargeMenu, "Charge Direct Normal", menu_ShowCustomer_DirectCharge_Normal, NULL);
//			}
//			if (g_OperatorType == OPERATOR_MTN) {
//				menu_createSubMenu(directChargeMenu, "Charge Direct Normal", menu_ShowCustomer_DirectCharge_Normal, NULL);
//				menu_createSubMenu(directChargeMenu, "Charge Direct Wonderful", menu_ShowCustomer_DirectCharge_Wonderful, NULL);
//			}
//			if (g_OperatorType == OPERATOR_RTL) {
//				menu_createSubMenu(directChargeMenu, "Charge Direct Normal", menu_ShowCustomer_DirectCharge_Normal, NULL);
//				menu_createSubMenu(directChargeMenu, "Charge Direct Sensational", menu_ShowCustomer_DirectCharge_Sensational, NULL);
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

menu_result menu_direct_charge_of_mci1000000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("1000000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mci500000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mci200000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mci100000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mci50000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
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
menu_result menu_direct_charge_of_mtn1000000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("1000000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn500000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn200000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn100000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn50000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("50000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_mtn20000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("20000");
	return MENU_EXIT_ALL;	
}
menu_result menu_direct_charge_of_mtn10000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("10000");
	return MENU_EXIT_ALL;
}
//==================================================================================================
menu_result menu_direct_charge_of_rightel1000000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("1000000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel500000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel200000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel100000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel50000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("50000");
	return MENU_EXIT_ALL;
}
menu_result menu_direct_charge_of_rightel20000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	menu_show_customer_direct_charge_type("20000");
	return MENU_EXIT_ALL;	
}
menu_result menu_direct_charge_of_rightel10000_rials(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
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

menu_result menu_shift_shift_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (ui_select_shift_status()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}
menu_result menu_shift_change_shift(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_shift();
	return MENU_STAY;
}
menu_result menu_shift_reset_current_shift(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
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
menu_result menu2_manager_connection_apn(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (terminal_config_get_connection_type() != CONNECTION_TYPE_GPRS) {
		ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TXT(SWITCH_TO_MOBILE_DATA), TXT(CHANGE_THE_CONNECTION));
		return MENU_STAY;
	}
	menu_apn_set_apn();
	//terminal_changeConnectionAPN();
	return MENU_STAY;
}
menu_result menu2_manager_connection_local_port(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_local_port();
    return MENU_STAY;
}

menu_result menu_transaction_get_report_by_number(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_show_transactionsby_number();
    return MENU_STAY;
}

menu_result menu_transaction_get_report_by_date_time(void *obj, size_t obj_size) {
	LOG_MARK(LOG_MOD_TERMINAL);
	//terminal_showTransactionbyDate();
	menu_result res = MENU_STAY;
	Menu* reportsByDateTimeMenu;




	if (!ui_get_merchant_id_and_terminal_id_from_user(reportTerminalID, reportMerchantID, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return res;
	}



	{
		hps_cstr_define(s_date, 10);
		hps_cstr_define(e_date, 10);
		hps_cstr_define(s_time, 5);
		hps_cstr_define(e_time, 5);

	GettingDateTime:
		LOG_MARK(LOG_MOD_TERMINAL);
		//============================================================================================================
		if (!ui_get_shamsi_date(&reportStartDate, TXT(NULL), TXT(REPORT_START_DATE))) {
			return res;
		}
		if (!ui_get_shamsi_time(&reportStartTime, TXT(NULL), TXT(REPORT_START_TIME))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		//============================================================================================================
		if (!ui_get_shamsi_date(&reportEndDate, TXT(NULL), TXT(REPORT_END_DATE))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		if (!ui_get_shamsi_time(&reportEndTime, TXT(NULL), TXT(REPORT_END_TIME))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		//============================================================================================================

		////Check Date Orders
		{
			date_time_convert_date_to_string(&reportStartDate, s_date);
			date_time_convert_date_to_string(&reportEndDate, e_date);

			if (hps_cstr_compare(s_date, e_date) > 0) {//check for date
				LOG_MARK(LOG_MOD_TERMINAL);
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TXT(INVALID_TIME_RANGE), TXT(PPP_ERROR_HOST_UNREACHABLE));
				goto GettingDateTime;
			}
		}


		////Check Time Orders
		{
			date_time_convert_time_to_string(&reportStartTime, s_time);
			date_time_convert_time_to_string(&reportEndTime, e_time);

			if ((hps_cstr_compare(s_date, e_date) == 0) && (hps_cstr_compare(s_time, e_time) > 0)) {
				LOG_MARK(LOG_MOD_TERMINAL);
				ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TXT(INVALID_TIME_RANGE), TXT(PPP_ERROR_HOST_UNREACHABLE));
				goto GettingDateTime;
			}

		}

	}
	
	reportsByDateTimeMenu = menu_create_menu(TXT(REPORT_BY_DATE_AND_TIME), NULL, NULL, 0u, NULL, NULL, 0u);
	{
		menu_create_sub_menu(reportsByDateTimeMenu, TXT(DATE_RANGE_REPORT), menu2_manager_merchant_show_date_time_report, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(reportsByDateTimeMenu, TXT(TOTALS_REPORT), menu2_manager_merchant_report_totally, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(reportsByDateTimeMenu, TXT(SUMMARY_REPORT), menu2_manager_merchant_report_column, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(reportsByDateTimeMenu, TXT(SUMMARY_WITH_REFERENCE), menu2_manager_merchant_report_column_ref, obj, obj_size, NULL, NULL, 0u);
	}

	res = ui_show_menu(reportsByDateTimeMenu);
	menu_destroy_menu(reportsByDateTimeMenu);
	return res;

	//return MENU_STAY;
}
menu_result menu2_manager_merchant_report_totally(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_show_transaction_totally();
    return MENU_STAY;
}
menu_result menu_transaction_delete_transactions_totally(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_shifts_reset_shifts_reports(true);
	return MENU_STAY;
}

menu_result menu_transaction_get_report_totally(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_show_transactions_all(false);
	return MENU_STAY;
}
menu_result menu2_manager_merchant_show_date_time_report(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size; //menu2_Manager_Merchant_Report_ByDateTime 
	terminal_show_date_time_transaction();
    return MENU_STAY;
}		
menu_result menu_transaction_get_report_totally_day(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_show_transaction_totally_current_date();
	return MENU_STAY;
}
menu_result menu_transaction_get_report_by_trace_number(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_show_transactionby_trace();
    return MENU_STAY;
}
menu_result menu_transaction_get_report_by_reference_number(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_show_transactionby_reference();
    return MENU_STAY;
}

menu_result menu_transaction_get_report_last_transaction(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_show_transaction_last();
    return MENU_STAY;
}
menu_result menu2_manager_merchant_report_column(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_show_transaction_column(0x00);
    return MENU_STAY;
}
menu_result menu2_manager_merchant_report_column_ref(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_show_transaction_column(0x01);
    return MENU_STAY;
}
menu_result menu2_manager_merchant_transactions(void) {
	ui_show_not_implemented();
    return MENU_STAY;
}
menu_result menu2_manager_connection_ssl(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_ssl();
    return MENU_STAY;
}

menu_result menu_keyboard_sound_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_keyboard_beep();
    return MENU_STAY;
}
menu_result menu2_two_line_on_off(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_two_line();
    return MENU_STAY;
}
menu_result menu2_reciept_sign_4_lines(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_receipt_sign_lines(4);
    return MENU_STAY;
}
menu_result menu2_reciept_sign_8_lines(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_receipt_sign_lines(8);
    return MENU_STAY;
}
menu_result menu2_reciept_sign_12_lines(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_receipt_sign_lines(12);
    return MENU_STAY;
}
menu_result menu2_reciept_sign_lines(void *obj, size_t obj_size) {
	menu_result res = MENU_STAY;
	Menu* pManagerReceiptSignLines;
	screen_clear();

	pManagerReceiptSignLines = menu_create_menu(TXT(RECEIPT_SIGN_LINE), NULL, NULL, 0u, NULL, NULL, 0u);
	{
		if(g_terminal_receipt_sign_lines == 4)
			pManagerReceiptSignLines->selected_index = 1;
		else if(g_terminal_receipt_sign_lines == 8)
			pManagerReceiptSignLines->selected_index = 2;
		else if(g_terminal_receipt_sign_lines == 12)
			pManagerReceiptSignLines->selected_index = 3;
		menu_create_sub_menu(pManagerReceiptSignLines, TXT(MSG_4_LINES), menu2_reciept_sign_4_lines, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pManagerReceiptSignLines, TXT(MSG_8_LINES) , menu2_reciept_sign_8_lines, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pManagerReceiptSignLines, TXT(MSG_12_LINES) , menu2_reciept_sign_12_lines, obj, obj_size, NULL, NULL, 0u);
	}
	res = ui_show_menu(pManagerReceiptSignLines);
	menu_destroy_menu(pManagerReceiptSignLines);
    return res;
}
menu_result menu2_reciept_sign_on_off(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_reciept_sign();
    return MENU_STAY;
}
menu_result menu2_manager_receipt_sign(void *obj, size_t obj_size) {
	menu_result res = MENU_EXIT_ALL;
	Menu* pManagerReceiptSign;
	screen_clear();

	pManagerReceiptSign = menu_create_menu(TXT(RECEIPT_SIGNATURE), NULL, NULL, 0u, NULL, NULL, 0u);
	{
		menu_create_sub_menu(pManagerReceiptSign, TXT(RECEIPT_SIGNATURE), menu2_reciept_sign_on_off, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pManagerReceiptSign, TXT(RECEIPT_SIGN_LINE) , menu2_reciept_sign_lines, obj, obj_size, NULL, NULL, 0u);
	}
	res = ui_show_menu(pManagerReceiptSign);
	menu_destroy_menu(pManagerReceiptSign);
    return res;
}
menu_result menu_energy_saving_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_change_sleep();
    return MENU_STAY;
}

menu_result menu_connection_auto_change_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_auto_change_connection();
    return MENU_STAY;
}

menu_result menu_shift_current_shift_number_print_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;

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
menu_result menu2_connect2_tms(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_connect_to_tms();
	return MENU_STAY;
}
menu_result menu_change_connection_type_modem(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_type(CONNECTION_TYPE_HDLC);
	return MENU_STAY;
}
menu_result menu_change_connection_type_modem_shortkey(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_type(CONNECTION_TYPE_HDLC);
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_gprs(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_type(CONNECTION_TYPE_GPRS);
	pal_net_set_route(PAL_NET_ROUTE_CELLULAR);
	beh_reset_status_bar(); 
	return MENU_STAY;
}
menu_result menu_change_connection_type_gprs_shortkey(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_type(CONNECTION_TYPE_GPRS);
	pal_net_set_route(PAL_NET_ROUTE_CELLULAR);
	beh_reset_status_bar();
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_lan(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_type(CONNECTION_TYPE_LAN);
	return MENU_STAY;
}
menu_result menu_change_connection_type_lan_shortkey(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_type(CONNECTION_TYPE_LAN);
	return MENU_EXIT_ALL;
}
menu_result menu_change_connection_type_wifi(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_type(CONNECTION_TYPE_WIFI);
	pal_net_set_route(PAL_NET_ROUTE_WIFI);
	beh_reset_status_bar(); 
	return MENU_STAY;
}
menu_result menu_change_connection_type_wifi_shortkey(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_connection_type(CONNECTION_TYPE_WIFI);
	pal_net_set_route(PAL_NET_ROUTE_WIFI);
	beh_reset_status_bar();
	return MENU_EXIT_ALL;
}
menu_result menu_terminal_config_change_hdlc_tel1(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_terminal_config_change_hdlc_tel1();
	return MENU_STAY;
}
menu_result menu_change_hdlc_tel2(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_terminal_config_change_hdlc_tel2();
	return MENU_STAY;
}
menu_result menu_change_hdlc_nii(void) {
	merchant_change_hdlc_nii();
	return MENU_STAY;
}
menu_result menu_change_hdlc_tone(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_hdlc_tone();
	return MENU_STAY;
}
menu_result menu_change_lan_host_ip(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_lan_host_ip();
	return MENU_STAY;
}
menu_result menu_change_lan_port_no(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_lan_port_no();
	return MENU_STAY;
}
menu_result menu_change_lan_local_port_no(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_lan_local_port_no();
	return MENU_STAY;
}
menu_result menu_change_lan_dhcp(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_lan_dhcp();
	return MENU_STAY;
}
menu_result menu_wifi_search_networks(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_wifi_search();
    return MENU_STAY;
}

menu_result menu_wifi_turn_off(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_wifi_off();
    return MENU_STAY;
}
menu_result menu2_wifi_on(void) {
	merchant_wifi_on();
    return MENU_STAY;
}
menu_result menu_change_wifi_dhcp(void *obj, size_t obj_size) {
	Menu* pMenu;

	merchant_change_wifi_dhcp();
	if (g_terminal_network_settings.wifi.dhcp_flag == STATIC_IP) {
		pMenu = menu_create_menu(TXT(MANAGER_CONNECTION_LAN_DHCP), NULL, NULL, 0u, NULL, NULL, 0u);
		menu_create_sub_menu(pMenu, TXT(SERVER_IPV4_ADDRESS), menu_terminal_setting_wifi_ip, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pMenu, TXT(SUBNET_MASK), menu_terminal_setting_wifi_mask, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pMenu, TXT(DEFAULT_GATEWAY), menu_terminal_setting_wifi_gat, obj, obj_size, NULL, NULL, 0u);

		ui_show_menu(pMenu);
		menu_destroy_menu(pMenu);
	}

	//merchant_ChangeWifiDHCP();
	return MENU_STAY;
}
menu_result menu_change_lan_local_ip(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_lan_local_ip();
	return MENU_STAY;
}
menu_result menu_change_lan_default_gateway(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_lan_gateway();
	return MENU_STAY;
}
menu_result menu_change_lan_subnet_mask(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_change_lan_subnet_mask();
	return MENU_STAY;
}
menu_result menu2_merchant_reset(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_reset_app_all();
	return MENU_STAY;
}
menu_result menu_merchant_set_confirmation_transaction_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	ui_change_confirmation_transaction_status();
	return MENU_STAY;
}
menu_result menu2_connect2_management(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (!terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false)) return MENU_STAY;
	if (terminal_config_get_sub_length_business_id() > 0) {

		if (!terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false)) return MENU_STAY;

		terminal_config_save_file();//V2.3.61
	}
	if (g_terminal_menu_status[8] == 1) {

		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);

		terminal_config_save_file();//V2.3.61

		//terminalConfig.menuStatus[8] = 0;
	}
	terminal_config_save_file();
	return MENU_STAY;
}
menu_result menu2_get_multi_merchant(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (terminal_config_get_sub_length_business_id() > 0) {

		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);

		terminal_config_save_file();//V2.3.61

		//terminalConfig_saveFile();
	}
	return MENU_STAY;
}
menu_result menu_terminal_config_change_business_id(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	LOG_INFO(LOG_MOD_TERM_CHG, "Terminal configuration requested from menu");
	
	bool b_res = true;
	//bool res_ResetShift = false;
	unsigned char connection_type = 0;
	unsigned char new_connection_type = 0;

	//bool ret = false;
	int ret = false;
	hps_cstr_define(merchant_id_text, BUSINESS_ID_MAXIMUM_MERCHANT_ID_LENGTH);
	hps_cstr_define(terminal_id_text, BUSINESS_ID_MAXIMUM_TERMINAL_ID_LENGTH);
	bool b_updated = false;
	//=============================================================================================================================
	connection_type = terminal_config_get_connection_type();
	if (terminal_has_pending_transactions()) {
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
	hps_cstr_copy_unbounded(terminal_id_text, terminal_config_get_main_terminal_id());
	hps_cstr_copy_unbounded(merchant_id_text, terminal_config_get_main_merchant_id());
	//================================================================================================
	if (connection_type == CONNECTION_TYPE_HDLC) {
		int counter = 1;
		int ret = false;
		do {			
			ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true);
			if (ret == true) {
				break;
			}
			counter++;

		} while (counter < 1);
		if (ret == false) {
			g_connect_to_management = 0;
			screen_clear();
			return MENU_STAY;
		}
	}
	else {
				ret = terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true);
		if (!ret) {
			g_connect_to_management = 0;//danger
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
		b_updated = true;
	}
	//=============================================================================================================================
	new_connection_type = terminal_config_get_connection_type();
	terminal_config_set_connection_type(connection_type);
	//=============================================================================================================================
	 if (terminal_config_get_sub_length_business_id() > 0) {

		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);

		terminal_config_save_file();//V2.3.61
	}
	else {
		terminal_config_reset_all_sub_business_id();
	}
	//================================================================================================
	printform_print_merchants_report(b_updated, merchant_id_text, terminal_id_text);
	//=============================================================================================================================

	{
		hps_memset(g_terminal_sharings, 0, sizeof(sharing) * ARRAY_LENGTH(g_terminal_sharings));
	}
	{
	}

	if (g_terminal_menu_status[8] == MENU_STATUS_SHARING_ACTIVE) {

		terminal_connect_to_management(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);

		terminal_config_save_file();//V2.3.61
		//terminalConfig.menuStatus[8] = MENU_STATUS_SHARING_DEACTIVE;
	}
	else {//TODO: this else expression has been added by Moslehi for Noor Institute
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
	
	
	
	
	

	////TODO: Uncommnt or comment
	//screen_clear();
	return MENU_STAY;
}

menu_result menu2_connect2_management_code(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	(void)terminal_load_management();
	if (ui_get_management_code()) {
		terminal_save_management();
	}
	return MENU_STAY;
}
menu_result menu2_set_baudrate(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (ui_net_setting_hdlc_change_baudrate())
		terminal_config_save_file();
		//terminal_saveManagement();
	return MENU_STAY;
}

menu_result menu_reciept_change_merchant_reciept_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;	
	if (ui_change_auto_merchant_receipt()) {
		terminal_config_save_file();
	}
    return MENU_STAY;
}


menu_result menu_reciept_change_customer_reciept_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (ui_change_customer_receipt()) {
		terminal_config_save_file();
	}
    return MENU_STAY;
}

menu_result menu_reciept_minumum_amount_for_print(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (ui_change_minimum_amount_for_print()) {
		terminal_config_save_file();
	}
    return MENU_STAY;
}

menu_result menu_show_battery_percentage(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	ui_show_battery_percentage();
	return MENU_STAY;
}

menu_result menu_connect_to_tms(void) {
	tms_connect(true);
	return MENU_STAY;
}


menu_result menu_reciept_change_bill_receipt_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (ui_change_bill_sec_receipte()) {
		terminal_config_save_file();
	}
    return MENU_STAY;
}

menu_result menu_reciept_change_reciept_paper_high_light(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (ui_change_reciept_paper_highlight()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}
menu_result menu_turning_business_change_status(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (ui_business_setting_turning_ratings_enable()) {
		terminal_config_save_file();
	}
	return MENU_STAY;
}


menu_result menu_shift_delete_all_shifts(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	terminal_shifts_reset_shifts_reports(false);
    return MENU_STAY;
}

menu_result menu_shift_get_report_by_date(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_show_shiftsby_date();
    return MENU_STAY;
}

menu_result menu_shift_get_report_by_number(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	merchant_show_shiftsby_number(0, NULL, NULL);
    return MENU_STAY;
}
menu_result menu_connection_settings(void *obj, size_t obj_size) {
	menu_result res = MENU_STAY;
	Menu *pConnectionSettings;
	Menu *pConnectionSettingsTel;
	Menu *pConnectionSettingsLan;
	Menu *pConnectionSettingsWifi;
	Menu *pConnectionSettingsGprs;

	pConnectionSettings = menu_create_menu(TXT(CONNECTION_SETTINGS), NULL, NULL, 0u, NULL, NULL, 0u);

	switch (g_device_model) {
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		{
			pConnectionSettingsTel = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_MODEM), NULL, NULL, 0u, NULL, NULL, 0u);
			{
				menu_create_sub_menu(pConnectionSettingsTel, TXT(SERVER_PHONE_NUMBER), menu_terminal_config_change_hdlc_tel1, obj, obj_size, NULL, NULL, 0u);
				menu_create_sub_menu(pConnectionSettingsTel, TXT(SECONDARY_PHONE_NUMBER), menu_change_hdlc_tel2, obj, obj_size, NULL, NULL, 0u);
				menu_create_sub_menu(pConnectionSettingsTel, TXT(MANAGER_CONNECTION_DIALUP_TONE), menu_change_hdlc_tone, obj, obj_size, NULL, NULL, 0u);
				menu_create_sub_menu(pConnectionSettingsTel, TXT(CONNECT_TO_MANAGEMENT_CODE), menu2_connect2_management_code, obj, obj_size, NULL, NULL, 0u);
				menu_create_sub_menu(pConnectionSettingsTel, TXT(SET_BAUD_RATE), menu2_set_baudrate, obj, obj_size, NULL, NULL, 0u);
			}
		}
		{
			pConnectionSettingsLan = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_GPRS), NULL, NULL, 0u, NULL, NULL, 0u);
			{
				menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_HOST_IP), menu_terminal_setting_host_ip, obj, obj_size, NULL, NULL, 0u);
				menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_HOST_PORT), menu_terminal_setting_host_port, obj, obj_size, NULL, NULL, 0u);
				menu_create_sub_menu(pConnectionSettingsLan, TXT(LOCAL_PORT), menu2_manager_connection_local_port, obj, obj_size, NULL, NULL, 0u);
				menu_create_sub_menu(pConnectionSettingsLan, TXT(MOBILE_DATA_APN), menu2_manager_connection_apn, obj, obj_size, NULL, NULL, 0u);
				menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_SSL), menu2_manager_connection_ssl, obj, obj_size, NULL, NULL, 0u);
			}
		}
	}
	break;
	case DEVICE_MODEL_D210_COLOR:{
		if (pal_system_get_capabilities(NULL).has_wifi) {
			pConnectionSettingsWifi = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_WIFI), NULL, NULL, 0u, NULL, NULL, 0u);
			menu_add_sub_i18n(pConnectionSettingsWifi, TXT_ITEM(SELECT_A_WI_FI_NETWORK), menu_wifi_search_networks, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsWifi, TXT(MANAGER_CONNECTION_LAN_DHCP), menu_change_wifi_dhcp, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(pConnectionSettingsWifi, TXT_ITEM(SERVER_IPV4_ADDRESS), menu_terminal_setting_host_ip, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(pConnectionSettingsWifi, TXT_ITEM(SERVER_PORT), menu_terminal_setting_host_port, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(pConnectionSettingsWifi, TXT_ITEM(CONNECTION_SECURITY_TLS), menu2_manager_connection_ssl, obj, obj_size, NULL, NULL, 0u);
		}
	}
	{
		pConnectionSettingsGprs = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_GPRS), NULL, NULL, 0u, NULL, NULL, 0u);
		{
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(MANAGER_CONNECTION_HOST_IP), menu_terminal_setting_host_ip, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(MANAGER_CONNECTION_HOST_PORT), menu_terminal_setting_host_port, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(LOCAL_PORT), menu2_manager_connection_local_port, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(MOBILE_DATA_APN), menu2_manager_connection_apn, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(MANAGER_CONNECTION_SSL), menu2_manager_connection_ssl, obj, obj_size, NULL, NULL, 0u);
		}
	}
	break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
		// pConnectionSettingsGprs = menu_CreateSubMenu(pConnectionSettings, "Connection Type GPRS", NULL, NULL);
	{
		menu_create_sub_menu(pConnectionSettings, TXT(MANAGER_CONNECTION_HOST_IP), menu_terminal_setting_host_ip, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pConnectionSettings, TXT(MANAGER_CONNECTION_HOST_PORT), menu_terminal_setting_host_port, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pConnectionSettings, TXT(LOCAL_PORT), menu2_manager_connection_local_port, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pConnectionSettings, TXT(MOBILE_DATA_APN), menu2_manager_connection_apn, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pConnectionSettings, TXT(MANAGER_CONNECTION_SSL), menu2_manager_connection_ssl, obj, obj_size, NULL, NULL, 0u);
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		pConnectionSettingsGprs = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_GPRS), NULL, NULL, 0u, NULL, NULL, 0u); {
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(MANAGER_CONNECTION_HOST_IP), menu_terminal_setting_host_ip, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(MANAGER_CONNECTION_HOST_PORT), menu_terminal_setting_host_port, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(LOCAL_PORT), menu2_manager_connection_local_port, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(MOBILE_DATA_APN), menu2_manager_connection_apn, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsGprs, TXT(MANAGER_CONNECTION_SSL), menu2_manager_connection_ssl, obj, obj_size, NULL, NULL, 0u);
		}
		pConnectionSettingsTel = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_MODEM), NULL, NULL, 0u, NULL, NULL, 0u);
		{
			menu_create_sub_menu(pConnectionSettingsTel, TXT(SERVER_PHONE_NUMBER), menu_terminal_config_change_hdlc_tel1, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsTel, TXT(SECONDARY_PHONE_NUMBER), menu_change_hdlc_tel2, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsTel, TXT(MANAGER_CONNECTION_DIALUP_TONE), menu_change_hdlc_tone, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsTel, TXT(CONNECT_TO_MANAGEMENT_CODE), menu2_connect2_management_code, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsTel, TXT(SET_BAUD_RATE), menu2_set_baudrate, obj, obj_size, NULL, NULL, 0u);
		}
		pConnectionSettingsLan = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_LAN), NULL, NULL, 0u, NULL, NULL, 0u);
		{
			menu_create_sub_menu(pConnectionSettingsLan, TXT(SERVER_IPV4_ADDRESS), menu_change_lan_host_ip, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_LAN_PORTNO), menu_change_lan_port_no, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_LAN_DHCP), menu_change_lan_dhcp, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_LAN_LOCAL_IP), menu_change_lan_local_ip, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(LOCAL_PORT_2), menu_change_lan_local_port_no, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(DEFAULT_GATEWAY), menu_change_lan_default_gateway, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(SUBNET_MASK), menu_change_lan_subnet_mask, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_SSL), menu2_manager_connection_ssl, obj, obj_size, NULL, NULL, 0u);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
		pConnectionSettingsTel = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_MODEM), NULL, NULL, 0u, NULL, NULL, 0u);
		{
			menu_create_sub_menu(pConnectionSettingsTel, TXT(SERVER_PHONE_NUMBER), menu_terminal_config_change_hdlc_tel1, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsTel, TXT(SECONDARY_PHONE_NUMBER), menu_change_hdlc_tel2, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsTel, TXT(MANAGER_CONNECTION_DIALUP_TONE), menu_change_hdlc_tone, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsTel, TXT(CONNECT_TO_MANAGEMENT_CODE), menu2_connect2_management_code, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsTel, TXT(SET_BAUD_RATE), menu2_set_baudrate, obj, obj_size, NULL, NULL, 0u);
		}
		pConnectionSettingsLan = menu_create_sub_menu(pConnectionSettings, TXT(CONNECTION_TYPE_LAN), NULL, NULL, 0u, NULL, NULL, 0u);
		{
			menu_create_sub_menu(pConnectionSettingsLan, TXT(SERVER_IPV4_ADDRESS), menu_change_lan_host_ip, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_LAN_PORTNO), menu_change_lan_port_no, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_LAN_DHCP), menu_change_lan_dhcp, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_LAN_LOCAL_IP), menu_change_lan_local_ip, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(LOCAL_PORT_2), menu_change_lan_local_port_no, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(DEFAULT_GATEWAY), menu_change_lan_default_gateway, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(SUBNET_MASK), menu_change_lan_subnet_mask, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pConnectionSettingsLan, TXT(MANAGER_CONNECTION_SSL), menu2_manager_connection_ssl, obj, obj_size, NULL, NULL, 0u);
		}
		break;
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		menu_create_sub_menu(pConnectionSettings, TXT(MANAGER_CONNECTION_HOST_IP), menu_terminal_setting_host_ip, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pConnectionSettings, TXT(MANAGER_CONNECTION_HOST_PORT), menu_terminal_setting_host_port, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pConnectionSettings, TXT(LOCAL_PORT), menu2_manager_connection_local_port, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pConnectionSettings, TXT(MOBILE_DATA_APN), menu2_manager_connection_apn, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(pConnectionSettings, TXT(MANAGER_CONNECTION_SSL), menu2_manager_connection_ssl, obj, obj_size, NULL, NULL, 0u);
	}
	break;
	}
	res = ui_show_menu(pConnectionSettings);
	menu_destroy_menu(pConnectionSettings);
	return res;
}
menu_result menu_merchant(void *obj, size_t obj_size) {
	menu_result res = MENU_STAY;
	Menu* merchantMenu;
	screen_clear();
	merchantMenu = menu_create_i18n(TXT_ITEM(MERCHANT), NULL, NULL, 0u, NULL, NULL, 0u);
	if (!merchantMenu) return MENU_STAY;

	menu_add_sub_i18n(merchantMenu, TXT_ITEM(REPORTS), menu_transaction_show_reports_menu, obj, obj_size, NULL, NULL, 0u);
	{
		Menu* receiptMenu = menu_add_sub_i18n(merchantMenu, TXT_ITEM(RECEIPT_SETTINGS), NULL, NULL, 0u, NULL, NULL, 0u);
		if (receiptMenu) {
			menu_add_sub_i18n(receiptMenu, TXT_ITEM(CUSTOMER_RECEIPT), menu_reciept_change_customer_reciept_status, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(receiptMenu, TXT_ITEM(MERCHANT_RECEIPT), menu_reciept_change_merchant_reciept_status, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(receiptMenu, TXT_ITEM(BILL_RECEIPT),     menu_reciept_change_bill_receipt_status, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(receiptMenu, TXT_ITEM(PRINT_CONTRAST),   menu_reciept_change_reciept_paper_high_light, obj, obj_size, NULL, NULL, 0u);
		}
	}
	{
		Menu* shiftMenu = menu_add_sub_i18n(merchantMenu, TXT_ITEM(SHIFT_MANAGEMENT), NULL, NULL, 0u, NULL, NULL, 0u);
		if (shiftMenu) {
			menu_add_sub_i18n(shiftMenu, TXT_ITEM(SHIFT_STATUS),     menu_shift_shift_status, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(shiftMenu, TXT_ITEM(PRINT_SHIFT_NO),  menu_shift_current_shift_number_print_status, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(shiftMenu, TXT_ITEM(CHANGE_SHIFT),     menu_shift_change_shift, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(shiftMenu, TXT_ITEM(RESET_SHIFT),      menu_shift_reset_current_shift, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(shiftMenu, TXT_ITEM(DELETE_ALL_SHIFTS),menu_shift_delete_all_shifts, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(shiftMenu, TXT_ITEM(SHIFT_REPORTS),    menu_shift_get_reports, obj, obj_size, NULL, NULL, 0u);
		}
	}
	menu_add_sub_i18n(merchantMenu, TXT_ITEM(KEYPAD_SOUND), menu_keyboard_sound_status, obj, obj_size, NULL, NULL, 0u);
	if (g_device_model == DEVICE_MODEL_D210_COLOR) {
		menu_add_sub_i18n(merchantMenu, TXT_ITEM(SLEEP_MODE), menu_energy_saving_status, obj, obj_size, NULL, NULL, 0u);
		if (pal_system_get_capabilities(NULL).has_wifi) {
			Menu* wifiSettingMenu;
			menu_add_sub_i18n(merchantMenu, TXT_ITEM(AUTO_SWITCH_NET), menu_connection_auto_change_status, obj, obj_size, NULL, NULL, 0u);
			wifiSettingMenu = menu_add_sub_i18n(merchantMenu, TXT_ITEM(WI_FI_SETTINGS), NULL, NULL, 0u, NULL, NULL, 0u);
			if (wifiSettingMenu) {
				menu_add_sub_i18n(wifiSettingMenu, TXT_ITEM(SEARCH_WI_FI), menu_wifi_search_networks, obj, obj_size, NULL, NULL, 0u);
				menu_add_sub_i18n(wifiSettingMenu, TXT_ITEM(TURN_OFF_WI_FI), menu_wifi_turn_off, obj, obj_size, NULL, NULL, 0u);
			}
		}
	}
	menu_add_sub_i18n(merchantMenu, TXT_ITEM(CHANGE_PASSWORD), menu_merchant_password_change, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(merchantMenu, TXT_ITEM(LANGUAGE),        menu_change_language, obj, obj_size, NULL, NULL, 0u);
	{
		Menu* qrSettingMenu = menu_add_sub_i18n(merchantMenu, TXT_ITEM(QR_SETTINGS), NULL, NULL, 0u, NULL, NULL, 0u);
		if (qrSettingMenu) {
			Menu* qrMobMenu = menu_add_sub_i18n(qrSettingMenu, TXT_ITEM(MOBILE_NUMBERS), NULL, NULL, 0u, NULL, NULL, 0u);
			if (qrMobMenu) {
			}
		}
	}
	{
		Menu* turningMenu = menu_add_sub_i18n(merchantMenu, TXT_ITEM(QUEUE_SYSTEM), NULL, NULL, 0u, NULL, NULL, 0u);
		if (turningMenu) {
			menu_add_sub_i18n(turningMenu, TXT_ITEM(QUEUE_STATUS), menu_turning_business_change_status, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(turningMenu, TXT_ITEM(RESET_QUEUE),  menu_turning_business_reset_turning, obj, obj_size, NULL, NULL, 0u);
		}
	}
	res = ui_show_menu(merchantMenu);
	menu_destroy_menu(merchantMenu);
	return res;
}
//===============================================================================================================================================

//===============================================================================================================================================
menu_result menu_supporter(void *obj, size_t obj_size) {
    return menu_support(obj, obj_size);
}
hps_cstr_define_from_ex(static, s_support_test_ip, 19, "185.14.163.42");
static unsigned short s_support_test_port   = 60332;

static menu_result menu_support_set_test_ip(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	ui_support_get_test_ip(s_support_test_ip, sizeof(s_support_test_ip));
	return MENU_STAY;
}

static menu_result menu_support_set_test_port(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	ui_support_get_test_port(&s_support_test_port);
	return MENU_STAY;
}

static menu_result menu_support_run_ping_test(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	ui_support_run_ping_test(s_support_test_ip);
	return MENU_STAY;
}

static menu_result menu_support_run_tcp_test(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	ui_support_run_tcp_test(s_support_test_ip, s_support_test_port);
	return MENU_STAY;
}

#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
#include "app/config/terminal_config.h"
static menu_result menu_debug_followup(enum terminal_debug_followup selected)
{
    const bool off = terminal_config_debug_followup() == selected;
    if (!off && terminal_has_pending_transactions()) {
        ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, TXT(PENDING_TRANSACTION));
        return MENU_STAY;
    }
    if (!ui_show_dialog(DIALOG_CANCEL_OK, 2, TXT(NEXT_PAYMENT_ONLY),
          off ? TXT(DISABLE_TEST) :
          (selected == TERMINAL_DEBUG_HOLD_0220 ? TXT(HOLD_0220) :
                                                TXT(SKIP_0210_READ))))
        return MENU_STAY;
    terminal_config_set_debug_followup(off ? TERMINAL_DEBUG_OFF : selected);
    LOG_INFO(LOG_MOD_APP, "Customer follow-up mode=%d", (int)terminal_config_debug_followup());
    ui_show_dialog(DIALOG_SHOW_ANY_KEY, 1, off ? TXT(TEST_DISABLED) :
        (selected == TERMINAL_DEBUG_HOLD_0220 ? TXT(MSG_0220_TEST_ENABLED) :
                                              TXT(MSG_0420_TEST_ENABLED)));
    return MENU_STAY;
}
static menu_result menu_debug_0220(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size; return menu_debug_followup(TERMINAL_DEBUG_HOLD_0220); }
static menu_result menu_debug_0420(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size; return menu_debug_followup(TERMINAL_DEBUG_DROP_0210); }
static bool menu_attach_followup_tests(Menu *parent, void *obj, size_t obj_size)
{
    Menu *tests = menu_add_sub_i18n(parent, TXT_ITEM(TRANSACTION_TESTS), NULL, NULL, 0u, NULL, NULL, 0u);
    return tests &&
        menu_add_sub_i18n(tests, TXT_ITEM(ARM_0220), menu_debug_0220, obj, obj_size, NULL, NULL, 0u) &&
        menu_add_sub_i18n(tests, TXT_ITEM(PREPARE_REVERSAL), menu_debug_0420, obj, obj_size, NULL, NULL, 0u);
}

#endif

static menu_result menu_followup_queue(void *obj, size_t size)
{
    char counts[48];
    bool enabled = followup_enabled();
    int confirms = followup_count(true);
    int reversals = followup_count(false);
    (void)obj;
    (void)size;
    hps_cstr_format(counts, sizeof(counts), "0220: %d / 0420: %d", confirms, reversals);
    if (ui_show_dialog(DIALOG_CANCEL_OK, 3,
        enabled ? TXT(QUEUE_ENABLED) : TXT(IMMEDIATE_MODE),
        counts, enabled ? TXT(USE_IMMEDIATE_MODE) :
                          TXT(USE_QUEUE_MODE))) {
        if (followup_set_enabled(!enabled)) {
            ui_show_dialog(DIALOG_SHOW_SLEEP, 1, TXT(SAVED));
        } else {
            ui_show_dialog(DIALOG_SHOW_ANY_KEY, 2, TXT(MODE_UNCHANGED),
                TXT(CHECK_QUEUE_FILE_AND_LINK));
        }
    }
    return MENU_STAY;
}

static bool raster_verify(void)
{
    int i;
    bool ok;
    hal_raster_enable(true);
    ok = raster_page_open(1);
    if (ok) {
        raster_page_line(0,TXT(RASTER_VERIFY),false);
        ok = raster_page_show();
    }
    hal_raster_enable(false);
    if (!ok) return false;
    keyboard_clear_buffer();
    for (i=0;i<160;++i) {
        char key = keyboard_get_key();
        if (key == KBD_KEY0+5) return true;
        if (key == KBD_CANCEL) break;
        timer_create_delay(50);
    }
    return false;
}

static menu_result menu_render_mode(void *obj, size_t size)
{
    (void)obj; (void)size;
    if (ui_show_dialog(DIALOG_CANCEL_OK,1,hal_raster_enabled() ? TXT(RASTER_DISABLE) : TXT(RASTER_ENABLE)))
        ui_show_dialog(DIALOG_SHOW_SLEEP,1,(hal_raster_enabled() || raster_verify()) && raster_toggle() ? TXT(SAVED) : TXT(OPERATION_FAILED));
    return MENU_STAY;
}

static menu_result show_code(hps_barcode_kind_t kind)
{
    int i;
    if (!raster_code_demo(kind,false)) {
        ui_show_dialog(DIALOG_SHOW_SLEEP,1,TXT(OPERATION_FAILED));
        return MENU_STAY;
    }
    keyboard_clear_buffer();
    for (i=0;i<200;++i) {
        char key = keyboard_get_key();
        if (key == KBD_CANCEL) return MENU_STAY;
        if (key == KBD_ENTER) break;
        timer_create_delay(50);
    }
    if (i<200 && ui_show_dialog(DIALOG_CANCEL_OK,1,TXT(PRINT_SAMPLE)) && !raster_code_demo(kind,true))
        ui_show_dialog(DIALOG_SHOW_SLEEP,1,TXT(RECEIPT_PRINT_FAILED));
    return MENU_STAY;
}
static menu_result menu_test_qr(void *obj,size_t size)
{ (void)obj; (void)size; return show_code(HPS_QR_L); }
static menu_result menu_test_linear(void *obj,size_t size)
{ (void)obj; (void)size; return show_code(HPS_CODE128_B); }

menu_result menu_support(void *obj, size_t obj_size) {
	menu_result res = MENU_STAY;
	Menu* managerMenu;

	screen_clear();
	managerMenu = menu_create_i18n(TXT_ITEM(SUPPORT), NULL, NULL, 0u, NULL, NULL, 0u);
	if (!managerMenu) return MENU_STAY;
#if defined(POS_DEBUG_FOLLOWUP) && !defined(RELEASE)
    if (!menu_attach_followup_tests(managerMenu, obj, obj_size)) {
        LOG_ERR(LOG_MOD_APP, "Failed to allocate transaction test menu");
        menu_destroy_menu(managerMenu);
        return MENU_STAY;
    }
#endif

    {
        Menu *networkRoot = menu_add_sub_i18n(managerMenu, TXT_ITEM(COMMUNICATIONS), NULL, NULL, 0u, NULL, NULL, 0u);
        if (!networkRoot) {
            menu_destroy_menu(managerMenu);
            return MENU_STAY;
        }
	menu_add_sub_i18n(networkRoot, TXT_ITEM(CONNECTION_TYPE),      menu2_manager_connection_type, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(networkRoot, TXT_ITEM(CONNECTION_SETTINGS_2),  menu_connection_settings, obj, obj_size, NULL, NULL, 0u);
	{
		Menu* netDiagMenu = menu_add_sub_i18n(networkRoot, TXT_ITEM(NETWORK_DIAGNOSTICS), NULL, NULL, 0u, NULL, NULL, 0u);
		if (netDiagMenu) {
			menu_add_sub_i18n(netDiagMenu, TXT_ITEM(SET_TEST_IP),     menu_support_set_test_ip, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(netDiagMenu, TXT_ITEM(SET_TEST_PORT),   menu_support_set_test_port, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(netDiagMenu, TXT_ITEM(RUN_PING_TEST),   menu_support_run_ping_test, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(netDiagMenu, TXT_ITEM(RUN_TCP_TEST),   menu_support_run_tcp_test, obj, obj_size, NULL, NULL, 0u);
		}
	}
    }
    {
        Menu *setupRoot = menu_add_sub_i18n(managerMenu, TXT_ITEM(TERMINAL_MANAGEMENT), NULL, NULL, 0u, NULL, NULL, 0u);
        if (!setupRoot) {
            menu_destroy_menu(managerMenu);
            return MENU_STAY;
        }
	menu_add_sub_i18n(setupRoot, TXT_ITEM(TERMINAL_CONFIG),      menu2_connect2_management, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(setupRoot, TXT_ITEM(CHANGE_MERCHANT),      menu_terminal_config_change_business_id, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(setupRoot, TXT_ITEM(MULTI_MERCHANT),       menu2_get_multi_merchant, obj, obj_size, NULL, NULL, 0u);
#ifndef _CFG_TST
	menu_add_sub_i18n(setupRoot, TXT_ITEM(CONNECT_TO_TMS),       menu2_connect2_tms, obj, obj_size, NULL, NULL, 0u);
#endif
    }
	menu_add_sub_i18n(managerMenu, TXT_ITEM(RESET_APPLICATION),    menu2_merchant_reset, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(managerMenu, TXT_ITEM(LANGUAGE),             menu_change_language, obj, obj_size, NULL, NULL, 0u);
	{
		Menu* otherSetting = menu_add_sub_i18n(managerMenu, TXT_ITEM(OTHER_SETTINGS), NULL, NULL, 0u, NULL, NULL, 0u);
		if (otherSetting) {
#ifndef RELEASE
			menu_add_sub_i18n(otherSetting, TXT_ITEM(MIN_PRINT_AMOUNT),  menu_reciept_minumum_amount_for_print, obj, obj_size, NULL, NULL, 0u);
#endif
			menu_add_sub_i18n(otherSetting, TXT_ITEM(RESET_MERCHANT_PIN), menu2_reset_pass, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(otherSetting, TXT_ITEM(MSG_2_LINE_TRACE_PRINT), menu2_two_line_on_off, obj, obj_size, NULL, NULL, 0u);
			menu_add_sub_i18n(otherSetting, TXT_ITEM(RECEIPT_SIGNATURE_2),  menu2_manager_receipt_sign, obj, obj_size, menu_check_manager_private_password, obj, obj_size);
			switch (g_device_model) {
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
				Menu* secretMenu = menu_add_sub_i18n(otherSetting, TXT_ITEM(SECRET_SETTINGS), NULL, NULL, 0u, menu_check_manager_secret_password, obj, obj_size);
				if (secretMenu) {
                    menu_add_sub_i18n(secretMenu, TXT_ITEM(FOLLOW_UP_QUEUES),
                        menu_followup_queue, obj, obj_size, menu_check_manager_secret_password, obj, obj_size);
					menu_add_sub_i18n(secretMenu, TXT_ITEM(BATTERY_LEVEL),     menu_show_battery_percentage, obj, obj_size, menu_check_manager_secret_password, obj, obj_size);
					menu_add_sub_i18n(secretMenu, TXT_ITEM(DATE_TIME),    menu_change_system_date_time, obj, obj_size, menu_check_manager_secret_password, obj, obj_size);
					menu_add_sub_i18n(secretMenu, TXT_ITEM(DEVELOPER_VERSION), menu_show_developer_version, obj, obj_size, menu_check_manager_secret_password, obj, obj_size);
				}
			}
		}
	}
	menu_add_sub_i18n(managerMenu, TXT_ITEM(SEND_CONFIRMATION), menu_merchant_set_confirmation_transaction_status, obj, obj_size, NULL, NULL, 0u);
    {
        Menu *tools = menu_add_sub_i18n(managerMenu,TXT_ITEM(RASTER_SETTINGS),NULL,NULL,0u,
            menu_check_manager_secret_password,obj,obj_size);
        if (tools) {
            menu_add_sub_i18n(tools,TXT_ITEM(RASTER_TOGGLE),menu_render_mode,obj,obj_size,NULL,NULL,0u);
            menu_add_sub_i18n(tools,TXT_ITEM(TEST_QR),menu_test_qr,obj,obj_size,NULL,NULL,0u);
            menu_add_sub_i18n(tools,TXT_ITEM(TEST_CODE128),menu_test_linear,obj,obj_size,NULL,NULL,0u);
        }
    }


	res = ui_show_menu(managerMenu);
	menu_destroy_menu(managerMenu);
	return res;
}

menu_result menu_transaction_show_reports_menu(void *obj, size_t obj_size) {
	menu_result res = MENU_STAY;
	Menu* reportsManagementMenu = NULL;
	screen_clear();

	if (terminal_has_business_id() == false) {
		ui_show_terminal_has_no_config();
		screen_clear();
		return res;
	}
	reportsManagementMenu = menu_create_i18n(TXT_ITEM(REPORTS), NULL, NULL, 0u, NULL, NULL, 0u);
	if (!reportsManagementMenu) return res;

	menu_add_sub_i18n(reportsManagementMenu, TXT_ITEM(LAST_TRANSACTION),   menu_transaction_get_report_last_transaction, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(reportsManagementMenu, TXT_ITEM(BY_NUMBER),          menu_transaction_get_report_by_number, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(reportsManagementMenu, TXT_ITEM(BY_DATE_TIME),     menu_transaction_get_report_by_date_time, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(reportsManagementMenu, TXT_ITEM(DAILY_SUMMARY),      menu_transaction_get_report_totally_day, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(reportsManagementMenu, TXT_ITEM(BY_TRACE_NUMBER),    menu_transaction_get_report_by_trace_number, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(reportsManagementMenu, TXT_ITEM(BY_REFERENCE_NO),   menu_transaction_get_report_by_reference_number, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(reportsManagementMenu, TXT_ITEM(ALL_TRANSACTIONS),   menu_transaction_get_report_totally, obj, obj_size, NULL, NULL, 0u);
	menu_add_sub_i18n(reportsManagementMenu, TXT_ITEM(CLEAR_ALL_REPORTS),  menu_transaction_delete_transactions_totally, obj, obj_size, NULL, NULL, 0u);

	res = ui_show_menu(reportsManagementMenu);
	menu_destroy_menu(reportsManagementMenu);
	return res;
}
menu_result menu2_manager_connection_type_short_key(void) {
	menu_result res = MENU_EXIT_ALL;
	Menu* connectionTypeMenu = NULL;
	//===============================================================================================
	switch (g_device_model) {
	case DEVICE_MODEL_D210_COLOR:
	{
		connectionTypeMenu = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (connectionTypeMenu) {
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_GPRS), menu_change_connection_type_gprs_shortkey, NULL, 0u, NULL, NULL, 0u);
			if (pal_system_get_capabilities(NULL).has_wifi) {
				menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_WIFI), menu_change_connection_type_wifi_shortkey, NULL, 0u, NULL, NULL, 0u);
			}
		}
	}
	break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		connectionTypeMenu = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (connectionTypeMenu) {
			connectionTypeMenu->selected_index = 1;
			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_GPRS), menu_change_connection_type_gprs_shortkey, NULL, 0u, NULL, NULL, 0u);
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		connectionTypeMenu = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (connectionTypeMenu) {
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				connectionTypeMenu->selected_index = 1;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				connectionTypeMenu->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				connectionTypeMenu->selected_index = 3;
			}

			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_GPRS), menu_change_connection_type_gprs_shortkey, NULL, 0u, NULL, NULL, 0u);
			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_MODEM), menu_change_connection_type_modem_shortkey, NULL, 0u, NULL, NULL, 0u);
			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_LAN), menu_change_connection_type_lan_shortkey, NULL, 0u, NULL, NULL, 0u);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		connectionTypeMenu = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (connectionTypeMenu) {
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_MODEM), menu_change_connection_type_modem_shortkey, NULL, 0u, NULL, NULL, 0u);
			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_LAN), menu_change_connection_type_lan_shortkey, NULL, 0u, NULL, NULL, 0u);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	{
		connectionTypeMenu = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (connectionTypeMenu) {
			connectionTypeMenu->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) ? 2 : 1;
			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_MODEM), menu_change_connection_type_modem_shortkey, NULL, 0u, NULL, NULL, 0u);
			menu_create_sub_menu(connectionTypeMenu, TXT(CONNECTION_TYPE_GPRS), menu_change_connection_type_gprs_shortkey, NULL, 0u, NULL, NULL, 0u);
		}
	}
		break;
	}
	//===============================================================================================

	res = ui_show_menu(connectionTypeMenu);
	menu_destroy_menu(connectionTypeMenu);
	return MENU_EXIT_ALL;
}
menu_result menu2_manager_connection_type(void *obj, size_t obj_size) {
	menu_result res = MENU_STAY;
	Menu* pManagerConnectionType=NULL;
	screen_clear();

	switch (g_device_model) {
	case DEVICE_MODEL_D210_COLOR:
		pManagerConnectionType = menu_create_i18n(TXT_ITEM(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (pManagerConnectionType) {
			pManagerConnectionType->selected_index = (terminal_config_get_connection_type() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_add_sub_i18n(pManagerConnectionType, TXT_ITEM(GPRS_SIM), menu_change_connection_type_gprs, obj, obj_size, NULL, NULL, 0u);
			if (pal_system_get_capabilities(NULL).has_wifi) {
				menu_add_sub_i18n(pManagerConnectionType, TXT_ITEM(WI_FI), menu_change_connection_type_wifi, obj, obj_size, NULL, NULL, 0u);
			}
		}
		break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		pManagerConnectionType = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if(pManagerConnectionType) {
			pManagerConnectionType->selected_index = 1;
			menu_create_sub_menu(pManagerConnectionType, TXT(CONNECTION_TYPE_GPRS), menu_change_connection_type_gprs, obj, obj_size, NULL, NULL, 0u);
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS: 
	{
		pManagerConnectionType = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (pManagerConnectionType) {
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				pManagerConnectionType->selected_index = 1;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				pManagerConnectionType->selected_index = 3;
			}

			menu_create_sub_menu(pManagerConnectionType, TXT(CONNECTION_TYPE_GPRS), menu_change_connection_type_gprs, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pManagerConnectionType, TXT(CONNECTION_TYPE_MODEM), menu_change_connection_type_modem, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pManagerConnectionType, TXT(CONNECTION_TYPE_LAN), menu_change_connection_type_lan, obj, obj_size, NULL, NULL, 0u);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		pManagerConnectionType = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (pManagerConnectionType) {
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_LAN) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 1;
			}
			else {
				pManagerConnectionType->selected_index = 1;//danger
			}
			menu_create_sub_menu(pManagerConnectionType, TXT(CONNECTION_TYPE_MODEM), menu_change_connection_type_modem, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pManagerConnectionType, TXT(CONNECTION_TYPE_LAN), menu_change_connection_type_lan, obj, obj_size, NULL, NULL, 0u);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
		pManagerConnectionType = menu_create_menu(TXT(CONNECTION_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
		if (pManagerConnectionType) {
			if (terminal_config_get_connection_type() == CONNECTION_TYPE_GPRS) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminal_config_get_connection_type() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 1;
			}
			else {
				pManagerConnectionType->selected_index = 1;//danger
			}
			menu_create_sub_menu(pManagerConnectionType, TXT(CONNECTION_TYPE_MODEM), menu_change_connection_type_modem, obj, obj_size, NULL, NULL, 0u);
			menu_create_sub_menu(pManagerConnectionType, TXT(CONNECTION_TYPE_GPRS), menu_change_connection_type_gprs, obj, obj_size, NULL, NULL, 0u);
		}
		break;
	}
	res = ui_show_menu(pManagerConnectionType);
	menu_destroy_menu(pManagerConnectionType);
	return res;
}


menu_result menu_shift_get_report_current_shift(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;

	merchant_show_current_shift();
	return MENU_STAY;
}
menu_result menu_shift_get_reports(void *obj, size_t obj_size) {
	menu_result res = MENU_STAY;
	Menu* shiftsReportsMenu;

	shiftsReportsMenu = menu_create_menu(TXT(SHIFT_REPORT_TYPE), NULL, NULL, 0u, NULL, NULL, 0u);
	{
		menu_create_sub_menu(shiftsReportsMenu, TXT(CURRENT_SHIFT), menu_shift_get_report_current_shift, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(shiftsReportsMenu, TXT(SHIFT_REPORT), menu_shift_get_report_by_number, obj, obj_size, NULL, NULL, 0u);
		menu_create_sub_menu(shiftsReportsMenu, TXT(ALL_SHIFT_REPORTS), menu_shift_get_report_by_date, obj, obj_size, NULL, NULL, 0u);
	}

	res = ui_show_menu(shiftsReportsMenu);
	menu_destroy_menu(shiftsReportsMenu);
	return res;
}
//==================================================================================================
static bool apn_confirmed;

static menu_result menu_apn_pick(const char *apn) {
	hps_cstr_copy(g_terminal_network_settings.gprs.apn, sizeof(g_terminal_network_settings.gprs.apn), apn);
	apn_confirmed = true;
	return MENU_EXIT_ALL;
}
menu_result menu_apn_set_apn_for_mci(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_apn_pick("MCINET");
}
menu_result menu_apn_set_apn_for_mtn(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_apn_pick("MTNIRANCELL");
}
menu_result menu_apn_set_apn_for_rightel(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_apn_pick("RIGHTEL");
}
menu_result menu_apn_set_apn_for_iran_kish(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_apn_pick("KICCC");
}
menu_result menu_apn_set_apn_for_samantel(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	return menu_apn_pick("samantel");
}
static menu_result menu_apn_set_apn_for_shatel(void *obj, size_t obj_size) {
    (void)obj;
    (void)obj_size;
    return menu_apn_pick("shatelmobile");
}
menu_result menu_apn_set_apn_from_user(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	if (!ui_change_connection_apn()) {
		return MENU_STAY;
	}
	apn_confirmed = true;
	return MENU_EXIT_ALL;
}
bool menu_apn_choose(void) {
	Menu* menuForSettingApn = menu_create_i18n(TXT_ITEM(SELECT_MOBILE_DATA_APN), NULL, NULL, 0u, NULL, NULL, 0u);
	apn_confirmed = false;
	if (!menuForSettingApn) return false;
    if (!menu_add_sub_i18n(menuForSettingApn, TXT_ITEM(MCI), menu_apn_set_apn_for_mci, NULL, 0u, NULL, NULL, 0u) ||
        !menu_add_sub_i18n(menuForSettingApn, TXT_ITEM(IRANCELL), menu_apn_set_apn_for_mtn, NULL, 0u, NULL, NULL, 0u) ||
        !menu_add_sub_i18n(menuForSettingApn, TXT_ITEM(RIGHTEL), menu_apn_set_apn_for_rightel, NULL, 0u, NULL, NULL, 0u) ||
        !menu_add_sub_i18n(menuForSettingApn, TXT_ITEM(SAMANTEL), menu_apn_set_apn_for_samantel, NULL, 0u, NULL, NULL, 0u) ||
        !menu_add_sub_i18n(menuForSettingApn, TXT_ITEM(IRAN_KISH), menu_apn_set_apn_for_iran_kish, NULL, 0u, NULL, NULL, 0u) ||
        !menu_add_sub_i18n(menuForSettingApn, TXT_ITEM(SHATEL_MOBILE), menu_apn_set_apn_for_shatel, NULL, 0u, NULL, NULL, 0u) ||
        !menu_add_sub_i18n(menuForSettingApn, TXT_ITEM(OTHER_CUSTOM), menu_apn_set_apn_from_user, NULL, 0u, NULL, NULL, 0u)) {
        menu_destroy_menu(menuForSettingApn);
        return false;
    }
	ui_show_menu(menuForSettingApn);
	menu_destroy_menu(menuForSettingApn);
	return apn_confirmed;
}

void menu_apn_set_apn(void) {
	if (menu_apn_choose()) {
		terminal_config_save_network();
		net_cleanup();
		(void)terminal_prepare_mobile_data();
	}
}
//market=============================================================================================
menu_result menu_customer_market0(void) {
	hps_memset(fixedAmount, 0, sizeof(fixedAmount));
	fixedOtherAmount = true;

	return MENU_EXIT_ALL;
}
//Gas==================================================
//============================================================================================================
//============================================================================================================
menu_result menu_customer_business_turning_turn_to_customer() {
	switch (g_terminal_business_settings.turningRatingsSetting.status) {
	case true:
		++g_terminal_business_settings.turningRatingsSetting.current_turn;
		terminal_config_save_file();
		customer_turning_print_current_turn_for_customer();
		break;
	case false:
		break;
	}
	return MENU_STAY;
}
menu_result menu_customer_business_turning_reset_turning() {
	switch (g_terminal_business_settings.turningRatingsSetting.status) {
	case true:
	{
		if (menu_check_terminal_password(TXT(QUEUE_SYSTEM_2))) {
			if (ui_confirm_reseting_turning() == true) {
				show_message_box(TXT(RESET_QUEUE_2), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
				g_terminal_business_settings.turningRatingsSetting.current_turn = 0;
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
menu_result menu_turning_business_reset_turning(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	
	switch (g_terminal_business_settings.turningRatingsSetting.status) {
	case true:
	{
		if (ui_confirm_reseting_turning() == true) {
			g_terminal_business_settings.turningRatingsSetting.current_turn = 0;
			terminal_config_save_file();
			show_message_box(TXT(RESET_QUEUE_2), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_ANY_KEY);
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
menu_result menu_change_system_date_time(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	//if (ui_setSystemDateTime()) {
	//	terminalConfig_saveFile();
	//}
	LOG_DBG(LOG_MOD_EVENT, "test");
	event_management_check_configuration(NULL, "{firstTimeStatus: true}");
	return MENU_STAY;
}

menu_result menu_show_developer_version(void *obj, size_t obj_size) {
    (void)obj; (void)obj_size;
	ui_show_developer_version();
	return MENU_STAY;
}

