
#include "../Inc/Menu.h"







char  g_DirectChargeMobileNo[12 + 1] = {0};
char  g_DirectChargeAmount[12 + 1] = {0};
Operator g_OperatorType;
int  g_Oil_Type = 0;
char g_testUnitPassword[5 + 1];
const char testUnitPassword[5 + 1] = "0852";
TopupType g_TopUptype;



bool ui_changeMinimumAmountForPrint(void) {
	char szAmount[12 + 1] = { 0 };
	char pAmount[12 + 1] = { 0 };
	char input[12 + 1] = { 0 };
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
			showMessageBox(IDS_MENU2_MINIMUM_PRINT_AMOUNT, 0, NULL, UNKHOWN, NULL);
			displayShowTextCenterNew(2, stringsResource_getStringContent(IDS_MINIMUM_PRINT_AMOUNT));
			displayShowTextCenterNew(3, stringsResource_getStringContent(IDS_RIALS));
			nL = 4;
			break;
		case false:
			showMessageBox(IDS_MENU2_MINIMUM_PRINT_AMOUNT, IDS_RIALS, NULL, UNKHOWN, NULL);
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
				showMessageBox(IDS_AMOUNT_UNDER_MINIMUM_LEVEL, 0, MB_WARRNING, TOP, DIALOG_SHOW_SLEEP);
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
    menu = menu_createMenu(IDS_MENU_MENU, NULL, NULL);
	if (menu == NULL)
		return;
	{
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER, menu_showCustomerMenuBeforeGettingCardTrack2, NULL);
		menu_createSubMenu(menu, IDS_MENU2_MERCHANT, menu_merchant, &getTerminalPassword);
		menu_createSubMenu(menu, IDS_MENU2_MANAGER,  menu_supporter , &getManagerPassword);
	}
	ui_ShowMenu(menu);
	menu_destroyMenu(menu);
}
void menu_displayMainMenuForColorDevices(void) {
	MenuFunction menuFunction = MF_EXIT;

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
			if (menuFunction == MF_EXIT) {
				goto GoBack;
			}
		}
		break;

		case KBD_KEY2:
		{
			if (menu_CheckTerminalPassword(-1)) {
				menuFunction = menu_merchant();
				if (menuFunction == MF_EXIT) {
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
					if (menuFunction == MF_EXIT) {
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
				if (uiShowDialog(DIALOG_CANCEL_OK, 1, IDS_ASK_POWEROFF)) {
					PowerOff();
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
	(screen_isColor()) ? menu_displayMainMenuForColorDevices() : menu_displayMainMenuForMonoDevices();
}
Menu* menu_createMenu(int title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void)) {
	Menu* menu;
	int line = 0;

	if (menu = (Menu*)malloc(sizeof(Menu))) {
		menu->subMenuSelectedIndex = 1;
		menu->subMenuTopIndex = 1;
		menu->subMenuLength = 0;
		line = 5;

		//pMenu->subMenu = NULL;
		if ((-line) <= title && title <= (-1)) {
			strcpy(menu->title, (char*)terminalConfig.sharings[-1 - title].uName);
			fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 1);

		}
		else if ((-(line * 2)) <= title && title <= (-(line + 1))) {
			strcpy(menu->title, (char*)projectOfCharity[-(line + 1) - title].uName);
			fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 1);

		}
		else if ((-(line * 7)) <= title && title <= (-((line * 2) + 1))) {
			int index = 0;
			int j = 0;

			index = -((line * 2) + 1) - title;
			if (index >= line) {
				j = index % line;
			}
			strcpy(menu->title, (char*)projectOfCharity[j].c[index].uName);


			fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 1);

		}
		else if ((-120) <= title && title <= (-100)) {//Market
			if (g_Gas) {
				char menu_Title[100] = { 0 };
				unsigned char _Iransys[256] = { 0 };

				memset(menu_Title, 0, sizeof(menu_Title));
				strcpy(menu_Title, g_GasMovazeObj.items[-100 - title - 1].name);

				convertUtf8ToIranSystemEncoding((unsigned char*)menu_Title, _Iransys);

				strncpy(menu->title, (char*)_Iransys, 24);
				fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 0);
			}
			else if (g_Silandr) {
				char menu_Title[25] = { 0 };

				memset(menu_Title, 0, sizeof(menu_Title));

				sprintf(menu_Title, "%s \xee\xfe\xf3\xf8\xf0\xa4\xf5\xfc", g_GasSilandrObj.items[-100 - title - 1].kg);

				strcpy(menu->title, menu_Title);
				fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 0);
			}
			else {
				char amount_market[12 + 1] = { 0 };
				char szDisplayNumber[32] = { 0 };

				memset(amount_market, 0, sizeof(amount_market));
				memset(szDisplayNumber, 0, sizeof(szDisplayNumber));

				memcpy(amount_market, projectOfFixedAmounts.amount[-100 - title - 1], strlen(projectOfFixedAmounts.amount[-100 - title - 1]));
				common_ThousandsGroup(amount_market, szDisplayNumber);

				strcpy(menu->title, szDisplayNumber);
				strcat(menu->title, "\xa4\xfe\x91\xf1\x20");
				fontManagement_arabic_convertStringToPaxPS(menu->title, -1, 0);
			}
		}
		else {
			strcpy(menu->title, stringsResource_getStringContent((StringResourceId)title));
		}
		menu->subMenuFunction = subMenuFunction;
		menu->subMenuEntrancePermitToFunction = subMenuEntrancePermitToFunction;
	}
	return menu;
}
void menu_destroySubMenu(Menu* menu) {
	free(menu);
}
void menu_destroyMenu(Menu* pMenu) {
    int i;
	for (i = 0; i < pMenu->subMenuLength; i++) {
		menu_destroyMenu(pMenu->subMenu[i]);
    }
    free(pMenu);
}
Menu* menu_createSubMenu(Menu* pMenu, int title, MenuFunction(*Method)(void), bool(*subMenuEntrancePermitToFunction)(void)) {
	Menu* pNewSubMenu;
	if (title == IDS_MENU2_MERCHANT || title == IDS_MENU2_MANAGER) {
		;
	}
	if (pMenu->subMenuLength >= MENU_MAXIMUM_NUMBER_OF_SUB_MENU) {
		return NULL;
	}
	if (!(pNewSubMenu = menu_createMenu(title, Method, subMenuEntrancePermitToFunction))) {
		return NULL;
	}
	pMenu->subMenu[pMenu->subMenuLength++] = pNewSubMenu;
    return pNewSubMenu;
}

Menu* menu_createMenuByMoslehi(char* title, MenuFunction(*subMenuFunction)(void), bool(*subMenuEntrancePermitToFunction)(void)) {
	Menu* menu;
	bool* result;
	int line = 0;

	if (menu = (Menu*)malloc(sizeof(Menu))) {
		menu->subMenuSelectedIndex = 1;
		menu->subMenuTopIndex = 1;
		menu->subMenuLength = 0;
		line = 5;

		fontManagement_arabic_convertStringToPaxPS(title, -1, true);
		strcpy(menu->title, title);
		menu->subMenuFunction = subMenuFunction;
		menu->subMenuEntrancePermitToFunction = subMenuEntrancePermitToFunction;
	}
	return menu;
}
Menu* menu_createSubMenuByMoslehi(Menu* pMenu, char* title, MenuFunction(*Method)(void), bool(*subMenuEntrancePermitToFunction)(void)) {
	Menu* pNewSubMenu;
	if (title == (char*) IDS_MENU2_MERCHANT || title == (char*) IDS_MENU2_MANAGER) {
		;
	}
	if (pMenu->subMenuLength >= MENU_MAXIMUM_NUMBER_OF_SUB_MENU) {
		return NULL;
	}
	if (!(pNewSubMenu = menu_createMenuByMoslehi(title, Method, subMenuEntrancePermitToFunction))) {
		return NULL;
	}
	pMenu->subMenu[pMenu->subMenuLength++] = pNewSubMenu;
	return pNewSubMenu;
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
	communicationPort_usb_string_send("customer_magneticCard_track2: ", customer_magneticCard_track2, "");
#endif
	menu_customer_showMenu();
	magneticCardReader_readWithoutWaitting(NULL);
}

MenuFunction menu_showCustomerMenuBeforeGettingCardTrack2() {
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
			return MF_EXIT;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	magneticCardReader_reset();
	//-----------------------------------------------------------------------------------------------------------------------------
	return menu_customer_showMenu();
}
//=================================================================================================================================
MenuFunction menu_customer_doNormalSharing1(void) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("menu_customer_doNormalSharing1()", "", "");
#endif
	_discountIndex = 1;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	customer_doSharing();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNormalSharing2(void) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("menu_customer_doNormalSharing2()", "", "");
#endif
	_discountIndex = 2;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	customer_doSharing();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNormalSharing3(void) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("menu_customer_doNormalSharing3()", "", "");
#endif
	_discountIndex = 3;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	customer_doSharing();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNormalSharing4(void) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("menu_customer_doNormalSharing4()", "", "");
#endif
	_discountIndex = 4;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	customer_doSharing();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNormalSharing5(void) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("menu_customer_doNormalSharing5()", "", "");
#endif
	_discountIndex = 5;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	customer_doSharing();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
//==================================================================================================
MenuFunction menu_customer_purchaseCharity1(void) {
	_CharityIndex = 1;
	_CharityParentIndex = 1;
    cust_Nikookari();
    _CharityIndex = 0;
	_CharityParentIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseCharity2(void) {
	_CharityIndex = 2;
	_CharityParentIndex = 1;
	cust_Nikookari();
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseCharity3(void) {
	_CharityIndex = 3;
	_CharityParentIndex = 1;
	cust_Nikookari();
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseCharity4(void) {
	_CharityIndex = 4;
	_CharityParentIndex = 1;
	cust_Nikookari();
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseCharity5(void) {
	_CharityIndex = 5;
	_CharityParentIndex = 1;
	cust_Nikookari();
	_CharityIndex = 0;
	_CharityParentIndex = 0;
	return MF_EXIT_ALL;
}
//===================================================================================================
//==================================================================================================
//1
MenuFunction menu_customer_fuel_petrol(void) {
	MenuFunction res = MF_EXIT;
	Menu *pManagerOilTypeGl;

	merchant_Change_OilType(IDS_GASOLINE);  //change oilType

	pManagerOilTypeGl = menu_createMenu(IDS_GASOLINE, NULL, NULL);
	{
		menu_createSubMenu(pManagerOilTypeGl, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseOil, NULL);
		menu_createSubMenu(pManagerOilTypeGl, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeGl, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}
	
	res = ui_ShowMenu(pManagerOilTypeGl);
	menu_destroyMenu(pManagerOilTypeGl);
	return res;

	return MF_EXIT;
}
//2
MenuFunction menu_customer_fuel_kerosene(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerOilTypeWO;

	merchant_Change_OilType(IDS_WHITEOIL);  //change oilType

	pManagerOilTypeWO = menu_createMenu(IDS_WHITEOIL, NULL, NULL);
	{
		menu_createSubMenu(pManagerOilTypeWO, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseOil, NULL);
		menu_createSubMenu(pManagerOilTypeWO, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeWO, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}

	res = ui_ShowMenu(pManagerOilTypeWO);
	menu_destroyMenu(pManagerOilTypeWO);
	return res;

	return MF_EXIT;
}


//3
MenuFunction menu_customer_fuel_householdKerosene(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerOilTypeFWO;

	merchant_Change_OilType(IDS_FAMWHITEOIL);  //change oilType

	pManagerOilTypeFWO = menu_createMenu(IDS_FAMWHITEOIL, NULL, NULL);
	{
		menu_createSubMenu(pManagerOilTypeFWO, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseOil, NULL);
		menu_createSubMenu(pManagerOilTypeFWO, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeFWO, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}

	res = ui_ShowMenu(pManagerOilTypeFWO);
	menu_destroyMenu(pManagerOilTypeFWO);
	return res;

	return MF_EXIT;
}
//4
MenuFunction menu_customer_fuel_fuelOil(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerOilTypeFO;

	merchant_Change_OilType(IDS_FUELOIL);  //change oilType

	pManagerOilTypeFO = menu_createMenu(IDS_FUELOIL, NULL, NULL);
	{
		menu_createSubMenu(pManagerOilTypeFO, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseOil, NULL);
		menu_createSubMenu(pManagerOilTypeFO, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeFO, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}

	res = ui_ShowMenu(pManagerOilTypeFO);
	menu_destroyMenu(pManagerOilTypeFO);
	return res;

	return MF_EXIT;
}
//5
MenuFunction menu_customer_fuel_gasOil(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerOilTypeGO;

	merchant_Change_OilType(IDS_GASOIL);  //change oilType

	pManagerOilTypeGO = menu_createMenu(IDS_GASOIL, NULL, NULL);
	{
		menu_createSubMenu(pManagerOilTypeGO, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseOil, NULL);
		menu_createSubMenu(pManagerOilTypeGO, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeGO, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}

	res = ui_ShowMenu(pManagerOilTypeGO);
	menu_destroyMenu(pManagerOilTypeGO);
	return res;

	return MF_EXIT;
}
//6
MenuFunction menu_customer_fuel_liquidGas(void) {
	merchant_Change_OilType(IDS_LIQGAS);  //change oilType
	Menu* pManagerOilTypeLG = menu_createMenu(IDS_LIQGAS, NULL, NULL);
	if (!pManagerOilTypeLG) {
		return MF_EXIT;
	}
	{
		menu_createSubMenu(pManagerOilTypeLG, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseGas, NULL);
		menu_createSubMenu(pManagerOilTypeLG, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeLG, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}
	MenuFunction res = MF_EXIT;
	res = ui_ShowMenu(pManagerOilTypeLG);
	menu_destroyMenu(pManagerOilTypeLG);
	return res;
	return MF_EXIT;
}

//7
MenuFunction menu_customer_fuel_householdLiquefiedPetroleumGas(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerOilTypeFLG;
	
	merchant_Change_OilType(IDS_FAMLIQGAS);  //change oilType

	pManagerOilTypeFLG = menu_createMenu(IDS_FAMLIQGAS, NULL, NULL);
	{
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseGas, NULL);
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}

	res = ui_ShowMenu(pManagerOilTypeFLG);
	menu_destroyMenu(pManagerOilTypeFLG);
	return res;

	return MF_EXIT;
}
MenuFunction menu_customer_fuel_nonSubsidizedLiquefiedGas(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerOilTypeFLG;
	
	merchant_Change_OilType(IDS_NON_SUBSIDIZED_LIQUEFIED_GAS);  //change oilType

	pManagerOilTypeFLG = menu_createMenu(IDS_NON_SUBSIDIZED_LIQUEFIED_GAS, NULL, NULL);
	{
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseGas, NULL);
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}

	res = ui_ShowMenu(pManagerOilTypeFLG);
	menu_destroyMenu(pManagerOilTypeFLG);
	return res;

	return MF_EXIT;
}
MenuFunction menu_customer_fuel_automobileLiquidGas(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerOilTypeFLG;
	
	merchant_Change_OilType(IDS_AUTOMOBILE_LIQUID_GAS);  //change oilType

	pManagerOilTypeFLG = menu_createMenu(IDS_AUTOMOBILE_LIQUID_GAS, NULL, NULL);
	{
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_PURCHASE, menu_fuel_purchaseGas, NULL);
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_BALANCE, menu_fuel_getBalanceOil, NULL);
		menu_createSubMenu(pManagerOilTypeFLG, IDS_MENU_CUSTOMER_ESTELAM, menu_fuel_inquieryOil, NULL);
	}

	res = ui_ShowMenu(pManagerOilTypeFLG);
	menu_destroyMenu(pManagerOilTypeFLG);
	return res;

	return MF_EXIT;
}
//==================================================================================================
MenuFunction menu_customer_showMenu(void) {	
	MenuFunction menuFunctionResult = MF_EXIT_ALL;
	int ret = -1;
	Menu* customerMenu = NULL;
	//-----------------------------------------------------------------------------------------------------------------------------
	g_Oil_Type = 0;
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminal_hasBusinessId() == false) {
		ui_showTerminalHasNoConfig();
		switch (terminal_hasBusinessId()) {
		case false:
			debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			menu_terminalConfig_changeBusinessId();
			debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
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
		showMessageBox(IDS_ERR1_LOW_BATTERY1, IDS_ERR1_LOW_BATTERY2, MB_WARRNING, TOP, DIALOG_SHOW_ANY_KEY);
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
			showMessageBox(IDS_MENU2_CAN_NOT_CONNECT, 0, MB_WARRNING, TOP, NULL);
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
			uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
			break;

		case CONNECTION_TYPE_WIFI:
			break;

		default:
			break;
		}

		//if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
		//	showMessageBox(IDS_MENU2_CAN_NOT_CONNECT, 0, MB_WARRNING, TOP, NULL   );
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
		//	uiShowDialog(DIALOG_SHOW_ANY_KEY, 1, terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC ? IDS_ERROR_NO_LINE_FOUND : IDS_ERROR_NO_NETWORK_FOUND);
		//}

		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (!(customerMenu = menu_createMenu(IDS_MENU_CUSTOMER, NULL, NULL))) {
		goto cleanup;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
#ifdef _PARMISS
	if (!terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SALE_INDEX]) {
		menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE_PARMISS, menu_customer_purchaseParmiss, NULL);
	}
#else
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SALE_INDEX] == MENU_STATUS_SALE_ACTIVE || terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SALE_INDEX] == 3) {
		if ((projectOfNoorInstitute.status == ALGORITHM_TYPE_IS_EXIST && projectOfNoorInstitute.type == 3)) {
			if (strlen(customer_magneticCard_track2) != 0) {
				switch (cust_isThisCardTrack2ForNoorInstitute(customer_magneticCard_track2)) {
				case true:
				{
					if (*terminalConfig.sharings[0].uName) {
						menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim1, NULL);
						if (*terminalConfig.sharings[1].uName) {
							menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim2, NULL);
							if (*terminalConfig.sharings[2].uName) {
								menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim3, NULL);
								if (*terminalConfig.sharings[3].uName) {
									menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim4, NULL);
									if (*terminalConfig.sharings[4].uName) {
										menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim5, NULL);
									}
								}
							}
						}
					}
				}
				break;
				case false:
				{
					menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_purchaseNormal, NULL);
				}
				break;
				}
				//=========================================================================================================
			}
			else {
				if (*terminalConfig.sharings[0].uName) {
					menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim1, NULL);
					if (*terminalConfig.sharings[1].uName) {
						menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim2, NULL);
						if (*terminalConfig.sharings[2].uName) {
							menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim3, NULL);
							if (*terminalConfig.sharings[3].uName) {
								menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim4, NULL);
								if (*terminalConfig.sharings[4].uName) {
									menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_doNoorInstituteTashim5, NULL);
								}
							}
						}
					}
				}
			}
		}
		else if (projectOfFuel.status == ALGORITHM_TYPE_IS_EXIST && projectOfFuel.type == 5) {
			menu_createSubMenu(customerMenu, IDS_PURCHASE_FUEL, menu_customer_purchaseFuel, NULL);
			menu_createSubMenu(customerMenu, IDS_PURCHASE_FUEL_TRY_AGAIN, menu_customer_purchaseFuelTryAgain, NULL);
		}
		else if (project_termeCard_getStauts() == PROJECT_IS_ACTIVE) {
			Menu* termeCardMenu = NULL;
			if (!(termeCardMenu = menu_createSubMenu(customerMenu, IDS_TERME_CARD, NULL, NULL))) {
				goto cleanup;
			}
			menu_createSubMenu(termeCardMenu, IDS_PURCHASE_TERME, menu_customer_purchaseTermeCard, NULL);
			menu_createSubMenu(termeCardMenu, IDS_BALANCE_TERME, menu_customer_getBalanceTermeCard, NULL);
		}
		else if (project_subsidy_getStatus() == PROJECT_IS_ACTIVE) {
			switch (project_subsidy_getSeparatedMenuStatus()) {
			case true:
				menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_purchaseNormal, NULL);
				menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_USING_SUBSIDY_CREDIT, menu_customer_purchaseSubsidy, NULL);
				break;
			case false:
				menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_purchaseNormal, NULL);
				break;
			}
		} else if (project_jahadKala_isActive() == true) {			
			menu_createSubMenu(customerMenu, IDS_JAHAD_KALA_PURCHASE, menu_customer_jahadKala_sharingWithMultiBusinessId, NULL);
		} else if (project_kishLoverFirstMarket_isActive() == true) {
			menu_createSubMenu(customerMenu, IDS_CARD_REGISTRATION, menu_customer_kishLoverFirstMarket_inquieryForRegistering, NULL);
			menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_kishLoverFirstMarket_purchase, NULL);
		} else if (project_kishLoverSecondMarket_isActive() == true) {
			menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_kishLoverSecondMarket_purchase, NULL);
		} else {
			menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_PURCHASE, menu_customer_purchaseNormal, NULL);
		}
	}
