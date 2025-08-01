#include "rn_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5

#ifndef _TEST_ONLY
extern "C"
{
extern unsigned char	g_nASId;
extern unsigned char	g_nSelfId;
void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, char *fmt, ...);
extern void    localSleep(int nSec, int nMSec);
}
#else
unsigned char           g_nASId=0;
unsigned char           g_nSelfId=0;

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

void*    rn_dispatch_thread(void* arg)
{
	RN_MANAGER* ptrManager = (RN_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}

void*    rn_select_thread(void* arg)
{
	RN_MANAGER* ptrManager = (RN_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void*    rn_timer_thread(void* arg)
{
	RN_MANAGER* ptrManager = (RN_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}

RN_MANAGER::RN_MANAGER()
{
	m_pMsg = NULL;
	m_lastAliveTime = 0;
	m_nAliveCount = 0;
	m_nMsgId = 0;
	m_Timer = 0;

	m_bReady = false;
	doReset = false;
	m_nCurrentReq = RN_NONE_MSG;
}

RN_MANAGER::~RN_MANAGER()
{
}

int RN_MANAGER::InitSocket()
{
	int nSocket = 100;
	RN_MSG *newMsg;
	struct timeval tv;
	ALARM_MSG npdbAlarm;

	logprintf(DEBUG_LEVEL3, "Connecting to NPDB Server(%s:%d)...\n", m_strServer, m_nPort);
	m_Timer = time(NULL)+m_nConnectTimer;
//	nSocket = TCP_MakeClient(m_strServer, m_nPort);
	nSocket = TCP_MakeClientEx(m_strServer, m_nPort, 3);
	if (nSocket<0)
	{
		//
		logprintf(DEBUG_ERROR, "NPDB Server - connect fail... (result=%d, err=%d)\n", nSocket, errno);
		m_nCurrentReq = RN_NONE_MSG;
		 m_lastAliveTime = time(NULL);
		//Send alarm - NPDB disconnect
		memset(&npdbAlarm, 0x00, sizeof(npdbAlarm));
		npdbAlarm.hdr.Len = sizeof(npdbAlarm);
		npdbAlarm.hdr.MsgID = MSG_ID_ALM;
		npdbAlarm.hdr.CmdNo = NPDB_DISCONNECT_ALARM;
		npdbAlarm.hdr.From = DGM_A+g_nSelfId*16;
		npdbAlarm.hdr.Time = time(NULL);
		npdbAlarm.hdr.To = MGM;
		npdbAlarm.hdr.Type = MMC_TYPE_END;
		npdbAlarm.location = DGM_A+g_nSelfId*16;
		npdbAlarm.alarmId = NPDB_DISCONNECT_ALARM;
		npdbAlarm.type = ALARM_ON;
		npdbAlarm.alarmFlag = ALARM_ON;
		npdbAlarm.extend[0] = 2;
		sprintf(npdbAlarm.comment, "NPDB connection : DOWN");
		logprintf(DEBUG_LEVEL1, "--------------- ALARM ON : DISCONNECTED \n");
		msendsig(sizeof(npdbAlarm), MGM, MSG_ID_ALM, (BYTE*)&npdbAlarm);
		return -1;
	}
	else
	{
		//Event set
		m_nAliveCount = 0;
		m_bTimeout = false;
		logprintf(DEBUG_LEVEL3, "NPDB Server successfully connected...(sockfd=%d)\n", nSocket);
		m_SocketMutex.unlock();
		newMsg = new RN_MSG;
		newMsg->nType = RN_BIND_MSG;
		newMsg->data[0] = '\0';
		m_QueueLock.lock();
		m_MsgQueue.push((long)newMsg);
		m_QueueLock.unlock();
		m_sockfd = nSocket;
		m_Timer = 0;
	}
	return 0;
}

void RN_MANAGER::Init(char* serverAddr, int nPort, char asId, char* userid, char* passwd, 
		int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "NPDB_MANAGER::Init() begin...\n");
	m_SelectEvent.setMutex(&m_SelectMutex);
	strcpy(m_strServer, serverAddr);
	strcpy(m_strUserId, userid);
	strcpy(m_strPasswd, passwd);
	m_nPort = nPort;
	m_nSID = asId;
	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
	m_nResTimer1 = nResTimer1;
	m_nResTimer2 = nResTimer2;
	m_sockfd = NONE_SOCKET;
	pthread_create(&m_TimerThread, NULL, &rn_timer_thread, (void*)this);
	pthread_create(&m_DispatchThread, NULL, &rn_dispatch_thread, (void*)this);
	pthread_create(&m_SelectThread, NULL, &rn_select_thread, (void*)this);
	InitSocket();
	logprintf(DEBUG_LEVEL1, "NPDB_MANAGER::Init() end...(AliveTimer=%d, AliveLimit=%d, ConnectTimer=%d, resTimer1=%d, resTimer2=%d)\n",
			m_nAliveTimer, m_nAliveLimit, m_nConnectTimer, m_nResTimer1, m_nResTimer2);
}

int RN_MANAGER::SendMessage(char* hdr, char* data)
{
	RN_MSG *newMsg;
	ALARM_MSG spyAlarm;
	SAM_HEAD *pHdr = (SAM_HEAD*)hdr;
	logprintf(DEBUG_LEVEL1, "NPDB_MANAGER::SendMessage() begin...\n");
	if (!m_bReady)
	{
		logprintf(DEBUG_LEVEL1, "SendMessage() exit because RN_Manager not ready...\n");
		return -1;
	}
	if (m_bTimeout)
	{
		logprintf(DEBUG_LEVEL1, "RN_Manager not ready, maybe timeouted...\n");
		memset(&spyAlarm, 0x00, sizeof(spyAlarm));
   		spyAlarm.hdr.Len = sizeof(spyAlarm);
		spyAlarm.hdr.MsgID = MSG_ID_FLT;
		spyAlarm.hdr.CmdNo = 0;
		spyAlarm.location = DGM_A+g_nSelfId*16;
		spyAlarm.type = 0;
		spyAlarm.alarmFlag = ALARM_ON;
		spyAlarm.alarmId = 257;
		spyAlarm.extend[0] = 2;
		sprintf(spyAlarm.comment, "NPDB Á¶È¸ Timeout ¹ß»ý (Data=%s)", data);
#ifndef MODEL
		msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
#endif

		return -1;
	}

	newMsg = new RN_MSG;
	newMsg->nType = RN_QUERY_MSG;
	memset(newMsg->data, 0x00, sizeof(newMsg->data));
	newMsg->board = pHdr->board;
	newMsg->channel = pHdr->channel;
	newMsg->callid = pHdr->callid;
	strncpy(newMsg->data, data, sizeof(newMsg->data)-1);
	m_QueueLock.lock();
	m_MsgQueue.push((long)newMsg);
	m_QueueLock.unlock();

	logprintf(DEBUG_LEVEL1, "NPDB_MANAGER::SendMessage() end...(board=%d, channel=%d, data=%s\n", newMsg->board, newMsg->channel, data);
	return 0;
}

int RN_MANAGER::Dispatch_Thread()
{
	bool bEmpty;
	time_t aTime;

	logprintf(DEBUG_LEVEL1, "NPDB_Manager::Dispatch_Thread started...\n");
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
			m_pMsg = (RN_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			m_QueueLock.unlock();
			if (m_bReady&&m_pMsg->nType==RN_BIND_MSG)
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
				m_nCurrentReq = RN_PINGPONG_MSG;
				SendMsg();
			}
			else
			{
				localSleep(0, 100);
			}
		}
	}
}

int RN_MANAGER::Select_Thread()
{
        int nLoop, ret, nMaxFd, nLen, xLoop;
	fd_set readfds; 
	struct timeval timeout;
	char buffer[4];
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::Select_Thread started...\n");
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
		if (m_nCurrentReq==RN_BIND_MSG)
			timeout.tv_sec = m_nResTimer1;
		else
			timeout.tv_sec = m_nResTimer2;
		timeout.tv_usec= 0;
//		logprintf(DEBUG_LEVEL1, "NPDB_Manager select working...\n");
		ret = select(m_sockfd+1, &readfds, NULL, NULL, &timeout);
		switch(ret)
		{
			case -1:
				//select error
//				logprintf(DEBUG_LEVEL1, "NPDB_Manager select error(%d)...\n", errno);
				nLen = recv(m_sockfd, buffer, 2, 0);
				if (nLen<0)
				{
					ResetConnection();
				}
				break;
			case 0:
				//time-out
//				logprintf(DEBUG_LEVEL1, "NPDB_Manager select timeout...\n");
				Event_Dispatch(TIMER_EVENT);
				break;
			default:
				if (FD_ISSET(m_sockfd, &readfds))
				{
//					logprintf(DEBUG_LEVEL1, "NPDB_Manager select data...\n");
					m_bTimeout = false;
					Event_Dispatch(SOCKET_EVENT);
				}
				break;

		}
	}
}

