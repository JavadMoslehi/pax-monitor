
#include "../Inc/Common.h"

netNi_t m_PPPHandle;
int m_PPPSocket;

int pv_PPPConnectSocket(void)
{
	int res;
	struct sockaddr_in sockaddr;
	memset(&sockaddr,NULL,sizeof(sockaddr));
	sockaddr.sin_family = AF_INET;
	sockaddr.sin_len = sizeof(sockaddr);
	sockaddr.sin_port = htons(m_MerchantInfo.HostPort);
	inet_aton(m_MerchantInfo.szHostIP,&sockaddr.sin_addr);
	m_PPPSocket = socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
	res = connect(m_PPPSocket,(struct sockaddr*)&sockaddr,sizeof(struct sockaddr_in));
	if (res == -1)
	{
		switch(socketerror())
		{
		case NET_ECONNREFUSED:
			return PPP_ERR_CONNECTION_REFUSED;
		case NET_EHOSTDOWN:
			return PPP_ERR_HOST_DOWN;
		case NET_EHOSTUNREACH:
			return PPP_ERR_HOST_UNREACHABLE;
		case NET_ETIMEDOUT:
			return PPP_ERR_TIMEOUT;
		default:
			return PPP_ERR_CANNOT_CONNECT;
		}
	}
	else
	{
		return COMM_ERR_SUCCESSFUL;
	}
}


void pv_ConfigPPP(netNiConfig_t* pppConfig)
{
	memset(pppConfig,NULL,sizeof(netNiConfig_t));
	pppConfig->ppp.fields = NI_PPP_F_CHANNEL | NI_PPP_F_PPPCFG | NI_PPP_F_PHONENUMBER;
	pppConfig->ppp.phoneNumber = m_MerchantInfo.szCenterTelNumber;
	pppConfig->ppp.pppCfg.fields = NI_PPP_F_INFLAGS | NI_PPP_F_LCPFLAGS | NI_PPP_F_IPCPFLAGS | NI_PPP_F_VJMAX | NI_PPP_F_LOCALUSERNAME | NI_PPP_F_LOCALPASSWORD;
	pppConfig->ppp.pppCfg.lcpFlags = NI_PPP_LCP_ACOMP | NI_PPP_LCP_PCOMP | NI_PPP_LCP_MAGIC | NI_PPP_LCP_PAP;
	pppConfig->ppp.pppCfg.ipcpFlags = NI_PPP_IPCP_ACCEPT_LOCAL | NI_PPP_IPCP_ACCEPT_REMOTE | NI_PPP_IPCP_DNS1 | NI_PPP_IPCP_DNS2;
	pppConfig->ppp.pppCfg.inFlags = NI_PPP_IN_DEFAULT_ROUTE;
	pppConfig->ppp.pppCfg.vjMax = 1;
	pppConfig->ppp.pppCfg.localUsername = "test";
	pppConfig->ppp.pppCfg.localPassword = "test";
}

int pv_FindPPPChannelIndex(void)
{
	int i;
	int nChannelIndex = -1;
	netChannelList_t pChannelList[NET_CHANNEL_MAX];
	netCfgIdentify(NET_CHANNEL_LIST,NET_CHANNEL_LIST_SIZE,pChannelList);
	for (i = 0; pChannelList[i].name[0] != '\0'; ++i)
	{
		if (strcmp(pChannelList[i].name,"MODEM") == 0)
		{
			nChannelIndex = i;
			break;
		}
	}
	return nChannelIndex;
}

int ppp_Connect()
{
	int nChannelIndex = pv_FindPPPChannelIndex();
	if (nChannelIndex == -1)
	{
		return PPP_ERR_NO_CHANNEL;
	}
	int ret = netNiOpen(NET_NI_PPP,&m_PPPHandle);
	if (ret == RET_OK)
	{
		netNiConfig_t pppconfig;
		pv_ConfigPPP(&pppconfig);
		pppconfig.ppp.channel = nChannelIndex;
		ret = netNiConfigSet(m_PPPHandle,NET_NI_LEVEL_1,&pppconfig);
		if (ret == RET_OK)
		{
			ret = netNiStart(m_PPPHandle,120 SECONDS);
			if (ret == RET_OK)
			{
				return pv_PPPConnectSocket();
			}
			else
			{
				return PPP_ERR_CANNOT_START;
			}
		}
		else
		{
			return PPP_ERR_CANNOT_CONFIGURE;
		}
	}
	else
	{
		return PPP_ERR_NO_MODEM;
	}
}

bool ppp_Disconnect()
{
	shutdown(m_PPPSocket,2);
	close(m_PPPSocket);
	netNiStop(m_PPPHandle);
	netNiClose(m_PPPHandle);
	return true;
}

int ppp_Send(void* Data,int Size)
{
	if (send(m_PPPSocket,Data,Size,0) == Size)
	{
		return COMM_ERR_SUCCESSFUL;
	}
	else
	{
		return COMM_ERR_SENDINGFAILED;
	}
}

int ppp_Receive(void* Data,int* Size)
{
	*Size = recv(m_PPPSocket,Data,*Size,0);
	return *Size == -1 ? COMM_ERR_RECEIVEERROR : COMM_ERR_SUCCESSFUL;
}

void ppp_ShowStarting(void) {
    ui_ShowDialing();
}