#endif
	//-----------------------------------------------------------------------------------------------------------------------------

	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SHARING_INDEX] == MENU_STATUS_SHARING_ACTIVE) {
		if (projectOfNoorInstitute.status == ALGORITHM_TYPE_IS_NOT_EXIST) {
			{
				if (*terminalConfig.sharings[0].uName) {
					menu_createSubMenu(customerMenu, -1, menu_customer_doNormalSharing1, NULL);
					if (*terminalConfig.sharings[1].uName) {
						menu_createSubMenu(customerMenu, -2, menu_customer_doNormalSharing2, NULL);
						if (*terminalConfig.sharings[2].uName) {
							menu_createSubMenu(customerMenu, -3, menu_customer_doNormalSharing3, NULL);
							if (*terminalConfig.sharings[3].uName) {
								menu_createSubMenu(customerMenu, -4, menu_customer_doNormalSharing4, NULL);
								if (*terminalConfig.sharings[4].uName) {
									menu_createSubMenu(customerMenu, -5, menu_customer_doNormalSharing5, NULL);
								}
							}
						}
					}
				}
			}
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_SPECIAL_PROJECTS_INDEX] == MENU_STATUS_SPECIAL_SERVICES_ACTIVE) {
		switch (projectOfSpecialServicesIsaco.type) {
		case 1:
		{
			menu_createSubMenu(customerMenu, IDS_MENU_ISACO_PURCAHSE, menu_customer_isaco_purchase, NULL);
			menu_createSubMenu(customerMenu, IDS_MENU_ISACO_PURCHASE_INQUIERY, menu_customer_isaco_getPurchaseInquiery, NULL);
			//menu_createSubMenu(customerMenu, IDS_MENU_ISACO_LAST_PURCHASE, menu_customer_isaco_getLastPurchaseTransaction, NULL);
		}
		break;
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_BALANCE_INDEX] == MENU_STATUS_BALANCE_ACTIVE) {
		menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_BALANCE, menu_customer_getBalance, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_BILL_INDEX] == MENU_STATUS_BILL_PAYMENT_ACTIVE) {
		menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_BILLPAYMENT, menu_customer_payBill, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_CHARGE_INDEX] == MENU_STATUS_CHARGE_ACTIVE) {
		Menu* chargeMenu = NULL;
		if (!(chargeMenu = menu_createSubMenu(customerMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP, NULL, NULL))) {
			goto cleanup;
		}
		//=========================================================================================================================
		{
			Menu* directChargeMenu;
			if (!(directChargeMenu = menu_createSubMenu(chargeMenu, IDS_MENU_CUSTOMER_MOBILE_DIRECT_CHARGE, NULL, NULL))) {
				goto cleanup;
			}
			{
				{
					Menu* directChargeOfMciMenu = NULL;
					if (!(directChargeOfMciMenu = menu_createSubMenu(directChargeMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_MCI, NULL, NULL))) {
						goto cleanup;
					}
					menu_createSubMenu(directChargeOfMciMenu, IDS_CHARGE_DIRECT_NORMAL, menu_ShowCustomer_DirectCharge_Normal_Mci, NULL);

				}
				{
					Menu* directChargeOfMtnMenu = NULL;
					if (!(directChargeOfMtnMenu = menu_createSubMenu(directChargeMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL, NULL, NULL))) {
						goto cleanup;
					}
					menu_createSubMenu(directChargeOfMtnMenu, IDS_CHARGE_DIRECT_NORMAL, menu_ShowCustomer_DirectCharge_Normal_Mtn, NULL);
					menu_createSubMenu(directChargeOfMtnMenu, IDS_CHARGE_DIRECT_WONDERFUL, menu_ShowCustomer_DirectCharge_Wonderful, NULL);

				}
				{
					Menu* directChargeOfRightelMenu = NULL;
					if (!(directChargeOfRightelMenu = menu_createSubMenu(directChargeMenu, IDS_MENU2_CUSTOMER_RIGHTEL, NULL, NULL))) {
						goto cleanup;
					}
					menu_createSubMenu(directChargeOfRightelMenu, IDS_CHARGE_DIRECT_NORMAL, menu_ShowCustomer_DirectCharge_Normal_Rtl, NULL);
					menu_createSubMenu(directChargeOfRightelMenu, IDS_CHARGE_DIRECT_SENSATIONAL, menu_ShowCustomer_DirectCharge_Sensational, NULL);
				}
			}
		}
		//=========================================================================================================================
		{		
			Menu* normalChargeMenu;
			if (!(normalChargeMenu = menu_createSubMenu(chargeMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP, NULL, NULL))) {
				goto cleanup;
			}
			{
				{
					Menu* normalChargeOfMciMenu = NULL;
					if (!(normalChargeOfMciMenu = menu_createSubMenu(normalChargeMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_MCI, NULL, NULL))) {
						goto cleanup;
					}
					{
						////1000 and 2000 tomans charge has removed by MCI operator, therefore this menu must be removed
						//menu_createSubMenu(normalChargeOfMciMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_10000, menu_normalChargeOfMci10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMciMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_20000, menu_normalChargeOfMci20000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_50000, menu_normalChargeOfMci50000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_100000, menu_normalChargeOfMci100000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_200000, menu_normalChargeOfMci200000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_500000, menu_normalChargeOfMci500000Rials, NULL);
						menu_createSubMenu(normalChargeOfMciMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_1000000, menu_normalChargeOfMci1000000Rials, NULL);
					}
				}
				{
					Menu* normalChargeOfMtnMenu = NULL;
					if (!(normalChargeOfMtnMenu = menu_createSubMenu(normalChargeMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL, NULL, NULL))) {
						goto cleanup;
					}
					{
						//menu_createSubMenu(normalChargeOfMtnMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_10000, menu_normalChargeOfMtn10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_20000, menu_normalChargeOfMtn20000Rials, NULL);
						menu_createSubMenu(normalChargeOfMtnMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_50000, menu_normalChargeOfMtn50000Rials, NULL);
						menu_createSubMenu(normalChargeOfMtnMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_100000, menu_normalChargeOfMtn100000Rials, NULL);
						menu_createSubMenu(normalChargeOfMtnMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_200000, menu_normalChargeOfMtn200000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_500000, menu_normalChargeOfMtn500000Rials, NULL);
						//menu_createSubMenu(normalChargeOfMtnMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_1000000, menu_normalChargeOfMtn1000000Rials, NULL);
					}
				}
				{
					Menu* normalChargeOfRightelMenu = NULL;
					if (!(normalChargeOfRightelMenu = menu_createSubMenu(normalChargeMenu, IDS_MENU2_CUSTOMER_RIGHTEL, NULL, NULL))) {
						goto cleanup;
					}
					{
						//menu_createSubMenu(normalChargeOfRightelMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_10000, menu_normalChargeOfRightel10000Rials, NULL);
						//menu_createSubMenu(normalChargeOfRightelMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_20000, menu_normalChargeOfRightel20000Rials, NULL);
						menu_createSubMenu(normalChargeOfRightelMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_50000, menu_normalChargeOfRightel50000Rials, NULL);
						menu_createSubMenu(normalChargeOfRightelMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_100000, menu_normalChargeOfRightel100000Rials, NULL);
						menu_createSubMenu(normalChargeOfRightelMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_200000, menu_normalChargeOfRightel200000Rials, NULL);
						menu_createSubMenu(normalChargeOfRightelMenu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_500000, menu_normalChargeOfRightel500000Rials, NULL);
					}
				}
				//=================================================================================================================
			}
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_PURCHASE_WITH_ID_INDEX] == MENU_STATUS_PURCHASE_WITH_ID_ACTIVE) {
		int stringId = -1;
		switch (projectOfPaymentService.type) {
		case ALGORITHM_TYPE_FOR_PAYMENT_SERVICE:
			stringId = IDS_MENU2_CUSTOMER_PAYMENT_SERVICE;
			break;
		default:
			stringId = IDS_MENU2_CUSTOMER_SALEWID;
			break;
		}
		menu_createSubMenu(customerMenu, stringId, menu_customer_purchaseWithId, NULL);
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	if (terminalConfig.menuStatus[MENU_PRIVILEGE_OF_FUEL_INDEX] == MENU_STATUS_FUEL_ACTIVE) {
		Menu* fuelMenu = (Menu*)NULL;
		if (!(fuelMenu = menu_createSubMenu(customerMenu, IDS_MENU2_CUSTOMER_OIL, NULL, NULL))) {
			goto cleanup;
		}
		{
			Menu* fuelTypeMenu;
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_GASOLINE, menu_customer_fuel_petrol, NULL);//benzin
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_WHITEOIL, menu_customer_fuel_kerosene, NULL);//nafte_sefid
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_FAMWHITEOIL, menu_customer_fuel_householdKerosene, NULL);//nafte_sefid_khanevar
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_FUELOIL, menu_customer_fuel_fuelOil, NULL);//naft_kooreh
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_GASOIL, menu_customer_fuel_gasOil, NULL);//naftgaz
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_LIQGAS, menu_customer_fuel_liquidGas, NULL);//gas_maye
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_FAMLIQGAS, menu_customer_fuel_householdLiquefiedPetroleumGas, NULL);//gas_maye_khanevar
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_NON_SUBSIDIZED_LIQUEFIED_GAS, menu_customer_fuel_nonSubsidizedLiquefiedGas, NULL);//IDS_NON_SUBSIDIZED_LIQUEFIED_GAS
			fuelTypeMenu = menu_createSubMenu(fuelMenu, IDS_AUTOMOBILE_LIQUID_GAS, menu_customer_fuel_automobileLiquidGas, NULL);//IDS_AUTOMATIVE_LIQUID_GAS	
		}
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	{
		int indexTitle = -6;
		int i = 0;
		int count = 5;
		int j = 0;

		Menu* charityMenu = NULL;

		for (i = 0; i < count; i++) {
			j = (count * i) * -1;
			if (*projectOfCharity[i].uName) {
				if (!(charityMenu = menu_createSubMenu(customerMenu, indexTitle - i, NULL, NULL))) {
					goto cleanup;
				}
				if (*projectOfCharity[i].c[0].uName) {
					menu_createSubMenu(charityMenu, i + (indexTitle - 5), menu_customer_purchaseCharity1, NULL);
					if (*projectOfCharity[i].c[1].uName) {
						menu_createSubMenu(charityMenu, j + (indexTitle - 6), menu_customer_purchaseCharity2, NULL);
						if (*projectOfCharity[i].c[2].uName) {
							menu_createSubMenu(charityMenu, j + (indexTitle - 7), menu_customer_purchaseCharity3, NULL);
							if (*projectOfCharity[i].c[3].uName) {
								menu_createSubMenu(charityMenu, j + (indexTitle - 8), menu_customer_purchaseCharity4, NULL);
								if (*projectOfCharity[i].c[4].uName) {
									menu_createSubMenu(charityMenu, j + (indexTitle - 9), menu_customer_purchaseCharity5, NULL);
								}
							}
						}
					}
				}
			}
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
void merchant_Change_OilType(int ids) {
	switch (ids) {
	case IDS_GASOLINE://benzin
		g_Oil_Type = OILTYPE_GASOLINE;
		break;
	case IDS_WHITEOIL://nftsefid
		g_Oil_Type = OILTYPE_WHITEOIL;
		break;
	case IDS_FAMWHITEOIL://nftsefidkhanevar
		g_Oil_Type = OILTYPE_FAMWHITEOIL;
		break;
	case IDS_FUELOIL://nftkoore
		g_Oil_Type = OILTYPE_FUELOIL;
		break;
	case IDS_GASOIL://nftgas
		g_Oil_Type = OILTYPE_GASOIL;
		break;
	case IDS_LIQGAS://gasmaye
		g_Oil_Type = OILTYPE_LIQGAS;
		break;
	case IDS_FAMLIQGAS://gasmayekhanevar
		g_Oil_Type = OILTYPE_FAMLIQGAS;
		break;
	case IDS_NON_SUBSIDIZED_LIQUEFIED_GAS:
		g_Oil_Type = OIL_TYPE_NON_SUBSIDIZED_LIQUEFIED_GAS;
		break;
	case IDS_AUTOMOBILE_LIQUID_GAS: 
		g_Oil_Type = OIL_TYPE_AUTOMATIVE_LIQUID_GAS;
		break;

	default:
		g_Oil_Type = OILTYPE_UNKNOWN;
		break;
	}
}
//==================================================================================================
bool menu_QRForMonoDevices(void) {
	Menu* pMenu;

	pMenu = menu_createMenu(IDS_MENU_CUSTOMER_SALE_QR, NULL, NULL);
	{
		menu_createSubMenu(pMenu, IDS_MENU_CUSTOMER_SALE_QR_RECEIPT_GENERATE, menu_QR_Generate, NULL);
		menu_createSubMenu(pMenu, IDS_MENU_CUSTOMER_SALE_QR_INQUERY_LAST, menu_QR_Inquery_Last, NULL);
		menu_createSubMenu(pMenu, IDS_MENU_CUSTOMER_SALE_QR_INQUERY_10LAST, menu_QR_Inquery_10Last, NULL);
	}
	ui_ShowMenu(pMenu);
	menu_destroyMenu(pMenu);
	return true;
}
MenuFunction menu_QRFOrColorDevices(void) {
	MenuFunction ret = MF_EXIT;
GoBack:
	timer_start(&menuTimer);
	screen_clear();
	CLcdBgDrawImg(0, 0, "mnu_QR.jpg");

	while (!timer_isTimedOut(&menuTimer)) {
		char c = -1;
		if (!(c = keyboard_getKey())) {
			timer_createDelay(100);
			continue;
		}
		switch (c) {
		case KBD_KEY1:
			ret = menu_QR_Generate();
			if (ret == MF_EXIT)
				goto GoBack;
			break;
		case KBD_KEY2:
			ret = menu_QR_Inquery_Last();
			if (ret == MF_EXIT)
				goto GoBack;
			break;
		case KBD_KEY3:
			ret = menu_QR_Inquery_10Last();			
			if (ret == MF_EXIT)
				goto GoBack;
			break;

		case KBD_CANCEL:
			return ret;
		}
	}
	return ret;
}

//===============================================================================================
//added
MenuFunction menu_ChangeConnectionTypeModem_testUnit(void) {
	//backup_connectionType
	unsigned char connectionType;
	bool connectionShouldChange = true;


	connectionType = terminalConfig_getConnectionType();
	
	if (connectionType == CONNECTION_TYPE_HDLC) {
		connectionShouldChange = false;
	}

	if (connectionShouldChange == true) {
		merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_MODEM);
	}

	beh_ResetStatusBar();
    testUnit_purchase(true, false);


	if (connectionShouldChange == true) {
		terminalConfig_setConnectionType(connectionType);
	}

	terminalConfig_saveFile();
	return MF_EXIT_ALL;
}
MenuFunction menu_ChangeConnectionTypeLAN_testUnit(void)  {
	//backup_connectionType
	unsigned char connectionType;
	bool connectionShouldChange = true;

	connectionType = terminalConfig_getConnectionType();

	if (connectionType == CONNECTION_TYPE_LAN) {
		connectionShouldChange = false;
	}

	if (connectionShouldChange == true) {
		merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_LAN);
	}

	beh_ResetStatusBar();
	testUnit_purchase(true, false);

	if (connectionShouldChange == true) {
		terminalConfig_setConnectionType(connectionType);
	}

	terminalConfig_saveFile();
	return MF_EXIT_ALL;
}
MenuFunction menu_ChangeConnectionTypeGPRS_testUnit(void) {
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
		screen_showStringOnCenter(2, stringsResource_getStringContent(IDS_PLEASE_WAIT));
		m_ForceDisconnect = true;
		if (net_init() == -1) {
		    goto cleanup;
		}
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 3, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED1, IDS_MENU2_CONNECTION_TYPE_GPRS, IDS_CHANGE_CONNECTION_TYPE_SUCCEEDED2);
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
	return MF_EXIT_ALL;
}
MenuFunction menu_ChangeConnectionTypeWifi_testUnit(void) {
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
		merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_WIFI);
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
	return MF_EXIT_ALL;
}


