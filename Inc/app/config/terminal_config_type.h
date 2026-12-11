#ifndef APP_CONFIG_TERMINAL_CONFIG_TYPE_H
#define APP_CONFIG_TERMINAL_CONFIG_TYPE_H

#include "app/config/terminal_business_ids.h"
#include "app/config/terminal_configuration_server.h"
#include "app/config/terminal_tms_server.h"
#include "app/config/sharing.h"
#include "app/config/transaction_setting.h"
#include "app/config/net_setting.h"
#include "app/config/business_setting.h"
#include "app/config/support_setting.h"
#include "app/config/terminal_options.h"
#include "hps/time/hps_datetime_type.h"
#include "app/tx/qr.h"
#include "hal/card/pinpad_setting.h"
#include "hal/device/hardware_specification.h"
#include "hps/base/hps_common.h"

typedef struct {
	//---------------------------------------------------------------------------------------------------------------------
	unsigned char multi_merchant_status;
	//---------------------------------------------------------------------------------------------------------------------
	
	////this can be replace with subLength and if subLength > 0 means multiMerchantStatus
	////is true and if subLength == 0 then multiMerchantStatus is false
	terminal_business_ids_t businessId;//this is for test
	
	//---------------------------------------------------------------------------------------------------------------------
	business_setting businessSetting;
	transaction_setting transactionSetting;
	net_setting netSetting;
	support_setting supportSetting;
	Qr qr;
	pinpad_setting pinpadSetting;
	//---------------------------------------------------------------------------------------------------------------------
	int merchant_password;
	//---------------------------------------------------------------------------------------------------------------------
	hardware_specification hardwareSpecification;
	//---------------------------------------------------------------------------------------------------------------------

	//externaldeviceSetting

	//TransactionSetting
	//MerchantSetting
	//HardwareSetting
	//SoftwareSetting

	//----------------------------------------------------------------------------------------------------------------

	//struct {
	//	struct {
	//		unsigned char beepStatus;
	//		unsigned char backlight;
	//	} keypad;
	//	struct {
	//		struct {
	//			unsigned char highLightStatus;
	//			unsigned char customer;
	//			unsigned char merchant;
	//		} demo;//is displaying reciept
	//		struct {
	//			unsigned char highLightStatus;
	//			unsigned char customer;
	//			unsigned char merchant;
	//		} paper;//is printing reciept
	//	} reciept;
	//} settings;

	//------------------------------------------------------------------------------------------------
	unsigned char menu_status[9 + 1];
	//menuStatus[0] is menu privilege for sale, 0 is active and 1 is deactive 
	//menuStatus[1] is menu privilege for Get Balance, 0 is active and 1 is deactive 
	//menuStatus[2] is menu privilege for Bill payment, 0 is active and 1 is deactive 
	//menuStatus[3] is menu privilege for Charge and topup, 0 is active and 1 is deactive 
	//menuStatus[4] is menu privilege for Sale with Id, 0 is active and 1 is deactive 
	//menuStatus[5] is menu privilege for Fuel, 0 is active and 1 is deactive 
	//menuStatus[6] is menu privilege for 
	//menuStatus[7] is menu privilege for Special services
	//menuStatus[8] is menu privilege for Tashim which is in PAx is vice versa, 0 is deactive and 1 is active
	//--------------------------------------------------------------------------------------------------------

	//--------------------------------------------------------------------------------------------------------
	terminal_options_t options;

	//-----------------------------------------------------------------------------------------------------------------------------

	//-----------------------------------------------------------------------------------------------------------------------------

	//------------------------------------------------------------------------------------------------------------------
	unsigned char pc_pos_connection_type;
	unsigned char pc_pos_status;
	unsigned char external_device;
	unsigned short u_ecr_port;
	//-----------------------------------------------------------------------------------------------------------------------------
	unsigned char reciept_paper_high_light_status;
	unsigned char shift_printing_status;
	//-----------------------------------------------------------------------------------------------------------------------------
	unsigned char key_beep_status;

	unsigned char sleep_status;
	unsigned char two_line_status;
	unsigned char receipt_sign_status;
	//---------------------------------------------------------------------------------------------------------------------
	unsigned int default_back_ground_color;
	unsigned int default_fore_ground_color;
	//---------------------------------------------------------------------------------------------------------------------
	int receipt_sign_lines;
	char additional_data[150];
	char advertising_text[192];
	//---------------------------------------------------------------------------------------------------------------------
	char minimum_amount_for_print[12 + 1];
	bool shift_status;
	char pos_id[12 + 1];
	sharing sharings[5/*1 (for main) + BUSINESS_ID_MAXIMUM_SUB_COUNT*/];
	//--------------------------------------------------------------------------------------------------------------------
	hps_datetime_t localDateTimeToConnectToTms;
	bool today_downloading_status;
	uint8_t tryCount;
	//--------------------------------------------------------------------------------------------------------------------
	terminal_configuration_server_t configuration_server;
	//--------------------------------------------------------------------------------------------------------------------
	char config_update_date_time[12 + 1];
	terminal_tms_server_t tms_server;
	

} terminal_config;

#endif /* APP_CONFIG_TERMINAL_CONFIG_TYPE_H */
