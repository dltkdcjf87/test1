#include "sh_manager.h"
#include "sh_DWR.h"
#include "sh_DWA.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5

#ifndef _TEST_ONLY
extern "C"
{
extern bool g_bConnected;
extern bool g_bProcess;
}

#else
bool			g_bConnected = FALSE;
bool			g_bProcess = FALSE;
extern "C"
void logprintf(char nDebugLevel, char *fmt, ...)
{
//	if ( nDebugLevel<DEBUG_LEVEL3 ) return;

	va_list arg;
	int nIndex=0;
	long clock;
	struct tm* mydate;
	FILE* logFile = NULL;
	char strLogFile[128];
	struct timeval LogTime;

	va_start(arg, fmt);
	vprintf(fmt, arg);
	va_end(arg);
}
#endif

SH_MANAGER::SH_MANAGER()
{
}

SH_MANAGER::~SH_MANAGER()
{
}

void	SH_MANAGER::Init(char* strServerAddress, int nPort, bool bUseTCP)
{
	strcpy(m_strServerIP, strServerAddress);
	m_nPort = nPort;
	m_bUseTCP = bUseTCP;
	m_sockfd = 0;
#ifdef DWR_MODE
	pthread_create(&m_pthread, NULL, &SH_Thread, (void*)this);
//	pthread_detach(m_pthread);
#endif
}

void*	SH_Thread(void *arg)
{
	SH_MANAGER* ptrThread = (SH_MANAGER*)arg;
	ptrThread->thread();
}

int	SH_MANAGER::thread()
{
	unsigned char pBuffer[2048], strTemp[128], pHeader[20];
	unsigned int nLength;
	int nRtn, nRead, nCmd;
	struct timeval timeout;
	fd_set readfds;
	SH_DWR aDWR;
	SH_DWA aDWA;

	while(1)
	{
		if (!g_bConnected||::g_bProcess)
		{
			sleep(12);
			continue;
		}
		FD_ZERO(&readfds);
		FD_SET(m_sockfd, &readfds);
		timeout.tv_sec = 0;
		timeout.tv_usec = 50000;
		nRtn = select(m_sockfd+1, &readfds, NULL, NULL, &timeout);
		switch (nRtn)
		{
			case -1 : //error
			case 0  : //timeout
				continue;
			default :
				if (FD_ISSET(m_sockfd, &readfds))
				{
					if (::g_bProcess) continue;
					nRead = TCP_ReadDataDiameter(m_sockfd, (char*)pBuffer, 2048);
					if (nRead < 0) 
					{
						logprintf(DEBUG_ERROR, "HSS disconnected in Thread...\n");
						close(m_sockfd);
						g_bConnected = FALSE;
						break;
					}
					else
					{
						aDWR.CopyFromPacket(pBuffer, nRead);
						memcpy(&nCmd, &pBuffer[4], 4);
						nCmd = ntohl(nCmd) & 0x00FFFFFF;
						if (nCmd==DWR_CODE)
						{
							logprintf(DEBUG_LEVEL1, "DWR Received from HSS\n");
							aDWA.CopyFromPacket(pBuffer, 20);
							aDWA.Init();
							aDWA.SetResultCode(2001);
							memset(strTemp, 0x00, sizeof(strTemp));
							aDWR.GetOriginHost((char*)strTemp);
							aDWA.SetOriginHost((char*)strTemp);
							memset(strTemp, 0x00, sizeof(strTemp));
							aDWR.GetOriginRealm((char*)strTemp);
							aDWA.SetOriginRealm((char*)strTemp);
							memset(pBuffer, 0x00, sizeof(pBuffer));
							nLength = sizeof(pBuffer);
							aDWA.GetDataToSend(pBuffer, &nLength);
							TCP_WriteData(m_sockfd, (char*)pBuffer, nLength);
							logprintf(DEBUG_LEVEL1, "DWA Sent to HSS (len=%d)\n", nLength);
						}
					}
				}
				break;		
		}
	}
}

