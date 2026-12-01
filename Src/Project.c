#include "../Inc/Project.h"

ProjectOfCharity                    projectOfCharity[5];
ProjectOfFixedAmounts               projectOfFixedAmounts;
ProjectOfSobhanSaleId               projectOfSobhanSaleId;
ProjectOfMahanSaleId                projectOfMahanSaleId;
ProjectOfSpecialServicesIsaco       projectOfSpecialServicesIsaco;
ProjectOfPurchaseWithId             projectOfPurchaseWithId;
ProjectOfNoorInstitute              projectOfNoorInstitute;
ProjectOfBakery                     projectOfBakery;
ProjectOfFuel                       projectOfFuel;
ProjectOfPurchaseWtihConstantLengthId projectOfPurchaseWtihConstantLengthId;
ProjectOfTermeCard                  projectOfTermeCard;
ProjectOfPaymentService             projectOfPaymentService;
CharityType                         charityType;




//=================================================================================================================================
#define PROJECT_SOBHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME				"SobhanConfigFile"
#define PROJECT_MAHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME					"MahanConfigFile"
#define PROJECT_FIXED_AMOUNT_CONFIG_FILE_NAME							"FixAmountConfigFile"
#define PROJECT_NOOR_INSTITUTE_CONFIG_FILE_NAME							"NoorInstituteConfigFile"
#define PROJECT_BAKERY_CONFIG_FILE_NAME									"BakeryConfigFile"
#define PROJECT_FUEL_CONFIG_FILE_NAME									"FuelConfigFile"
#define PROJECT_SHARING_CONFIG_FILE_NAME								"TashimConfigFile"
#define PROJECT_CHARITY_CONFIG_FILE_NAME								"CharityConfigFile"
#define PROJECT_SPECIAL_SERVICES_CONFIG_FILE_NAME						"SpecialServicesConfigFile"
#define PROJECT_PURCHASE_WITH_ID_CONFIG_FILE_NAME						"PurchaseWithIdConfigFile"
#define PROJECT_PURCHASE_WITH_CONSTANT_LENGTH_ID_CONFIG_FILE_NAME		"ConstPurchaseWithIdConfigFile"
#define PROJECT_TERME_CARD_CONFIG_FILE_NAME								"TermeCardConfigFile"
#define PROJECT_PAYMENT_SERVICE_CONFIG_FILE_NAME						"PaymentServiceConfigFile"
#define PROJECT_SUBSIDY_CONFIG_FILE_NAME								"SubsidyConfigFile"
#define PROJECT_JAHAD_KALA_CONFIG_FILE_NAME								"JahadKalaConfigFile"
#define PROJECT_KISH_LOVER_FIRST_MARKET_CONFIG_FILE_NAME				"KishLoverFirstMarketConfigFile"
#define PROJECT_KISH_LOVER_SECOND_MARKET_CONFIG_FILE_NAME				"KishLoverSecondMarketConfigFile"
//=================================================================================================================================


//=================================================================================================================================
void project_purchaseWithId_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_PURCHASE_WITH_ID_CONFIG_FILE_NAME);

	if ((fileManagement = fileManagement_createFile(PROJECT_PURCHASE_WITH_ID_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfPurchaseWithId, sizeof(projectOfPurchaseWithId));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_purchaseWithId_loadFile() {
	FileManagement* fileManagement = (FileManagement*)NULL;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_PURCHASE_WITH_ID_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfPurchaseWithId, sizeof(projectOfPurchaseWithId)) == sizeof(projectOfPurchaseWithId)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfPurchaseWithId, 0, sizeof(projectOfPurchaseWithId) * 1);
	}
	return bRead;
}
bool project_purchaseWithId_parse() {
	//=============================================================================================
	char algorithmType[10];
	char algorithmData[100] = { 0 };
	//=============================================================================================
	memset(&projectOfPurchaseWithId, 0, sizeof(projectOfPurchaseWithId));
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		//algorithmType = atoi(algorithmTypeString);
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//=============================================================================================
	if (atoi(algorithmType) != 0) {
		projectOfPurchaseWithId.status = ALGORITHM_TYPE_IS_EXIST;
		projectOfPurchaseWithId.type = atoi(algorithmType);
		strcpy(projectOfPurchaseWithId.data, algorithmData);
	}
	else {
		projectOfPurchaseWithId.status = ALGORITHM_TYPE_IS_NOT_EXIST;
	}
	//=============================================================================================
	project_purchaseWithId_saveFile();
	//=============================================================================================
	return true;
}
void project_purchaseWithId_delete() {
	memset(&projectOfPurchaseWithId, NULL, sizeof(projectOfPurchaseWithId));
	fileManagement_deleteFileByName(PROJECT_PURCHASE_WITH_ID_CONFIG_FILE_NAME);
}

//=================================================================================================================================


void project_isaco_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_SPECIAL_SERVICES_CONFIG_FILE_NAME);

	if ((fileManagement = fileManagement_createFile(PROJECT_SPECIAL_SERVICES_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfSpecialServicesIsaco, sizeof(projectOfSpecialServicesIsaco));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_isaco_loadFile() {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_SPECIAL_SERVICES_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfSpecialServicesIsaco, sizeof(projectOfSpecialServicesIsaco)) == sizeof(projectOfSpecialServicesIsaco)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfSpecialServicesIsaco, 0, sizeof(projectOfSpecialServicesIsaco) * 1);
	}
	return bRead;
}
bool project_isaco_parse() {
	//=============================================================================================
	char algorithmType[10];
	char algorithmData[100] = { 0 };
	//=============================================================================================
	memset(&projectOfSpecialServicesIsaco, 0, sizeof(projectOfSpecialServicesIsaco));
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		//algorithmType = atoi(algorithmTypeString);
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//=============================================================================================
	if (atoi(algorithmType) != 0) {
		projectOfSpecialServicesIsaco.status = ALGORITHM_TYPE_IS_EXIST;
		projectOfSpecialServicesIsaco.type = atoi(algorithmType);
		//strcpy(projectOfSpecialServicesIsaco.data, algorithmData);
	}
	else {
		projectOfSpecialServicesIsaco.status = ALGORITHM_TYPE_IS_NOT_EXIST;
	}
	//=============================================================================================================================
	project_isaco_saveFile();
	//=============================================================================================================================


	return true;
}
void project_isaco_delete() {
	memset(&projectOfSpecialServicesIsaco, NULL, sizeof(projectOfSpecialServicesIsaco));
	fileManagement_deleteFileByName(PROJECT_SPECIAL_SERVICES_CONFIG_FILE_NAME);
}


