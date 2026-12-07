#include "app/terminal.h"
#include "pal/pal_system.h"
#include "pal/pal_serial.h"
#include "pal/pal_clock.h"
#include "hps/memory/hps_mempool.h"

#include "protocol/monitor_ecd_bridge.h"

bool terminal_checkIsThereAnyTransactionForSending(void) {
	bool bRet = (fexist(FILE_NAME_OF_LAST_TRANSACTION) != -1);
	LOG_DBG(LOG_MOD_TERMINAL, "bRet: %s", string_boolalpha(bRet));
	return bRet;
}
//This function must be analyzed for sending reversal(confirmation or correction)
bool terminal_sendTheRemainingTransaction_withChanges(bool bChangeConnection) {
	int nRead;
	bool bRet = false;
	FileManagement* fileManagement;
	Transaction transaction;
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		bChangeConnection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = fileManagement_openFile(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		nRead = fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction));
		
		if (nRead == sizeof(Transaction)) {
			//---------------------------------------------------------------------------------------------------------------------
			fileManagement_closeFile(fileManagement);
			//---------------------------------------------------------------------------------------------------------------------
			{
				DateTime dateTime;
				terminal_getDateTime(&dateTime);
				if (transaction.gregorianDateTime.day != dateTime.day) {
					transaction_setOkLastTransaction();
					return true;
				}
			}
			//=====================================================================================================================
			switch (transaction.actionCode) {
			case 0:
			//case 8://danger
			//case 16:
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("دریافت موجودی اعتباری", "Merchant Verify Processing"), TR("در حال انجام", "Merchant Verify Processing"));
				if (bRet = transaction_confirmationOfFinancial_send(&transaction, true, bChangeConnection)) {
					transaction_setOkLastTransaction();
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش تایید", "Merchant Verify Success"), TR("تراکنش تایید", "Merchant Verify Success"));
				}
				else {
					//DateTime dt;
					uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("انجام شد", "Merchant Verify Not Done"));
					//terminal_getDateTime(&dt);
					//if (transaction.gregorianDateTime.day != dt.day
					//	&&
					//	transaction.gregorianDateTime.hour >= dt.hour) {
					//
					//	transaction_setOkLastTransaction();//danger
					//}
				}
				return bRet;

			default:
				break;
			}
			//=====================================================================================================================
			switch (transaction.cIsoMsgType) {
			case isoSale:
			//case (-999):
			case isoSalewID:
			case isoSale:
			//case isoNormalCharge:
			//case isoDirectCharge:

				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
				if (bRet = transaction_correctionOfFinancial_send(&transaction, true, bChangeConnection)) {
					transaction_setOkLastTransaction();
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش اصلاحیه", "Merchant Reversal Success"), TR("تراکنش اصلاحیه", "Merchant Reversal Success"));
				}
				else {

					//DateTime dt;
					uiShowDialog(DIALOG_SHOW_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					//uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
					//terminal_getDateTime(&dt);
					//
					//if (transaction.gregorianDateTime.day != dt.day
					//	&&
					//	transaction.gregorianDateTime.hour >= dt.hour) {
					//
					//	////This day
					//// timer_setTimeOut(&transactionReverseTimer, 30001);
					//	//timer_start(&transactionReverseTimer);
					//	transaction_setOkLastTransaction();
					//}
				}
				return bRet;

			default:
				break;
			}
			bRet = true;
			transaction_setOkLastTransaction();//danger
		}
		else {
			bRet = true;
			fileManagement_closeFile(fileManagement);
			transaction_setOkLastTransaction();//danger
		}
	}
	else {
		bRet = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	return bRet;
}