int	SH_MANAGER::Connect()
{
	if (m_bUseTCP)
		m_sockfd = TCP_MakeClient(m_strServerIP, m_nPort);
#ifdef	HSS_MODE
	else
		m_sockfd = SCTP_MakeClient(m_strServerIP, m_nPort);
#endif
	return m_sockfd;
}

void	SH_MANAGER::Disconnect()
{
	close(m_sockfd);
//	TCP_Close(m_sockfd);
}

int	SH_MANAGER::SendMessage(SH_MESSAGE* pData, char* pRecvData)
{
	unsigned char pBuffer[2048];
	unsigned int nLength;
	int nRtn, nRead, nCmd;
	struct timeval timeout;
	fd_set readfds;

//	while(::g_bProcess)
//	{
//		usleep(50000);
//	}

//	pData->ShowHex();
	memset(pBuffer, 0x00, sizeof(pBuffer));
	nLength = sizeof(pBuffer);
	nRtn = pData->GetDataToSend(pBuffer, &nLength);
	if (nRtn<0)
	{
		printf("buffer size too small...\n");
		return -1;
	}

	if(m_sockfd==0)
		return -2;

	::g_bProcess = TRUE;
	if(TCP_WriteData(m_sockfd, (char*)pBuffer, nLength)<0)
	{
		::g_bProcess = FALSE;
		return -3;
	}
#if 0
	if (m_bUseTCP)
		nSocket = TCP_ClientSendData((char*)m_strServerIP, m_nPort, nLength, (char*)pBuffer);
	else
		nSocket = SCTP_ClientSendData((char*)m_strServerIP, m_nPort, nLength, (char*)pBuffer);
	if (nSocket<0)
	{
		printf("Client Socket Error ip=%s, port=%d (%d)...\n", m_strServerIP, m_nPort, nSocket);
		return -2;
	}
#endif
	nRead = -5;
	timeout.tv_sec = 3;
	timeout.tv_usec = 0;
//	timeout.tv_usec = 50000;
	FD_ZERO(&readfds);
	FD_SET(m_sockfd, &readfds);
	logprintf(DEBUG_INFO, "HSS socket select begin...\n");
	nRtn = select(m_sockfd+1, &readfds, NULL, NULL, &timeout);
	logprintf(DEBUG_INFO, "HSS socket select end...(%d)\n", nRtn);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			logprintf(DEBUG_ERROR, "HSS read error (%d)...\n", nRtn);
		default :
//		case 1  :
			if (FD_ISSET(m_sockfd, &readfds))
			{
				memset(pBuffer, 0x00, sizeof(pBuffer));
				nRead = TCP_ReadDataDiameter(m_sockfd, (char*)pBuffer, 2048);
				if (nRead < 0) 
				{
					logprintf(DEBUG_ERROR, "HSS disconnected in SendMessage...\n");
//					printf("Receive error (%d, errno=%d)...\n", nRead, errno);
					close(m_sockfd);
					g_bConnected = FALSE;
					nRead = -4;
				}
				else
				{
					memcpy(&nCmd, &pBuffer[4], 4);
					nCmd = ntohl(nCmd) & 0x00FFFFFF;
					if (nCmd==DWR_CODE)
					{
						memset(pBuffer, 0x00, sizeof(pBuffer));
						nRead = TCP_ReadDataDiameter(m_sockfd, (char*)pBuffer, 2048);
						if (nRead < 0) 
						{
							logprintf(DEBUG_ERROR, "HSS disconnected in SendMessage...\n");
//							printf("Receive error (%d, errno=%d)...\n", nRead, errno);
							close(m_sockfd);
							g_bConnected = FALSE;
							nRead = -4;
						}
						else
						{
							memcpy(pRecvData, pBuffer, nRead);		
						}
					}
					printf("Received data (%d)...\n", nRead);
					memcpy(pRecvData, pBuffer, nRead);		
					pData->CopyFromPacket(pBuffer, nRead);
					pData->ShowHex();
				}
			}
			break;		
//		default :
//			logprintf(DEBUG_ERROR, "HSS other error (%d)...\n", nRtn);
//			break;
	}
	::g_bProcess = FALSE;
	return nRead;
}

#if	_TEST_ONLY
#endif

