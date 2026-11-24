#include "../Inc/Config.h"

#define CONFIG_FILE_NAME	"CONFIG"

void config_LoadConfig(void) {
	FileManagement* pConfigFile = fileManagement_openFile(CONFIG_FILE_NAME);
	config_ConfigLoaded = false;
	if (pConfigFile) {
		if (file_GetFileSize(pConfigFile) == sizeof(struct POS_CONFIGURATION)) {
			if (fileManagement_readFromFile(pConfigFile, &m_PosConfiguration, sizeof(struct POS_CONFIGURATION)) == sizeof(struct POS_CONFIGURATION)) {
				config_ConfigLoaded = true;
			}
		} else {
			fileManagement_deleteFile(pConfigFile);
			pConfigFile = NULL;
		}
	}
	fileManagement_closeFile(pConfigFile);
}

void config_SaveConfig(void) {
	FileManagement* pConfigFile = fileManagement_createFile(CONFIG_FILE_NAME);
	if (pConfigFile) {
		fileManagement_writeInFile(pConfigFile, &m_PosConfiguration, sizeof(struct POS_CONFIGURATION));
	}
	fileManagement_closeFile(pConfigFile);
}

char* config_GetPosName(void) {
	return m_PosConfiguration.szPosName;
}

int config_GetTerminalID(void) {
	return m_PosConfiguration.nTerminalID;
}

