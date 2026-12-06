
#include "Menu.h"
#include "pal/pal_system.h"
#include "hps/hps_containers.h"

hps_cstr_define(g_DirectChargeMobileNo, 12);
hps_cstr_define(g_DirectChargeAmount, 12);
Operator g_OperatorType;
int  g_Oil_Type = 0;
hps_cstr_define(g_testUnitPassword, 5);
hps_cstr_define_from_ex(const, testUnitPassword, 5, "0852");
TopupType g_TopUptype;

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
	menu->has_i18n_title = false;
	menu->rendered_lang = LANG_FA;
	menu->action = action;
	menu->guard = guard;
	return menu;
}

static Menu* menu_attachSubNode(Menu* pMenu, Menu* child) {
	if (!pMenu || !child) {
		if (child) {
			menu_destroyMenu(child);
		}
		return NULL;
	}
	if (pMenu->submenu.length >= MENU_MAXIMUM_NUMBER_OF_SUB_MENU) {
		LOG_WARN(LOG_MOD_UI, "menu subMenu full (%d/%d)", pMenu->submenu.length, MENU_MAXIMUM_NUMBER_OF_SUB_MENU);
		menu_destroyMenu(child);
		return NULL;
	}
	pMenu->submenu.data[pMenu->submenu.length++] = child;
	return child;
}