MenuFunction menu2_Manager_connectionType_testUnit(void) {
	MenuFunction res = MF_EXIT_ALL;
	
	Menu* connectionTypeMenu = NULL;


	//===============================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	{
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			connectionTypeMenu->subMenuSelectedIndex = (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS_testUnit, NULL);
			{
				unsigned char sTermInfo[32] = { 0 };
				GetTermInfo(sTermInfo);
				if (sTermInfo[11] != 0) {
					menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_WIFI, menu_ChangeConnectionTypeWifi_testUnit, NULL);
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
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			connectionTypeMenu->subMenuSelectedIndex = 1;
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS_testUnit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR_GPRS:
	case DEVICE_MODEL_S80_MONO_GPRS:
	{
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				connectionTypeMenu->subMenuSelectedIndex = 1;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				connectionTypeMenu->subMenuSelectedIndex = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				connectionTypeMenu->subMenuSelectedIndex = 3;
			}

			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS_testUnit, NULL);
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem_testUnit, NULL);
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_LAN, menu_ChangeConnectionTypeLAN_testUnit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			connectionTypeMenu->subMenuSelectedIndex = (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem_testUnit, NULL);
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_LAN, menu_ChangeConnectionTypeLAN_testUnit, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	{
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			connectionTypeMenu->subMenuSelectedIndex = (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem_testUnit, NULL);
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS_testUnit, NULL);
		}
	}
	break;
	}
	//===============================================================================================
	res = ui_ShowMenu(connectionTypeMenu);
	menu_destroyMenu(connectionTypeMenu);
	return MF_EXIT;
}

MenuFunction menu_test(void) {
	bool bRes=true;
	if (terminal_checkIsThereAnyTransactionForSending()) {
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		communicationPort_usb_string_send("menu_terminalConfig_changeBusinessId() 1-3", "", "");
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

		return MF_EXIT;
	}
}
//===============================================================================================
void menu_QR() {
	switch (screen_isColor()) {
	case true:
		menu_QRFOrColorDevices();
		break;
	case false:
		menu_QRForMonoDevices();
		break;
	default:
		break;
	}
}
MenuFunction menu_QR_Generate(void) {
	cust_QR_Generate(false);
	return MF_EXIT;
}
MenuFunction menu_QR_Inquery_Last(void) {
	cust_QR_Inquiry_Last_10Last(1);
	return MF_EXIT;
}
MenuFunction menu_QR_Inquery_10Last(void) {
	cust_QR_Inquiry_Last_10Last(2);
	return MF_EXIT;
}
//=============================================================================================================
MenuFunction menu_customer_purchaseWithId(void) {
	customer_purchase(true, false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseParmiss(void) {
	cust_Purchase_Parmiss(false);
	return MF_EXIT_ALL;
}
MenuFunction menu_fuel_purchaseGas(void) {
	cust_GasPurchase(g_Oil_Type);
	return MF_EXIT_ALL;
}
MenuFunction menu_fuel_purchaseOil(void) {
	cust_OilPurchase(g_Oil_Type);
	return MF_EXIT_ALL;
}
MenuFunction menu_fuel_getBalanceOil(void) {
	customer_oil_getBalance(g_Oil_Type);
	return MF_EXIT_ALL;
}
MenuFunction menu_fuel_inquieryOil(void) {
	customer_oil_inquiery(g_Oil_Type);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseNormal(void) {
	customer_purchase(false, false);
	return MF_EXIT_ALL;
}

MenuFunction menu_customer_jahadKala_sharingWithMultiBusinessId(void) {
	MenuFunction menuFunction = MF_EXIT_ALL;
#ifdef DEBUG_LEVEL_ON_CUSTOMER
	communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() customer_magneticCard_track2: ", customer_magneticCard_track2, "");
	communicationPort_usb_int_sendAsDecimal("menu_customer_jahadKala_sharingWithMultiBusinessId() strlen(terminalConfig.sharings[0].uName): ", strlen(terminalConfig.sharings[0].uName), "");
	communicationPort_usb_int_sendAsDecimal("menu_customer_jahadKala_sharingWithMultiBusinessId() strlen(terminalConfig.sharings[1].uName): ", strlen(terminalConfig.sharings[1].uName), "");
	communicationPort_usb_int_sendAsDecimal("menu_customer_jahadKala_sharingWithMultiBusinessId() strlen(terminalConfig.sharings[2].uName): ", strlen(terminalConfig.sharings[2].uName), "");
	communicationPort_usb_int_sendAsDecimal("menu_customer_jahadKala_sharingWithMultiBusinessId() strlen(terminalConfig.sharings[3].uName): ", strlen(terminalConfig.sharings[3].uName), "");
	communicationPort_usb_int_sendAsDecimal("menu_customer_jahadKala_sharingWithMultiBusinessId() strlen(terminalConfig.sharings[4].uName): ", strlen(terminalConfig.sharings[4].uName), "");
#endif

	if (strlen(customer_magneticCard_track2) == 0) {
		magneticCardReader_reset();
		ui_ShowSwipeMagnet();
		if (!magneticCardReader_read(customer_magneticCard_track2)) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
			communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 1", "", "");
#endif
			return menuFunction;
		}
	}
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
	communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 2", "", "");
#endif
	if (project_jahadKala_isThisCardTrack2(customer_magneticCard_track2) == false) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
		communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 3", "", "");
#endif
		if (strlen(terminalConfig.sharings[0].uName) != 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
			communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 4", "", "");
#endif
			menuFunction = menu_customer_doNormalSharing1();
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
			communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 5", "", "");
#endif
			return menuFunction;
		}
	}
	else {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
		communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 6", "", "");
#endif
		if (strcmp(project_jahadKala_getTerminalId(customer_magneticCard_track2), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_0)) == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
			communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 7", "", "");
#endif
			if (strlen(terminalConfig.sharings[1].uName) != 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
				communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 8", "", "");
#endif
				menuFunction = menu_customer_doNormalSharing2();
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
				communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 9", "", "");
#endif
				return menuFunction;
			}
		}
		if (strcmp(project_jahadKala_getTerminalId(customer_magneticCard_track2), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_1)) == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
			communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 10", "", "");
#endif
			if (strlen(terminalConfig.sharings[2].uName) != 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
				communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 11", "", "");
#endif
				menuFunction = menu_customer_doNormalSharing3();
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
				communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 12", "", "");
#endif
				return menuFunction;
			}
		}
		if (strcmp(project_jahadKala_getTerminalId(customer_magneticCard_track2), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_2)) == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
			communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 13", "", "");
#endif
			if (strlen(terminalConfig.sharings[3].uName) != 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
				communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 14", "", "");
#endif
				menuFunction = menu_customer_doNormalSharing4();
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
				communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 15", "", "");
#endif
				return menuFunction  ;
			}
		}
		if (strcmp(project_jahadKala_getTerminalId(customer_magneticCard_track2), terminalConfig_getSubTerminalId(BUSINESS_ID_INDEX_OF_SUB_3)) == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
			communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 16", "", "");
#endif
			if (strlen(terminalConfig.sharings[4].uName) != 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
				communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 17", "", "");
#endif
				menuFunction = menu_customer_doNormalSharing5();
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
				communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 18", "", "");
#endif
				return menuFunction;
			}
		}
	}

#ifdef DEBUG_LEVEL_ON_CUSTOMER 
	communicationPort_usb_string_send("menu_customer_jahadKala_sharingWithMultiBusinessId() 19", "", "");
#endif
	return menuFunction;
}


MenuFunction menu_customer_kishLoverFirstMarket_inquieryForRegistering(void) {
	customer_kishLoverFirstMarket_registerCard(false, false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_kishLoverFirstMarket_purchase(void) {
	customer_kishLoverFirstMarket_purchase(false, false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_kishLoverSecondMarket_purchase(void) {
	customer_kishLoverSecondMarket_purchase(false, false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseSubsidy(void) {
	customer_subsidy_purchase(false, false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseTermeCard(void) {
	customer_termeCard_purchase(false, false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_getBalanceTermeCard(void) {
	customer_termeCard_getBalance();
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_purchaseFuel(void) {
	customer_fuel_purchase(false, false);
	return MF_EXIT_ALL;
}

MenuFunction menu_customer_purchaseFuelTryAgain(void) {
	customer_fuel_tryPurchaseAgain(false, false);
	return MF_EXIT_ALL;
}

MenuFunction menu_customer_purchaseForNoorInstitue(void) {
	customer_noorInstitue_purchase(false, false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNoorInstituteTashim1(void) {
	_discountIndex = 1;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	menu_customer_purchaseForNoorInstitue();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNoorInstituteTashim2(void) {
	_discountIndex = 2;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	menu_customer_purchaseForNoorInstitue();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNoorInstituteTashim3(void) {
	_discountIndex = 3;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	menu_customer_purchaseForNoorInstitue();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNoorInstituteTashim4(void) {
	_discountIndex = 4;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	menu_customer_purchaseForNoorInstitue();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_doNoorInstituteTashim5(void) {
	_discountIndex = 5;
	_nOriginalAmount = 0;
	_nMerchantAmt = 0;
	menu_customer_purchaseForNoorInstitue();
	_discountIndex = 0;
	return MF_EXIT_ALL;
}
































MenuFunction menu_customer_quickPurchaseNormal() {
	if (terminal_hasBusinessId() == false) {
		ui_showTerminalHasNoConfig();
		return MF_EXIT;
	}
	else {
		if (terminal_isSuccessfulSendingRemainTransaction() == false) {
			return MF_EXIT;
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
					if ((projectOfNoorInstitute.status == ALGORITHM_TYPE_IS_EXIST && projectOfNoorInstitute.type == 3)) {
						if (*terminalConfig.sharings[0].uName) {
							menu_customer_doNoorInstituteTashim1();
							if (*terminalConfig.sharings[1].uName) {
								menu_customer_doNoorInstituteTashim2();
								if (*terminalConfig.sharings[2].uName) {
									menu_customer_doNoorInstituteTashim3();
									if (*terminalConfig.sharings[3].uName) {
										menu_customer_doNoorInstituteTashim4();
										if (*terminalConfig.sharings[4].uName) {
											menu_customer_doNoorInstituteTashim5();
										}
									}
								}
							}
						}
						return MF_EXIT;
					}
					else {
						//magneticCardReader_reset();
						//ui_ShowSwipeMagnet();
						//if (!magneticCardReader_read(customer_magneticCard_track2)) {
						//	return MF_EXIT;
						//}
						//return menu_customer_purchaseNormal();
						return menu_customer_purchaseNormal();
					}
				}

#endif

			}
		}
	}
	return MF_EXIT;
}
MenuFunction menu_customer_getBalance(void) {
	customer_account_getBalance();
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_payBill(void) {
	customer_bill_pay(false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_isaco_purchase(void) {
	cust_isacoFinancial(false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_isaco_getLastPurchaseTransaction(void) {
	cust_isaco_getLastPurchaseTransaction(false);
	return MF_EXIT_ALL;
}
MenuFunction menu_customer_isaco_getPurchaseInquiery(void) {
	cust_isaco_getPurchaseInquiery(false);
	return MF_EXIT_ALL;
}
MenuFunction menu_TerminalSettingHostIP(void) {
	merchant_ChangeHostIP();
	return MF_EXIT;
}
MenuFunction menu_TerminalSettingHostPort(void) {
	merchant_ChangeHostPort();
	return MF_EXIT;
}
MenuFunction menu_TerminalSettingBoarcastIP(void) {
	merchant_ChangeBroadcastIpAddress();
	return MF_EXIT;
}
MenuFunction menu_TerminalSettingSubnetMaskIP(void) {
	merchant_ChangeSubNetworkMask();
	return MF_EXIT;
}
MenuFunction menu_TerminalSettingLocalIP(void) {
	merchant_ChangeLocalIP();
	return MF_EXIT;
}
MenuFunction menu_TerminalSettingWifiIP(void) {
	merchant_ChangeWifiIP();
	return MF_EXIT;
}
MenuFunction menu_TerminalSettingWifiMask(void) {
	merchant_ChangeWifiMask();
	return MF_EXIT;
}
MenuFunction menu_TerminalSettingWifiGat(void) {
    merchant_ChangeWifiGat();
    return MF_EXIT;
}
MenuFunction menu_TerminalSecondaryReceipt(void) {
    merchant_PrintSecondaryReceipt();
    return MF_EXIT;
}
MenuFunction menu_TerminalShowInfo(void) {
	merchant_ShowTerminalInfo();
	return MF_EXIT;
}
bool menu_CheckTerminalPassword(int nField) {
	char szPassword[5] = { 0 };
	memset(szPassword, 0, sizeof(szPassword));

	if (nField == -1) {
		nField = IDS_MENU_TERMINAL;
	}

	if (ui_GetTerminalPin(szPassword, nField)) {
		if (atol(szPassword) == terminalConfig.merchantPassword) {
			return true;
		} else {
			ui_ShowInvalidPin();
		}
	} else {
		return false;
	}
	return false;
}
bool getTerminalPassword() {
	return menu_CheckTerminalPassword(IDS_MENU_TERMINAL);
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
		ReadSN((unsigned char *)serialNumber);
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
	char enteredPassword[4 + 1];
	memset(enteredPassword, 0, sizeof(enteredPassword));

	if (atoi(nField) == -1) {
		sprintf(nField, "%d", IDS_MENU2_SUPPORTER);
	}
	if (ui_GetManagerPin(enteredPassword, atoi(nField))) {
		if (strcmp(enteredPassword, "1356") == 0) {	//if (atol(enteredPassword) == 1356) {
			return true;
		}
		if (strcmp(enteredPassword, testUnitPassword) == 0) {	
			strcpy(nField, enteredPassword);
			return true;
		}
		else {
			ui_ShowInvalidPin();
		}
	}
	else {
		return false;
	}
	return false;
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
	ReadSN((uchar*)sn);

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
	ReadSN((uchar*)sn);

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
	char debugPassword[] = "54321";
#endif
	char enteredPasswordByUser[5 + 1];
	memset(enteredPasswordByUser, 0, sizeof(enteredPasswordByUser));

	char dynamicPassword[5 + 1] = { 0 };
	char developUnitPass[5 + 1] = { 0 };
	char testUnitPass[5 + 1] = { 0 };
	char develpmentUnitPass[5 + 1] = { 0 };
	char testingUnitPassword[5 + 1] = { 0 };
	memset(g_testUnitPassword, 0, sizeof(testUnitPassword));

	getDynamicPassword(dynamicPassword);
	getDevelopePassword(develpmentUnitPass);
	getTestingUnitPassword(testingUnitPassword);



	if (nField == -1) {
		nField = IDS_MENU2_SUPPORTER;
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
			char stringOfCurrentGregorianDateTimeString[20 + 1];

			DateTime currentPersianDateTime;
			char stringOfCurrentPersianDateTimeString[20 + 1];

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
	return menu_CheckManagerDynamicPassword(IDS_MENU2_MANAGER);
}

bool menu_CheckManagerPrivatePassword(void) {
	char szPassword[5] = { 0 };

	memset(szPassword, 0, sizeof(szPassword));

	if (ui_GetPrivatePin(szPassword)) {
		if (atol(szPassword) == 3201) {
			return true;
		}
		else {
			uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MENU_MERCHANT_PASSWORD_FAILD);
			return false;
		}
	}
	else {
		return false;
	}
}
bool menu_checkManagerSecretPassword(void) {
	char secretPassword[4+1] = { 0 };

	memset(secretPassword, 0, sizeof(secretPassword));

	if (ui_GetPrivatePin(secretPassword)) {
		if (strcmp(secretPassword, "1367") == 0) {
			return true;
		}
		else {
			uiShowDialog(DIALOG_SHOW_SLEEP, 1, IDS_MENU_MERCHANT_PASSWORD_FAILD);
			return false;
		}
	}
	else {
		return false;
	}
}
//==================================================================================================
MenuFunction menu2_InjectKey() {
	Smrt_GetdPinBlk();
    return MF_EXIT;
}

MenuFunction menu_merchantPassword_change(void) {
	merchant_ChangePass(1);
	screen_clear();
    return MF_EXIT;
}
MenuFunction menu2_Change_Pass_Manager() {
	merchant_ChangePass(2);
	return MF_EXIT;
}
MenuFunction menu2_Reset_Pass(void) {
	merchant_ResetPass(1);
	return MF_EXIT;
}
//==================================================================================================
MenuFunction menu_customer_normalCharge(Operator topupType, char* inputAmount) {
	unsigned long amount;
	common_ConvertString2Amount(inputAmount, &amount);
	switch (customer_normalCharge(topupType, amount)) {
	case CUSTOMER_NOK:
		return MF_EXIT_ALL;
	case CUSTOMER_OK:
	case CUSTOMER_FAIL:
		return MF_EXIT_ALL;
	default:
		return MF_EXIT_ALL;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------
MenuFunction menu_normalChargeOfMci1000000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MCI, "1000000");
}
MenuFunction menu_normalChargeOfMci500000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "500000");
}
MenuFunction menu_normalChargeOfMci200000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "200000");
}
MenuFunction menu_normalChargeOfMci100000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "100000");
}
MenuFunction menu_normalChargeOfMci50000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "50000");
}
MenuFunction menu_normalChargeOfMci20000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "20000");
}
MenuFunction menu_normalChargeOfMci10000Rials(void) {
    return menu_customer_normalCharge(OPERATOR_MCI, "10000");
}
//---------------------------------------------------------------------------------------------------------------------------------
MenuFunction menu_normalChargeOfMtn1000000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "1000000");
}
MenuFunction menu_normalChargeOfMtn500000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "500000");
}
MenuFunction menu_normalChargeOfMtn200000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "200000");
}
MenuFunction menu_normalChargeOfMtn100000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "100000");
}
MenuFunction menu_normalChargeOfMtn50000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "50000");
}
MenuFunction menu_normalChargeOfMtn20000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "20000");
}
MenuFunction menu_normalChargeOfMtn10000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_MTN, "10000");
}
//---------------------------------------------------------------------------------------------------------------------------------
MenuFunction menu_normalChargeOfRightel500000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "500000");
}
MenuFunction menu_normalChargeOfRightel200000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "200000");
}
MenuFunction menu_normalChargeOfRightel100000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "100000");
}
MenuFunction menu_normalChargeOfRightel50000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "50000");
}
MenuFunction menu_normalChargeOfRightel20000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "20000");
}
MenuFunction menu_normalChargeOfRightel10000Rials(void) {
	return menu_customer_normalCharge(OPERATOR_RTL, "10000");
}
//--------------------------------------------------------------------------------------------------


