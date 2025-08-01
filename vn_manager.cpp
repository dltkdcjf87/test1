#include "vn_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5


#ifndef _TEST_ONLY
extern "C"
{
extern unsigned char     g_nSelfId;
extern void logprintf(char nDebugLevel, char *fmt, ...);
}
#else
unsigned char           g_nSelfId=0;
#endif

void*    vn_dispatch_thread(void* arg)
{
	VN_MANAGER* ptrManager = (VN_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}

void*    vn_select_thread(void* arg)
{
	VN_MANAGER* ptrManager = (VN_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void*    vn_timer_thread(void* arg)
{
	VN_MANAGER* ptrManager = (VN_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}

VN_MANAGER::VN_MANAGER()
{
	m_pMsg = NULL;
	m_sockfd = 0;
	m_lastAliveTime = 0;
	m_nAliveCount = 0;
	m_nMsgId = 0;
	m_Timer = 0;

	m_bReady = false;
	m_nCurrentReq = NONE_MSG;
}

VN_MANAGER::~VN_MANAGER()
{
}

int VN_MANAGER::InitSocket()
{
	int nSocket = 100;
	VN_MSG *newMsg;
	struct timeval tv;

	logprintf(DEBUG_LEVEL3, "Connecting to VN Server(%s:%d)...\n", m_strServer, m_nPort);
	nSocket = TCP_MakeClientEx(m_strServer, m_nPort, 5);
	if (nSocket<0)
	{
		//
		logprintf(DEBUG_ERROR, "VN Server - connect fail...\n");
		m_nCurrentReq = NONE_MSG;
//		m_Timer = time(NULL)+m_nConnectTimer;
		return -1;
	}
	else
	{
		//Event set
		logprintf(DEBUG_LEVEL3, "VN Server successfully connected...(sockfd=%d)\n", nSocket);
		newMsg = new VN_MSG;
		newMsg->nType = LOGON_MSG;
		newMsg->data[0] = '\0';
		m_QueueLock.lock();
		m_MsgQueue.push((long)newMsg);
		m_QueueLock.unlock();
		m_sockfd = nSocket;
	}
	return 0;
}

void VN_MANAGER::Init(char* serverAddr, int nPort, char asId, char* userid, char* passwd, int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "VN_MANAGER::Init() begin...\n");
	m_SelectEvent.setMutex(&m_SelectMutex);
	strcpy(m_strServer, serverAddr);
	strcpy(m_strUserId, userid);
	strcpy(m_strPasswd, passwd);
	m_nASId = asId;
	m_nPort = nPort;
	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
//	pthread_create(&m_TimerThread, NULL, &vn_timer_thread, (void*)this);
	pthread_create(&m_DispatchThread, NULL, &vn_dispatch_thread, (void*)this);
	pthread_create(&m_SelectThread, NULL, &vn_select_thread, (void*)this);
	InitSocket();
	logprintf(DEBUG_LEVEL1, "VN_MANAGER::Init() end...(AliveTimer=%d, AliveLimit=%d, ConnectTimer=%d)\n",
			m_nAliveTimer, m_nAliveLimit, m_nConnectTimer);
}

int VN_MANAGER::SendMessage(char* hdr, char* data)
{
	VN_MSG *newMsg;
	SAM_HEAD *pHdr = (SAM_HEAD*)hdr;
	logprintf(DEBUG_LEVEL1, "VN_MANAGER::SendMessage() begin...\n");
	if (!m_bReady)
	{
		logprintf(DEBUG_LEVEL1, "SendMessage() exit because VN_Manager not ready...\n");
		return -1;
	}

	newMsg = new VN_MSG;
	newMsg->nType = AUTHEN_MSG;
	memset(newMsg->data, 0x00, sizeof(newMsg->data));
	newMsg->board = pHdr->board;
	newMsg->channel = pHdr->channel;
	newMsg->callid = pHdr->callid;
	strncpy(newMsg->data, data, sizeof(newMsg->data)-1);
	m_QueueLock.lock();
	m_MsgQueue.push((long)newMsg);
	m_QueueLock.unlock();

	logprintf(DEBUG_LEVEL1, "VN_MANAGER::SendMessage() end...(board=%d, channel=%d, data=%s)\n", pHdr->board, pHdr->channel, data);
	return 0;
}

int VN_MANAGER::Dispatch_Thread()
{
	bool bEmpty;
	time_t aTime;

	logprintf(DEBUG_LEVEL1, "VN_Manager::Dispatch_Thread started...\n");
	while(true)
	{
		if (m_sockfd==0)
		{
			sleep(1);
			continue;
		}
		m_QueueLock.lock();
		bEmpty = m_MsgQueue.empty();
		m_QueueLock.unlock();
		if (!bEmpty)
		{
			logprintf(DEBUG_LEVEL1, " + Queue dispatching step#1 (size=%d, current=%d)...\n", m_MsgQueue.size(), m_nCurrentReq);
			m_QueueLock.lock();
			m_pMsg = (VN_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			m_QueueLock.unlock();
			m_SocketMutex.lock();
			m_nCurrentReq = m_pMsg->nType;
			m_lastAliveTime = time(NULL);
			logprintf(DEBUG_LEVEL1, " + Queue dispatching step#2 (size=%d, type=%d)...\n", m_MsgQueue.size(), m_nCurrentReq);
			SendMsg();
		}
#if 1
		else
		{
/*
			aTime = time(NULL);
			if (m_lastAliveTime + m_nAliveTimer < aTime)
			{
				m_SocketMutex.lock();
				m_lastAliveTime = aTime;
				m_nCurrentReq = ALIVE_MSG;
				SendMsg();
			}
			else
*/
			{
				usleep(10000);
			}
		}
#else
		usleep(10000);
#endif
	}
}

int VN_MANAGER::Select_Thread()
{
        int nLoop, ret, nMaxFd, nLen, xLoop;
	fd_set readfds; 
	struct timeval timeout;
	char buffer[4];
	logprintf(DEBUG_LEVEL1, "VN_Manager::Select_Thread started...\n");
	while(true)
	{
		m_SelectEvent.wait();
		if (m_sockfd==0)
		{
			usleep(20000);
			continue;
		}
		FD_ZERO(&readfds);
		FD_SET(m_sockfd, &readfds);
		timeout.tv_sec = 2;
		timeout.tv_usec= 0;
		ret = select(m_sockfd+1, &readfds, NULL, NULL, &timeout);
		switch(ret)
		{
			case -1:
				//select error
				logprintf(DEBUG_LEVEL1, "VN_Manager select error(%d)...\n", errno);
				nLen = recv(m_sockfd, buffer, 2, 0);
				if (nLen<0)
				{
					ResetConnection();
				}
				break;
			case 0:
				//time-out
				logprintf(DEBUG_LEVEL1, "VN_Manager select timeout...\n");
				Event_Dispatch(TIMER_EVENT);
				break;
			default:
				if (FD_ISSET(m_sockfd, &readfds))
				{
					logprintf(DEBUG_LEVEL1, "VN_Manager select data...\n");
					Event_Dispatch(SOCKET_EVENT);
				}
				break;

		}
	}
}

int VN_MANAGER::Timer_Thread()
{
	logprintf(DEBUG_LEVEL1, "VN_Manager::Timer_Thread started...\n");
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

		if (m_Timer>0 && m_Timer < now.tv_sec+1)
		{
			m_Timer = 0;
			Event_Dispatch(TIMER_EVENT);
		}
	}
	pthread_mutex_destroy(&mut);
	pthread_cond_destroy(&con);
}

void VN_MANAGER::makesendtime(char* strData)
{
        long clock;
        struct tm* mydate;

        time(&clock);
        mydate = localtime(&clock);

        sprintf(strData, "%4d%02d%02d%02d%02d%02d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday,
                        mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
}

int VN_MANAGER::SendMsg()
{
	struct timeval tv;
	PKT_LOGON_REQ pktLOGON;
	SMP_PACKET pktALIVE;
	PKT_VNAUTHEN_REQ pktAUTHEN;
	int nlen;

	logprintf(DEBUG_LEVEL1, "VN_Manager::SendMsg begin (CurrentReq=%d)...\n", m_nCurrentReq);
	m_SelectMutex.lock();
	m_SelectEvent.signal();
	m_SelectMutex.unlock();
	switch(m_nCurrentReq)
	{
		case LOGON_MSG:
			pktLOGON.hdr.length = htonl(sizeof(PKT_LOGON_REQ)-4);
			pktLOGON.hdr.dst_pcr= SMPA;
			pktLOGON.hdr.dst_prs= SMP_socket_svr;
			pktLOGON.hdr.src_pcr= AS1+m_nASId;
			pktLOGON.hdr.src_prs= AS_prs;
			pktLOGON.hdr.type= Log_on;
			pktLOGON.hdr.msgid= m_nMsgId++;
			makesendtime(pktLOGON.hdr.sendtime);
			nlen = sprintf(pktLOGON.user_id, "%-8s", m_strUserId);
			nlen = sprintf(pktLOGON.passwd, "%-8s", m_strPasswd);
			send(m_sockfd, &pktLOGON, sizeof(PKT_LOGON_REQ), 0);
			logprintf(DEBUG_LEVEL2, "VN_Manager::SendMsg() type=LOGON(%d) size=%d\n", m_nMsgId, sizeof(PKT_LOGON_REQ));
			break;
		case ALIVE_MSG:
			pktALIVE.length = htonl(sizeof(SMP_PACKET));
			pktALIVE.dst_pcr= SMPA;
			pktALIVE.dst_prs= VNAuthen_prs;
			pktALIVE.dst_pcr= AS1+m_nASId;
			pktALIVE.dst_prs= AS_prs;
			pktALIVE.type= alive;
			pktALIVE.msgid= m_nMsgId++;
			makesendtime(pktALIVE.sendtime);
			m_nAliveCount++;
			send(m_sockfd, &pktALIVE, sizeof(SMP_PACKET), 0);
			logprintf(DEBUG_LEVEL2, "VN_Manager::SendMsg() type=ALIVE(%d)\n", m_nMsgId);
			break;
		case AUTHEN_MSG:
			pktAUTHEN.hdr.length = htonl(sizeof(PKT_VNAUTHEN_REQ)-4);
			pktAUTHEN.hdr.dst_pcr= SMPA;
			pktAUTHEN.hdr.dst_prs= VNAuthen_prs;
			pktAUTHEN.hdr.src_pcr= AS1+m_nASId;
			pktAUTHEN.hdr.src_prs= AS_prs;
			pktAUTHEN.hdr.type= ICIS_vnauthen_req;
			pktAUTHEN.hdr.msgid= m_nMsgId++;
			makesendtime(pktAUTHEN.hdr.sendtime);
			nlen = sprintf(pktAUTHEN.virtual_no, "%-20s", m_pMsg->data);
			send(m_sockfd, &pktAUTHEN, sizeof(PKT_VNAUTHEN_REQ), 0);
			logprintf(DEBUG_LEVEL2, "VN_Manager::SendMsg() type=AUTHEN(%d), data=%s\n", m_nMsgId, m_pMsg->data);
			break;
	};
	logprintf(DEBUG_LEVEL1, "VN_Manager::SendMsg end...\n");
	return 0;
}

int VN_MANAGER::Event_Dispatch(short event)
{
	logprintf(DEBUG_LEVEL1, "VN_Manager::Event_Dispatch begin (event=%d)...\n", event);
	switch(event)
	{
		case SOCKET_EVENT:
			RecvAck();
			m_SocketMutex.unlock();
			break;
		case TIMER_EVENT:
			switch(m_nCurrentReq)
			{
				case LOGON_MSG:
					ResetConnection();
					break;
#if 1
				case ALIVE_MSG:
					if (m_nAliveCount>=m_nAliveLimit)
						ResetConnection();
					else
						SendAlive();
					break;
#endif
				case AUTHEN_MSG:
					RecvFail();
//					SendAlive();
					break;
				case NONE_MSG:
					ResetConnection();
					return 0;
			};
			m_SocketMutex.unlock();
			break;
	};
}

int VN_MANAGER::RecvAck()
{
	short nBoard = -1, nChannel = -1;
	unsigned int callid;
	int nLen, nread, nLeft;
	SAM_HEAD newHEAD;
	char RecvBuffer[64], SendBuffer[128];
	char *ptr = &RecvBuffer[0];
	PKT_LOGON_ACK *pLOGON = (PKT_LOGON_ACK *)&RecvBuffer[0];
	SMP_PACKET *pALIVE = (SMP_PACKET *)&RecvBuffer[0];
	PKT_VNAUTHEN_ACK *pAUTHEN = (PKT_VNAUTHEN_ACK *)&RecvBuffer[0];
	cstring aTemp;

	logprintf(DEBUG_LEVEL1, "VN_Manager::RecvAck begin...\n");
	if ((nread=recv(m_sockfd, &nLen, sizeof(int), 0))<=0)
	{
		logprintf(DEBUG_LEVEL1, "VN_Manager::RecvAck(rtn=%d) error case#1...#%d\n", nread, __FILE__);
		ResetConnection();
		return -1;
		//
	}
	
	nLen = ntohl(nLen);
	nLeft = nLen;
	ptr += nread;
	logprintf(DEBUG_LEVEL1, "VN_Manager::RecvAck case#1... read=%d, total=%d\n", nread, nLen, __FILE__);
	while(nLeft > 0)
       	{
		if((nread = recv(m_sockfd, ptr, nLeft, 0)) < 0)
		{
			if(errno == EINTR)  { nread = 0; }
			else 
			{ 
				ResetConnection();
				logprintf(DEBUG_LEVEL1, "VN_Manager::RecvAck error case#2...#%d\n", __FILE__);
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
		case LOGON_MSG:
			logprintf(DEBUG_LEVEL2, "VN_Manager::Recv data(%d) type=LOGON, result=%c, reason=%c\n", nLen, pLOGON->result, pLOGON->reason);
			if (pLOGON->result!='0')
			{
				ResetConnection();
				break;
			}
			m_bReady = true;
			break;
		case ALIVE_MSG:
			m_nAliveCount--;
			logprintf(DEBUG_LEVEL2, "VN_Manager::Recv data(%d) type=ALIVE, AliveCount=%d\n", nLen, pALIVE->type, m_nAliveCount);
			break;
		case AUTHEN_MSG:
			if (nBoard>=0&&nChannel>=0)
			{
				newHEAD.id = EVENT_EXT_CALL;
				newHEAD.board = nBoard;
				newHEAD.channel = nChannel;
				newHEAD.callid = callid;
				memcpy(&SendBuffer, &newHEAD, sizeof(SAM_HEAD));
				nread = sizeof(SAM_HEAD);
				nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 100, PARAM_ETX);
				aTemp.copyfrom(pAUTHEN->jumin_no, sizeof(pAUTHEN->jumin_no));
				nread += sprintf(SendBuffer+nread, EVENT_STRPARAM_FORMAT, "result.jumin", PARAM_STX, aTemp.strData.c_str(), PARAM_ETX);
#ifndef _TEST_ONLY
				msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif
				logprintf(DEBUG_LEVEL2, "VN_Manager::Recv data(%d) type=AUTHEN, board=%d, channel=%d, jumin=%s, result=%c, reason=%c\n", nLen, nBoard, nChannel, aTemp.strData.c_str(), pAUTHEN->result, pAUTHEN->reason);
			}
			break;
	};
	logprintf(DEBUG_LEVEL1, "VN_Manager::RecvAck end...\n");
	return 0;
}

int VN_MANAGER::ResetConnection()
{
	struct timeval tv;
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL1, "VN_Manager::ResetConnection begin...\n");
	if (m_pMsg)
	{
		delete m_pMsg;
		m_bReady = false;

		m_QueueLock.lock();
		logprintf(DEBUG_LEVEL1, "VN_Manager::ResetConnection Clear Queue (%d)...\n", m_MsgQueue.size());
		while (!m_MsgQueue.empty())
		{
			m_pMsg = (VN_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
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
		m_QueueLock.unlock();
	}
	close(m_sockfd);
	m_sockfd = 0;
	sleep(m_nConnectTimer);
	InitSocket();
	logprintf(DEBUG_LEVEL1, "VN_Manager::ResetConnection end...\n");
	return 0;
}

int VN_MANAGER::RecvFail()
{	
	short nBoard, nChannel;
	unsigned int callid, nread;
	ALARM_MSG spyAlarm;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL1, "VN_Manager::RecvFail begin...\n");
	if (m_pMsg)
	{
#ifndef _TEST_ONLY
		msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);

        memset(&spyAlarm, 0x00, sizeof(spyAlarm));
        spyAlarm.hdr.Len = sizeof(spyAlarm);
		spyAlarm.hdr.MsgID = MSG_ID_FLT;
		spyAlarm.hdr.CmdNo = 0;
		spyAlarm.location = DGM_A+g_nSelfId*16;
		spyAlarm.type = 0;
		spyAlarm.alarmFlag = ALARM_ON;
		spyAlarm.alarmId = 256;
		spyAlarm.extend[0] = 2;
		sprintf(spyAlarm.comment, "°¡»ó¹øÈ£(VNDB) Á¶È¸ Timeout ¹ß»ý (Data=%s)", m_pMsg->data);
#ifndef MODEL
		msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
#endif
#endif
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
//		aTemp.copyfrom(pAUTHEN->jumin_no, sizeof(pAUTHEN->jumin_no));
//		nread += sprintf(SendBuffer+nread, EVENT_STRPARAM_FORMAT, "result.jumin", PARAM_STX, aTemp.strData.c_str(), PARAM_ETX);
		logprintf(DEBUG_ERROR, "VN_Manager::Recv Fail - Timeout\n");
	}
	logprintf(DEBUG_LEVEL1, "VN_Manager::RecvFail end...\n");
	return 0;
}

int VN_MANAGER::SendAlive()
{
	logprintf(DEBUG_LEVEL1, "VN_Manager::SendAlive end...\n");
	m_lastAliveTime = time(NULL);
	m_nCurrentReq = ALIVE_MSG;
	SendMsg();
	logprintf(DEBUG_LEVEL1, "VN_Manager::SendAlive end...\n");
	return 0;
}

#ifdef _TEST_ONLY
void VN_MANAGER::logprintf(char nDebugLevel, char *fmt, ...)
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
	VN_MANAGER aManager;
	char temp[32];
	long start, end;
	int nLoop;
	SAM_HEAD aHdr;

	aManager.Init("147.6.8.202", 9900, 0, "AS1", "AS1", 5, 3, 5);
	aHdr.board = 0;
	aHdr.channel = 0;
	aHdr.callid = 1;
	sleep(5);
	aManager.SendMessage((char*)&aHdr, "8010252V00910");
	//801025-2V00910
	//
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
