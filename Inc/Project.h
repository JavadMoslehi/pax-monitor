#ifndef _PROJECT_H
#define _PROJECT_H
//=============================================================================================================
#include <stdbool.h>
#include "../Inc/CommonTypes.h"
#include "../Inc/TerminalConfig.h"
#include "../Inc/Common.h"
#include "../Inc/TagCurrencyTypeAmount.h"
//=============================================================================================================
#define PROJECT_IS_ACTIVE		1
#define PROJECT_IS_NOT_ACTIVE	0
//=============================================================================================================
//#define PROJECT_FUEL_CONFIG_FILE_NAME									
//#define PROJECT_SHARING_CONFIG_FILE_NAME								
//#define PROJECT_CHARITY_CONFIG_FILE_NAME														
//#define PROJECT_PURCHASE_WITH_CONSTANT_LENGTH_ID_CONFIG_FILE_NAME		
//#define PROJECT_TERME_CARD_CONFIG_FILE_NAME								
//#define PROJECT_PAYMENT_SERVICE_CONFIG_FILE_NAME						
//#define CONFIG_FILE_NAME							
//=================================================================================================================================
#define PROJECT_FIXED_AMOUNT_ALGORITHM_TYPE_VALUE										""
#define PROJECT_SPECIAL_SERVICES_ISACO_ALGORITHM_TYPE_VALUE								"1"
#define PROJECT_PURCHASE_WITH_ID_WITHOUT_PRINTING_PURCHASE_ID_ALGORITHM_TYPE_VALUE		"2"
#define PROJECT_NOOR_INSTITUTE_ALGORITHM_TYPE_VALUE										"3"
#define PROJECT_BAKERY_ALGORITHM_TYPE_VALUE												"4"
#define PROJECT_FUEL_ALGORITHM_TYPE_VALUE												"5"
#define PROJECT_MAHAN_PURCHASE_WITH_ID_ALGORITHM_TYPE_VALUE								"6"
#define PROJECT_SOBHAN_PURCHASE_WITH_ID_ALGORITHM_TYPE_VALUE							"7"
#define PROJECT_PURCHASE_WTIH_CONSTANT_LENGTH_ID_ALGORITHM_TYPE_VALUE					"8"
#define PROJECT_TERME_CARD_ALGORITHM_TYPE_VALUE											"9"
#define PROJECT_PAYMENT_SERVICE_PURCHASE_WTIH_ID_ALGORITHM_TYPE_VALUE					"10"
#define PROJECT_SUBSIDY_ALGORTIHM_TYPE_VALUE											"11"
#define PROJECT_JAHAD_KALA_ALGORTIHM_TYPE_VALUE											"12"
#define PROJECT_KISH_LOVER_FIRST_MARKET_ALGORTIHM_TYPE_VALUE							"13"
#define PROJECT_KISH_LOVER_SECOND_MARKET_ALGORTIHM_TYPE_VALUE							"14"
//=================================================================================================================================
void project_purchaseWithId_saveFile();
bool project_purchaseWithId_loadFile();
bool project_purchaseWithId_parse();
void project_purchaseWithId_delete();
void project_isaco_saveFile();
bool project_isaco_loadFile();
bool project_isaco_parse();
void project_isaco_delete();
void project_sobhanPurchaseWithId_saveFile();
bool project_sobhanPurchaseWithId_loadFile();
bool project_sobhanPurchaseWithId_parse();
void project_sobhanPurchaseWithId_delete();
bool project_sobhanPurchaseWithId_checkDigit(char* inputString);
void project_mahanPurchaseWithId_saveFile();
bool project_mahanPurchaseWithId_loadFile(void);
bool project_mahanPurchaseWithId_parse();
void project_mahanPurchaseWithId_delete();
//=================================================================================================================================
void project_noorInstitute_saveFile();
bool project_noorInstitute_loadFile(void);
bool project_noorInstitute_parse();
void project_noorInstitute_delete();
//=================================================================================================================================
void project_fuel_saveFile(void);
bool project_fuel_loadFile(void);
bool project_fuel_parse();
void project_fuel_delete();
//=================================================================================================================================
void project_bakery_saveFile(void);
bool project_bakery_loadFile(void);
bool project_bakery_parse();
void project_bakery_delete();
//=================================================================================================================================
void project_fixedAmount_saveFile(void);
bool project_fixedAmount_loadFile(void);
bool project_fixedAmount_parse();
void project_fixedAmount_delete();
//=================================================================================================================================
void project_sharing_saveFile();
bool project_sharing_loadFile(void);
void project_sharing_delete();
void project_charity_saveFile();
bool project_charity_loadFile(void);
void project_charity_delete();
//=================================================================================================================================
void project_purchaseWithConstantLengthId_saveFile();
bool project_purchaseWithConstantLengthId_loadFile();
bool project_purchaseWithConstantLengthId_parse();
void project_purchaseWithConstantLengthId_delete();
//=================================================================================================================================
void project_termeCard_saveFile();
bool project_termeCard_loadFile();
bool project_termeCard_parse();
void project_termeCard_delete();
bool project_termeCard_getStauts();
//=================================================================================================================================
void project_paymentService_saveFile();
bool project_paymentService_loadFile();
bool project_paymentService_parse();
void project_paymentService_delete();
//=================================================================================================================================
void project_subsidy_saveFile();
bool project_subsidy_loadFile();
bool project_subsidy_parse();
void project_subsidy_delete();
int project_subsidy_getStatus();
bool project_subsidy_getSeparatedMenuStatus();
//=================================================================================================================================
unsigned char project_jahadKala_isActive();
unsigned long long project_jahadKala_getCountOfCardPan();
const char*  project_jahadKala_getTerminalId(const char* const inputTrack2);
const char*  project_jahadKala_getMerchantId(const char* const inputTrack2);
bool project_jahadKala_isThisCardTrack2(const char* inputTrack2);
void project_jahadKala_saveFile();
bool project_jahadKala_loadFile();
bool project_jahadKala_parse();
void project_jahadKala_delete();
//=================================================================================================================================
unsigned char project_kishLoverFirstMarket_isActive();
void project_kishLoverFirstMarket_saveFile();
bool project_kishLoverFirstMarket_loadFile();
bool project_kishLoverFirstMarket_parse();
void project_kishLoverFirstMarket_delete();
//=================================================================================================================================
unsigned char project_kishLoverSecondMarket_isActive();
void project_kishLoverSecondMarket_saveFile();
bool project_kishLoverSecondMarket_loadFile();
bool project_kishLoverSecondMarket_parse();
void project_kishLoverSecondMarket_delete();

//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================

#endif


