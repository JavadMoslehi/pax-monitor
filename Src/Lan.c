
#include "../Inc/Common.h"



netNi_t m_NetHandle;
int m_LanSocket;

int pv_LanConnectSocket(void)
{
	int res;
	struct sockaddr_in sockaddr;
	memset(&sockaddr,NULL,sizeof(sockaddr));
	sockaddr.sin_family = AF_INET;
	sockaddr.sin_len = sizeof(sockaddr);
	sockaddr.sin_port = htons(m_MerchantInfo.HostPort);
	inet_aton(m_MerchantInfo.szHostIP,&sockaddr.sin_addr);
	m_LanSocket = socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
	res = connect(m_LanSocket,(struct sockaddr*)&sockaddr,sizeof(struct sockaddr_in));
	if (res == -1)
	{
		switch(socketerror())
		{
		case NET_ECONNREFUSED:
			return LAN_ERR_CONNECTION_REFUSED;
		case NET_EHOSTDOWN:
			return LAN_ERR_HOST_DOWN;
		case NET_EHOSTUNREACH:
			return LAN_ERR_HOST_UNREACHABLE;
		case NET_ETIMEDOUT:
			return LAN_ERR_TIMEOUT;
		default:
			return LAN_ERR_CANNOT_CONNECT;
		}
	}
	else
	{
		return COMM_ERR_SUCCESSFUL;
	}
}

int pv_FindLanChannelIndex(void)
{
	int i;
	int nChannelIndex = -1;
	netChannelList_t pChannelList[NET_CHANNEL_MAX];
	netCfgIdentify(NET_CHANNEL_LIST,NET_CHANNEL_LIST_SIZE,pChannelList);
	for (i = 0; pChannelList[i].name[0] != '\0'; ++i)
	{
		if (pChannelList[i].type == NET_ETHERNET)
		{
			nChannelIndex = i;
			break;
		}
	}
	return nChannelIndex;
}

void pv_SetLanConfig(netNiConfig_t* pConfig)
{
	memset(pConfig,NULL,sizeof(netNiConfig_t));
	pConfig->eth.fields = NI_ETH_F_CHANNEL | NI_ETH_F_LOCALIPADDRESS;
	pConfig->eth.localIpAddress = inet_addr(m_MerchantInfo.szLocalIP);
	pConfig->eth.broadcastIpAddress =inet_addr(m_MerchantInfo.szBroadcastIpAddress);
	pConfig->eth.subNetworkMask = inet_addr(m_MerchantInfo.szSubNetworkMask);
}

int lan_Connect()
{
	int nChannelIndex = pv_FindLanChannelIndex();
	if (nChannelIndex == -1)
	{
		return LAN_ERR_NO_CHANNEL;
	}
	else
	{
		netNiConfig_t netConfig;
		int ret = netNiOpen(NET_NI_ETH,&m_NetHandle);
		if (ret == RET_OK)
		{
			pv_SetLanConfig(&netConfig);
			netConfig.eth.channel = nChannelIndex;
			ret = netNiConfigSet(m_NetHandle,NET_NI_LEVEL_1,&netConfig);
			if (ret == RET_OK)
			{
				ret = netNiStart(m_NetHandle,0);
				if (ret == RET_OK)
				{
					return pv_LanConnectSocket();
				}
				else
				{
					return LAN_ERR_CANNOT_START;
				}
			}
			else
			{
				return LAN_ERR_CANNOT_CONFIGURE;
			}
		}
		else
		{
			return LAN_ERR_NO_ETHERNET;
		}
	}
}

bool lan_Disconnect()
{
	shutdown(m_LanSocket,2);
	close(m_LanSocket);
	netNiStop(m_NetHandle);
	netNiClose(m_NetHandle);
	return true;
}

int lan_Send(void* Data,int Size)
{
	if (send(m_LanSocket,Data,Size,0) == Size)
	{
		return COMM_ERR_SUCCESSFUL;
	}
	else
	{
		return COMM_ERR_SENDINGFAILED;
	}
}

int lan_Receive(void* Data,int* Size)
{
	*Size = recv(m_LanSocket,Data,*Size,0);
	return *Size == -1 ? COMM_ERR_RECEIVEERROR : COMM_ERR_SUCCESSFUL;
}

void lan_ShowStarting(void)
{
    ui_ShowConnecting();
}
