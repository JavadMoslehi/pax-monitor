#include "../Inc/Common.h"
#include "pal/pal_keyboard.h"
#include "../Inc/Smart.h"

static BYTE	g_bySamSlot	= 0;
unsigned char bMACExist = false, bPINExist = false;

int Smrt_ICCCommand(APDU_SEND* i_sRequest, APDU_RESP* o_sResponse) {

	unsigned char	byRet = 0;

	byRet = IccIsoCommand(g_bySamSlot, i_sRequest, o_sResponse);
	if (byRet)
		return (unsigned short)byRet;

	return (unsigned short)((o_sResponse->SWA << 8) + o_sResponse->SWB);
}

int Smrt_SendCommand(ICC_Command *io_commands) 
{
	int fRet = -1;
	APDU_SEND	sApduSend;
	APDU_RESP	sApduResp;

	memset(&sApduSend, 0, sizeof(APDU_SEND));
	memset(&sApduResp, 0, sizeof(APDU_RESP));

	memcpy(sApduSend.Command, io_commands->Command, io_commands->CommandLen);
	memcpy(sApduSend.DataIn, io_commands->DataIn, io_commands->DataInLen);

	sApduSend.Le = io_commands->Le;
	sApduSend.Lc = io_commands->Lc;

	fRet = Smrt_ICCCommand(&sApduSend, &sApduResp);

	if((sApduResp.SWA == 0x90) && (sApduResp.SWB == 0x00))
	{
		io_commands->LenOut = sApduResp.LenOut;
		io_commands->SWA = sApduResp.SWA;
		io_commands->SWB = sApduResp.SWB;
		memcpy(io_commands->DataOut, sApduResp.DataOut, io_commands->LenOut);
		return ICC_COMMAND_RET_OK;
	}

	return fRet;
}

unsigned char Smrt_InitSmartCard(unsigned char i_bySlot, unsigned char* o_pbyATRLen, unsigned char* o_pbyATR) {
	unsigned char	pbyATR[128] = { 0 };
	unsigned char	byRet = 0;

	memset(pbyATR, 0, sizeof(pbyATR));

	memset(o_pbyATR, 0, sizeof(o_pbyATR));
	(*o_pbyATRLen) = 0;

	g_bySamSlot = (0x80 | (i_bySlot & 0x0F));

	byRet = IccInit(g_bySamSlot, pbyATR);

	if (byRet == 0x00) {
		(*o_pbyATRLen) = pbyATR[0];
		memcpy(o_pbyATR, &pbyATR[1], pbyATR[0]);
	}
	return byRet;
}

unsigned short Smrt_GetSmartCardStatus() {
	unsigned short	wStatus = ET_SMC_STATUS_ICC_UNKNOWN;
	unsigned char byRet = 0;

	if ((g_bySamSlot & 0x07) <= 1) {
		byRet = IccDetect(g_bySamSlot);

		if (byRet == 0x00)
			wStatus = ET_SMC_STATUS_ICC_PRESENT;
		else
			wStatus = ET_SMC_STATUS_ICC_ABSENT;
	}
	return wStatus;
}

int Smrt_WaitForSmartCardInsertion() {
	int fRet = -1;

	if ((g_bySamSlot & 0x07) <= 1)
		while (true) {
			fRet = Smrt_GetSmartCardStatus();
			if (fRet == ET_SMC_STATUS_ICC_PRESENT)
				break;
			if (pal_keyboard_get_key() == KEYCANCEL)
				return ERR_GEN_CANCEL_BY_USER;
		}
	return fRet;
}

void Smrt_WaitForSmartCardRemoval(void) {
	if((g_bySamSlot & 0x07) <= 1)
		while(Smrt_GetSmartCardStatus() != ET_SMC_STATUS_ICC_ABSENT);
}

int Smrt_GetdPinBlk(void) {

	int fRet1=-1;
	unsigned char byaPinblk[8 + 1] = { 0 };
	unsigned char byaATR[40] = {0};
	unsigned char byaATRLen[5] = {0};

	dis_ClearScreen();
	dis_ShowTextCenter(2, res_GetString(IDS_ENTER_YOUR_SMARTCARD));
	fRet1 = Smrt_WaitForSmartCardInsertion();
	
	if(fRet1 != ET_SMC_STATUS_ICC_PRESENT)
		return fRet1;

	DEBUG("ICC Present...");
	if (!Smrt_InitSmartCard(0, byaATRLen, byaATR)) 
	{
		DEBUG("ICC inited...");
		if (Smrt_CmndPinBlk(byaPinblk) == CR2_GET_PINBLK_OK) 
		{
			dis_ClearScreen();
			dis_ShowTextCenter(2, res_GetString(IDS_REMOVE_YOUR_SMARTCARD));
			Smrt_WaitForSmartCardRemoval();			
			return SUCCESSFULL;
		}
	}
	Smrt_WaitForSmartCardRemoval();
	dis_ClearScreen();
	DEBUG("fail...");
	return FAIL;

}

int Smrt_CmndPinBlk(unsigned char* o_byaPinblk)
{
	unsigned char byaPinblk[8 + 1] = { 0 };
	unsigned short wPINLen = 16;
	int fRet = -1;
	ICC_Command s_ICC_Command;

	memset((void *) &s_ICC_Command, 0, sizeof(s_ICC_Command));	

	memcpy(s_ICC_Command.Command, "\x00\x00\x00\x00", 4);
	memcpy(s_ICC_Command.DataIn, "\xa0\x00\x00\x00\x00\x00\x00", 7);
	s_ICC_Command.comType = 0x03;
	s_ICC_Command.Lc = 0x07;
	s_ICC_Command.Le = 0x00;
	s_ICC_Command.CommandLen = 0x04;
	s_ICC_Command.DataInLen = 0x07;

	fRet = Smrt_SendCommand(&s_ICC_Command);

	bPINExist = false;
	if ((s_ICC_Command.SWA == 0x90) && (s_ICC_Command.SWB == 0x00)){
		bPINExist = true;
		wPINLen = s_ICC_Command.LenOut;

		memset(byaPinblk, 0, sizeof(byaPinblk));
		memcpy(byaPinblk, s_ICC_Command.DataOut, s_ICC_Command.LenOut);

		memcpy(o_byaPinblk, byaPinblk, s_ICC_Command.LenOut);
		return CR2_GET_PINBLK_OK;
	}

	return CR2_GET_PINBLK_FAIL;
}