int RN_MANAGER::Timer_Thread()
{
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::Timer_Thread started...\n");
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

		logprintf(DEBUG_LEVEL1, "NPDB_Manager::Timer_Thread working...last=%d, now=%d\n", m_lastAliveTime, now.tv_sec);
		//CONNECT Timeout
		if (m_Timer>0 && m_Timer < now.tv_sec+1)
		{
			logprintf(DEBUG_LEVEL1, "NPDB_Manager::Timer_Thread connect timeout...\n");
			m_Timer = 0;
			Event_Dispatch(TIMER_EVENT);
		}
#if 1
		//Sending Timeout
		else if (m_lastAliveTime>0 && m_lastAliveTime < now.tv_sec-m_nResTimer2)
		{
			logprintf(DEBUG_LEVEL1, "NPDB_Manager::Timer_Thread sending timeout...\n");
			m_bTimeout = true;
			if (m_lastAliveTime < now.tv_sec-m_nAliveTimer*m_nAliveLimit)
			{
				logprintf(DEBUG_LEVEL1, "NPDB_Manager::Timer_Thread alive timeout...\n");
				m_Timer = 0;
				m_SelectMutex.unlock();
				m_nCurrentReq = RN_NONE_MSG;
				Event_Dispatch(TIMER_EVENT);
			}
		}
		//PING-PONG Timeout
		else if (m_lastAliveTime>0 && m_lastAliveTime < now.tv_sec-m_nAliveTimer*m_nAliveLimit)
		{
			logprintf(DEBUG_LEVEL1, "NPDB_Manager::Timer_Thread alive timeout...\n");
			m_Timer = 0;
			m_SelectMutex.unlock();
			m_nCurrentReq = RN_NONE_MSG;
			Event_Dispatch(TIMER_EVENT);
		}
#endif
	}
	pthread_mutex_destroy(&mut);
	pthread_cond_destroy(&con);
}