//=================================================================================================================================
void project_sobhanPurchaseWithId_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_SOBHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME);

	if ((fileManagement = fileManagement_createFile(PROJECT_SOBHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfSobhanSaleId, sizeof(projectOfSobhanSaleId));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_sobhanPurchaseWithId_loadFile() {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_SOBHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfSobhanSaleId, sizeof(projectOfSobhanSaleId)) == sizeof(projectOfSobhanSaleId)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfSobhanSaleId, 0, sizeof(projectOfSobhanSaleId) * 1);
	}
	return bRead;
}
bool project_sobhanPurchaseWithId_parse() {
	int beginOfData = 0;
	char tmp[10] = { 0 };
	char* algorithmTypeString;
	int algorithmTypeValue;
	//=============================================================================================
	memset(&projectOfSobhanSaleId, 0, sizeof(projectOfSobhanSaleId));
	//=============================================================================================
	algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, tmp, '|');
	//=============================================================================================
	algorithmTypeValue = atoi(algorithmTypeString);
	if (algorithmTypeValue != 0) {
		projectOfSobhanSaleId.status = ALGORITHM_TYPE_IS_EXIST;
		projectOfSobhanSaleId.count = 1;
		projectOfSobhanSaleId.value = algorithmTypeValue;
	}
	else {
		projectOfSobhanSaleId.status = ALGORITHM_TYPE_IS_NOT_EXIST;
		projectOfSobhanSaleId.count = 0;
		projectOfSobhanSaleId.value = 0;
	}
	//=============================================================================================
	project_sobhanPurchaseWithId_saveFile();
	//=============================================================================================
	return true;
}
void project_sobhanPurchaseWithId_delete() {
	memset(&projectOfSobhanSaleId, NULL, sizeof(projectOfSobhanSaleId));
	fileManagement_deleteFileByName(PROJECT_SOBHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME);
}
bool project_sobhanPurchaseWithId_checkDigit(char* inputString) {
	int integerOfSaleId = atoi(inputString);
	char digitsOfIntegerOfSaleId[7];
	//==================================================================================================================
	char calculatedCheckDigits;
	char theFirstTwoDigitsOfTheSaleID;
	//==================================================================================================================
	{
		unsigned int sumation = 0;
		//==================================================================================================================	
		memset(digitsOfIntegerOfSaleId, 0, sizeof(digitsOfIntegerOfSaleId));
		digitsOfIntegerOfSaleId[6] = (integerOfSaleId % 10000000) / 1000000;
		digitsOfIntegerOfSaleId[5] = (integerOfSaleId % 1000000) / 100000;
		digitsOfIntegerOfSaleId[4] = (integerOfSaleId % 100000) / 10000;
		digitsOfIntegerOfSaleId[3] = (integerOfSaleId % 10000) / 1000;
		digitsOfIntegerOfSaleId[2] = (integerOfSaleId % 1000) / 100;
		digitsOfIntegerOfSaleId[1] = (integerOfSaleId % 100) / 10;
		digitsOfIntegerOfSaleId[0] = (integerOfSaleId % 10) / 1;
		//==================================================================================================================
		{
			char digitsWeight[5] = { 8, 7, 6, 5, 4 };
			int i;
			for (i = 0; i < 5; i++) {
				int result = digitsOfIntegerOfSaleId[i + 2] * digitsWeight[i];
				sumation += result;
			}
		}
		//==================================================================================================================
		calculatedCheckDigits = sumation % 99;
	}
	//==================================================================================================================
	{
		theFirstTwoDigitsOfTheSaleID = (digitsOfIntegerOfSaleId[1] * 10) + digitsOfIntegerOfSaleId[0];
	}
	//==================================================================================================================
	return (theFirstTwoDigitsOfTheSaleID == calculatedCheckDigits);
}