MenuFunction menu_ShowCustomer_DirectCharge_Normal_Mci(void) {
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
		menu = menu_createMenu(IDS_MENU_CUSTOMER_MOBILE_TOPUP_MCI, NULL, NULL);
		if (menu == NULL)
		return;
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_50000, menu_directChargeOfMci50000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_100000, menu_directChargeOfMci100000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_200000, menu_directChargeOfMci200000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_500000, menu_directChargeOfMci500000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_1000000, menu_directChargeOfMci1000000Rials, NULL);
		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MF_EXIT_ALL;
}
MenuFunction menu_ShowCustomer_DirectCharge_Normal_Mtn(void) {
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
		menu = menu_createMenu(IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL, NULL, NULL);
		if (menu == NULL)
			return;
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_10000, menu_directChargeOfMtn10000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_20000, menu_directChargeOfMtn20000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_50000, menu_directChargeOfMtn50000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_100000, menu_directChargeOfMtn100000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_200000, menu_directChargeOfMtn200000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_500000, menu_directChargeOfMtn500000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_1000000, menu_directChargeOfMtn1000000Rials, NULL);
		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MF_EXIT_ALL;
}
MenuFunction menu_ShowCustomer_DirectCharge_Normal_Rtl(void) {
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
		menu = menu_createMenu(IDS_MENU_CUSTOMER_MOBILE_TOPUP_RIGHTEL, NULL, NULL);
		if (menu == NULL)
			return;
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_10000, menu_directChargeOfRightel10000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_20000, menu_directChargeOfRightel20000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_50000, menu_directChargeOfRightel50000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_100000, menu_directChargeOfRightel100000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_200000, menu_directChargeOfRightel200000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_500000, menu_directChargeOfRightel500000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_1000000, menu_directChargeOfRightel1000000Rials, NULL);

		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MF_EXIT_ALL;
}
MenuFunction menu_ShowCustomer_DirectCharge_Wonderful(void) {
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
		menu = menu_createMenu(IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL, NULL, NULL);
		if (menu == NULL)
			return;

		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_50000, menu_directChargeOfMtn50000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_100000, menu_directChargeOfMtn100000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_200000, menu_directChargeOfMtn200000Rials, NULL);

		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MF_EXIT_ALL;
}
MenuFunction menu_ShowCustomer_DirectCharge_Sensational(void) {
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
		menu = menu_createMenu(IDS_MENU_CUSTOMER_MOBILE_TOPUP_RIGHTEL, NULL, NULL);
		if (menu == NULL)
			return;

		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_20000, menu_directChargeOfRightel20000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_50000, menu_directChargeOfRightel50000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_100000, menu_directChargeOfRightel100000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_200000, menu_directChargeOfRightel200000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_500000, menu_directChargeOfRightel500000Rials, NULL);
		menu_createSubMenu(menu, IDS_MENU_CUSTOMER_MOBILE_TOPUP_IRANCELL_1000000, menu_directChargeOfRightel1000000Rials, NULL);

		ui_ShowMenu(menu);
		menu_destroyMenu(menu);
	}
	else {
		keyboard_isPressedCancleKey();
	}
	return MF_EXIT_ALL;
}
MenuFunction menu_ShowCustomer_DirectCharge_Normal(void) {
	g_OperatorType = OPERATOR_MTN;
	strcat(g_DirectChargeMobileNo, "n");
	switch (customer_directCharge(TOPUP_TYPE_NORMAL, g_DirectChargeAmount, g_DirectChargeMobileNo, g_OperatorType)) {
	case CUSTOMER_NOK:
		return MF_EXIT_ALL;
	case CUSTOMER_OK:
	case CUSTOMER_FAIL:
		return MF_EXIT_ALL;
	default:
		return MF_EXIT_ALL;
	}
}

MenuFunction menu_ShowCustomer_DirectCharge_Type(char * i_Amount) {
	memset(g_DirectChargeAmount, 0, sizeof(g_DirectChargeAmount));
	strncpy(g_DirectChargeAmount, i_Amount, strlen(i_Amount) + 1);
	strcat(g_DirectChargeMobileNo, "n");
	communicationPort_usb_int_sendAsDecimal("g_TopUptype", g_TopUptype, "");
	switch (customer_directCharge(g_TopUptype, g_DirectChargeAmount, g_DirectChargeMobileNo, g_OperatorType)) {
	case CUSTOMER_NOK:
		return MF_EXIT_ALL;
	case CUSTOMER_OK:
	case CUSTOMER_FAIL:
		return MF_EXIT_ALL;
	default:
		return MF_EXIT_ALL;
	}
}
//MenuFunction menu_ShowCustomer_DirectCharge_Type(char * i_Amount) {
//	TopupType type = TOPUP_TYPE_NORMAL;
//	MenuFunction res = MF_EXIT;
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
//		directChargeMenu = menu_createMenu(IDS_DIRECT_CHARGE_TYPE, NULL, NULL);
//		{
//			if (g_OperatorType == OPERATOR_MCI) {
//				menu_createSubMenu(directChargeMenu, IDS_CHARGE_DIRECT_NORMAL, menu_ShowCustomer_DirectCharge_Normal, NULL);
//			}
//			if (g_OperatorType == OPERATOR_MTN) {
//				menu_createSubMenu(directChargeMenu, IDS_CHARGE_DIRECT_NORMAL, menu_ShowCustomer_DirectCharge_Normal, NULL);
//				menu_createSubMenu(directChargeMenu, IDS_CHARGE_DIRECT_WONDERFUL, menu_ShowCustomer_DirectCharge_Wonderful, NULL);
//			}
//			if (g_OperatorType == OPERATOR_RTL) {
//				menu_createSubMenu(directChargeMenu, IDS_CHARGE_DIRECT_NORMAL, menu_ShowCustomer_DirectCharge_Normal, NULL);
//				menu_createSubMenu(directChargeMenu, IDS_CHARGE_DIRECT_SENSATIONAL, menu_ShowCustomer_DirectCharge_Sensational, NULL);
//			}
//		}
//
//		ui_ShowMenu(directChargeMenu);
//		menu_destroyMenu(directChargeMenu);
//	}
//	else {
//		keyboard_isPressedCancleKey();
//	}
//	return MF_EXIT_ALL;
//}

MenuFunction  menu_directChargeOfMci1000000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("1000000");
	return MF_EXIT_ALL;
}
MenuFunction  menu_directChargeOfMci500000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("500000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfMci200000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("200000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfMci100000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("100000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfMci50000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("50000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfMci20000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("20000");
	return MF_EXIT_ALL;	
}
MenuFunction menu_directChargeOfMci10000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("10000");
	return MF_EXIT_ALL;
}
//==================================================================================================
MenuFunction  menu_directChargeOfMtn1000000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("1000000");
	return MF_EXIT_ALL;
}
MenuFunction  menu_directChargeOfMtn500000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("500000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfMtn200000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("200000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfMtn100000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("100000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfMtn50000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("50000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfMtn20000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("20000");
	return MF_EXIT_ALL;	
}
MenuFunction menu_directChargeOfMtn10000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("10000");
	return MF_EXIT_ALL;
}
//==================================================================================================
MenuFunction  menu_directChargeOfRightel1000000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("1000000");
	return MF_EXIT_ALL;
}
MenuFunction  menu_directChargeOfRightel500000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("500000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfRightel200000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("200000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfRightel100000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("100000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfRightel50000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("50000");
	return MF_EXIT_ALL;
}
MenuFunction menu_directChargeOfRightel20000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("20000");
	return MF_EXIT_ALL;	
}
MenuFunction menu_directChargeOfRightel10000Rials(void) {
	menu_ShowCustomer_DirectCharge_Type("10000");
	return MF_EXIT_ALL;
}
//==================================================================================================
void merchant_ChangeRecieptSign(void) {
	if (ui_ChangeReceiptSign()) {
		terminalConfig_saveFile();
    }
}
MenuFunction menu_Merchant_Format(void) {
    merchant_Format();
    return MF_EXIT;
}
MenuFunction menu_TerminalSecondaryReceiptwithfactor(void) {
	merchant_ShowTransactionByFactorNumber();
	return MF_EXIT;
}
//==================================================================================================
//MenuFunction menu_Merchant_ChangePassword(void) {
//    merchant_ChangePassword();
//    return MF_EXIT;
//}
MenuFunction menu_Manager_ChangePassword(void) {
    merchant_ChangeManagerPassword();
    return MF_EXIT;
}
MenuFunction menu_TerminalReceiptwithDate(void) {
	terminal_showTransactionbyDate();
    return MF_EXIT;
}
//MenuFunction menu_TerminalRefound(void){
//    merchant_Refound();
//    return MF_EXIT;
//}
static MenuFunction menu_NotImplemented(void) {
	ui_ShowNotImplemented();
	return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Name(void) {
	merchant_ChangeMerchantName();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Address(void) {
	merchant_ChangeMerchantAddress();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Tel(void) {
	terminal_changeMerchantTel();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Zip(void) {
	terminal_changeMerchantZip();
    return MF_EXIT;
}

MenuFunction menu_shift_ShiftStatus(void) {
	if (ui_SelectShiftStatus()) {
		terminalConfig_saveFile();
	}
	return MF_EXIT;
}
MenuFunction menu_shift_changeShift(void) {
	merchant_ChangeShift();
	return MF_EXIT;
}
MenuFunction menu_shift_resetCurrentShift(void) {
	merchant_ResetCurrentShiftReport();
	return MF_EXIT;
}
MenuFunction menu2_Manager_Terminal_MerchantNo(void) {
	terminal_changeMerchantNumber();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Terminal_VouchMerchantNo(void) {
	terminal_changeMerchantNumber();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Terminal_VoucherNo(void) {
	merchant_ChangeVoucherNumber();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Terminal_TerminalNo(void) {
	merchant_ChangeTerminalNumber();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Connection_APN(void) {
	if (terminalConfig_getConnectionType() != CONNECTION_TYPE_GPRS) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_MENU2_PLS_CHANGE_CONNTYPE_TOGPRS_1, IDS_MENU2_PLS_CHANGE_CONNTYPE_TOGPRS_2);
		return MF_EXIT;
	}
	menu_apn_setApn();
	//terminal_changeConnectionAPN();
	return MF_EXIT;
}
MenuFunction menu2_Manager_Connection_LocalPort(void) {
	merchant_ChangeConnectionLocalPort();
    return MF_EXIT;
}

MenuFunction menu_transaction_getReportByNumber(void) {
	terminal_showTransactionsbyNumber();
    return MF_EXIT;
}

MenuFunction menu_transaction_getReportByDateTime(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	//terminal_showTransactionbyDate();
	MenuFunction res = MF_EXIT;
	Menu* reportsByDateTimeMenu;




	if (!ui_getMerchantIdAndTerminalIdFromUser(reportTerminalID, reportMerchantID, 0x00)) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		return res;
	}



	{
		char sDate[10 + 1] = { 0 };
		char eDate[10 + 1] = { 0 };
		char sTime[5 + 1] = { 0 };
		char eTime[5 + 1] = { 0 };

	GettingDateTime:
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		//============================================================================================================
		if (!ui_GetShamsiDate(&reportStartDate, IDS_NULL, IDS_MERCHANT_REPORTSARTDATE)) {
			return res;
		}
		if (!ui_GetShamsiTime(&reportStartTime, IDS_NULL, IDS_MERCHANT_REPORTSARTTIME)) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return res;
		}
		//============================================================================================================
		if (!ui_GetShamsiDate(&reportEndDate, IDS_NULL, IDS_MERCHANT_REPORTENDDATE)) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return res;
		}
		if (!ui_GetShamsiTime(&reportEndTime, IDS_NULL, IDS_MERCHANT_REPORTENDTIME)) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			return res;
		}
		//============================================================================================================

		////Check Date Orders
		{
			dateTime_convertDateToString(&reportStartDate, sDate);
			dateTime_convertDateToString(&reportEndDate, eDate);

			if (strcmp(sDate, eDate) > 0) {//check for date
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_UI_WRONG_TIMEPERIOD, IDS_PPP_ERR_HOST_UNREACHABLE2);
				goto GettingDateTime;
			}
		}


		////Check Time Orders
		{
			dateTime_convertTimeToString(&reportStartTime, sTime);
			dateTime_convertTimeToString(&reportEndTime, eTime);

			if ((strcmp(sDate, eDate) == 0) && (strcmp(sTime, eTime) > 0)) {
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_UI_WRONG_TIMEPERIOD, IDS_PPP_ERR_HOST_UNREACHABLE2);
				goto GettingDateTime;
			}

		}

	}
	
	reportsByDateTimeMenu = menu_createMenu(IDS_MENU2_MERCHANT_REPORTS_BYDATE_ANDTIME, NULL, NULL);
	{
		menu_createSubMenu(reportsByDateTimeMenu, IDS_MENU2_MERCHANT_REPORTS_BYDATE_ANDTIME_REPORTS, menu2_Manager_Merchant_Show_DateTimeReport, NULL);
		menu_createSubMenu(reportsByDateTimeMenu, IDS_MERCHANT_REPORTTOTALLY, menu2_Manager_Merchant_Report_Totally, NULL);
		menu_createSubMenu(reportsByDateTimeMenu, IDS_MENU2_MERCHANT_REPORTS_COLUMN, menu2_Manager_Merchant_Report_Column, NULL);
		menu_createSubMenu(reportsByDateTimeMenu, IDS_MENU2_MERCHANT_REPORTS_COLUMN_REF, menu2_Manager_Merchant_Report_Column_ref, NULL);
	}

	res = ui_ShowMenu(reportsByDateTimeMenu);
	menu_destroyMenu(reportsByDateTimeMenu);
	return res;

	//return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Report_Totally(void) {
	terminal_showTransactionTotally();
    return MF_EXIT;
}
MenuFunction menu_transaction_deleteTransactionsTotally(void) {
	terminal_shifts_resetShiftsReports(true);
	return MF_EXIT;
}

