#include "../Inc/Common.h"

int com_Connect() {
	/*
	int ret = COMM_ERR_SUCCESSFUL;
	com_LastCommunicationError = COMM_ERR_SUCCESSFUL;
	if (!m_Connected) {
		switch (terminalConfig.ConnectionType) {
		case LAN:
			ret = lan_Connect();
			break;
		case PPP:
			ret = ppp_Connect();
			break;
		}
		m_Connected = ret == COMM_ERR_SUCCESSFUL;
		if (!m_Connected) {
			m_Connected = true;
			com_Disconnect();
		}
	}
	com_LastCommunicationError = ret;
	return ret;
	*/
	return COMM_ERR_NOTIMPLEMENTED;
}

bool com_Disconnect() {
/*	bool ret = true;
	com_LastCommunicationError = COMM_ERR_SUCCESSFUL;
	if (m_Connected)
	{
		switch (terminalConfig.ConnectionType)
		{
		case LAN:
			ret = lan_Disconnect();
			break;
		case PPP:
			ret = ppp_Disconnect();
			break;
		}
		m_Connected = !ret;
	}
	return !m_Connected;*/
	return true;
}

int com_Send(void* Data,int Size)
{
/*	int res;
	com_LastCommunicationError = COMM_ERR_SUCCESSFUL;
	res = com_Connect();
	if (res == COMM_ERR_SUCCESSFUL)
	{
		switch (terminalConfig.ConnectionType)
		{
		case LAN:
			return (com_LastCommunicationError = lan_Send(Data,Size));
		case PPP:
			return (com_LastCommunicationError = ppp_Send(Data,Size));
		}
		return (com_LastCommunicationError = COMM_ERR_SUCCESSFUL);
	}
	else
	{
		com_LastCommunicationError = res;
		return res;
	}*/
	return COMM_ERR_NOTIMPLEMENTED;
}

int com_Receive(void* Data,int* Size)
{
	/*com_LastCommunicationError = COMM_ERR_SUCCESSFUL;
	if (m_Connected)
	{
		switch (terminalConfig.ConnectionType)
		{
		case LAN:
			return com_LastCommunicationError = lan_Receive(Data,Size);
		case PPP:
			return com_LastCommunicationError = ppp_Receive(Data,Size);
		}
 		return COMM_ERR_SUCCESSFUL;
	}
	else
	{
		return com_LastCommunicationError = COMM_ERR_BUSY;
	}*/
	return COMM_ERR_NOTIMPLEMENTED;
}

bool com_ReceiveForce(void* vData,int Size)
{/*
	if (m_Connected)
	{
		int nreadbytes = 0;
		int currentread = 0;
		while (nreadbytes < Size)
		{
			currentread = Size - nreadbytes;
			if (com_Receive((char*)vData + nreadbytes, &currentread) != COMM_ERR_SUCCESSFUL)
			{
				currentread = -1;
			}
			if (currentread < 0)
			{
				return false;
			}
			else if (currentread == 0)
			{
				com_Disconnect();
				return false;
			}
			else
			{
				nreadbytes += currentread;
			}
		}
		return true;
	}
	else
	{
		return false;
	}*/
	return true;
}