//=================================================================================================================================
void project_mahanPurchaseWithId_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_MAHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_MAHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfMahanSaleId, sizeof(projectOfMahanSaleId));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_mahanPurchaseWithId_loadFile(void) {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_MAHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfMahanSaleId, sizeof(projectOfMahanSaleId)) == sizeof(projectOfMahanSaleId)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfMahanSaleId, 0, sizeof(projectOfMahanSaleId) * 1);
	}
	return bRead;
}
bool project_mahanPurchaseWithId_parse() {
	//=============================================================================================
	char algorithmType[10];
	char algorithmData[100] = { 0 };
	//=============================================================================================
	memset(&projectOfMahanSaleId, 0, sizeof(projectOfMahanSaleId));
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		//algorithmType = atoi(algorithmTypeString);
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//=============================================================================================
	if (atoi(algorithmType) != 0) {
		projectOfMahanSaleId.status = ALGORITHM_TYPE_IS_EXIST;
		strcpy(projectOfMahanSaleId.saleId, algorithmData);
	}
	else {
		projectOfMahanSaleId.status = ALGORITHM_TYPE_IS_NOT_EXIST;
	}
	//=============================================================================================
	project_mahanPurchaseWithId_saveFile();
	//=============================================================================================
	return true;
}
void project_mahanPurchaseWithId_delete() {
	memset(&projectOfMahanSaleId, NULL, sizeof(projectOfMahanSaleId));
	fileManagement_deleteFileByName(PROJECT_MAHAN_PURCHASE_WITH_ID_CONFIG_FILE_NAME);
}
//=================================================================================================================================
void project_noorInstitute_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_NOOR_INSTITUTE_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_NOOR_INSTITUTE_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfNoorInstitute, sizeof(projectOfNoorInstitute));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_noorInstitute_loadFile(void) {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_NOOR_INSTITUTE_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfNoorInstitute, sizeof(projectOfNoorInstitute)) == sizeof(projectOfNoorInstitute)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}

	if (false == bRead) {
		memset(&projectOfNoorInstitute, 0, sizeof(projectOfNoorInstitute) * 1);
	}
	return bRead;
}
bool project_noorInstitute_parse() {
	int i = 0;
	int j = 0;
	char input[50 + 1];
	char output[50][/*6*/8 + 1];
	char splitCharacter = '|';
	int numberOfBins;
	int algorithmTypeValue;
	//========================================================================================================
	memset(&input[0], 0, 50 + 1);
	memset(&output[0], 0, 50 + 1);
	//========================================================================================================
	memset(&projectOfNoorInstitute, 0, sizeof(projectOfNoorInstitute));
	//========================================================================================================
	string_splitStringByCharacterAndIndex(output[i], terminalConfig.additionalData, i, splitCharacter);
	algorithmTypeValue = atoi(output[i]);
	i++;
	//========================================================================================================
	string_splitStringByCharacterAndIndex(output[i], terminalConfig.additionalData, i, splitCharacter);
	numberOfBins = atoi(output[1]);
	i++;
	//========================================================================================================
	for (j = 0; j < numberOfBins; j++) {
		string_splitStringByCharacterAndIndex(output[i], terminalConfig.additionalData, i, splitCharacter);
		i++;
	}
	//========================================================================================================
	if (algorithmTypeValue != 0) {
		projectOfNoorInstitute.status = ALGORITHM_TYPE_IS_EXIST;
		projectOfNoorInstitute.type = algorithmTypeValue;
		projectOfNoorInstitute.numberOfBins = numberOfBins;
		for (j = 0; j < numberOfBins; j++) {
			strncpy(projectOfNoorInstitute.data[j], output[j + 2], strlen(output[j + 2]));
		}
	}
	else {
		projectOfNoorInstitute.status = ALGORITHM_TYPE_IS_NOT_EXIST;
		projectOfNoorInstitute.type = 0;
		projectOfNoorInstitute.numberOfBins = 0;
		memset(&projectOfNoorInstitute.data[0], 0, 50);
	}
	//=========================================================================

#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_CUSTOMER, "algorithmTypeForNoorInstitute.status: %d", (int)(projectOfNoorInstitute.status));
	LOG_DBG(LOG_MOD_CUSTOMER, "algorithmTypeForNoorInstitute.type: %d", (int)(projectOfNoorInstitute.type));
	LOG_DBG(LOG_MOD_CUSTOMER, "algorithmTypeForNoorInstitute.numberOfBins: %d", (int)(projectOfNoorInstitute.numberOfBins));
	int k = 0;
	for (k = 0; k < (projectOfNoorInstitute.numberOfBins); k++) {
		LOG_DBG(LOG_MOD_CUSTOMER, "algorithmTypeForNoorInstitute.data[%d]: %s", (int)(k), (const char*)(projectOfNoorInstitute.data[k]));
	}
#endif 


	//=========================================================================
	project_noorInstitute_saveFile();
	return true;
}
void project_noorInstitute_delete() {
	memset(&projectOfNoorInstitute, NULL, sizeof(projectOfNoorInstitute));
	fileManagement_deleteFileByName(PROJECT_NOOR_INSTITUTE_CONFIG_FILE_NAME);
}
//=================================================================================================================================
void project_fuel_saveFile(void) {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_FUEL_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_FUEL_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfFuel, sizeof(projectOfFuel));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_fuel_loadFile(void) {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_FUEL_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfFuel, sizeof(projectOfFuel)) == sizeof(projectOfFuel)) {
			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfFuel, 0, sizeof(projectOfFuel) * 1);
	}
	return bRead;
}
bool project_fuel_parse() {
	int i = 0;
	int j = 0;
	char input[50 + 1];
	char output[10 + 1][50];
	char splitCharacter = '|';

	int algorithmTypeValue;
	//========================================================================================================
	memset(&input[0], 0, 50 + 1);
	memset(&output[0], 0, 50 + 1);
	//========================================================================================================
	memset(&projectOfFuel, 0, sizeof(projectOfFuel));
	//========================================================================================================
	string_splitStringByCharacterAndIndex(output[i], terminalConfig.additionalData, i, splitCharacter);
	algorithmTypeValue = atoi(output[i]);
	i++;
	string_splitStringByCharacterAndIndex(output[i], terminalConfig.additionalData, i, splitCharacter);
	//i++;
	//========================================================================================================
	if (algorithmTypeValue != 0) {
		projectOfFuel.status = ALGORITHM_TYPE_IS_EXIST;
		projectOfFuel.type = atoi(output[0]);//algorithmTypeValue;
		strcpy(projectOfFuel.nozzleNumber, output[1]);
	}
	else {
		projectOfFuel.status = ALGORITHM_TYPE_IS_NOT_EXIST;
		projectOfFuel.type = 0;
		memset(projectOfFuel.nozzleNumber, NULL, sizeof(projectOfFuel.nozzleNumber));
	}
	//=========================================================================

#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_CUSTOMER, "projectOfFuel.status: %d, ", (int)(projectOfFuel.status));
	LOG_DBG(LOG_MOD_CUSTOMER, "projectOfFuel.type: %d, ", (int)(projectOfFuel.type));
	LOG_DBG(LOG_MOD_CUSTOMER, "projectOfFuel.nozzleNumber: %s, ", (const char*)(projectOfFuel.nozzleNumber));
#endif

	//=========================================================================
	project_fuel_saveFile();
	return true;
}
void project_fuel_delete() {
	memset(&projectOfFuel, NULL, sizeof(projectOfFuel));
	fileManagement_deleteFileByName(PROJECT_FUEL_CONFIG_FILE_NAME);
}
//=================================================================================================================================
void project_bakery_saveFile(void) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	fileManagement_deleteFileByName(PROJECT_BAKERY_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_BAKERY_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfBakery, sizeof(projectOfBakery));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_bakery_loadFile(void) {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_BAKERY_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfBakery, sizeof(projectOfBakery)) == sizeof(projectOfBakery)) {
			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (false == bRead) {
		memset(&projectOfBakery, 0, sizeof(projectOfBakery) * 1);
	}
	return bRead;
}
bool project_bakery_parse() {
	int i = 0;
	int j = 0;
	char input[50 + 1];
	char output[10 + 1][50];
	char splitCharacter = '|';

	int algorithmTypeValue;
	//========================================================================================================
	memset(&input[0], 0, 50 + 1);
	memset(&output[0], 0, 50 + 1);
	//========================================================================================================
	memset(&projectOfBakery, 0, sizeof(projectOfBakery));
	//========================================================================================================
	string_splitStringByCharacterAndIndex(output[i], terminalConfig.additionalData, i, splitCharacter);
	algorithmTypeValue = atoi(output[i]);
	i++;
	string_splitStringByCharacterAndIndex(output[i], terminalConfig.additionalData, i, splitCharacter);
	//i++;
	//========================================================================================================
	if (algorithmTypeValue != 0) {
		projectOfBakery.status = ALGORITHM_TYPE_IS_EXIST;
		projectOfBakery.type = atoi(output[0]);//algorithmTypeValue;
		projectOfBakery.turnStatus = atoi(output[1]);
		projectOfBakery.currentTurn = 0;
	}
	else {
		projectOfBakery.status = ALGORITHM_TYPE_IS_NOT_EXIST;
		projectOfBakery.type = 0;
		projectOfBakery.turnStatus = 0;
		projectOfBakery.currentTurn = 0;
	}
	//=========================================================================

#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_CUSTOMER, "projectOfBakery.status: %d, ", (int)(projectOfBakery.status));
	LOG_DBG(LOG_MOD_CUSTOMER, "projectOfBakery.type: %d, ", (int)(projectOfBakery.type));
	LOG_DBG(LOG_MOD_CUSTOMER, "projectOfBakery.turnStatus: %d, ", (int)(projectOfBakery.turnStatus));
	LOG_DBG(LOG_MOD_CUSTOMER, "projectOfBakery.currentTurn: %d, ", (int)(projectOfBakery.currentTurn));
#endif 

	//=========================================================================
	project_bakery_saveFile();
	return true;
}
void project_bakery_delete() {
	memset(&projectOfBakery, NULL, sizeof(projectOfBakery));
	fileManagement_deleteFileByName(PROJECT_BAKERY_CONFIG_FILE_NAME);
}
//=================================================================================================================================
void project_fixedAmount_saveFile(void) {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_FIXED_AMOUNT_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_FIXED_AMOUNT_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfFixedAmounts, sizeof(projectOfFixedAmounts));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_fixedAmount_loadFile(void) {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_FIXED_AMOUNT_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfFixedAmounts, sizeof(projectOfFixedAmounts)) == sizeof(projectOfFixedAmounts)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}

	if (false == bRead) {
		memset(&projectOfFixedAmounts, 0, sizeof(projectOfFixedAmounts) * 5);
	}
	return bRead;
}
bool project_fixedAmount_parse() {
	int j = 0;
	int i = 0;
	int beginOfData = 0;
	char tmp[3] = { 0 };
	char* countStr;


	memset(&projectOfFixedAmounts, 0, sizeof(projectOfFixedAmounts));

	countStr = pv_readParam3(terminalConfig.additionalData, 1, tmp, '|');

	beginOfData = strlen(countStr) + strlen("|");

	projectOfFixedAmounts.count = atoi(countStr);

	beginOfData = beginOfData + strlen(countStr);
	//DEBUGDWORD(market.count);



	for (j = 0; j < projectOfFixedAmounts.count; j++) {
		memset(&tmp, 0, sizeof(tmp));
		pv_readParam3(terminalConfig.additionalData + beginOfData, j, tmp, '*');
		memcpy(projectOfFixedAmounts.amount[i], tmp, strlen(tmp));



		if (strlen(projectOfFixedAmounts.amount[j]) == 0) {

			return false;
		}
		if (strlen(projectOfFixedAmounts.amount[j]) >= 12) {

			return false;
		}
		i++;
	}



	project_fixedAmount_saveFile();



	return true;
}
void project_fixedAmount_delete() {
	memset(&projectOfFixedAmounts, 0, sizeof(projectOfFixedAmounts));
	fileManagement_deleteFileByName(PROJECT_FIXED_AMOUNT_CONFIG_FILE_NAME);
}
//=================================================================================================================================
void project_sharing_saveFile() {
	FileManagement* fileManagement = NULL;
	fileManagement_deleteFileByName(PROJECT_SHARING_CONFIG_FILE_NAME);
	fileManagement = fileManagement_createFile(PROJECT_SHARING_CONFIG_FILE_NAME);
	if (fileManagement != NULL) {
		fileManagement_writeInFile(fileManagement, terminalConfig.sharings, ARRAY_LENGTH(terminalConfig.sharings));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_sharing_loadFile(void) {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_SHARING_CONFIG_FILE_NAME)) != NULL) {
		if (fileManagement_readFromFile(fileManagement, terminalConfig.sharings, sizeof(Sharing) * ARRAY_LENGTH(terminalConfig.sharings)) == sizeof(Sharing) * ARRAY_LENGTH(terminalConfig.sharings)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}

	if (false == bRead) {
		memset(&terminalConfig.sharings, 0, ARRAY_LENGTH(terminalConfig.sharings));
	}
	return bRead;
}
void project_sharing_delete() {
	memset(&terminalConfig.sharings, NULL, ARRAY_LENGTH(terminalConfig.sharings));
	fileManagement_deleteFileByName(PROJECT_SHARING_CONFIG_FILE_NAME);
}
//=================================================================================================================================
void project_charity_saveFile() {
	FileManagement* fileManagement = NULL;
	fileManagement_deleteFileByName(PROJECT_CHARITY_CONFIG_FILE_NAME);

	if ( (fileManagement = fileManagement_createFile(PROJECT_CHARITY_CONFIG_FILE_NAME)) != NULL) {
		fileManagement_writeInFile(fileManagement, projectOfCharity, sizeof(ProjectOfCharity) * ARRAY_LENGTH(terminalConfig.sharings));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_charity_loadFile(void) {
	FileManagement* fileManagement;
	bool bRead = false;

	if ((fileManagement = fileManagement_openFile(PROJECT_CHARITY_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, projectOfCharity, sizeof(ProjectOfCharity) * ARRAY_LENGTH(terminalConfig.sharings)) == sizeof(ProjectOfCharity) * ARRAY_LENGTH(terminalConfig.sharings)) {
			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (false == bRead) {
		memset(&projectOfCharity, 0, sizeof(ProjectOfCharity) * ARRAY_LENGTH(terminalConfig.sharings));
	}
	return bRead;
}
void project_charity_delete() {
	memset(&projectOfCharity, NULL, sizeof(projectOfCharity));
	fileManagement_deleteFileByName(PROJECT_CHARITY_CONFIG_FILE_NAME);
}
//=================================================================================================================================
void project_purchaseWithConstantLengthId_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_PURCHASE_WITH_CONSTANT_LENGTH_ID_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_PURCHASE_WITH_CONSTANT_LENGTH_ID_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfPurchaseWtihConstantLengthId, sizeof(projectOfPurchaseWtihConstantLengthId));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_purchaseWithConstantLengthId_loadFile() {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_PURCHASE_WITH_CONSTANT_LENGTH_ID_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfPurchaseWtihConstantLengthId, sizeof(projectOfPurchaseWtihConstantLengthId)) == sizeof(projectOfPurchaseWtihConstantLengthId)) {
			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfPurchaseWtihConstantLengthId, 0, sizeof(projectOfPurchaseWtihConstantLengthId) * 1);
	}
	return bRead;
}
bool project_purchaseWithConstantLengthId_parse() {
	//=============================================================================================
	char algorithmType[10] = { 0 };
	char algorithmData[100] = { 0 };
	//=============================================================================================
	memset(&projectOfPurchaseWtihConstantLengthId, 0, sizeof(projectOfPurchaseWtihConstantLengthId));
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//=========================================================================================================
	memset(&projectOfPurchaseWtihConstantLengthId, 0, sizeof(projectOfPurchaseWtihConstantLengthId));
	//=========================================================================================================
	
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_CUSTOMER, "algorithmType: %s", (const char*)(algorithmType));
	LOG_DBG(LOG_MOD_CUSTOMER, "algorithmData: %s", (const char*)(algorithmData));