void RN_MANAGER::makesendtime(char* strData)
{
        long clock;
        struct tm* mydate;

        time(&clock);
        mydate = localtime(&clock);

        sprintf(strData, "%4d%02d%02d%02d%02d%02d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday,
                        mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
}

int RN_MANAGER::SendMsg()
{
	struct timeval tv;
	RNSP_BIND pktBIND;
	RNSP_HDR pktPINGPONG;
	RNSP_QUERY pktQUERY;
	RNSP_ERRREP pktERRREP;
	RNSP_HDR pktREL;

	logprintf(DEBUG_LEVEL1, "NPDB_Manager::SendMsg begin (CurrentReq=%d)...\n", m_nCurrentReq);
	if (m_sockfd==NONE_SOCKET)
	{
		logprintf(DEBUG_LEVEL1, "NPDB_Manager::SendMsg exit (socket not ready)...\n");
		return -1;
	}

	m_SelectMutex.lock();
	m_SelectEvent.signal();
	m_SelectMutex.unlock();
	switch(m_nCurrentReq)
	{
		case RN_BIND_MSG:
			pktBIND.HDR.MSGTYPE= htonl(RN_BIND);
			pktBIND.HDR.SID= htonl(m_nSID);
			pktBIND.HDR.TS = htonl(time(NULL));
			pktBIND.HDR.TID= htonl(m_nMsgId++);
			pktBIND.HDR.MSGLEN = htonl(32);
			memset(pktBIND.ID, 0x20, sizeof(pktBIND.ID));
			memset(pktBIND.PWD, 0x20, sizeof(pktBIND.PWD));
			strcpy(pktBIND.ID, m_strUserId);
			strcpy(pktBIND.PWD, m_strPasswd);
//			sprintf(pktBIND.ID, "%-16s", m_strUserId);
//			sprintf(pktBIND.PWD, "%-16s", m_strPasswd);
			send(m_sockfd, &pktBIND, sizeof(RNSP_BIND), 0);
//			logprintHex(DEBUG_LEVEL1, (char*)&pktBIND, sizeof(RNSP_BIND), "BIND");
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::SendMsg() type=BIND(%d)\n", m_nMsgId);
			break;
		case RN_PINGPONG_MSG:
			pktPINGPONG.MSGTYPE= htonl(RN_PINGPONG);
			pktPINGPONG.SID= htonl(m_nSID);
			pktPINGPONG.TS = htonl(time(NULL));
			pktPINGPONG.TID= htonl(m_nMsgId++);
			pktPINGPONG.MSGLEN = htonl(sizeof(RNSP_HDR));
			m_nAliveCount++;
			send(m_sockfd, &pktPINGPONG, sizeof(RNSP_HDR), 0);
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::SendMsg() type=PINGPONG(%d)\n", m_nMsgId);
			break;
		case RN_QUERY_MSG:
			pktQUERY.HDR.MSGTYPE= htonl(RN_QUERY);
			pktQUERY.HDR.SID= htonl(m_nSID);
			pktQUERY.HDR.TS = htonl(time(NULL));
			pktQUERY.HDR.TID= htonl(m_nMsgId++);
			pktQUERY.HDR.MSGLEN = htonl(12);
			memset(pktQUERY.DESTADDR, 0x20, sizeof(pktQUERY.DESTADDR));
			strncpy(pktQUERY.DESTADDR, m_pMsg->data, 12);
//			sprintf(pktQUERY.DESTADDR, "%-12s", m_pMsg->data);
			send(m_sockfd, &pktQUERY, sizeof(RNSP_QUERY), 0);
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::SendMsg() type=QUERY(%d), data=%s\n", m_nMsgId, m_pMsg->data);
			break;
		case RN_REL_MSG:
			pktREL.MSGTYPE= htonl(RN_REL);
			pktREL.SID= htonl(m_nSID);
			pktREL.TS = htonl(time(NULL));
			pktREL.TID= htonl(m_nMsgId++);
			pktREL.MSGLEN = htonl(sizeof(RNSP_HDR));
			send(m_sockfd, &pktREL, sizeof(RNSP_HDR), 0);
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::SendMsg() type=REL(%d)\n", m_nMsgId);
			break;
		case RN_ERR_MSG:
			pktERRREP.HDR.MSGTYPE= htonl(RN_QUERY);
			pktERRREP.HDR.SID= htonl(m_nSID);
			pktERRREP.HDR.TS = htonl(time(NULL));
			pktERRREP.HDR.TID= htonl(m_nMsgId++);
			pktERRREP.HDR.MSGLEN = htonl(4);
			pktERRREP.RESULT = htonl(m_nError);
			send(m_sockfd, &pktERRREP, sizeof(RNSP_ERRREP), 0);
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::SendMsg() type=ERR(%d), error=%d\n", m_nMsgId, m_nError);
			break;
	};
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::SendMsg end...\n");
	return 0;
}

int RN_MANAGER::Event_Dispatch(short event)
{
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::Event_Dispatch begin (event=%s)...\n", event==SOCKET_EVENT ? "SOCKET" : "TIMER");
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
				case RN_BIND_MSG:
					m_nError = E_BIND_FAIL;
					SendERR();
					break;
				case RN_PINGPONG_MSG:
					if (m_nAliveCount>=m_nAliveLimit)
						ResetConnection();
					else
					{
						SendAlive();
					}
					break;
				case RN_QUERY_MSG:
					RecvFail();
					SendAlive();
					break;
				case RN_ERR_MSG:
				case RN_REL_MSG:
				case RN_NONE_MSG:
					ResetConnection();
					return 0;
			};
			m_SocketMutex.unlock();
			break;
	};
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::Event_Dispatch end...\n");
}