MenuFunction menu_transaction_getReportTotally(void) {
	terminal_showTransactionsAll(false);
	return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Show_DateTimeReport(void) { //menu2_Manager_Merchant_Report_ByDateTime 
	terminal_showDateTimeTransaction();
    return MF_EXIT;
}		
MenuFunction menu_transaction_getReportTotallyDay(void) {
	terminal_showTransactionTotally_CurrentDate();
	return MF_EXIT;
}
MenuFunction menu_transaction_getReportByTraceNumber(void) {
	terminal_showTransactionbyTrace();
    return MF_EXIT;
}
MenuFunction menu_transaction_getReportByReferenceNumber(void) {
	terminal_showTransactionbyReference();
    return MF_EXIT;
}

MenuFunction menu_transaction_getReportLastTransaction(void) {
	terminal_showTransactionLast();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Report_Column(void) {
	merchant_ShowTransactionColumn(0x00);
    return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Report_Column_ref(void) {
	merchant_ShowTransactionColumn(0x01);
    return MF_EXIT;
}
MenuFunction menu2_Manager_Merchant_Transactions(void) {
	ui_ShowNotImplemented();
    return MF_EXIT;
}
MenuFunction menu2_Manager_Connection_SSL(void) {
	merchant_ChangeConnectionSSL();
    return MF_EXIT;
}

MenuFunction menu_keyboard_soundStatus(void) {
	merchant_ChangeKeyboardBeep();
    return MF_EXIT;
}
MenuFunction menu2_TwoLine_On_Off(void) {
	merchant_ChangeTwoLine();
    return MF_EXIT;
}
MenuFunction menu2_Reciept_Sign_4Lines(void) {
	merchant_ChangeReceiptSignLines(IDS_MENU2_RECEIPT_SIGN_4LINE);
    return MF_EXIT;
}
MenuFunction menu2_Reciept_Sign_8Lines(void) {
	merchant_ChangeReceiptSignLines(IDS_MENU2_RECEIPT_SIGN_8LINE);
    return MF_EXIT;
}
MenuFunction menu2_Reciept_Sign_12Lines(void) {
	merchant_ChangeReceiptSignLines(IDS_MENU2_RECEIPT_SIGN_12LINE);
    return MF_EXIT;
}
MenuFunction menu2_Reciept_Sign_Lines(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerReceiptSignLines;
	screen_clear();

	pManagerReceiptSignLines = menu_createMenu(IDS_MENU2_RECEIPT_SIGN_LINE, NULL, NULL);
	{
		if(terminalConfig.ReceiptSignLines == 4)
			pManagerReceiptSignLines->subMenuSelectedIndex = 1;
		else if(terminalConfig.ReceiptSignLines == 8)
			pManagerReceiptSignLines->subMenuSelectedIndex = 2;
		else if(terminalConfig.ReceiptSignLines == 12)
			pManagerReceiptSignLines->subMenuSelectedIndex = 3;
		menu_createSubMenu(pManagerReceiptSignLines, IDS_MENU2_RECEIPT_SIGN_4LINE, menu2_Reciept_Sign_4Lines, NULL);
		menu_createSubMenu(pManagerReceiptSignLines, IDS_MENU2_RECEIPT_SIGN_8LINE , menu2_Reciept_Sign_8Lines, NULL);
		menu_createSubMenu(pManagerReceiptSignLines, IDS_MENU2_RECEIPT_SIGN_12LINE , menu2_Reciept_Sign_12Lines, NULL);
	}
	res = ui_ShowMenu(pManagerReceiptSignLines);
	menu_destroyMenu(pManagerReceiptSignLines);
    return res;
}
MenuFunction menu2_Reciept_Sign_On_Off(void) {
	merchant_ChangeRecieptSign();
    return MF_EXIT;
}
MenuFunction menu2_Manager_ReceiptSign(void) {
	MenuFunction res = MF_EXIT_ALL;
	Menu* pManagerReceiptSign;
	screen_clear();

	pManagerReceiptSign = menu_createMenu(IDS_MENU2_RECEIPT_SIGN, NULL, NULL);
	{
		menu_createSubMenu(pManagerReceiptSign, IDS_MENU2_RECEIPT_SIGN, menu2_Reciept_Sign_On_Off, NULL);
		menu_createSubMenu(pManagerReceiptSign, IDS_MENU2_RECEIPT_SIGN_LINE , menu2_Reciept_Sign_Lines, NULL);
	}
	res = ui_ShowMenu(pManagerReceiptSign);
	menu_destroyMenu(pManagerReceiptSign);
    return res;
}
MenuFunction menu_energy_savingStatus(void) {
	terminal_changeSleep();
    return MF_EXIT;
}

MenuFunction menu_connection_autoChangeStatus(void) {
	terminal_autoChangeConnection();
    return MF_EXIT;
}

MenuFunction menu_shift_currentShiftNumberPrintStatus(void) {

	if (ui_ChangePrintCurrentShift())
		terminalConfig_saveFile();
	return MF_EXIT;
}
MenuFunction menu2_ShowTransaction_Sale(void) {
	merchant_ChangeShowTransaction(0);
    return MF_EXIT;
}
MenuFunction menu2_ShowTransaction_SalewID(void) {
	merchant_ChangeShowTransaction(4);
    return MF_EXIT;
}
MenuFunction menu2_ShowTransaction_Balance(void) {
	merchant_ChangeShowTransaction(1);
    return MF_EXIT;
}
MenuFunction menu2_ShowTransaction_Charge(void) {
	merchant_ChangeShowTransaction(3);
    return MF_EXIT;
}
MenuFunction menu2_ShowTransaction_BillPayment(void) {
	merchant_ChangeShowTransaction(2);
    return MF_EXIT;
}
MenuFunction menu2_Manager_ChooseActiveSIM(void) {
	merchant_ChangeActiveSIM();
    return MF_EXIT;
}
MenuFunction menu2_Connect2TMS(void) {
	terminal_connectToTms();
	return MF_EXIT;
}
MenuFunction menu_ChangeConnectionTypeModem(void) {
	merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_MODEM);
	return MF_EXIT;
}
MenuFunction menu_ChangeConnectionTypeModem_Shortkey(void) {
	merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_MODEM);
	return MF_EXIT_ALL;
}
MenuFunction menu_ChangeConnectionTypeGPRS(void) {
	merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_GPRS);
	RouteSetDefault(GPRS_ROUTE_NUM);
	beh_ResetStatusBar(); 
	return MF_EXIT;
}
MenuFunction menu_ChangeConnectionTypeGPRS_Shortkey(void) {
	merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_GPRS);
	RouteSetDefault(GPRS_ROUTE_NUM);
	beh_ResetStatusBar();
	return MF_EXIT_ALL;
}
MenuFunction menu_ChangeConnectionTypeLAN(void) {
	merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_LAN);
	return MF_EXIT;
}
MenuFunction menu_ChangeConnectionTypeLAN_Shortkey(void) {
	merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_LAN);
	return MF_EXIT_ALL;
}
MenuFunction menu_ChangeConnectionTypeWifi(void) {
	merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_WIFI);
	RouteSetDefault(WIFI_ROUTE_NUM);
	beh_ResetStatusBar(); 
	return MF_EXIT;
}
MenuFunction menu_ChangeConnectionTypeWifi_Shortkey(void) {
	merchant_ChangeConnectionType(IDS_MENU2_CONNECTION_TYPE_WIFI);
	RouteSetDefault(WIFI_ROUTE_NUM);
	beh_ResetStatusBar();
	return MF_EXIT_ALL;
}
MenuFunction menu_ChangeECR_ConnectionTypeLan(void) {
	merchant_ChangeECR_ConnectionType(IDS_MENU2_CONNECTION_TYPE_LAN);
	return MF_EXIT;
}
MenuFunction menu_ChangeECR_ConnectionTypeSerial_USB(void) {
	merchant_ChangeECR_ConnectionType(IDS_PRINT_SERIAL_USB);
	return MF_EXIT;
}
MenuFunction menu_ChangeECR_ConnectionTypeSerial_RS232(void) {
	merchant_ChangeECR_ConnectionType(IDS_PRINT_SERIAL_RS232);
	return MF_EXIT;
}
MenuFunction menu_ChangeECR_EXT_Device_Kiccc(void) {
	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_CALCULATOR_SHALL, IDS_BE_DISABLE);
		return MF_EXIT;
	}
	merchant_ChangeECR_EXT_Device(IDS_MENU2_DEVICE_TYPE_KICCC);
	return MF_EXIT;
}
MenuFunction menu_ChangeECR_EXT_Device_Pand(void) {
	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_CALCULATOR_SHALL, IDS_BE_DISABLE);
		return MF_EXIT;
	}
	merchant_ChangeECR_EXT_Device(IDS_MENU2_DEVICE_TYPE_PAND);
	return MF_EXIT;
}
MenuFunction menu_ChangeECR_EXT_Device_Saman(void) {
	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_CALCULATOR_SHALL, IDS_BE_DISABLE);
		return MF_EXIT;
	}
	merchant_ChangeECR_EXT_Device(IDS_MENU2_DEVICE_TYPE_SAMAN);
	return MF_EXIT;
}
MenuFunction menu_ChangeECR_EXT_Device_RAHAN(void) {
	if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		uiShowDialog(DIALOG_SHOW_ANY_KEY, 2, IDS_CALCULATOR_SHALL, IDS_BE_DISABLE);
		return MF_EXIT;
	}
	merchant_ChangeECR_EXT_Device(IDS_MENU2_DEVICE_TYPE_RAHAN);
	return MF_EXIT;
}
MenuFunction menu_ChangeECR_EXT_Device_CALC(void) {
	if (ui_ChangeClaculatorStatus()) {
		terminalConfig_saveFile();
	}

	//merchant_ChangeECR_EXT_Device(IDS_MENU2_DEVICE_TYPE_CALC);
	return MF_EXIT;
}
MenuFunction menu_terminalConfig_ChangeHdlcTel1(void) {
	terminal_terminalConfig_changeHdlcTel1();
	return MF_EXIT;
}
MenuFunction menu_ChangeHdlcTel2(void) {
	terminal_terminalConfig_changeHdlcTel2();
	return MF_EXIT;
}
MenuFunction menu_ChangeHdlcNii(void) {
	merchant_ChangeHdlcNii();
	return MF_EXIT;
}
MenuFunction menu_ChangeHdlcTone(void) {
	merchant_ChangeHdlcTone();
	return MF_EXIT;
}
MenuFunction menu_ChangeLanHostIp(void) {
	merchant_ChangeLanHostIP();
	return MF_EXIT;
}
MenuFunction menu_ChangeLanPortNo(void) {
	merchant_ChangeLanPortNo();
	return MF_EXIT;
}
MenuFunction menu_ChangeLanLocalPortNo(void) {
	merchant_ChangeLanLocalPortNo();
	return MF_EXIT;
}
MenuFunction menu_ChangeLanDHCP(void) {
	merchant_ChangeLanDHCP();
	return MF_EXIT;
}
MenuFunction menu_wifi_searchNetworks(void) {
	merchant_WifiSearch();
    return MF_EXIT;
}

MenuFunction menu_wifi_turnOff(void) {
	merchant_WifiOff();
    return MF_EXIT;
}
MenuFunction menu2_WifiOn(void) {
	merchant_WifiOn();
    return MF_EXIT;
}
MenuFunction menu_ChangeWifiDHCP(void) {
	Menu* pMenu;

	merchant_ChangeWifiDHCP();
	if (terminalConfig.netSetting.wifi.dhcpFlag == STATIC_IP) {
		pMenu = menu_createMenu(IDS_MENU2_MANAGER_CONNECTION_LAN_DHCP, NULL, NULL);
		menu_createSubMenu(pMenu, IDS_MENU2_MANAGER_CONNECTION_LAN_HOSTIP, menu_TerminalSettingWifiIP, NULL);
		menu_createSubMenu(pMenu, IDS_MENU2_MANAGER_CONNECTION_LAN_SUBNETMASK, menu_TerminalSettingWifiMask, NULL);
		menu_createSubMenu(pMenu, IDS_MENU2_MANAGER_CONNECTION_LAN_GATEWAY, menu_TerminalSettingWifiGat, NULL);

		ui_ShowMenu(pMenu);
		menu_destroyMenu(pMenu);
	}

	//merchant_ChangeWifiDHCP();
	return MF_EXIT;
}
MenuFunction menu_ChangeLanLocalIp(void) {
	merchant_ChangeLanLocalIP();
	return MF_EXIT;
}
MenuFunction menu_ChangeLanDefaultGateway(void) {
	merchant_ChangeLanGateway();
	return MF_EXIT;
}
MenuFunction menu_ChangeLanSubnetMask(void) {
	merchant_ChangeLanSubnetMask();
	return MF_EXIT;
}
MenuFunction menu2_Merchant_Reset(void) {
	merchant_ResetAppAll();
	return MF_EXIT;
}
MenuFunction menu_merchant_setConfirmationTransactionStatus(void) {
	ui_changeConfirmationTransactionStatus();
	return MF_EXIT;
}
MenuFunction menu2_Connect2Management(void) {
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
	return MF_EXIT;
}
MenuFunction menu2_Get_Multi_Merchant(void) {
	if (terminalConfig_getSubLengthBusinessId() > 0) {
		ManagementCenter m = m_managementCenter;//V2.3.61
		terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID, false);
		m_managementCenter = m;//V2.3.61
		//m_managementCenter.updateStatus = false;//V2.3.61
		terminalConfig_saveFile();//V2.3.61

		//terminalConfig_saveFile();
	}
	return MF_EXIT;
}
int menu_terminalConfig_changeBusinessId(void) {
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	
	bool bRes = true;
	//bool res_ResetShift = false;
	unsigned char connectionType = 0;
	unsigned char newConnectionType = 0;

	//bool ret = false;
	int ret = false;
	char szMerchantID[BUSINESS_ID_MAXIMUM_MERCHANT_ID_LENGTH + 1] = { 0 };
	char szTerminalID[BUSINESS_ID_MAXIMUM_TERMINAL_ID_LENGTH + 1] = { 0 };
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
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "szMerchantID: %s", szMerchantID);
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "szMerchantID: %s", szTerminalID);
	//================================================================================================
	if (connectionType == CONNECTION_TYPE_HDLC) {
		int counter = 1;
		int ret = false;
		do {			
			ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true);
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
			if (ret == true) {
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
				break;
			}
			counter++;

		} while (counter < 1);
		if (ret == false) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			_netConnect2Management = 0;
			screen_clear();
			return MF_EXIT;
		}
	}
	else {
				ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "ret: %d", ret);
		if (!ret) {
			debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
			_netConnect2Management = 0;//danger
			screen_clear();
			return MF_EXIT;
		}
		//if (!(ret = terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_WITH_CHANGING_BUSINESS_ID, true))) {
		//	_netConnect2Management = 0;//danger
		//	screen_clear();
		//	return MF_EXIT;
		//}
	}
	//=============================================================================================================================
	if (ret == 0x02) {
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
		bUpdated = true;
	}
	debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "bUpdated: %d", bUpdated);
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
		project_sharing_saveFile();
	}
	{
		memset(projectOfCharity, 0, 5 * sizeof(projectOfCharity[0]));
		project_charity_saveFile();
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
		if (projectOfNoorInstitute.type == 3) {
			ManagementCenter m = m_managementCenter;//V2.3.61
			terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
			m_managementCenter = m;//V2.3.61
			//m_managementCenter.updateStatus = false;//V2.3.61
			terminalConfig_saveFile();//V2.3.61
			//terminalConfig.menuStatus[8] = MENU_STATUS_SHARING_DEACTIVE;
		}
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
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig_getMainTerminalId(): %s", outputString);
		//-------------------------------------------------------------------------------------------------------------------------------------------
		memset(outputString, 0, sizeof(outputString));
		terminalConfig_toStringChargeBusinessId(outputString);
		debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "terminalConfig_getChargeTerminalId(): %s", outputString);
		//-------------------------------------------------------------------------------------------------------------------------------------------
		if (terminalConfig_getSubLengthBusinessId() > 0) {
			int i;
			for (i = 0; i < terminalConfig_getTotalSubLengthBusinessId(); i++) {
				memset(outputString, 0, sizeof(outputString));
				terminalConfig_toStringSubBusinessId(outputString, i);
				debug_sendToPort(DEBUG_LEVEL_ON_TERMINAL_CHANGING_VALUE, __FILE__, __func__, __LINE__, NULL, "businessId.sub[%d]: %s", i, outputString);
			}
		}
		//-------------------------------------------------------------------------------------------------------------------------------------------
	}

	////TODO: Uncommnt or comment
	//screen_clear();
	return MF_EXIT;
}

MenuFunction menu2_GetTashims(void) {
	ManagementCenter m = m_managementCenter;//V2.3.61
	terminal_connectToManagement(TERMINAL_CONFIG_GET_CONFIG_SHARING, false);
	m_managementCenter = m;//V2.3.61
	//m_managementCenter.updateStatus = false;//V2.3.61
	terminalConfig_saveFile();//V2.3.61
	return MF_EXIT;
}
MenuFunction menu2_Connect2ManagementCode(void) {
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
	return MF_EXIT;
}
MenuFunction menu2_SetBaudrate(void) {
	if (ui_netSetting_hdlc_changeBaudrate())
		terminalConfig_saveFile();
		//terminal_saveManagement();
	return MF_EXIT;
}

MenuFunction menu_reciept_changeMerchantRecieptStatus(void) {	
	if (ui_changeAutoMerchantReceipt()) {
		terminalConfig_saveFile();
	}
    return MF_EXIT;
}


MenuFunction menu_reciept_changeCustomerRecieptStatus(void) {
	if (ui_changeCustomerReceipt()) {
		terminalConfig_saveFile();
	}
    return MF_EXIT;
}

MenuFunction menu_reciept_minumumAmountForPrint(void) {
	if (ui_changeMinimumAmountForPrint()) {
		terminalConfig_saveFile();
	}
    return MF_EXIT;
}

MenuFunction menu_showBatteryPercentage(void) {
	ui_showBatteryPercentage();
	return MF_EXIT;
}

MenuFunction menu_connectToTms(void) {
	tms_connect(true);
	return MF_EXIT;
}


MenuFunction menu_reciept_changeBillReceiptStatus(void) {
	if (ui_ChangeBillSecReceipte()) {
		terminalConfig_saveFile();
	}
    return MF_EXIT;
}

MenuFunction menu_reciept_changeRecieptPaperHighLight(void) {
	if (ui_ChangeRecieptPaperHighlight()) {
		terminalConfig_saveFile();
	}
	return MF_EXIT;
}
MenuFunction menu_turningBusiness_changeStatus(void) {
	if (ui_businessSetting_turningRatings_enable()) {
		terminalConfig_saveFile();
	}
	return MF_EXIT;
}

MenuFunction menu_fuelStationBusiness_changeStatus(void) {
	if (ui_businessSetting_fuelStation_enable()) {
		terminalConfig_saveFile();
	}
	return MF_EXIT;
}
MenuFunction menu_fuel_changeNozzleNumber(void) {
	//if (ui_businessSetting_fuelStation_enable()) {
	//	terminalConfig_saveFile();
	//}

	if (ui_Customer_fuel_getNozzleNumber() == true) {
		//terminalConfig_saveFile();
		project_fuel_saveFile();

	}
	

	return MF_EXIT;
}

