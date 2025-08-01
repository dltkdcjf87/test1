#include "wl_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5

#ifndef _TEST_ONLY
extern "C"
{
extern unsigned char	g_nSelfId;
void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, char *fmt, ...);
extern void    localSleep(int nSec, int nMSec);
}
#else
unsigned char           g_nSelfId=0;
unsigned int           g_nSend=0;
unsigned int           g_nRecvOK=0;
unsigned int           g_nRecvFail=0;

extern "C"
xbus_t	msendsig(unsigned short length, unsigned char to_id, 
					unsigned short msg_id, unsigned char *msg_ptr)
{
}

extern "C"
void    localSleep(int nSecond, int nMilliSecond)
{
        struct  timespec        timeout;
        struct  timeval         now;
        pthread_mutex_t         mut;
        pthread_cond_t          con;

        pthread_mutex_init(&mut, NULL);
        pthread_cond_init(&con, NULL);

	gettimeofday(&now, 0);
	timeout.tv_nsec = (now.tv_usec*1000 + nMilliSecond*1000000)%1000000000;
	timeout.tv_sec  = now.tv_sec + nSecond + (int)((now.tv_usec*1000 + nMilliSecond*1000000)/1000000000);

        pthread_mutex_lock(&mut);
        pthread_cond_timedwait(&con, &mut, &timeout);
        pthread_mutex_unlock(&mut);

        pthread_mutex_destroy(&mut);
        pthread_cond_destroy(&con);
}
#endif

#define NONE_SOCKET -1

bool	doReset = false;
bool	m_bReady = false;
int	m_sockfd;