bool terminal_sendTheRemainingTransaction_1(bool bChangeConnection) {
	int nRead;
	bool bRet = false;
	FileManagement* fileManagement =(FileManagement*) NULL;
	Transaction transaction = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		bChangeConnection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = fileManagement_openFile(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		nRead = fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction));
		fileManagement_closeFile(fileManagement);
		if (nRead == sizeof(Transaction)) {
			//=====================================================================================================================
			DateTime currentDateTime;
			terminal_getDateTime(&currentDateTime);
			//=====================================================================================================================
			switch (transaction.actionCode) {
			case 0://if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
				//case 8://danger
				//case 16:
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("دریافت موجودی اعتباری", "Merchant Verify Processing"), TR("در حال انجام", "Merchant Verify Processing"));
				if (bRet = transaction_confirmationOfFinancial_send(&transaction, true, bChangeConnection)) {
					transaction_setOkLastTransaction();
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش تایید", "Merchant Verify Success"), TR("تراکنش تایید", "Merchant Verify Success"));
				}
				else {
					uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("انجام شد", "Merchant Verify Not Done"));
					if (transaction.gregorianDateTime.day != currentDateTime.day
						&&
						transaction.gregorianDateTime.hour >= currentDateTime.hour) {
						
						//transaction_setOkLastTransaction();//danger

					}
				}
				return bRet;

			default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
				break;
			}
			//=====================================================================================================================
			switch (transaction.cIsoMsgType) {
			case isoSale:
				//case (-999):
			case isoSalewID:
			case isoSale:
			//case isoNormalCharge:
			//case isoDirectCharge:
			case isoSale:
			case isoSale:
			case isoSale:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
				LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: %d", (int)(transaction.cIsoMsgType));
#endif
				uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
				if (bRet = transaction_correctionOfFinancial_send(&transaction, true, bChangeConnection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in if");
#endif
					transaction_setOkLastTransaction();
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش اصلاحیه", "Merchant Reversal Success"), TR("تراکنش اصلاحیه", "Merchant Reversal Success"));
				}
				else {
					uiShowDialog(DIALOG_SHOW_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
					//uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in else");
#endif
					if (transaction.gregorianDateTime.day != currentDateTime.day) {
					
						//timer_setTimeOut(&transactionReverseTimer, 30001);
						//timer_start(&transactionReverseTimer);


						transaction_setOkLastTransaction();
						bRet = true;
					}
				}
				return bRet;
			default:
				break;
			}
			bRet = true;
			transaction_setOkLastTransaction();//danger
		}
		else {
			bRet = true;
			transaction_setOkLastTransaction();//danger
		}
	}
	else {
		bRet = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	return bRet;
}

ConnectionConfig getConnectionConfig() {

	ConnectionConfig connectionConfig;

	switch (terminalConfig_getConnectionType()) {
	case CONNECTION_TYPE_GPRS:
	{
		strcpy(connectionConfig.netSetting.gprs.hostIP, terminalConfig.netSetting.gprs.hostIP);
		connectionConfig.netSetting.gprs.hostPort = terminalConfig.netSetting.gprs.hostPort;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		strcpy(connectionConfig.netSetting.hdlc.telephoneNumber1, terminalConfig.netSetting.hdlc.telephoneNumber1);
		strcpy(connectionConfig.netSetting.hdlc.telephoneNumber2, terminalConfig.netSetting.hdlc.telephoneNumber2);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		strcpy(connectionConfig.netSetting.lan.hostIP, terminalConfig.netSetting.lan.hostIP);
		connectionConfig.netSetting.lan.hostPort = terminalConfig.netSetting.lan.hostPort;
	}
	break;
	case CONNECTION_TYPE_WIFI:
	{
		strcpy(connectionConfig.netSetting.wifi.localIP, terminalConfig.netSetting.wifi.localIP);
		connectionConfig.netSetting.wifi.localPort = terminalConfig.netSetting.wifi.localPort;
	}
	break;
	default:
		break;
	}
	strcpy(connectionConfig.saleAndBalancetpdu, getSaleAndBalanceTpdu());
	return connectionConfig;
}
void setConnectionConfig(ConnectionConfig connectionConfig) {

	switch (terminalConfig_getConnectionType())
	{
	case CONNECTION_TYPE_GPRS:
	case CONNECTION_TYPE_WIFI:
	{
		strcpy(terminalConfig.netSetting.gprs.hostIP, connectionConfig.netSetting.gprs.hostIP);
		terminalConfig.netSetting.gprs.hostPort = connectionConfig.netSetting.gprs.hostPort;
	}
	break;
	case CONNECTION_TYPE_HDLC:
	{
		strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, connectionConfig.netSetting.hdlc.telephoneNumber1);
		strcpy(terminalConfig.netSetting.hdlc.telephoneNumber2, connectionConfig.netSetting.hdlc.telephoneNumber2);
	}
	break;
	case CONNECTION_TYPE_LAN:
	{
		strcpy(terminalConfig.netSetting.lan.hostIP, connectionConfig.netSetting.lan.hostIP);
		terminalConfig.netSetting.lan.hostPort = connectionConfig.netSetting.lan.hostPort;
	}
	break;
	//case CONNECTION_TYPE_WIFI:
	//{
	//	strcpy(terminalConfig.netSetting.wifi.localIP, connectionConfig.netSetting.wifi.localIP);
	//	terminalConfig.netSetting.wifi.localPort = connectionConfig.netSetting.wifi.localPort;
	//}
	//break;
	default: {}
		   break;
	}
	setSaleAndBalanceTpdu(connectionConfig.saleAndBalancetpdu);
}



