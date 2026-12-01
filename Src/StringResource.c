#include "../Inc/StringResource.h"


#include "../Inc/Common.h"
#include "../Inc/FontManagement.h"

char stringsResourceContent[256];

char* stringsResource_getStringContent(int name) {
	int len = strlen(stringResourceContent[name]);
	memset(stringsResourceContent, 0, sizeof(stringsResourceContent)) ;
	strcpy(stringsResourceContent, stringResourceContent[name]);
	fontManagement_arabic_convertStringToPaxPS(stringsResourceContent, len, true);
	return stringsResourceContent;
}

char* stringsResource_getCardIssuerBankStringContent(const char* szBin) {
	int i = 46;
	if (!szBin || szBin[0] == '\0') {
		return stringsResource_getStringContent(IDS_UNKNOWN_ISSUER);
	}
	memset(stringsResourceContent, 0, sizeof(stringsResourceContent));
	if (strncmp(szBin, stringsResourceCardBin[i], 5) == 0) {
		int len = strlen(stringsResourceBankName[i]);
		strncpy(stringsResourceContent, stringsResourceBankName[i], len);
		stringsResourceContent[len] = '\0';
		fontManagement_arabic_convertStringToPaxPS(stringsResourceContent, len, 1);
		return stringsResourceContent;
	}

	i = 0;

	while (*stringsResourceCardBin[i]) {
		if (strncmp(szBin, stringsResourceCardBin[i], 6) == 0) {
			int len = strlen(stringsResourceBankName[i]);
			strncpy(stringsResourceContent, stringsResourceBankName[i], len);
			stringsResourceContent[len] = '\0';
			fontManagement_arabic_convertStringToPaxPS(stringsResourceContent, len, 1);

			return stringsResourceContent;
		}
		i++;
	}
	return stringsResource_getStringContent(IDS_UNKNOWN_ISSUER);
}