#endif
	//=========================================================================================================
	int algorithmTypeValue = atoi(algorithmType);
	if (algorithmTypeValue != 0) {
		projectOfPurchaseWtihConstantLengthId.status = ALGORITHM_TYPE_IS_EXIST;
		projectOfPurchaseWtihConstantLengthId.lengthOfId = atoi(algorithmData);//17;
	}
	else {
		projectOfPurchaseWtihConstantLengthId.status = ALGORITHM_TYPE_IS_NOT_EXIST;
		projectOfPurchaseWtihConstantLengthId.lengthOfId = 0;
	}


	//=========================================================================================================
	project_purchaseWithConstantLengthId_saveFile();
	//=========================================================================================================
	return true;
}
void project_purchaseWithConstantLengthId_delete() {
	memset(&projectOfPurchaseWtihConstantLengthId, NULL, sizeof(projectOfPurchaseWtihConstantLengthId));
	fileManagement_deleteFileByName(PROJECT_PURCHASE_WITH_CONSTANT_LENGTH_ID_CONFIG_FILE_NAME);
}
//=================================================================================================================================
void project_termeCard_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_TERME_CARD_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_TERME_CARD_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfTermeCard, sizeof(projectOfTermeCard));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_termeCard_loadFile() {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_TERME_CARD_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfTermeCard, sizeof(projectOfTermeCard)) == sizeof(projectOfTermeCard)) {
			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfTermeCard, 0, sizeof(projectOfTermeCard) * 1);
	}
	return bRead;
}
bool project_termeCard_parse() {

#ifdef COMMUNICATION_PORT_USB_TRANSMITTING_DATA_IS_ACTIVE
	LOG_DBG(LOG_MOD_CUSTOMER, "Entrance to project_termeCard_parse()");
#endif

	char algorithmType[10] = { 0 };
	char algorithmData[100] = { 0 };
	//=============================================================================================
	memset(&projectOfTermeCard, 0, sizeof(projectOfTermeCard));
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//=========================================================================================================
	memset(&projectOfTermeCard, 0, sizeof(projectOfTermeCard));
	//=========================================================================================================

#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
	LOG_DBG(LOG_MOD_CUSTOMER, "algorithmType: %s", (const char*)(algorithmType));
	LOG_DBG(LOG_MOD_CUSTOMER, "algorithmData: %s", (const char*)(algorithmData));
#endif
	//=========================================================================================================
	int algorithmTypeValue = atoi(algorithmType);
	if (algorithmTypeValue != 0) {
		projectOfTermeCard.status = ALGORITHM_TYPE_IS_EXIST;
		//projectOfTermeCard.type = 9;
	}
	else {
		projectOfTermeCard.status = ALGORITHM_TYPE_IS_NOT_EXIST;
		//projectOfTermeCard.type = 0;
	}


	//=========================================================================================================
	project_termeCard_saveFile();
	//=========================================================================================================
	return true;
}
void project_termeCard_delete() {
	memset(&projectOfTermeCard, NULL, sizeof(projectOfTermeCard));
	fileManagement_deleteFileByName(PROJECT_TERME_CARD_CONFIG_FILE_NAME);
}
bool project_termeCard_getStauts() {
	return projectOfTermeCard.status;
}
//=================================================================================================================================
void project_paymentService_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_PAYMENT_SERVICE_CONFIG_FILE_NAME);

	if ((fileManagement = fileManagement_createFile(PROJECT_PAYMENT_SERVICE_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfPaymentService, sizeof(projectOfPaymentService));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_paymentService_loadFile() {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_PAYMENT_SERVICE_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfPaymentService, sizeof(projectOfPaymentService)) == sizeof(projectOfPaymentService)) {
			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfPaymentService, 0, sizeof(projectOfPaymentService) * 1);
	}
	return bRead;
}
bool project_paymentService_parse() {
	//=============================================================================================
	char algorithmType[10];
	char algorithmData[100] = { 0 };
	//=============================================================================================
	memset(&projectOfPaymentService, NULL, sizeof(projectOfPaymentService));
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		//algorithmType = atoi(algorithmTypeString);
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//=============================================================================================
	if (atoi(algorithmType) != 0) {
		projectOfPaymentService.status = ALGORITHM_TYPE_IS_EXIST;
		projectOfPaymentService.type = atoi(algorithmType);
		strcpy(projectOfPaymentService.data, algorithmData);
	}
	else {
		projectOfPaymentService.status = ALGORITHM_TYPE_IS_NOT_EXIST;
	}
	//=============================================================================================
	project_paymentService_saveFile();
	//=============================================================================================
	return true;
}
void project_paymentService_delete() {
	memset(&projectOfPaymentService, NULL, sizeof(projectOfPaymentService));
	fileManagement_deleteFileByName(PROJECT_PAYMENT_SERVICE_CONFIG_FILE_NAME);
}
//=================================================================================================================================
typedef struct {
	int status;
	
	//if separatedMenuStatus varable is true, this service must be active with menu separately
	//else separatedMenuStatus varable is false, this service must be active with menu purchase, which means normal purchase
	//act like when separatedMenuStatus varable is true
	bool separatedMenuStatus;
} ProjectOfSubsidy;
ProjectOfSubsidy projectOfSubsidy;
void project_subsidy_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_SUBSIDY_CONFIG_FILE_NAME);

	if ((fileManagement = fileManagement_createFile(PROJECT_SUBSIDY_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfSubsidy, sizeof(projectOfSubsidy));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_subsidy_loadFile() {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_SUBSIDY_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfSubsidy, sizeof(projectOfSubsidy)) == sizeof(projectOfSubsidy)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfSubsidy, 0, sizeof(projectOfSubsidy) * 1);
	}
	return bRead;
}
bool project_subsidy_parse() {
	//=============================================================================================
	char algorithmType[10];
	char algorithmData[100] = { 0 };
	//=============================================================================================
	memset(&projectOfSubsidy, NULL, sizeof(projectOfSubsidy));
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		//algorithmType = atoi(algorithmTypeString);
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//=============================================================================================
	if (atoi(algorithmType) != 0) {
		projectOfSubsidy.status = ALGORITHM_TYPE_IS_EXIST;
		switch (atoi(algorithmData)) {
		case true:
			projectOfSubsidy.separatedMenuStatus = true;
			break;
		case false:
		default:
			projectOfSubsidy.separatedMenuStatus = false;
			break;
		}
		//projectOfSubsidy.type = atoi(algorithmType);
		//strcpy(projectOfSubsidy.data, algorithmData);
	}
	else {
		projectOfSubsidy.status = ALGORITHM_TYPE_IS_NOT_EXIST;
		memset(&projectOfSubsidy, NULL, sizeof(projectOfSubsidy));
	}
	//=============================================================================================
	project_subsidy_saveFile();
	//=============================================================================================
	return true;
}
void project_subsidy_delete() {
	memset(&projectOfSubsidy, NULL, sizeof(projectOfSubsidy));
	fileManagement_deleteFileByName(PROJECT_SUBSIDY_CONFIG_FILE_NAME);
}
int project_subsidy_getStatus() {
	return projectOfSubsidy.status;
}
bool project_subsidy_getSeparatedMenuStatus() {
	return projectOfSubsidy.separatedMenuStatus;
}
//=================================================================================================================================
#define PROJECT_OF_JAHAD_KALA_MAXIMUM_NUMBER_OF_SUPPORTED_BANKS		BUSINESS_ID_MAXIMUM_SUB_COUNT
//PROJECT_OF_JAHAD_KALA_MAXIMUM_NUMBER_OF_SUPPORTED_BANKS must be set to BUSINESS_ID_MAXIMUM_SUB_COUNT, because
//in this project, each customer's card if is in algorithm data it should be assgin to sub terminalId
//for example if there is 585983|60379973 in algoritm data, every card which starts with 585983 must be assign to sub1 terminalId
//and every card witch starts with 60379973 must be assign to sub2 terminalId