int RN_MANAGER::RecvAck()
{
	short nBoard = -1, nChannel = -1;
	unsigned int callid;
	int nLen, nread, nLeft;
	SAM_HEAD newHEAD;
	char RecvBuffer[64], SendBuffer[128];
	char *ptr = &RecvBuffer[0];
	RNSP_BIND_ACK *pBIND = (RNSP_BIND_ACK*)&RecvBuffer[0];
	RNSP_HDR *pPINGPONG = (RNSP_HDR*)&RecvBuffer[0];
	RNSP_QUERY_ACK *pQUERY = (RNSP_QUERY_ACK*)&RecvBuffer[0];
	RNSP_ERRREP *pERRREP = (RNSP_ERRREP*)&RecvBuffer[0];
	cstring aTemp;
	ALARM_MSG npdbAlarm;

	logprintf(DEBUG_LEVEL1, "NPDB_Manager::RecvAck begin...\n");
	if ((nread=recv(m_sockfd, RecvBuffer, 20, 0))<=0)
	{
		logprintf(DEBUG_LEVEL1, "NPDB_Manager::RecvAck error (%d) case#1...#%d\n", nread, __LINE__);
		ResetConnection();
		return -1;
		//
	}
	nLen = nread;

	nLeft = ntohl(pPINGPONG->MSGLEN);
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::RecvAck step#1... nLen=%d, nLeft=%d\n", nLen, nLeft);
//	nLeft = nLen - nread;
	ptr += nread;
	while(nLeft > 0)
       	{
		if((nread = recv(m_sockfd, ptr, nLeft, 0)) < 0)
		{
			if(errno == EINTR)  { nread = 0; }
			else 
			{ 
				logprintf(DEBUG_LEVEL1, "NPDB_Manager::RecvAck error case#2...#%d nLeft=%d, errno=%d\n", __LINE__, nLeft, errno);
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
	switch(m_nCurrentReq)
	{
		case RN_BIND_MSG:
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::Recv data(%d) type=BIND_ACK, result=%d\n", nLen, ntohl(pBIND->RESULT));
			if (ntohl(pBIND->RESULT)==E_OK)
			{
				//Send alarm - NPDB connected
				memset(&npdbAlarm, 0x00, sizeof(npdbAlarm));
				npdbAlarm.hdr.Len = sizeof(npdbAlarm);
				npdbAlarm.hdr.MsgID = MSG_ID_ALM;
				npdbAlarm.hdr.CmdNo = NPDB_DISCONNECT_ALARM;
				npdbAlarm.hdr.From = DGM_A+g_nSelfId*16;
				npdbAlarm.hdr.Time = time(NULL);
				npdbAlarm.hdr.To = MGM;
				npdbAlarm.hdr.Type = MMC_TYPE_END;
				npdbAlarm.location = DGM_A+g_nSelfId*16;
				npdbAlarm.alarmId = NPDB_DISCONNECT_ALARM;
				npdbAlarm.type = ALARM_OFF;
				npdbAlarm.alarmFlag = ALARM_OFF;
				npdbAlarm.extend[0] = 0;
				sprintf(npdbAlarm.comment, "NPDB connection : UP");
				msendsig(sizeof(npdbAlarm), MGM, MSG_ID_ALM, (BYTE*)&npdbAlarm);
				logprintf(DEBUG_LEVEL1, "--------------- ALARM OFF : CONNECTED \n");
				m_bReady = true;
			}
			else
				return -2;
			break;
		case RN_PINGPONG_MSG:
			m_nAliveCount--;
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::Recv data(%d) type=PINGPONG_ACK, AliveCount=%d\n", nLen, m_nAliveCount);
			break;
		case RN_QUERY_MSG:
			if (nBoard>=0&&nChannel>=0)
			{
				newHEAD.id = EVENT_EXT_CALL;
				newHEAD.board = nBoard;
				newHEAD.channel = nChannel;
				newHEAD.callid = callid;
				memcpy(&SendBuffer, &newHEAD, sizeof(SAM_HEAD));
				nread = sizeof(SAM_HEAD);
				if (ntohl(pQUERY->RESULT)==E_DB_NO_SUBSCRIBER)
				{
					nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
					aTemp = "0000";
				}
				else
				{
					nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 100, PARAM_ETX);
					aTemp.copyfrom(pQUERY->RN, sizeof(pQUERY->RN));
				}
				nread += sprintf(SendBuffer+nread, EVENT_STRPARAM_FORMAT, "result.realno", PARAM_STX, aTemp.strData.c_str(), PARAM_ETX);
				msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
				logprintf(DEBUG_LEVEL2, "NPDB_Manager::Recv data(%d) type=QUERY_ACK, board=%d, channel=%d, realno=%s, result=%d\n", nLen, nBoard, nChannel, aTemp.strData.c_str(), ntohl(pQUERY->RESULT));
			}
			break;
		case RN_REL_MSG:
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::Recv data(%d) type=REL_ACK, result=%d\n", nLen, ntohl(pQUERY->RESULT));
			break;
		case RN_ERR_MSG:
			logprintf(DEBUG_LEVEL2, "NPDB_Manager::Recv data(%d) type=ERR_ACK\n", nLen);
			break;
	};
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::RecvAck end...\n");
	return 0;
}

int RN_MANAGER::ResetConnection()
{
	struct timeval tv;
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::ResetConnection begin...\n");
	if (doReset==false)
		doReset = true;	
	else
	{
		logprintf(DEBUG_LEVEL1, "NPDB_Manager::ResetConnection ignored...\n");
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
		logprintf(DEBUG_LEVEL1, "NPDB_Manager::ResetConnection Clear Queue (%d)...\n", m_MsgQueue.size());
		while (!m_MsgQueue.empty())
		{
			logprintf(DEBUG_LEVEL1, "NPDB_Manager::ResetConnection continue...\n");
			m_pMsg = (RN_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			if (!m_pMsg) continue;
			if (m_pMsg->nType != RN_QUERY_MSG)
				continue;
			nBoard = m_pMsg->board;
			nChannel = m_pMsg->channel;
			logprintf(DEBUG_LEVEL1, "NPDB_Manager::ResetConnection data board=%c channel=%d...\n", nBoard, nChannel);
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
			msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
		}
		m_QueueLock.unlock();
	
	sleep(m_nResTimer1);
	InitSocket();
	doReset = false;	
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::ResetConnection end... m_sockfd = %d\n", m_sockfd);
	return 0;
}

int RN_MANAGER::RecvFail()
{	
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	ALARM_MSG spyAlarm;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::RecvFail begin...\n");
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
		msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
	logprintf(DEBUG_ERROR, "NPDB_Manager::Recv Fail - Timeout\n");
	memset(&spyAlarm, 0x00, sizeof(spyAlarm));
   	spyAlarm.hdr.Len = sizeof(spyAlarm);
	spyAlarm.hdr.MsgID = MSG_ID_FLT;
	spyAlarm.hdr.CmdNo = 0;
	spyAlarm.location = DGM_A+g_nSelfId*16;
	spyAlarm.type = 0;
	spyAlarm.alarmFlag = ALARM_ON;
	spyAlarm.alarmId = 257;
	spyAlarm.extend[0] = 2;
	sprintf(spyAlarm.comment, "NPDB Á¶È¸ Timeout ¹ß»ý");
#ifndef MODEL
	msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
#endif
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::RecvFail end...\n");
	return 0;
}

int RN_MANAGER::SendAlive()
{
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::SendAlive end...\n");
	m_lastAliveTime = time(NULL);
	m_nCurrentReq = RN_PINGPONG_MSG;
	SendMsg();
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::SendAlive end...\n");
	return 0;
}

int RN_MANAGER::SendERR()
{
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::SendERR end...\n");
	m_nCurrentReq = RN_ERR_MSG;
	SendMsg();
	logprintf(DEBUG_LEVEL1, "NPDB_Manager::SendERR end...\n");
	return 0;
}

#ifdef _TEST_ONLY

void RN_MANAGER::logprintf(char nDebugLevel, char *fmt, ...)
{
//	if ( nDebugLevel<g_nDEBUG_LEVEL ) return;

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

	RN_MANAGER aManager;
	char temp[32];
	long start, end;
	int nLoop;

	aManager.Init("10.0.1.5", 9409, 0, "user", "pass", 5, 3, 5, 3, 5);
//	aManager.Init("100.100.102.31", 9409, 0, "user", "pass", 5, 3, 5, 3, 5);
//	aManager.SendMessage("test", "test");
	
	{
#if 0
		start = time(NULL);
		aManager.SendMessage("test1", "test");
		aManager.SendMessage("test2", "test");
		aManager.SendMessage("test3", "test");
		sleep(6);
		for(nLoop=4;nLoop<1000;nLoop++)
		{
			sprintf(temp, "test%04d\n", nLoop);
			aManager.SendMessage(temp, "test");
		}
		end = time(NULL);
		printf("---------------s:%u ~ e:%u----------------\n", start, end);
#endif
	}
	while(true)
	{
		sleep(5);
	}
}
#endif
