#include "../Inc/Common.h"

#include "../Inc/Shift.h"

Shift mainShift;
Shift subShift[BUSINESS_ID_MAXIMUM_SUB_COUNT];
//#include "../Src/MulMer/dmgFile.h"
//#include "../Src/MulMer/MulFile.h"
#include "../Inc//Utility.h"

/*
int sh_InitializeShiftBatch(void)
{
	int fRet = SUCCESSFULL;
	DWORD hFile;
	WORD wLen ;
	struct FILE_STRUCT* fs;
	
	DWORD dwFileLen = file_GetFileSizeByName(SHIFT_BATCH_FILE);
	if (dwFileLen == 0) 
	{
		return sh_CreateNewShift();
	}
	else 
	{
		fs = file_OpenFile(SHIFT_BATCH_FILE);
	}
	file_SeekFile(fs, 0, SEEK_FROM_END);
	file_WriteFile(fs, &_Current_Shift, sizeof(_Current_Shift));
	file_CloseFile(fs);

	//DWORD dwFileLen = mulGetFileIndexSize(SHIFT_BATCH_FILE);
	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile || !dwFileLen)
	{
		return sh_CreateNewShift();
	}
	wLen = sizeof(ShiftBatchhInfo);
	dmgFileSeek(hFile,dwFileLen-wLen,DMG_FILE_SEEK_SET);
	//dmgFileRead(hFile,(BYTE*)&m_MerchantInfo.shift ,&wLen);
	if (sh_GetTerminalShiftStatus() == TERMINAL_SHIFT_CLOSE)
	{
		//m_MerchantInfo.shift.m_dwShiftNo = 0;
		//strcpy(m_MerchantInfo.shift.m_szUserID , "0");
	}
	dmgFileClose(hFile);
	return fRet;
}/*
int	sh_CreateNewShift(void)
{
	int fRet = SUCCESSFULL;
	DWORD hFile;
	ShiftBatchhInfo record;
	struct DATE_TIME dt;
	char szDate[9] ={0} , szTime[7] ={0};

	memset((void *)&record, 0, sizeof(ShiftBatchhInfo));

	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_CREATE);
	if(!hFile)
		return FAIL;

	strcpy(record.m_szDate1,ZERO_FIXED_DATE);
	strcpy(record.m_szTime1,ZERO_FIXED_TIME);

	rtc_GetCurrentDateTime(&dt);
	sprintf(szDate, "%02d/%02d/%04d", dt.Day, dt.Month, dt.Year);
	sprintf(szTime, "%02d%02d%02d", dt.Hour, dt.Minute, dt.Second);

	memcpy(record.m_szDate2,szDate,8);
	memcpy(record.m_szTime2,szTime,6);

	record.m_dwShiftNo = 0;
	strcpy(record.m_szUserID , "0");
	dmgFileWrite(hFile,(BYTE*)&record,sizeof(record));
	dmgFileClose(hFile);
	memcpy(&m_MerchantInfo.m_CurShift, &record,sizeof(record));

	return fRet;
}
int sh_Reset_ShiftNo(BYTE IsChangeShiftType)
 {
	int Ret = SUCCESSFULL;
	char szCurDate[8 + 1] = { 0 }, szDate[16] = { 0 }, buff[20] = { 0 };
	int state = 0;
	DWORD hReg = 0;
	char szCurDate[8 + 1]={0};
	struct DATE_TIME dt;

	rtc_GetCurrentDateTime(&dt);
	sprintf(szCurDate, "%02d/%02d/%04d", dt.Day, dt.Month, dt.Year);

	state = sh_GetTerminalShiftStatus();
	if(IsChangeShiftType)
	{
		hReg = dmgFileOpen(TERMINAL_SHIFT_RESET_HFILE, FILE_OPEN_MODE_CREATE);
		if(!hReg)
		{
			dmgFileClose(hReg);
			return FAIL;
		}
		strcpy(buff, "shift should be reset");
		Ret = (dmgFileWrite(hReg,(char *)buff,strlen(buff))==SUCCESSFULL)?SUCCESSFULL:FAIL;
		dmgFileClose(hReg);

		if (state == TERMINAL_SHIFT_OPEN)
			Ret = sh_EndCurrentShift();
	}
	else
	{
		if(state == TERMINAL_SHIFT_OPEN)
			strcpy(szDate, m_MerchantInfo.m_CurShift.m_szDate1);
		else if(state == TERMINAL_SHIFT_CLOSE)
			strcpy(szDate, m_MerchantInfo.m_CurShift.m_szDate2);

	 if (memcmp(szDate, szCurDate, 8) != 0)
	 {
		hReg =	dmgFileOpen(TERMINAL_SHIFT_RESET_HFILE,FILE_OPEN_MODE_CREATE);
		if(!hReg)
		{
				dmgFileClose(hReg);
				return FAIL;
			}
			strcpy(buff, "shift should be reset");
		Ret = (dmgFileWrite(hReg,(char *)buff,strlen(buff))==SUCCESSFULL)?SUCCESSFULL:FAIL;
			dmgFileClose(hReg);

			if (state == TERMINAL_SHIFT_OPEN)
				Ret = sh_EndCurrentShift();
		}
	}
	return (Ret);
}
int	sh_StartCurrentShift(void)
{
	int fRet = SUCCESSFULL;
	DWORD dw_shiftNumber = 0;
	DWORD hFile , hFile1 ;
	DWORD dwLen=	0;
	WORD wLen =		0;	
	BYTE byaUserdata[50]		=	{0};
	char szMessageCaption[50]	=	{0};
	char szMessage[100]			=	{0};
	BYTE by_temp[100]			=	{0};
	BYTE by_shiftNumber[10]		=	{0};
	char tmp[100]={0} , tmp1[10]={0};
	ShiftBatchhInfo record ;
	char szUser[20]={0};
	WORD wUserLen = 10;
	DWORD dwLen1 = 0 ;
	int ShiftType = 0;
	char szCurDate[8 + 1]={0};
	char szCurTime[6 + 1]={0};
	struct DATE_TIME dt;

	memset(&record, 0, sizeof(ShiftBatchhInfo));

	//check the logon saghar?

	sh_Reset_ShiftNo(false);
	ShiftType = m_MerchantInfo.m_CurShift.m_byShiftType;

	if(ShiftType == TUI_TERMINAL_SHIFT_USERS)
	{
		if(!sh_IsShifdefineUser())
		{
			dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_FIRST_DEFINE_USERID));
			return false;
		}
	}
	dwLen = mulGetFileIndexSize(SHIFT_BATCH_FILE);

	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
		return FAIL;

	wLen = sizeof(record);
	if(dwLen)
		dmgFileSeek(hFile,dwLen - wLen,DMG_FILE_SEEK_SET);
	dmgFileRead(hFile,(BYTE*)&record,&wLen);
	dmgFileClose(hFile);

	if ( ((strcmp(record.m_szDate2, ZERO_FIXED_DATE) == 0) && (strcmp(record.m_szTime2, ZERO_FIXED_TIME) == 0)) )
	{
		dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_ALREADY_OPEN));				
		return FAIL;
	}
    if(ShiftType == TUI_TERMINAL_SHIFT_USERS)
	{
		hFile1 = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_WRITE);
		if(sh_CheckShiftUserPass((char *)szUser)!= SUCCESSFULL)
			return FAIL;
	}
	if(ShiftType == TUI_TERMINAL_SHIFT_NORMAL)
		strcpy(szUser , "0");

	rtc_GetCurrentDateTime(&dt);
	sprintf(szCurDate, "%02d/%02d/%04d", dt.Day, dt.Month, dt.Year);
	sprintf(szCurTime, "%02d%02d%02d", dt.Hour, dt.Minute, dt.Second);

	strcpy(record.m_szDate1,szCurDate);
	strcpy(record.m_szTime1,szCurDate);

	strcpy(record.m_szDate2,ZERO_FIXED_DATE);
	strcpy(record.m_szTime2,ZERO_FIXED_TIME);
	strcpy(record.m_szUserID,szUser);
	
	if(dmgFileGetSize(TERMINAL_SHIFT_RESET_HFILE))
	{
		record.m_dwShiftNo = 1;
		dmgFileRemove(TERMINAL_SHIFT_RESET_HFILE);
	}
	else 
	{
		if (record.m_dwShiftNo < 0xFFFFFFFE)
			record.m_dwShiftNo++;
	}

	record.m_byShiftType = m_MerchantInfo.m_CurShift.m_byShiftType;

	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_UPDATE);
	dmgFileSeek(hFile,0,DMG_FILE_SEEK_END);
	dmgFileWrite(hFile,(BYTE*)&record,sizeof(record));
	dmgFileClose(hFile);
	memcpy(&m_MerchantInfo.m_CurShift,&record,sizeof(record));

	memset(szMessage, 0, sizeof(szMessage));
	memset(szMessageCaption, 0, sizeof(szMessageCaption));
	memset(by_temp, 0, sizeof(by_temp));

	dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_OPEN_SUCCESS));
	dis_ClearScreen();

	sprintf(by_shiftNumber, "%d", record.m_dwShiftNo);
	//strReverse(by_shiftNumber);	
	sprintf(by_temp, "%s %s", by_shiftNumber, szMessage + 14);
	memcpy(szMessage + 14, by_temp, strlen((BYTE*)by_temp));

	dis_ShowTextCenter(2 , (char *)szMessageCaption);

	return SUCCESSFULL;
}
int	sh_EndCurrentShift()
{
	int fRet = SUCCESSFULL;
	DWORD hFile=0 , hFile1=0;
	DWORD dwLen = 0;
	WORD wLen	= 0;
	ShiftBatchhInfo record ;
	BYTE byaUserdata[50]		=	{0};
	char szMessageCaption[50]	=	{0};
	char szMessage[100]			=	{0};
	BYTE by_temp[100]			=	{0};
	BYTE by_shiftNumber[10]		=	{0};
	char szUser[20]={0};
	WORD wUserLen = 10;
	int ShiftType = 0;
	char UserID[10+1] = {0};
	DWORD ShiftNo = 0;
	char szCurTime[6 + 1]={0};
	char szCurDate[8 + 1]={0};
	struct DATE_TIME dt;
	unsigned char byKey;

    ShiftType = m_MerchantInfo.m_CurShift.m_byShiftType;;

	//check logon saghar?

	memset(&record, 0, sizeof(ShiftBatchhInfo));
    strcpy(UserID , m_MerchantInfo.m_CurShift.m_szUserID);
	ShiftNo =  m_MerchantInfo.m_CurShift.m_dwShiftNo;

	dwLen = mulGetFileIndexSize(SHIFT_BATCH_FILE);

	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
		return FAIL;

	wLen = sizeof(record);
	if(dwLen)
		dmgFileSeek(hFile,dwLen - wLen,DMG_FILE_SEEK_SET);
	dmgFileRead(hFile,(BYTE*)&record,&wLen);
	dmgFileClose(hFile);

	if ( !((strcmp(record.m_szDate2, ZERO_FIXED_DATE) == 0) && (strcmp(record.m_szTime2, ZERO_FIXED_TIME) == 0)) )
	{
		if(ShiftType != TUI_TERMINAL_SHIFT_AUTO)
			dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_ALREADY_CLOSED));
		return FAIL;
	}
	rtc_GetCurrentDateTime(&dt);
	if(ShiftType == TUI_TERMINAL_SHIFT_AUTO)
	{
		char tmp[10]={0};

		sprintf(tmp, "%02d%02d%02d", dt.Hour, dt.Minute, dt.Second);
		strncpy(szCurTime, (char *)tmp , 4);
		strncpy(record.m_szTime2, (char *)szCurTime , 6);
	}
	else
	{
		rtc_GetCurrentDateTime(&dt);
		sprintf(szCurTime, "%02d%02d%02d", dt.Hour, dt.Minute, dt.Second);
		strcpy(record.m_szTime2, (char *)szCurTime);
	}
	sprintf(szCurDate, "%02d/%02d/%04d", dt.Day, dt.Month, dt.Year);
	sprintf(szCurTime, "%02d%02d%02d", dt.Hour, dt.Minute, dt.Second);
	
	strcpy(record.m_szDate2, (char *)szCurDate);

	//PrintStr("shift date " , record.m_szDate2);
	//PrintStr("shift time " , record.m_szTime2);
	
	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_WRITE);
	if(!hFile)
		return FAIL;

	wLen = sizeof(ShiftBatchhInfo);
	if(dwLen)
		dmgFileSeek(hFile,dwLen-wLen,DMG_FILE_SEEK_SET);
	dmgFileWrite(hFile,(BYTE*)&record,wLen);
	dmgFileClose(hFile);

	sh_InitializeShiftBatch();

	memset(szMessage, 0, sizeof(szMessage));
	memset(szMessageCaption, 0, sizeof(szMessageCaption));
	memset(by_temp, 0, sizeof(by_temp));

	dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_CLOSE_SUCCESS));
	dis_ClearScreen();

	if(ShiftType != TUI_TERMINAL_SHIFT_AUTO)
	{
		sprintf(by_shiftNumber, "%d", record.m_dwShiftNo);
		//strReverse(by_shiftNumber);	
		sprintf(by_temp, "%s %s", by_shiftNumber, szMessage + 14);
		memcpy(szMessage + 14, by_temp, strlen((BYTE*)by_temp));

		dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_PRINT_BATCH_DATA));
		byKey = kb_GetKeyWait();
		if (byKey == KEY_ENTER)
		{
			dis_ClearScreen();			
			return //sh_ReportShiftBatch_new(ShiftNo,g_shp.m_TerminalRegistry.m_dwBatchNumber,true , UserID , record.m_szTime1 , record.m_szTime2 , record.m_szDate1 , record.m_szDate2);

		}
		dis_ClearScreen();
	}

	return SUCCESSFULL;
}
int sh_GetTerminalShiftStatus(void)
{
	DWORD hFile		= 0;
	DWORD dwLen		= 0;
	WORD wLen		= 0;
	ShiftBatchhInfo record;
	
	memset(&record, 0, sizeof(ShiftBatchhInfo));
	dwLen = mulGetFileIndexSize(SHIFT_BATCH_FILE);
	if (dwLen == 0)
		return FAIL;
	
	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		return FAIL;
	}
	
	wLen = sizeof(record);
	if(dwLen)
		dmgFileSeek(hFile,dwLen - wLen,DMG_FILE_SEEK_SET);
	dmgFileRead(hFile,(BYTE*)&record,&wLen);
	dmgFileClose(hFile);
	
	if (((strcmp(record.m_szDate2, ZERO_FIXED_DATE) == 0) && (strcmp(record.m_szTime2, ZERO_FIXED_TIME) == 0) &&
		(strcmp(record.m_szDate1, ZERO_FIXED_DATE) == 0) && (strcmp(record.m_szTime1, ZERO_FIXED_DATE) == 0)) )
	{
		return TERMINAL_HAS_NO_SHIFT;
	}
	else
	if (((strcmp(record.m_szDate2, ZERO_FIXED_DATE) == 0) && (strcmp(record.m_szTime2, ZERO_FIXED_TIME) == 0) &&
		(strcmp(record.m_szDate1, ZERO_FIXED_DATE) != 0) && (strcmp(record.m_szTime1, ZERO_FIXED_DATE) != 0)) )
	{
		return TERMINAL_SHIFT_OPEN;
	}
	else
	if (((strcmp(record.m_szDate2, ZERO_FIXED_DATE) != 0) && (strcmp(record.m_szTime2, ZERO_FIXED_TIME) != 0) &&
		(strcmp(record.m_szDate1, ZERO_FIXED_DATE) != 0) && (strcmp(record.m_szTime1, ZERO_FIXED_DATE) != 0)) )
	{
		return TERMINAL_SHIFT_CLOSE;
	}
	
	return FAIL;	
}
int sh_GetShiftUser(DWORD dw_shiftNo , char *o_shiftUser)
{
	WORD wLen=10 ,wSelected = 0;
	DWORD  dwLen = 0;
	BYTE byItemFlag = false;
	int fRet				    =	FAIL;
	ListItem listItems[2]  		=   {0};
	DWORD hFile;

	hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_READ);
	dwLen = mulGetFileIndexSize(SHIFT_USERID_FILE);

	memset(&listItems, 0 , 2 * sizeof(ListItem));
	strcpy(listItems[0].m_lpszItemString, (char *)res_GetString(IDS_SHIFT_INCLUDE_ALL_USERS));
	listItems[0].m_dwItemIdx = 0;

	strcpy(listItems[1].m_lpszItemString, (char *)res_GetString(IDS_SHIFT_SELECT_USER));
	listItems[1].m_dwItemIdx = 1;

	wSelected = 0;
	if(util_DisplayList(res_GetString(IDS_CAUTION),res_GetString(IDS_SHIFT_USER_NO), listItems, 2 ,&wSelected) != SUCCESSFULL)
		return FAIL;

	if (wSelected == 0)
		return ALL_USERS;

	wLen = 10;
	memset(byaUserdata, 0, sizeof(byaUserdata));
	fRet = util_GetCustomerDataWithID(res_GetString(IDS_CAUTION),res_GetString(IDS_SHIFT_USER_NO),&wLen,byaUserdata,1);

	if(fRet != SUCCESSFULL)
		return FAIL;

	fRet = sh_SearchShiftNoAndUser(dw_shiftNo , (char*)byaUserdata);
	if (fRet != PE_SUCCESSFUL)
	{
		dis_ClearScreen();
		util_showMessageBox(res_GetString(IDS_ERROR),res_GetString(IDS_SHIFT_USER_NOT_FOUND),MB_WAIT_TIME_OUT,MB_ERROR);
		dmgClearScreen(DMG_DSP_ALLLINES);
		return FAIL;
	}
	strcpy((char*)o_shiftUser , (char*)byaUserdata);
	return SUCCESSFULL;
}
int	sh_ShowCurShiftInfo(void)
{
	int fRet;
	char szText[50]={0},szTemp[50] = {0},szShftNumber[20] = {0},szDate[20] = {0},szTime[10] = {0} , szUserId[20] = {0};
	char szCaption[50];
	int len , ShiftType = 0;

	ShiftType = m_MerchantInfo.m_CurShift.m_byShiftType;
	if ( sh_GetTerminalShiftStatus() != TERMINAL_SHIFT_OPEN) 
	{
		util_showMessageBox(res_GetString(IDS_CAUTION),res_GetString(IDS_SHIFT_IS_CLOSED),MB_WAIT_FOR_USER,MB_ERROR);
		return FAIL;
	}

	if (ShiftType == TUI_TERMINAL_SHIFT_AUTO )
	{
		char i_Time[7]={0};
		ShiftAutoInfo record1;
		struct DATE_TIME dt;

		rtc_GetCurrentDateTime(&dt);
		sprintf(i_Time, "%02d%02d%02d", dt.Hour, dt.Minute, dt.Second);

		sh_FindEndTime(m_MerchantInfo.m_CurShift.m_dwShiftNo , &record1);
		if(!(strcmp(record1.m_szTime1, i_Time) <= 0 &&  strcmp(i_Time , record1.m_szTime2 ) < 0))
		{
			sh_EndCurrentShift();
			util_showMessageBox(res_GetString(IDS_CAUTION),res_GetString(IDS_SHIFT_IS_CLOSED),MB_WAIT_FOR_USER,MB_ERROR);
		    return FAIL;
		}
	}
	if(ShiftType == TUI_TERMINAL_SHIFT_USERS)
	{
		tuiGetMessage(TUI_STR_USER,(BYTE*)szTemp);
		strTrimSpace(szTemp);
		strcpy(szUserId , g_shp.m_CurShift.m_szUserID);
		//strReverse(szUserId);
		sprintf(szCaption,"%s:%s",szTemp,szUserId);
	}
	else
	{
	if(g_shp.m_byLanguage == TUI_TERMINAL_LANGUAGE_PERSIAN)
		strcpy(szCaption,STR_CUR_SHIFT_CAPTION_FA);
	else
		strcpy(szCaption,STR_CUR_SHIFT_CAPTION_EN);
	}

	tuiGetMessage(STR_SHIFT_BATCH_NO,(BYTE*)szTemp,g_shp.m_byLanguage);
	strTrimSpace(szTemp);
	sprintf(szShftNumber, "%ld", g_shp.m_CurShift.m_dwShiftNo);
	strReverse(szShftNumber);
	sprintf(szText,"%s:%s",szTemp,szShftNumber);
	memset(szText+strlen(szText),' ',48-strlen(szText));
	strcpy(szDate , g_shp.m_CurShift.m_szDate1);
	peFormatDate(szDate,g_shp.m_byLanguage);
	strcpy(szTime , g_shp.m_CurShift.m_szTime1);
	peFormatTime(szTime,false);
	tuiGetMessage(STR_SHIFT_INITIAL_DATE,(BYTE*)szTemp,g_shp.m_byLanguage);
	strTrimSpace(szTemp);
	len = strlen(szTemp)>16 ? 16:strlen(szTemp);
	memcpy(szText+16+(16 - len)/2,szTemp,len);


	sprintf(szText+32,"%s-%s",szDate,szTime);
	strReverse(szText+32);
	ConvertToFarsiNumber((BYTE*)szText);

	dis_ClearScreen();
	fRet = showMessageBox(szCaption,szText,DMG_MB_WAIT_FOR_ENTER,DMG_MB_INPUT_BOX | DMG_MB_TREE_LINE,g_shp.m_byLanguage);

	return fRet;
}
/*
FRESULT peCreateShftTmpFile(void)
{
	HFILE hFile=0,hTmpFile=0;
	DWORD dwSize=0, dwRecordCount=0;
	WORD wLen=0;
	ShiftUserInfo record;
	DWORD i=0;

	dmgFileRemove(TEMP_USER_FILE);
	hTmpFile = dmgFileOpen(TEMP_USER_FILE,FILE_OPEN_MODE_CREATE);
	if(!hTmpFile)
	{
		dmgFileClose(hTmpFile);
		return PE_FAIL;
	}
	dmgFileClose(hTmpFile);

	hTmpFile = dmgFileOpen(TEMP_USER_FILE,FILE_OPEN_MODE_WRITE);

	dwSize = dmgFileGetSize(SHIFT_USERID_FILE);
	wLen = sizeof(ShiftUserInfo);
	dwRecordCount = dwSize / wLen;
	hFile = dmgFileOpen(SHIFT_USERID_FILE,FILE_OPEN_MODE_READ);

	for(i = 0 ; i < dwRecordCount ; i++)
	{
		memset((void *)&record, 0, sizeof(ShiftUserInfo));

		dmgFileSeek(hFile, (i * wLen),DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen) == DMG_SUCCESSFULL)
		{
			dmgFileSeek(hTmpFile,0 ,DMG_FILE_SEEK_END);
			dmgFileWrite(hTmpFile,(BYTE*)&record,sizeof(record));
		}
		else
		{
			dmgFileClose(hTmpFile);
			dmgFileClose(hFile);
			return PE_FAIL;
		}

	}

	dmgFileClose(hFile);
	dmgFileClose(hTmpFile);

	return PE_SUCCESSFUL;

}

FRESULT	peAddShiftUserId(void)
{
	FRESULT fRet = PE_SUCCESSFUL;
	HFILE hFile;
	ShiftUserInfo record;
	char szUser[20]={0};
	WORD wLen = 0 , wUserLen = 10 , w_usersCount = 0;
	DWORD dwLen = 0 , dwRecordCount = 0 , dwRecordCountTotal = 0;
	int index = 0 , i = 0;
	BYTE byaUserdata[50] =	{0};
	BYTE szMessage[50]={0}, szMessageCaption[50]={0}, szTmp[50]={0};
	char userNo[10]={0};

	if(peCheckTerminalPIN()!=PE_SUCCESSFUL)
		return PE_FAIL;

	GetUserCount:	dmgClearScreen(DMG_DSP_ALLLINES);

	wLen = 10;
	memset(byaUserdata, 0, sizeof(byaUserdata));
	fRet = tuiGetCustomerDataWithID(STR_CAUTION,STR_SHIFT_USERS_COUNT, &wLen ,byaUserdata,g_shp.m_byLanguage,1);//User count

	if (fRet== DMG_USER_CANCELATION)
		{	return(PE_OPERATION_CANCELED);}

	if((strcmp(byaUserdata,"0")==0)||(atoi(byaUserdata) == 0 ))
	{
		dmgClearScreen(DMG_DSP_ALLLINES);
		showMessageBoxWithID(STR_CAUTION, TUI_STR_ERR_INVALID_USER_COUNT, DMG_MB_WAIT_TIME_OUT, DMG_MB_OK, g_shp.m_byLanguage);
	goto GetUserCount;
	}


	if (fRet!= DMG_SUCCESSFULL)
	{	return(PE_OPERATION_CANCELED);}

    w_usersCount = atoi((char*)byaUserdata);

    if(peCreateShftTmpFile() != PE_SUCCESSFUL)
    	return PE_FAIL;

    for(i = 1 ; i <= w_usersCount ; i++)
	{
		dwLen = mulGetFileIndexSize(TEMP_USER_FILE);
		wLen = sizeof(ShiftUserInfo);
		dwRecordCount = dwLen / wLen;
		memset((void *)&record, 0, sizeof(ShiftUserInfo));
		memset(szUser, 0, sizeof(szUser));


		memset(szMessage, 0, sizeof(szMessage));
		memset(szMessageCaption, 0, sizeof(szMessageCaption));
		memset(szTmp, 0, sizeof(szTmp));
		tuiGetMessage(STR_SHIFT_USER_NO,(BYTE*) szTmp,g_shp.m_byLanguage);
		tuiGetMessage(STR_CAUTION, (BYTE*)szMessageCaption,g_shp.m_byLanguage);
		memcpy(szMessage,szTmp, 16);
		strTrimSpace(szMessage);
		strcat(szMessage, " ");
		dwRecordCountTotal = mulGetFileIndexSize(SHIFT_USERID_FILE)/sizeof(ShiftUserInfo);
		sprintf(userNo, "%d", i + dwRecordCountTotal);
		strReverse(userNo);
		strcat(szMessage+strlen(szMessage) , userNo);
		//sprintf(szMessage+strlen(szMessage), "%d", i);

		wUserLen = 10;
		fRet = tuiGetCustomerData(szMessageCaption ,szMessage, &wUserLen ,(BYTE*) szUser,g_shp.m_byLanguage,1);
		if (fRet!= DMG_SUCCESSFULL)
		{
			dmgFileRemove(TEMP_USER_FILE);
			return(PE_OPERATION_CANCELED);
		}

		while(peCheckEntryUser(szUser)!= PE_SUCCESSFUL)
		{
			memset(szUser, 0, sizeof(szUser));
			wUserLen = 10;
			fRet = tuiGetCustomerData(szMessageCaption ,szMessage, &wUserLen ,(BYTE*) szUser,g_shp.m_byLanguage,1);
			if (fRet!= DMG_SUCCESSFULL)
			{
				dmgFileRemove(TEMP_USER_FILE);
				return(PE_OPERATION_CANCELED);
			}
		}
		if(dwRecordCount != 0)
		{
			index = peFindUser(szUser);
			if(index > 0)
			{
				showMessageBoxWithID(STR_CAUTION, STR_SHIFT_USER_ALREADY, DMG_MB_WAIT_TIME_OUT, DMG_MB_OK, g_shp.m_byLanguage);
				dmgFileRemove(TEMP_USER_FILE);
				return(PE_OPERATION_CANCELED);
			}
		}
		hFile = mulOpenFileIndex(TEMP_USER_FILE,FILE_OPEN_MODE_WRITE);
		if(!hFile)
		{
			hFile = mulOpenFileIndex(TEMP_USER_FILE,FILE_OPEN_MODE_CREATE);
			if(!hFile)
			{
				dmgFileRemove(TEMP_USER_FILE);
				return PE_FAIL;
			}
		}
// add by m.tavakoli for 6 num user password
		strcpy(record.m_szUserID,szUser);
		strcpy(record.m_szUserPass,"111111");
		record.m_nPswdLockCnt = _MAXRTRYCNT_;
	
		if(dwLen)
		   dmgFileSeek(hFile,dwRecordCount * wLen ,DMG_FILE_SEEK_SET);
		dmgFileWrite(hFile,(BYTE*)&record,sizeof(record));
		dmgFileClose(hFile);
	}

    fRet = (mulRenameFileIndex(TEMP_USER_FILE,SHIFT_USERID_FILE)==DMG_SUCCESSFULL) ? PE_SUCCESSFUL : PE_FAIL;
    if(fRet == PE_SUCCESSFUL)
    {
    	showMessageBoxWithID(STR_CAUTION, STR_SHIFT_USER_ADD_SUCCESSFULLY, DMG_MB_WAIT_TIME_OUT, DMG_MB_OK, g_shp.m_byLanguage);
    	fRet = peShiftUsersReport();
    }

	return fRet;

}
FRESULT	peResetShiftUserId(void)
{
	FRESULT fRet = PE_SUCCESSFUL;
	HFILE hFile;
	WORD wLen ,wUserLen = 10;
	DWORD dwRecordCount,Counter=0;
	ShiftUserInfo record;
	char szUser[20]={0};
	int FindRecord = 0;

	if(mulGetFileIndexSize(SHIFT_USERID_FILE) == 0)
	{
		showMessageBoxWithID(STR_CAUTION, STR_SHIFT_SHIFT_FIRST_DEFINE_USERID, DMG_MB_WAIT_TIME_OUT, DMG_MB_ERROR, g_shp.m_byLanguage);
		return PE_FAIL;
	}
	if(peCheckTerminalPIN()!=PE_SUCCESSFUL)
		return PE_FAIL;
	fRet = tuiGetCustomerDataWithID(STR_CAUTION,STR_SHIFT_USER_NO, &wUserLen ,(BYTE*) szUser,g_shp.m_byLanguage,1);
	if (fRet!= DMG_SUCCESSFULL)
		return(PE_OPERATION_CANCELED);

	dwRecordCount = mulGetFileIndexSize(SHIFT_USERID_FILE)/sizeof(ShiftUserInfo);
	hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		LOGERROR;
		return PE_FAIL;
	}
	while(Counter < dwRecordCount)
	{
		wLen = sizeof(ShiftUserInfo);
		dmgFileSeek(hFile,Counter * wLen,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
		{
			LOGERROR;
			break;
		}
		if(strcmp(record.m_szUserID , szUser) == 0)
		{
			dmgFileClose(hFile);
			hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_UPDATE);
			dmgFileSeek(hFile , Counter * sizeof(ShiftUserInfo) , DMG_FILE_SEEK_SET);
			// add by m.tavakoli for 6 num user password
			strcpy(record.m_szUserPass,"111111");
			record.m_nPswdLockCnt = _MAXRTRYCNT_;
			dmgFileWrite(hFile,(BYTE*)&record,sizeof(record));
			dmgFileClose(hFile);
			showMessageBoxWithID(STR_CAUTION, STR_PINCHANGED_SUCCESS, DMG_MB_WAIT_TIME_OUT, DMG_MB_OK, g_shp.m_byLanguage);
			return PE_SUCCESSFUL;
		} 
		else
			FindRecord = 1;
		Counter ++;		
	}
	if( FindRecord == 1)
	{
		showMessageBoxWithID(STR_CAUTION, STR_SHIFT_USER_NOT_FOUND, DMG_MB_WAIT_TIME_OUT, DMG_MB_OK, g_shp.m_byLanguage);
		return PE_FAIL;
	}
	dmgFileClose(hFile);
	return PE_FAIL;
}
FRESULT peDeleteRecordInFile(void)
{
	FRESULT fRet = PE_SUCCESSFUL;
	HFILE hFile , hTempFile;
	char szUser[20]={0} ;
	int FindRecord = 0; 
	WORD wUserLen = 10 , wLen ;
	DWORD dwRecordCount,Counter = 0 , i = 0 ;
	ShiftUserInfo record;
	DWORD dwFileLen = mulGetFileIndexSize(SHIFT_USERID_FILE);
	DWORD dwLenTemp = mulGetFileIndexSize(TEMP_USER_FILE);
	char szMessageCaption[50]	=	{0};
	char szMessage[100]			=	{0};
	BYTE by_temp[100]			=	{0};

	if(dwFileLen == 0)
	{
		showMessageBoxWithID(STR_CAUTION, STR_SHIFT_SHIFT_FIRST_DEFINE_USERID, DMG_MB_WAIT_TIME_OUT, DMG_MB_ERROR, g_shp.m_byLanguage);
		return PE_FAIL;
	}
	if(peCheckTerminalPIN()!=PE_SUCCESSFUL)
		return PE_FAIL;

	mulRemoveFileIndex(TEMP_USER_FILE);
	wLen = sizeof(ShiftUserInfo);
	dwRecordCount = dwFileLen / wLen;

	hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		return false;
	}
	
	if(!dwFileLen )
    {
		showMessageBoxWithID(STR_CAUTION, STR_SHIFT_USER_NOT_FOUND, DMG_MB_WAIT_TIME_OUT, DMG_MB_ERROR, g_shp.m_byLanguage);
		return PE_FAIL;
    }

	fRet = tuiGetCustomerDataWithID(STR_CAUTION,STR_SHIFT_USER_NO, &wUserLen ,(BYTE*) szUser,g_shp.m_byLanguage,1);
	if (fRet!= DMG_SUCCESSFULL)
		return(PE_OPERATION_CANCELED);

	if(strcmp(szUser,g_shp.m_CurShift.m_szUserID) == 0)
	{
		showMessageBoxWithID(STR_ERROR, STR_CAN_NOT_DELETE_THIS_USER, DMG_MB_WAIT_TIME_OUT, DMG_MB_ERROR, g_shp.m_byLanguage);
		return PE_FAIL;
	}

	while(Counter < dwRecordCount)
	{
		dmgFileSeek(hFile,Counter * wLen,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
		{
			LOGERROR;
			break;
		}
		if(strcmp(record.m_szUserID , szUser) != 0)
		{
			hTempFile = mulOpenFileIndex(TEMP_USER_FILE,FILE_OPEN_MODE_WRITE);
			if(!hTempFile)
			{
				hTempFile = mulOpenFileIndex(TEMP_USER_FILE,FILE_OPEN_MODE_CREATE);
				if(!hTempFile)
				{
					LOGERROR;
					return PE_FAIL;
				}
			}
		    dmgFileSeek(hFile,Counter * wLen,DMG_FILE_SEEK_SET);
			dmgFileRead(hFile, (BYTE*)&record,&wLen);

			dmgFileSeek(hTempFile,i * wLen,DMG_FILE_SEEK_SET);
			dmgFileWrite(hTempFile,(BYTE*)&record,wLen);
			dmgFileClose(hTempFile);
			i++;
		}
		else
			FindRecord = 1;
		Counter++;		
	}
	dmgFileClose(hFile);
	dmgFileClose(hTempFile);
	if( FindRecord == 0)
	{
		mulRemoveFileIndex(TEMP_USER_FILE);	
		showMessageBoxWithID(STR_CAUTION, STR_SHIFT_USER_NOT_FOUND, DMG_MB_WAIT_TIME_OUT, DMG_MB_ERROR, g_shp.m_byLanguage);
		return PE_FAIL;
	}
	mulRemoveFileIndex(SHIFT_USERID_FILE);

	fRet = (mulRenameFileIndex(TEMP_USER_FILE,SHIFT_USERID_FILE)==DMG_SUCCESSFULL) ? PE_SUCCESSFUL : PE_FAIL;
	if(fRet == PE_SUCCESSFUL || mulGetFileIndexSize(SHIFT_USERID_FILE) == 0)
	{
		memset(szMessage, 0, sizeof(szMessage));
		memset(szMessageCaption, 0, sizeof(szMessageCaption));
		memset(by_temp, 0, sizeof(by_temp));

		tuiGetMessage(STR_SHIFT_USER_DELETE_SUCCESSFULLY,(BYTE*) szMessage,g_shp.m_byLanguage);
		tuiGetMessage(STR_CAUTION, (BYTE*)szMessageCaption,g_shp.m_byLanguage);

		dmgClearScreen(DMG_DSP_ALLLINES);	
		memcpy(by_temp, szMessage, 16);
		strPadWithSpace(szUser, 16);
		strReverse(szUser);
		strcat(by_temp+strlen(by_temp), szUser);
		memcpy(by_temp+strlen(by_temp), szMessage+32, 16);

		//dmgDisplayTextAtLine(2,0,(char*)szUser,DMG_DSP_CENTER_ALIGN,g_shp.m_byLanguage);
		showMessageBox(szMessageCaption,by_temp,DMG_MB_WAIT_FOR_ENTER,DMG_MB_INFORMATION | DMG_MB_TREE_LINE,g_shp.m_byLanguage);
	}
		
	return fRet;
}
FRESULT peChangeShiftPass(void)
{
	FRESULT fRet = PE_SUCCESSFUL;
	// add by m.tavakoli for 6 num user password
	char lpszNewPIN[7]={0};
	char lpszNewConfirmPIN[7] = {0};
	WORD wPINLen=0 ;
	char szUser[20]={0};
	WORD wUserLen = 10;
	HFILE hFile;
	ShiftUserInfo record;
	DWORD index = 0;

	if(mulGetFileIndexSize(SHIFT_USERID_FILE) == 0)
	{
		showMessageBoxWithID(STR_CAUTION, STR_SHIFT_SHIFT_FIRST_DEFINE_USERID, DMG_MB_WAIT_TIME_OUT, DMG_MB_ERROR, g_shp.m_byLanguage);
		return PE_FAIL;
	}
	memset(lpszNewPIN,0,sizeof(lpszNewPIN));
	memset(lpszNewConfirmPIN,0,sizeof(lpszNewConfirmPIN));

	fRet = tuiGetCustomerDataWithID(STR_CAUTION,STR_SHIFT_USER_NO, &wUserLen ,(BYTE*) szUser,g_shp.m_byLanguage,1);
	if (fRet!= DMG_SUCCESSFULL)
		return PE_FAIL;
	index = peFindPass(szUser);
	if(index == PE_CT_ERR_PASSWORD_LOCKED)
		return PE_FAIL;
	if(index != -1)
	{
		while(true)
		{// add by m.tavakoli for 6 num user password
			memset(lpszNewPIN,0,sizeof(lpszNewPIN));
			fRet = tuiGetCustomerPIN(STR_CAUTION, STR_GETNEWPIN, &wPINLen ,(BYTE*) lpszNewPIN ,g_shp.m_byLanguage,6,6);

			if (fRet != DMG_SUCCESSFULL )
				return(PE_FAIL);
	// add by m.tavakoli for 6 num user password
			memset(lpszNewConfirmPIN,0,sizeof(lpszNewPIN));
			fRet = tuiGetCustomerPIN(STR_CAUTION,STR_GETCONFIRMPIN, &wPINLen ,(BYTE*) lpszNewConfirmPIN ,g_shp.m_byLanguage,6,6);
			if (fRet != DMG_SUCCESSFULL )
				return(PE_FAIL);
			
			if( strcmp(lpszNewPIN,lpszNewConfirmPIN) == 0 )
			{
				memset(&record, 0, sizeof(ShiftUserInfo));
				hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_UPDATE);
				dmgFileSeek(hFile , index * sizeof(ShiftUserInfo) , DMG_FILE_SEEK_SET);
				strcpy(record.m_szUserPass,lpszNewPIN);
				strcpy(record.m_szUserID,szUser);
				record.m_nPswdLockCnt = _MAXRTRYCNT_;

				if((hFile) &&  dmgFileWrite(hFile,(BYTE*)&record,sizeof(record)) == DMG_SUCCESSFULL)
				{
					showMessageBoxWithID(STR_CAUTION,STR_PINCHANGED_SUCCESS,DMG_MB_WAIT_TIME_OUT,DMG_MB_OK,g_shp.m_byLanguage);
					   dmgFileClose(hFile);
				}
				else
				{
					showMessageBoxWithID(STR_CAUTION,STR_PINCHANGED_UNSUCCESS,DMG_MB_WAIT_TIME_OUT,DMG_MB_INFORMATION,g_shp.m_byLanguage);
					dmgFileClose(hFile);
					return(PE_FAIL);
				}
				break;
			}
			else
				showMessageBoxWithID(STR_ERROR,STR_CONFIRMPINMISMATCH,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR|DMG_MB_TREE_LINE,g_shp.m_byLanguage);
		}
	}

	return fRet;
}
int sh_CheckShiftUserPass(char * o_szUser)
{
	FRESULT fRet = PE_SUCCESSFUL;
	char szUser[20]={0};
	WORD wUserLen = 10;

	fRet = tuiGetCustomerDataWithID(STR_CAUTION,STR_SHIFT_USER_NO, &wUserLen ,(BYTE*) szUser,g_shp.m_byLanguage,1);
	if (fRet!= PE_SUCCESSFUL)
		return PE_FAIL;
	fRet = peFindPass(szUser);
	if(fRet == -1 || fRet == PE_CT_ERR_PASSWORD_LOCKED)
		return PE_FAIL;
	strcpy((char *)o_szUser , szUser);
	return PE_SUCCESSFUL;
}
int   sh_FindPass(char * i_user)
{
	FRESULT fRet = PE_SUCCESSFUL;
	HFILE hFile;
	WORD wLen;
	DWORD dwRecordCount,Index=0;
	ShiftUserInfo record;
	char szUser[20]={0};
	WORD wUserLen = 10;
	// add by m.tavakoli for 6 num user password
	char szPIN[7]={0};
	WORD wPINLen=0;
	BYTE  by_Message[100] = {0};
	BYTE  by_caption[50] = {0};
	BYTE  by_temp[100] = {0};

	dwRecordCount = mulGetFileIndexSize(SHIFT_USERID_FILE)/sizeof(ShiftUserInfo);
	hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
		return -1;
	while(Index < dwRecordCount)
	{
		wLen = sizeof(ShiftUserInfo);
		dmgFileSeek(hFile,Index * wLen,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
			return -1;
		else
		{
			if(strcmp(record.m_szUserID , i_user) == 0)
			{
				dmgFileClose(hFile);
				while(record.m_nPswdLockCnt != 0)
				{
					// add by m.tavakoli for 6 num user password
					dmgClearScreen(DMG_DSP_ALLLINES);
					memset(szPIN,0,sizeof(szPIN));
					fRet = tuiGetCustomerPIN(STR_CAUTION, STR_GETPIN, &wPINLen ,(BYTE*) szPIN ,g_shp.m_byLanguage,6,6);

					if (fRet != DMG_SUCCESSFULL )
						return -1;
					else
					{
						if(strcmp(record.m_szUserPass , szPIN) == 0)
						{
							dmgFileClose(hFile);
							return Index;
						}
						else
						{
							hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_UPDATE);
							dmgFileSeek(hFile , Index * sizeof(ShiftUserInfo) , DMG_FILE_SEEK_SET);
							record.m_nPswdLockCnt--; 
							if((hFile) &&  dmgFileWrite(hFile,(BYTE*)&record,sizeof(record)) == DMG_SUCCESSFULL)
								dmgFileClose(hFile);

							showMessageBoxWithID(STR_ERROR,STR_BADPIN,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
							fRet = PE_CT_ERR_WRONG_PIN;

							memset(by_Message, 0, sizeof(by_Message));
							memset(by_caption, 0, sizeof(by_caption));
							memset(by_temp, 0, sizeof(by_temp));

							tuiGetMessage(STR_ENTER_PIN_FOR_N_TIMES, by_Message,g_shp.m_byLanguage);
							tuiGetMessage(STR_BADPIN, by_caption,g_shp.m_byLanguage);

							dmgClearScreen(DMG_DSP_ALLLINES);
							sprintf(by_temp, "%d%s", record.m_nPswdLockCnt, by_Message + 6);
							memcpy(by_Message + 5, by_temp, strlen(by_temp));

							if (record.m_nPswdLockCnt != 0)
								showMessageBox((BYTE *)by_caption, (BYTE *)by_Message,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
						}
					}
				}
				if(record.m_nPswdLockCnt == 0)
				{
					dmgFileClose(hFile);
					showMessageBoxWithID(STR_CAUTION,STR_USR_PSWD_WAS_LOCKED,DMG_MB_WAIT_TIME_OUT,DMG_MB_INFORMATION,g_shp.m_byLanguage);
					return(PE_CT_ERR_PASSWORD_LOCKED);
				}
			}
		} 
		Index ++;		
	}
	if(Index == dwRecordCount)
	{
		dmgFileClose(hFile);
		showMessageBoxWithID(STR_ERROR,TUI_STR_ERR_INVALID_FORMAT,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
		return -1;
	}

	dmgFileClose(hFile);
	return Index;
}

int   sh_FindUser(char * user)
{
	HFILE hFile;
	WORD wLen;
	DWORD dwRecordCount,Counter=0;
	ShiftUserInfo record;

	dwRecordCount = mulGetFileIndexSize(SHIFT_USERID_FILE)/sizeof(ShiftUserInfo);
	hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		return -1;
	}

	while(Counter < dwRecordCount)
	{
		wLen = sizeof(ShiftUserInfo);
		dmgFileSeek(hFile,Counter * wLen,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
			return -1;
		if(strcmp(record.m_szUserID , user) == 0)
		{
			dmgFileClose(hFile);
			return Counter+1;
		} 
		Counter ++;		
	}

	dmgFileClose(hFile);
	return 0;
}

int sh_IsShifdefineUser(void)
{
	HFILE hFile ;
	DWORD dwRecordCount,Counter = 0,dwLen = 0;

	dwLen = mulGetFileIndexSize(SHIFT_USERID_FILE);
	dwRecordCount = dwLen/sizeof(ShiftUserInfo);
	hFile = mulOpenFileIndex(SHIFT_USERID_FILE,FILE_OPEN_MODE_READ);
	if(!hFile || !dwLen)
	{
		LOGERROR;
		return false;
	}

	dmgFileClose(hFile);

	return true;
}
int sh_SearchShiftNoAndUser(DWORD dw_shiftNo , char* UserId)
{
	FRESULT fRet = PE_FAIL;
	HFILE hFile ;
	WORD wLen;
	DWORD dwRecordCount,Counter=0,dwSeekPos;
	ShiftBatchhInfo record1 ;

	if(atoi(UserId) == 0 )
		return PE_FAIL;

	dwRecordCount = mulGetFileIndexSize(SHIFT_BATCH_FILE)/sizeof(ShiftBatchhInfo);
	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		return PE_FAIL;
	}
	while(Counter < dwRecordCount)
	{
		memset(&record1,0,sizeof(ShiftBatchhInfo));
		wLen = sizeof(ShiftBatchhInfo);
		dwSeekPos = Counter*wLen;
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record1,&wLen)!=DMG_SUCCESSFULL)
		{
			return PE_FAIL;
		}
		if(dw_shiftNo == ALL_SHIFT)
		{
			if(strcmp(record1.m_szUserID , UserId) == 0)
			{
				return PE_SUCCESSFUL;
			}
		}
		else
		{
			if(strcmp(record1.m_szUserID , UserId) == 0)
			{
				if(record1.m_dwShiftNo == dw_shiftNo )
				{
					return PE_SUCCESSFUL;
				}
			}
		}
		Counter ++;		
	}

	dmgFileClose(hFile);
	return PE_FAIL;
}
int sh_SearchShift(DWORD dw_shiftNo , int i_state)
{
	FRESULT fRet = PE_FAIL;
	HFILE hFile ;
	WORD wLen;
	DWORD dwRecordCount,Counter=0,dwSeekPos;
	ShiftAutoInfo record1 ;
    ShiftBatchhInfo record2 ;

    if(i_state == TUI_TERMINAL_SHIFT_AUTO)
    {
    	if(dw_shiftNo == 0)
    	{
		   dwRecordCount = mulGetFileIndexSize(SHIFT_BATCH_FILE)/sizeof(ShiftBatchhInfo);
		   hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
    	}
    	else
    {
	   dwRecordCount = mulGetFileIndexSize(AUTO_SHIFT_BATCH_FILE)/sizeof(ShiftAutoInfo);
	   hFile = mulOpenFileIndex(AUTO_SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
    }
    }
    else
    {
       dwRecordCount = mulGetFileIndexSize(SHIFT_BATCH_FILE)/sizeof(ShiftBatchhInfo);
       hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
    }
	if(!hFile)
	{
		dmgFileClose(hFile);
		return PE_FAIL;
	}
	while(Counter < dwRecordCount)
	{
		if(i_state == TUI_TERMINAL_SHIFT_AUTO)
		   wLen = sizeof(ShiftAutoInfo);
		else
		   wLen = sizeof(ShiftBatchhInfo);
		dwSeekPos = Counter*wLen;
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		if(i_state == TUI_TERMINAL_SHIFT_AUTO)
		{
			if(dmgFileRead(hFile,(BYTE*)&record1,&wLen)!=DMG_SUCCESSFULL)
			{
				dmgFileClose(hFile);
				return PE_FAIL;
			}
			if(record1.m_dwShiftNo == dw_shiftNo)
			{
				dmgFileClose(hFile);
				return PE_SUCCESSFUL;
			}
		}
		else
		{
			if(dmgFileRead(hFile,(BYTE*)&record2,&wLen)!=DMG_SUCCESSFULL)
			{
				dmgFileClose(hFile);
				return PE_FAIL;
			}
			if(record2.m_dwShiftNo == dw_shiftNo)
			{
				dmgFileClose(hFile);
				return PE_SUCCESSFUL;
			}
		}
		Counter ++;
	}

	dmgFileClose(hFile);
	return PE_FAIL;
}
int sh_IsShifdefineDuring(void)
{
	HFILE hFile ;
	DWORD dwRecordCount,Counter = 0 , dwLen = 0;

	dwLen = mulGetFileIndexSize(AUTO_SHIFT_BATCH_FILE);
	dwRecordCount = dwLen/sizeof(ShiftAutoInfo);

	hFile = mulOpenFileIndex(AUTO_SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile || !dwLen)
	{
		LOGERROR;
		return false;
	}

	dmgFileClose(hFile);
	return true;
}
int sh_AddAutoShift(void)
{
	FRESULT fRet = PE_SUCCESSFUL;
	char szStartTime[10] = {0};
	char szEndTime[10] = {0};
	HFILE hFile;
	ShiftAutoInfo record;
	WORD wLen = 0 , w_shiftCount = 0;
	DWORD dwLen = 0 , dwRecordCount = 0 ;
	DWORD index = 0;
	BYTE byaUserdata[50] =	{0};
	int state = 0;
	BYTE szMsgStart[50]={0}, szMsgEnd[50]={0}, szMessageCaption[50]={0}, szTmp[50]={0};
	char indexNo[10]={0};

	if(peCheckTerminalPIN()!=PE_SUCCESSFUL)
		return PE_FAIL;
	dmgClearScreen(DMG_DSP_ALLLINES);
	
	if(mulGetFileIndexSize(AUTO_SHIFT_BATCH_FILE) > 0)//confirm
	{
		fRet = showMessageBoxWithID(STR_CAUTION,STR_CONFRM_UPDATE_SHIFT_DURING,DMG_MB_WAIT_FOR_USER,DMG_MB_QUESTION,g_shp.m_byLanguage);
		if(fRet == DMG_MB_CONTINUE_OPERATION)
		{
			state = sh_GetTerminalShiftStatus();
			if(state == TERMINAL_SHIFT_OPEN)
				sh_EndCurrentShift();
		}
		else
		{
			peShiftDuringReport();
			return(PE_OPERATION_CANCELED);	
		}
	}
	wLen = 10;

	memset(byaUserdata, 0, sizeof(byaUserdata));
	fRet = tuiGetCustomerDataWithID(STR_CAUTION,STR_SHIFT_DURING_COUNT, &wLen ,byaUserdata,g_shp.m_byLanguage,1);//shift count
	if (fRet!= DMG_SUCCESSFULL)
		return(PE_OPERATION_CANCELED);

    w_shiftCount = atoi((char*)byaUserdata);

	dmgFileRemove(TEMP_AUTO_SHIFT_BATCH_FILE);
	hFile = dmgFileOpen(TEMP_AUTO_SHIFT_BATCH_FILE,FILE_OPEN_MODE_CREATE);
	if(!hFile)
	{
		dmgFileClose(hFile);
		return PE_FAIL;
	}
	dmgFileClose(hFile);


	wLen = sizeof(ShiftAutoInfo);
	for(index = 1 ; index <= w_shiftCount ; index++)
	{
		memset(szMessageCaption, 0, sizeof(szMessageCaption));
		tuiGetMessage(STR_CAUTION, (BYTE*)szMessageCaption,g_shp.m_byLanguage);

		memset(szMsgStart, 0, sizeof(szMsgStart));
		memset(szMsgEnd, 0, sizeof(szMsgEnd));

		memset(szTmp, 0, sizeof(szTmp));
		tuiGetMessage(STR_START_TIME,(BYTE*) szTmp,g_shp.m_byLanguage);
		memcpy(szMsgStart,szTmp, 16);
		strTrimSpace(szMsgStart);
		strcat(szMsgStart, " ");
		sprintf(indexNo, "%d", index);
		strReverse(indexNo);//over here
		strcat(szMsgStart, indexNo);//add by m.tavakoli
		//sprintf(szMsgStart+strlen(szMsgStart), "%d", index);

		memset(szTmp, 0, sizeof(szTmp));
		tuiGetMessage(STR_END_TIME,(BYTE*) szTmp,g_shp.m_byLanguage);
		memcpy(szMsgEnd,szTmp, 16);
		strTrimSpace(szMsgEnd);
		strcat(szMsgEnd, " ");
		//sprintf(szMsgEnd+strlen(szMsgEnd), "%d", index);
		strcat(szMsgEnd, indexNo);//add by m.tavakoli
StepGetStartTime:
		dmgClearScreen(DMG_DSP_ALLLINES);
		sprintf(szStartTime, "%02d%02d", 00, 00);
		fRet = tuiGetCustomerTime(szMessageCaption,szMsgStart, szStartTime, g_shp.m_byLanguage,4,4);//start time
	   strcat(szStartTime , "00");

		if ( fRet == SMG_ERR_GEN_INVALID_DATA )
		{
			goto StepGetStartTime;
		}
		if(fRet == DMG_USER_CANCELATION)
		{
			dmgFileRemove(TEMP_AUTO_SHIFT_BATCH_FILE);
			return (PE_OPERATION_CANCELED);
		}
        while(peCheckDuringTime(szStartTime)!= PE_SUCCESSFUL)//check start time duration
		{
        	sprintf(szStartTime, "%02d%02d", 00, 00);
			fRet = tuiGetCustomerTime(szMessageCaption,szMsgStart, szStartTime, g_shp.m_byLanguage,4,4);
			 strcat(szStartTime , "00");

			if ( fRet != DMG_SUCCESSFULL)
			{
				dmgFileRemove(TEMP_AUTO_SHIFT_BATCH_FILE);
				return (PE_OPERATION_CANCELED);
			}
		}
StepGetEndTime:
		sprintf(szEndTime, "%02d%02d", 00, 00);
		fRet = tuiGetCustomerTime(szMessageCaption,szMsgEnd, szEndTime, g_shp.m_byLanguage,4,4);//End Time
	     strcat(szEndTime , "00");

		if ( fRet == SMG_ERR_GEN_INVALID_DATA )
		{
			goto StepGetEndTime;
		}
		if(fRet == DMG_USER_CANCELATION)
		{
			dmgFileRemove(TEMP_AUTO_SHIFT_BATCH_FILE);
			return(PE_OPERATION_CANCELED);
		}
		while(strcmp(szStartTime , szEndTime) >= 0 )//end time should be bigger than start time
		{
			dmgClearScreen(DMG_DSP_ALLLINES);
			showMessageBoxWithID(STR_ERROR,TUI_STR_ERR_INVALID_FORMAT,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
			sprintf(szEndTime, "%02d%02d", 00, 00);
			fRet = tuiGetCustomerTime(szMessageCaption,szMsgEnd, szEndTime, g_shp.m_byLanguage,4,4);
			strcat(szEndTime , "00");

			if ( fRet != DMG_SUCCESSFULL)
			{
				dmgFileRemove(TEMP_AUTO_SHIFT_BATCH_FILE);
				return (PE_OPERATION_CANCELED);
			}
		}
        while(peCheckDuringTime(szEndTime)!= PE_SUCCESSFUL)//check end time duration
		{
        	sprintf(szEndTime, "%02d%02d", 00, 00);
			fRet = tuiGetCustomerTime(szMessageCaption,szMsgEnd, szEndTime, g_shp.m_byLanguage,4,4);
		  strcat(szEndTime , "00");

			if ( fRet != DMG_SUCCESSFULL)
			{
				dmgFileRemove(TEMP_AUTO_SHIFT_BATCH_FILE);
				return (PE_OPERATION_CANCELED);
			}
		}
		memset((void *)&record, 0, sizeof(ShiftAutoInfo));
		hFile = mulOpenFileIndex(TEMP_AUTO_SHIFT_BATCH_FILE,FILE_OPEN_MODE_WRITE);
	    if(!hFile)
	    {
	    	dmgFileRemove(TEMP_AUTO_SHIFT_BATCH_FILE);
			dmgFileClose(hFile);
			return PE_FAIL;
		}

		record.m_dwShiftNo = index;
		strcpy(record.m_szTime1 , szStartTime);
		strcpy(record.m_szTime2 , szEndTime);

		dmgFileSeek(hFile,0 ,DMG_FILE_SEEK_END);
		dmgFileWrite(hFile,(BYTE*)&record,sizeof(record));
		dmgFileClose(hFile);
	}

    fRet = (mulRenameFileIndex(TEMP_AUTO_SHIFT_BATCH_FILE,AUTO_SHIFT_BATCH_FILE)==DMG_SUCCESSFULL) ? PE_SUCCESSFUL : PE_FAIL;
    if(fRet == PE_SUCCESSFUL)
    {
	showMessageBoxWithID(STR_CAUTION, STR_SHIFT_DURING_DEFINE_SUCCSESSFULLY, DMG_MB_WAIT_TIME_OUT, DMG_MB_OK, g_shp.m_byLanguage);
    fRet = peShiftDuringReport();
    }
	return fRet;
}
int sh_Automatic_Shift(void)
{
	FRESULT fRet = PE_SUCCESSFUL;
	int state = 0;
	char szCurDate[8 + 1] = {0} , szTime[6 + 1] = {0} , szCurTime[6 + 1] = {0};
	ShiftAutoInfo record;

	memset(&record, 0, sizeof(ShiftAutoInfo));
	dmgGetSystemDateString(szCurDate, DATE_TYPE_MILADI);
	dmgGetSystemTimeString(szCurTime); 
	//strncpy(szCurTime , szTime ,6);
	state = sh_GetTerminalShiftStatus();
	 if(state == TERMINAL_SHIFT_OPEN)
	 {
		 fRet = peFindShiftNoAuto(szCurDate, szCurTime, state , &record);
		 if(fRet == PE_SUCCESSFUL)//found
		   return(PE_SUCCESSFUL);
		 else if(fRet == PE_CT_ERR_AID_NOT_FOUND)//not found
		 {
			   fRet = sh_EndCurrentShift();
			  if(fRet == PE_SUCCESSFUL)
			  {
				 g_shp.m_CurShift.m_dwShiftNo = 0;
				 strcpy(g_shp.m_CurShift.m_szUserID , "0");
				return PE_CT_ERR_AID_NOT_FOUND;
			  }
		 }
		 else if(fRet == PE_CHANGE_SHIFT)//change shift
		 {
			 fRet = sh_EndCurrentShift();
			 if(fRet == PE_SUCCESSFUL)
			 {
				 fRet = peStartAutoShift(&record);
				 return(fRet);
			  }
		 }
	 }
	 else
	 {
       fRet = peFindShiftNoAuto(szCurDate, szCurTime, state , &record);
	   if(fRet == PE_SUCCESSFUL)//found
	   {
		   fRet = peStartAutoShift(&record);
		   return(fRet);
	   }
	   else if(fRet == PE_CT_ERR_AID_NOT_FOUND)//not found
	   {
			   g_shp.m_CurShift.m_dwShiftNo = 0;
			   strcpy(g_shp.m_CurShift.m_szUserID , "0");
			return PE_CT_ERR_AID_NOT_FOUND;
	   }
	 }

	 return PE_FAIL;
}
int sh_FindShiftNoAuto(char* i_byaCurtDate, char* i_byaCurTime, int State , ShiftAutoInfo* o_pRecord)
{
	FRESULT fRet = PE_SUCCESSFUL;
	HFILE hFile;
	WORD wLen;
	DWORD dwRecordCount,Counter=0,dwSeekPos;
	ShiftAutoInfo record;


	memset(&record, 0, sizeof(ShiftAutoInfo));
	dwRecordCount = mulGetFileIndexSize(AUTO_SHIFT_BATCH_FILE)/sizeof(ShiftAutoInfo);

	hFile = mulOpenFileIndex(AUTO_SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		LOGERROR;
		return false;
	}
	while(Counter < dwRecordCount)
	{
		wLen = sizeof(ShiftAutoInfo);
		dwSeekPos = Counter*wLen;
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
		{
			LOGERROR;
			break;
		}
		if(State == TERMINAL_SHIFT_OPEN)
		{
			if(strcmp(i_byaCurtDate ,  g_shp.m_CurShift.m_szDate1) == 0)//today
			{
				if(strcmp(record.m_szTime1 , i_byaCurTime) <= 0 &&  strcmp(i_byaCurTime , record.m_szTime2 ) < 0)//found
				{
					if(record.m_dwShiftNo == g_shp.m_CurShift.m_dwShiftNo)
				{
						memcpy(o_pRecord,&record,sizeof(record));
					dmgFileClose(hFile);
					return PE_SUCCESSFUL;
				}
					else
				{
						memcpy(o_pRecord,&record,sizeof(record));
					dmgFileClose(hFile);
						return PE_CHANGE_SHIFT;
					}
				}
			}
			else//yesterday
			{
				fRet = sh_EndCurrentShift();
                if(fRet == PE_SUCCESSFUL)
				{
					if(strcmp(record.m_szTime1 , i_byaCurTime) <= 0 &&  strcmp(i_byaCurTime , record.m_szTime2 ) < 0)//found
					{
						memcpy(o_pRecord,&record,sizeof(record));
						dmgFileClose(hFile);
						return PE_SUCCESSFUL;
					}
				}
			}
		}
		else
		{		
			if(strcmp(record.m_szTime1 , i_byaCurTime) <= 0 &&  strcmp(i_byaCurTime , record.m_szTime2 ) < 0)//found
			{
				memcpy(o_pRecord,&record,sizeof(record));
				dmgFileClose(hFile);
				return PE_SUCCESSFUL;
			}
		}
		Counter ++;
	}
	dmgFileClose(hFile);
	return PE_CT_ERR_AID_NOT_FOUND;

}
int	sh_StartAutoShift(ShiftAutoInfo* i_pRecord)
{
	FRESULT fRet = PE_SUCCESSFUL;
	ShiftBatchhInfo record ;
	HFILE hFile ;
	DWORD dwLen=	0 , dwRecordCount = 0;
	WORD wLen =		0;	

	memset(&record, 0, sizeof(ShiftBatchhInfo));
	if(!g_shp.m_TermInfo.m_byLogOnTrns || !g_shp.m_TermInfo.m_byMerInfo)		
		return false;

	dwLen = mulGetFileIndexSize(SHIFT_BATCH_FILE);

	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		LOGERROR;
		return PE_FAIL;
	}

	wLen = sizeof(record);
	if(dwLen)
		dmgFileSeek(hFile,dwLen - wLen,DMG_FILE_SEEK_SET);
	dmgFileRead(hFile,(BYTE*)&record,&wLen);

	record.m_byShiftType = tuiGetShiftType();
	record.m_dwShiftNo = i_pRecord->m_dwShiftNo;
	dmgGetSystemDateString(record.m_szDate1,DATE_TYPE_MILADI);
	//strcpy(record.m_szTime1 , i_pRecord->m_szTime1);
	{
		char tmp[10]={0} , tmp2[10]={0};
		
		dmgGetSystemTimeString(tmp);
		strncpy(tmp2, (char *)tmp , 4);
		strncpy(record.m_szTime1, (char *)tmp2 , 6);
	}
	strcpy(record.m_szDate2,ZERO_FIXED_DATE);
	strcpy(record.m_szTime2,ZERO_FIXED_TIME);
	strcpy(record.m_szUserID,"0");

	dwLen = mulGetFileIndexSize(SHIFT_BATCH_FILE);
	hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_UPDATE);
	dmgFileSeek(hFile,0,DMG_FILE_SEEK_END);
	dmgFileWrite(hFile,(BYTE*)&record,sizeof(record));
	dmgFileClose(hFile);
	memcpy(&g_shp.m_CurShift,&record,sizeof(record));
	return PE_SUCCESSFUL;
}
int sh_CheckDuringTime(char * i_Time)
{
	FRESULT fRet = PE_SUCCESSFUL;
	HFILE hFile;
	WORD wLen;
	DWORD dwRecordCount,Counter=0,dwSeekPos;
	ShiftAutoInfo record;
	char FirstTime1[6 + 1] = {0} , FirstTime2[6 + 1] = {0};

	dwRecordCount = mulGetFileIndexSize(TEMP_AUTO_SHIFT_BATCH_FILE)/sizeof(ShiftAutoInfo);

	hFile = mulOpenFileIndex(TEMP_AUTO_SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		LOGERROR;
		return PE_SUCCESSFUL;
	}
	while(Counter < dwRecordCount)
	{
		memset(&record,0 ,sizeof(ShiftAutoInfo) );
		wLen = sizeof(ShiftAutoInfo);
		dwSeekPos = Counter*wLen;
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
		{
			LOGERROR;
			break;
		}
		if(Counter == 0)
		{
			strcpy(FirstTime1 , record.m_szTime1);
			strcpy(FirstTime2 , record.m_szTime2);
		}
		//if((strcmp(record.m_szTime1 , i_Time) <= 0 &&  strcmp(i_Time , record.m_szTime2 ) < 0) || (strcmp(i_Time , FirstTime1 ) <= 0) || strcmp(i_Time , record.m_szTime2 ) < 0)
		if((strcmp(record.m_szTime1 , i_Time) <= 0 &&  strcmp(i_Time , record.m_szTime2 ) < 0) || (strcmp(i_Time , FirstTime1 ) <= 0) || strcmp(i_Time , record.m_szTime2 ) < 0) //emrooz
		{
			dmgClearScreen(DMG_DSP_ALLLINES);
			showMessageBoxWithID(STR_ERROR,TUI_STR_ERR_INVALID_FORMAT,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
			dmgFileClose(hFile);
			fRet = PE_FAIL;
		}

		Counter ++;
	}
	dmgFileClose(hFile);

	return fRet;
}
int sh_CheckEntryUser(char * i_User)
{
	FRESULT fRet = PE_SUCCESSFUL;
	HFILE hFile;
	WORD wLen;
	DWORD dwRecordCount,Counter=0,dwSeekPos;
	ShiftUserInfo record;

	if(atoi(i_User) == 0 )
	{
		dmgClearScreen(DMG_DSP_ALLLINES);
		showMessageBoxWithID(STR_ERROR,TUI_STR_ERR_INVALID_USERID,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
		fRet = PE_FAIL;
                return fRet;
	}
	dwRecordCount = mulGetFileIndexSize(TEMP_USER_FILE)/sizeof(ShiftUserInfo);

	hFile = mulOpenFileIndex(TEMP_USER_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		LOGERROR;
		return PE_SUCCESSFUL;
	}
	while(Counter < dwRecordCount)
	{
		memset(&record,0 ,sizeof(ShiftUserInfo) );
		wLen = sizeof(ShiftUserInfo);
		dwSeekPos = Counter*wLen;
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
		{
			LOGERROR;
			break;
		}
		if(strcmp(record.m_szUserID , i_User) == 0 )
		{
			dmgClearScreen(DMG_DSP_ALLLINES);
			showMessageBoxWithID(STR_ERROR,STR_SHIFT_USER_ALREADY,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
			dmgFileClose(hFile);
			fRet = PE_FAIL;
		}

		Counter ++;
	}
	dmgFileClose(hFile);

	return fRet;
}
int  sh_FindEndTime(DWORD i_dwShiftNo, ShiftAutoInfo* o_pRecord)
{
	HFILE hFile;
	WORD wLen;
	DWORD dwRecordCount,Counter=0;
	ShiftAutoInfo record;

	memset(&record, 0, sizeof(ShiftAutoInfo));
	dwRecordCount = mulGetFileIndexSize(AUTO_SHIFT_BATCH_FILE)/sizeof(ShiftAutoInfo);
	hFile = mulOpenFileIndex(AUTO_SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
		return PE_FAIL;
	while(Counter < dwRecordCount)
	{
		wLen = sizeof(ShiftAutoInfo);
		dmgFileSeek(hFile,Counter * wLen,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
			return PE_FAIL;
		if(record.m_dwShiftNo == i_dwShiftNo)
		{
			memcpy(o_pRecord,&record,sizeof(record));
			dmgFileClose(hFile);
			return PE_SUCCESSFUL;
		} 
		Counter ++;		
	}

	dmgFileClose(hFile);
	return PE_FAIL;
}
int sh_CheckDuringTimeForPermission(void)
{
	FRESULT fRet = PE_SUCCESSFUL;
	HFILE hFile;
	WORD wLen;
	DWORD dwRecordCount,Counter=0,dwSeekPos;
	ShiftAutoInfo record;
	char i_Time[7]={0};

	dwRecordCount = mulGetFileIndexSize(AUTO_SHIFT_BATCH_FILE)/sizeof(ShiftAutoInfo);
	dmgGetSystemTimeString(i_Time);

	hFile = mulOpenFileIndex(AUTO_SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		LOGERROR;
		return PE_FAIL;
	}
	while(Counter < dwRecordCount)
	{
		memset(&record,0 ,sizeof(ShiftAutoInfo) );
		wLen = sizeof(ShiftAutoInfo);
		dwSeekPos = Counter*wLen;
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
		{
			LOGERROR;
			break;
		}
		if(strcmp(record.m_szTime1 , i_Time) <= 0 &&  strcmp(i_Time , record.m_szTime2 ) < 0)
		{
			dmgFileClose(hFile);
			return PE_SUCCESSFUL;
		}

		Counter ++;
	}
	dmgFileClose(hFile);

	return PE_FAIL;
}*/
//////Report functions...
/*
int sh_ReportShiftBatch_new(DWORD i_dwShiftBatchNo,DWORD i_dwBatchNo,BYTE i_byChangeShift , char* i_User , char* i_Time1,char* i_Time2 , char* i_Date1,char* i_Date2)
{
	int fRet = SUCCESSFULL;
	PaymentRecord record;
	ShiftBatchhInfo ShiftRecord={0};
	DWORD dwFileLen;
	DWORD Counter=0,shftCounter = 0,dwRecordCount =0;
	DWORD dwSeekPos=0;
	DWORD hFile;
	WORD wLen;
	int iState = 0;
	char szDate[20],szTime[20],szTemp[100]={0};
	char szTotalAmount[100]={0} , szPrintValue[128]={0}  , szMessage[50]={0} ;
	char szTimeStrMer[7] = { 0 };
	char szDateStrMer[9] = { 0 };

	if(!i_dwShiftBatchNo)
	{
		showMessageBoxWithID(STR_ERROR,STR_INVALID_SHIFT_BATCH_NO,DMG_MB_WAIT_FOR_ENTER,DMG_MB_ERROR,g_shp.m_byLanguage);
		return PE_SHIFT_INVALID_SHIFT_NO;
	}


	dwFileLen = mulGetFileIndexSize(TERMINAL_MERCHANT_PAYMENT_FILE);
	dwRecordCount = dwFileLen/sizeof(PaymentRecord);
	hFile = mulOpenFileIndex(TERMINAL_MERCHANT_PAYMENT_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		LOGERROR;
		return PE_FAIL;
	}
	if(GetBatchShiftRecord(i_dwShiftBatchNo,i_User ,i_Time1 , i_Time2 ,i_Date1 , i_Date2,&ShiftRecord) == CONTINUE)
		return CONTINUE;
	while(Counter < dwRecordCount)
	{
		wLen = sizeof(PaymentRecord);
		dwSeekPos = dwFileLen - ((Counter+1)*wLen);
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		//read payment record
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
		{
			LOGERROR;
			break;
		}

		strncpy(szDateStrMer, record.mlpszDateTime, 8);
		szDateStrMer[8] = 0;
		strncpy(szTimeStrMer, record.mlpszDateTime + 8, 6);
		szTimeStrMer[6] = 0;

		if (i_dwShiftBatchNo == record.m_dwShiftNo && strcmp(record.m_szUserID , i_User) == 0)
		{	if(strcmp(i_Date1 ,i_Date2) == 0)
			{
				if(strcmp(i_Time1 ,szTimeStrMer) <= 0 && strcmp(szTimeStrMer ,i_Time2 ) <= 0)
		{
			peAddTwoString(szTotalAmount , record.m_lpszpaymentAmount, szTotalAmount);
			shftCounter++;
		}
			}
		   else if(strcmp(i_Date1 ,i_Date2) != 0)
		   {
			   if(strcmp(i_Date1 ,szDateStrMer) == 0)
			   {
				   if(strcmp(i_Time1 ,szTimeStrMer) <= 0 )
		   {
				peAddTwoString(szTotalAmount , record.m_lpszpaymentAmount, szTotalAmount);
				shftCounter++;
		   }
		}
			   else if(strcmp(i_Date2 ,szDateStrMer) == 0)
			   {
				   if(strcmp(szTimeStrMer , i_Time2) <= 0 )
		   {
				peAddTwoString(szTotalAmount , record.m_lpszpaymentAmount, szTotalAmount);
				shftCounter++;
		   }
		}
		   }
		}
		Counter ++;		
	}
	dmgFileClose(hFile);
	//get shift batch record in file for initial date and end date&time
	sprintf(g_ReceiptData.m_lpszStringA,"%ld",i_dwShiftBatchNo);
	strcpy(g_ReceiptData.m_lpszStringH , (char*)i_User);
	strcpy(g_ReceiptData.m_lpszTermID , (char*)g_shp.m_TerminalRegistry.m_byaTerminalId);
	dmgGetSystemDateString(g_ReceiptData.m_lpszDate , DATE_TYPE_MILADI);
	dmgGetSystemTimeString(g_ReceiptData.m_lpszTime );
//	sprintf(g_ReceiptData.m_lpszBatchNo,"%ld",g_shp.m_TerminalRegistry.m_dwBatchNumber);
	//initial shift date&time	
	memset(szTemp,0,sizeof(szTemp));
	if(ShiftRecord.m_byShiftType == TUI_TERMINAL_SHIFT_AUTO)
		tuiGetMessage(STR_MESSAGE_START_AUTO_SHIFT, (BYTE*)szTemp,g_shp.m_byLanguage);
	else
		tuiGetMessage(STR_MESSAGE_START_OTHER_SHIFT, (BYTE*)szTemp,g_shp.m_byLanguage);

	strTrimSpace(szTemp);
	strReverse(szTemp);
	strcpy(g_ReceiptData.m_lpszStringG ,szTemp);

	strcpy(szDate , ShiftRecord.m_szDate1);
	strcpy(szTime , ShiftRecord.m_szTime1);
	peFormatDate(szDate,g_shp.m_byLanguage);
	peFormatTime(szTime,false);

	PrintStr("shift date (5)" , szDate);
	PrintStr("shift time (5)" , szTime);
 
	PrintStr("shift date (4)" , ShiftRecord.m_szDate1);
	PrintStr("shift time (4)" , ShiftRecord.m_szTime1);

#ifdef _PAX_APP_
	peFormatDateForPAX(szDate);
	peFormatTimeForPAX(szTime);
#endif
	sprintf(g_ReceiptData.m_lpszStringC,"%s-%s",szDate,szTime);
	//end shift date&time
	strcpy(szDate , ShiftRecord.m_szDate2);
	strcpy(szTime , ShiftRecord.m_szTime2);
	PrintStr("shift date (3)" , ShiftRecord.m_szDate2);
	PrintStr("shift time (3)" , ShiftRecord.m_szTime2);

	if(strcmp(szDate,ZERO_FIXED_DATE)!=0)
		peFormatDate(szDate,g_shp.m_byLanguage);
	if(strcmp(szTime,ZERO_FIXED_TIME)!=0)
		peFormatTime(szTime,false);
	PrintStr("shift date (6)" , szDate);
	PrintStr("shift time (6)" , szTime);

	if( (strcmp(szDate,ZERO_FIXED_DATE)==0) && (strcmp(szTime,ZERO_FIXED_TIME)==0)) 
	{
		memset(szTemp,0,sizeof(szTemp));
		tuiGetMessage(STR_MESSAGE_SHIFT_IS_OPEN, (BYTE*)szTemp,g_shp.m_byLanguage);
		strTrimSpace(szTemp);
		strReverse(szTemp);
		strcpy(g_ReceiptData.m_lpszStringD, szTemp);
	}
	else
	{
#ifdef _PAX_APP_
		peFormatDateForPAX(szDate);
		peFormatTimeForPAX(szTime);
#endif
		sprintf(g_ReceiptData.m_lpszStringD,"%s-%s",szDate,szTime);
	}
	memset(szTemp, 0, sizeof(szTemp));
	
	if(i_byChangeShift)
		strcpy(szTemp,STR_END_SHIFT_FA);
	else
		strcpy(szTemp,STR_SHIFT_REPORT_FA);

	peReturnAmountwithCurrency(szTotalAmount, (WORD)g_shp.m_TerminalRegistry.m_wTerminalCurrency);
	strcpy(g_ReceiptData.m_lpszAmount ,szTotalAmount);
	sprintf(g_ReceiptData.m_lpszStringE ,"%d", shftCounter);

	tuiPrintFile(TUI_RECEIPT_FILE_SHIFT_BATCH,&g_ReceiptData,false,g_shp.m_byLanguage);

	
	return fRet;
}
int	sh_ReportShiftBatch(DWORD i_dwShiftBatchNo,DWORD i_dwBatchNo,BYTE i_byChangeShift , char* i_User)
{
	int fRet = SUCCESSFULL;
	PaymentRecord record;
	ShiftBatchhInfo ShiftRecord={0};
	DWORD dwFileLen;
	DWORD Counter=0,shftCounter = 0,dwRecordCount =0;
	DWORD dwSeekPos=0;
	DWORD hFile;
	WORD wLen;
	char szDate[20],szTime[20],szTemp[100]={0};
	char    szTotalAmount[100]={0} , szPrintValue[128]={0}  , szMessage[50]={0} ;

	/*if(!i_dwShiftBatchNo)
	{
		LOGERROR;
		showMessageBoxWithID(STR_ERROR,STR_INVALID_SHIFT_BATCH_NO,DMG_MB_WAIT_FOR_ENTER,DMG_MB_ERROR,g_shp.m_byLanguage);
		return PE_SHIFT_INVALID_SHIFT_NO;
	}


	dwFileLen = mulGetFileIndexSize(TERMINAL_MERCHANT_PAYMENT_FILE);
	dwRecordCount = dwFileLen/sizeof(PaymentRecord);
	hFile = mulOpenFileIndex(TERMINAL_MERCHANT_PAYMENT_FILE,FILE_OPEN_MODE_READ);
	if(!hFile)
	{
		LOGERROR;
		return PE_FAIL;
	}
	if(GetBatchShiftRecord(i_dwShiftBatchNo, i_User ,NULL , NULL, NULL , NULL,&ShiftRecord) == CONTINUE)
		return CONTINUE;
	while(Counter < dwRecordCount)
	{
		wLen = sizeof(PaymentRecord);
		dwSeekPos = dwFileLen - ((Counter+1)*wLen);
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		//read payment record
		if(dmgFileRead(hFile,(BYTE*)&record,&wLen)!=DMG_SUCCESSFULL)
		{
			LOGERROR;
			break;
		}
		if (i_dwShiftBatchNo == record.m_dwShiftNo) 
		{
			if(i_User != NULL )//&& strcmp(i_User , "0") != 0 )
			{
				if(strcmp(record.m_szUserID , i_User) == 0)
				{
					peAddTwoString(szTotalAmount , record.m_lpszpaymentAmount, szTotalAmount);
					shftCounter++;
				}
			}
			else
			{
				peAddTwoString(szTotalAmount , record.m_lpszpaymentAmount, szTotalAmount);
				shftCounter++;
			}
		}
		Counter ++;		
	}
	dmgFileClose(hFile);
	//get shift batch record in file for initial date and end date&time
	sprintf(g_ReceiptData.m_lpszStringA,"%ld",i_dwShiftBatchNo);
	strcpy(g_ReceiptData.m_lpszStringH , (char*)i_User);
	strcpy(g_ReceiptData.m_lpszTermID , (char*)g_shp.m_TerminalRegistry.m_byaTerminalId);
	dmgGetSystemDateString(g_ReceiptData.m_lpszDate , DATE_TYPE_MILADI);
	dmgGetSystemTimeString(g_ReceiptData.m_lpszTime );
//	sprintf(g_ReceiptData.m_lpszBatchNo,"%ld",g_shp.m_TerminalRegistry.m_dwBatchNumber);
	//initial shift date&time	
	strcpy(szDate , ShiftRecord.m_szDate1);
	strcpy(szTime , ShiftRecord.m_szTime1);
	peFormatDate(szDate,g_shp.m_byLanguage);
	peFormatTime(szTime,false);

	PrintStr("shift date (5)" , szDate);
	PrintStr("shift time (5)" , szTime);
 
	PrintStr("shift date (4)" , ShiftRecord.m_szDate1);
	PrintStr("shift time (4)" , ShiftRecord.m_szTime1);

#ifdef _PAX_APP_
	peFormatDateForPAX(szDate);
	peFormatTimeForPAX(szTime);
#endif
	sprintf(g_ReceiptData.m_lpszStringC,"%s-%s",szDate,szTime);
	//end shift date&time
	strcpy(szDate , ShiftRecord.m_szDate2);
	strcpy(szTime , ShiftRecord.m_szTime2);
	PrintStr("shift date (3)" , ShiftRecord.m_szDate2);
	PrintStr("shift time (3)" , ShiftRecord.m_szTime2);

	if(strcmp(szDate,ZERO_FIXED_DATE)!=0)
		peFormatDate(szDate,g_shp.m_byLanguage);
	if(strcmp(szTime,ZERO_FIXED_TIME)!=0)
		peFormatTime(szTime,false);
	PrintStr("shift date (6)" , szDate);
	PrintStr("shift time (6)" , szTime);

	if( (strcmp(szDate,ZERO_FIXED_DATE)==0) && (strcmp(szTime,ZERO_FIXED_TIME)==0)) 
	{
		tuiGetMessage(STR_MESSAGE_SHIFT_IS_OPEN, (BYTE*)szTemp,g_shp.m_byLanguage);
		strTrimSpace(szTemp);
		strReverse(szTemp);
		strcpy(g_ReceiptData.m_lpszStringD, szTemp);
	}
	else
	{
#ifdef _PAX_APP_
		peFormatDateForPAX(szDate);
		peFormatTimeForPAX(szTime);
#endif
		sprintf(g_ReceiptData.m_lpszStringD,"%s-%s",szDate,szTime);
	}
	memset(szTemp, 0, sizeof(szTemp));
	
	if(i_byChangeShift)
		strcpy(szTemp,STR_END_SHIFT_FA);
	else
		strcpy(szTemp,STR_SHIFT_REPORT_FA);

	peReturnAmountwithCurrency(szTotalAmount, (WORD)g_shp.m_TerminalRegistry.m_wTerminalCurrency);
	strcpy(g_ReceiptData.m_lpszAmount ,szTotalAmount);
	sprintf(g_ReceiptData.m_lpszStringE ,"%d", shftCounter);

	if(tuiPrintFile(TUI_RECEIPT_FILE_SHIFT_BATCH,&g_ReceiptData,false,g_shp.m_byLanguage)==TUI_SUCCESSFULL)
		showMessageBoxWithID(STR_CAUTION,STR_PLEASE_TAKE_TICKET,DMG_MB_WAIT_FOR_ENTER,DMG_MB_INFORMATION,g_shp.m_byLanguage);

	return fRet;
}

int sh_GetShiftNumber(DWORD *dw_shiftNo)
{

	WORD wLen=1,wSelected = 0;
	DWORD dwRecordCount;
	BYTE byItemFlag = false;
	int fRet	    = FAIL;
	BYTE byaUserdata[50]		=	{0};
	ListItem listItems[3]  		=   {0};
	int state=0;

	memset(byaUserdata, 0 , sizeof(byaUserdata));
	memset(&listItems, 0 , 2 * sizeof(ListItem));

	dwRecordCount = mulGetFileIndexSize(SHIFT_BATCH_FILE)/sizeof(ShiftBatchhInfo);

	memset(byaUserdata, 0, sizeof(byaUserdata));
	dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_INCLUDE_ALL_SHIFT));
	//tuiGetMessage(STR_MESSAGE_INCLUDE_ALL_SHIFT, byaUserdata, g_shp.m_byLanguage);
	//strReverse(byaUserdata);
	strcpy(listItems[0].m_lpszItemString, (char *)byaUserdata);
	listItems[0].m_dwItemIdx = 0;


	memset(byaUserdata, 0, sizeof(byaUserdata));
	dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_SELECT_SHIFT));	
	//tuiGetMessage(STR_MESSAGE_SELECT_SHIFT, byaUserdata, g_shp.m_byLanguage);
	//strReverse(byaUserdata);
	strcpy(listItems[1].m_lpszItemString, (char *)byaUserdata);
	listItems[1].m_dwItemIdx = 1;

	memset(byaUserdata, 0, sizeof(byaUserdata));
	dis_ShowTextCenter(2, res_GetString(IDS_SHIFT_INCLUDE_ZERO_SHIFT));
	//tuiGetMessage(STR_MESSAGE_INCLUDE_ZERO_SHIFT, byaUserdata, g_shp.m_byLanguage);
	//strReverse(byaUserdata);
	strcpy(listItems[2].m_lpszItemString, (char *)byaUserdata);
	listItems[2].m_dwItemIdx = 2;

	wSelected = 0;

	if(dmgDisplayListWithID(STR_CAUTION,STR_SHIFT_BATCH_NO, listItems, 3 ,&wSelected,g_shp.m_byLanguage)!=SUCCESSFULL)
		return FAIL;

	if (wSelected == 0)
	{
		(*dw_shiftNo) = ALL_SHIFT;
		return SUCCESSFUL;
	}
	else if(wSelected == 2)
	{
		(*dw_shiftNo) = 0;
		return SUCCESSFUL;
	}

	wLen = 10;
	memset(byaUserdata, 0, sizeof(byaUserdata));
	fRet = tuiGetCustomerDataWithID(STR_CAUTION,STR_SHIFT_BATCH_NO,&wLen,byaUserdata,g_shp.m_byLanguage,1);

	if(fRet != SUCCESSFULL)
		return FAIL;

	wSelected = atoi((char*)byaUserdata);
	state = tuiGetShiftType();

	fRet = peSearchShift(wSelected , state);
	if (fRet != PE_SUCCESSFUL)
	{
		dmgClearScreen(DMG_DSP_ALLLINES);
		showMessageBoxWithID(STR_ERROR,STR_SHIFT_NOT_FOUND,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
		dmgClearScreen(DMG_DSP_ALLLINES);
		return PE_FAIL;
	}

    if(state = TUI_TERMINAL_SHIFT_AUTO)
    {
		if(wSelected < 0)
		{
			dmgClearScreen(DMG_DSP_ALLLINES);
			showMessageBoxWithID(STR_ERROR,TUI_STR_ERR_INVALID_FORMAT,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
			dmgClearScreen(DMG_DSP_ALLLINES);
			return PE_FAIL;
		}
    }
	else
	{
	if((dwRecordCount <= wSelected) || wSelected < 0)
	{
		dmgClearScreen(DMG_DSP_ALLLINES);
		showMessageBoxWithID(STR_ERROR,TUI_STR_ERR_INVALID_FORMAT,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR
			,g_shp.m_byLanguage);
		dmgClearScreen(DMG_DSP_ALLLINES);
		return PE_FAIL;
	}
	}

	(*dw_shiftNo) = wSelected;
	return SUCCESSFULL;
}
FRESULT peShiftReport(void)
{
	WORD wLen=1 , wFind = 0 ;
	DWORD dw_shiftNumber = 0, dwRecordCount = 0 , dwRecordIndex = 0 , dwSeekPos;
    HFILE hFile;
    FRESULT fResult = -1 , fResultuser = -10 , fRet = -1;
    char shiftUser[10+1]={0};
	int state = 0;

	ShiftBatchhInfo record ;

	if(peCheckTerminalPIN()!=PE_SUCCESSFUL)
		return PE_FAIL;

	if(tuiGetShiftType() == TUI_TERMINAL_SHIFT_AUTO)
	{
		if(peCheckDuringTimeForPermission() != PE_SUCCESSFUL)
		{
			if(sh_GetTerminalShiftStatus() == TERMINAL_SHIFT_OPEN)
			{
			   sh_EndCurrentShift();
			}
		}
	}


	dwRecordCount = mulGetFileIndexSize(SHIFT_BATCH_FILE)/sizeof(ShiftBatchhInfo);

	state = tuiGetShiftType();
    if(state != TUI_TERMINAL_SHIFT_USERS)//normal or auto
    	fResultuser = ALL_USERS;

    fResult = peGetShiftNumber(&dw_shiftNumber);
    if (fResult != PE_SUCCESSFUL)
		return PE_FAIL;

	if(dw_shiftNumber == 0)
	{
		showMessageBoxWithID(STR_ERROR,TUI_STR_ERR_INVALID_NUMBER,DMG_MB_WAIT_TIME_OUT,DMG_MB_ERROR,g_shp.m_byLanguage);
		return PE_FAIL;
	}
	if(state == TUI_TERMINAL_SHIFT_USERS)
	{
		fResultuser = peGetShiftUser(dw_shiftNumber,(char *)shiftUser);
		if( fResultuser != PE_SUCCESSFUL && fResultuser != ALL_USERS)
			return PE_FAIL;
	}

	dmgClearScreen(DMG_DSP_ALLLINES);

	//dwRecordIndex = 1;
	while(dwRecordIndex < dwRecordCount)
	{
		memset(&record, 0, sizeof(ShiftBatchhInfo));
		wLen = sizeof(ShiftBatchhInfo);
		hFile = mulOpenFileIndex(SHIFT_BATCH_FILE,FILE_OPEN_MODE_READ);
		if(!hFile)
			return PE_FAIL;

		dwSeekPos = (dwRecordIndex*wLen);
		dmgFileSeek(hFile,dwSeekPos,DMG_FILE_SEEK_SET);
		dmgFileRead(hFile,(BYTE*)&record,&wLen);
		dmgFileClose(hFile);

		if(record.m_dwShiftNo != 0)
		{
		if(dw_shiftNumber == ALL_SHIFT && fResultuser == ALL_USERS)
		{
				fRet = peReportShiftBatch_new(record.m_dwShiftNo,g_shp.m_TerminalRegistry.m_dwBatchNumber,true , record.m_szUserID , record.m_szTime1 , record.m_szTime2 , record.m_szDate1 , record.m_szDate2);
				if(fRet == PE_SUCCESSFUL)
					wFind = 1;

		}
		else if(dw_shiftNumber != ALL_SHIFT && fResultuser != ALL_USERS)
		{
			if(strcmp(record.m_szUserID , shiftUser) == 0 && dw_shiftNumber == record.m_dwShiftNo)
					fRet = peReportShiftBatch_new(dw_shiftNumber,g_shp.m_TerminalRegistry.m_dwBatchNumber,true , shiftUser, record.m_szTime1 , record.m_szTime2 ,record.m_szDate1 , record.m_szDate2);
				if(fRet == PE_SUCCESSFUL)
					wFind = 1;
		}

		else if(dw_shiftNumber == ALL_SHIFT && fResultuser != ALL_USERS)
		{
			if(strcmp(record.m_szUserID , shiftUser) == 0)
					fRet = peReportShiftBatch_new(record.m_dwShiftNo,g_shp.m_TerminalRegistry.m_dwBatchNumber,true , shiftUser, record.m_szTime1 , record.m_szTime2 , record.m_szDate1 , record.m_szDate2);
				if(fRet == PE_SUCCESSFUL)
					wFind = 1;
		}
		else if(dw_shiftNumber != ALL_SHIFT && fResultuser == ALL_USERS)
		{
			if(record.m_dwShiftNo == dw_shiftNumber)
					fRet = peReportShiftBatch_new(dw_shiftNumber,g_shp.m_TerminalRegistry.m_dwBatchNumber,true , record.m_szUserID, record.m_szTime1 , record.m_szTime2 , record.m_szDate1 , record.m_szDate2);
				if(fRet == PE_SUCCESSFUL)
					wFind = 1;
			}
		}
		
		dwRecordIndex++;		
	}
	if(wFind == 0)
	{
		showMessageBoxWithID(STR_CAUTION, STR_NO_TRANSACTION_FOUND, DMG_MB_WAIT_FOR_ENTER, DMG_MB_INFORMATION, g_shp.m_byLanguage);
		return PE_FAIL;
	}
	return PE_SUCCESSFUL;
}*/