typedef struct {
	unsigned char status;
	unsigned char countOfCardPan;
	char cardPan[PROJECT_OF_JAHAD_KALA_MAXIMUM_NUMBER_OF_SUPPORTED_BANKS][16 + 1];
} ProjectOfJahadKala;
static void jahadKala_setStatus(ProjectOfJahadKala* thisProjectOfJahadKala, unsigned char status) {
	if (thisProjectOfJahadKala == NULL)
		return;
	thisProjectOfJahadKala->status = status;
}
static unsigned char jahadKala_getStatus(ProjectOfJahadKala* thisProjectOfJahadKala) {
	if (thisProjectOfJahadKala == NULL)
		return false;
	return(unsigned char)thisProjectOfJahadKala->status;
}
static void jahadKala_setCountOfCardPan(ProjectOfJahadKala* thisProjectOfJahadKala, unsigned long long countOfCardPan) {
	if (thisProjectOfJahadKala == NULL)
		return;
	//thisProjectOfJahadKala->countOfCardPan =(unsigned char) countOfCardPan;
	thisProjectOfJahadKala->countOfCardPan = countOfCardPan;
}
static unsigned long long jahadKala_getCountOfCardPan(ProjectOfJahadKala* thisProjectOfJahadKala) {
	if (thisProjectOfJahadKala == NULL)
		return 0;
	return(unsigned long long)thisProjectOfJahadKala->countOfCardPan;
}
static void jahadKala_setCardPan(ProjectOfJahadKala* thisProjectOfJahadKala, char* cardPan, unsigned long long cardPanIndex) {
	if (thisProjectOfJahadKala == NULL)
		return;
	if (cardPan == NULL)
		return;
	if (strlen(cardPan) == 0)
		return;
	string_copy(thisProjectOfJahadKala->cardPan[cardPanIndex], ARRAY_LENGTH(thisProjectOfJahadKala->cardPan[cardPanIndex]), cardPan);
}
static char* jahadKala_getCardPan(ProjectOfJahadKala* thisProjectOfJahadKala, unsigned long long cardPanIndex) {
	if (thisProjectOfJahadKala == NULL)
		return (char*)NULL;
	if ((long long)cardPanIndex < 0)
		return (char*)NULL;
	if (cardPanIndex > (thisProjectOfJahadKala->countOfCardPan - 1))
		return(char*)NULL;
	return(char*)thisProjectOfJahadKala->cardPan[cardPanIndex];
}
//--------------------------------------------------------------------------------------------------------
ProjectOfJahadKala projectOfJahadKala;

