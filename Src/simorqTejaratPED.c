
#include "..\Inc\simorqTejaratPED.h"
//
//ResponseApdu piccAPDUResp;
//ResponseApdu iccAPDUResp;
//uchar UID[8];
//uchar cardUID[7];
//long transactionNo;
//long transactionNoCredit;
//
///////////////////////////////////////////////////////////////////
//
//uchar whichRecordOfApplicationProductIndex;
//uchar KeyTableVersion;
//uchar NetworkID[3];
//
//uchar ApplicationID[3];
//int ApplicationOwnerID;
//int ApplicationRetailerID;
//
//int InternalProductID;
//int ProductOwnerID;
//int ProductRetailerID;
//
///////////////////////////////////////////////////////////////////
//
//// PED Key Index
//
//uchar KeyIndex1;
//uchar KeyIndex2;
//uchar KeyIndex3;
//uchar KeyIndex4;
//uchar KeyIndex5;
//uchar KeyIndex6;
//uchar KeyIndex7;
//uchar KeyIndex8;
//
/////////////////////////////////////////////////////////////////
//struct SimorqCard simorqCard;
//
//// DESFire Constants
//static uchar DES_APPLICATION_ID[] = { 0x01, 0x02, 0x03 };
//
//static uchar DES_GET_BALANCE = { 0x0C };
///////////////////////////////////////////////////////////////
//
//
//int simorqInitial(char* eodFile, char* keytableFile) {
//	strcpy(FILE_EOD, eodFile);
//	strcpy(FILE_KEY_TABLE, keytableFile);
//	// open PED
//	if (!(OsPedOpen() == 0x00)) {
//		return -1;
//	}
//	return 0;
//}
//void getUID(uchar* res) {
//	uchar b[8];
//	int i;
//	for (i = 0; i < 7; i++)	{
//		b[i] = res[i];
//		cardUID[i] = res[i];
//	}
//	b[7] = (uchar)(b[0] ^ b[1] ^ b[2] ^ b[3] ^ b[4] ^ b[5] ^ b[6]);// is BCC
//
//	memcpy(UID, b, 8);
//	memcpy(simorqCard.uid, cardUID, 7);
//}
//uchar GetVersion(){
//	unsigned char  ret;
//    ret = trancieveDESPICCAPDU(0x60, NULL, 0, 1, &piccAPDUResp, 0x9100);
//    if(ret)
//    	getUID(&piccAPDUResp.DataOut[14]);
//
//    return ret;
//}
//unsigned char SelectApp(){
//    unsigned char ret;
//	ret = trancieveDESPICCAPDU(0x5A, DES_APPLICATION_ID, sizeof(DES_APPLICATION_ID), 0, &piccAPDUResp, 0x9100);
//    return ret;
//}
//unsigned char DES_AuthenticateCard(unsigned char  keyNo, unsigned char  keyIndex) {
//
//	unsigned char  result = 0;
//	unsigned char  Key[] = { keyNo };
//
//	if (trancieveDESPICCAPDU(0x0A, Key, 1, 0, &piccAPDUResp, 0x91AF))
//	{
//		uchar randomB[8] = {0};
//		uchar randomAB[16] = {0};
//		memcpy(&randomB[0], &piccAPDUResp.DataOut[0], 8);
//
//		if (authenticatePED_part1(
//				keyIndex,
//				0x88,
//				0x01,
//				0x02,
//				UID,
//				randomB,
//				randomAB))
//		{
//			if (trancieveDESPICCAPDU(0xAF, &randomAB[0], 16, 0, &piccAPDUResp, 0x9100))
//			{
//				uchar randomA[8];
//				memcpy(&randomA[0], &piccAPDUResp.DataOut[0], 8);
//
//				if (authenticatePED_part2(randomA))
//					result = 1;
//
//			}
//		}
//	}
//	return result;
//}
//uchar DES_GetValue(uchar fileID, ulong* balance)
//{
//	uchar File[] = { fileID };
//	uchar ret = trancieveDESPICCAPDU(0x6C, &File[0], sizeof(File), 1, &piccAPDUResp, 0x9100);
//	memcpy(&balance[0], &piccAPDUResp.DataOut[0], 4);
//	return ret;
//}
//uchar DES_Debit(uchar fileNo, ulong amount)
//{
//	uchar ret;
//	uchar cmd[5];
//	cmd[0] = fileNo;
//	memcpy(&cmd[1], &amount, 4);
//	ret = trancieveDESPICCAPDU(0xDC, &cmd[0], 5, 1, &piccAPDUResp, 0x9100);
//	return ret;
//}
//uchar DES_Credit(uchar fileNo, ulong amount)
//{
//	uchar ret;
//	uchar cmd[5];
//	cmd[0] = fileNo;
//	memcpy(&cmd[1], &amount, 4);
//	ret = trancieveDESPICCAPDU(0x0C, &cmd[0], 5, 1, &piccAPDUResp, 0x9100);
//	return ret;
//}
//uchar DES_CommitTransaction()
//{
//	return trancieveDESPICCAPDU(0xC7, NULL, 0, 1, &piccAPDUResp, 0x9100);
//}
//uchar DES_AbortTransaction()
//{
//	return trancieveDESPICCAPDU(0xA7, NULL, 0, 1, &piccAPDUResp, 0x9100);
//}
//uchar DES_ReadStandardFile(uchar fileNo, uchar offset, uchar* buffer, uchar len)
//{
//	uchar cmd[] = {fileNo, offset, 0x00, 0x00, len, 0x00, 0x00};
//	uchar ret = trancieveDESPICCAPDU(0xBD, &cmd[0], 0x07, 1, &piccAPDUResp, 0x9100);
//	memcpy(&buffer[0], &piccAPDUResp.DataOut[0], len);
//	return ret;
//}
//uchar DES_WriteStandardFile(uchar fileNo, uchar offset, uchar* buffer, uchar len)
//{
//
//	uchar cmdHeader[] = { fileNo, 0x00, 0x00, 0x00, len, 0x00, 0x00 };
//	uchar cmd[60];
//	uchar ret;
//
//	memcpy(&cmd[0], &cmdHeader[0], 7);
//	memcpy(&cmd[7], &buffer[0], len);
//	ret = trancieveDESPICCAPDU(0x3D, &cmd[0], (uchar)(len + 7), 1, &piccAPDUResp, 0x9100);
//	return ret;
//}
//uchar DES_ReadRecord(uchar fileNo, uchar newestRecord, uchar* buffer, uchar count)
//{
//	uchar cmd[] = {fileNo, newestRecord, 0x00, 0x00, count, 0x00, 0x00};
//	uchar ret = trancieveDESPICCAPDU(0xBB, &cmd[0], 0x07, 1, &piccAPDUResp, 0x9100);
//	memcpy(&buffer[0], &piccAPDUResp.DataOut[0], piccAPDUResp.LenOut);
//	return ret;
//}
//uchar DES_WriteRecord(uchar fileNo, uchar* buffer, uchar len)
//{
//	uchar cmdHeader[] = { fileNo, 0x00, 0x00, 0x00, len, 0x00, 0x00 };
//	uchar cmd[60];
//	uchar ret;
//
//	memcpy(&cmd[0], &cmdHeader[0], 7);
//	memcpy(&cmd[7], &buffer[0], len);
//	ret = trancieveDESPICCAPDU(0x3B, &cmd[0], (uchar)(len + 7), 1, &piccAPDUResp, 0x9100);
//	return ret;
//}
//uchar readKeyVersion()
//{
//    uchar ret = 1;
//
//    uchar keyTableVersion;
//
//    uchar buffer[100];
//    uchar bit[800];
//    uchar tmpKey[10];
//
//    memset(&buffer[0], 0, sizeof(buffer));
//    memset(&bit[0], 0, sizeof(bit));
//    memset(&tmpKey[0], 0, sizeof(tmpKey));
//
//
//    ret = ret && DES_ReadStandardFile(0x00, 0x00, &buffer[0], 0x64);
//
//    if(ret){
//        ByteArrayToBitArray(&buffer[0], 100, &bit[0]);
//
//        // KeyTableVersion
//        memcpy(&tmpKey[0], &bit[132], 10);
//        keyTableVersion = BitArrayToByte(&tmpKey[0],10);
//    }else
//        keyTableVersion = 0xFF;
//
//    return keyTableVersion;
//}
//uchar simorqTejaratInitial() {
//	uchar ret1 = 0, ret2 = 0;
//	int i;
//	KeyTableVersion = readKeyVersion();
//	readEODFile();
//	readKeyTableFile();
//
//	for (i = 0; i < eodRecordNumber; i++) {
//		if (eodData[i].KeyTableVersion == KeyTableVersion) {
//			ret1 = 1;
//
//			NetworkID[0] = eodData[i].NetworkID[0];
//			NetworkID[1] = eodData[i].NetworkID[1];
//			NetworkID[2] = eodData[i].NetworkID[2];
//
//			ApplicationID[0] = eodData[i].ApplicationID[0];
//			ApplicationID[1] = eodData[i].ApplicationID[1];
//			ApplicationID[2] = eodData[i].ApplicationID[2];
//
//			ApplicationOwnerID = eodData[i].ApplicationOwnerID;
//			ApplicationRetailerID = eodData[i].ApplicationRetailerID;
//
//			InternalProductID = eodData[i].InternalProductID;
//			ProductOwnerID = eodData[i].ProductOwnerID;
//			ProductRetailerID = eodData[i].ProductRetailerID;
//
//			break;
//		}
//	}
//
//	for (i = 0; i < keyTableRecordNumber; i++) {
//		if (keyTable[i].KeyTableVersion == KeyTableVersion) {
//			ret2 = 1;
//
//			KeyIndex1 = keyTable[i].KeyIndex1;
//			KeyIndex2 = keyTable[i].KeyIndex2;
//			KeyIndex3 = keyTable[i].KeyIndex3;
//			KeyIndex4 = keyTable[i].KeyIndex4;
//			KeyIndex5 = keyTable[i].KeyIndex5;
//			KeyIndex6 = keyTable[i].KeyIndex6;
//			KeyIndex7 = keyTable[i].KeyIndex7;
//			KeyIndex8 = keyTable[i].KeyIndex8;
//
//			break;
//		}
//	}
//
//	//    debug(KeyTableVersion);
//	//
//	//    showHexNumber(NetworkID[0]);
//	//    while(GetKey() != KEY_CANCEL);
//	//    showHexNumber(NetworkID[1]);
//	//    while(GetKey() != KEY_CANCEL);
//	//    showHexNumber(NetworkID[2]);
//	//    while(GetKey() != KEY_CANCEL);
//	//    showHexNumber(ApplicationID[0]);
//	//    while(GetKey() != KEY_CANCEL);
//	//    showHexNumber(ApplicationID[1]);
//	//    while(GetKey() != KEY_CANCEL);
//	//    showHexNumber(ApplicationID[2]);
//	//    while(GetKey() != KEY_CANCEL);
//	//
//	//    debug(ApplicationOwnerID);
//	//    debug(ApplicationRetailerID);
//	//    debug(InternalProductID);
//	//    debug(ProductOwnerID);
//	//    debug(ProductRetailerID);
//	//
//	//    debug(KeyIndex1);
//	//    debug(KeyIndex2);
//	//    debug(KeyIndex3);
//	//    debug(KeyIndex4);
//	//    debug(KeyIndex5);
//	//    debug(KeyIndex6);
//	//    debug(KeyIndex7);
//	//    debug(KeyIndex8);
//
//
//	return ret1 && ret2;
//}
//long getTransactionNo()
//{
//	long transactionNumber;
//
//	uchar ret;
//    uchar dummyLog[50];
//    uchar log[400];
//    long serialNumber;
//
//    memset(&dummyLog[0], 0, sizeof(dummyLog));
//	memset(&log[0], 0, sizeof(log));
//
//	ret = DES_ReadRecord(0x07, 0x00, &dummyLog[0], 1);
//
//	if (dummyLog[0] == 0x91 && dummyLog[1] == 0xBE)
//	{
//		serialNumber = 0;
//
//	}else{
//		ByteArrayToBitArray(&dummyLog[0], 50, &log[0]);
//
//		// serial number 22 bit (108-129)
//		uchar serialbuffer[22];
//
//		memset(&serialbuffer[0], 0, sizeof(serialbuffer));
//
//		memcpy(&serialbuffer[0], &log[108], 22);
//		serialNumber = BitArrayToLong(serialbuffer, 22);
//
//	}
//
//	transactionNumber = serialNumber;
//
//	return transactionNumber;
//
//}
//long getTransactionNoCharge()
//{
//	long transactionNumber;
//
//	uchar ret;
//    uchar dummyLog[50];
//    uchar log[400];
//    long serialNumber;
//
//    memset(&dummyLog[0], 0, sizeof(dummyLog));
//	memset(&log[0], 0, sizeof(log));
//
//	ret = DES_ReadRecord(0x0B, 0x00, &dummyLog[0], 1);
//
//	if (dummyLog[0] == 0x91 && dummyLog[1] == 0xBE)
//	{
//		serialNumber = 0;
//
//	}else{
//		ByteArrayToBitArray(&dummyLog[0], 50, &log[0]);
//
//		// serial number 22 bit (108-129)
//		uchar serialbuffer[22];
//
//		memset(&serialbuffer[0], 0, sizeof(serialbuffer));
//
//		memcpy(&serialbuffer[0], &log[108], 22);
//		serialNumber = BitArrayToLong(serialbuffer, 22);
//
//	}
//
//	transactionNumber = serialNumber;
//
//	return transactionNumber;
//
//}
//void applicationId4Settlement(uchar* applicationId)
//{
//	/* ApplicationID[36] */
//	uchar ApplicationID[36];
//
//	memcpy(&ApplicationID[0], "000000000000000000000000000000000000",36);
//
//	uchar i,l,temp[32];
//	uchar App_Bit[138];
//	memcpy(&App_Bit[0],&applicationId[0],138);
//	ulong App_Num;
//
//	//Application Owner 0-4
//	App_Num=BitArrayToLong4Settlement(&App_Bit[0],20);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[4-i]=temp[l-1-i];
//
//	//Application Type ID 5,6
//	App_Num=BitArrayToLong4Settlement(&App_Bit[20],6);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%o", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[6-i]=temp[l-1-i];
//
//	//Application subtype ID 7,8
//	App_Num=BitArrayToLong4Settlement(&App_Bit[26],8);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[8-i]=temp[l-1-i];
//
//	//Application Retailer ID 9-13
//	App_Num=BitArrayToLong4Settlement(&App_Bit[34],20);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[13-i]=temp[l-1-i];
//
//	//Component ID 14-27
//	//ApplicationID[14] is zero.
//
//	//Component Owner ID 15-19
//	App_Num=BitArrayToLong4Settlement(&App_Bit[54],20);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%d", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[19-i]=temp[l-1-i];
//
//	//Component Type ID 20,21
//	App_Num=BitArrayToLong4Settlement(&App_Bit[74],8);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%d", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[21-i]=temp[l-1-i];
//
//	//Component Serial Number 22-27
//	App_Num=BitArrayToLong4Settlement(&App_Bit[82],24);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%d", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[27-i]=temp[l-1-i];
//
//	//Application Issue Date 28-31
//	App_Num=BitArrayToLong4Settlement(&App_Bit[106],16);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[31-i]=temp[l-1-i];
//
//	//Application Issue Time 32-35
//	App_Num=BitArrayToLong4Settlement(&App_Bit[122],16);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", App_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ApplicationID[35-i]=temp[l-1-i];
//	//////////////////////////////////////////////
//
//	memcpy(simorqCard.applicationID4Settlement,&ApplicationID[0],36);
//
//
//}
//void productId4Settlement(uchar* productId)
//{
//	/* ProductID[36] */
//	uchar ProductID[36];
//	memcpy(&ProductID[0], "000000000000000000000000000000000000",36);
//
//	uchar i,l,temp[32];
//	uchar Pro_Bit[138];
//	memcpy(&Pro_Bit[0],&productId[0],138);
//	ulong Pro_Num;
//
//	//Product Owner 0-4
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[0],20);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[4-i]=temp[l-1-i];
//
//	//Product Type ID 5,6
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[20],6);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%o", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[6-i]=temp[l-1-i];
//
//	//Product subtype ID 7,8
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[26],8);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[8-i]=temp[l-1-i];
//
//	//Product Retailer ID 9-13
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[34],20);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[13-i]=temp[l-1-i];
//
//	//Component ID 14-27
//	//ProductID[14] is zero.
//
//	//Component Owner ID 15-19
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[54],20);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%d", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[19-i]=temp[l-1-i];
//
//	//Component Type ID 20,21
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[74],8);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%d", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[21-i]=temp[l-1-i];
//
//	//Component Serial Number 22-27
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[82],24);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%d", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[27-i]=temp[l-1-i];
//
//	//Product Issue Date 28-31
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[106],16);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[31-i]=temp[l-1-i];
//
//	//Product Issue Time 32-35
//	Pro_Num=BitArrayToLong4Settlement(&Pro_Bit[122],16);
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%X", Pro_Num);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductID[35-i]=temp[l-1-i];
//	//////////////////////////////////////////////
//
//	memcpy(simorqCard.productID4Settlement,&ProductID[0],36);
//}
//void internalProductId4Settlement()
//{
//	uchar ProductIdArray[3];
//	memcpy(&ProductIdArray[0], "000",3);
//
//	uchar i,l,temp[3];
//
//	memset(&temp[0], 0, sizeof(temp));
//	sprintf(&temp[0], "%d", InternalProductID);
//	l=strlen(&temp[0]);
//	for(i=0;i<l;i++)
//		ProductIdArray[2-i]=temp[l-1-i];
//
//
//    memcpy(simorqCard.internalProductId4Settlement,&ProductIdArray[0],3);
//}
//void pan4Settlement(uchar buffer[])
//{
//	uchar pan[19];
//	memcpy(&pan[0], "0000000000000000000",19);
//
//	uchar CardNumber[16];
//
//	CardNumber[0] = buffer[1] >> 4;
//	CardNumber[1] = buffer[1] & 0x0F;
//	CardNumber[2] = buffer[2] >> 4;
//	CardNumber[3] = buffer[2] & 0x0F;
//	CardNumber[4] = buffer[3] >> 4;
//	CardNumber[5] = buffer[3] & 0x0F;
//
//	sprintf(&CardNumber[6], "%9u", buffer[4] * 0x1000000 + buffer[5] * 0x10000 + buffer[6] * 0x100 + buffer[7]);
//	CardNumber[6] -= 0x30;
//	CardNumber[7] -= 0x30;
//	CardNumber[8] -= 0x30;
//	CardNumber[9] -= 0x30;
//	CardNumber[10] -= 0x30;
//	CardNumber[11] -= 0x30;
//	CardNumber[12] -= 0x30;
//	CardNumber[13] -= 0x30;
//	CardNumber[14] -= 0x30;
//
//	CardNumber[15] = checkDigit(&CardNumber[0],15);
//
//	uchar i;
//
//	for(i=0;i<16;i++)
//		pan[3+i]= CardNumber[i] + 0x30;
//
//    memcpy(simorqCard.pan4Settlement, &pan[0],19);
//}
//uchar ApplicationEventLog(long amount, uchar* eventcode, long year, long month, long day, long hour, long minute, long second)
//{
//
//    uchar ret = 1;
//    uchar dummyLog[50];
//    uchar log[400];
//    long serialNumber;
//
//    memset(&dummyLog[0], 0, sizeof(dummyLog));
//	memset(&log[0], 0, sizeof(log));
//
//    //ret &= DES_ReadRecord(0x07, 0x00, &dummyLog[0], 1);
//
//    //if (ret == 0 && dummyLog[0] == 0x91 && dummyLog[1] == 0xBE)
//        //ret = 1;
//    //else
//        //ByteArrayToBitArray(&dummyLog[0], 50, &log[0]);
//
//    //////////////// Application event log    1 Record (400 bit)  ////////////////
//
//    // Version Number 10 bit (0-9)
//    memset(&log[0], 0, 9);
//    log[9] = 1;
//
//    // Event Date Time 32 bit (10-41)
//
//	year -= 1990;
//    second = (second / 2);
//
//	uchar tmp[7];
//
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(year, &tmp[0],7);
//	memcpy(&log[10], &tmp[7-7], 7);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(month, &tmp[0],7);
//	memcpy(&log[17], &tmp[7-4], 4);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(day, &tmp[0],7);
//	memcpy(&log[21], &tmp[7-5], 5);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(hour, &tmp[0],7);
//	memcpy(&log[26], &tmp[7-5], 5);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(minute, &tmp[0],7);
//	memcpy(&log[31], &tmp[7-6], 6);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(second, &tmp[0],7);
//	memcpy(&log[37], &tmp[7-5], 5);
//
//    // ComponentID 52 bit (42-93)
//    // because use DSAM, componentID is filled by 0
//	memset(&log[42], 0, 52);
//
//    // Validation refusal Id 8 bit (94-101)
//	memset(&log[94], 0, 8);
//
//
//    // Event Code 6 bit (102-107)
//    log[102] = eventcode[0];
//    log[103] = eventcode[1];
//    log[104] = eventcode[2];
//    log[105] = eventcode[3];
//    log[106] = eventcode[4];
//    log[107] = eventcode[5];
//
//    // Increase serial number 22 bit (108-129)
//    uchar serialbuffer[22];
//
//	memset(&serialbuffer[0], 0, sizeof(serialbuffer));
//
//    //memcpy(&serialbuffer[0], &log[108], 22);
//    //serialNumber = BitArrayToLong(serialbuffer, 22);
//
//    serialNumber = transactionNo;
//	serialNumber++;
//    transactionNo = serialNumber;
//
//    memset(&serialbuffer[0], 0, sizeof(serialbuffer));
//    numToBitArray(serialNumber, serialbuffer,22);
//
//	memcpy(&log[108], &serialbuffer[0], 22);
//
//    // Internal Product Id 8 bit (130-137)
//
//    uchar BitInternalProductID[8];
//    numToBitArray(InternalProductID, &BitInternalProductID[0],8);
//
//    log[130] = BitInternalProductID[0];
//    log[131] = BitInternalProductID[1];
//    log[132] = BitInternalProductID[2];
//    log[133] = BitInternalProductID[3];
//    log[134] = BitInternalProductID[4];
//    log[135] = BitInternalProductID[5];
//    log[136] = BitInternalProductID[6];
//    log[137] = BitInternalProductID[7];
//
//    // Event Price Amount 32 bit (138-169)
//    uchar amountbuffer[32];
//	memset(&amountbuffer[0], 0, sizeof(amountbuffer));
//	numToBitArray(amount, &amountbuffer[0], 32);
//    //numToBitArray(amount, &amountbuffer[0]);
//	memcpy(&log[138], &amountbuffer[0], 32);
//
//    // Validation Station Id 16 bit (170-185)
//	memset(&log[170], 0, 16);
//
//    // Product Network Id 24 bit (186-209)
//
//    uchar tmpNetworkId[24];
//    ByteArrayToBitArray(&NetworkID[0], 3, &tmpNetworkId[0]);
//
//    memcpy(&log[186], &tmpNetworkId[0], 24);
//
//    // Event Result Code 8 bit (210-217)
//	memset(&log[210], 0, 8);
//
//    // Event Price Currency Code 10 bit (218-227)
//    // 364 --> â€­01 0110 1100â€¬
//    uchar tmpCurrencyCode[] = { 0, 1, 0, 1, 1, 0, 1, 1, 0, 0 };
//	memcpy(&log[218], &tmpCurrencyCode[0], 10);
//
//    // Vehicle Id 16 bit (228-243)
//	memset(&log[228], 0, 16);
//
//    // Passenger Count 4 bit (244-247)
//	memset(&log[244], 0, 3);
//    log[247] = 1;
//
//    // Assigned Loyalty Points 10 bit (248-257)
//	memset(&log[248], 0, 10);
//
//    // RFU 142 bit (258-399)
//	memset(&log[258], 0, 142);
//
//    ////////////////////////////////////////////
//
//	memset(&dummyLog[0], 0, sizeof(dummyLog));
//    BitArrayToByteArray(&log[0], &dummyLog[0], 400);
//
//    ret &= DES_WriteRecord(0x07, &dummyLog[0], 45);
//
//    return ret;
//}
//uchar ReadApplicationEventLog(int* year, int* month, int* day, int* hour, int* minute, int* second, uchar* EventCode, long* amount, int* count)
//{
//	uchar ret = 1;
//	uchar dummyLog[50];
//	uchar log[400];
//
//	int i;
//
//	for(i=0; i<10; i++)
//	{
//		memset(&dummyLog[0], 0, sizeof(dummyLog));
//		memset(&log[0], 0, sizeof(log));
//
//		ret &=  DES_ReadRecord(0x07, i, &dummyLog[0], 1);
//
//		if(ret == 1)
//		{
//			ByteArrayToBitArray(&dummyLog[0], 50, &log[0]);
//
//			//////////////// Application event log    1 Record (400 bit)  ////////////////
//
//			// Event Date Time 32 bit (10-41)
//
//			uchar YearBit[7];
//			uchar MonthBit[4];
//			uchar DayBit[5];
//			uchar HourBit[5];
//			uchar MinuteBit[6];
//			uchar SecondBit[5];
//
//			//long year, month, day, hour, minute, second;
//
//			memcpy(&YearBit[0], &log[10], 7);
//			memcpy(&MonthBit[0], &log[17], 4);
//			memcpy(&DayBit[0], &log[21], 5);
//			memcpy(&HourBit[0], &log[26], 5);
//			memcpy(&MinuteBit[0], &log[31], 6);
//			memcpy(&SecondBit[0], &log[37], 5);
//
//			year[i] = BitArrayToInt(&YearBit[0], 7);
//			year[i] += 1990;
//			month[i] = BitArrayToInt(&MonthBit[0], 4);
//			day[i] = BitArrayToInt(&DayBit[0], 5);
//			hour[i] = BitArrayToInt(&HourBit[0], 5);
//			minute[i] = BitArrayToInt(&MinuteBit[0], 6);
//			second[i] = BitArrayToInt(&SecondBit[0], 5);
//
//			// Event Code 6 bit (102-107)
//			uchar eventcode[6];
//			//byte EventCode;
//			memcpy(&eventcode[0], &log[102], 6);
//			EventCode[i] = BitArrayToByte(&eventcode[0], 6);
//
//
//			// Event Price Amount 32 bit (138-169)
//			uchar amountbuffer[32];
//			//long amount;
//			memcpy(&amountbuffer[0], &log[138], 32);
//			amount[i] = BitArrayToLong(&amountbuffer[0], 32);
//		}
//		else if (ret == 0 && dummyLog[0] == 0x91 && dummyLog[1] == 0xBE)
//		{
//			ret = 1;
//			break;
//		}
//		else
//		{
//			ret = 0;
//			break;
//		}
//	}
//
//	 count[0] = i;
//	 return ret;
//}
//uchar ServiceProviderLog(long year, long month, long day, long hour, long minute, long second)
//{
//    uchar ret = 1;
//    uchar dummyLog[19];
//    uchar log[152];
//
//    memset(&dummyLog[0], 0, sizeof(dummyLog));
//	memset(&log[0], 0, sizeof(log));
//
//
//    //ret = DES_AuthenticateCard(7, KeyIndex7);
//
//	ret &= DES_ReadStandardFile(0x06, 0x00, &dummyLog[0], 0x13);
//
//    ByteArrayToBitArray(&dummyLog[0], 19, &log[0]);
//
//    //////////////// Service provider log   1 Record (152 bit)  ////////////////
//
//    // Journey Count Per Period 10 bit (22-31)
//	memset(&log[22], 0, 10);
//
//    // Product Last Event Date & Time 32 bit (32-63)
//
//    year -= 1990;
//    second = (second / 2);
//
//	uchar tmp[7];
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(year, &tmp[0],7);
//	memcpy(&log[32], &tmp[7-7], 7);
//
//	memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(month, &tmp[0],7);
//	memcpy(&log[39], &tmp[7-4], 4);
//
//	memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(day, &tmp[0],7);
//	memcpy(&log[43], &tmp[7-5], 5);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(hour, &tmp[0],7);
//	memcpy(&log[48], &tmp[7-5], 5);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(minute, &tmp[0],7);
//	memcpy(&log[53], &tmp[7-6], 6);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(second, &tmp[0],7);
//	memcpy(&log[59], &tmp[7-5], 5);
//
//    // Product Usage Flag 1 bit (64)
//    log[64] = 0;
//
//    ////////////////////////////////////////////
//
//    memset(&dummyLog[0], 0, sizeof(dummyLog));
//    BitArrayToByteArray(&log[0], &dummyLog[0], 152);
//
//    ret &= DES_WriteStandardFile( 0x06, 0x00, &dummyLog[0], 19);
//
//    return ret;
//}
//uchar ReloadEventLog(long amount, uchar* eventcode, long year, long month, long day, long hour, long minute, long second)
//{
//
//    uchar ret = 1;
//    uchar dummyLog[50];
//    uchar log[400];
//    long serialNumber;
//
//    memset(&dummyLog[0], 0, sizeof(dummyLog));
//	memset(&log[0], 0, sizeof(log));
//
//	//////////////// Reload event log   1 Record (400 bit)  ////////////////
//
//    // Version Number 10 bit (0-9)
//    memset(&log[0], 0, 9);
//    log[9] = 1;
//
//    // Event Date Time 32 bit (10-41)
//
//	year -= 1990;
//    second = (second / 2);
//
//	uchar tmp[7];
//
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(year, &tmp[0],7);
//	memcpy(&log[10], &tmp[7-7], 7);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(month, &tmp[0],7);
//	memcpy(&log[17], &tmp[7-4], 4);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(day, &tmp[0],7);
//	memcpy(&log[21], &tmp[7-5], 5);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(hour, &tmp[0],7);
//	memcpy(&log[26], &tmp[7-5], 5);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(minute, &tmp[0],7);
//	memcpy(&log[31], &tmp[7-6], 6);
//
//    memset(&tmp[0], 0, sizeof(tmp));
//    numToBitArray(second, &tmp[0],7);
//	memcpy(&log[37], &tmp[7-5], 5);
//
//    // ComponentID 52 bit (42-93)
//    // because use DSAM, componentID is filled by 0
//	memset(&log[42], 0, 52);
//
//    // Event Code 6 bit (94-99)
//    log[94] = eventcode[0];
//    log[95] = eventcode[1];
//    log[96] = eventcode[2];
//    log[97] = eventcode[3];
//    log[98] = eventcode[4];
//    log[99] = eventcode[5];
//
//    // Event Result Code 8 bit (100-107)
//    memset(&log[100], 0, 8);
//
//    // Increase serial number 22 bit (108-129)
//    uchar serialbuffer[22];
//
//	memset(&serialbuffer[0], 0, sizeof(serialbuffer));
//
//    //memcpy(&serialbuffer[0], &log[108], 22);
//    //serialNumber = BitArrayToLong(serialbuffer, 22);
//
//    serialNumber = transactionNoCredit;
//	serialNumber++;
//	transactionNoCredit = serialNumber;
//
//    memset(&serialbuffer[0], 0, sizeof(serialbuffer));
//    numToBitArray(serialNumber, serialbuffer,22);
//
//	memcpy(&log[108], &serialbuffer[0], 22);
//
//    // Internal Product Id 8 bit (130-137)
//    uchar BitInternalProductID[8];
//    numToBitArray(InternalProductID, &BitInternalProductID[0],8);
//
//    log[130] = BitInternalProductID[0];
//    log[131] = BitInternalProductID[1];
//    log[132] = BitInternalProductID[2];
//    log[133] = BitInternalProductID[3];
//    log[134] = BitInternalProductID[4];
//    log[135] = BitInternalProductID[5];
//    log[136] = BitInternalProductID[6];
//    log[137] = BitInternalProductID[7];
//
//
//    // Product Network Id 24 bit (138-161)
//    uchar tmpNetworkId[24];
//    ByteArrayToBitArray(&NetworkID[0], 3, &tmpNetworkId[0]);
//
//    memcpy(&log[138], &tmpNetworkId[0], 24);
//
//
//    // Event Price Amount 32 bit (162-193)
//    uchar amountbuffer[32];
//	memset(&amountbuffer[0], 0, sizeof(amountbuffer));
//	numToBitArray(amount, &amountbuffer[0], 32);
//    //numToBitArray(amount, &amountbuffer[0]);
//	memcpy(&log[162], &amountbuffer[0], 32);
//
//
//    // Event Price Currency Code 10 bit (194-203)
//    // 364 --> ‭01 0110 1100‬
//    uchar tmpCurrencyCode[] = { 0, 1, 0, 1, 1, 0, 1, 1, 0, 0 };
//	memcpy(&log[194], &tmpCurrencyCode[0], 10);
//
//	// Auto reload number 32 bit (204-235)
//	memset(&log[204], 0, 10);
//
//    // Assigned Loyalty Points 10 bit (236-245)
//	memset(&log[236], 0, 10);
//
//    // RFU 154 bit (246-399)
//	memset(&log[246], 0, 154);
//
//    ////////////////////////////////////////////
//
//	memset(&dummyLog[0], 0, sizeof(dummyLog));
//    BitArrayToByteArray(&log[0], &dummyLog[0], 400);
//
//    ret &= DES_WriteRecord(0x0B, &dummyLog[0], 45);
//
//    return ret;
//}
//uchar SaveDESCardLogDebit(long amount, long year, long month, long day, long hour, long minute, long second)
//{
//    uchar ret;
//    uchar eventcode[] = { 0, 0, 0, 1, 1, 1 }; // Debit Event Code is 7 --> 000111
//
//    ret = DES_AuthenticateCard( 7, KeyIndex7);
//
//    ret &= ApplicationEventLog(amount, eventcode, year, month, day, hour, minute, second);
//
//    ret &= ServiceProviderLog(year, month, day, hour, minute, second);
//
//    return ret;
//}
//uchar SaveDESCardLogCredit(long amount, long year, long month, long day, long hour, long minute, long second)
//{
//    uchar ret;
//    uchar eventcode[] = { 0, 0, 0, 1, 0, 0 }; // credit Event Code is 4 --> 000100
//
//    ret  = ReloadEventLog(amount, eventcode, year, month, day, hour, minute, second);
//
//    ret &= DES_AuthenticateCard( 7, KeyIndex7);
//
//    ret &= ApplicationEventLog(amount, eventcode, year, month, day, hour, minute, second);
//
//    ret &= ServiceProviderLog(year, month, day, hour, minute, second);
//
//    return ret;
//}
//uchar CheckApplicationEnvironmentData(long year, long month, long day) {
//		uchar ret = 1;
//        uchar buffer[100];
//        uchar bit[800];
//        uchar tmpBit[138];
//        uchar tmpBytenetwork[3];
//        uchar tmpBitnetwork[24];
//        uchar tmpByteproduct[4];
//        uchar tmpBitproduct[32];
//        uchar tmpBitSerialNumber[32];
//
//		memset(&buffer[0], 0, sizeof(buffer));
//		memset(&bit[0], 0, sizeof(bit));
//		memset(&tmpBit[0], 0, sizeof(tmpBit));
//		memset(&tmpBytenetwork[0], 0, sizeof(tmpBytenetwork));
//		memset(&tmpBitnetwork[0], 0, sizeof(tmpBitnetwork));
//		memset(&tmpByteproduct[0], 0, sizeof(tmpByteproduct));
//		memset(&tmpBitproduct[0], 0, sizeof(tmpBitproduct));
//		memset(&tmpBitSerialNumber[0], 0, sizeof(tmpBitSerialNumber));
//
//
//        uchar tmpKey[10];
//        uchar tmpApplicationOwnerID[20];
//        uchar tmpApplicationRetailerID[20];
//
//		memset(&tmpKey[0], 0, sizeof(tmpKey));
//		memset(&tmpApplicationOwnerID[0], 0, sizeof(tmpApplicationOwnerID));
//		memset(&tmpApplicationRetailerID[0], 0, sizeof(tmpApplicationRetailerID));
//
//
//		ret = ret && DES_ReadStandardFile(0x00, 0x00, &buffer[0], 0x64);
//
//        ByteArrayToBitArray(&buffer[0], 100, &bit[0]);
//
//        // KeyTableVersion
//		memcpy(&tmpKey[0], &bit[132], 10);
//        KeyTableVersion = BitArrayToByte(&tmpKey[0],10);
//
//        // Check Version Number & Application Status
//        shlArray(&buffer[0],  0x64, 2);
//
//		pan4Settlement(buffer);
//
////        ret &= (buffer[0] == VersionNumber); // Check Version Number
//        ret = ret && (buffer[8] == 0x0F); // Check Application Status 15 (Active)
//
//
//        // Check Application End Validity Date
//
//        uchar YearBit[7];
//        uchar MonthBit[4];
//        uchar DayBit[5];
//        long YearCard, MonthCard, DayCard;
//
//		memcpy(&YearBit[0], &bit[106], 7);
//		memcpy(&MonthBit[0], &bit[113], 4);
//		memcpy(&DayBit[0], &bit[117], 5);
//
//        YearCard = BitArrayToLong(&YearBit[0], 7);
//        YearCard += 1990;
//        MonthCard = BitArrayToLong(&MonthBit[0], 4);
//        DayCard = BitArrayToLong(&DayBit[0], 5);
//
//		setExpirationDate(YearCard, MonthCard, DayCard, &simorqCard.expirationDate);
//
////        if (YearCard < year)
////            ret = 0;
////        else if (YearCard == year)
////        {
////            if (MonthCard < month)
////                ret = 0;
////            else if (MonthCard == month)
////            {
////                if (DayCard <= day)
////                    ret = 0;
////            }
////        }
//
//        // Check Network ID
//
//		memcpy(&tmpBitnetwork[0], &bit[10], 24);
//        BitArrayToByteArray(&tmpBitnetwork[0], &tmpBytenetwork[0], 24);
//
//        ret = ret && (memcmp(&tmpBytenetwork[0],&NetworkID[0],3) == 0);
//
//        // read Application Serial Number
//		memcpy(&tmpBitSerialNumber[0], &bit[34], 32);
//        long serialNumber = BitArrayToLong(&tmpBitSerialNumber[0],32);
//
//        // Check Application Product Index
//
//        memcpy(&tmpBitproduct[0], &bit[292], 32);
//        BitArrayToByteArray(&tmpBitproduct[0], &tmpByteproduct[0], 32);
//
//        if(tmpByteproduct[0] != InternalProductID)
//            if(tmpByteproduct[1] != InternalProductID)
//                if(tmpByteproduct[2] != InternalProductID)
//                    if(tmpByteproduct[3] != InternalProductID)
//                        ret = 0;
//
//        // Check ApplicationOwnerID & ApplicationRetailerID
//        int applicationOwnerID, applicationRetailerID;
//		memcpy(&tmpBit[0], &bit[154], 138);
//		applicationId4Settlement(&tmpBit[0]);
//
//		memcpy(&tmpApplicationOwnerID[0], &tmpBit[0], 20);
//		memcpy(&tmpApplicationRetailerID[0], &tmpBit[34], 20);
//
//        applicationOwnerID = BitArrayToInt(&tmpApplicationOwnerID[0], 20);
//        applicationRetailerID = BitArrayToInt(&tmpApplicationRetailerID[0], 20);
//
//        if((applicationOwnerID != ApplicationOwnerID) || (applicationRetailerID != ApplicationRetailerID))
//            ret = 0;
//
//        return ret;
//}
//uchar CheckProductRetailers(long year, long month, long day)
//{
//
//        uchar ret = 1;
//
//        uchar buffer[80];
//        uchar bit[640];
//        uchar tmpBit[138];
//        uchar tmpBytenetwork[3];
//        uchar tmpBitnetwork[24];
//
//        memset(&buffer[0], 0, sizeof(buffer));
//		memset(&bit[0], 0, sizeof(bit));
//		memset(&tmpBit[0], 0, sizeof(tmpBit));
//		memset(&tmpBytenetwork[0], 0, sizeof(tmpBytenetwork));
//		memset(&tmpBitnetwork[0], 0, sizeof(tmpBitnetwork));
//
//
//        uchar tmpInternalProductID[8];
//        uchar tmpProductOwnerID[20];
//        uchar tmpProductRetailerID[20];
//
//        memset(&tmpInternalProductID[0], 0, sizeof(tmpInternalProductID));
//		memset(&tmpProductOwnerID[0], 0, sizeof(tmpProductOwnerID));
//		memset(&tmpProductRetailerID[0], 0, sizeof(tmpProductRetailerID));
//
//        uchar i;
//        for (i = 0; i < 4; i++)
//        {
//            uchar iret;
//
//			memset(&buffer[0], 0, sizeof(buffer));
//
//            iret = DES_ReadStandardFile( 0x05, (80 * i), &buffer[0], 80);
//
//            ByteArrayToBitArray(&buffer[0], 80, &bit[0]);
//            shlArray(&buffer[0], 0x50, 2);
//
//            if ((buffer[0x01] == InternalProductID) && iret == 1) // Check Internal Product ID
//                break;
//        }
//        if (i == 4)
//            ret = 0;
//
//        whichRecordOfApplicationProductIndex = i;
//
////        ret &= (buffer[0x00] == VersionNumber); // Check Version Number
//
//        // Check Network ID
//
//		memcpy(&tmpBitnetwork[0], &bit[376], 24);
//        BitArrayToByteArray(&tmpBitnetwork[0], &tmpBytenetwork[0], 24);
//
//		ret = ret && (memcmp(&tmpBytenetwork[0],&NetworkID[0],3) == 0);
//
//        // Check Product End Validity Date
//
//        uchar YearBit[7];
//        uchar MonthBit[4];
//        uchar DayBit[5];
//        long YearCard, MonthCard, DayCard;
//
//		memcpy(&YearBit[0], &bit[296], 7);
//		memcpy(&MonthBit[0], &bit[303], 4);
//		memcpy(&DayBit[0], &bit[307], 5);
//
//        YearCard = BitArrayToLong(&YearBit[0], 7);
//        YearCard += 1990;
//        MonthCard = BitArrayToLong(&MonthBit[0], 4);
//        DayCard = BitArrayToLong(&DayBit[0], 5);
//
//        /*String strMonthCard = "" + MonthCard;
//        String strDayCard = "" + DayCard;
//
//        if(strMonthCard.length() == 1)
//            strMonthCard = "0"+strMonthCard;
//        if(strDayCard.length() == 1)
//            strDayCard = "0"+strDayCard;
//
//        simorqCard.setExpirationDate(""+YearCard+strMonthCard+strDayCard);*/
//
////        if (YearCard < year)
////            ret = 0;
////        else if (YearCard == year)
////        {
////            if (MonthCard < month)
////                ret = 0;
////            else if (MonthCard == month)
////            {
////                if (DayCard <= day)
////                    ret = 0;
////            }
////        }
//
//
//        ///////////////////
//
//        // Product Services
//        // bit 8 of product services must be 1
//        ret = ret && (bit[375] == 1);
//
//        // Check ProductOwnerID & ProductRetailerID
//        int productOwnerID, productRetailerID;
//		memcpy(&tmpBit[0], &bit[18], 138);
//        productId4Settlement(&tmpBit[0]);
//
//
//		memcpy(&tmpProductOwnerID[0], &tmpBit[0], 20);
//		memcpy(&tmpProductRetailerID[0], &tmpBit[34], 20);
//
//        productOwnerID = BitArrayToInt(&tmpProductOwnerID[0], 20);
//        productRetailerID = BitArrayToInt(&tmpProductRetailerID[0], 20);
//
//        if((productOwnerID != ProductOwnerID) || (productRetailerID != ProductRetailerID))
//            ret = 0;
//
//
//        return ret;
//
//}
//uchar CheckProductServiceProviders()
//{
//	uchar ret = 1;
//
//	uchar buffer[19];
//	uchar bit[152];
//
//
//	memset(&buffer[0], 0, sizeof(buffer));
//	memset(&bit[0], 0, sizeof(bit));
//
//	ret = ret && DES_ReadStandardFile(0x06, (19 * whichRecordOfApplicationProductIndex), &buffer[0], 0x13);
//
//	shlArray(&buffer[0], 0x13, 2);
//
//	//        ret &= (buffer[0x00] == VersionNumber); // Check Version Number
//	ret = ret && (buffer[0x01] == 0x0F); // Check Product Status 15 (Active)
//	
//	return ret;
//}
//uchar ValidateCard(long year, long month, long day) {
//	uchar ret = 1;
//
//	uchar AID[3];
//	memset(&AID[0], 0, sizeof(AID));
//
//	// Get ApplicationID (AID)
//	ret = ret && getAID(&piccAPDUResp);
//	memcpy(&AID[0], &piccAPDUResp.DataOut[0], 3);
//
//	ret = ret && GetVersion();
//
//	ret = ret && SelectApp();
//
//	ret = ret && simorqTejaratInitial();
//
//	// Check ApplicationID (AID)
//	ret = ret && (memcmp(ApplicationID, &AID[0], 3) == 0);
//
//	ret = ret && CheckApplicationEnvironmentData(year, month, day);
//
//	// key table read
//
//	ret = ret && DES_AuthenticateCard(1, KeyIndex1);
//
//	ret = ret && CheckProductRetailers(year, month, day);
//
//	ret = ret && CheckProductServiceProviders();
//
//	internalProductId4Settlement();
//
//	return ret;
//}
//struct SimorqCard readBalance(long year, long month, long day) {
//	uchar error = 0xFF;
//	uchar ret;
//	ulong balance[] = { 0 };
//	char *pcPiccType;
//	unsigned char *pucATQx;
//	unsigned char *pucRATS;
//	unsigned char *pucUID;
//	unsigned char *pucSAK;
//	int iret;
//
//	if ((OsPiccPoll(&pcPiccType, &pucATQx) == 0x00) && (OsPiccAntiSel(pcPiccType, &pucUID, pucATQx, &pucSAK) == 0x00) && (OsPiccActive(pcPiccType, &pucRATS) == 0x00)) {
//		//OsBeep(1, 50);
//		Beef(10, 50);
//
//		if (ValidateCard(year, month, day)) {
//			ret = DES_AuthenticateCard(5, KeyIndex5);
//			ret &= DES_GetValue(DES_GET_BALANCE, &balance[0]);
//			if (ret) {
//				error = 0x00;
//			}
//			else {
//				error = 0x04;
//			}
//		}
//		else {
//			error = 0x02;
//		}
//	}
//	else {
//		error = 0x01;
//	}
//
//	//OsPiccClose();
//	PiccClose();
//	simorqCard.balance = balance[0];
//	simorqCard.errorCode = error;
//	return simorqCard;
//}
//struct SimorqCard debit(long amount, long year, long month, long day, long hour, long minute, long second)
//{
//
//	uchar error = 0xFF;
//    uchar ret;
//
//	long new_balance[] = {0};
//    long prev_balance[] = {0};
//
//    char* pcPiccType;
//    unsigned char* pucATQx;
//    unsigned char *pucRATS;
//    unsigned char *pucUID;
//    unsigned char* pucSAK;
//    int iret;
//
//    if ((OsPiccPoll(&pcPiccType, &pucATQx) == 0x00) &&
//    		(OsPiccAntiSel(pcPiccType, &pucUID, pucATQx, &pucSAK ) == 0x00) &&
//    		(OsPiccActive(pcPiccType, &pucRATS) == 0x00))
//    {
//		OsBeep(1,50);
//
//		if (ValidateCard(year, month, day))
//		{
//			transactionNo = getTransactionNo();
//
//			ret = SaveDESCardLogDebit(amount, year, month, day, hour, minute, second);
//
//            ret &= DES_AuthenticateCard(5, KeyIndex5);
//
//            ret &= DES_GetValue(DES_GET_BALANCE, &prev_balance[0]);
//
//            if (amount > prev_balance[0])
//            {
//                ret = 0;
//                error = 0x03;
//            }
//
//            ret &= DES_Debit(0x0C, amount);
//
//            if (!ret)
//            {
//                DES_AbortTransaction();
//
//				if(error != 0x03)
//                    error = 0x04;
//            }
//            else
//            {
//                if(DES_CommitTransaction())
//				{
//					new_balance[0] = prev_balance[0] - amount;
//
//				    error = 0x00;
//				}else{
//					error = 0x04;
//				}
//            }
//		}
//		else
//            error = 0x02;
//	}
//	else
//		error = 0x01;
//
//	OsPiccClose();
//
//	simorqCard.transactionNo = transactionNo;
//	simorqCard.balanceBeforeDebit = prev_balance[0];
//	simorqCard.balanceAfterDebit = new_balance[0];
//	simorqCard.errorCode = error;
//
//	return simorqCard;
//}
//struct SimorqCard credit(long amount, long year, long month, long day, long hour, long minute, long second) {
//	uchar error = 0xFF;
//	uchar ret;
//
//	long new_balance[] = { 0 };
//	long prev_balance[] = { 0 };
//
//	char* pcPiccType;
//	unsigned char *pucATQx;
//	unsigned char *pucRATS;
//	unsigned char *pucUID;
//	unsigned char *pucSAK;
//	int iret;
//
//	if ((OsPiccPoll(&pcPiccType, &pucATQx) == 0x00) &&
//		(OsPiccAntiSel(pcPiccType, &pucUID, pucATQx, &pucSAK) == 0x00) &&
//		(OsPiccActive(pcPiccType, &pucRATS) == 0x00)) {
//		OsBeep(1, 50);
//
//		if (ValidateCard(year, month, day)) {
//			transactionNo = getTransactionNo();
//			transactionNoCredit = getTransactionNoCharge();
//
//			ret = DES_AuthenticateCard(5, KeyIndex5);
//
//			ret &= DES_GetValue(DES_GET_BALANCE, &prev_balance[0]);
//
//			if (amount + prev_balance[0] > 2000000) {
//				ret = 0;
//				error = 0x03;
//			}
//
//			ret &= DES_AuthenticateCard(6, KeyIndex6);
//
//			ret &= DES_Credit(0x0C, amount);
//
//			ret &= SaveDESCardLogCredit(amount, year, month, day, hour, minute, second);
//
//			if (!ret) {
//				DES_AbortTransaction();
//
//				if (error != 0x03)
//					error = 0x04;
//			} else {
//				if (DES_CommitTransaction()) {
//					new_balance[0] = prev_balance[0] + amount;
//
//					error = 0x00;
//				}
//				else {
//					error = 0x04;
//				}
//			}
//		}
//		else
//			error = 0x02;
//	}
//	else
//		error = 0x01;
//
//	OsPiccClose();
//
//	simorqCard.transactionNo = transactionNo;
//	simorqCard.balanceBeforeCredit = prev_balance[0];
//	simorqCard.balanceAfterCredit = new_balance[0];
//	simorqCard.errorCode = error;
//
//	return simorqCard;
//}
//struct SimorqCard report() {
//	uchar error = 0xFF;
//	uchar ret;
//	ulong balance[] = { 0 };
//	char *pcPiccType;
//	unsigned char *pucATQx;
//	unsigned char *pucRATS;
//	unsigned char *pucUID;
//	unsigned char *pucSAK;
//	int iret;
//	////////////////////////////
//	int year[10];
//	int month[10];
//	int day[10];
//	int hour[10];
//	int minute[10];
//	int second[10];
//	uchar EventCode[10];
//
//	long amount[10];
//	int count[] = { 0 };
//	////////////////////////////
//	DWORD dwMiladiDate = 0;
//	DWORD dwShamsiDate = 0;
//
//	//PiccDetect()
//
//	if ((OsPiccPoll(&pcPiccType, &pucATQx) == 0x00)
//		&&
//		(OsPiccAntiSel(pcPiccType, &pucUID, pucATQx, &pucSAK) == 0x00)
//		&&
//		(OsPiccActive(pcPiccType, &pucRATS) == 0x00)) {
//
//		OsBeep(1, 50);
//
//		if (ValidateCard(year, month, day)) {
//			ret = DES_AuthenticateCard(1, KeyIndex1);
//
//			ret &= ReadApplicationEventLog(&year[0], &month[0], &day[0], &hour[0], &minute[0], &second[0], &EventCode[0], &amount[0], &count[0]);
//			if (ret) {
//				int i;
//				for (i = 0; i < count[0]; i++) {
//					sprintf(simorqCard.report[i].miladiDate, "%04d/%02d/%02d", year[i], month[i], day[i]);
//					sprintf(simorqCard.report[i].time, "%02d:%02d:%02d", hour[i], minute[i], second[i]);
//
//					dwMiladiDate = utlSetDate(year[i], month[i], day[i]);
//					utlMiladi2Shamsi(dwMiladiDate, &dwShamsiDate);
//					sprintf(simorqCard.report[i].jalaliDate, "%04d/%02d/%02d",
//						utlGetYear(dwShamsiDate), utlGetMonth(dwShamsiDate), utlGetDay(dwShamsiDate));
//
//					// 7 --> debit, 4 --> load, 1 --> check in, 2 --> check out
//					simorqCard.report[i].transactionType = EventCode[i];
//
//					//            		if(EventCode[i] == 7) // debit
//					//            			sprintf(simorqCard.report[i].transactionType , "مصرف");
//					//            		else if (EventCode[i] == 4) // load
//					//            			sprintf(simorqCard.report[i].transactionType , "شارژ");
//					//            		else if (EventCode[i] == 1) // check in
//					//            		    sprintf(simorqCard.report[i].transactionType , "ثبت ورود");
//					//            		else if (EventCode[i] == 2) // check out
//					//            		    sprintf(simorqCard.report[i].transactionType , "ثبت خروج");
//					//            		else
//					//            			sprintf(simorqCard.report[i].transactionType , "");
//
//					simorqCard.report[i].amount = amount[i];
//				}
//				simorqCard.reportcounter = count[0];
//
//				error = 0x00;
//			}
//			else {
//				error = 0x04;
//			}
//		}
//		else {
//			error = 0x02;
//		}
//	}
//	else {
//		error = 0x01;
//	}
//	//OsPiccClose();
//	PiccClose();
//
//	simorqCard.balance = balance[0];
//	simorqCard.errorCode = error;
//
//	return simorqCard;
//}

