#ifndef _PE_SHIFT_BATCH_H_GENERATION_
#define _PE_SHIFT_BATCH_H_GENERATION_

#include "app/primitive_types.h"
#include "app/date_time.h"
#include "merchant/business_id.h"


#ifndef MAX_FILE_COUNT
#define MAX_FILE_COUNT  2000
#endif
#ifndef MAX_SHIFTS
#define MAX_SHIFTS      999
#endif

#define SHIFT_BATCH_ERROR_BASE				0
#define	PE_SHIFT_INVALID_SHIFT_NO			SHIFT_BATCH_ERROR_BASE + 1


#define SHIFT_BATCH_FILE		 "SHBTCH.PRN"
#define	SHIFT_USERID_FILE	  	 "SHFTUSRPAS.DAT"
#define TEMP_USER_FILE		 	 "TMPSHFTUID.DAT"
#define AUTO_SHIFT_BATCH_FILE    "AUTSHFT.DAT"
#define TEMP_AUTO_SHIFT_BATCH_FILE	"TMPAUTSHFT.DAT"
#define TERMINAL_SHIFT_RESET_HFILE	"RST.DAT"


#define STR_CUR_SHIFT_CAPTION_FA		"\x90\xAF\xF2\xE4\x91\x96\x20\xAA\xFE\xEA\x96\x20\x9B\x91\xA4\xFD"
#define STR_CUR_SHIFT_CAPTION_EN		"Shift info"

#define STR_END_SHIFT_FA				"\x96\xEA\xFE\xAA\x20\xF4\x91\xF5\x97\x90"
#define STR_SHIFT_REPORT_FA				"\x96\xEA\xFE\xAA\x20\xA9\xA4\x90\xA5\xF0"

#define STR_END_SHIFT_TITLE_FA			"\xFD\xA4\x91\xEE\x20\x96\xEA\xFE\xAA\x20\xA9\xA2\xA4\xF0\x20\x96\x91\xE4\xF2\xAF\x90"
#define STR_SHIFT_REPORT_TITLE_FA		"\xFD\xA4\x91\xEE\x20\x96\xEA\xFE\xAA\x20\xA9\xA4\x90\xA5\xF0"

#define ZERO_FIXED_DATE					"00000000"
#define ZERO_FIXED_TIME					"000000"



#define TERMINAL_HAS_NO_SHIFT			2
#define TERMINAL_SHIFT_OPEN				3
#define TERMINAL_SHIFT_CLOSE			4

#define ALL_SHIFT						-1
#define ALL_USERS						-2
#define ZERO_USERS						-4
#define ONE_USER						-5
#define INACTIVE_SHIFT					-6
#define CONTINUE                         4

typedef struct {
	char     shift_code[3 + 1];
	short    shift_number;
	DateTime startGregorianDateTime;
	DateTime endGregorianDateTime;
	int      number_of_total_transactions;
	int      number_of_purchase_transactions;
	int      number_of_charge_transactions;
	int      number_of_bill_transactions;
	char     amount_of_purchase_transactions[12 + 1];
	char     amount_of_charge_transactions[12 + 1];
	char     amount_of_bill_transactions[12 + 1];
} Shift;
extern Shift mainShift;
extern Shift subShift[BUSINESS_ID_MAXIMUM_SUB_COUNT];

typedef  struct  tagShiftBatchhInfo
{
	uint32_t	m_dw_shift_no;
	char	m_sz_date1[8+1];
	char	m_sz_time1[6+1];
	char	m_sz_date2[8+1];
	char	m_sz_time2[6+1];
	char    m_sz_user_id[10+1];
	int	    m_by_shift_type;//normal : m_byShiftType = 0 ,normal : user = 1, Automatic : m_byShiftType = 2

}shift_batchh_info;



typedef  struct  tagShiftAutoInfo
{
	uint32_t	m_dw_shift_no;
	char	m_sz_time1[6+1];
	char	m_sz_time2[6+1];

}shift_auto_info;

//int		sh_CreateNewShift(void);
//int		sh_StartCurrentShift(void);
//int		sh_EndCurrentShift(void);
//int	    sh_ReportShiftBatch(DWORD i_dwShiftBatchNo,DWORD i_dwBatchNo,BYTE i_byChangeShift , char* i_User);
//int	    sh_ReportShiftBatch_new(DWORD i_dwShiftBatchNo,DWORD i_dwBatchNo,BYTE i_byChangeShift , char* i_User ,char* i_Time1 , char* i_Time2 , char* i_Date1 , char* i_Date2);
//int		sh_ShiftReport(void);
//int		sh_InitializeShiftBatch(void);
//int		sh_ShowCurShiftInfo(void);
//int     sh_ShitStatementReport(void);
//int     sh_GetShiftNumber(DWORD *dw_shiftNo);
//int     sh_GetTerminalShiftStatus(void);
//byte    sh_GetBatchShiftRecord(DWORD i_dwShiftNo,char* i_User ,char* i_Time1 , char* i_Time2 ,char* i_Date1 , char* i_Date2,ShiftBatchhInfo* o_pRecord);
//int		sh_AddShiftUserId(void);
//int		sh_DeleteRecordInFile(void);
//int		sh_ResetShiftUserId(void);
//int		sh_ChangeShiftPass(void);
//int		sh_FindUser(char * userid);
//int		sh_FindPass(char * userid);
//int     sh_DeleteShiftAllUser(void);
//int     sh_GetShiftUser(DWORD dw_shiftNo , char *shiftUser);
//int     sh_SearchShiftNoAndUser(DWORD dw_shiftNo , char* UserId);
//int     sh_SearchShift(DWORD dw_shiftNo , int ShiftType);
//int		sh_AddAutoShift(void);
//int     sh_Automatic_Shift(void);
//int     sh_FindShiftNoAuto(char* i_byaCurtDate, char* i_byaCurTime, int State , ShiftAutoInfo* o_pRecord);
//int	    sh_StartAutoShift(ShiftAutoInfo* i_pRecord);
//int     sh_IsShifdefineUser(void);
//int     sh_IsShifdefineDuring(void);
//int     sh_CheckShiftUserPass(char * userid);
//int		sh_FindEndTime(DWORD i_dwShiftNo , ShiftAutoInfo* o_pRecord);
//int		sh_CheckDuringTimeForPermission(void);
//int		sh_CheckEntryUser(char * i_User);
//int		sh_CheckDuringTime(char * i_Time);

#endif