unsigned char project_jahadKala_isActive() {
	return (jahadKala_getStatus(&projectOfJahadKala) == true);
}
unsigned long long project_jahadKala_getCountOfCardPan() {
	return jahadKala_getCountOfCardPan(&projectOfJahadKala);
}
static char* project_jahadKala_getCardPanByIndex(unsigned long long index) {
	return jahadKala_getCardPan(&projectOfJahadKala, index);
}
bool project_jahadKala_isThisCardTrack2(const char* inputTrack2) {
	if (inputTrack2 == NULL) {
		return false;
	}
	else {
		switch (jahadKala_getStatus(&projectOfJahadKala)) {
		case false:
			break;
		case true:
		{
			unsigned char i = 0;
			for (i = 0; i < project_jahadKala_getCountOfCardPan(); i++) {
				if (strncmp(inputTrack2, project_jahadKala_getCardPanByIndex(i), strlen(project_jahadKala_getCardPanByIndex(i))) == 0) {
#ifdef DEBUG_LEVEL_ON_CUSTOMER 
					LOG_DBG(LOG_MOD_CUSTOMER, "project_jahadKala_isThisCardTrack2() cardPan found");
#endif
					return true;
				}
			}
		}
		break;
		}
		return false;
	}
}

const char* project_jahadKala_getTerminalId(const char* const inputTrack2) {

	if (project_jahadKala_isThisCardTrack2(inputTrack2) == true) {
		int i;
		for ( i = 0; i < project_jahadKala_getCountOfCardPan(); i++) {
			if (strncmp(inputTrack2, projectOfJahadKala.cardPan[i], strlen(projectOfJahadKala.cardPan[i])) == 0) {
#ifdef  DEBUG_LEVEL_ON_CUSTOMER
				LOG_DBG(LOG_MOD_CUSTOMER, "project_jahadKala_getTerminalId(), terminalConfig_getSubTerminalId(%d): %s", (int)(i), (const char*)(terminalConfig_getSubTerminalId(i)));
#endif
				return (const char* const)terminalConfig_getSubTerminalId(i);
			}
		}
	}
	return (const char*)terminalConfig_getMainTerminalId();
}
const char* project_jahadKala_getMerchantId(const char* const inputTrack2) {
	//if (inputTrack2 == NULL) {
	//	return false;
	//}
	return	terminalConfig_getMerchantId(project_jahadKala_getTerminalId(inputTrack2));
}