const char* menu_getRenderedTitle(const Menu* menu, char* outBuf, unsigned int outCap) {
	if (!menu || !outBuf || outCap == 0u) {
		return "";
	}
	if (menu->has_i18n_title) {
		const char* utf8 = lang_resolve(&menu->i18n_title);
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


static menu_result menu_setLangPersian(void) {
	lang_set(LANG_FA);
	terminalConfig.reserved[21] = (char)LANG_FA;
	terminalConfig_saveFile();
	LOG_INFO(LOG_MOD_CONFIG, "Language switched to Persian (fa)");
	return MENU_STAY;
}

static menu_result menu_setLangEnglish(void) {
	lang_set(LANG_EN);
	terminalConfig.reserved[21] = (char)LANG_EN;
	terminalConfig_saveFile();
	LOG_INFO(LOG_MOD_CONFIG, "Language switched to English (en)");
	return MENU_STAY;
}

menu_result menu_changeLanguage(void) {
	menu_result res = MENU_STAY;
	Menu* langMenu = menu_createI18n(I18N_FA_EN("تغییر زبان", "Language"), NULL, NULL);
	if (!langMenu) return MENU_STAY;
	langMenu->selected_index = (lang_get() == LANG_EN) ? 2 : 1;
	menu_addSubText(langMenu, "فارسی",   menu_setLangPersian, NULL);
	menu_addSubText(langMenu, "English", menu_setLangEnglish, NULL);
	res = ui_ShowMenu(langMenu);
	menu_destroyMenu(langMenu);
	return res;
}

bool ui_changeMinimumAmountForPrint(void) {
	hps_cstr_define(szAmount, 12);
	hps_cstr_define(pAmount, 12);
	hps_cstr_define(input, 12);
	int nL = 0;

    
	while (true) {

		terminalConfig_getMinimumAmountForPrint(pAmount);
		if (atoi(pAmount) != 0) {
			sprintf(input, "%d", atoi(pAmount));
		}
		keyboard_clearBuffer();

		screen_clear();
	

		switch (screen_isColor()) {
		case true:
			showMessageBox(TR("وضعیت رسید اول", "Minimum Print Amount"), NULL, NULL, UNKHOWN, NULL);
			displayShowTextCenterNew(2, TR_CP1256("حذف تراکنشها انجام شود", "Minimum Print Amount"));
			displayShowTextCenterNew(3, TR_CP1256("ورود حداقل مبلغ چاپ", "Rials"));
			nL = 4;
			break;
		case false:
			showMessageBox(TR("وضعیت رسید اول", "Minimum Print Amount"), TR("ورود حداقل مبلغ چاپ", "Rials"), NULL, UNKHOWN, NULL);
			nL = 3;
			break;
		}
		switch (screen_isColor()) {
		case true:
			fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_32_DOTS_HEIGHT_BOLD));
			break;
		case false:
			break;
		}

		if (ui_GetNumber_New(input, 12, nL, false, true, false, false)) {
			int len = strlen(input);
			strcpy(szAmount, "000000000000");
			if (len > 0) {
				memcpy(szAmount + (12 - len), input, len);
				strcpy(input, szAmount);
			}
			switch (screen_isColor()) {
			case true:
				fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
				break;
			case false:
				break;
			}
			if (atoi(input) < MINIMUM_AMOUNT_TO_PRINT) {
				showMessageBox(TR("شیفتی وجود ندارد", "Amount Under Minimum Level"), NULL, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
				screen_clear();
				continue;
			}
			terminalConfig_setMinimumAmountForPrint(input);
			return true;
		}
		else {
			break;
		}
	}

	switch (screen_isColor()) {
	case true:
		fontManagement_arabic_selectScreenFont(screenFontFileHandle, fontManagement_arabic_getDisplay(FONET_MANAGEMENT_SCREEN_INDEX_OF_08_DOTS_HEIGHT));
		break;
	case false:
		break;
	}
	return false;
}

void menu_displayMainMenuForMonoDevices(void) {
	Menu* menu = NULL;
    menu = menu_createMenu(TR("را بکشید", "منو"), NULL, NULL);
	if (menu == NULL)
		return;
	{
		menu_createSubMenu(menu, TR("منو", "Customer"), menu_showCustomerMenuBeforeGettingCardTrack2, NULL);
		menu_createSubMenu(menu, TR("شماره پایانه", "Merchant"), menu_merchant, &getTerminalPassword);
		menu_createSubMenu(menu, TR("تغییر رمز پذیرنده", "Manager"),  menu_supporter , &getManagerPassword);
	}
	ui_ShowMenu(menu);
	menu_destroyMenu(menu);
}
void menu_displayMainMenuForColorDevices(void) {
	menu_result menuFunction = MENU_STAY;

GoBack:
	timer_start(&menuTimer);
	screen_clear();
	bmp_DrawBgImage(0, 0, "Menu.jpg");
	while (!timer_isTimedOut(&menuTimer)) {
		char keyPressedByUser = -1;
		if (!(keyPressedByUser = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}

		switch (keyPressedByUser) {
		case KBD_KEY1:
		{
			menuFunction = menu_showCustomerMenuBeforeGettingCardTrack2();
			if (menuFunction == MENU_STAY) {
				goto GoBack;
			}
		}
		break;

		case KBD_KEY2:
		{
			if (menu_CheckTerminalPassword(-1)) {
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
			if (menu_CheckManagerDynamicPassword(-1)) {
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
			switch (screen_isColor()) {
			case true:
				if (uiShowDialog(DIALOG_CANCEL_OK, 1, TR("چاپ رسید دوم", "Ask Poweroff"))) {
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
void menu_MainMenu() {
	screen_clear();
	(screen_isColor()) ?
		menu_displayMainMenuForColorDevices()
		:
		menu_displayMainMenuForMonoDevices();
}
Menu* menu_createI18n(i18n_text_t title, menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = menu_alloc_node(action, guard);
	if (!menu) return NULL;
	menu->i18n_title = title;
	menu->has_i18n_title = true;
	menu->rendered_lang = lang_get();
	fontManagement_utf8ToPaxPS(lang_resolve(&menu->i18n_title), menu->title, sizeof(menu->title));
	return menu;
}
Menu* menu_addSubI18n(Menu* parent, i18n_text_t title, menu_action_fn_t action, menu_guard_fn_t guard) {
	return menu_attachSubNode(parent, menu_createI18n(title, action, guard));
}
Menu* menu_createText(const char* utf8Title, menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = menu_alloc_node(action, guard);
	if (!menu) return NULL;
	menu->has_i18n_title = false;
	if (utf8Title) {
		fontManagement_utf8ToPaxPS(utf8Title, menu->title, sizeof(menu->title));
	}
	return menu;
}
Menu* menu_addSubText(Menu* parent, const char* utf8Title, menu_action_fn_t action, menu_guard_fn_t guard) {
	return menu_attachSubNode(parent, menu_createText(utf8Title, action, guard));
}
Menu* menu_createMenu(const char* title, menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = menu_alloc_node(action, guard);
	intptr_t code = (intptr_t)title;
	int line = 5;
	if (!menu) return NULL;
	if ((-line) <= code && code <= (-1)) {
		strncpy(menu->title, (char*)terminalConfig.sharings[-1 - (int)code].uName, MENU_TITLE_LENGTH);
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
		char szDisplayNumber[32] = { 0 };
		char tmpUtf8[48] = { 0 };
		common_ThousandsGroup(amount_market, szDisplayNumber);
		sprintf(tmpUtf8, "%s %s", szDisplayNumber, TR("ریال", "Rial"));
		fontManagement_utf8ToPaxPS(tmpUtf8, menu->title, sizeof(menu->title));
	}
	else if (title != NULL) {
		fontManagement_utf8ToPaxPS(title, menu->title, sizeof(menu->title));
	}
	menu->title[MENU_TITLE_LENGTH] = '\0';
	return menu;
}
void menu_destroySubMenu(Menu* menu) {
	menu_pool_free(menu);
}
void menu_destroyMenu(Menu* pMenu) {
	if (!pMenu) return;
	for (int i = 0; i < pMenu->submenu.length; i++) {
		menu_destroyMenu(pMenu->submenu.data[i]);
	}
	menu_pool_free(pMenu);
}
Menu* menu_createSubMenu(Menu* parent, const char* title, menu_action_fn_t action, menu_guard_fn_t guard) {
	return menu_attachSubNode(parent, menu_createMenu(title, action, guard));
}
Menu* menu_createLegacyCp1256(char* title, menu_action_fn_t action, menu_guard_fn_t guard) {
	Menu* menu = menu_alloc_node(action, guard);
	if (!menu) return NULL;
	if (title) {
		fontManagement_arabic_convertStringToPaxPS(title, -1, true);
		strncpy(menu->title, title, MENU_TITLE_LENGTH);
		menu->title[MENU_TITLE_LENGTH] = '\0';
	}
	return menu;
}
Menu* menu_addSubLegacyCp1256(Menu* parent, char* title, menu_action_fn_t action, menu_guard_fn_t guard) {
	return menu_attachSubNode(parent, menu_createLegacyCp1256(title, action, guard));
}
//==================================================================================================
void menu_showCustomerMenuAfterGettingCardTrack2(char* inputMagneticCardTrack2) {
	int inputMagneticCardTrack2Length = strlen(inputMagneticCardTrack2);
	if (0 > inputMagneticCardTrack2Length || inputMagneticCardTrack2Length > 37) {
		return;
	}
	_netConnect2Management = 0;//danger
	strcpy(customer_magneticCard_track2, inputMagneticCardTrack2);
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	LOG_DBG(LOG_MOD_TERM_CHG, "customer_magneticCard_track2: %s", (const char*)(customer_magneticCard_track2));
#endif
	menu_customer_showMenu();
	magneticCardReader_readWithoutWaitting(NULL);
}

menu_result menu_showCustomerMenuBeforeGettingCardTrack2() {
	//-----------------------------------------------------------------------------------------------------------------------------
	{
		bool sendReversalStatus = true;
		if (terminal_checkIsThereAnyTransactionForSending()) {
			int i;
			sendReversalStatus = false;
			for (i = 0; i < 3; i++) {
				if (terminal_sendTheRemainingTransaction(true)) {
					transaction_setOkLastTransaction();
					timer_createDelay(500);
					sendReversalStatus = true;
					break;
				}
			}
		}
		if (sendReversalStatus == false) {
			return MENU_STAY;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	magneticCardReader_reset();
	//-----------------------------------------------------------------------------------------------------------------------------
	return menu_customer_showMenu();
}
//=================================================================================================================================
//==================================================================================================
menu_result menu_customer_purchaseCharity1(void) {
	_CharityIndex = 1;
	_CharityParentIndex = 1;
    _CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchaseCharity2(void) {
	_CharityIndex = 2;
	_CharityParentIndex = 1;
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchaseCharity3(void) {
	_CharityIndex = 3;
	_CharityParentIndex = 1;
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchaseCharity4(void) {
	_CharityIndex = 4;
	_CharityParentIndex = 1;
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchaseCharity5(void) {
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
menu_result menu_customer_showMenu(void) {	
	menu_result menuFunctionResult = MENU_EXIT_ALL;
	int ret = -1;
	Menu* customerMenu = NULL;
	//-----------------------------------------------------------------------------------------------------------------------------
	g_Oil_Type = 0;
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminal_hasBusinessId() == false) {
		ui_showTerminalHasNoConfig();
		switch (terminal_hasBusinessId()) {
		case false:
			LOG_MARK(LOG_MOD_EVENT);
			menu_terminalConfig_changeBusinessId();
			LOG_MARK(LOG_MOD_EVENT);
			break;
		case true:
			break;
		}
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	switch (battery_isReadyForTransaction())	{
	case true:
		break;
	case false:
		showMessageBox(TR("دستگاه فاقدپیکربندی است", "Err1 Low Battery"), TR("باتری پایانه ", "Err1 Low Battery"), MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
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
		switch (terminalConfig_getConnectionType()) {
		case CONNECTION_TYPE_GPRS:
			showMessageBox(TR("تغییر خودکار", "Can Not Connect"), NULL, MB_WARRNING, TOP, NULL);
			timer_start(&menuTimer);
			while (!(keyboard_getKey())) {
				if (timer_isTimedOut(&menuTimer)) {
					goto cleanup;
				}
				timer_createDelay(100);
				continue;
			}
			goto cleanup;
			break;

		case CONNECTION_TYPE_HDLC:
		case CONNECTION_TYPE_LAN:
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? TR("شبکه موجود نمیباشد", "Error No Line Found") : TR("رمزخودرا واردکنید", "Error No Network Found"));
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
	if (!(customerMenu = menu_createMenu(TR("منو", "Customer"), NULL, NULL))) {
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
#ifdef _PARMISS
	if (!terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SALE_INDEX]) {
	}
#else
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SALE_INDEX] == MENU_STATUS_SALE_ACTIVE || terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SALE_INDEX] == 3) {
		if (0) {}
		else if (0) {}
		else if (0) {}
		else if (0) {} else {
			menu_createSubMenu(customerMenu, TR("مشتری", "Customer Purchase"), menu_customer_purchaseNormal, NULL);
		}
	}
#endif
	//-----------------------------------------------------------------------------------------------------------------------------

	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SHARING_INDEX] == MENU_STATUS_SHARING_ACTIVE) {
		if (0) {}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SPECIAL_PROJECTS_INDEX] == MENU_STATUS_SPECIAL_SERVICES_ACTIVE) {
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_BALANCE_INDEX] == MENU_STATUS_BALANCE_ACTIVE) {
		menu_createSubMenu(customerMenu, TR("شماره پایانه", "Customer Balance"), menu_customer_getBalance, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_BILL_INDEX] == MENU_STATUS_BILL_PAYMENT_ACTIVE) {
		menu_createSubMenu(customerMenu, TR("همراه اول", "Customer Bill Payment"), menu_customer_payBill, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_CHARGE_INDEX] == MENU_STATUS_CHARGE_ACTIVE) {
		Menu* chargeMenu = NULL;
		if (!(chargeMenu = menu_createSubMenu(customerMenu, TR("انجام گردید", "Customer Mobile Top-Up"), NULL, NULL))) {
			goto cleanup;
		}
		//=========================================================================================================================
		{
			Menu* directChargeMenu;
			if (!(directChargeMenu = menu_createSubMenu(chargeMenu, TR("نوع گزارش", "Customer Mobile Direct Charge"), NULL, NULL))) {
				goto cleanup;
			}
			{
				{
					Menu* directChargeOfMciMenu = NULL;
					if (!(directChargeOfMciMenu = menu_createSubMenu(directChargeMenu, TR("ایرانسل", "Customer Mobile Top-Up MCI"), NULL, NULL))) {
						goto cleanup;
					}
					menu_createSubMenu(directChargeOfMciMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_ShowCustomer_DirectCharge_Normal_Mci, NULL);

				}
				{
					Menu* directChargeOfMtnMenu = NULL;
					if (!(directChargeOfMtnMenu = menu_createSubMenu(directChargeMenu, TR("خرید شارژ", "Customer Mobile Top-Up Irancell"), NULL, NULL))) {
						goto cleanup;
					}
					menu_createSubMenu(directChargeOfMtnMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_ShowCustomer_DirectCharge_Normal_Mtn, NULL);
					menu_createSubMenu(directChargeOfMtnMenu, TR("معمولی", "Charge Direct Wonderful"), menu_ShowCustomer_DirectCharge_Wonderful, NULL);

				}
				{
					Menu* directChargeOfRightelMenu = NULL;
					if (!(directChargeOfRightelMenu = menu_createSubMenu(directChargeMenu, TR("نمایش تراکنشها", "Customer Rightel"), NULL, NULL))) {
						goto cleanup;
					}
					menu_createSubMenu(directChargeOfRightelMenu, TR("نوع شارژمستقیم", "Charge Direct Normal"), menu_ShowCustomer_DirectCharge_Normal_Rtl, NULL);
					menu_createSubMenu(directChargeOfRightelMenu, TR("شماره نادرست می باشد.", "Charge Direct Sensational"), menu_ShowCustomer_DirectCharge_Sensational, NULL);
				}
			}
		}
		//=========================================================================================================================
		{		
			Menu* normalChargeMenu;
			if (!(normalChargeMenu = menu_createSubMenu(chargeMenu, TR("انجام گردید", "Customer Mobile Top-Up"), NULL, NULL))) {
				goto cleanup;
			}
			{
				{
					Menu* normalChargeOfMciMenu = NULL;
					if (!(normalChargeOfMciMenu = menu_createSubMenu(normalChargeMenu, TR("ایرانسل", "Customer Mobile Top-Up MCI"), NULL, NULL))) {
						goto cleanup;
					}
					{
						////1000 and 2000 tomans charge has removed by MCI operator, therefore this menu must be removed
						//menu_createSubMenu(normalChargeOfMciMenu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_normalChargeOfMci10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMciMenu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_normalChargeOfMci20000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_normalChargeOfMci50000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_normalChargeOfMci100000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_normalChargeOfMci200000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_normalChargeOfMci500000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_normalChargeOfMci1000000Rials, NULL);
					}
				}
				{
					Menu* normalChargeOfMtnMenu = NULL;
					if (!(normalChargeOfMtnMenu = menu_createSubMenu(normalChargeMenu, TR("خرید شارژ", "Customer Mobile Top-Up Irancell"), NULL, NULL))) {
						goto cleanup;
					}
					{
						//menu_createSubMenu(normalChargeOfMtnMenu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_normalChargeOfMtn10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_normalChargeOfMtn20000Rials, NULL);
						menu_createSubMenu(normalChargeOfMtnMenu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_normalChargeOfMtn50000Rials, NULL);
						menu_createSubMenu(normalChargeOfMtnMenu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_normalChargeOfMtn100000Rials, NULL);
						menu_createSubMenu(normalChargeOfMtnMenu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_normalChargeOfMtn200000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_normalChargeOfMtn500000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_normalChargeOfMtn1000000Rials, NULL);
					}
				}
				{
					Menu* normalChargeOfRightelMenu = NULL;
					if (!(normalChargeOfRightelMenu = menu_createSubMenu(normalChargeMenu, TR("نمایش تراکنشها", "Customer Rightel"), NULL, NULL))) {
						goto cleanup;
					}
					{
						//menu_createSubMenu(normalChargeOfRightelMenu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_normalChargeOfRightel10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfRightelMenu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_normalChargeOfRightel20000Rials, NULL);
						menu_createSubMenu(normalChargeOfRightelMenu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_normalChargeOfRightel50000Rials, NULL);
						menu_createSubMenu(normalChargeOfRightelMenu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_normalChargeOfRightel100000Rials, NULL);
						menu_createSubMenu(normalChargeOfRightelMenu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_normalChargeOfRightel200000Rials, NULL);
						menu_createSubMenu(normalChargeOfRightelMenu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_normalChargeOfRightel500000Rials, NULL);
					}
				}
				//=================================================================================================================
			}
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_PURCHASE_WITH_ID_INDEX] == MENU_STATUS_PURCHASE_WITH_ID_ACTIVE) {
		int stringId = -1;
		menu_createSubMenu(customerMenu, stringId, menu_customer_purchaseWithId, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (0) {}
	//-----------------------------------------------------------------------------------------------------------------------------
	{
		int indexTitle = -6;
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
	menuFunctionResult = ui_ShowMenu(customerMenu);
	//-----------------------------------------------------------------------------------------------------------------------------
	if (m_AutoChangeConnection == true && terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		terminalConfig_setConnectionType(CONNECTION_TYPE_WIFI);
		RouteSetDefault(WIFI_ROUTE_NUM);
		terminalConfig_saveFile();
		m_AutoChangeConnection = false;
	}
	else if (m_AutoChangeConnection == true && terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) {
		terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
		RouteSetDefault(GPRS_ROUTE_NUM);
		terminalConfig_saveFile();
		m_AutoChangeConnection = false;
	}
	return menuFunctionResult;
	//-----------------------------------------------------------------------------------------------------------------------------
cleanup:
	net_postDisconnect();
	if (customerMenu) {
		menu_destroyMenu(customerMenu);
	}
	return menuFunctionResult;
}
//==================================================================================================
//==================================================================================================

//===============================================================================================
//added
menu_result menu_ChangeConnectionTypeModem_testUnit(void) {
	//backup_connectionType
	unsigned char connectionType;
	bool connectionShouldChange = true;


	connectionType = terminalConfig_getConnectionType();
	
	if (connectionType == CONNECTION_TYPE_HDLC) {
		connectionShouldChange = false;
	}

	if (connectionShouldChange == true) {
		merchant_ChangeConnectionType(CONNECTION_TYPE_HDLC);
	}

	beh_ResetStatusBar();
    testUnit_purchase(true, false);


	if (connectionShouldChange == true) {
		terminalConfig_setConnectionType(connectionType);
	}

	terminalConfig_saveFile();
	return MENU_EXIT_ALL;
}
menu_result menu_ChangeConnectionTypeLAN_testUnit(void)  {
	//backup_connectionType
	unsigned char connectionType;
	bool connectionShouldChange = true;

	connectionType = terminalConfig_getConnectionType();

	if (connectionType == CONNECTION_TYPE_LAN) {
		connectionShouldChange = false;
	}

	if (connectionShouldChange == true) {
		merchant_ChangeConnectionType(CONNECTION_TYPE_LAN);
	}

	beh_ResetStatusBar();
	testUnit_purchase(true, false);

	if (connectionShouldChange == true) {
		terminalConfig_setConnectionType(connectionType);
	}

	terminalConfig_saveFile();
	return MENU_EXIT_ALL;
}
menu_result menu_ChangeConnectionTypeGPRS_testUnit(void) {
	//backup_connectionType
	unsigned char connectionType;
	int routeDefault;
	bool connectionShouldChange = true;

	connectionType = terminalConfig_getConnectionType();
	routeDefault = RouteGetDefault();


	if (connectionType == CONNECTION_TYPE_GPRS || routeDefault == GPRS_ROUTE_NUM) {
		connectionShouldChange = false;
	}

	if (connectionShouldChange == true) {
		terminalConfig_setConnectionType(CONNECTION_TYPE_GPRS);
		screen_showStringOnCenter(2, TR_CP1256("در حال بارگذاری ...", "Please Wait"));
		m_ForceDisconnect = true;
		if (net_init() == -1) {
		    goto cleanup;
		}
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, TR("اینترنت", "Change Connection Type Succeeded"), TR("تلفن", "Connection Type GPRS"), TR("نوع ارتباط به", "Change Connection Type Succeeded"));
		RouteSetDefault(GPRS_ROUTE_NUM);
	}


	beh_ResetStatusBar();
	testUnit_purchase(true, false);

	cleanup:
	if (connectionShouldChange == true) {
		terminalConfig_setConnectionType(connectionType);
		RouteSetDefault(routeDefault);
	}
	terminalConfig_saveFile();
	return MENU_EXIT_ALL;
}
menu_result menu_ChangeConnectionTypeWifi_testUnit(void) {
	//backup_connectionType
	unsigned char connectionType;
	int routeDefault;
	bool connectionShouldChange = true;
	WifiConnectionConfig wifisetting;

	connectionType = terminalConfig_getConnectionType();
	routeDefault = RouteGetDefault();

	if (connectionType == CONNECTION_TYPE_WIFI || routeDefault == WIFI_ROUTE_NUM) {
		connectionShouldChange = false;
	}

	if (connectionShouldChange == true) {
		wifi_getWifiConnectionConfig(&wifisetting);
		merchant_ChangeConnectionType(CONNECTION_TYPE_WIFI);
		RouteSetDefault(WIFI_ROUTE_NUM);
	}

	beh_ResetStatusBar();
	testUnit_purchase(true, false);

	if (connectionShouldChange == true) {
		terminalConfig_setConnectionType(connectionType);
		RouteSetDefault(routeDefault);
		wifi_setWifiConnectionConfig(&wifisetting);
		wifi_disConnectFromCurrentWifiInformation();
		wifi_closeWifiModule();
		screen_icon_set(SCREEN_ICON_WIFI, SCREEN_ICON_DISABLE);
	}

	terminalConfig_saveFile();
	return MENU_EXIT_ALL;
}


menu_result menu2_Manager_connectionType_testUnit(void) {
	menu_result res = MENU_EXIT_ALL;
	
	Menu* connectionTypeMenu = NULL;


	//===============================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	{
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS_testUnit, NULL);
			{
				unsigned char sTermInfo[32] = { 0 };
				pal_system_get_term_info(sTermInfo);
				if (sTermInfo[11] != 0) {
					menu_createSubMenu(connectionTypeMenu, TR("شناسه اشتباه است", "Connection Type WiFi"), menu_ChangeConnectionTypeWifi_testUnit, NULL);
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
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = 1;
			menu_createSubMenu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS_testUnit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
	{
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				connectionTypeMenu->selected_index = 1;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				connectionTypeMenu->selected_index = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				connectionTypeMenu->selected_index = 3;
			}

			menu_createSubMenu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS_testUnit, NULL);
			menu_createSubMenu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem_testUnit, NULL);
			menu_createSubMenu(connectionTypeMenu, TR("جی پی آر اس", "Connection Type LAN"), menu_ChangeConnectionTypeLAN_testUnit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem_testUnit, NULL);
			menu_createSubMenu(connectionTypeMenu, TR("جی پی آر اس", "Connection Type LAN"), menu_ChangeConnectionTypeLAN_testUnit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	{
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem_testUnit, NULL);
			menu_createSubMenu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS_testUnit, NULL);
		}
	}
	break;
	}
	//===============================================================================================
	res = ui_ShowMenu(connectionTypeMenu);
	menu_destroyMenu(connectionTypeMenu);
	return MENU_STAY;
}

menu_result menu_test(void) {
	bool bRes=true;
	if (terminal_checkIsThereAnyTransactionForSending()) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_TERM_CHG, "menu_terminalConfig_changeBusinessId() 1-3");
#endif
		int i;
		bRes = false;
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
			net_postDisconnect_new();
		}
		//else if(terminalConfig.connectionType == CONNECTION_TYPE_LAN) {
			//net_cleanup();
		//}
		for (i = 0; i < 2; i++) {
			if (terminal_sendTheRemainingTransaction(true)) {
				bRes = true;
				break;
			}
		}
	}
	if (bRes) {
		return menu2_Manager_connectionType_testUnit();
	}
	else {

		return MENU_STAY;
	}
}
//===============================================================================================
//=============================================================================================================
menu_result menu_customer_purchaseWithId(void) {
	customer_purchase(true, false);
	return MENU_EXIT_ALL;
}
menu_result menu_customer_purchaseNormal(void) {
	customer_purchase(false, false);
	return MENU_EXIT_ALL;
}



menu_result menu_customer_getBalanceTermeCard(void) {
	customer_termeCard_getBalance();
	return MENU_EXIT_ALL;
}


































menu_result menu_customer_quickPurchaseNormal() {
	if (terminal_hasBusinessId() == false) {
		ui_showTerminalHasNoConfig();
		return MENU_STAY;
	}
	else {
		if (terminal_isSuccessfulSendingRemainTransaction() == false) {
			return MENU_STAY;
		}
		else {
			;
		}
		//=======================================================================================
		{
			if (terminalConfig.menuStatus[0] == MENU_STATUS_SALE_ACTIVE) {
#ifdef _PARMISS
				if (!terminalConfig.menuStatus[0]) {
					menu_customer_purchaseParmiss();
				}
#else
				if (terminalConfig.menuStatus[0] == MENU_STATUS_SALE_ACTIVE || terminalConfig.menuStatus[0] == 3) {					
					if (0) {}
					else {
						//magneticCardReader_reset();
						//ui_ShowSwipeMagnet();
						//if (!magneticCardReader_read(customer_magneticCard_track2)) {
						//	return MENU_STAY;
						//}
						//return menu_customer_purchaseNormal();
						return menu_customer_purchaseNormal();
					}
				}

#endif

			}
		}
	}
	return MENU_STAY;
}
menu_result menu_customer_getBalance(void) {
	customer_account_getBalance();
	return MENU_EXIT_ALL;
}
menu_result menu_customer_payBill(void) {
	customer_bill_pay(false);
	return MENU_EXIT_ALL;
}
menu_result menu_TerminalSettingHostIP(void) {
	merchant_ChangeHostIP();
	return MENU_STAY;
}
menu_result menu_TerminalSettingHostPort(void) {
	merchant_ChangeHostPort();
	return MENU_STAY;
}
menu_result menu_TerminalSettingBoarcastIP(void) {
	merchant_ChangeBroadcastIpAddress();
	return MENU_STAY;
}
menu_result menu_TerminalSettingSubnetMaskIP(void) {
	merchant_ChangeSubNetworkMask();
	return MENU_STAY;
}
menu_result menu_TerminalSettingLocalIP(void) {
	merchant_ChangeLocalIP();
	return MENU_STAY;
}
menu_result menu_TerminalSettingWifiIP(void) {
	merchant_ChangeWifiIP();
	return MENU_STAY;
}
menu_result menu_TerminalSettingWifiMask(void) {
	merchant_ChangeWifiMask();
	return MENU_STAY;
}
menu_result menu_TerminalSettingWifiGat(void) {
    merchant_ChangeWifiGat();
    return MENU_STAY;
}
menu_result menu_TerminalSecondaryReceipt(void) {
    merchant_PrintSecondaryReceipt();
    return MENU_STAY;
}
menu_result menu_TerminalShowInfo(void) {
	merchant_ShowTerminalInfo();
	return MENU_STAY;
}
bool menu_CheckTerminalPassword(int nField) {
	hps_cstr_define(szPassword, 4);
	bool ok = false;

	if (nField == -1) {
		nField = TR("را بردارید", "Terminal");
	}

	if (ui_GetTerminalPin(szPassword, nField)) {
		if (atol(szPassword) == terminalConfig.merchantPassword) {
			ok = true;
		} else {
			ui_ShowInvalidPin();
		}
	}
	hps_cstr_wipe(szPassword);
	return ok;
}
bool getTerminalPassword() {
	return menu_CheckTerminalPassword(TR("را بردارید", "Terminal"));
}
char* getFirstThreeDigitsOfDynamicPassword() {
	return " ";
}
char* getFourthDigitsOfDynamicPassword() {
	return " ";
}
char* getFifthDigitsOfDynamicPassword() {
	return " ";
}
char* getDynamicPassword(char *supportPassword) {
	DateTime gregorianDateTime;
	DateTime solarDateTime;

	int spentDaysToEndOfYear;
	int integerOfTwoLastDigitsOfSerialNumber;
	//==================================================================================================================
	memset(supportPassword, 0, sizeof(supportPassword));
	memset(&gregorianDateTime, 0, sizeof(gregorianDateTime));
	memset(&solarDateTime, 0, sizeof(gregorianDateTime));

	spentDaysToEndOfYear = 0;
	integerOfTwoLastDigitsOfSerialNumber = 0;
	//==================================================================================================================
	terminal_getDateTime(&gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&solarDateTime, &gregorianDateTime);

	spentDaysToEndOfYear = dateTime_getSpentDaysFromStartOfSolarYear(&solarDateTime);
	//==================================================================================================================
	{
		int remainDaysToEndOfYearTemporary = spentDaysToEndOfYear;
		switch (remainDaysToEndOfYearTemporary % 3) {
		case 0:
			remainDaysToEndOfYearTemporary += 100;
			break;
		case 1:
			remainDaysToEndOfYearTemporary = 366 - remainDaysToEndOfYearTemporary + 100;
			break;
		case 2:
			remainDaysToEndOfYearTemporary = remainDaysToEndOfYearTemporary * 2 + 100;
			break;
		}
		sprintf(supportPassword + 0, "%03d", remainDaysToEndOfYearTemporary);
	}
	{
		char serialNumber[32 + 1] = { 0 };
		char twoLastDigitsOfSerialNumber[2 + 1];
		char summationOfIntegerOfTwoLastDigitsOfSerialNumber;

		memset(twoLastDigitsOfSerialNumber, 0, sizeof(twoLastDigitsOfSerialNumber));
		memset(serialNumber, 0, sizeof(serialNumber));
		//--------------------------------------------------------------------------------------------------------------		
		pal_system_read_sn((unsigned char *)serialNumber);
		//--------------------------------------------------------------------------------------------------------------
		common_SubString(twoLastDigitsOfSerialNumber, serialNumber, strlen(serialNumber) - 2, 2);
		//--------------------------------------------------------------------------------------------------------------
		integerOfTwoLastDigitsOfSerialNumber = atoi(twoLastDigitsOfSerialNumber);

		summationOfIntegerOfTwoLastDigitsOfSerialNumber = ((integerOfTwoLastDigitsOfSerialNumber % 100) / 10) + ((integerOfTwoLastDigitsOfSerialNumber % 10) / 1);

		sprintf(supportPassword + 3, "%01d", ((summationOfIntegerOfTwoLastDigitsOfSerialNumber % 10) / 1));
	}
	{
		char digitsWeight[4] = { 12, 14, 13, 15 };
		char digitsOfInteger[4];
		int i;
		int summation = 0;

		memset(digitsOfInteger, 0, sizeof(digitsOfInteger));

		digitsOfInteger[3] = integerOfTwoLastDigitsOfSerialNumber;
		digitsOfInteger[0] = (spentDaysToEndOfYear % 1000) / 100;
		digitsOfInteger[1] = (spentDaysToEndOfYear % 100) / 10;
		digitsOfInteger[2] = (spentDaysToEndOfYear % 10) / 1;

		for (i = 0; i < 4; i++) {
			int result = digitsOfInteger[i] * digitsWeight[i];
			summation += result;
		}
		sprintf(supportPassword + 4, "%01d", summation % 9);

	}
	return supportPassword;
}


bool menu_CheckManagerStaticPassword(char* nField) {
	hps_cstr_define(enteredPassword, 4);
	bool ok = false;

	if (atoi(nField) == -1) {
		sprintf(nField, "%d", TR("ماشین حساب", "Supporter"));
	}
	if (ui_GetManagerPin(enteredPassword, atoi(nField))) {
		if (strcmp(enteredPassword, "1356") == 0) {
			ok = true;
		}
		else if (strcmp(enteredPassword, testUnitPassword) == 0) {
			strcpy(nField, enteredPassword);
			ok = true;
		}
		else {
			ui_ShowInvalidPin();
		}
	}
	hps_cstr_wipe(enteredPassword);
	return ok;
}
void resetSupportDynamicPassword() {
	terminalConfig.supportSetting.dynamicPassword.hasBeenEnteredWrongByUser = false;
	terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser = 0;
	memset(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.startingLockDateTime));
	memset(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.endingLockDateTime));
	terminalConfig_saveFile();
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
void getDevelopePassword(char* developUnitPassword) {
	DateTime dateTime;
	char sn[32 + 1] = { 0 };
	char developePass[5 + 1] = { 0 };
	unsigned int snLen = 0;
	unsigned int j = 0;
	int i = 0;
	char minute[2 + 1] = {0};

	terminal_getDateTime(&dateTime);
	pal_system_read_sn((uchar*)sn);

	snLen = strlen(sn);

	for (i = snLen - 4; i < snLen ; i++) {
		developePass[j] = sn[i];
		j++;
	}

	sprintf(minute, "%d", dateTime.minutes%10);
	strcat(developePass, minute);

	strcpy(developUnitPassword, developePass);
}
void getTestingUnitPassword(char* testingUnitPassword) {
	DateTime dateTime;
	char sn[32 + 1] = { 0 };
	char developePass[5 + 1] = { 0 };
	char serialLastDigits[3 + 1] = { 0 };
	unsigned int snLen = 0;
	int i = 0;
	int j = 0;
	char minute[2 + 1] = { 0 };

	terminal_getDateTime(&dateTime);
	pal_system_read_sn((uchar*)sn);

	snLen = strlen(sn);

	for (i = snLen - 3; i < snLen; i++) {
		serialLastDigits[j] = sn[i];
		j++;
	}

	sprintf(minute, "%02d", dateTime.minutes);

	reverse_string(serialLastDigits);
	reverse_string(minute);

	strcat(developePass, serialLastDigits);
	strcat(developePass, minute);

	strcpy(testingUnitPassword, developePass);
}

bool menu_CheckManagerDynamicPassword(int nField) {
#ifndef RELEASE
	hps_cstr_define_from(debugPassword, 5, "54321");
#endif
	hps_cstr_define(dynamicPassword, 5);
	hps_cstr_define(develpmentUnitPass, 5);
	hps_cstr_define(testingUnitPassword, 5);
	hps_cstr_define(enteredPasswordByUser, 5);
	hps_cstr_wipe(g_testUnitPassword);
	getDynamicPassword(dynamicPassword);
	getDevelopePassword(develpmentUnitPass);
	getTestingUnitPassword(testingUnitPassword);
	
	LOG_INFO(LOG_MOD_TERM_CHG, 
		"dyn='%s' "
		"dev='%s' "
		"test='%s'",
		dynamicPassword, 
		develpmentUnitPass,
		testingUnitPassword);

	if (nField == -1) {
		nField = TR("ماشین حساب", "Supporter");
	}



	//Akharin bar ramz eshtebah zade nashode
	if (terminalConfig.supportSetting.dynamicPassword.hasBeenEnteredWrongByUser == false) {
		
		if (ui_GetManagerPinForDynamicPassword(enteredPasswordByUser, nField)) {
			//Password has been entered by User
#ifndef RELEASE

			if (strcmp(enteredPasswordByUser, debugPassword) == 0) {
				resetSupportDynamicPassword();
				return true;
			}
#endif
			if (strcmp(enteredPasswordByUser, develpmentUnitPass) == 0) {
				resetSupportDynamicPassword();
				return true;
			}		

			if (strcmp(enteredPasswordByUser, testingUnitPassword) == 0) {
				resetSupportDynamicPassword();
				return true;
			}

			if (strcmp(enteredPasswordByUser, testUnitPassword) == 0) {
				strcpy(g_testUnitPassword, enteredPasswordByUser);
				resetSupportDynamicPassword();
				return true;
			}


			if (strcmp(enteredPasswordByUser, dynamicPassword) == 0) {
				resetSupportDynamicPassword();
				return true;
			}


			else {
				//------------------------------------------------------------------------------------------------------
				terminalConfig.supportSetting.dynamicPassword.hasBeenEnteredWrongByUser = true;
				terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser++;
				terminalConfig_saveFile();
				//------------------------------------------------------------------------------------------------------
				//agar yek bar shtebah zade shode bashad
				if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 1) {
					ui_ShowInvalidPin();
					return false;
				}
				//agar do bar shtebah zade shode bashad
				else if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 2) {
					ui_ShowInvalidPin();
					return false;
				}
				//agar do bar shtebah zade shode bashad
				else if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 3) {
					//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

					ui_showTryAfter15Minutes();

					{
						DateTime currentGregorianDateTime;
						DateTime currentPersianDateTime;

						memset(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.startingLockDateTime));
						memset(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.endingLockDateTime));

						terminal_getDateTime(&currentGregorianDateTime);
						dateTime_convertDateFromGregorianToPersian(&currentPersianDateTime,&currentGregorianDateTime);
						dateTime_copyTimeFromGregorianToPersian(&currentGregorianDateTime, &currentPersianDateTime);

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
						terminalConfig_saveFile();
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
	else if (terminalConfig.supportSetting.dynamicPassword.hasBeenEnteredWrongByUser == true) {

		//agar barhaye eshtebah zadan barabar ba 3 hast,
		//payame in ra namayesh bede ke shoma ramz ra 3 bar eshtebah zadid 15 daghigheye bad talash konid
		if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 3) {

			DateTime currentGregorianDateTime;
			hps_cstr_define(stringOfCurrentGregorianDateTimeString, 20);

			DateTime currentPersianDateTime;
			hps_cstr_define(stringOfCurrentPersianDateTimeString, 20);

			char stringOfEndingLockDateTime[20 + 1];

			memset(&currentGregorianDateTime, 0, sizeof(currentGregorianDateTime));
			memset(&stringOfCurrentGregorianDateTimeString, 0, sizeof(stringOfCurrentGregorianDateTimeString));

			memset(&currentPersianDateTime, 0, sizeof(currentPersianDateTime));
			memset(&stringOfCurrentPersianDateTimeString, 0, sizeof(stringOfCurrentPersianDateTimeString));

			memset(&stringOfEndingLockDateTime, 0, sizeof(stringOfEndingLockDateTime));
			//----------------------------------------------------------------------------------------------------------
			terminal_getDateTime(&currentGregorianDateTime);
			dateTime_convertDateFromGregorianToPersian(&currentPersianDateTime, &currentGregorianDateTime);
			dateTime_copyTimeFromGregorianToPersian(&currentGregorianDateTime, &currentPersianDateTime);
			sprintf(stringOfCurrentPersianDateTimeString, "%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d",
				currentPersianDateTime.year,
				currentPersianDateTime.month,
				currentPersianDateTime.day,
				currentPersianDateTime.hour,
				currentPersianDateTime.minutes,
				currentPersianDateTime.seconds);
			//----------------------------------------------------------------------------------------------------------
			sprintf(stringOfEndingLockDateTime, "%4.4d%2.2d%2.2d%2.2d%2.2d%2.2d",
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.year,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.month,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.day,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.hour,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.minutes,
				terminalConfig.supportSetting.dynamicPassword.endingLockDateTime.seconds);






			////agarzamane konooni az 15 daghighe bad az sevomin bar eshtebah zadan bishtar bashad ejaze bede ta dobare ramz ra vared konad
			if (strcmp(stringOfCurrentPersianDateTimeString, stringOfEndingLockDateTime) > 0) {
				resetSupportDynamicPassword();


				if (ui_GetManagerPinForDynamicPassword(enteredPasswordByUser, nField)) {
					//Password has been entered by User


#ifndef RELEASE
					if (strcmp(enteredPasswordByUser, debugPassword) == 0) {
						resetSupportDynamicPassword();
						return true;
					}
#endif 



					if (strcmp(enteredPasswordByUser, develpmentUnitPass) == 0) {
						resetSupportDynamicPassword();
						return true;
					}

					if (strcmp(enteredPasswordByUser, testingUnitPassword) == 0) {
						resetSupportDynamicPassword();
						return true;
					}

					if (strcmp(enteredPasswordByUser, testUnitPassword) == 0) {
						strcpy(g_testUnitPassword, enteredPasswordByUser);
						resetSupportDynamicPassword();
						return true;
					}

					if (strcmp(enteredPasswordByUser, dynamicPassword) == 0) {
						resetSupportDynamicPassword();
						return true;
					}
					else {
						//------------------------------------------------------------------------------------------------------
						terminalConfig.supportSetting.dynamicPassword.hasBeenEnteredWrongByUser = true;
						terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser++;
						terminalConfig_saveFile();
						//------------------------------------------------------------------------------------------------------
						//agar yek bar shtebah zade shode bashad
						if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 1) {
							ui_ShowInvalidPin();
							return false;
						}
						//agar do bar shtebah zade shode bashad
						else if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 2) {
							ui_ShowInvalidPin();
							return false;
						}
						//agar do bar shtebah zade shode bashad
						else if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 3) {
							//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

							ui_showTryAfter15Minutes();

							{
								DateTime currentGregorianDateTime;
								DateTime currentPersianDateTime;


								memset(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.startingLockDateTime));
								memset(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.endingLockDateTime));

								terminal_getDateTime(&currentGregorianDateTime);
								dateTime_convertDateFromGregorianToPersian(&currentPersianDateTime,&currentGregorianDateTime);
								dateTime_copyTimeFromGregorianToPersian(&currentGregorianDateTime, &currentPersianDateTime);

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
								terminalConfig_saveFile();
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
				ui_showTryAfter15Minutes();
				return false;
			}
		}//agar barhaye eshtebah zadan kamtar az 3 hast ejaze bede dobare bezane
		else if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser < 3) {
			if (ui_GetManagerPinForDynamicPassword(enteredPasswordByUser, nField)) {
				//Password has been entered by User


#ifndef RELEASE
				if (strcmp(enteredPasswordByUser, debugPassword) == 0) {
					resetSupportDynamicPassword();
					return true;
				}
#endif

				if (strcmp(enteredPasswordByUser, develpmentUnitPass) == 0) {
					resetSupportDynamicPassword();
					return true;
				}

				if (strcmp(enteredPasswordByUser, testingUnitPassword) == 0) {
					resetSupportDynamicPassword();
					return true;
				}

				if (strcmp(enteredPasswordByUser, testUnitPassword) == 0) {
					strcpy(g_testUnitPassword, enteredPasswordByUser);
					resetSupportDynamicPassword();
					return true;
				}

				if (strcmp(enteredPasswordByUser, dynamicPassword) == 0) {
					resetSupportDynamicPassword();
					return true;
				}
				else {
					//------------------------------------------------------------------------------------------------------
					terminalConfig.supportSetting.dynamicPassword.hasBeenEnteredWrongByUser = true;
					terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser++;
					terminalConfig_saveFile();
					//------------------------------------------------------------------------------------------------------
					//agar yek bar shtebah zade shode bashad
					if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 1) {
						ui_ShowInvalidPin();
						return false;
					}
					//agar do bar shtebah zade shode bashad
					else if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 2) {
						ui_ShowInvalidPin();
						return false;
					}
					//agar do bar shtebah zade shode bashad
					else if (terminalConfig.supportSetting.dynamicPassword.wrongTimesByUser == 3) {
						//shoma ramz ra se bar eshtebah zadid lotfan 15 daghigheye bad dobare talash konid

						ui_showTryAfter15Minutes();

						{
							DateTime currentGregorianDateTime;
							DateTime currentPersianDateTime;


							memset(&terminalConfig.supportSetting.dynamicPassword.startingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.startingLockDateTime));
							memset(&terminalConfig.supportSetting.dynamicPassword.endingLockDateTime, 0, sizeof(terminalConfig.supportSetting.dynamicPassword.endingLockDateTime));

							terminal_getDateTime(&currentGregorianDateTime);
							dateTime_convertDateFromGregorianToPersian(&currentPersianDateTime,&currentGregorianDateTime);
							dateTime_copyTimeFromGregorianToPersian(&currentGregorianDateTime, &currentPersianDateTime);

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
							terminalConfig_saveFile();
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

bool getManagerPassword() {
	return menu_CheckManagerDynamicPassword(TR("تغییر رمز پذیرنده", "Manager"));
}

bool menu_CheckManagerPrivatePassword(void) {
	hps_cstr_define(szPassword, 4);
	bool ok = false;

	if (ui_GetPrivatePin(szPassword)) {
		if (atol(szPassword) == 3201) {
			ok = true;
		}
		else {
			uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("شناسه پرداخت:", "Merchant Password Failed"));
		}
	}
	hps_cstr_wipe(szPassword);
	return ok;
}
bool menu_checkManagerSecretPassword(void) {
	hps_cstr_define(secretPassword, 4);
	bool ok = false;

	if (ui_GetPrivatePin(secretPassword)) {
		if (strcmp(secretPassword, "1367") == 0) {
			ok = true;
		}
		else {
			uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("شناسه پرداخت:", "Merchant Password Failed"));
		}
	}
	hps_cstr_wipe(secretPassword);
	return ok;
}
//==================================================================================================
menu_result menu2_InjectKey() {
	Smrt_GetdPinBlk();
    return MENU_STAY;
}

menu_result menu_merchantPassword_change(void) {
	merchant_ChangePass(1);
	screen_clear();
    return MENU_STAY;
}
menu_result menu2_Change_Pass_Manager() {
	merchant_ChangePass(2);
	return MENU_STAY;
}
menu_result menu2_Reset_Pass(void) {
	merchant_ResetPass(1);
	return MENU_STAY;
}
//==================================================================================================
menu_result menu_customer_normalCharge(Operator topupType, char* inputAmount) {
	unsigned long amount;
	common_ConvertString2Amount(inputAmount, &amount);
	switch (customer_normalCharge(topupType, amount)) {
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
menu_result menu_normalChargeOfMci1000000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MCI, "1000000");
}
menu_result menu_normalChargeOfMci500000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "500000");
}
menu_result menu_normalChargeOfMci200000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "200000");
}
menu_result menu_normalChargeOfMci100000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "100000");
}
menu_result menu_normalChargeOfMci50000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "50000");
}
menu_result menu_normalChargeOfMci20000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "20000");
}
menu_result menu_normalChargeOfMci10000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "10000");
}
//---------------------------------------------------------------------------------------------------------------------------------
menu_result menu_normalChargeOfMtn1000000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "1000000");
}
menu_result menu_normalChargeOfMtn500000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "500000");
}
menu_result menu_normalChargeOfMtn200000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "200000");
}
menu_result menu_normalChargeOfMtn100000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "100000");
}
menu_result menu_normalChargeOfMtn50000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "50000");
}
menu_result menu_normalChargeOfMtn20000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "20000");
}
menu_result menu_normalChargeOfMtn10000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "10000");
}
//---------------------------------------------------------------------------------------------------------------------------------
menu_result menu_normalChargeOfRightel500000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "500000");
}
menu_result menu_normalChargeOfRightel200000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "200000");
}
menu_result menu_normalChargeOfRightel100000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "100000");
}
menu_result menu_normalChargeOfRightel50000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "50000");
}
menu_result menu_normalChargeOfRightel20000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "20000");
}
menu_result menu_normalChargeOfRightel10000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "10000");
}
//--------------------------------------------------------------------------------------------------