MenuFunction menu_pinpad_getPinRemotelyStatus(void) {
	if (ui_ChangeGetPinRemotely()) {
		terminalConfig_saveFile();
	}
	return MF_EXIT;
}

MenuFunction menu_pinpad_swippingCardStatus(void) {
	if (ui_PinpadCardSwipe()) {
		terminalConfig_saveFile();
	}
	return MF_EXIT;
}

MenuFunction menu_pinpad_getSimultaneousPasswordStatus(void) {
	if (ui_PinpadSimulPassword()) {
		terminalConfig_saveFile();
	}
	return MF_EXIT;
}
MenuFunction menu_shift_deleteAllShifts(void) {
	terminal_shifts_resetShiftsReports(false);
    return MF_EXIT;
}

MenuFunction menu_shift_getReportByDate(void) {
	merchant_ShowShiftsbyDate();
    return MF_EXIT;
}

MenuFunction menu_shift_getReportByNumber(void) {
	merchant_ShowShiftsbyNumber(0, NULL, NULL);
    return MF_EXIT;
}
MenuFunction menu_ConnectionSettings(void) {
	MenuFunction res = MF_EXIT;
	Menu *pConnectionSettings;
	Menu *pConnectionSettingsTel;
	Menu *pConnectionSettingsLan;
	Menu *pConnectionSettingsWifi;
	Menu *pConnectionSettingsGprs;

	pConnectionSettings = menu_createMenu(IDS_MENU2_MANAGER_CONNECTION, NULL, NULL);

	switch (deviceModel) {
	case DEVICE_MODEL_S58_COLOR:
	case DEVICE_MODEL_S58_MONO:
	{
		{
			pConnectionSettingsTel = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_MODEM, NULL, NULL);
			{
				menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TEL_NUMBER1, menu_terminalConfig_ChangeHdlcTel1, NULL);
				menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TEL_NUMBER2, menu_ChangeHdlcTel2, NULL);
				menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TONE, menu_ChangeHdlcTone, NULL);
				menu_createSubMenu(pConnectionSettingsTel, IDS_CONNECT_TO_MANAGEMENT_CODE, menu2_Connect2ManagementCode, NULL);
				menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_SET_BAUDRATE, menu2_SetBaudrate, NULL);
			}
		}
		{
			pConnectionSettingsLan = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_GPRS, NULL, NULL);
			{
				menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_HOSTIP, menu_TerminalSettingHostIP, NULL);
				menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_HOSTPORT, menu_TerminalSettingHostPort, NULL);
				menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LOCALPORT, menu2_Manager_Connection_LocalPort, NULL);
				menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_APN, menu2_Manager_Connection_APN, NULL);
				menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_SSL, menu2_Manager_Connection_SSL, NULL);
			}
		}
	}
	break;
	case DEVICE_MODEL_D210_COLOR:
	{
		unsigned char sTermInfo[32] = { 0 };
		GetTermInfo(sTermInfo);
		if (sTermInfo[11] != 0) {
			pConnectionSettingsWifi = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_WIFI, NULL, NULL);
			menu_createSubMenu(pConnectionSettingsWifi, IDS_MENU2_MANAGER_CONNECTION_LAN_DHCP, menu_ChangeWifiDHCP, NULL);
		}
	}
	{
		pConnectionSettingsGprs = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_GPRS, NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_HOSTIP, menu_TerminalSettingHostIP, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_HOSTPORT, menu_TerminalSettingHostPort, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_LOCALPORT, menu2_Manager_Connection_LocalPort, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_APN, menu2_Manager_Connection_APN, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_SSL, menu2_Manager_Connection_SSL, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
		// pConnectionSettingsGprs = menu_CreateSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_GPRS, NULL, NULL);
	{
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_HOSTIP, menu_TerminalSettingHostIP, NULL);
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_HOSTPORT, menu_TerminalSettingHostPort, NULL);
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_LOCALPORT, menu2_Manager_Connection_LocalPort, NULL);
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_APN, menu2_Manager_Connection_APN, NULL);
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_SSL, menu2_Manager_Connection_SSL, NULL);
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		pConnectionSettingsGprs = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_GPRS, NULL, NULL); {
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_HOSTIP, menu_TerminalSettingHostIP, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_HOSTPORT, menu_TerminalSettingHostPort, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_LOCALPORT, menu2_Manager_Connection_LocalPort, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_APN, menu2_Manager_Connection_APN, NULL);
			menu_createSubMenu(pConnectionSettingsGprs, IDS_MENU2_MANAGER_CONNECTION_SSL, menu2_Manager_Connection_SSL, NULL);
		}
		pConnectionSettingsTel = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_MODEM, NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TEL_NUMBER1, menu_terminalConfig_ChangeHdlcTel1, NULL);
			menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TEL_NUMBER2, menu_ChangeHdlcTel2, NULL);
			menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TONE, menu_ChangeHdlcTone, NULL);
			menu_createSubMenu(pConnectionSettingsTel, IDS_CONNECT_TO_MANAGEMENT_CODE, menu2_Connect2ManagementCode, NULL);
			menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_SET_BAUDRATE, menu2_SetBaudrate, NULL);
		}
		pConnectionSettingsLan = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_LAN, NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_HOSTIP, menu_ChangeLanHostIp, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_PORTNO, menu_ChangeLanPortNo, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_DHCP, menu_ChangeLanDHCP, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_LOCALIP, menu_ChangeLanLocalIp, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_LOCALPORTNO, menu_ChangeLanLocalPortNo, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_GATEWAY, menu_ChangeLanDefaultGateway, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_SUBNETMASK, menu_ChangeLanSubnetMask, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_SSL, menu2_Manager_Connection_SSL, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
		pConnectionSettingsTel = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_MODEM, NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TEL_NUMBER1, menu_terminalConfig_ChangeHdlcTel1, NULL);
			menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TEL_NUMBER2, menu_ChangeHdlcTel2, NULL);
			menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_MANAGER_CONNECTION_HDLC_TONE, menu_ChangeHdlcTone, NULL);
			menu_createSubMenu(pConnectionSettingsTel, IDS_CONNECT_TO_MANAGEMENT_CODE, menu2_Connect2ManagementCode, NULL);
			menu_createSubMenu(pConnectionSettingsTel, IDS_MENU2_SET_BAUDRATE, menu2_SetBaudrate, NULL);
		}
		pConnectionSettingsLan = menu_createSubMenu(pConnectionSettings, IDS_MENU2_CONNECTION_TYPE_LAN, NULL, NULL);
		{
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_HOSTIP, menu_ChangeLanHostIp, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_PORTNO, menu_ChangeLanPortNo, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_DHCP, menu_ChangeLanDHCP, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_LOCALIP, menu_ChangeLanLocalIp, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_LOCALPORTNO, menu_ChangeLanLocalPortNo, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_GATEWAY, menu_ChangeLanDefaultGateway, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_LAN_SUBNETMASK, menu_ChangeLanSubnetMask, NULL);
			menu_createSubMenu(pConnectionSettingsLan, IDS_MENU2_MANAGER_CONNECTION_SSL, menu2_Manager_Connection_SSL, NULL);
		}
		break;
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_HOSTIP, menu_TerminalSettingHostIP, NULL);
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_HOSTPORT, menu_TerminalSettingHostPort, NULL);
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_LOCALPORT, menu2_Manager_Connection_LocalPort, NULL);
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_APN, menu2_Manager_Connection_APN, NULL);
		menu_createSubMenu(pConnectionSettings, IDS_MENU2_MANAGER_CONNECTION_SSL, menu2_Manager_Connection_SSL, NULL);
	}
	break;
	}
	res = ui_ShowMenu(pConnectionSettings);
	menu_destroyMenu(pConnectionSettings);
	return res;
}
MenuFunction menu_merchant(void) {
	MenuFunction res = MF_EXIT;
	Menu* merchantMenu;
	screen_clear();
	merchantMenu = menu_createMenu(IDS_MENU2_MERCHANT, NULL, NULL);
	{
		//=================================================================================================================
		{
			menu_createSubMenu(merchantMenu, IDS_MENU2_MERCHANT_REPORTS, menu_transaction_showReportsMenu, NULL);
		}
		//=================================================================================================================
		{
			Menu* recieptSettingMenu = menu_createSubMenu(merchantMenu, IDS_MENU2_RECEIPT_SETTING, NULL, NULL);
			{
			
				
				menu_createSubMenu(recieptSettingMenu, IDS_MENU2_CUSTOMER_RECEIPT_STATUS, menu_reciept_changeCustomerRecieptStatus, NULL);
				menu_createSubMenu(recieptSettingMenu, IDS_MENU2_RECEIPT_SETTING_R2, menu_reciept_changeMerchantRecieptStatus, NULL);
				menu_createSubMenu(recieptSettingMenu, IDS_MENU2_BILL_MERCH_RECEIPT, menu_reciept_changeBillReceiptStatus, NULL);
				menu_createSubMenu(recieptSettingMenu, IDS_MENU2_PAPER_RECEIPT_HIGHLIGHT, menu_reciept_changeRecieptPaperHighLight, NULL);
			}
		}
		//=================================================================================================================
		{
			Menu* shiftManagementMenu = menu_createSubMenu(merchantMenu, IDS_MENU2_MERCHANT_SHIFT, NULL, NULL);
			{
				StringResourceId stringResourceId = -1;
				switch (screen_isColor()) {
				case true:
					stringResourceId = IDS_MENU_PRINT_CURRENTSHIFT;
					break;
				case false:
					stringResourceId = IDS_MENU_PRINT_CURRENTSHIFT_S910;
					break;
				}
	            menu_createSubMenu(shiftManagementMenu, IDS_SHIFT_STATUS, menu_shift_ShiftStatus, NULL);
				menu_createSubMenu(shiftManagementMenu, stringResourceId, menu_shift_currentShiftNumberPrintStatus, NULL);
				menu_createSubMenu(shiftManagementMenu, IDS_MENU2_CHANGE_SHIFT, menu_shift_changeShift, NULL);
				menu_createSubMenu(shiftManagementMenu, IDS_MENU2_RESET_SHIFT, menu_shift_resetCurrentShift, NULL);
				menu_createSubMenu(shiftManagementMenu, IDS_MENU2_RESET_ALL_SHIFTS, menu_shift_deleteAllShifts, NULL);
				menu_createSubMenu(shiftManagementMenu, IDS_MENU2_REPORTS_SHIFTS, menu_shift_getReports, NULL);
			}
		}
		//=================================================================================================================
		{
			menu_createSubMenu(merchantMenu, IDS_MENU2_KB_BEEP_ON_OFF, menu_keyboard_soundStatus, NULL);
		}
		//=================================================================================================================
		{
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
				menu_createSubMenu(merchantMenu, IDS_MENU2_SLEEP_ON_OFF, menu_energy_savingStatus, NULL);
				break;
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S58_COLOR:
			case DEVICE_MODEL_S58_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S80_COLOR_GPRS:
				break;
			}
		}
		//=================================================================================================================
		{
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			{
				unsigned char terminalInformation[32] = { 0 };
				GetTermInfo(terminalInformation);
				if (terminalInformation[11] != 0) {
					menu_createSubMenu(merchantMenu, IDS_MENU2_AUTO_CHNG_CNN_ON_OFF, menu_connection_autoChangeStatus, NULL);
				}
			}
			break;

			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S80_COLOR_GPRS:
			case DEVICE_MODEL_S58_COLOR:
			case DEVICE_MODEL_S58_MONO:
				break;
			}
		}
		//=================================================================================================================
		{
			Menu* pinPadMenu;
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S90_MONO:
				break;
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S80_COLOR_GPRS:
			case DEVICE_MODEL_S58_COLOR:
			case DEVICE_MODEL_S58_MONO:
				pinPadMenu = menu_createSubMenu(merchantMenu, IDS_GET_PIN_FROM_PINPAD, NULL, NULL); // v2.2.30-PF990624
				{
					menu_createSubMenu(pinPadMenu, IDS_PINPAD_ENABLE, menu_pinpad_getPinRemotelyStatus, NULL);
					menu_createSubMenu(pinPadMenu, IDS_PINPAD_ENABLE_CARDSWIPE, menu_pinpad_swippingCardStatus, NULL);
					menu_createSubMenu(pinPadMenu, IDS_PINPAD_ENABLE_SIMULTANEOUS_PASSWORD, menu_pinpad_getSimultaneousPasswordStatus, NULL); //temp
				}
				break;
			}
		}
		//=================================================================================================================
		{
			Menu* calculatorMenu;
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S90_MONO:
				break;
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S58_COLOR:
			case DEVICE_MODEL_S58_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S80_COLOR_GPRS:
			{
				calculatorMenu = menu_createSubMenu(merchantMenu, IDS_MENU2_DEVICE_TYPE_CALC, NULL, NULL); // v2.2.30-PF990624
				{
					menu_createSubMenu(calculatorMenu, IDS_ENABLE_CALCULATOR, menu_ChangeECR_EXT_Device_CALC, NULL);
				}
			}
			break;
			}
		}
		//=================================================================================================================
		{
			Menu* wifiSettingMenu;
			switch (deviceModel) {
			case DEVICE_MODEL_D210_COLOR:
			{
				unsigned char terminalInformation[32] = { 0 };
				GetTermInfo(terminalInformation);
				if (terminalInformation[11] != 0) {
					wifiSettingMenu = menu_createSubMenu(merchantMenu, IDS_MENU2_WIFI_SETTING, NULL, NULL);
					{
						menu_createSubMenu(wifiSettingMenu, IDS_MENU2_CONNECTION_WIFI_SEARCH, menu_wifi_searchNetworks, NULL);
						menu_createSubMenu(wifiSettingMenu, IDS_MENU2_CONNECTION_WIFI_OFF, menu_wifi_turnOff, NULL);
					}
				}
			}
			break;
			case DEVICE_MODEL_S910_COLOR:
			case DEVICE_MODEL_S910_MONO:
			case DEVICE_MODEL_S90_COLOR:
			case DEVICE_MODEL_S90_MONO:
			case DEVICE_MODEL_S80_COLOR:
			case DEVICE_MODEL_S80_MONO:
			case DEVICE_MODEL_S58_COLOR:
			case DEVICE_MODEL_S58_MONO:
			case DEVICE_MODEL_S80_MONO_GPRS:
			case DEVICE_MODEL_S80_COLOR_GPRS:
				break;
			}
		}
		//=================================================================================================================
		{
			menu_createSubMenu(merchantMenu, IDS_MENU_TERMINAL_CHANGEPASSWORD, menu_merchantPassword_change, NULL);
		}
		//=================================================================================================================
		{
			//menu_createSubMenu(merchantMenu, IDS_MENU_INJECT_KEY, menu2_InjectKey, NULL);
		}
		//=================================================================================================================
		{
			Menu* qrSettingMenu = menu_createSubMenu(merchantMenu, IDS_MENU_MERCHANT_QR_SETTINGS, NULL, NULL);
			{
				Menu* qrMobileNumbersMenu = menu_createSubMenu(qrSettingMenu, IDS_MENU_MERCHANT_QR_SETTINGS_MOBILENUMBERS_SETTINGS, NULL, NULL);
				{
					menu_createSubMenu(qrMobileNumbersMenu, IDS_MENU_MERCHANT_QR_SETTINGS_MOBILENUMBERS_SETTINGS_MOBILENUMBER1, menu_qr_changeMobileNumber1, NULL);
					menu_createSubMenu(qrMobileNumbersMenu, IDS_MENU_MERCHANT_QR_SETTINGS_MOBILENUMBERS_SETTINGS_MOBILENUMBER2, menu_qr_changeMobileNumber2, NULL);
				}
				menu_createSubMenu(qrSettingMenu, IDS_MENU_MERCHANT_QR_SETTINGS_RECEIPTGENERATION_SETTINGS, menu_qr_changeGeneratingFactorNumberStatus, NULL);
			}
		}
		//=================================================================================================================
		switch (projectOfBakery.status) {
		case ALGORITHM_TYPE_IS_EXIST:
			menu_createSubMenu(merchantMenu, IDS_BAKERY_TURNING, menu_merchant_bakery_resetTurning, NULL);
			break;
		case ALGORITHM_TYPE_IS_NOT_EXIST:
			break;
		}
		//=================================================================================================================
		{
			Menu* turningSettingMenu = menu_createSubMenu(merchantMenu, IDS_TURNING, NULL, NULL);
			{
				menu_createSubMenu(turningSettingMenu, IDS_ENABLE_TURNING_BUSINESS, menu_turningBusiness_changeStatus, NULL);
				menu_createSubMenu(turningSettingMenu, IDS_RESET_TURNING, menu_turningBusiness_resetTurning, NULL);
			}
		}
		//=================================================================================================================
		{
			Menu* fuelStation10LastInquiryMenu = menu_createSubMenu(merchantMenu, IDS_FUEL_STATION, NULL, NULL);
			{
				menu_createSubMenu(fuelStation10LastInquiryMenu, IDS_ENABLE_PETROL_STATION, menu_fuelStationBusiness_changeStatus, NULL);
			}
		}
		//=================================================================================================================
	}
	res = ui_ShowMenu(merchantMenu);
	menu_destroyMenu(merchantMenu);
	return res;
}
//===============================================================================================================================================
MenuFunction menu_qr_changeMobileNumber1(void) {
	if (ui_Merhant_QR_ChangeMobileNumbers(1))
		terminalConfig_saveFile();
	return MF_EXIT;
}