void project_jahadKala_saveFile() {
	FileManagement* fileManagement;
	fileManagement_deleteFileByName(PROJECT_JAHAD_KALA_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_JAHAD_KALA_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &projectOfJahadKala, sizeof(projectOfJahadKala));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_jahadKala_loadFile() {
	FileManagement* fileManagement;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_JAHAD_KALA_CONFIG_FILE_NAME)) != 0) {
		if (fileManagement_readFromFile(fileManagement, &projectOfJahadKala, sizeof(projectOfJahadKala)) == sizeof(projectOfJahadKala)) {
 
			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		memset(&projectOfJahadKala, 0, sizeof(projectOfJahadKala) * 1);
	}
	return bRead;
}
bool project_jahadKala_parse() {
	//=============================================================================================
	char algorithmType[10] = {0};
	char algorithmData[1024] = { 0 };
	//=============================================================================================
	memset(&projectOfJahadKala, 0, sizeof(projectOfJahadKala));
	//=============================================================================================
	{
		char temporary[1024] = { 0 };
		//=============================================================================================
		pv_readParam3(terminalConfig.additionalData, 0, algorithmType, '|');
		//=============================================================================================
		strcpy(algorithmData, terminalConfig.additionalData + strlen(algorithmType) + strlen("|"));
		//=============================================================================================
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_CUSTOMER, "algorithmType: %s", (const char*)(algorithmType));
		LOG_DBG(LOG_MOD_CUSTOMER, "algorithmData: %s", (const char*)(algorithmData));
#endif	
	}
	//=============================================================================================
	if (atoi(algorithmType) != 0 && strlen(algorithmData) != 0) {
		jahadKala_setStatus(&projectOfJahadKala, true);
		char outputString[100 + 1] = { 0 };
		memset(outputString, 0, sizeof(outputString));
		jahadKala_setCountOfCardPan(&projectOfJahadKala, string_splittedCountsByString(algorithmData, "|"));
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_CUSTOMER, "projectOfJahadKala.countOfCardPan: %d", (int)(jahadKala_getCountOfCardPan(&projectOfJahadKala)));
#endif	
		int i = 0;
		for (i = 0; i < jahadKala_getCountOfCardPan(&projectOfJahadKala); i++){
			memset(outputString, 0, sizeof(outputString));
			jahadKala_setCardPan(
				&projectOfJahadKala,
				string_splittedIndexByString(outputString, ARRAY_LENGTH(outputString), algorithmData, i, "|"),
				i);
		}
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		for (i = 0; i < jahadKala_getCountOfCardPan(&projectOfJahadKala); i++) {
			LOG_DBG(LOG_MOD_CUSTOMER, "projectOfJahadKala.cardBin[%d]: %s", (int)(i), (const char*)(jahadKala_getCardPan(&projectOfJahadKala, i)));
		}