menu_result menu_ShowCustomer_DirectCharge_Normal_Mci(void) {
	char MobileNo[12 + 1] = { 0 };
	Operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_MCI;
	oprator_Type = ui_GetMobileNo(MobileNo);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, MobileNo, 11);
		menu = menu_createMenu(TR("ایرانسل", "Customer Mobile Top-Up MCI"), NULL, NULL);
		if (menu == NULL)
		return;
		menu_createSubMenu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_directChargeOfMci50000Rials, NULL);
		menu_createSubMenu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_directChargeOfMci100000Rials, NULL);
		menu_createSubMenu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_directChargeOfMci200000Rials, NULL);
		menu_createSubMenu(menu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_directChargeOfMci500000Rials, NULL);
		menu_createSubMenu(menu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_directChargeOfMci1000000Rials, NULL);
		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_ShowCustomer_DirectCharge_Normal_Mtn(void) {
	char MobileNo[12 + 1] = { 0 };
	Operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));
	memset(&g_TopUptype, 0, sizeof(g_TopUptype));

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_MCI;
	oprator_Type = ui_GetMobileNo(MobileNo);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, MobileNo, 11);
		menu = menu_createMenu(TR("خرید شارژ", "Customer Mobile Top-Up Irancell"), NULL, NULL);
		if (menu == NULL)
			return;
		menu_createSubMenu(menu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_directChargeOfMtn10000Rials, NULL);
		menu_createSubMenu(menu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_directChargeOfMtn20000Rials, NULL);
		menu_createSubMenu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_directChargeOfMtn50000Rials, NULL);
		menu_createSubMenu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_directChargeOfMtn100000Rials, NULL);
		menu_createSubMenu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_directChargeOfMtn200000Rials, NULL);
		menu_createSubMenu(menu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_directChargeOfMtn500000Rials, NULL);
		menu_createSubMenu(menu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_directChargeOfMtn1000000Rials, NULL);
		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_ShowCustomer_DirectCharge_Normal_Rtl(void) {
	char MobileNo[12 + 1] = { 0 };
	Operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_NORMAL;
	g_OperatorType = OPERATOR_MCI;
	oprator_Type = ui_GetMobileNo(MobileNo);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, MobileNo, 11);
		menu = menu_createMenu(TR("رایتل", "Customer Mobile Top-Up Rightel"), NULL, NULL);
		if (menu == NULL)
			return;
		menu_createSubMenu(menu, TR("کارت اعتباری ایران کیش", "Customer Mobile Top-Up Irancell 10000"), menu_directChargeOfRightel10000Rials, NULL);
		menu_createSubMenu(menu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_directChargeOfRightel20000Rials, NULL);
		menu_createSubMenu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_directChargeOfRightel50000Rials, NULL);
		menu_createSubMenu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_directChargeOfRightel100000Rials, NULL);
		menu_createSubMenu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_directChargeOfRightel200000Rials, NULL);
		menu_createSubMenu(menu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_directChargeOfRightel500000Rials, NULL);
		menu_createSubMenu(menu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_directChargeOfRightel1000000Rials, NULL);

		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_ShowCustomer_DirectCharge_Wonderful(void) {
	char MobileNo[12 + 1] = { 0 };
	Operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_WONDERFUL;
	oprator_Type = ui_GetMobileNo(MobileNo);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, MobileNo, 11);
		g_OperatorType = OPERATOR_MTN;
		menu = menu_createMenu(TR("خرید شارژ", "Customer Mobile Top-Up Irancell"), NULL, NULL);
		if (menu == NULL)
			return;

		menu_createSubMenu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_directChargeOfMtn50000Rials, NULL);
		menu_createSubMenu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_directChargeOfMtn100000Rials, NULL);
		menu_createSubMenu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_directChargeOfMtn200000Rials, NULL);

		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_ShowCustomer_DirectCharge_Sensational(void) {
	char MobileNo[12 + 1] = { 0 };
	Operator oprator_Type = OPERATOR_INVALID;
	Menu* menu = NULL;


	memset(g_DirectChargeMobileNo, 0, sizeof(g_DirectChargeMobileNo));

	g_TopUptype = TOPUP_TYPE_SENSATIONAL;
	oprator_Type = ui_GetMobileNo(MobileNo);
	screen_clear();
	if (oprator_Type != OPERATOR_INVALID) {
		memcpy(g_DirectChargeMobileNo, MobileNo, 11);
		g_OperatorType = OPERATOR_RTL;
		menu = menu_createMenu(TR("رایتل", "Customer Mobile Top-Up Rightel"), NULL, NULL);
		if (menu == NULL)
			return;

		menu_createSubMenu(menu, TR("پرداخت قبوض", "Customer Mobile Top-Up Irancell 20000"), menu_directChargeOfRightel20000Rials, NULL);
		menu_createSubMenu(menu, TR("00002   ریال", "Customer Mobile Top-Up Irancell 50000"), menu_directChargeOfRightel50000Rials, NULL);
		menu_createSubMenu(menu, TR("00005   ریال", "Customer Mobile Top-Up Irancell 100000"), menu_directChargeOfRightel100000Rials, NULL);
		menu_createSubMenu(menu, TR("تلفن", "Customer Mobile Top-Up Irancell 200000"), menu_directChargeOfRightel200000Rials, NULL);
		menu_createSubMenu(menu, TR("00001   ریال", "Customer Mobile Top-Up Irancell 500000"), menu_directChargeOfRightel500000Rials, NULL);
		menu_createSubMenu(menu, TR("000005  ریال", "Customer Mobile Top-Up Irancell 1000000"), menu_directChargeOfRightel1000000Rials, NULL);

		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MENU_EXIT_ALL;
}
menu_result menu_ShowCustomer_DirectCharge_Normal(void) {
	g_OperatorType = OPERATOR_MTN;
	strcat(g_DirectChargeMobileNo, "n");
	switch (customer_directCharge(TOPUP_TYPE_NORMAL, g_DirectChargeAmount, g_DirectChargeMobileNo, g_OperatorType)) {
	case CUSTOMER_NOK:
		return MENU_EXIT_ALL;
	case CUSTOMER_OK:
	case CUSTOMER_FAIL:
		return MENU_EXIT_ALL;
	default:
		return MENU_EXIT_ALL;
	}
}

menu_result menu_ShowCustomer_DirectCharge_Type(char * i_Amount) {
	memset(g_DirectChargeAmount, 0, sizeof(g_DirectChargeAmount));
	strncpy(g_DirectChargeAmount, i_Amount, strlen(i_Amount) + 1);
	strcat(g_DirectChargeMobileNo, "n");
	LOG_DBG(LOG_MOD_TERM_CHG, "g_TopUptype%d", (int)(g_TopUptype));
	switch (customer_directCharge(g_TopUptype, g_DirectChargeAmount, g_DirectChargeMobileNo, g_OperatorType)) {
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

menu_result  menu_directChargeOfMci1000000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("1000000");
	return MENU_EXIT_ALL;
}
menu_result  menu_directChargeOfMci500000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfMci200000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfMci100000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfMci50000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("50000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfMci20000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("20000");
	return MENU_EXIT_ALL;	
}
menu_result menu_directChargeOfMci10000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("10000");
	return MENU_EXIT_ALL;
}
//==================================================================================================
menu_result  menu_directChargeOfMtn1000000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("1000000");
	return MENU_EXIT_ALL;
}
menu_result  menu_directChargeOfMtn500000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfMtn200000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfMtn100000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfMtn50000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("50000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfMtn20000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("20000");
	return MENU_EXIT_ALL;	
}
menu_result menu_directChargeOfMtn10000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("10000");
	return MENU_EXIT_ALL;
}
//==================================================================================================
menu_result  menu_directChargeOfRightel1000000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("1000000");
	return MENU_EXIT_ALL;
}
menu_result  menu_directChargeOfRightel500000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("500000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfRightel200000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("200000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfRightel100000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("100000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfRightel50000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("50000");
	return MENU_EXIT_ALL;
}
menu_result menu_directChargeOfRightel20000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("20000");
	return MENU_EXIT_ALL;	
}
menu_result menu_directChargeOfRightel10000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("10000");
	return MENU_EXIT_ALL;
}
//==================================================================================================
void merchant_ChangeRecieptSign(void) {
	if (ui_ChangeReceiptSign()) {
		terminalConfig_saveFile();
    }
}
menu_result menu_Merchant_Format(void) {
    merchant_Format();
    return MENU_STAY;
}
menu_result menu_TerminalSecondaryReceiptwithfactor(void) {
	merchant_ShowTransactionByFactorNumber();
	return MENU_STAY;
}
//==================================================================================================
//menu_result menu_Merchant_ChangePassword(void) {
//    merchant_ChangePassword();
//    return MENU_STAY;
//}
menu_result menu_Manager_ChangePassword(void) {
    merchant_ChangeManagerPassword();
    return MENU_STAY;
}
menu_result menu_TerminalReceiptwithDate(void) {
	terminal_showTransactionbyDate();
    return MENU_STAY;
}
//menu_result menu_TerminalRefound(void){
//    merchant_Refound();
//    return MENU_STAY;
//}
static menu_result menu_NotImplemented(void) {
	ui_ShowNotImplemented();
	return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Name(void) {
	merchant_ChangeMerchantName();
    return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Address(void) {
	merchant_ChangeMerchantAddress();
    return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Tel(void) {
	terminal_changeMerchantTel();
    return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Zip(void) {
	terminal_changeMerchantZip();
    return MENU_STAY;
}

menu_result menu_shift_ShiftStatus(void) {
	if (ui_SelectShiftStatus()) {
		terminalConfig_saveFile();
	}
	return MENU_STAY;
}
menu_result menu_shift_changeShift(void) {
	merchant_ChangeShift();
	return MENU_STAY;
}
menu_result menu_shift_resetCurrentShift(void) {
	merchant_ResetCurrentShiftReport();
	return MENU_STAY;
}
menu_result menu2_Manager_Terminal_MerchantNo(void) {
	terminal_changeMerchantNumber();
    return MENU_STAY;
}
menu_result menu2_Manager_Terminal_VouchMerchantNo(void) {
	terminal_changeMerchantNumber();
    return MENU_STAY;
}
menu_result menu2_Manager_Terminal_VoucherNo(void) {
	merchant_ChangeVoucherNumber();
    return MENU_STAY;
}
menu_result menu2_Manager_Terminal_TerminalNo(void) {
	merchant_ChangeTerminalNumber();
    return MENU_STAY;
}
menu_result menu2_Manager_Connection_APN(void) {
	if (terminalConfig_getConnectionType() != CONNECTION_TYPE_GPRS) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("حذف همه تراکنشها", "Pls Change Conntype Togprs"), TR("لطفا نوع اتصال را به", "Pls Change Conntype Togprs"));
		return MENU_STAY;
	}
	menu_apn_setApn();
	//terminal_changeConnectionAPN();
	return MENU_STAY;
}
menu_result menu2_Manager_Connection_LocalPort(void) {
	merchant_ChangeConnectionLocalPort();
    return MENU_STAY;
}

menu_result menu_transaction_getReportByNumber(void) {
	terminal_showTransactionsbyNumber();
    return MENU_STAY;
}

menu_result menu_transaction_getReportByDateTime(void) {
	LOG_MARK(LOG_MOD_TERMINAL);
	//terminal_showTransactionbyDate();
	menu_result res = MENU_STAY;
	Menu* reportsByDateTimeMenu;




	if (!ui_getMerchantIdAndTerminalIdFromUser(reportTerminalID, reportMerchantID, 0x00)) {
		LOG_MARK(LOG_MOD_TERMINAL);
		return res;
	}



	{
		char sDate[10 + 1] = { 0 };
		char eDate[10 + 1] = { 0 };
		char sTime[5 + 1] = { 0 };
		char eTime[5 + 1] = { 0 };

	GettingDateTime:
		LOG_MARK(LOG_MOD_TERMINAL);
		//============================================================================================================
		if (!ui_GetShamsiDate(&reportStartDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش", "Merchant Reportsartdate"))) {
			return res;
		}
		if (!ui_GetShamsiTime(&reportStartTime, TR("گزارش بر اساس تاریخ", "Null"), TR("کارت را خارج نمایید", "Merchant Reportsarttime"))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		//============================================================================================================
		if (!ui_GetShamsiDate(&reportEndDate, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از تاریخ", "Merchant Reportenddate"))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		if (!ui_GetShamsiTime(&reportEndTime, TR("گزارش بر اساس تاریخ", "Null"), TR("گزارش از ساعت", "Merchant Reportendtime"))) {
			LOG_MARK(LOG_MOD_TERMINAL);
			return res;
		}
		//============================================================================================================

		////Check Date Orders
		{
			dateTime_convertDateToString(&reportStartDate, sDate);
			dateTime_convertDateToString(&reportEndDate, eDate);

			if (strcmp(sDate, eDate) > 0) {//check for date
				LOG_MARK(LOG_MOD_TERMINAL);
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("ریست شیفتها انجام شود", "Ui Wrong Timeperiod"), TR("تنظیمات ارتباطی", "Ppp Error Host Unreachable"));
				goto GettingDateTime;
			}
		}


		////Check Time Orders
		{
			dateTime_convertTimeToString(&reportStartTime, sTime);
			dateTime_convertTimeToString(&reportEndTime, eTime);

			if ((strcmp(sDate, eDate) == 0) && (strcmp(sTime, eTime) > 0)) {
				LOG_MARK(LOG_MOD_TERMINAL);
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, TR("ریست شیفتها انجام شود", "Ui Wrong Timeperiod"), TR("تنظیمات ارتباطی", "Ppp Error Host Unreachable"));
				goto GettingDateTime;
			}

		}

	}
	
	reportsByDateTimeMenu = menu_createMenu(TR("گزارش سرجمع", "Merchant Reports By Date Andtime"), NULL, NULL);
	{
		menu_createSubMenu(reportsByDateTimeMenu, TR("بازه زمانی", "Merchant Reports By Date Andtime Reports"), menu2_Manager_Merchant_Show_DateTimeReport, NULL);
		menu_createSubMenu(reportsByDateTimeMenu, TR("لغو توسط کاربر", "Merchant Reporttotally"), menu2_Manager_Merchant_Report_Totally, NULL);
		menu_createSubMenu(reportsByDateTimeMenu, TR("پالس", "Merchant Reports Summary"), menu2_Manager_Merchant_Report_Column, NULL);
		menu_createSubMenu(reportsByDateTimeMenu, TR("رسید دوم قبض", "Merchant Reports Summary Ref"), menu2_Manager_Merchant_Report_Column_ref, NULL);
	}

	res = ui_ShowMenu(reportsByDateTimeMenu);
	menu_destroyMenu(reportsByDateTimeMenu);
	return res;

	//return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Report_Totally(void) {
	terminal_showTransactionTotally();
    return MENU_STAY;
}
menu_result menu_transaction_deleteTransactionsTotally(void) {
	terminal_shifts_resetShiftsReports(true);
	return MENU_STAY;
}

menu_result menu_transaction_getReportTotally(void) {
	terminal_showTransactionsAll(false);
	return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Show_DateTimeReport(void) { //menu2_Manager_Merchant_Report_ByDateTime 
	terminal_showDateTimeTransaction();
    return MENU_STAY;
}		
menu_result menu_transaction_getReportTotallyDay(void) {
	terminal_showTransactionTotally_CurrentDate();
	return MENU_STAY;
}
menu_result menu_transaction_getReportByTraceNumber(void) {
	terminal_showTransactionbyTrace();
    return MENU_STAY;
}
menu_result menu_transaction_getReportByReferenceNumber(void) {
	terminal_showTransactionbyReference();
    return MENU_STAY;
}

menu_result menu_transaction_getReportLastTransaction(void) {
	terminal_showTransactionLast();
    return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Report_Column(void) {
	merchant_ShowTransactionColumn(0x00);
    return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Report_Column_ref(void) {
	merchant_ShowTransactionColumn(0x01);
    return MENU_STAY;
}
menu_result menu2_Manager_Merchant_Transactions(void) {
	ui_ShowNotImplemented();
    return MENU_STAY;
}
menu_result menu2_Manager_Connection_SSL(void) {
	merchant_ChangeConnectionSSL();
    return MENU_STAY;
}

menu_result menu_keyboard_soundStatus(void) {
	merchant_ChangeKeyboardBeep();
    return MENU_STAY;
}
menu_result menu2_TwoLine_On_Off(void) {
	merchant_ChangeTwoLine();
    return MENU_STAY;
}
menu_result menu2_Reciept_Sign_4Lines(void) {
	merchant_ChangeReceiptSignLines(4);
    return MENU_STAY;
}
menu_result menu2_Reciept_Sign_8Lines(void) {
	merchant_ChangeReceiptSignLines(8);
    return MENU_STAY;
}
menu_result menu2_Reciept_Sign_12Lines(void) {
	merchant_ChangeReceiptSignLines(12);
    return MENU_STAY;
}
menu_result menu2_Reciept_Sign_Lines(void) {
	menu_result res = MENU_STAY;
	Menu* pManagerReceiptSignLines;
	screen_clear();

	pManagerReceiptSignLines = menu_createMenu(TR("امضا مشتری", "Receipt Sign Line"), NULL, NULL);
	{
		if(terminalConfig.ReceiptSignLines == 4)
			pManagerReceiptSignLines->selected_index = 1;
		else if(terminalConfig.ReceiptSignLines == 8)
			pManagerReceiptSignLines->selected_index = 2;
		else if(terminalConfig.ReceiptSignLines == 12)
			pManagerReceiptSignLines->selected_index = 3;
		menu_createSubMenu(pManagerReceiptSignLines, TR("سطرهای تعریف شده", "Receipt Sign 4line"), menu2_Reciept_Sign_4Lines, NULL);
		menu_createSubMenu(pManagerReceiptSignLines, TR("چهارخطی", "Receipt Sign 8line") , menu2_Reciept_Sign_8Lines, NULL);
		menu_createSubMenu(pManagerReceiptSignLines, TR("هشت خطی", "Receipt Sign 12line") , menu2_Reciept_Sign_12Lines, NULL);
	}
	res = ui_ShowMenu(pManagerReceiptSignLines);
	menu_destroyMenu(pManagerReceiptSignLines);
    return res;
}
menu_result menu2_Reciept_Sign_On_Off(void) {
	merchant_ChangeRecieptSign();
    return MENU_STAY;
}
menu_result menu2_Manager_ReceiptSign(void) {
	menu_result res = MENU_EXIT_ALL;
	Menu* pManagerReceiptSign;
	screen_clear();

	pManagerReceiptSign = menu_createMenu(TR("نوع پروتکل به", "Receipt Sign"), NULL, NULL);
	{
		menu_createSubMenu(pManagerReceiptSign, TR("نوع پروتکل به", "Receipt Sign"), menu2_Reciept_Sign_On_Off, NULL);
		menu_createSubMenu(pManagerReceiptSign, TR("امضا مشتری", "Receipt Sign Line") , menu2_Reciept_Sign_Lines, NULL);
	}
	res = ui_ShowMenu(pManagerReceiptSign);
	menu_destroyMenu(pManagerReceiptSign);
    return res;
}
menu_result menu_energy_savingStatus(void) {
	terminal_changeSleep();
    return MENU_STAY;
}

menu_result menu_connection_autoChangeStatus(void) {
	terminal_autoChangeConnection();
    return MENU_STAY;
}

menu_result menu_shift_currentShiftNumberPrintStatus(void) {

	if (ui_ChangePrintCurrentShift())
		terminalConfig_saveFile();
	return MENU_STAY;
}
menu_result menu2_ShowTransaction_Sale(void) {
	merchant_ChangeShowTransaction(0);
    return MENU_STAY;
}
menu_result menu2_ShowTransaction_SalewID(void) {
	merchant_ChangeShowTransaction(4);
    return MENU_STAY;
}
menu_result menu2_ShowTransaction_Balance(void) {
	merchant_ChangeShowTransaction(1);
    return MENU_STAY;
}
menu_result menu2_ShowTransaction_Charge(void) {
	merchant_ChangeShowTransaction(3);
    return MENU_STAY;
}
menu_result menu2_ShowTransaction_BillPayment(void) {
	merchant_ChangeShowTransaction(2);
    return MENU_STAY;
}
menu_result menu2_Manager_ChooseActiveSIM(void) {
	merchant_ChangeActiveSIM();
    return MENU_STAY;
}
menu_result menu2_Connect2TMS(void) {
	terminal_connectToTms();
	return MENU_STAY;
}
menu_result menu_ChangeConnectionTypeModem(void) {
	merchant_ChangeConnectionType(CONNECTION_TYPE_HDLC);
	return MENU_STAY;
}
menu_result menu_ChangeConnectionTypeModem_Shortkey(void) {
	merchant_ChangeConnectionType(CONNECTION_TYPE_HDLC);
	return MENU_EXIT_ALL;
}
menu_result menu_ChangeConnectionTypeGPRS(void) {
	merchant_ChangeConnectionType(CONNECTION_TYPE_GPRS);
	RouteSetDefault(GPRS_ROUTE_NUM);
	beh_ResetStatusBar(); 
	return MENU_STAY;
}
menu_result menu_ChangeConnectionTypeGPRS_Shortkey(void) {
	merchant_ChangeConnectionType(CONNECTION_TYPE_GPRS);
	RouteSetDefault(GPRS_ROUTE_NUM);
	beh_ResetStatusBar();
	return MENU_EXIT_ALL;
}
menu_result menu_ChangeConnectionTypeLAN(void) {
	merchant_ChangeConnectionType(CONNECTION_TYPE_LAN);
	return MENU_STAY;
}
menu_result menu_ChangeConnectionTypeLAN_Shortkey(void) {
	merchant_ChangeConnectionType(CONNECTION_TYPE_LAN);
	return MENU_EXIT_ALL;
}
menu_result menu_ChangeConnectionTypeWifi(void) {
	merchant_ChangeConnectionType(CONNECTION_TYPE_WIFI);
	RouteSetDefault(WIFI_ROUTE_NUM);
	beh_ResetStatusBar(); 
	return MENU_STAY;
}
menu_result menu_ChangeConnectionTypeWifi_Shortkey(void) {
	merchant_ChangeConnectionType(CONNECTION_TYPE_WIFI);
	RouteSetDefault(WIFI_ROUTE_NUM);
	beh_ResetStatusBar();
	return MENU_EXIT_ALL;
}
menu_result menu_terminalConfig_ChangeHdlcTel1(void) {
	terminal_terminalConfig_changeHdlcTel1();
	return MENU_STAY;
}
menu_result menu_ChangeHdlcTel2(void) {
	terminal_terminalConfig_changeHdlcTel2();
	return MENU_STAY;
}
menu_result menu_ChangeHdlcNii(void) {
	merchant_ChangeHdlcNii();
	return MENU_STAY;
}
menu_result menu_ChangeHdlcTone(void) {
	merchant_ChangeHdlcTone();
	return MENU_STAY;
}
menu_result menu_ChangeLanHostIp(void) {
	merchant_ChangeLanHostIP();
	return MENU_STAY;
}
menu_result menu_ChangeLanPortNo(void) {
	merchant_ChangeLanPortNo();
	return MENU_STAY;
}
menu_result menu_ChangeLanLocalPortNo(void) {
	merchant_ChangeLanLocalPortNo();
	return MENU_STAY;
}
menu_result menu_ChangeLanDHCP(void) {
	merchant_ChangeLanDHCP();
	return MENU_STAY;
}
menu_result menu_wifi_searchNetworks(void) {
	merchant_WifiSearch();
    return MENU_STAY;
}

menu_result menu_wifi_turnOff(void) {
	merchant_WifiOff();
    return MENU_STAY;
}
menu_result menu2_WifiOn(void) {
	merchant_WifiOn();
    return MENU_STAY;
}
menu_result menu_ChangeWifiDHCP(void) {
	Menu* pMenu;

	merchant_ChangeWifiDHCP();
	if (terminalConfig.netSetting.wifi.dhcpFlag == STATIC_IP) {
		pMenu = menu_createMenu(TR("پورت سرور", "Manager Connection LAN DHCP"), NULL, NULL);
		menu_createSubMenu(pMenu, TR("تون یا پالس", "Manager Connection LAN Host IP"), menu_TerminalSettingWifiIP, NULL);
		menu_createSubMenu(pMenu, TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), menu_TerminalSettingWifiMask, NULL);
		menu_createSubMenu(pMenu, TR("آی پی محلی", "Manager Connection LAN Gateway"), menu_TerminalSettingWifiGat, NULL);

		ui_ShowMenu(pMenu);
		menu_destroyMenu(pMenu);
	}

	//merchant_ChangeWifiDHCP();
	return MENU_STAY;
}
menu_result menu_ChangeLanLocalIp(void) {
	merchant_ChangeLanLocalIP();
	return MENU_STAY;
}
menu_result menu_ChangeLanDefaultGateway(void) {
	merchant_ChangeLanGateway();
	return MENU_STAY;
}
menu_result menu_ChangeLanSubnetMask(void) {
	merchant_ChangeLanSubnetMask();
	return MENU_STAY;
}
menu_result menu2_Merchant_Reset(void) {
	merchant_ResetAppAll();
	return MENU_STAY;
}
menu_result menu_merchant_setConfirmationTransactionStatus(void) {
	ui_changeConfirmationTransactionStatus();
	return MENU_STAY;
}
menu_result menu2_Connect2Management(void) {
	terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITHOUT_CHANGING_BUSINESS_ID, false);
	if (terminalConfig_getSubLengthBusinessId() > 0) {
		ManagementCenter m = m_managementCenter;//V2.3.61
		terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminalConfig_saveFile();//V2.3.61
	}
	if (terminalConfig.menuStatus[8] == 1) {
		ManagementCenter m = m_managementCenter;//V2.3.61
		terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminalConfig_saveFile();//V2.3.61

		//terminalConfig.menuStatus[8] = 0;
	}
	terminalConfig_saveFile();
	return MENU_STAY;
}
menu_result menu2_Get_Multi_Merchant(void) {
	if (terminalConfig_getSubLengthBusinessId() > 0) {
		ManagementCenter m = m_managementCenter;//V2.3.61
		terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminalConfig_saveFile();//V2.3.61

		//terminalConfig_saveFile();
	}
	return MENU_STAY;
}
int menu_terminalConfig_changeBusinessId(void) {
	LOG_MARK(LOG_MOD_TERM_CHG);
	
	bool bRes = true;
	//bool res_ResetShift = false;
	unsigned char connectionType = 0;
	unsigned char newConnectionType = 0;

	//bool ret = false;
	int ret = false;
	hps_cstr_define(szMerchantID, BUSINESS_ID_MAXIMUM_MERCHANT_ID_LENGTH);
	hps_cstr_define(szTerminalID, BUSINESS_ID_MAXIMUM_TERMINAL_ID_LENGTH);
	bool bUpdated = false;
	//=============================================================================================================================
	connectionType = terminalConfig_getConnectionType();
	if (terminal_checkIsThereAnyTransactionForSending()) {
		int i;
		bRes = false;
		if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
			net_postDisconnect_new();
		}
		//else if(terminalConfig.connectionType == CONNECTION_TYPE_LAN) {
			//net_cleanup();
		//}
		for (i = 0; i < 2; i++) {
			if (terminal_sendTheRemainingTransaction(true)) {
				bRes = true;
				break;
			}
		}
	}

	//================================================================================================
	strcpy(szTerminalID, terminalConfig_getMainTerminalId());
	strcpy(szMerchantID, terminalConfig_getMainMerchantId());
	LOG_DBG(LOG_MOD_TERM_CHG, "szMerchantID: %s", szMerchantID);
	LOG_DBG(LOG_MOD_TERM_CHG, "szMerchantID: %s", szTerminalID);
	//================================================================================================
	if (connectionType == CONNECTION_TYPE_HDLC) {
		int counter = 1;
		int ret = false;
		do {			
			ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true);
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
				ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true);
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
		bUpdated = true;
	}
	LOG_DBG(LOG_MOD_TERM_CHG, "bUpdated: %d", bUpdated);
	//=============================================================================================================================
	newConnectionType = terminalConfig_getConnectionType();
	terminalConfig_setConnectionType(connectionType);
	//=============================================================================================================================
	 if (terminalConfig_getSubLengthBusinessId() > 0) {
		ManagementCenter m = m_managementCenter;//V2.3.61
		terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminalConfig_saveFile();//V2.3.61
	}
	else {
		terminalConfig_resetAllSubBusinessId();
	}
	//================================================================================================
	printform_PrintMerchantsReport(bUpdated, szMerchantID, szTerminalID);
	//=============================================================================================================================

	{
		memset(terminalConfig.sharings, 0, sizeof(Sharing) * ARRAY_LENGTH(terminalConfig.sharings));
	}
	{
	}

	if (terminalConfig.menuStatus[8] == MENU_STATUS_SHARING_ACTIVE) {
		ManagementCenter m = m_managementCenter;//V2.3.61
		terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminalConfig_saveFile();//V2.3.61
		//terminalConfig.menuStatus[8] = MENU_STATUS_SHARING_DEACTIVE;
	}
	else {//TODO: this else expression has been added by Moslehi for Noor Institute
		if (0) {}
	}
	terminalConfig_setConnectionType(newConnectionType);
	terminalConfig_saveFile();
	//}

	if (newConnectionType == CONNECTION_TYPE_HDLC) {
		net_postDisconnect_new();
	}
	//else if(terminalConfig.connectionType == CONNECTION_TYPE_LAN) {
		//net_cleanup();
	//}
	
	
	
	
	

	{
		char outputString[1024];
		//-------------------------------------------------------------------------------------------------------------------------------------------
		memset(outputString, 0, sizeof(outputString));
		terminalConfig_toStringMainBusinessId(outputString);
		LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getMainTerminalId(): %s", outputString);
		//-------------------------------------------------------------------------------------------------------------------------------------------
		memset(outputString, 0, sizeof(outputString));
		terminalConfig_toStringChargeBusinessId(outputString);
		LOG_DBG(LOG_MOD_TERM_CHG, "terminalConfig_getChargeTerminalId(): %s", outputString);
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if (terminalConfig_getSubLengthBusinessId() > 0) {
			int i;
			for (i = 0; i < terminalConfig_getTotalSubLengthBusinessId(); i++) {
				memset(outputString, 0, sizeof(outputString));
				terminalConfig_toStringSubBusinessId(outputString, i);
				LOG_DBG(LOG_MOD_TERM_CHG, "businessId.sub[%d]: %s", i, outputString);
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------------------------
	}

	////TODO: Uncommnt or comment
	//screen_clear();
	return MENU_STAY;
}

menu_result menu2_Connect2ManagementCode(void) {
	if (terminal_loadManagement() == false) {
		memset(&m_managementCenter, 0, sizeof(m_managementCenter));

		strcpy(m_managementCenter.transactionIp, SERVER_IP_CSTR);
		strcpy(m_managementCenter.transactionPort, SERVER_PORT_CSTR);


		strcpy(m_managementCenter.transactionTelephone, "81094000");//danger
		//strcpy(m_managementCenter.transactionTelephone, "43685000");//danger
		//memcpy(m_managementCenter.tpdu, "\x60\x00\x19\x00\x01", 5);
		memcpy(m_managementCenter.tpdu, "\x60\x08\x00\x00\x01", 5); //danger
		terminal_saveManagement();
	}
	if (ui_GetManagementCode()) {
		terminal_saveManagement();
	}
	return MENU_STAY;
}
menu_result menu2_SetBaudrate(void) {
	if (ui_netSetting_hdlc_changeBaudrate())
		terminalConfig_saveFile();
		//terminal_saveManagement();
	return MENU_STAY;
}

menu_result menu_reciept_changeMerchantRecieptStatus(void) {	
	if (ui_changeAutoMerchantReceipt()) {
		terminalConfig_saveFile();
	}
    return MENU_STAY;
}


menu_result menu_reciept_changeCustomerRecieptStatus(void) {
	if (ui_changeCustomerReceipt()) {
		terminalConfig_saveFile();
	}
    return MENU_STAY;
}

menu_result menu_reciept_minumumAmountForPrint(void) {
	if (ui_changeMinimumAmountForPrint()) {
		terminalConfig_saveFile();
	}
    return MENU_STAY;
}

menu_result menu_showBatteryPercentage(void) {
	ui_showBatteryPercentage();
	return MENU_STAY;
}

menu_result menu_connectToTms(void) {
	tms_connect(true);
	return MENU_STAY;
}


menu_result menu_reciept_changeBillReceiptStatus(void) {
	if (ui_ChangeBillSecReceipte()) {
		terminalConfig_saveFile();
	}
    return MENU_STAY;
}

menu_result menu_reciept_changeRecieptPaperHighLight(void) {
	if (ui_ChangeRecieptPaperHighlight()) {
		terminalConfig_saveFile();
	}
	return MENU_STAY;
}
menu_result menu_turningBusiness_changeStatus(void) {
	if (ui_businessSetting_turningRatings_enable()) {
		terminalConfig_saveFile();
	}
	return MENU_STAY;
}


menu_result menu_pinpad_getPinRemotelyStatus(void) {
	if (ui_ChangeGetPinRemotely()) {
		terminalConfig_saveFile();
	}
	return MENU_STAY;
}

menu_result menu_pinpad_swippingCardStatus(void) {
	if (ui_PinpadCardSwipe()) {
		terminalConfig_saveFile();
	}
	return MENU_STAY;
}

menu_result menu_pinpad_getSimultaneousPasswordStatus(void) {
	if (ui_PinpadSimulPassword()) {
		terminalConfig_saveFile();
	}
	return MENU_STAY;
}
menu_result menu_shift_deleteAllShifts(void) {
	terminal_shifts_resetShiftsReports(false);
    return MENU_STAY;
}

menu_result menu_shift_getReportByDate(void) {
	merchant_ShowShiftsbyDate();
    return MENU_STAY;
}

menu_result menu_shift_getReportByNumber(void) {
	merchant_ShowShiftsbyNumber(0, NULL, NULL);
    return MENU_STAY;
}
menu_result menu_ConnectionSettings(void) {
	menu_result res = MENU_STAY;
	Menu *pConnectionSettings;
	Menu *pConnectionSettingsTel;
	Menu *pConnectionSettingsLan;
	Menu *pConnectionSettingsWifi;
	Menu *pConnectionSettingsGprs;

	pConnectionSettings = menu_createMenu(TR("شماره پذیرنده", "Manager Connection"), NULL, NULL);

	switch (deviceModel) {
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		{
			pConnectionSettingsTel = menu_createSubMenu(pConnectionSettings, TR("نوع اتصال", "Connection Type Modem"), NULL, NULL);
			{
				menu_createSubMenu(pConnectionSettingsTel, TR("تغییر یافت", "Manager Connection Dialup Phone Number"), menu_terminalConfig_ChangeHdlcTel1, NULL);
				menu_createSubMenu(pConnectionSettingsTel, TR("شماره تلفن 1", "Manager Connection Dialup Phone Number"), menu_ChangeHdlcTel2, NULL);
				menu_createSubMenu(pConnectionSettingsTel, TR("IIN", "Manager Connection Dialup Tone"), menu_ChangeHdlcTone, NULL);
				menu_createSubMenu(pConnectionSettingsTel, TR("خط متصل نمیباشد", "Connect To Management Code"), menu2_Connect2ManagementCode, NULL);
				menu_createSubMenu(pConnectionSettingsTel, TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), menu2_SetBaudrate, NULL);
			}
		}
		{
			pConnectionSettingsLan = menu_createSubMenu(pConnectionSettings, TR("تلفن", "Connection Type GPRS"), NULL, NULL);
			{
				menu_createSubMenu(pConnectionSettingsLan, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_TerminalSettingHostIP, NULL);
				menu_createSubMenu(pConnectionSettingsLan, TR("آی پی سرور", "Manager Connection Host Port"), menu_TerminalSettingHostPort, NULL);
				menu_createSubMenu(pConnectionSettingsLan, TR("پورت سرور", "Manager Connection Local Port"), menu2_Manager_Connection_LocalPort, NULL);
				menu_createSubMenu(pConnectionSettingsLan, TR("پورت محلی", "Manager Connection APN"), menu2_Manager_Connection_APN, NULL);
				menu_createSubMenu(pConnectionSettingsLan, TR("ای پی ان", "Manager Connection SSL"), menu2_Manager_Connection_SSL, NULL);
			}
		}
	}
	break;
	case DEVICE_MODEL_D210_COLOR:
	{
		unsigned char sTermInfo[32] = { 0 };
		pal_system_get_term_info(sTermInfo);
		if (sTermInfo[11] != 0) {
			pConnectionSettingsWifi = menu_createSubMenu(pConnectionSettings, TR("شناسه اشتباه است", "Connection Type WiFi"), NULL, NULL);
			menu_createSubMenu(pConnectionSettingsWifi, TR("پورت سرور", "Manager Connection LAN DHCP"), menu_ChangeWifiDHCP, NULL);
		}
	}
	{
		pConnectionSettingsGprs = menu_createSubMenu(pConnectionSettings, TR("تلفن", "Connection Type GPRS"), NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsGprs, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_TerminalSettingHostIP, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, TR("آی پی سرور", "Manager Connection Host Port"), menu_TerminalSettingHostPort, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, TR("پورت سرور", "Manager Connection Local Port"), menu2_Manager_Connection_LocalPort, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, TR("پورت محلی", "Manager Connection APN"), menu2_Manager_Connection_APN, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, TR("ای پی ان", "Manager Connection SSL"), menu2_Manager_Connection_SSL, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
		// pConnectionSettingsGprs = menu_CreateSubMenu(pConnectionSettings, TR("تلفن", "Connection Type GPRS"), NULL, NULL);
	{
		menu_createSubMenu(pConnectionSettings, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_TerminalSettingHostIP, NULL);
		menu_createSubMenu(pConnectionSettings, TR("آی پی سرور", "Manager Connection Host Port"), menu_TerminalSettingHostPort, NULL);
		menu_createSubMenu(pConnectionSettings, TR("پورت سرور", "Manager Connection Local Port"), menu2_Manager_Connection_LocalPort, NULL);
		menu_createSubMenu(pConnectionSettings, TR("پورت محلی", "Manager Connection APN"), menu2_Manager_Connection_APN, NULL);
		menu_createSubMenu(pConnectionSettings, TR("ای پی ان", "Manager Connection SSL"), menu2_Manager_Connection_SSL, NULL);
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		pConnectionSettingsGprs = menu_createSubMenu(pConnectionSettings, TR("تلفن", "Connection Type GPRS"), NULL, NULL); {
			menu_createSubMenu(pConnectionSettingsGprs, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_TerminalSettingHostIP, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, TR("آی پی سرور", "Manager Connection Host Port"), menu_TerminalSettingHostPort, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, TR("پورت سرور", "Manager Connection Local Port"), menu2_Manager_Connection_LocalPort, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, TR("پورت محلی", "Manager Connection APN"), menu2_Manager_Connection_APN, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, TR("ای پی ان", "Manager Connection SSL"), menu2_Manager_Connection_SSL, NULL);
		}
		pConnectionSettingsTel = menu_createSubMenu(pConnectionSettings, TR("نوع اتصال", "Connection Type Modem"), NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsTel, TR("تغییر یافت", "Manager Connection Dialup Phone Number"), menu_terminalConfig_ChangeHdlcTel1, NULL);
			menu_createSubMenu(pConnectionSettingsTel, TR("شماره تلفن 1", "Manager Connection Dialup Phone Number"), menu_ChangeHdlcTel2, NULL);
			menu_createSubMenu(pConnectionSettingsTel, TR("IIN", "Manager Connection Dialup Tone"), menu_ChangeHdlcTone, NULL);
			menu_createSubMenu(pConnectionSettingsTel, TR("خط متصل نمیباشد", "Connect To Management Code"), menu2_Connect2ManagementCode, NULL);
			menu_createSubMenu(pConnectionSettingsTel, TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), menu2_SetBaudrate, NULL);
		}
		pConnectionSettingsLan = menu_createSubMenu(pConnectionSettings, TR("جی پی آر اس", "Connection Type LAN"), NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsLan, TR("تون یا پالس", "Manager Connection LAN Host IP"), menu_ChangeLanHostIp, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("آی پی سرور", "Manager Connection LAN Portno"), menu_ChangeLanPortNo, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("پورت سرور", "Manager Connection LAN DHCP"), menu_ChangeLanDHCP, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("دی اچ سی پی", "Manager Connection LAN Local IP"), menu_ChangeLanLocalIp, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("سیم لن متصل نمیباشد", "Manager Connection LAN Localportno"), menu_ChangeLanLocalPortNo, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("آی پی محلی", "Manager Connection LAN Gateway"), menu_ChangeLanDefaultGateway, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), menu_ChangeLanSubnetMask, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("ای پی ان", "Manager Connection SSL"), menu2_Manager_Connection_SSL, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
		pConnectionSettingsTel = menu_createSubMenu(pConnectionSettings, TR("نوع اتصال", "Connection Type Modem"), NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsTel, TR("تغییر یافت", "Manager Connection Dialup Phone Number"), menu_terminalConfig_ChangeHdlcTel1, NULL);
			menu_createSubMenu(pConnectionSettingsTel, TR("شماره تلفن 1", "Manager Connection Dialup Phone Number"), menu_ChangeHdlcTel2, NULL);
			menu_createSubMenu(pConnectionSettingsTel, TR("IIN", "Manager Connection Dialup Tone"), menu_ChangeHdlcTone, NULL);
			menu_createSubMenu(pConnectionSettingsTel, TR("خط متصل نمیباشد", "Connect To Management Code"), menu2_Connect2ManagementCode, NULL);
			menu_createSubMenu(pConnectionSettingsTel, TR("مهلت برگشت خریدتمام شده", "Set Baud Rate"), menu2_SetBaudrate, NULL);
		}
		pConnectionSettingsLan = menu_createSubMenu(pConnectionSettings, TR("جی پی آر اس", "Connection Type LAN"), NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsLan, TR("تون یا پالس", "Manager Connection LAN Host IP"), menu_ChangeLanHostIp, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("آی پی سرور", "Manager Connection LAN Portno"), menu_ChangeLanPortNo, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("پورت سرور", "Manager Connection LAN DHCP"), menu_ChangeLanDHCP, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("دی اچ سی پی", "Manager Connection LAN Local IP"), menu_ChangeLanLocalIp, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("سیم لن متصل نمیباشد", "Manager Connection LAN Localportno"), menu_ChangeLanLocalPortNo, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("آی پی محلی", "Manager Connection LAN Gateway"), menu_ChangeLanDefaultGateway, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("درگاه اتصال", "Manager Connection LAN Subnet Mask"), menu_ChangeLanSubnetMask, NULL);
			menu_createSubMenu(pConnectionSettingsLan, TR("ای پی ان", "Manager Connection SSL"), menu2_Manager_Connection_SSL, NULL);
		}
		break;
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		menu_createSubMenu(pConnectionSettings, TR("تنظیمات اتصال", "Manager Connection Host IP"), menu_TerminalSettingHostIP, NULL);
		menu_createSubMenu(pConnectionSettings, TR("آی پی سرور", "Manager Connection Host Port"), menu_TerminalSettingHostPort, NULL);
		menu_createSubMenu(pConnectionSettings, TR("پورت سرور", "Manager Connection Local Port"), menu2_Manager_Connection_LocalPort, NULL);
		menu_createSubMenu(pConnectionSettings, TR("پورت محلی", "Manager Connection APN"), menu2_Manager_Connection_APN, NULL);
		menu_createSubMenu(pConnectionSettings, TR("ای پی ان", "Manager Connection SSL"), menu2_Manager_Connection_SSL, NULL);
	}
	break;
	}
	res = ui_ShowMenu(pConnectionSettings);
	menu_destroyMenu(pConnectionSettings);
	return res;
}
menu_result menu_merchant(void) {
	menu_result res = MENU_STAY;
	Menu* merchantMenu;
	screen_clear();
	merchantMenu = menu_createI18n(I18N_FA_EN("پذیرنده", "Merchant"), NULL, NULL);
	if (!merchantMenu) return MENU_STAY;

	menu_addSubI18n(merchantMenu, I18N_FA_EN("گزارشات", "Reports"), menu_transaction_showReportsMenu, NULL);
	{
		Menu* receiptMenu = menu_addSubI18n(merchantMenu, I18N_FA_EN("تنظیمات رسید", "Receipt Settings"), NULL, NULL);
		if (receiptMenu) {
			menu_addSubI18n(receiptMenu, I18N_FA_EN("رسید مشتری",     "Customer Receipt"), menu_reciept_changeCustomerRecieptStatus, NULL);
			menu_addSubI18n(receiptMenu, I18N_FA_EN("رسید پذیرنده",   "Merchant Receipt"), menu_reciept_changeMerchantRecieptStatus, NULL);
			menu_addSubI18n(receiptMenu, I18N_FA_EN("رسید قبض",       "Bill Receipt"),     menu_reciept_changeBillReceiptStatus, NULL);
			menu_addSubI18n(receiptMenu, I18N_FA_EN("پررنگ کردن چاپ", "Print Contrast"),   menu_reciept_changeRecieptPaperHighLight, NULL);
		}
	}
	{
		Menu* shiftMenu = menu_addSubI18n(merchantMenu, I18N_FA_EN("مدیریت شیفت", "Shift Management"), NULL, NULL);
		if (shiftMenu) {
			menu_addSubI18n(shiftMenu, I18N_FA_EN("وضعیت شیفت",     "Shift Status"),     menu_shift_ShiftStatus, NULL);
			menu_addSubI18n(shiftMenu, I18N_FA_EN("چاپ شماره شیفت", "Print Shift No."),  menu_shift_currentShiftNumberPrintStatus, NULL);
			menu_addSubI18n(shiftMenu, I18N_FA_EN("تغییر شیفت",     "Change Shift"),     menu_shift_changeShift, NULL);
			menu_addSubI18n(shiftMenu, I18N_FA_EN("بستن شیفت",      "Reset Shift"),      menu_shift_resetCurrentShift, NULL);
			menu_addSubI18n(shiftMenu, I18N_FA_EN("حذف کل شیفت‌ها",  "Delete All Shifts"),menu_shift_deleteAllShifts, NULL);
			menu_addSubI18n(shiftMenu, I18N_FA_EN("گزارش شیفت‌ها",   "Shift Reports"),    menu_shift_getReports, NULL);
		}
	}
	menu_addSubI18n(merchantMenu, I18N_FA_EN("صدای کلیدها", "Keypad Sound"), menu_keyboard_soundStatus, NULL);
	if (deviceModel == DEVICE_MODEL_D210_COLOR) {
		unsigned char terminalInformation[32] = { 0 };
		menu_addSubI18n(merchantMenu, I18N_FA_EN("حالت خواب", "Sleep Mode"), menu_energy_savingStatus, NULL);
		pal_system_get_term_info(terminalInformation);
		if (terminalInformation[11] != 0) {
			Menu* wifiSettingMenu;
			menu_addSubI18n(merchantMenu, I18N_FA_EN("تغییر خودکار شبکه", "Auto Switch Net"), menu_connection_autoChangeStatus, NULL);
			wifiSettingMenu = menu_addSubI18n(merchantMenu, I18N_FA_EN("تنظیمات وای‌فای", "Wi-Fi Settings"), NULL, NULL);
			if (wifiSettingMenu) {
				menu_addSubI18n(wifiSettingMenu, I18N_FA_EN("جستجوی شبکه", "Search Wi-Fi"), menu_wifi_searchNetworks, NULL);
				menu_addSubI18n(wifiSettingMenu, I18N_FA_EN("خاموش کردن",  "Turn Off Wi-Fi"), menu_wifi_turnOff, NULL);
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
		Menu* pinPadMenu = menu_addSubI18n(merchantMenu, I18N_FA_EN("پین‌پد خارجی", "External PinPad"), NULL, NULL);
		if (pinPadMenu) {
			menu_addSubI18n(pinPadMenu, I18N_FA_EN("فعال‌سازی پین‌پد",  "Enable PinPad"),     menu_pinpad_getPinRemotelyStatus, NULL);
			menu_addSubI18n(pinPadMenu, I18N_FA_EN("کشیدن کارت پین‌پد", "PinPad Card Swipe"), menu_pinpad_swippingCardStatus, NULL);
			menu_addSubI18n(pinPadMenu, I18N_FA_EN("ورود رمز همزمان",   "Dual PIN Entry"),    menu_pinpad_getSimultaneousPasswordStatus, NULL);
		}
		{
			Menu* calcMenu = menu_addSubI18n(merchantMenu, I18N_FA_EN("ماشین حساب", "Calculator"), NULL, NULL);
			if (calcMenu) {
			}
		}
		break;
	}
	default:
		break;
	}
	menu_addSubI18n(merchantMenu, I18N_FA_EN("تغییر رمز پذیرنده", "Change Password"), menu_merchantPassword_change, NULL);
	menu_addSubI18n(merchantMenu, I18N_FA_EN("تغییر زبان",        "Language"),        menu_changeLanguage, NULL);
	{
		Menu* qrSettingMenu = menu_addSubI18n(merchantMenu, I18N_FA_EN("تنظیمات QR", "QR Settings"), NULL, NULL);
		if (qrSettingMenu) {
			Menu* qrMobMenu = menu_addSubI18n(qrSettingMenu, I18N_FA_EN("شماره موبایل‌ها", "Mobile Numbers"), NULL, NULL);
			if (qrMobMenu) {
			}
		}
	}
	if (0) {}
	{
		Menu* turningMenu = menu_addSubI18n(merchantMenu, I18N_FA_EN("نوبت‌دهی", "Queue System"), NULL, NULL);
		if (turningMenu) {
			menu_addSubI18n(turningMenu, I18N_FA_EN("وضعیت نوبت‌دهی", "Queue Status"), menu_turningBusiness_changeStatus, NULL);
			menu_addSubI18n(turningMenu, I18N_FA_EN("بازنشانی نوبت",  "Reset Queue"),  menu_turningBusiness_resetTurning, NULL);
		}
	}
	res = ui_ShowMenu(merchantMenu);
	menu_destroyMenu(merchantMenu);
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
static char           s_supportTestIp[20] = "185.14.163.42";
static unsigned short s_supportTestPort   = 60332;

static menu_result menu_support_setTestIp(void) {
	ui_support_getTestIp(s_supportTestIp, sizeof(s_supportTestIp));
	return MENU_STAY;
}

static menu_result menu_support_setTestPort(void) {
	ui_support_getTestPort(&s_supportTestPort);
	return MENU_STAY;
}

static menu_result menu_support_runPingTest(void) {
	ui_support_runPingTest(s_supportTestIp);
	return MENU_STAY;
}

static menu_result menu_support_runTcpTest(void) {
	ui_support_runTcpTest(s_supportTestIp, s_supportTestPort);
	return MENU_STAY;
}

menu_result menu_support(void) {
	menu_result res = MENU_STAY;
	Menu* managerMenu;

	screen_clear();
	managerMenu = menu_createI18n(I18N_FA_EN("پشتیبانی", "Support"), NULL, NULL);
	if (!managerMenu) return MENU_STAY;

	{
		Menu* netDiagMenu = menu_addSubI18n(managerMenu, I18N_FA_EN("تست شبکه (پینگ)", "Network Test (Ping)"), NULL, NULL);
		if (netDiagMenu) {
			menu_addSubI18n(netDiagMenu, I18N_FA_EN("ورود IP تست",     "Set Test IP"),     menu_support_setTestIp,   NULL);
			menu_addSubI18n(netDiagMenu, I18N_FA_EN("ورود پورت تست", "Set Test Port"),   menu_support_setTestPort, NULL);
			menu_addSubI18n(netDiagMenu, I18N_FA_EN("تست پینگ (Ping)",  "Run Ping Test"),   menu_support_runPingTest, NULL);
			menu_addSubI18n(netDiagMenu, I18N_FA_EN("تست اتصال TCP", "Run TCP Test"),   menu_support_runTcpTest,  NULL);
		}
	}
	menu_addSubI18n(managerMenu, I18N_FA_EN("نوع ارتباط",           "Connection Type"),      menu2_Manager_connectionType, NULL);
	menu_addSubI18n(managerMenu, I18N_FA_EN("تنظیمات ارتباط",       "Connection Settings"),  menu_ConnectionSettings, NULL);
	menu_addSubI18n(managerMenu, I18N_FA_EN("پیکربندی",             "Terminal Config"),      menu2_Connect2Management, NULL);
	menu_addSubI18n(managerMenu, I18N_FA_EN("تغییر پذیرنده",        "Change Merchant"),      menu_terminalConfig_changeBusinessId, NULL);
	menu_addSubI18n(managerMenu, I18N_FA_EN("دریافت چند پذیرنده",   "Multi Merchant"),       menu2_Get_Multi_Merchant, NULL);
#ifndef _CFG_TST
	menu_addSubI18n(managerMenu, I18N_FA_EN("اتصال به TMS",         "Connect to TMS"),       menu2_Connect2TMS, NULL);
#endif
	menu_addSubI18n(managerMenu, I18N_FA_EN("بازنشانی برنامه",      "Reset Application"),    menu2_Merchant_Reset, NULL);
	menu_addSubI18n(managerMenu, I18N_FA_EN("تغییر زبان",           "Language"),             menu_changeLanguage, NULL);
	{
		Menu* otherSetting = menu_addSubI18n(managerMenu, I18N_FA_EN("سایر تنظیمات", "Other Settings"), NULL, NULL);
		if (otherSetting) {
#ifndef RELEASE
			menu_addSubI18n(otherSetting, I18N_FA_EN("حداقل مبلغ چاپ",   "Min Print Amount"),  menu_reciept_minumumAmountForPrint, NULL);
#endif
			menu_addSubI18n(otherSetting, I18N_FA_EN("بازنشانی رمز",         "Reset Merchant PIN"), menu2_Reset_Pass, NULL);
			menu_addSubI18n(otherSetting, I18N_FA_EN("چاپ دو خطی پیگیری",    "2-Line Trace Print"), menu2_TwoLine_On_Off, NULL);
			menu_addSubI18n(otherSetting, I18N_FA_EN("امضای رسید",           "Receipt Signature"),  menu2_Manager_ReceiptSign, menu_CheckManagerPrivatePassword);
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
				Menu* secretMenu = menu_addSubI18n(otherSetting, I18N_FA_EN("تنظیمات محرمانه", "Secret Settings"), NULL, menu_checkManagerSecretPassword);
				if (secretMenu) {
					menu_addSubI18n(secretMenu, I18N_FA_EN("درصد باتری",      "Battery Level"),     menu_showBatteryPercentage, menu_checkManagerSecretPassword);
					menu_addSubI18n(secretMenu, I18N_FA_EN("تنظیم تاریخ و ساعت", "Date & Time"),    menu_changeSystemDateTime, menu_checkManagerSecretPassword);
					menu_addSubI18n(secretMenu, I18N_FA_EN("نسخه توسعه‌دهنده", "Developer Version"), menu_showDeveloperVersion, menu_checkManagerSecretPassword);
				}
			}
		}
	}
	menu_addSubI18n(managerMenu, I18N_FA_EN("ارسال تاییدیه", "Send Confirmation"), menu_merchant_setConfirmationTransactionStatus, NULL);
	if (0) {}

	res = ui_ShowMenu(managerMenu);
	menu_destroyMenu(managerMenu);
	return res;
}

menu_result menu_transaction_showReportsMenu(void) {
	menu_result res = MENU_STAY;
	Menu* reportsManagementMenu = NULL;
	screen_clear();

	if (terminal_hasBusinessId() == false) {
		ui_showTerminalHasNoConfig();
		screen_clear();
		return res;
	}
	reportsManagementMenu = menu_createI18n(I18N_FA_EN("گزارشات", "Reports"), NULL, NULL);
	if (!reportsManagementMenu) return res;

	menu_addSubI18n(reportsManagementMenu, I18N_FA_EN("آخرین تراکنش",      "Last Transaction"),   menu_transaction_getReportLastTransaction, NULL);
	menu_addSubI18n(reportsManagementMenu, I18N_FA_EN("بر اساس شماره",     "By Number"),          menu_transaction_getReportByNumber, NULL);
	menu_addSubI18n(reportsManagementMenu, I18N_FA_EN("بر اساس تاریخ",     "By Date & Time"),     menu_transaction_getReportByDateTime, NULL);
	menu_addSubI18n(reportsManagementMenu, I18N_FA_EN("گزارش روزانه",      "Daily Summary"),      menu_transaction_getReportTotallyDay, NULL);
	menu_addSubI18n(reportsManagementMenu, I18N_FA_EN("شماره پیگیری",      "By Trace Number"),    menu_transaction_getReportByTraceNumber, NULL);
	menu_addSubI18n(reportsManagementMenu, I18N_FA_EN("شماره مرجع",        "By Reference No."),   menu_transaction_getReportByReferenceNumber, NULL);
	menu_addSubI18n(reportsManagementMenu, I18N_FA_EN("گزارش کلی",         "All Transactions"),   menu_transaction_getReportTotally, NULL);
	menu_addSubI18n(reportsManagementMenu, I18N_FA_EN("پاک کردن گزارشات",  "Clear All Reports"),  menu_transaction_deleteTransactionsTotally, NULL);

	res = ui_ShowMenu(reportsManagementMenu);
	menu_destroyMenu(reportsManagementMenu);
	return res;
}
menu_result menu2_Manager_connectionType_ShortKey(void) {
	menu_result res = MENU_EXIT_ALL;
	Menu* connectionTypeMenu = NULL;
	//===============================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	{
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS_Shortkey, NULL);
			{
				unsigned char sTermInfo[32] = { 0 };
				pal_system_get_term_info(sTermInfo);
				if (sTermInfo[11] != 0) {
					menu_createSubMenu(connectionTypeMenu, TR("شناسه اشتباه است", "Connection Type WiFi"), menu_ChangeConnectionTypeWifi_Shortkey, NULL);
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
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = 1;
			menu_createSubMenu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS_Shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				connectionTypeMenu->selected_index = 1;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				connectionTypeMenu->selected_index = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				connectionTypeMenu->selected_index = 3;
			}

			menu_createSubMenu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS_Shortkey, NULL);
			menu_createSubMenu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem_Shortkey, NULL);
			menu_createSubMenu(connectionTypeMenu, TR("جی پی آر اس", "Connection Type LAN"), menu_ChangeConnectionTypeLAN_Shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem_Shortkey, NULL);
			menu_createSubMenu(connectionTypeMenu, TR("جی پی آر اس", "Connection Type LAN"), menu_ChangeConnectionTypeLAN_Shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	{
		connectionTypeMenu = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			connectionTypeMenu->selected_index = (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem_Shortkey, NULL);
			menu_createSubMenu(connectionTypeMenu, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS_Shortkey, NULL);
		}
	}
		break;
	}
	//===============================================================================================

	res = ui_ShowMenu(connectionTypeMenu);
	menu_destroyMenu(connectionTypeMenu);
	return MENU_EXIT_ALL;
}
menu_result menu2_Manager_connectionType(void) {
	menu_result res = MENU_STAY;
	Menu* pManagerConnectionType=NULL;
	screen_clear();

	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
		pManagerConnectionType = menu_createI18n(I18N_FA_EN("نوع ارتباط", "Connection Type"), NULL, NULL);
		if (pManagerConnectionType) {
			unsigned char sTermInfo[32] = { 0 };
			pManagerConnectionType->selected_index = (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_addSubI18n(pManagerConnectionType, I18N_FA_EN("سیم‌کارت (GPRS)", "GPRS (SIM)"), menu_ChangeConnectionTypeGPRS, NULL);
			pal_system_get_term_info(sTermInfo);
			if (sTermInfo[11] != 0) {
				menu_addSubI18n(pManagerConnectionType, I18N_FA_EN("وای‌فای (Wi-Fi)", "Wi-Fi"), menu_ChangeConnectionTypeWifi, NULL);
			}
		}
		break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		pManagerConnectionType = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			pManagerConnectionType->selected_index = 1;
			menu_createSubMenu(pManagerConnectionType, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS: 
	{
		pManagerConnectionType = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				pManagerConnectionType->selected_index = 1;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				pManagerConnectionType->selected_index = 3;
			}

			menu_createSubMenu(pManagerConnectionType, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS, NULL);
			menu_createSubMenu(pManagerConnectionType, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem, NULL);
			menu_createSubMenu(pManagerConnectionType, TR("جی پی آر اس", "Connection Type LAN"), menu_ChangeConnectionTypeLAN, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		pManagerConnectionType = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 1;
			}
			else {
				pManagerConnectionType->selected_index = 1;//danger
			}
			menu_createSubMenu(pManagerConnectionType, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem, NULL);
			menu_createSubMenu(pManagerConnectionType, TR("جی پی آر اس", "Connection Type LAN"), menu_ChangeConnectionTypeLAN, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
		pManagerConnectionType = menu_createMenu(TR("شیفت جدید آغاز شد", "Connection Type"), NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				pManagerConnectionType->selected_index = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->selected_index = 1;
			}
			else {
				pManagerConnectionType->selected_index = 1;//danger
			}
			menu_createSubMenu(pManagerConnectionType, TR("نوع اتصال", "Connection Type Modem"), menu_ChangeConnectionTypeModem, NULL);
			menu_createSubMenu(pManagerConnectionType, TR("تلفن", "Connection Type GPRS"), menu_ChangeConnectionTypeGPRS, NULL);
		}
		break;
	}
	res = ui_ShowMenu(pManagerConnectionType);
	menu_destroyMenu(pManagerConnectionType);
	return res;
}


menu_result menu_shift_getReportCurrentShift(void) {

	merchant_ShowCurrentShift();
	return MENU_STAY;
}
menu_result menu_shift_getReports(void) {
	menu_result res = MENU_STAY;
	Menu* shiftsReportsMenu;

	shiftsReportsMenu = menu_createMenu(TR("کاربری", "Shift Report Type"), NULL, NULL);
	{
		menu_createSubMenu(shiftsReportsMenu, TR("پرداخت قبض", "Current Shift"), menu_shift_getReportCurrentShift, NULL);
		menu_createSubMenu(shiftsReportsMenu, TR("گزارش شیفت های قبلی", "Shift Report"), menu_shift_getReportByNumber, NULL);
		menu_createSubMenu(shiftsReportsMenu, TR("عدم دسترسی مجاز", "Shift Report All"), menu_shift_getReportByDate, NULL);
	}

	res = ui_ShowMenu(shiftsReportsMenu);
	menu_destroyMenu(shiftsReportsMenu);
	return res;
}
//==================================================================================================
menu_result menu_apn_setApnForMci(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "MCINET");
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
	net_cleanup();
	net_init();
	return MENU_EXIT_ALL;
}
menu_result menu_apn_setApnForMtn(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "MTNIRANCELL");
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
	net_cleanup();
	net_init();
	return MENU_EXIT_ALL;
}
menu_result menu_apnsetApnForRightel(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "RIGHTEL");
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
	net_cleanup();
	net_init();
	return MENU_EXIT_ALL;
}
menu_result menu_apn_setApnForIranKish(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "KICCC");
	terminalConfig_saveFile();
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("کد خطا", "System Loading"), TR("در حال بارگذاری ...", "Please Wait"));
	net_cleanup();
	net_init();
	return MENU_EXIT_ALL;
}
menu_result menu_apn_setApnFromUser(void) {
	terminal_changeConnectionAPN();
	return MENU_EXIT_ALL;
}
void menu_apn_setApn(void) {
	Menu* menuForSettingApn = menu_createI18n(I18N_FA_EN("تنظیمات APN", "APN Settings"), NULL, NULL);
	if (!menuForSettingApn) return;
	menu_addSubI18n(menuForSettingApn, I18N_FA_EN("ایران کیش", "IranKish (KICCC)"), menu_apn_setApnForIranKish, NULL);
	menu_addSubI18n(menuForSettingApn, I18N_FA_EN("همراه اول", "MCI (mcinet)"),     menu_apn_setApnForMci, NULL);
	menu_addSubI18n(menuForSettingApn, I18N_FA_EN("ایرانسل",   "Irancell (MTN)"),   menu_apn_setApnForMtn, NULL);
	menu_addSubI18n(menuForSettingApn, I18N_FA_EN("رایتل",     "RighTel"),          menu_apnsetApnForRightel, NULL);
	menu_addSubI18n(menuForSettingApn, I18N_FA_EN("سایر",      "Other / Custom"),   menu_apn_setApnFromUser, NULL);
	ui_ShowMenu(menuForSettingApn);
	menu_destroyMenu(menuForSettingApn);
}
//market=============================================================================================
menu_result menu_CustomerMarket0(void) {
	memset(fixedAmount, 0, sizeof(fixedAmount));
	fixedOtherAmount = true;

	return MENU_EXIT_ALL;
}
//Gas==================================================
menu_result menu_Silandri(void) {
return MENU_EXIT_ALL;
}
menu_result menu_Balki(void) {
return MENU_EXIT_ALL;
}

