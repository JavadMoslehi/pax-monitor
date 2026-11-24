#include "../Inc/Merchant.h"
//-----------------------------------------------------------------------------------------------------------------------------------------------
void merchant_reset(Merchant* thisMerchant) {
	memset(thisMerchant, 0, sizeof(*thisMerchant));
}
void merchant_resetId(Merchant* thisMerchant) {
	memset(thisMerchant->id, 0, sizeof(thisMerchant->id));
}
void merchant_resetName(Merchant* thisMerchant) {
	memset(thisMerchant->name, 0, sizeof(thisMerchant->name));
}
void merchant_resetAddress(Merchant* thisMerchant) {
	memset(thisMerchant->address, 0, sizeof(thisMerchant->address));
}
void merchant_resetPhoneNumber(Merchant* thisMerchant) {
	memset(thisMerchant->phoneNumber, 0, sizeof(thisMerchant->phoneNumber));
}
void merchant_resetPostalcode(Merchant* thisMerchant) {
	memset(thisMerchant->postalCode, 0, sizeof(thisMerchant->postalCode));
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
void merchant_setId(Merchant* thisMerchant, char* id) {
	if (!thisMerchant) {
		return;
	}
	if (!id) {
		return;
	}
	strncpy(thisMerchant->id, id, sizeof(thisMerchant->id) - 1);
}
char* merchant_getId(Merchant* thisMerchant) {
	if (!thisMerchant) {
		return (char*)NULL;
	}
	return thisMerchant->id;
}
void merchant_setName(Merchant* thisMerchant, char* name) {
	if (!thisMerchant) {
		return;
	}
	if (!name) {
		return;
	}
	strncpy(thisMerchant->name, name, sizeof(thisMerchant->name) - 1);
}
char* merchant_getName(Merchant* thisMerchant) {
	if (!thisMerchant) {
		return (char*)NULL;
	}
	return thisMerchant->name;
}
void merchant_setAddress(Merchant* thisMerchant, char* address) {
	if (!thisMerchant) {
		return;
	}
	if (!address) {
		return;
	}
	strncpy(thisMerchant->address, address, sizeof(thisMerchant->address) - 1);
}
char* merchant_getAddress(Merchant* thisMerchant) {
	if (!thisMerchant) {
		return (char*)NULL;
	}
	return thisMerchant->address;
}
void merchant_setPhoneNumber(Merchant* thisMerchant, char* phoneNumber) {
	if (!thisMerchant) {
		return;
	}
	if (!phoneNumber) {
		return;
	}
	strncpy(thisMerchant->phoneNumber, phoneNumber, sizeof(thisMerchant->phoneNumber) - 1);
}
char* merchant_getPhoneNumber(Merchant* thisMerchant) {
	if (!thisMerchant) {
		return (char*)NULL;
	}
	return thisMerchant->phoneNumber;
}
void merchant_setPostalCode(Merchant* thisMerchant, char* postalCode) {
	if (!thisMerchant) {
		return;
	}
	if (!postalCode) {
		return;
	}
	strncpy(thisMerchant->postalCode, postalCode, sizeof(thisMerchant->postalCode) - 1);
}
char* merchant_getPostalCode(Merchant* thisMerchant) {
	if (!thisMerchant) {
		return (char*)NULL;
	}
	return thisMerchant->postalCode;
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
char* merchant_toString(Merchant* thisMerchant, char* outputString) {
	sprintf(outputString,
		"Merchant[[id: %s], [name: %s], [address: %s], [phoneNumber: %s], [postalCode: %s]]",
		merchant_getId(thisMerchant),
		merchant_getName(thisMerchant),
		merchant_getAddress(thisMerchant),
		merchant_getPhoneNumber(thisMerchant),
		merchant_getPostalCode(thisMerchant)
		);
	return outputString;
}