#endif
	}
	else {
		jahadKala_setStatus(&projectOfJahadKala, false);
		memset(&projectOfJahadKala, 0, sizeof(projectOfJahadKala));
	}
	//=============================================================================================
	project_jahadKala_saveFile();
	//=============================================================================================
	return true;
}
void project_jahadKala_delete() {
	memset(&projectOfJahadKala, NULL, sizeof(projectOfJahadKala));
	fileManagement_deleteFileByName(PROJECT_JAHAD_KALA_CONFIG_FILE_NAME);
}
//=================================================================================================================================
typedef struct {
	unsigned char status;
} KishLoverFirstMarket;
KishLoverFirstMarket kishLoverFirstMarket;
void kishLoverFirstMarket_reset(KishLoverFirstMarket* thisKishLoverFirstMarket) {
	memset(thisKishLoverFirstMarket, 0, sizeof(KishLoverFirstMarket));
}
void kishLoverFirstMarket_setStatus(KishLoverFirstMarket* thisKishLoverFirstMarket, unsigned char status) {
	if (thisKishLoverFirstMarket == NULL)
		return;
	thisKishLoverFirstMarket->status = status;
}
unsigned char kishLoverFirstMarket_getStatus(KishLoverFirstMarket* thisKishLoverFirstMarket) {
	if (thisKishLoverFirstMarket == NULL)
		return false;
	return thisKishLoverFirstMarket->status;
}
unsigned char project_kishLoverFirstMarket_isActive() {
	return (kishLoverFirstMarket_getStatus(&kishLoverFirstMarket));
}
void project_kishLoverFirstMarket_saveFile() {
	FileManagement* fileManagement = NULL;
	fileManagement_deleteFileByName(PROJECT_KISH_LOVER_FIRST_MARKET_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_KISH_LOVER_FIRST_MARKET_CONFIG_FILE_NAME)) != 0) {
		fileManagement_writeInFile(fileManagement, &kishLoverFirstMarket, sizeof(kishLoverFirstMarket));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_kishLoverFirstMarket_loadFile() {
	FileManagement* fileManagement= NULL;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_KISH_LOVER_FIRST_MARKET_CONFIG_FILE_NAME)) != NULL) {
		if (fileManagement_readFromFile(fileManagement, &kishLoverFirstMarket, sizeof(kishLoverFirstMarket)) == sizeof(kishLoverFirstMarket)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		kishLoverFirstMarket_reset(&kishLoverFirstMarket);
	}
	return bRead;
}
bool project_kishLoverFirstMarket_parse() {
	//=============================================================================================
	char algorithmType[10];
	char algorithmData[1000] = { 0 };
	//=============================================================================================
	kishLoverFirstMarket_reset(&kishLoverFirstMarket);
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		//algorithmType = atoi(algorithmTypeString);
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//char* pv_readParam3(char* inputString, int index, char* outputString, char sepratorCharacter)

	//=============================================================================================
	if (atoi(algorithmType) != 0) {
		kishLoverFirstMarket_setStatus(&kishLoverFirstMarket, true);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_CUSTOMER, "algorithmType: %s", (const char*)(algorithmType));
#endif

	}
	else {
		kishLoverFirstMarket_setStatus(&kishLoverFirstMarket, false);
		kishLoverFirstMarket_reset(&kishLoverFirstMarket);
	}
	//=============================================================================================
	project_kishLoverFirstMarket_saveFile();
	//=============================================================================================
	return true;
}
void project_kishLoverFirstMarket_delete() {
	kishLoverFirstMarket_reset(&kishLoverFirstMarket);
	fileManagement_deleteFileByName(PROJECT_KISH_LOVER_FIRST_MARKET_CONFIG_FILE_NAME);
}
//=================================================================================================================================
typedef struct {
	unsigned char status;
} KishLoverSecondMarket;
KishLoverSecondMarket kishLoverSecondMarket;
void kishLoverSecondMarket_reset(KishLoverSecondMarket* thisKishLoverSecondMarket) {
	memset(thisKishLoverSecondMarket, 0, sizeof(KishLoverSecondMarket));
}
void kishLoverSecondMarket_setStatus(KishLoverSecondMarket* thisKishLoverSecondMarket, unsigned char status) {
	if (thisKishLoverSecondMarket == NULL)
		return;
	thisKishLoverSecondMarket->status = status;
}
unsigned char kishLoverSecondMarket_getStatus(KishLoverSecondMarket* thisKishLoverSecondMarket) {
	if (thisKishLoverSecondMarket == NULL)
		return false;
	return thisKishLoverSecondMarket->status;
}
unsigned char project_kishLoverSecondMarket_isActive() {
	return (kishLoverSecondMarket_getStatus(&kishLoverSecondMarket));
}
void project_kishLoverSecondMarket_saveFile() {
	FileManagement* fileManagement = NULL;
	fileManagement_deleteFileByName(PROJECT_KISH_LOVER_SECOND_MARKET_CONFIG_FILE_NAME);
	if ((fileManagement = fileManagement_createFile(PROJECT_KISH_LOVER_SECOND_MARKET_CONFIG_FILE_NAME)) != NULL) {
		fileManagement_writeInFile(fileManagement, &kishLoverSecondMarket, sizeof(kishLoverSecondMarket));
		fileManagement_closeFile(fileManagement);
	}
}
bool project_kishLoverSecondMarket_loadFile() {
	FileManagement* fileManagement = NULL;
	bool bRead = false;
	if ((fileManagement = fileManagement_openFile(PROJECT_KISH_LOVER_SECOND_MARKET_CONFIG_FILE_NAME)) != NULL) {
		if (fileManagement_readFromFile(fileManagement, &kishLoverSecondMarket, sizeof(kishLoverSecondMarket)) == sizeof(kishLoverSecondMarket)) {

			bRead = true;
		}
		fileManagement_closeFile(fileManagement);
	}
	if (bRead == false) {
		kishLoverSecondMarket_reset(&kishLoverSecondMarket);
	}
	return bRead;
}
bool project_kishLoverSecondMarket_parse() {
	//=============================================================================================
	char algorithmType[10];
	char algorithmData[1000] = { 0 };
	//=============================================================================================
	kishLoverSecondMarket_reset(&kishLoverSecondMarket);
	//=============================================================================================
	{
		char* algorithmTypeString;
		char algorithmDataString[100] = { 0 };
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 0, algorithmDataString, '|');
		//algorithmType = atoi(algorithmTypeString);
		strcpy(algorithmType, algorithmTypeString);
		//=============================================================================================
		algorithmTypeString = pv_readParam3(terminalConfig.additionalData, 1, algorithmDataString, '|');
		strcpy(algorithmData, algorithmDataString);
	}
	//char* pv_readParam3(char* inputString, int index, char* outputString, char sepratorCharacter)

	//=============================================================================================
	if (atoi(algorithmType) != 0) {
		kishLoverSecondMarket_setStatus(&kishLoverSecondMarket, true);
#ifdef DEBUG_LEVEL_ON_TERMINAL_CHANGING
		LOG_DBG(LOG_MOD_CUSTOMER, "algorithmType: %s", (const char*)(algorithmType));
#endif
	}
	else {
		kishLoverSecondMarket_setStatus(&kishLoverSecondMarket, false);
		kishLoverSecondMarket_reset(&kishLoverSecondMarket);
	}
	//=============================================================================================
	project_kishLoverSecondMarket_saveFile();
	//=============================================================================================
	return true;
}
void project_kishLoverSecondMarket_delete() {
	kishLoverSecondMarket_reset(&kishLoverSecondMarket);
	fileManagement_deleteFileByName(PROJECT_KISH_LOVER_SECOND_MARKET_CONFIG_FILE_NAME);
}

//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================