//============================================================================================================
//============================================================================================================
menu_result menu_customer_businessTurning_turnToCustomer() {
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
		++terminalConfig.businessSetting.turningRatingsSetting.currentTurn;
		terminalConfig_saveFile();
		customer_turning_printCurrentTurnForCustomer();
		break;
	case false:
		break;
	}
	return MENU_STAY;
}
menu_result menu_customer_businessTurning_resetTurning() {
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
	{
		if (menu_CheckTerminalPassword(TR("ریست نوبتدهی نانوایی", "Turning"))) {
			if (ui_confirmResetingTurning() == true) {
				showMessageBox(TR("نوبتدهی", "Reset Turning"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
				terminalConfig.businessSetting.turningRatingsSetting.currentTurn = 0;
				terminalConfig_saveFile();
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
menu_result menu_turningBusiness_resetTurning(void) {
	
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
	{
		if (ui_confirmResetingTurning() == true) {
			terminalConfig.businessSetting.turningRatingsSetting.currentTurn = 0;
			terminalConfig_saveFile();
			showMessageBox(TR("نوبتدهی", "Reset Turning"), NULL, MB_SUCCESSFULL, TOP, DIALOG_SHOW_ANY_KEY);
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
bool font_specialDeviceModel() {
	if (deviceModel == DEVICE_MODEL_S910_MONO) {
		return true;
	}
	else {
		return false;
	}
}

menu_result menu_changeSystemDateTime(void) {
	//if (ui_setSystemDateTime()) {
	//	terminalConfig_saveFile();
	//}
	LOG_DBG(LOG_MOD_EVENT, "test");
	eventManagement_detectTimeConnectToConfigurationServer(NULL, "{firstTimeStatus: true}");
	return MENU_STAY;
}

menu_result menu_showDeveloperVersion(void) {
	ui_showDeveloperVersion();
	return MENU_STAY;
}

