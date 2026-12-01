#ifndef _MONITOR_ECD_BRIDGE_H_
#define _MONITOR_ECD_BRIDGE_H_

#include "Common.h"
#include "PrimitiveTypes.h"
#include "Iso8583Message.h"

/* Two-step 0800 config process codes used with isoManagement */
#define ECD_MGMT_PROC_GET_INFO  990001
#define ECD_MGMT_PROC_GET_KEYS  990002

int  monitor_ecd_packMessage(Iso8583Message *msg, Transaction *tr);
int  monitor_ecd_unpackMessage(const unsigned char *res, int len, Transaction *tr);
bool monitor_ecd_isMatchingResponse(void);
void monitor_ecd_3des_decrypt_hex32(const char *enc_hex32, const char *key_hex32, char out_plain_hex32[33]);

#endif /* _MONITOR_ECD_BRIDGE_H_ */