MenuFunction menu_qr_changeMobileNumber2(void) {
	if (ui_Merhant_QR_ChangeMobileNumbers(2))
		terminalConfig_saveFile();
	return MF_EXIT;
}
MenuFunction menu_qr_changeGeneratingFactorNumberStatus(void) {
	ui_Merhant_QR_ChangeReceiptKind();
	return MF_EXIT;
}
//===============================================================================================================================================
MenuFunction menu2_Manager_ecr_ext_device(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerECR_EXT_Device;
	pManagerECR_EXT_Device = menu_createMenu(IDS_EXT_DEVICE, NULL, NULL);
	{
		if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_KICCC) {
			pManagerECR_EXT_Device->subMenuSelectedIndex = 1;
		}
		else if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_PAND) {
			pManagerECR_EXT_Device->subMenuSelectedIndex = 2;
		}
		else if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_SAMAN) {
			pManagerECR_EXT_Device->subMenuSelectedIndex = 3;
		}
		else if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_RAHAN) {
			pManagerECR_EXT_Device->subMenuSelectedIndex = 4;
		}
		//else if (terminalConfig.externalDevice == _MI2_ECR_EXT_DEVICE_TYPE_CALC) {
		//	pManagerECR_EXT_Device->subMenuSelectedIndex = 5;
		//}
		else {
			pManagerECR_EXT_Device->subMenuSelectedIndex = 1;
		}

		menu_createSubMenu(pManagerECR_EXT_Device, IDS_MENU2_DEVICE_TYPE_KICCC, menu_ChangeECR_EXT_Device_Kiccc, NULL);
		menu_createSubMenu(pManagerECR_EXT_Device, IDS_MENU2_DEVICE_TYPE_PAND, menu_ChangeECR_EXT_Device_Pand, NULL);
		menu_createSubMenu(pManagerECR_EXT_Device, IDS_MENU2_DEVICE_TYPE_SAMAN, menu_ChangeECR_EXT_Device_Saman, NULL);
		menu_createSubMenu(pManagerECR_EXT_Device, IDS_MENU2_DEVICE_TYPE_RAHAN, menu_ChangeECR_EXT_Device_RAHAN, NULL);
		//menu_createSubMenu(pManagerECR_EXT_Device, IDS_MENU2_DEVICE_TYPE_CALC, menu_ChangeECR_EXT_Device_CALC, NULL);

		res = ui_ShowMenu(pManagerECR_EXT_Device);
		menu_destroyMenu(pManagerECR_EXT_Device);
	}
	return res;
}
MenuFunction menu_supporter(void) {
	if (strcmp(g_testUnitPassword, testUnitPassword) == 0) {
		memset(g_testUnitPassword, 0, sizeof(g_testUnitPassword));
		return menu_test();
	}
	else {
		return menu_support();
	}
}
MenuFunction menu_support(void) {
		MenuFunction res = MF_EXIT;
		Menu* managerMenu;

		screen_clear();
		managerMenu = menu_createMenu(IDS_MENU2_MANAGER, NULL, NULL);
		{
			//-----------------------------------------------------------------------------------------------------
			menu_createSubMenu(managerMenu, IDS_MENU2_CONNECTION_TYPE, menu2_Manager_connectionType, NULL);
			//-----------------------------------------------------------------------------------------------------
			menu_createSubMenu(managerMenu, IDS_MENU2_MANAGER_CONNECTION, menu_ConnectionSettings, NULL);
			//-----------------------------------------------------------------------------------------------------
			menu_createSubMenu(managerMenu, IDS_MENU2_MANAGER_CONNECT_MANAGEMENT, menu2_Connect2Management, NULL);
			//-----------------------------------------------------------------------------------------------------
			menu_createSubMenu(managerMenu, IDS_MENU2_CHANGE_MERCHANT, menu_terminalConfig_changeBusinessId, NULL);
			//-----------------------------------------------------------------------------------------------------
			menu_createSubMenu(managerMenu, IDS_MENU2_GET_MULTI_MERCHANT, menu2_Get_Multi_Merchant, NULL);
			//-----------------------------------------------------------------------------------------------------
			menu_createSubMenu(managerMenu, IDS_MENU2_GET_TASHIMS, menu2_GetTashims, NULL);
			//-----------------------------------------------------------------------------------------------------
#ifndef _CFG_TST
			menu_createSubMenu(managerMenu, IDS_MENU2_CONNECT2TMS, menu2_Connect2TMS, NULL);
#endif
			//-----------------------------------------------------------------------------------------------------
			menu_createSubMenu(managerMenu, IDS_RESET_APP_ALL, menu2_Merchant_Reset, NULL);
			//-----------------------------------------------------------------------------------------------------
			{
				Menu* otherSetting;
				otherSetting = menu_createSubMenu(managerMenu, IDS_MENU2_OTHER_SETTING, NULL, NULL);
				{
#ifndef RELEASE
					menu_createSubMenu(otherSetting, IDS_MENU2_MINIMUM_PRINT_AMOUNT, menu_reciept_minumumAmountForPrint, NULL);
#endif
					//---------------------------------------------------------------------------------------------
					menu_createSubMenu(otherSetting, IDS_MENU2_RESET_PASS_MERCH, menu2_Reset_Pass, NULL);
					//---------------------------------------------------------------------------------------------
					menu_createSubMenu(otherSetting, IDS_MENU2_TWO_LINE_PRINT_REF_TRC, menu2_TwoLine_On_Off, NULL);
					//---------------------------------------------------------------------------------------------
					menu_createSubMenu(otherSetting, IDS_MENU2_RECEIPT_SIGN, menu2_Manager_ReceiptSign, menu_CheckManagerPrivatePassword);
					//---------------------------------------------------------------------------------------------
					switch (deviceModel) {
					case DEVICE_MODEL_D210_COLOR:
					case DEVICE_MODEL_S910_COLOR:
					case DEVICE_MODEL_S910_MONO:
					case DEVICE_MODEL_S90_COLOR:
					case DEVICE_MODEL_S90_MONO:
						break;
					case DEVICE_MODEL_S80_COLOR:
					case DEVICE_MODEL_S80_MONO:
					case DEVICE_MODEL_S80_MONO_GPRS:
					case DEVICE_MODEL_S80_COLOR_GPRS:
					case DEVICE_MODEL_S58_COLOR:
					case DEVICE_MODEL_S58_MONO:
						menu_createSubMenu(otherSetting, IDS_EXT_DEVICE, menu2_Manager_ecr_ext_device, NULL);
					}
					//---------------------------------------------------------------------------------------------
					switch (deviceModel) {
					case DEVICE_MODEL_D210_COLOR:
					case DEVICE_MODEL_S910_COLOR:
					case DEVICE_MODEL_S910_MONO:
					case DEVICE_MODEL_S90_COLOR:
					case DEVICE_MODEL_S90_MONO:
						break;
					case DEVICE_MODEL_S80_COLOR:
					case DEVICE_MODEL_S80_MONO:
					case DEVICE_MODEL_S80_MONO_GPRS:
					case DEVICE_MODEL_S80_COLOR_GPRS:
					case DEVICE_MODEL_S58_COLOR:
					case DEVICE_MODEL_S58_MONO:
						menu_createSubMenu(otherSetting, IDS_MENU2_ECR_CONNECTION_TYPE, menu2_Manager_ecr_connectionType, NULL);
					}
					//---------------------------------------------------------------------------------------------
					{
						Menu* secretMenu;
						secretMenu = menu_createSubMenu(otherSetting, IDS_SECRET_SETTING, NULL, menu_checkManagerSecretPassword);
						menu_createSubMenu(secretMenu, IDS_BATTERY_PERCENTAGE, menu_showBatteryPercentage, menu_checkManagerSecretPassword);
						menu_createSubMenu(secretMenu, IDS_SCHEDULE_TEST, menu_changeSystemDateTime, menu_checkManagerSecretPassword);
						menu_createSubMenu(secretMenu, IDS_DEVELOPER_VERSION, menu_showDeveloperVersion, menu_checkManagerSecretPassword);
					}
					//---------------------------------------------------------------------------------------------
				}
			}
			//-----------------------------------------------------------------------------------------------------
			menu_createSubMenu(managerMenu, IDS_SENDING_CONFIRMATION_TRANSACTION, menu_merchant_setConfirmationTransactionStatus, NULL);
			//-----------------------------------------------------------------------------------------------------
			if (projectOfFuel.status == ALGORITHM_TYPE_IS_EXIST) {
				switch (screen_isColor()) {
				case true:
					menu_createSubMenu(managerMenu, IDS_FUEL_NOZZLE_NUMBER, menu_fuel_changeNozzleNumber, NULL);
					break;
				case false:
					menu_createSubMenu(managerMenu, IDS_FUEL_NOZZLE, menu_fuel_changeNozzleNumber, NULL);
					break;
				}
			}
			//-----------------------------------------------------------------------------------------------------
		}

		res = ui_ShowMenu(managerMenu);
		menu_destroyMenu(managerMenu);
		return res;
}

MenuFunction menu_transaction_showReportsMenu(void) {
	MenuFunction res = MF_EXIT;
	Menu* reportsManagementMenu = (Menu*)NULL;
	screen_clear();

	if (terminal_hasBusinessId() == false) {
		ui_showTerminalHasNoConfig();
		screen_clear();
		return res;
	}
	reportsManagementMenu = menu_createMenu(IDS_MENU2_MERCHANT_REPORTS, NULL, NULL);
	{
		menu_createSubMenu(reportsManagementMenu, IDS_MENU2_MERCHANT_REPORTS_LASTTRANSACTION, menu_transaction_getReportLastTransaction, NULL);
		menu_createSubMenu(reportsManagementMenu, IDS_MENU2_MERCHANT_REPORTS_BYNUMBER, menu_transaction_getReportByNumber, NULL);
		menu_createSubMenu(reportsManagementMenu, (screen_isColor() == true) ? IDS_MENU2_MERCHANT_REPORTS_BYDATE_ANDTIME : IDS_MENU2_MERCHANT_REPORTS_BYDATE_ANDTIME_2, menu_transaction_getReportByDateTime, NULL);
		menu_createSubMenu(reportsManagementMenu, IDS_MERCHANT_REPORTTOTALLY_CURRENTDATE, menu_transaction_getReportTotallyDay, NULL);
		menu_createSubMenu(reportsManagementMenu, IDS_MENU2_MERCHANT_TRACE_NUM, menu_transaction_getReportByTraceNumber, NULL);
		menu_createSubMenu(reportsManagementMenu, IDS_MENU2_MERCHANT_REFRENCE_NUM, menu_transaction_getReportByReferenceNumber, NULL);
		menu_createSubMenu(reportsManagementMenu, IDS_MENU2_REPORTS_TRANSACTIONS_ALL, menu_transaction_getReportTotally, NULL);
		menu_createSubMenu(reportsManagementMenu, IDS_MENU2_RESET_ALL_TRANSACTIONS, menu_transaction_deleteTransactionsTotally, NULL);
	}

	res = ui_ShowMenu(reportsManagementMenu);
	menu_destroyMenu(reportsManagementMenu);
	return res;
}
MenuFunction menu2_Manager_connectionType_ShortKey(void) {
	MenuFunction res = MF_EXIT_ALL;
	Menu* connectionTypeMenu = NULL;
	//===============================================================================================
	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
	{
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			connectionTypeMenu->subMenuSelectedIndex = (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS_Shortkey, NULL);
			{
				unsigned char sTermInfo[32] = { 0 };
				GetTermInfo(sTermInfo);
				if (sTermInfo[11] != 0) {
					menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_WIFI, menu_ChangeConnectionTypeWifi_Shortkey, NULL);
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
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			connectionTypeMenu->subMenuSelectedIndex = 1;
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS_Shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS:
	{
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				connectionTypeMenu->subMenuSelectedIndex = 1;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				connectionTypeMenu->subMenuSelectedIndex = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				connectionTypeMenu->subMenuSelectedIndex = 3;
			}

			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS_Shortkey, NULL);
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem_Shortkey, NULL);
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_LAN, menu_ChangeConnectionTypeLAN_Shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			connectionTypeMenu->subMenuSelectedIndex = (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem_Shortkey, NULL);
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_LAN, menu_ChangeConnectionTypeLAN_Shortkey, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
	{
		connectionTypeMenu = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			connectionTypeMenu->subMenuSelectedIndex = (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) ? 2 : 1;
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem_Shortkey, NULL);
			menu_createSubMenu(connectionTypeMenu, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS_Shortkey, NULL);
		}
	}
		break;
	}
	//===============================================================================================

	res = ui_ShowMenu(connectionTypeMenu);
	menu_destroyMenu(connectionTypeMenu);
	return MF_EXIT_ALL;
}
MenuFunction menu2_Manager_connectionType(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerConnectionType=NULL;
	screen_clear();

	switch (deviceModel) {
	case DEVICE_MODEL_D210_COLOR:
		pManagerConnectionType = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			pManagerConnectionType->subMenuSelectedIndex = (terminalConfig_getConnectionType() == CONNECTION_TYPE_WIFI) ? 2 : 1;
			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS, NULL);
			{
				unsigned char sTermInfo[32] = { 0 };
				GetTermInfo(sTermInfo);
				if (sTermInfo[11] != 0) {
					menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_WIFI, menu_ChangeConnectionTypeWifi, NULL);
				}
			}
		}
		break;
	case DEVICE_MODEL_S910_COLOR:
	case DEVICE_MODEL_S910_MONO:
	case DEVICE_MODEL_S90_COLOR:
	case DEVICE_MODEL_S90_MONO:
	{
		pManagerConnectionType = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			pManagerConnectionType->subMenuSelectedIndex = 1;
			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_MONO_GPRS:
	case DEVICE_MODEL_S80_COLOR_GPRS: 
	{
		pManagerConnectionType = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				pManagerConnectionType->subMenuSelectedIndex = 1;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->subMenuSelectedIndex = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				pManagerConnectionType->subMenuSelectedIndex = 3;
			}

			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS, NULL);
			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem, NULL);
			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_LAN, menu_ChangeConnectionTypeLAN, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S80_COLOR:
	case DEVICE_MODEL_S80_MONO:
	{
		pManagerConnectionType = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_LAN) {
				pManagerConnectionType->subMenuSelectedIndex = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->subMenuSelectedIndex = 1;
			}
			else {
				pManagerConnectionType->subMenuSelectedIndex = 1;//danger
			}
			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem, NULL);
			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_LAN, menu_ChangeConnectionTypeLAN, NULL);
		}
	}
	break;
	case DEVICE_MODEL_S58_MONO:
	case DEVICE_MODEL_S58_COLOR:
		pManagerConnectionType = menu_createMenu(IDS_MENU2_CONNECTION_TYPE, NULL, NULL);
		{
			if (terminalConfig_getConnectionType() == CONNECTION_TYPE_GPRS) {
				pManagerConnectionType->subMenuSelectedIndex = 2;
			}
			else if (terminalConfig_getConnectionType() == CONNECTION_TYPE_HDLC) {
				pManagerConnectionType->subMenuSelectedIndex = 1;
			}
			else {
				pManagerConnectionType->subMenuSelectedIndex = 1;//danger
			}
			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_MODEM, menu_ChangeConnectionTypeModem, NULL);
			menu_createSubMenu(pManagerConnectionType, IDS_MENU2_CONNECTION_TYPE_GPRS, menu_ChangeConnectionTypeGPRS, NULL);
		}
		break;
	}
	res = ui_ShowMenu(pManagerConnectionType);
	menu_destroyMenu(pManagerConnectionType);
	return res;
}
MenuFunction menu2_Manager_ecr_connectionType(void) {
	MenuFunction res = MF_EXIT;
	Menu* pManagerECRConnectionType;

	pManagerECRConnectionType = menu_createMenu(IDS_MENU2_ECR_CONNECTION_TYPE, NULL, NULL);
	{
		if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_LAN) {
			pManagerECRConnectionType->subMenuSelectedIndex = 3;
		}
		else if (terminalConfig.pcPosConnectionType == PC_POS_CONNECTION_TYPE_IS_SERIAL) {
			if (terminalConfig.uECRPort == COM_USB) {
				pManagerECRConnectionType->subMenuSelectedIndex = 1;
			}
			else {
				pManagerECRConnectionType->subMenuSelectedIndex = 2;
			}
		}
		else {
			pManagerECRConnectionType->subMenuSelectedIndex = 1;
		}
		menu_createSubMenu(pManagerECRConnectionType, IDS_PRINT_SERIAL_USB, menu_ChangeECR_ConnectionTypeSerial_USB, NULL);
		menu_createSubMenu(pManagerECRConnectionType, IDS_PRINT_SERIAL_RS232, menu_ChangeECR_ConnectionTypeSerial_RS232, NULL);
		menu_createSubMenu(pManagerECRConnectionType, IDS_MENU2_CONNECTION_TYPE_LAN, menu_ChangeECR_ConnectionTypeLan, NULL);
	}
	//if
	res = ui_ShowMenu(pManagerECRConnectionType);
	menu_destroyMenu(pManagerECRConnectionType);
	return res;
}