void*    wl_dispatch_thread(void* arg)
{
	WL_MANAGER* ptrManager = (WL_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}

void*    wl_select_thread(void* arg)
{
	WL_MANAGER* ptrManager = (WL_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void*    wl_timer_thread(void* arg)
{
	WL_MANAGER* ptrManager = (WL_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}

WL_MANAGER::WL_MANAGER()
{
	m_pMsg = NULL;
	m_lastAliveTime = 0;
	m_nAliveCount = 0;
	m_nMsgId = 0;
	m_Timer = 0;

	m_bReady = false;
	doReset = false;
	m_nCurrentReq = WL_NONE_MSG;
}

WL_MANAGER::~WL_MANAGER()
{
}

int WL_MANAGER::InitSocket()
{
	int nSocket = 100;
	WL_MSG *newMsg;
	struct timeval tv;
	ALARM_MSG wlgwAlarm;;

	logprintf(DEBUG_LEVEL3, "Connecting to WLGW Server(%s:%d)...\n", m_strServer, m_nPort);
	m_Timer = time(NULL)+m_nConnectTimer;
//	nSocket = TCP_MakeClient(m_strServer, m_nPort);
	nSocket = TCP_MakeClientEx(m_strServer, m_nPort, 3);
	if (nSocket<0)
	{
		//
		logprintf(DEBUG_ERROR, "WLGW Server - connect fail... (result=%d, err=%d)\n", nSocket, errno);
		m_nCurrentReq = WL_NONE_MSG;
		 m_lastAliveTime = time(NULL);
		//Send alarm - WLGW disconnect
		memset(&wlgwAlarm, 0x00, sizeof(wlgwAlarm));
		wlgwAlarm.hdr.Len = sizeof(wlgwAlarm);
		wlgwAlarm.hdr.MsgID = MSG_ID_ALM;
		wlgwAlarm.hdr.CmdNo = WLGW_DISCONNECT_ALARM;
		wlgwAlarm.hdr.From = DGM_A+g_nSelfId*16;
		wlgwAlarm.hdr.Time = time(NULL);
		wlgwAlarm.hdr.To = MGM;
		wlgwAlarm.hdr.Type = MMC_TYPE_END;
		wlgwAlarm.location = DGM_A+g_nSelfId*16;
		wlgwAlarm.alarmId = WLGW_DISCONNECT_ALARM;
		wlgwAlarm.type = ALARM_ON;
		wlgwAlarm.alarmFlag = ALARM_ON;
		wlgwAlarm.extend[0] = 2;
		sprintf(wlgwAlarm.comment, "WLGW connection : DOWN");
		logprintf(DEBUG_LEVEL1, "--------------- ALARM ON : DISCONNECTED \n");
#ifndef _TEST_ONLY
		msendsig(sizeof(wlgwAlarm), MGM, MSG_ID_ALM, (BYTE*)&wlgwAlarm);
#endif
		return -1;
	}
	else
	{
		//Event set
		m_nAliveCount = 0;
		logprintf(DEBUG_LEVEL3, "WLGW Server successfully connected...(sockfd=%d)\n", nSocket);
		m_SocketMutex.unlock();
		newMsg = new WL_MSG;
		newMsg->nType = WL_LOGIN_MSG;
		newMsg->bsid[0] = '\0';
		newMsg->mdn[0] = '\0';
		newMsg->calltype[0] = '\0';
		m_QueueLock.lock();
		m_MsgQueue.push((int)newMsg);
		m_QueueLock.unlock();
		m_sockfd = nSocket;
		m_Timer = 0;
	}
	return 0;
}

void WL_MANAGER::Init(char* serverAddr, int nPort, char* userid, char* passwd, 
		int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "WLGW_MANAGER::Init() begin...\n");
	m_SelectEvent.setMutex(&m_SelectMutex);
	strcpy(m_strServer, serverAddr);
	strcpy(m_strUserId, userid);
	strcpy(m_strPasswd, passwd);
	m_nPort = nPort;
	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
	m_nResTimer1 = nResTimer1;
	m_nResTimer2 = nResTimer2;
	m_sockfd = NONE_SOCKET;
	pthread_create(&m_TimerThread, NULL, &wl_timer_thread, (void*)this);
	pthread_create(&m_DispatchThread, NULL, &wl_dispatch_thread, (void*)this);
	pthread_create(&m_SelectThread, NULL, &wl_select_thread, (void*)this);
	InitSocket();
	logprintf(DEBUG_LEVEL1, "WLGW_MANAGER::Init() end...(AliveTimer=%d, AliveLimit=%d, ConnectTimer=%d, resTimer1=%d, resTimer2=%d)\n",
			m_nAliveTimer, m_nAliveLimit, m_nConnectTimer, m_nResTimer1, m_nResTimer2);
}

int WL_MANAGER::SendMessage(char* hdr, char* bsid, char* mdn, char* calltype)
{
	WL_MSG *newMsg;
	SAM_HEAD *pHdr = (SAM_HEAD*)hdr;
	logprintf(DEBUG_LEVEL1, "WLGW_MANAGER::SendMessage() begin...\n");
	if (!m_bReady)
	{
		logprintf(DEBUG_LEVEL1, "SendMessage() exit because WL_Manager not ready...\n");
		return -1;
	}

	newMsg = new WL_MSG;
	newMsg->nType = WL_QUERY_MSG;
	memset(newMsg->bsid, 0x00, sizeof(newMsg->bsid));
	memset(newMsg->mdn, 0x00, sizeof(newMsg->mdn));
	memset(newMsg->calltype, 0x00, sizeof(newMsg->calltype));
	newMsg->board = pHdr->board;
	newMsg->channel = pHdr->channel;
	newMsg->callid = pHdr->callid;
	strncpy(newMsg->bsid, bsid, sizeof(newMsg->bsid)-1);
	strncpy(newMsg->mdn, mdn, sizeof(newMsg->mdn)-1);
	strncpy(newMsg->calltype, calltype, sizeof(newMsg->calltype)-1);
	m_QueueLock.lock();
	m_MsgQueue.push((int)newMsg);
	m_QueueLock.unlock();

	logprintf(DEBUG_LEVEL1, "WLGW_MANAGER::SendMessage() end...(board=%d, channel=%d, bsid=%s, mdn=%s, calltype=%s\n", 
		newMsg->board, newMsg->channel, bsid, mdn, calltype);
	return 0;
}

int WL_MANAGER::Dispatch_Thread()
{
	bool bEmpty;
	time_t aTime;

	logprintf(DEBUG_LEVEL1, "WLGW_Manager::Dispatch_Thread started...\n");
	while(true)
	{
		if (m_sockfd==NONE_SOCKET)
		{
			sleep(1);
			continue;
		}
//		logprintf(DEBUG_LEVEL1, "Queue dispatching working... currentType=%d\n", m_nCurrentReq);
		m_SocketMutex.lock();
		m_SocketMutex.unlock();
		m_QueueLock.lock();
		bEmpty = m_MsgQueue.empty();
		m_QueueLock.unlock();
		if (!bEmpty)
		{
			m_QueueLock.lock();
			m_pMsg = (WL_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			m_QueueLock.unlock();
			if (m_bReady&&m_pMsg->nType==WL_LOGIN_MSG)
				continue;
			m_SocketMutex.lock();
			m_nCurrentReq = m_pMsg->nType;
			m_lastAliveTime = time(NULL);
#if 0
			if (m_MsgQueue.size()%100==0)
				logprintf("[%u] Queue dispatching (rest=%d)...\n", m_lastAliveTime, m_MsgQueue.size());
#endif
			SendMsg();
		}
		else
		{
			aTime = time(NULL);
//			logprintf(DEBUG_LEVEL1, "Queue dispatching ready=%d , alive time=%d...\n", m_bReady, aTime);
			if (m_bReady&&(m_lastAliveTime + m_nAliveTimer < aTime))
			{
				m_SocketMutex.lock();
				m_lastAliveTime = aTime;
				m_nCurrentReq = WL_ALIVE_MSG;
				SendMsg();
			}
			else
			{
				localSleep(0, 100);
			}
		}
	}
}

int WL_MANAGER::Select_Thread()
{
        int nLoop, ret, nMaxFd, nLen, xLoop;
	fd_set readfds; 
	struct timeval timeout;
	char buffer[4];
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::Select_Thread started...\n");
	while(true)
	{
		m_SelectEvent.wait();
		if (m_sockfd==NONE_SOCKET)
		{
			sleep(1);
			continue;
		}
		FD_ZERO(&readfds);
		FD_SET(m_sockfd, &readfds);
		if (m_nCurrentReq==WL_LOGIN_MSG)
			timeout.tv_sec = m_nResTimer1;
		else
			timeout.tv_sec = m_nResTimer2;
		timeout.tv_usec= 0;
//		logprintf(DEBUG_LEVEL1, "WLGW_Manager select working...\n");
		ret = select(m_sockfd+1, &readfds, NULL, NULL, &timeout);
		switch(ret)
		{
			case -1:
				//select error
//				logprintf(DEBUG_LEVEL1, "WLGW_Manager select error(%d)...\n", errno);
				nLen = recv(m_sockfd, buffer, 2, 0);
				if (nLen<0)
				{
					ResetConnection();
				}
				break;
			case 0:
				//time-out
//				logprintf(DEBUG_LEVEL1, "WLGW_Manager select timeout...\n");
				Event_Dispatch(TIMER_EVENT);
				break;
			default:
				if (FD_ISSET(m_sockfd, &readfds))
				{
//					logprintf(DEBUG_LEVEL1, "WLGW_Manager select data...\n");
					Event_Dispatch(SOCKET_EVENT);
				}
				break;

		}
	}
}

int WL_MANAGER::Timer_Thread()
{
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::Timer_Thread started...\n");
	struct  timespec        timeout;
        struct  timeval         now;
        pthread_mutex_t         mut;
        pthread_cond_t          con;

	pthread_mutex_init(&mut, NULL);
	pthread_cond_init(&con, NULL);
	while(true)
	{
		gettimeofday(&now, 0);
		timeout.tv_sec  = now.tv_sec+1;
		timeout.tv_nsec = now.tv_usec*1000;

		pthread_mutex_lock(&mut);
		pthread_cond_timedwait(&con, &mut, &timeout);
		pthread_mutex_unlock(&mut);

		logprintf(DEBUG_LEVEL1, "WLGW_Manager::Timer_Thread working...last=%d, now=%d\n", m_lastAliveTime, now.tv_sec);
		//CONNECT Timeout
		if (m_Timer>0 && m_Timer < now.tv_sec+1)
		{
			logprintf(DEBUG_LEVEL1, "WLGW_Manager::Timer_Thread connect timeout...\n");
			m_Timer = 0;
			Event_Dispatch(TIMER_EVENT);
		}
#if 1
		//PING-PONG Timeout
		else if (m_lastAliveTime>0 && m_lastAliveTime < now.tv_sec-m_nAliveTimer*m_nAliveLimit)
		{
			logprintf(DEBUG_LEVEL1, "WLGW_Manager::Timer_Thread alive timeout...\n");
			m_Timer = 0;
			m_SelectMutex.unlock();
			m_nCurrentReq = WL_NONE_MSG;
			Event_Dispatch(TIMER_EVENT);
		}
#endif
	}
	pthread_mutex_destroy(&mut);
	pthread_cond_destroy(&con);
}

int WL_MANAGER::GetStatusCode(char* recvBuffer)
{
	char *ptrSTX, *ptrETX, pBuffer[16];
	ptrSTX = strstr(recvBuffer, STR_STATUSCODE_BEGIN);
	ptrETX = strstr(recvBuffer, STR_STATUSCODE_END);
	if (ptrSTX&&ptrETX&&(ptrETX-ptrSTX-STATUSCODE_LENGTH)<sizeof(pBuffer))
	{
		memcpy(pBuffer, ptrSTX+STATUSCODE_LENGTH, ptrETX-ptrSTX-STATUSCODE_LENGTH);
		pBuffer[ptrETX-ptrSTX-STATUSCODE_LENGTH] = '\0';
		return atoi(pBuffer);
	}
	return -1;
}

int WL_MANAGER::GetDongCode(char* recvBuffer, char* dongCode)
{
	char *ptrSTX, *ptrETX, pBuffer[16];
	ptrSTX = strstr(recvBuffer, STR_DONGCODE_BEGIN);
	ptrETX = strstr(recvBuffer, STR_DONGCODE_END);
	if (ptrSTX&&ptrETX&&(ptrETX-ptrSTX-DONGCODE_LENGTH)<sizeof(pBuffer))
	{
		memcpy(pBuffer, ptrSTX+DONGCODE_LENGTH, ptrETX-ptrSTX-DONGCODE_LENGTH);
		pBuffer[ptrETX-ptrSTX-DONGCODE_LENGTH] = '\0';
		strcpy(dongCode, pBuffer);
		return 0;
	}
	return -1;
}

void WL_MANAGER::makesendtime(char* strData)
{
        long clock;
        struct tm* mydate;

        time(&clock);
        mydate = localtime(&clock);

        sprintf(strData, "%4d-%02d-%02d %02d:%02d:%0.2d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday,
                        mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
}

int WL_MANAGER::SendMsg()
{
	struct timeval tv;
	WL_MSG_HEADER pktHDR;
	int nSendLength;
	char sendBuffer[512], sendTime[32];
	
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::SendMsg begin (CurrentReq=%d)...\n", m_nCurrentReq);
	if (m_sockfd==NONE_SOCKET)
	{
		logprintf(DEBUG_LEVEL1, "WLGW_Manager::SendMsg exit (socket not ready)...\n");
		return -1;
	}

	sprintf((char*)(pktHDR.signature), "\xF0\xFA\xFB\xFC");
	memset(sendTime, 0x00, sizeof(sendTime));
	makesendtime(sendTime);
	switch(m_nCurrentReq)
	{
		case WL_LOGIN_MSG:
                        nSendLength = sprintf(sendBuffer+sizeof(WL_MSG_HEADER), LOGIN_MSG_FORMAT, m_strUserId, m_strPasswd );
                        pktHDR.length =  htonl(nSendLength+sizeof(WL_MSG_HEADER));
                        memcpy(sendBuffer, (char*)&pktHDR, sizeof(WL_MSG_HEADER));
			send(m_sockfd, &sendBuffer, sizeof(WL_MSG_HEADER)+nSendLength, 0);
			logprintf(DEBUG_LEVEL2, "WLGW_Manager::SendMsg() type=LOGIN(%d) length=%d\n", m_nMsgId,  sizeof(WL_MSG_HEADER)+nSendLength);
			logprintf(DEBUG_LEVEL1, "%s\n", sendBuffer+sizeof(WL_MSG_HEADER));
			break;
		case WL_ALIVE_MSG:
			m_nAliveCount++;
                        nSendLength = sprintf(sendBuffer+sizeof(WL_MSG_HEADER), KEEPALIVE_MSG_FORMAT, sendTime );
                        pktHDR.length =  htonl(nSendLength+sizeof(WL_MSG_HEADER));
                        memcpy(sendBuffer, (char*)&pktHDR, sizeof(WL_MSG_HEADER));
			send(m_sockfd, &sendBuffer, sizeof(WL_MSG_HEADER)+nSendLength, 0);
			logprintf(DEBUG_LEVEL2, "WLGW_Manager::SendMsg() type=ALIVE(%d) time=%s\n", m_nMsgId, sendTime);
			break;
		case WL_QUERY_MSG:
                        nSendLength = sprintf(sendBuffer+sizeof(WL_MSG_HEADER), QUERY_MSG_FORMAT, m_pMsg->bsid, m_pMsg->mdn, m_pMsg->calltype );
                        pktHDR.length =  htonl(nSendLength+sizeof(WL_MSG_HEADER));
                        memcpy(sendBuffer, (char*)&pktHDR, sizeof(WL_MSG_HEADER));
			send(m_sockfd, &sendBuffer, sizeof(WL_MSG_HEADER)+nSendLength, 0);
			logprintf(DEBUG_LEVEL2, "WLGW_Manager::SendMsg() type=QUERY(%d), bsid=%s, mdn=%s, calltype=%s\n", m_nMsgId, m_pMsg->bsid, m_pMsg->mdn, m_pMsg->calltype);
			g_nSend++;
			break;
		case WL_LOGOUT_MSG:
                        nSendLength = sprintf(sendBuffer+sizeof(WL_MSG_HEADER), LOGOUT_MSG_FORMAT, m_strUserId, m_strPasswd );
                        pktHDR.length =  htonl(nSendLength+sizeof(WL_MSG_HEADER));
                        memcpy(sendBuffer, (char*)&pktHDR, sizeof(WL_MSG_HEADER));
			send(m_sockfd, &sendBuffer, sizeof(WL_MSG_HEADER)+nSendLength, 0);
			logprintf(DEBUG_LEVEL2, "WLGW_Manager::SendMsg() type=LOGOUT(%d) length=%d\n", m_nMsgId,  sizeof(WL_MSG_HEADER)+nSendLength);
			logprintf(DEBUG_LEVEL1, "%s\n", sendBuffer+sizeof(WL_MSG_HEADER));
			break;
	};
	m_SelectMutex.lock();
	m_SelectEvent.signal();
	m_SelectMutex.unlock();
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::SendMsg end...\n");
	return 0;
}

int WL_MANAGER::Event_Dispatch(short event)
{
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::Event_Dispatch begin (event=%s)...\n", event==SOCKET_EVENT ? "SOCKET" : "TIMER");
	switch(event)
	{
		case SOCKET_EVENT:
			if ( RecvAck()<0 )
				ResetConnection();
			m_SocketMutex.unlock();
			break;
		case TIMER_EVENT:
			switch(m_nCurrentReq)
			{
				case WL_LOGIN_MSG:
					ResetConnection();
					break;
				case WL_ALIVE_MSG:
					if (m_nAliveCount>=m_nAliveLimit)
						ResetConnection();
					else
					{
						SendAlive();
					}
					break;
				case WL_QUERY_MSG:
					SendAlive();
					break;
				case WL_LOGOUT_MSG:
				case WL_NONE_MSG:
					ResetConnection();
					return 0;
			};
			m_SocketMutex.unlock();
			break;
	};
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::Event_Dispatch end...\n");
}

int WL_MANAGER::RecvAck()
{
	int nBoard = -1, nChannel = -1;
	unsigned int callid;
	int nLen, nread, nLeft, nStatus;
	SAM_HEAD newHEAD;
	char RecvBuffer[1024], SendBuffer[1024], dongCode[16];
	char *ptr = &RecvBuffer[0];
	WL_MSG_HEADER *pHDR = (WL_MSG_HEADER*)&RecvBuffer[0];
	ALARM_MSG wlgwAlarm;

	logprintf(DEBUG_LEVEL1, "WLGW_Manager::RecvAck begin...\n");
	memset(RecvBuffer, 0x00, sizeof(RecvBuffer));
	if ((nread=recv(m_sockfd, RecvBuffer, sizeof(WL_MSG_HEADER), 0))<=0)
	{
		logprintf(DEBUG_LEVEL1, "WLGW_Manager::RecvAck error (%d) case#1...#%d\n", nread, __LINE__);
		ResetConnection();
		return -1;
		//
	}
	nLen = nread;
	nLeft = ntohl(pHDR->length)-sizeof(WL_MSG_HEADER);
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::RecvAck step#1... nLen=%d, nLeft=%d\n", nLen, nLeft);
	ptr += nread;
	while(nLeft > 0)
       	{
		if((nread = recv(m_sockfd, ptr, nLeft, 0)) < 0)
		{
			if(errno == EINTR)  { nread = 0; }
			else 
			{ 
				logprintf(DEBUG_LEVEL1, "WLGW_Manager::RecvAck error case#2...#%d nLeft=%d, errno=%d\n", __LINE__, nLeft, errno);
				ResetConnection();
				return(-2); 
			}
		}
		else if(nread == 0)
		{
			break;
		}

		nLeft -= nread;
		ptr   += nread;
	}
	if (m_pMsg)
	{
		nBoard = m_pMsg->board;
		nChannel = m_pMsg->channel;
		callid = m_pMsg->callid;
		delete m_pMsg;
		m_pMsg = NULL;
	}
#if 1
	switch(m_nCurrentReq)
	{
		case WL_LOGIN_MSG:
			nStatus = GetStatusCode(RecvBuffer+sizeof(WL_MSG_HEADER));
			logprintf(DEBUG_LEVEL2, "WLGW_Manager::Recv data(%d) type=LOGIN_RESPONSE status=%d\n", nLen, nStatus);
			logprintf(DEBUG_LEVEL1, "%s\n", RecvBuffer+sizeof(WL_MSG_HEADER));
			if (nStatus==200)
			{
				m_bReady = true;
				//Send alarm - WLGW connected
				memset(&wlgwAlarm, 0x00, sizeof(wlgwAlarm));
				wlgwAlarm.hdr.Len = sizeof(wlgwAlarm);
				wlgwAlarm.hdr.MsgID = MSG_ID_ALM;
				wlgwAlarm.hdr.CmdNo = WLGW_DISCONNECT_ALARM;
				wlgwAlarm.hdr.From = DGM_A+g_nSelfId*16;
				wlgwAlarm.hdr.Time = time(NULL);
				wlgwAlarm.hdr.To = MGM;
				wlgwAlarm.hdr.Type = MMC_TYPE_END;
				wlgwAlarm.location = DGM_A+g_nSelfId*16;
				wlgwAlarm.alarmId = WLGW_DISCONNECT_ALARM;
				wlgwAlarm.type = ALARM_OFF;
				wlgwAlarm.alarmFlag = ALARM_OFF;
				wlgwAlarm.extend[0] = 0;
				sprintf(wlgwAlarm.comment, "WLGW connection : UP");
#ifndef _TEST_ONLY
				msendsig(sizeof(wlgwAlarm), MGM, MSG_ID_ALM, (BYTE*)&wlgwAlarm);
#endif
				logprintf(DEBUG_LEVEL1, "--------------- ALARM OFF : CONNECTED \n");
				m_bReady = true;
			}
			else
			{
				ResetConnection();
				return -2;
			}
			break;
		case WL_ALIVE_MSG:
			m_nAliveCount--;
			logprintf(DEBUG_LEVEL2, "WLGW_Manager::Recv data(%d) type=ALIVE_ACK, AliveCount=%d\n", nLen, m_nAliveCount);
			logprintf(DEBUG_LEVEL1, "%s\n", RecvBuffer+sizeof(WL_MSG_HEADER));
			break;
		case WL_QUERY_MSG:
			nStatus = GetStatusCode(RecvBuffer+sizeof(WL_MSG_HEADER));
			logprintf(DEBUG_LEVEL2, "WLGW_Manager::Recv data(%d) type=QUERY_RESPONSE, Status=%d\n", nLen, nStatus);
			logprintf(DEBUG_LEVEL1, "%s\n", RecvBuffer+sizeof(WL_MSG_HEADER));
#if 1
			if (nBoard>=0&&nChannel>=0)
			{
				newHEAD.id = EVENT_EXT_CALL;
				newHEAD.board = nBoard;
				newHEAD.channel = nChannel;
				newHEAD.callid = callid;
				memcpy(&SendBuffer, &newHEAD, sizeof(SAM_HEAD));
				nread = sizeof(SAM_HEAD);
				if (nStatus!=200)
				{
					nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nStatus, PARAM_ETX);
					sprintf(dongCode, "0000");
					g_nRecvFail++;
				}
				else
				{
					nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 200, PARAM_ETX);
					if (GetDongCode(RecvBuffer+sizeof(WL_MSG_HEADER), dongCode)<0)
					{
						sprintf(dongCode, "0000");
					}
					g_nRecvOK++;
					
				}
				nread += sprintf(SendBuffer+nread, EVENT_STRPARAM_FORMAT, "result.dong", PARAM_STX, dongCode, PARAM_ETX);
#ifndef _TEST_ONLY
				msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif
				logprintf(DEBUG_LEVEL2, "WLGW_Manager::Recv data(%d) type=QUERY_RESPONSE, SendToSRM board=%d, channel=%d, dongCode=%s, result=%d\n", nLen, nBoard, nChannel, dongCode, nStatus);
			}
#endif
			break;
		case WL_LOGOUT_MSG:
			logprintf(DEBUG_LEVEL2, "WLGW_Manager::Recv data(%d) type=LOGOUT_ACK\n", nLen);
			break;
	};
#endif
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::RecvAck end...\n");
	return 0;
}

int WL_MANAGER::ResetConnection()
{
	struct timeval tv;
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::ResetConnection begin...\n");
	if (doReset==false)
		doReset = true;	
	else
	{
		logprintf(DEBUG_LEVEL1, "WLGW_Manager::ResetConnection ignored...\n");
		return 0;
	}
	nread = m_sockfd;
	m_sockfd = NONE_SOCKET;
	close(nread);
	if (m_pMsg)
	{
		delete m_pMsg;
		m_pMsg = NULL;
	}
	m_bReady = false;

		m_QueueLock.lock();
		logprintf(DEBUG_LEVEL1, "WLGW_Manager::ResetConnection Clear Queue (%d)...\n", m_MsgQueue.size());
		while (!m_MsgQueue.empty())
		{
			logprintf(DEBUG_LEVEL1, "WLGW_Manager::ResetConnection continue...\n");
			m_pMsg = (WL_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			if (!m_pMsg) continue;
			if (m_pMsg->nType != WL_QUERY_MSG)
				continue;
			nBoard = m_pMsg->board;
			nChannel = m_pMsg->channel;
			logprintf(DEBUG_LEVEL1, "WLGW_Manager::ResetConnection data board=%c channel=%d...\n", nBoard, nChannel);
			callid = m_pMsg->callid;
			delete m_pMsg;
			m_pMsg = NULL;
			newHEAD.id = EVENT_EXT_CALL;
			newHEAD.board = nBoard;
			newHEAD.channel = nChannel;
			newHEAD.callid = callid;
			memcpy(&SendBuffer, &newHEAD, sizeof(SAM_HEAD));
			nread = sizeof(SAM_HEAD);
			nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
#ifndef _TEST_ONLY
			msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif
		}
		m_QueueLock.unlock();
	
	sleep(m_nResTimer1);
	InitSocket();
	doReset = false;	
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::ResetConnection end... m_sockfd = %d\n", m_sockfd);
	return 0;
}

int WL_MANAGER::RecvFail()
{	
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::RecvFail begin...\n");
	if (m_pMsg)
	{
		nBoard = m_pMsg->board;
		nChannel = m_pMsg->channel;
		callid = m_pMsg->callid;
		delete m_pMsg;
		m_pMsg = NULL;
		newHEAD.id = EVENT_EXT_CALL;
		newHEAD.board = nBoard;
		newHEAD.channel = nChannel;
		newHEAD.callid = callid;
		memcpy(&SendBuffer, &newHEAD, sizeof(SAM_HEAD));
		nread = sizeof(SAM_HEAD);
		nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
#ifndef _TEST_ONLY
		msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif
	}
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::RecvFail end...\n");
	return 0;
}

int WL_MANAGER::SendAlive()
{
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::SendAlive end...\n");
	m_lastAliveTime = time(NULL);
	m_nCurrentReq = WL_ALIVE_MSG;
	SendMsg();
	logprintf(DEBUG_LEVEL1, "WLGW_Manager::SendAlive end...\n");
	return 0;
}

#ifdef _TEST_ONLY

void WL_MANAGER::logprintf(char nDebugLevel, char *fmt, ...)
{
//	if ( nDebugLevel<DEBUG_LEVEL3 ) return;

	va_list arg;
	int nIndex=0;
	long clock;
	struct tm* mydate;
	FILE* logFile = NULL;
	char strLogFile[128];
	struct timeval LogTime;

#if 0
	time(&clock);
	mydate = localtime(&clock);
	gettimeofday( &LogTime, NULL );
	sprintf(strLogFile, DGM_LOGFILE_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday);

	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
		logFile = fopen(strLogFile, "a+");
	if (logFile==NULL) return;

	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
	{
		if (g_bDEBUG_ANSIMODE)
			nIndex = fprintf(logFile, "s[=10F[=2F%02d:%02d:%02d[=6F.%06d[=10F][%s] [0mu", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, (int)LogTime.tv_usec, DEBUG_LEVEL_STRING[nDebugLevel]);
		else
			nIndex = fprintf(logFile, "[%02d:%02d:%02d.%06d][%s] ", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, (int)LogTime.tv_usec, DEBUG_LEVEL_STRING[nDebugLevel]);
	}

#endif
	va_start(arg, fmt);
//	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_DISPLAY)
		vprintf(fmt, arg);
#if 0
	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
	{
		vfprintf(logFile, fmt, arg);
		fclose(logFile);
	}
#endif
	va_end(arg);
}

int main(int argc, char* argv[])
{
        signal(SIGHUP,  SIG_IGN);
        signal(SIGPIPE, SIG_IGN);
        signal(SIGALRM, SIG_IGN);

	WL_MANAGER aManager;
	char temp[32];
	long start, end;
	int nLoop, xLoop, nMax = 100;
	SAM_HEAD aHdr;

	if (argc==2) nMax = atoi(argv[1]);

//	aManager.Init("125.159.10.43", 37750, "AUTH_ID", "AUTH_PW", 30, 3, 5, 3, 3);
	aManager.Init("222.106.149.38", 9409, "user", "pass", 30, 3, 5, 3, 3);
#if 1

	
	aHdr.board = 0;
	aHdr.channel = 1234;
	aHdr.id = 1000+nLoop;
	aHdr.callid = 2000+nLoop;
	sleep(2);
	aManager.SendMessage((char*)&aHdr, "010203410341", "0102311234", "119");
	sleep(2);
return -1;
	aManager.SendMessage((char*)&aHdr, "010203410340", "0102311234", "119");
	sleep(2);
	aManager.SendMessage((char*)&aHdr, "010203410041", "0102311234", "119");
	sleep(2);
	aManager.SendMessage((char*)&aHdr, "010203410040", "0102311234", "119");
	sleep(2);
	if (nMax==0) exit(0);
#endif
	
	sleep(5);
	xLoop=0;
	while(true)
	{
#if 0
		for(nLoop=0;nLoop<nMax;nLoop++)
		{
			start = time(NULL);
			aHdr.board = xLoop%4;
			aHdr.channel =  nLoop;
			aHdr.id = 1000+nLoop;
			aHdr.callid = 2000+nLoop;
			if (aHdr.board==0)
				aManager.SendMessage((char*)&aHdr, "010203410341", "0102311234", "119");
			else if (aHdr.board==1)
				aManager.SendMessage((char*)&aHdr, "010203410340", "0102311234", "119");
			else if (aHdr.board==2)
				aManager.SendMessage((char*)&aHdr, "010203410041", "0102311234", "119");
			else if (aHdr.board==3)
				aManager.SendMessage((char*)&aHdr, "010203410040", "0102311234", "119");
			end = time(NULL);
		}
		printf("---------------board=%d Max=%d s:%u ~ e:%u----------------\n", xLoop%5, nMax, start, end);
		sleep(1);
		printf("---------------Send=%d\tRecvFail=%d\tRecvOK=%d ----------------\n", g_nSend, g_nRecvFail, g_nRecvOK);
#endif
		xLoop++;
	}
}
#endif