bool terminal_sendTheRemainingTransaction(bool bChangeConnection) {
	int nRead;

	ConnectionConfig defaultNetSetting = getConnectionConfig();

	bool bRet = false;
	FileManagement* fileManagement =(FileManagement*) NULL;
	Transaction transaction = { 0 };
	//-----------------------------------------------------------------------------------------------------------------------------
	if (deviceModel == DEVICE_MODEL_S910_COLOR) {
		bChangeConnection = false;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	fileManagement = fileManagement_openFile(FILE_NAME_OF_LAST_TRANSACTION);
	if (fileManagement) {
		nRead = fileManagement_readFromFile(fileManagement, &transaction, sizeof(Transaction));
		fileManagement_closeFile(fileManagement);
		if (nRead == sizeof(Transaction)) {
			if (transaction.testStatus==true) {

				ConnectionConfig testUnitNetSetting;
				//=====================================================================================================================
				// if (confirmationOfInputFinancialTransaction.testStatus == true) {
				extern ConnectionConfig getTestUnitconnectionConfig();
				testUnitNetSetting = getTestUnitconnectionConfig();
				setConnectionConfig(testUnitNetSetting);

				/*switch (terminalConfig_getConnectionType())
				{
				case CONNECTION_TYPE_GPRS:
				{
					strcpy(hostIp, terminalConfig.netSetting.gprs.hostIP);
					hostport = terminalConfig.netSetting.gprs.hostPort;

					strcpy(terminalConfig.netSetting.gprs.hostIP, "185.79.63.100");
					terminalConfig.netSetting.gprs.hostPort = 17777;
				}
				break;
				case CONNECTION_TYPE_HDLC:
				{
					strcpy(phonenumber1, terminalConfig.netSetting.hdlc.telephoneNumber1);
					strcpy(phonenumber2, terminalConfig.netSetting.hdlc.telephoneNumber2);

					strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, "23059");
					strcpy(terminalConfig.netSetting.hdlc.telephoneNumber1, "23069");
				}
				break;
				case CONNECTION_TYPE_LAN:
				{
					strcpy(hostIp, terminalConfig.netSetting.lan.hostIP);
					hostport = terminalConfig.netSetting.lan.hostPort;

					strcpy(terminalConfig.netSetting.lan.hostIP, "185.79.63.100");
					terminalConfig.netSetting.lan.hostPort = 17777;
				}
				break;
				case CONNECTION_TYPE_WIFI:
				{
					strcpy(hostIp, terminalConfig.netSetting.wifi.localIP);
					hostport = terminalConfig.netSetting.wifi.localPort;

					strcpy(terminalConfig.netSetting.wifi.localIP, "185.79.63.100");
					terminalConfig.netSetting.wifi.localPort = 17777;
				}
				break;
				default:
					break;
				}*/
				//strcpy(tpdu, terminalConfig.transactionSetting.tpdu.saleAndBalance);
				//hex2bin(terminalConfig.transactionSetting.tpdu.saleAndBalance, "60010C0001", 6);
				//=====================================================================================================================
				DateTime currentDateTime;
				terminal_getDateTime(&currentDateTime);
				//=====================================================================================================================
				switch (transaction.actionCode) {
				case 0:
					//if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
					//case 8://danger
					//case 16:
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("دریافت موجودی اعتباری", "Merchant Verify Processing"), TR("در حال انجام", "Merchant Verify Processing"));
					if (bRet = transaction_confirmationOfFinancial_send(&transaction, true, bChangeConnection)) {
						transaction_setOkLastTransaction();
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش تایید", "Merchant Verify Success"), TR("تراکنش تایید", "Merchant Verify Success"));
					}
					else {
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("انجام شد", "Merchant Verify Not Done"));
						if (transaction.gregorianDateTime.day != currentDateTime.day
							&&
							transaction.gregorianDateTime.hour >= currentDateTime.hour) {

							//transaction_setOkLastTransaction();//danger

						}
					}
					setConnectionConfig(defaultNetSetting);
					return bRet;

				default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
					break;
				}
				//=====================================================================================================================
				switch (transaction.cIsoMsgType) {
				case isoSale:
				case isoSale:
					//case (-999):
				case isoSalewID:
				case isoSale:
					//case isoNormalCharge:
					//case isoDirectCharge:
				case isoSale:
				case isoSale:
				case isoSale:
				{
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: %d", (int)(transaction.cIsoMsgType));
#endif
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
					if (bRet = transaction_correctionOfFinancial_send(&transaction, true, bChangeConnection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in if");
#endif
						transaction_setOkLastTransaction();
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش اصلاحیه", "Merchant Reversal Success"), TR("تراکنش اصلاحیه", "Merchant Reversal Success"));
					}
					else {
						uiShowDialog(DIALOG_SHOW_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
						//uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in else");
#endif
						if (transaction.gregorianDateTime.day != currentDateTime.day) {

							//timer_setTimeOut(&transactionReverseTimer, 30001);
							//timer_start(&transactionReverseTimer);


							transaction_setOkLastTransaction();
							bRet = true;
						}
					}
					setConnectionConfig(defaultNetSetting);
					return bRet;
				}
				default:
					break;
				}
				bRet = true;
				transaction_setOkLastTransaction();//danger
			}
			else {
				//=====================================================================================================================
				DateTime currentDateTime;
				terminal_getDateTime(&currentDateTime);
				//=====================================================================================================================
				switch (transaction.actionCode) {
				case 0://if transaction.actionCode == 0 means transaction has been successful and must be send 0220 message
					//case 8://danger
					//case 16:
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("دریافت موجودی اعتباری", "Merchant Verify Processing"), TR("در حال انجام", "Merchant Verify Processing"));
					if (bRet = transaction_confirmationOfFinancial_send(&transaction, true, bChangeConnection)) {
						transaction_setOkLastTransaction();
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش تایید", "Merchant Verify Success"), TR("تراکنش تایید", "Merchant Verify Success"));
					}
					else {
						uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("انجام شد", "Merchant Verify Not Done"));
						if (transaction.gregorianDateTime.day != currentDateTime.day
							&&
							transaction.gregorianDateTime.hour >= currentDateTime.hour) {

							//transaction_setOkLastTransaction();//danger

						}
					}
					setConnectionConfig(defaultNetSetting);
					return bRet;

				default://if transaction.actionCode != 0 means transaction has not been successful and must be send 0400 message
					break;
				}
				//=====================================================================================================================
				switch (transaction.cIsoMsgType) {
				case isoSale:
				case isoSale:
					//case (-999):
				case isoSalewID:
				case isoSale:
					//case isoNormalCharge:
					//case isoDirectCharge:
				case isoSale:
				case isoSale:
				case isoSale:
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
					LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() transaction.cIsoMsgType: %d", (int)(transaction.cIsoMsgType));
#endif
					uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تائید می کنید", "Merchant Reversal Processing"), TR("در حال انجام", "Merchant Reversal Processing"));
					if (bRet = transaction_correctionOfFinancial_send(&transaction, true, bChangeConnection)) {
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in if");
#endif
						transaction_setOkLastTransaction();
						uiShowDialog(DIALOG_SHOW_NO_SLEEP, 2, TR("تراکنش اصلاحیه", "Merchant Reversal Success"), TR("تراکنش اصلاحیه", "Merchant Reversal Success"));
					}
					else {
						uiShowDialog(DIALOG_SHOW_SLEEP, 2, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"), TR("تراکنش با موفقیت", "Response Code Transaction Not Done Successful 93 90"));
						//uiShowDialog(DIALOG_SHOW_SLEEP, 1, TR("تعداد شارژ مورددرخواست:", "Merchant Reversal Not Done"));
#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
						LOG_DBG(LOG_MOD_TERMINAL, "terminal_sendTheRemainingTransaction() in else");
#endif
						if (transaction.gregorianDateTime.day != currentDateTime.day) {

							//timer_setTimeOut(&transactionReverseTimer, 30001);
							//timer_start(&transactionReverseTimer);


							transaction_setOkLastTransaction();
							bRet = true;
						}
					}
					return bRet;
				default:
					break;
				}
				bRet = true;
				transaction_setOkLastTransaction();//danger
			}
		}
		else {
			bRet = true;
			transaction_setOkLastTransaction();//danger
		}
	}
	else {
		bRet = true;
	}
	//-----------------------------------------------------------------------------------------------------------------------------
	setConnectionConfig(defaultNetSetting);
	return bRet;
}
void terminal_confirmationOfFinancial_send(Transaction* inputFinancialTransaction) {
	switch (inputFinancialTransaction->cIsoMsgType) {
	case isoSale:
	case isoSalewID:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	case isoSale:
	{
		LOG_MARK(LOG_MOD_CUSTOMER);
		unsigned char i = 0;
		bool result = false;
		ui_ShowDoingVerify();
		result = transaction_confirmationOfFinancial_send(inputFinancialTransaction, false, true);
		if (result == false) {
			result = transaction_confirmationOfFinancial_send(inputFinancialTransaction, false, true);
			if (result == false) {

				ui_ShowVerifyNotDone();
				timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
				timer_start(&transactionReverseTimer);
			}
			else {
				transaction_setOkLastTransaction();
				ui_ShowVerifySuccessful();
			}
		}
		else {

			transaction_setOkLastTransaction();
			ui_ShowVerifySuccessful();
		}
		timer_createDelay(500);
	}
	break;
	case isoNormalCharge:
	{
	//	ui_ShowDoingVerify();
	//	if (transaction_confirmationOfFinancial_send(inputFinancialTransaction, false, true)) {
	//		transaction_setOkLastTransaction();
	//		ui_ShowVerifySuccessful();
	//	}
	//	else {
	//		ui_ShowVerifyNotDone();
	//		timer_setTimeOut(&transactionReverseTimer, 3 MINUTES);
	//		timer_start(&transactionReverseTimer);
	//	}
	//	timer_createDelay(500);
	}
	break;
	default:
		break;
	}
}
unsigned char terminal_isSuccessfulSendingRemainTransaction() {
	unsigned char remainTransactionStatus = false;
	if (terminal_checkIsThereAnyTransactionForSending()) {
		int i;
		remainTransactionStatus = true;
		for (i = 0; i < 3; i++) {
			if (terminal_sendTheRemainingTransaction(true)) {
				transaction_setOkLastTransaction();
				timer_createDelay(500);
				remainTransactionStatus = false;
				break;
			}
		}
	}
	if (remainTransactionStatus == true) {
		return false;
	} else {
		return true;
	}
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