void com_GetErrorMessage(int nErrorCode, const char** pMsg1, const char** pMsg2, const char** pMsg3){
    const char* nMessage1 = NULL;
    const char* nMessage2 = NULL;
    const char* nMessage3 = NULL;
	
	switch (nErrorCode) {
	case -1:
		nMessage2 = TR("موجودی(ریال)", "Internal Error");
		nMessage3 = TR("خطای داخلی", "Internal Error");
		break;
	case COMM_ERR_BUSY:
		nMessage2 = TR("دریافت گردید", "Comm Error Busy");
		break;
	case COMM_ERR_NODIALTONE:
		nMessage2 = TR("خط اشغال است", "Comm Error Nodialtone");
		nMessage3 = TR("خط تلفن", "Comm Error Nodialtone");
		break;
	case COMM_ERR_NOSERVER:
		//nMessage2 = TR("وجود ندارد", "Comm Error Noserver");
		//nMessage3 = TR("ارتباط با مرکز", "Comm Error Noserver");
		nMessage2 = TR("مانده در دسترس", "Communication With Center Is Not Established");
		break;
	case COMM_ERR_NOSETTING:
		nMessage2 = TR("مقدور نمی باشد", "Comm Error Nosetting");
		nMessage3 = TR("تنظیمات ارتباطی", "Comm Error Nosetting");
		break;
	case COMM_ERR_SENDINGFAILED:
		nMessage1 = TR("موجود نمی باشد", "Comm Error Sendingfailed");
		nMessage2 = TR("خطا در", "Comm Error Sendingfailed");
		break;
		
		
	//// BUGGY
	//case COMM_ERR_RECEIVETIMEOUT:
	//	nMessage2 = TR("ارسال داده ها", "Comm Error Receivetimeout");
	//	break;
	//case COMM_ERR_RECEIVEERROR:
	//	nMessage2 = TR("اتمام وقت دریافت", "Comm Error Receiveerror");
	//	nMessage3 = TR("خطا در", "Comm Error Receiveerror");
	//	break;





	case COMM_ERR_RECEIVETIMEOUT:
	case COMM_ERR_RECEIVEERROR:	
		nMessage2 = TR("پیگیری/مرجع", "Tran Error Unsucessfull Operation");
		break;
	case COMM_ERR_BADFORMAT:
		nMessage2 = TR("تراکنش ناموفق بود.", "Comm Error Badformat");
		break;
	case PPP_ERR_NOCARIER:
		nMessage2 = TR("دریافت اطلاعات", "Ppp Error Nocarier");
		nMessage3 = TR("امکان برقراری", "Ppp Error Nocarier");
		break;
	case PPP_ERR_CONNECTFAILED:
		nMessage2 = TR("ارتباط نیست", "Ppp Error Connectfailed");
		break;
	case PPP_ERR_OTHERERROR:
		nMessage2 = TR("خطا در ارتباط", "Ppp Error Othererror");
		break;
	case PPP_ERR_NO_CHANNEL:
		nMessage2 = TR("بروز خطای ارتباطی", "Ppp Error No Channel");
		nMessage3 = TR("کانال ارتباطی", "Ppp Error No Channel");
		break;
	case PPP_ERR_NO_MODEM:
		nMessage2 = TR("وجود ندارد", "Ppp Error No Modem");
		break;
	case PPP_ERR_CANNOT_CONFIGURE:
		nMessage1 = TR("مودم وجود ندارد", "Ppp Error Cannot Configure");
		nMessage2 = TR("تنظیمات ارتباطی", "Ppp Error Cannot Configure");
		nMessage3 = TR("قابل اعمال", "Ppp Error Cannot Configure");
		break;
	case PPP_ERR_CANNOT_START:
		nMessage2 = TR("نمی باشد", "Ppp Error Cannot Start");
		nMessage3 = TR("بروز خطا", "Ppp Error Cannot Start");
		break;
	case PPP_ERR_CANNOT_CONNECT:
		nMessage1 = TR("در شروع ارتباط", "Ppp Error Cannot Connect");
		nMessage2 = TR("امکان", "Ppp Error Cannot Connect");
		nMessage3 = TR("برقراری ارتباط", "Ppp Error Cannot Connect");
		break;
	case PPP_ERR_CONNECTION_REFUSED:
		nMessage2 = TR("مقدور نمی باشد", "Ppp Error Connection Refused");
		nMessage3 = TR("ممانعت از", "Ppp Error Connection Refused");
		break;
	case PPP_ERR_HOST_DOWN:
		nMessage2 = TR("برقراری ارتباط", "Ppp Error Host Down");
		break;
	case PPP_ERR_HOST_UNREACHABLE:
		nMessage2 = TR("مرکز در دسترس نیست", "Ppp Error Host Unreachable");
		nMessage3 = TR("تنظیمات ارتباطی", "Ppp Error Host Unreachable");
		break;
	case PPP_ERR_TIMEOUT:
		nMessage2 = TR("اشتباه است", "Ppp Error Timeout");
		break;
	case LAN_ERR_NO_CHANNEL:
		nMessage2 = TR("اتمام وقت", "LAN Error No Channel");
		nMessage3 = TR("کانال ارتباطی", "LAN Error No Channel");
		break;
	case LAN_ERR_NO_ETHERNET:
		nMessage2 = TR("شبکه وجود ندارد", "LAN Error No Ethernet");
		nMessage3 = TR("ارتباط شبکه", "LAN Error No Ethernet");
		break;
	case LAN_ERR_CANNOT_CONFIGURE:
		nMessage2 = TR("موجود نیست", "LAN Error Cannot Configure");
		nMessage3 = TR("تنظیمات شبکه", "LAN Error Cannot Configure");
		break;
	case LAN_ERR_CANNOT_START:
		nMessage2 = TR("قابل اعمال نیست", "LAN Error Cannot Start");
		nMessage3 = TR("بروز خطا در", "LAN Error Cannot Start");
		break;
	case LAN_ERR_CANNOT_CONNECT:
		nMessage1 = TR("شروع ارتباط شبکه", "LAN Error Cannot Connect");
		nMessage2 = TR("امکان برقراری", "LAN Error Cannot Connect");
		nMessage3 = TR("ارتباط شبکهای", "LAN Error Cannot Connect");
		break;
	case LAN_ERR_CONNECTION_REFUSED:
		nMessage1 = TR("مقدور نمی باشد", "LAN Error Connection Refused");
		nMessage2 = TR("ممانعت", "LAN Error Connection Refused");
		nMessage3 = TR("از برقراری", "LAN Error Connection Refused");
		break;
	case LAN_ERR_HOST_DOWN:
		nMessage2 = TR("ارتباط شبکه", "LAN Error Host Down");
		nMessage3 = TR("مرکز", "LAN Error Host Down");
		break;
	case LAN_ERR_HOST_UNREACHABLE:
		nMessage2 = TR("در دسترس نیست", "LAN Error Host Unreachable");
		nMessage3 = TR("تنظیمات ارتباطی", "LAN Error Host Unreachable");
		break;
	case LAN_ERR_TIMEOUT:
		nMessage2 = TR("شبکه اشتباه است", "LAN Error Timeout");
		break;
	default:
		nMessage2 = TR("تراکنش ناموفق بود.", "Comm Error Badformat");
		break;
	}
    
    if (pMsg1){
        *pMsg1 = nMessage1;
    }
    if (pMsg2){
        *pMsg2 = nMessage2;
    }
    if (pMsg3){
        *pMsg3 = nMessage3;
    }
}

void com_ShowStarting(void) {
    ui_ShowConnecting();
}