MenuFunction menu_shift_getReportCurrentShift(void) {

	merchant_ShowCurrentShift();
	return MF_EXIT;
}
MenuFunction menu_shift_getReports(void) {
	MenuFunction res = MF_EXIT;
	Menu* shiftsReportsMenu;

	shiftsReportsMenu = menu_createMenu(IDS_SHIFT_REPORT_TYPE, NULL, NULL);
	{
		menu_createSubMenu(shiftsReportsMenu, IDS_MENU2_CURRENT_SHIFT, menu_shift_getReportCurrentShift, NULL);
		menu_createSubMenu(shiftsReportsMenu, IDS_SHIFT_REPORT_ID, menu_shift_getReportByNumber, NULL);
		menu_createSubMenu(shiftsReportsMenu, IDS_SHIFT_REPORT_ALL, menu_shift_getReportByDate, NULL);
	}

	res = ui_ShowMenu(shiftsReportsMenu);
	menu_destroyMenu(shiftsReportsMenu);
	return res;
}
//==================================================================================================
MenuFunction menu_apn_setApnForMci(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "MCINET");
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
	net_cleanup();
	net_init();
	return MF_EXIT_ALL;
}
MenuFunction menu_apn_setApnForMtn(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "MTNIRANCELL");
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
	net_cleanup();
	net_init();
	return MF_EXIT_ALL;
}
MenuFunction menu_apnsetApnForRightel(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "RIGHTEL");
	terminalConfig_saveFile();


	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
	net_cleanup();
	net_init();
	return MF_EXIT_ALL;
}
MenuFunction menu_apn_setApnForIranKish(void) {
	strcpy(terminalConfig.netSetting.gprs.apn, "KICCC");
	terminalConfig_saveFile();
	uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, IDS_SYSTEM_LOADING, IDS_PLEASE_WAIT);
	net_cleanup();
	net_init();
	return MF_EXIT_ALL;
}
MenuFunction menu_apn_setApnFromUser(void) {
	terminal_changeConnectionAPN();
	return MF_EXIT_ALL;
}
void menu_apn_setApn(void) {
	Menu* menuForSettingApn;

	menuForSettingApn = menu_createMenu(IDS_MENU_APN, NULL, NULL);
	{
		menu_createSubMenu(menuForSettingApn, IDS_MENU_KICCC, menu_apn_setApnForIranKish, NULL);
		menu_createSubMenu(menuForSettingApn, IDS_MENU_MTN, menu_apn_setApnForMci, NULL);
		menu_createSubMenu(menuForSettingApn, IDS_MENU_IRANCELL, menu_apn_setApnForMtn, NULL);
		menu_createSubMenu(menuForSettingApn, IDS_MENU_RITEGHEL, menu_apnsetApnForRightel, NULL);
		menu_createSubMenu(menuForSettingApn, IDS_MENU_OTHER, menu_apn_setApnFromUser, NULL);
	}
	ui_ShowMenu(menuForSettingApn);
	menu_destroyMenu(menuForSettingApn);
}
//market=============================================================================================
MenuFunction menu_CustomerMarket1(void) {
	memset(fixedAmount, 0, sizeof(fixedAmount));
	memcpy(fixedAmount, projectOfFixedAmounts.amount[0], strlen(projectOfFixedAmounts.amount[0]));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerMarket2(void) {
	memset(fixedAmount, 0, sizeof(fixedAmount));
	memcpy(fixedAmount, projectOfFixedAmounts.amount[1], strlen(projectOfFixedAmounts.amount[1]));
	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerMarket3(void) {
	memset(fixedAmount, 0, sizeof(fixedAmount));
	memcpy(fixedAmount, projectOfFixedAmounts.amount[2], strlen(projectOfFixedAmounts.amount[2]));

	
	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerMarket4(void) {
	memset(fixedAmount, 0, sizeof(fixedAmount));
	memcpy(fixedAmount, projectOfFixedAmounts.amount[3], strlen(projectOfFixedAmounts.amount[3]));


	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerMarket5(void) {
	memset(fixedAmount, 0, sizeof(fixedAmount));
	memcpy(fixedAmount, projectOfFixedAmounts.amount[4], strlen(projectOfFixedAmounts.amount[4]));

	
	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerMarket0(void) {
	memset(fixedAmount, 0, sizeof(fixedAmount));
	fixedOtherAmount = true;

	return MF_EXIT_ALL;
}
bool menu_fixedAmount(void) {
	MenuFunction res;
	Menu* pMenuMarket = 0;
	int i = 0;


	fixedOtherAmount = false;
	memset(fixedAmount, 0, sizeof(fixedAmount));

	pMenuMarket = menu_createMenu(IDS_CUSTOMER_MENU_AMOUNT, NULL, NULL);
	if (i + 1 <= projectOfFixedAmounts.count) {
		menu_createSubMenu(pMenuMarket, -100 - 1, menu_CustomerMarket1, NULL);
		i++;
		menu_createSubMenu(pMenuMarket, -100 - (i + 1), menu_CustomerMarket2, NULL);
		if (i + 1 < projectOfFixedAmounts.count) {
			i++;
			menu_createSubMenu(pMenuMarket, -100 - (i + 1), menu_CustomerMarket3, NULL);
			if (i + 1 < projectOfFixedAmounts.count) {
				i++;
				menu_createSubMenu(pMenuMarket, -100 - (i + 1), menu_CustomerMarket4, NULL);
				if (i + 1 < projectOfFixedAmounts.count) {
					i++;
					menu_createSubMenu(pMenuMarket, -100 - (i + 1), menu_CustomerMarket5, NULL);
				}
			}
		}
	}

	menu_createSubMenu(pMenuMarket, IDS_CUSTOMER_Other_AMOUNT, menu_CustomerMarket0, NULL);


	screen_clear();
	res = ui_ShowMenu(pMenuMarket);
	menu_destroyMenu(pMenuMarket);
	return res;
}
//Gas==================================================
MenuFunction menu_CustomerGas_Movaze1(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[0].id, strlen(g_GasMovazeObj.items[0].id));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze2(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[1].id, strlen(g_GasMovazeObj.items[1].id));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze3(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[2].id, strlen(g_GasMovazeObj.items[2].id));
	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze4(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[3].id, strlen(g_GasMovazeObj.items[3].id));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze5(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[4].id, strlen(g_GasMovazeObj.items[4].id));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze6(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[5].id, strlen(g_GasMovazeObj.items[5].id));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze7(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[6].id, strlen(g_GasMovazeObj.items[6].id));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze8(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[7].id, strlen(g_GasMovazeObj.items[7].id));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze9(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[8].id, strlen(g_GasMovazeObj.items[8].id));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Movaze10(void) {
	memset(&g_GasMovazeItemObj, 0, sizeof(GAS_MOVAZE_ITEM));
	memcpy(g_GasMovazeItemObj.id, g_GasMovazeObj.items[9].id, strlen(g_GasMovazeObj.items[9].id));

	return MF_EXIT_ALL;
}
bool menu_gas_Movaze(void) {
	bool ret = true;
	g_Gas = true;
	g_Silandr = false;
	Menu* pMenuGasMovaze = menu_createMenu(ID_GAS_MOVAZE_LIST, NULL, NULL);
	int i = 0;
	//if (i + 1 <= g_GasMovazeObj.count) {
	//	menu_createSubMenu(pMenu, -100 - 1, menu_CustomerGas_Movaze1, NULL);
	//	i++;
	//	if (i + 1 < g_GasMovazeObj.count) {
	//		menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze2, NULL);
	//		if (i + 1 < g_GasMovazeObj.count) {
	//			i++;
	//			menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze3, NULL);
	//			if (i + 1 < g_GasMovazeObj.count) {
	//				i++;
	//				menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze4, NULL);
	//				if (i + 1 < g_GasMovazeObj.count) {
	//					i++;
	//					menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze5, NULL);
	//					if (i + 1 < g_GasMovazeObj.count) {
	//						i++;
	//						menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze6, NULL);
	//						if (i + 1 < g_GasMovazeObj.count) {
	//							i++;
	//							menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze7, NULL);
	//							if (i + 1 < g_GasMovazeObj.count) {
	//								i++;
	//								menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze8, NULL);
	//								if (i + 1 < g_GasMovazeObj.count) {
	//									i++;
	//									menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze9, NULL);
	//									if (i + 1 < g_GasMovazeObj.count) {
	//										i++;
	//										menu_createSubMenu(pMenu, -100 - (i + 1), menu_CustomerGas_Movaze10, NULL);
	//									}
	//								}
	//							}
	//						}
	//					}
	//				}
	//			}
	//		}
	//	}
	//}
	if (i <= g_GasMovazeObj.count) {
		menu_createSubMenu(pMenuGasMovaze, -100 - 1, menu_CustomerGas_Movaze1, NULL);
		i++;
		if (i < g_GasMovazeObj.count) {
			menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze2, NULL);
			if (i + 1 < g_GasMovazeObj.count) {
				i++;
				menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze3, NULL);
				if (i < g_GasMovazeObj.count) {
					i++;
					menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze4, NULL);
					if (i < g_GasMovazeObj.count) {
						i++;
						menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze5, NULL);
						if (i < g_GasMovazeObj.count) {
							i++;
							menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze6, NULL);
							if (i < g_GasMovazeObj.count) {
								i++;
								menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze7, NULL);
								if (i < g_GasMovazeObj.count) {
									i++;
									menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze8, NULL);
									if (i < g_GasMovazeObj.count) {
										i++;
										menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze9, NULL);
										if (i < g_GasMovazeObj.count) {
											i++;
											menu_createSubMenu(pMenuGasMovaze, -100 - (i + 1), menu_CustomerGas_Movaze10, NULL);
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	MenuFunction res = ui_ShowMenu(pMenuGasMovaze);
	menu_destroyMenu(pMenuGasMovaze);
	if (res == MF_EXIT || (res == MF_EXIT_ALL && timer_isTimedOut(&menuTimer))) //Cancel && TimeOut 
		ret = false;
	return ret;
}
MenuFunction menu_CustomerGas_Silandr1(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[0].id, strlen(g_GasSilandrObj.items[0].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[0].kg, strlen(g_GasSilandrObj.items[0].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[0].amount, strlen(g_GasSilandrObj.items[0].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr2(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[1].id, strlen(g_GasSilandrObj.items[1].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[1].kg, strlen(g_GasSilandrObj.items[1].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[1].amount, strlen(g_GasSilandrObj.items[1].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr3(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[2].id, strlen(g_GasSilandrObj.items[2].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[2].kg, strlen(g_GasSilandrObj.items[2].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[2].amount, strlen(g_GasSilandrObj.items[2].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr4(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[3].id, strlen(g_GasSilandrObj.items[3].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[3].kg, strlen(g_GasSilandrObj.items[3].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[3].amount, strlen(g_GasSilandrObj.items[3].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr5(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[4].id, strlen(g_GasSilandrObj.items[4].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[4].kg, strlen(g_GasSilandrObj.items[4].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[4].amount, strlen(g_GasSilandrObj.items[4].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr6(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[5].id, strlen(g_GasSilandrObj.items[5].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[5].kg, strlen(g_GasSilandrObj.items[5].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[5].amount, strlen(g_GasSilandrObj.items[5].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr7(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[6].id, strlen(g_GasSilandrObj.items[6].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[6].kg, strlen(g_GasSilandrObj.items[6].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[6].amount, strlen(g_GasSilandrObj.items[6].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr8(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[7].id, strlen(g_GasSilandrObj.items[7].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[7].kg, strlen(g_GasSilandrObj.items[7].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[7].amount, strlen(g_GasSilandrObj.items[7].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr9(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[8].id, strlen(g_GasSilandrObj.items[8].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[8].kg, strlen(g_GasSilandrObj.items[8].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[8].amount, strlen(g_GasSilandrObj.items[8].amount));

	return MF_EXIT_ALL;
}
MenuFunction menu_CustomerGas_Silandr10(void) {
	memset(&g_GasSilandrItemObj, 0, sizeof(GAS_SILANDR_ITEM));
	memcpy(g_GasSilandrItemObj.id, g_GasSilandrObj.items[9].id, strlen(g_GasSilandrObj.items[9].id));
	memcpy(g_GasSilandrItemObj.kg, g_GasSilandrObj.items[9].kg, strlen(g_GasSilandrObj.items[9].kg));
	memcpy(g_GasSilandrItemObj.amount, g_GasSilandrObj.items[9].amount, strlen(g_GasSilandrObj.items[9].amount));

	return MF_EXIT_ALL;
}
bool menu_gas_Silandr(void) {
	bool ret = true;
	MenuFunction res;
	Menu* pMenuGasSilandr;
	int i = 0;

	g_Silandr = true;
	g_Gas = false;

	pMenuGasSilandr = menu_createMenu(ID_GAS_SILANDR_LIST, NULL, NULL);

	if (i + 1 <= g_GasSilandrObj.count) {
		menu_createSubMenu(pMenuGasSilandr, -100 - 1, menu_CustomerGas_Silandr1, NULL);
		i++;
		if (i + 1 < g_GasSilandrObj.count)
			menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr2, NULL);
		if (i + 1 < g_GasSilandrObj.count) {
			i++;
			menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr3, NULL);
			if (i + 1 < g_GasSilandrObj.count) {
				i++;
				menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr4, NULL);
				if (i + 1 < g_GasSilandrObj.count) {
					i++;
					menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr5, NULL);
					if (i + 1 < g_GasSilandrObj.count) {
						i++;
						menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr6, NULL);
						if (i + 1 < g_GasSilandrObj.count) {
							i++;
							menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr7, NULL);
							if (i + 1 < g_GasSilandrObj.count) {
								i++;
								menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr8, NULL);
								if (i + 1 < g_GasSilandrObj.count) {
									i++;
									menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr9, NULL);
									if (i + 1 < g_GasSilandrObj.count) {
										i++;
										menu_createSubMenu(pMenuGasSilandr, -100 - (i + 1), menu_CustomerGas_Silandr10, NULL);
									}
								}
							}
						}
					}
				}
			}
		}
	}
	res = ui_ShowMenu(pMenuGasSilandr);
	menu_destroyMenu(pMenuGasSilandr);

	if (res == MF_EXIT || (res == MF_EXIT_ALL && timer_isTimedOut(&menuTimer))) //Cancel && TimeOut  
		ret = false;
	return ret;
}
MenuFunction menu_Silandri(void) {
	g_nGasSaleType = 1;

	return MF_EXIT_ALL;
}
MenuFunction menu_Balki(void) {
	g_nGasSaleType = 2;

	return MF_EXIT_ALL;
}
bool menu_gas_SaleType(void) {
	bool ret = true;
	MenuFunction res;
	Menu* pMenu;

	pMenu = menu_createMenu(ID_GAS_SALE_TYPE, NULL, NULL);
	{
		menu_createSubMenu(pMenu, ID_GAS_SILANDRI, menu_Silandri, NULL);
		menu_createSubMenu(pMenu, ID_GAS_BALKI, menu_Balki, NULL);
	}
	res = ui_ShowMenu(pMenu);
	menu_destroyMenu(pMenu);
	if (res == MF_EXIT || (res == MF_EXIT_ALL && timer_isTimedOut(&menuTimer))) //Cancel && TimeOut  
		ret = false;
	return ret;
}

//============================================================================================================
MenuFunction menu_customer_bakery_getTurnToCustomer() {
	switch (projectOfBakery.status) {
	case ALGORITHM_TYPE_IS_EXIST:
		++projectOfBakery.currentTurn;
		project_bakery_saveFile();
		customer_bakery_printCurrentTurnForCustomer();		
		break;
	case ALGORITHM_TYPE_IS_NOT_EXIST:
		break;
	}
	return MF_EXIT;
}
MenuFunction menu_customer_bakery_resetTurning() {
	switch (projectOfBakery.status) {
	case ALGORITHM_TYPE_IS_EXIST:
	{
		if (menu_CheckTerminalPassword(IDS_BAKERY_TURNING)) {
			if (ui_confirmResetingBakeryTurning() == true) {
				showMessageBox(IDS_BAKERY_RESET_TURNING, 0, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
				projectOfBakery.currentTurn = 0;
				project_bakery_saveFile();
			}
		}
	}
	break;
	case ALGORITHM_TYPE_IS_NOT_EXIST:
	{
	}
	break;
	}
	return MF_EXIT;
}
MenuFunction menu_merchant_bakery_resetTurning() {
	switch (projectOfBakery.status) {
	case ALGORITHM_TYPE_IS_EXIST:
	{
		if (ui_confirmResetingBakeryTurning() == true) {
			projectOfBakery.currentTurn = 0;
			project_bakery_saveFile();
			showMessageBox(IDS_BAKERY_RESET_TURNING, 0, MB_SUCCESSFULL, TOP, DIALOG_SHOW_ANY_KEY);
		}
	}
	break;
	case ALGORITHM_TYPE_IS_NOT_EXIST:
	{
	}
	break;
	}
	screen_clear();

	return MF_EXIT;

}
//============================================================================================================
MenuFunction menu_customer_businessTurning_turnToCustomer() {
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
		++terminalConfig.businessSetting.turningRatingsSetting.currentTurn;
		terminalConfig_saveFile();
		customer_turning_printCurrentTurnForCustomer();
		break;
	case false:
		break;
	}
	return MF_EXIT;
}
MenuFunction menu_customer_businessTurning_resetTurning() {
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
	{
		if (menu_CheckTerminalPassword(IDS_TURNING)) {
			if (ui_confirmResetingTurning() == true) {
				showMessageBox(IDS_RESET_TURNING, 0, MB_SUCCESSFULL, TOP, DIALOG_SHOW_SLEEP);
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
	return MF_EXIT;
}
MenuFunction menu_turningBusiness_resetTurning(void) {
	
	switch (terminalConfig.businessSetting.turningRatingsSetting.status) {
	case true:
	{
		if (ui_confirmResetingTurning() == true) {
			terminalConfig.businessSetting.turningRatingsSetting.currentTurn = 0;
			terminalConfig_saveFile();
			showMessageBox(IDS_RESET_TURNING, 0, MB_SUCCESSFULL, TOP, DIALOG_SHOW_ANY_KEY);
		}
	}
	break;
	case false:
	{
	}
	break;
	}
	screen_clear();
	return MF_EXIT;
}
bool font_specialDeviceModel() {
	if (deviceModel == DEVICE_MODEL_S910_MONO) {
		return true;
	}
	else {
		return false;
	}
}

MenuFunction menu_changeSystemDateTime(void) {
	//if (ui_setSystemDateTime()) {
	//	terminalConfig_saveFile();
	//}
	debug_sendToPort(DEBUG_LEVEL_ON_EVENT_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "test", NULL);
	eventManagement_detectTimeConnectToConfigurationServer(NULL, "{firstTimeStatus: true}");
	return MF_EXIT;
}

MenuFunction menu_showDeveloperVersion(void) {
	ui_showDeveloperVersion();
	return MF_EXIT;
}

