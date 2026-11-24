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

void com_GetErrorMessage(int nErrorCode, int* pMsg1, int* pMsg2, int* pMsg3){
    int nMessage1 = -1;
    int nMessage2 = -1;
    int nMessage3 = -1;
	
	switch (nErrorCode) {
	case -1:
		nMessage2 = IDS_INTERNAL_ERROR1;
		nMessage3 = IDS_INTERNAL_ERROR2;
		break;
	case COMM_ERR_BUSY:
		nMessage2 = IDS_COMM_ERR_BUSY;
		break;
	case COMM_ERR_NODIALTONE:
		nMessage2 = IDS_COMM_ERR_NODIALTONE1;
		nMessage3 = IDS_COMM_ERR_NODIALTONE2;
		break;
	case COMM_ERR_NOSERVER:
		//nMessage2 = IDS_COMM_ERR_NOSERVER1;
		//nMessage3 = IDS_COMM_ERR_NOSERVER2;
		nMessage2 = IDS_COMMUNICATION_WITH_CENTER_IS_NOT_ESTABLISHED;
		break;
	case COMM_ERR_NOSETTING:
		nMessage2 = IDS_COMM_ERR_NOSETTING1;
		nMessage3 = IDS_COMM_ERR_NOSETTING2;
		break;
	case COMM_ERR_SENDINGFAILED:
		nMessage1 = IDS_COMM_ERR_SENDINGFAILED1;
		nMessage2 = IDS_COMM_ERR_SENDINGFAILED2;
		break;
		
		
	//// BUGGY
	//case COMM_ERR_RECEIVETIMEOUT:
	//	nMessage2 = IDS_COMM_ERR_RECEIVETIMEOUT;
	//	break;
	//case COMM_ERR_RECEIVEERROR:
	//	nMessage2 = IDS_COMM_ERR_RECEIVEERROR1;
	//	nMessage3 = IDS_COMM_ERR_RECEIVEERROR2;
	//	break;





	case COMM_ERR_RECEIVETIMEOUT:
	case COMM_ERR_RECEIVEERROR:	
		nMessage2 = IDS_TRAN_ERR_UNSUCESSFULL_OPERATION;
		break;
	case COMM_ERR_BADFORMAT:
		nMessage2 = IDS_COMM_ERROR_BADFORMAT;
		break;
	case PPP_ERR_NOCARIER:
		nMessage2 = IDS_PPP_ERR_NOCARIER1;
		nMessage3 = IDS_PPP_ERR_NOCARIER2;
		break;
	case PPP_ERR_CONNECTFAILED:
		nMessage2 = IDS_PPP_ERR_CONNECTFAILED;
		break;
	case PPP_ERR_OTHERERROR:
		nMessage2 = IDS_PPP_ERR_OTHERERROR;
		break;
	case PPP_ERR_NO_CHANNEL:
		nMessage2 = IDS_PPP_ERR_NO_CHANNEL1;
		nMessage3 = IDS_PPP_ERR_NO_CHANNEL2;
		break;
	case PPP_ERR_NO_MODEM:
		nMessage2 = IDS_PPP_ERR_NO_MODEM;
		break;
	case PPP_ERR_CANNOT_CONFIGURE:
		nMessage1 = IDS_PPP_ERR_CANNOT_CONFIGURE1;
		nMessage2 = IDS_PPP_ERR_CANNOT_CONFIGURE2;
		nMessage3 = IDS_PPP_ERR_CANNOT_CONFIGURE3;
		break;
	case PPP_ERR_CANNOT_START:
		nMessage2 = IDS_PPP_ERR_CANNOT_START1;
		nMessage3 = IDS_PPP_ERR_CANNOT_START2;
		break;
	case PPP_ERR_CANNOT_CONNECT:
		nMessage1 = IDS_PPP_ERR_CANNOT_CONNECT1;
		nMessage2 = IDS_PPP_ERR_CANNOT_CONNECT2;
		nMessage3 = IDS_PPP_ERR_CANNOT_CONNECT3;
		break;
	case PPP_ERR_CONNECTION_REFUSED:
		nMessage2 = IDS_PPP_ERR_CONNECTION_REFUSED1;
		nMessage3 = IDS_PPP_ERR_CONNECTION_REFUSED2;
		break;
	case PPP_ERR_HOST_DOWN:
		nMessage2 = IDS_PPP_ERR_HOST_DOWN;
		break;
	case PPP_ERR_HOST_UNREACHABLE:
		nMessage2 = IDS_PPP_ERR_HOST_UNREACHABLE1;
		nMessage3 = IDS_PPP_ERR_HOST_UNREACHABLE2;
		break;
	case PPP_ERR_TIMEOUT:
		nMessage2 = IDS_PPP_ERR_TIMEOUT;
		break;
	case LAN_ERR_NO_CHANNEL:
		nMessage2 = IDS_LAN_ERR_NO_CHANNEL1;
		nMessage3 = IDS_LAN_ERR_NO_CHANNEL2;
		break;
	case LAN_ERR_NO_ETHERNET:
		nMessage2 = IDS_LAN_ERR_NO_ETHERNET1;
		nMessage3 = IDS_LAN_ERR_NO_ETHERNET2;
		break;
	case LAN_ERR_CANNOT_CONFIGURE:
		nMessage2 = IDS_LAN_ERR_CANNOT_CONFIGURE1;
		nMessage3 = IDS_LAN_ERR_CANNOT_CONFIGURE2;
		break;
	case LAN_ERR_CANNOT_START:
		nMessage2 = IDS_LAN_ERR_CANNOT_START1;
		nMessage3 = IDS_LAN_ERR_CANNOT_START2;
		break;
	case LAN_ERR_CANNOT_CONNECT:
		nMessage1 = IDS_LAN_ERR_CANNOT_CONNECT1;
		nMessage2 = IDS_LAN_ERR_CANNOT_CONNECT2;
		nMessage3 = IDS_LAN_ERR_CANNOT_CONNECT3;
		break;
	case LAN_ERR_CONNECTION_REFUSED:
		nMessage1 = IDS_LAN_ERR_CONNECTION_REFUSED1;
		nMessage2 = IDS_LAN_ERR_CONNECTION_REFUSED2;
		nMessage3 = IDS_LAN_ERR_CONNECTION_REFUSED3;
		break;
	case LAN_ERR_HOST_DOWN:
		nMessage2 = IDS_LAN_ERR_HOST_DOWN1;
		nMessage3 = IDS_LAN_ERR_HOST_DOWN2;
		break;
	case LAN_ERR_HOST_UNREACHABLE:
		nMessage2 = IDS_LAN_ERR_HOST_UNREACHABLE1;
		nMessage3 = IDS_LAN_ERR_HOST_UNREACHABLE2;
		break;
	case LAN_ERR_TIMEOUT:
		nMessage2 = IDS_LAN_ERR_TIMEOUT;
		break;
	default:
		nMessage2 = IDS_COMM_ERROR_BADFORMAT;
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


