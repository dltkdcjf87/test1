#include "rg_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5

extern unsigned char	g_nSelfId;
void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, const char *fmt, ...);
extern void    localSleep(int nSec, int nMSec);
extern char	g_strHost[32];

#define NONE_SOCKET -1

#if 0
const char *RINGOGW_MSG_FORMAT = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\
<rw:sequence rw:count=\"1\" rw:element-type=\"rw:object\"\r\n\
     xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"\r\n\
     xmlns:xsi=\"http://www.w3.org/1999/XMLSchema-instance\"\r\n\
     xmlns:rw=\"http://www.roguewave.com/xmlstream\">\r\n\
     <rw:seq-element rw:pos=\"0\">\r\n\
       <rw:object rw:class=\"RingIDReq\" ID=\"I1\">\r\n\
         <rw:member rw:name=\"hostID\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
         <rw:member rw:name=\"svcID\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
         <rw:member rw:name=\"subnb\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
         <rw:member rw:name=\"callingNb\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
         <rw:member rw:name=\"ringType\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
       </rw:object>\r\n\
    </rw:seq-element>\r\n\
</rw:sequence>";

#endif

int waitForRead(int nHandle, int nTimeout);
int tcpRecv(int nSock, int nLength, char* lpData, int nTimeout);
int changeRcvbuff(char* Rcvbuf, char* chgbuf, int size);

void*    rg_dispatch_thread(void* arg)
{
	RG_MANAGER* ptrManager = (RG_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}

void*    rg_select_thread(void* arg)
{
	RG_MANAGER* ptrManager = (RG_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void*    rg_timer_thread(void* arg)
{
	RG_MANAGER* ptrManager = (RG_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}

RG_MANAGER::RG_MANAGER()
{
	m_pMsg = NULL;
	m_lastAliveTime = 0;
	m_nAliveCount = 0;
	m_nMsgId = 0;
	m_Timer = 0;

	contextNO = 0;

	m_bRGReady = false;
	doReset = false;
	m_nCurrentReq = RG_NONE_MSG;
}

RG_MANAGER::~RG_MANAGER()
{
}

int RG_MANAGER::InitSocket()
{
	int nSocket = 100;
	RG_MSG *newMsg;
	struct timeval tv;
	ALARM_MSG rgAlarm;;

	logprintf(DEBUG_LEVEL3, "Connecting to SCP/PINT Server(%s:%d)...\n", m_strServer, m_nPort);
	m_Timer = time(NULL)+m_nConnectTimer;
	nSocket = TCP_MakeClientEx(m_strServer, m_nPort, 3);
	if (nSocket<0)
	{
		logprintf(DEBUG_ERROR, "SCP/PINT Server - connect fail... (result=%d, err=%d)\n", nSocket, errno);
		m_nCurrentReq = RG_NONE_MSG;
		 m_lastAliveTime = time(NULL);
		//Send alarm - SCP/PINT disconnect
		memset(&rgAlarm, 0x00, sizeof(rgAlarm));
		rgAlarm.hdr.Len = sizeof(rgAlarm);
		rgAlarm.hdr.MsgID = MSG_ID_ALM;
		rgAlarm.hdr.CmdNo = PINT_DISCONNECT_ALARM;
		rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
		rgAlarm.hdr.Time = time(NULL);
		rgAlarm.hdr.To = MGM;
		rgAlarm.hdr.Type = MMC_TYPE_END;
		rgAlarm.location = DGM_A+g_nSelfId*16;
		rgAlarm.alarmId = PINT_DISCONNECT_ALARM;
		rgAlarm.type = ALARM_ON;
		rgAlarm.alarmFlag = ALARM_ON;
		rgAlarm.extend[0] = 2;
		sprintf(rgAlarm.comment, "SCP/PINT connection : DOWN");
		logprintf(DEBUG_LEVEL1, "--------------- ALARM ON : DISCONNECTED \n");
		msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
		return -1;
	}
	else
	{
		//Event set
		m_nAliveCount = 0;
		logprintf(DEBUG_INFO, "SCP/PINT Server successfully connected...(sockfd=%d)\n", nSocket);
		m_SocketMutex.unlock();
		m_sockfd = nSocket;
		m_Timer = 0;
		//Send alarm - RINGO connected
		memset(&rgAlarm, 0x00, sizeof(rgAlarm));
		rgAlarm.hdr.Len = sizeof(rgAlarm);
		rgAlarm.hdr.MsgID = MSG_ID_ALM;
		rgAlarm.hdr.CmdNo = PINT_DISCONNECT_ALARM;
		rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
		rgAlarm.hdr.Time = time(NULL);
		rgAlarm.hdr.To = MGM;
		rgAlarm.hdr.Type = MMC_TYPE_END;
		rgAlarm.location = DGM_A+g_nSelfId*16;
		rgAlarm.alarmId = PINT_DISCONNECT_ALARM;
		rgAlarm.type = ALARM_OFF;
		rgAlarm.alarmFlag = ALARM_OFF;
		rgAlarm.extend[0] = 0;
		sprintf(rgAlarm.comment, "SCP/PINT connection : UP");
		msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
//		m_bRGReady = true;
		logprintf(DEBUG_LEVEL1, "--------------- ALARM OFF : CONNECTED \n");
	}
	logprintf(DEBUG_LEVEL3, "InitSocket end..\n");
	return 0;
}

void RG_MANAGER::Init(char* serverAddr, int nPort, 
		int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2, char* serverID)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "RINGO_MANAGER::Init() begin...\n");
	m_SelectEvent.setMutex(&m_SelectMutex);
	strcpy(m_strServer, serverAddr);
	strcpy(m_strServerID, serverID);
//	strcpy(m_strUserId, userid);
//	strcpy(m_strPasswd, passwd);
	m_nPort = nPort;
	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
	m_nResTimer1 = nResTimer1;
	m_nResTimer2 = nResTimer2;
	m_sockfd = NONE_SOCKET;
	pthread_create(&m_TimerThread, NULL, &rg_timer_thread, (void*)this);
	pthread_create(&m_DispatchThread, NULL, &rg_dispatch_thread, (void*)this);
	pthread_create(&m_SelectThread, NULL, &rg_select_thread, (void*)this);
	InitSocket();
	SendReg();
	logprintf(DEBUG_LEVEL1, "RINGO_MANAGER::Init() end...(AliveTimer=%d, AliveLimit=%d, ConnectTimer=%d, resTimer1=%d, resTimer2=%d, server_ID=%s)\n",
			m_nAliveTimer, m_nAliveLimit, m_nConnectTimer, m_nResTimer1, m_nResTimer2, m_strServerID);
}

int RG_MANAGER::SendMessage(char* hdr, char* svcID, char* subnb, char* callingNb, char* ringType)
{
	RG_MSG *newMsg;
	SAM_HEAD *pHdr = (SAM_HEAD*)hdr;
	logprintf(DEBUG_LEVEL1, "RINGO_MANAGER::SendMessage() begin...\n");
	if (!m_bRGReady)
	{
		logprintf(DEBUG_LEVEL1, "SendMessage() exit because RG_Manager not ready...\n");
		return -1;
	}

	newMsg = new RG_MSG;
	newMsg->nType = RG_QUERY_MSG;
	memset(newMsg->subnb, 0x00, sizeof(newMsg->subnb));
	memset(newMsg->callingNb, 0x00, sizeof(newMsg->callingNb));
	newMsg->board = pHdr->board;
	newMsg->channel = pHdr->channel;
	newMsg->callid = pHdr->callid;
	strncpy(newMsg->subnb, subnb, sizeof(newMsg->subnb)-1);
	strncpy(newMsg->callingNb, callingNb, sizeof(newMsg->callingNb)-1);
	m_QueueLock.lock();
	m_MsgQueue.push((int)newMsg);
	m_QueueLock.unlock();

	logprintf(DEBUG_LEVEL1, "RINGO_MANAGER::SendMessage() end...(board=%d, channel=%d, svcID=%s, subnb=%s, callingNb=%s, ringType=%s\n", 
		newMsg->board, newMsg->channel, svcID, subnb, callingNb, ringType);
	return 0;
}

int RG_MANAGER::Dispatch_Thread()
{
	bool bEmpty;
	time_t aTime;

	logprintf(DEBUG_LEVEL1, "RINGO_Manager::Dispatch_Thread started...\n");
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
			m_pMsg = (RG_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			m_QueueLock.unlock();
			if( m_pMsg == 0x00 ) continue;
//			printf("msg : %p\n", m_pMsg);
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
//			logprintf(DEBUG_LEVEL1, "Queue dispatching ready=%d , alive time=%d...\n", m_bRGReady, aTime);
			if (m_bRGReady&&(m_lastAliveTime + m_nAliveTimer < aTime))
			{
				m_SocketMutex.lock();
				m_lastAliveTime = aTime;
				m_nCurrentReq = RG_ALIVE_MSG;
				//printf("sendlog ...\n");
				SendMsg();
			}
			else
			{
				localSleep(0, 100);
			}
		}
	}
}

int RG_MANAGER::Select_Thread()
{
        int nLoop, ret, nMaxFd, nLen, xLoop;
	fd_set readfds; 
	struct timeval timeout;
	char buffer[4];
	// 2011.03.10. CHIWOO Event_Dispatch() 함수 반환값 저장용 변수 정의.
	int nCode = 1;

	logprintf(DEBUG_LEVEL1, "RINGO_Manager::Select_Thread started...\n");

	while(true)
	{
		// 2011.03.10. CHIWOO Event_Dispatch()에서 수신실패하여 재접속하는 경우 이미 등록요청을 한상태이므로 대기를 무시한다.
		if( nCode >= 0 ) m_SelectEvent.wait();
		// 2011.03.10. CHIWOO 초기값 지정.
		nCode = 1;
		if (m_sockfd==NONE_SOCKET)
		{
			logprintf(DEBUG_ERROR, "RINGO_Manager select NONE_SOCKET...m_sockfd = (%d)\n", m_sockfd);
			sleep(1);
			continue;
		}
		
		FD_ZERO(&readfds);
		FD_SET(m_sockfd, &readfds);
		timeout.tv_sec = m_nResTimer2;
		timeout.tv_usec= 0;
		logprintf(DEBUG_LEVEL1, "RINGO_Manager select working...\n");
		ret = select(m_sockfd+1, &readfds, NULL, NULL, &timeout);
		switch(ret)
		{
			case -1:
				//select error
				logprintf(DEBUG_LEVEL1, "RINGO_Manager select error(%d)...\n", errno);
				nLen = recv(m_sockfd, buffer, 2, 0);
				if (nLen<0)
				{
					ResetConnection();
				}
				break;
			case 0:
				//time-out
				logprintf(DEBUG_LEVEL1, "RINGO_Manager select timeout...\n");
				// 2011.03.10. CHIWOO TIMER_EVENT 는 일단무시. 최대 두번째 시도때 동작함.
				Event_Dispatch(TIMER_EVENT);
				break;
			default:
				if (FD_ISSET(m_sockfd, &readfds))
				{
					logprintf(DEBUG_LEVEL1, "RINGO_Manager select data...\n");
					// 2011.03.10. CHIWOO Event_Dispatch() 반환값 저장.
					nCode = Event_Dispatch(SOCKET_EVENT);
				}
				break;

		}
	}
}

int RG_MANAGER::Timer_Thread()
{
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::Timer_Thread started...\n");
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

//		logprintf(DEBUG_LEVEL1, "RINGO_Manager::Timer_Thread working...last=%d, now=%d\n", m_lastAliveTime, now.tv_sec);
		//CONNECT Timeout
		if (m_Timer>0 && m_Timer < now.tv_sec+1)
		{
			logprintf(DEBUG_LEVEL1, "RINGO_Manager::Timer_Thread connect timeout...\n");
			m_Timer = 0;
			Event_Dispatch(TIMER_EVENT);
		}
#if 1
		//PING-PONG Timeout
		else if (m_lastAliveTime>0 && m_lastAliveTime < now.tv_sec-m_nAliveTimer*m_nAliveLimit)
		{
			logprintf(DEBUG_LEVEL1, "RINGO_Manager::Timer_Thread alive timeout...\n");
			m_Timer = 0;
			m_SelectMutex.unlock();
			m_nCurrentReq = RG_NONE_MSG;
			Event_Dispatch(TIMER_EVENT);
		}
#endif
	}
	pthread_mutex_destroy(&mut);
	pthread_cond_destroy(&con);
}


int RG_MANAGER::GetStatusCode(char* recvBuffer)
{
	RG_SERVICE_RES *pBDY = (RG_SERVICE_RES*)&recvBuffer;
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::GetStatusCode recvBuffer = [%s]...\n", pBDY);
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::GetStatusCode resultcode = [%.4s]...\n", pBDY->resultCode);
	if (strlen(pBDY->resultCode) > 0)
		return atoi(pBDY->resultCode);
	else return -1;

}

int RG_MANAGER::GetRingID(char* recvBuffer, char* ringID)
{
	RG_SERVICE_RES *pBDY = (RG_SERVICE_RES*)&recvBuffer;
	if (strlen(pBDY->RingoID) > 0)
	{
		logprintf(DEBUG_LEVEL1, "GetRingID recvBuffer = [%s]...\n", pBDY);
		strcpy(ringID, pBDY->RingoID);
		return 0;
	}
	else return -1;
}

void RG_MANAGER::makesendtime(char* strData)
{
        long clock;
        struct tm* mydate;

        time(&clock);
        mydate = localtime(&clock);

        sprintf(strData, "%4d-%02d-%02d %02d:%02d:%0.2d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday,
                        mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
}

int RG_MANAGER::SendMsg()
{
	struct timeval tv;
	RG_MSG_HEADER pktHDR;
	RG_SERVICE_REQ pktBDY;
	int nSendLength, nIndex;
	char sendBuffer[1024];
	long clock;
	struct tm* mydate;

	char op_code[4+1];
	char sender[4+1];
	char receiver[4+1];
//	char contextID[20+1];
	char length[4+1];

	mydate = localtime(&clock);
	
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::SendMsg begin (CurrentReq=%d)...\n", m_nCurrentReq);
	if (m_sockfd==NONE_SOCKET)
	{
		logprintf(DEBUG_LEVEL1, "RINGO_Manager::SendMsg exit (socket not ready)...\n");
		return -1;
	}
//	printf("sendmsg :%d\n", m_nCurrentReq);

	memset(sendBuffer, 0x00, sizeof(sendBuffer));

	switch(m_nCurrentReq)
	{
		case RG_REG_MSG:
			contextNO++;
			memset((char*)&pktHDR, 0x20, sizeof(pktHDR));
			sprintf(op_code,  "0010");
			strncpy(pktHDR.op_code, op_code, sizeof(pktHDR.op_code));
/*
			if(g_nSelfId == '0')
			{
				sprintf(sender,   "0101");
				strncpy(pktHDR.sender, sender, sizeof(pktHDR.sender));
			}
			else
			{
				sprintf(sender,   "0102");
				strncpy(pktHDR.sender, sender, sizeof(pktHDR.sender));
			}
*/
			strncpy(pktHDR.sender, m_strServerID, sizeof(pktHDR.sender));
			sprintf(receiver, "3101");
			strncpy(pktHDR.receiver, receiver, sizeof(pktHDR.receiver));
			memset(contextID, 0x00, sizeof(contextID));

			logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendMsg() date info year(%d), mon(%d), day(%d), hour(%d), min(%d), sec(%d), sender(%s), context(%d) \n", 
					mydate->tm_year, mydate->tm_mon, mydate->tm_mday, mydate->tm_hour, mydate->tm_min, mydate->tm_sec, pktHDR.sender, (contextNO%10000));

			sprintf(contextID,"%02d%02d%02d%02d%02d%02d%.4s%04d",
				mydate->tm_year-100, mydate->tm_mon+1, mydate->tm_mday, mydate->tm_hour, mydate->tm_min, mydate->tm_sec, pktHDR.sender, (contextNO%10000));
			contextID[sizeof(pktHDR.contextID)] = '\0';
			strncpy(pktHDR.contextID, contextID, sizeof(pktHDR.contextID));
			sprintf(length,   "0   ");
			strncpy(pktHDR.length, length, sizeof(pktHDR.length));
			memcpy(sendBuffer, (char*)&pktHDR, sizeof(RG_MSG_HEADER));
			send(m_sockfd, sendBuffer, sizeof(RG_MSG_HEADER), 0);
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendMsg() type=REG(%d) time=%u\n", m_nMsgId, time(NULL));
			logprintf(DEBUG_LEVEL1, "RINGO_Manager::SendMsg() data=[%s] \n", sendBuffer);
			break;
		case RG_ALIVE_MSG:
			m_nAliveCount++;
			contextNO++;
			memset((char*)&pktHDR, 0x20, sizeof(pktHDR));
			sprintf(op_code,  "0020");
			strncpy(pktHDR.op_code, op_code, sizeof(pktHDR.op_code));
/*
			if(g_nSelfId == '0')
			{
				sprintf(sender,   "0101");
				strncpy(pktHDR.sender, sender, sizeof(pktHDR.sender));
			}
			else
			{
				sprintf(sender,   "0102");
				strncpy(pktHDR.sender, sender, sizeof(pktHDR.sender));
			}
*/
			strncpy(pktHDR.sender, m_strServerID, sizeof(pktHDR.sender));
			sprintf(receiver, "3101");
			strncpy(pktHDR.receiver, receiver, sizeof(pktHDR.receiver));
			memset(contextID, 0x00, sizeof(contextID));

                        logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendMsg() date info year(%d), mon(%d), day(%d), hour(%d), min(%d), sec(%d), sender(%s), context(%d) \n",
                                        mydate->tm_year, mydate->tm_mon, mydate->tm_mday, mydate->tm_hour, mydate->tm_min, mydate->tm_sec, pktHDR.sender, (contextNO%10000));

			sprintf(contextID,"%02d%02d%02d%02d%02d%02d%.4s%04d",
				mydate->tm_year-100, mydate->tm_mon+1, mydate->tm_mday, mydate->tm_hour, mydate->tm_min, mydate->tm_sec, pktHDR.sender, (contextNO%10000));

			logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendMsg() date info contextID(%s) \n", contextID);

			contextID[sizeof(pktHDR.contextID)] = '\0';
			strncpy(pktHDR.contextID, contextID, sizeof(pktHDR.contextID));
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendMsg() date info pktHDR.contextID(%.20s) \n", pktHDR.contextID);

			sprintf(length,   "0   ");
			strncpy(pktHDR.length, length, sizeof(pktHDR.length));
                        memcpy(sendBuffer, (char*)&pktHDR, sizeof(RG_MSG_HEADER));
			send(m_sockfd, sendBuffer, sizeof(RG_MSG_HEADER), 0);
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendMsg() type=ALIVE(%d) time=%u\n", m_nMsgId, time(NULL));
			logprintf(DEBUG_LEVEL1, "RINGO_Manager::SendMsg() data=[%s] \n", sendBuffer);
			//printf("alive step \n");
			break;
		case RG_QUERY_MSG:
			contextNO++;
			memset((char*)&pktHDR, 0x20, sizeof(pktHDR));
			memset((char*)&pktBDY, 0x20, sizeof(pktBDY));
			sprintf(op_code,  "0030");
			strncpy(pktHDR.op_code, op_code, sizeof(pktHDR.op_code));
//			sprintf(sender,   "0101");
//			strncpy(pktHDR.sender, sender, sizeof(pktHDR.sender));
			strncpy(pktHDR.sender, m_strServerID, sizeof(pktHDR.sender));
			sprintf(receiver, "3101");
			strncpy(pktHDR.receiver, receiver, sizeof(pktHDR.receiver));
			memset(contextID, 0x00, sizeof(contextID));

                        logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendMsg() date info year(%d), mon(%d), day(%d), hour(%d), min(%d), sec(%d), sender(%s), context(%d) \n",
                                        mydate->tm_year, mydate->tm_mon, mydate->tm_mday, mydate->tm_hour, mydate->tm_min, mydate->tm_sec, pktHDR.sender, (contextNO%10000));

			sprintf(contextID,"%02d%02d%02d%02d%02d%02d%.4s%04d",
				mydate->tm_year-100, mydate->tm_mon+1, mydate->tm_mday, mydate->tm_hour, mydate->tm_min, mydate->tm_sec, pktHDR.sender, (contextNO%10000));
			contextID[sizeof(pktHDR.contextID)] = '\0';
			strncpy(pktHDR.contextID, contextID, sizeof(pktHDR.contextID));
			sprintf(length, "40  ");
			strncpy(pktHDR.length, length, sizeof(pktHDR.length));
			memcpy((char*)&pktBDY, (char*)&pktHDR, sizeof(pktHDR));
			memset(pktBDY.subsNo, ' ', sizeof(pktBDY.subsNo));
//			strncpy(pktBDY.subsNo, m_pMsg->subnb, sizeof(pktBDY.subsNo));
			memcpy(pktBDY.subsNo, m_pMsg->subnb, strlen(m_pMsg->subnb));
			memset(pktBDY.callingNo, ' ', sizeof(pktBDY.callingNo));
//			strncpy(pktBDY.callingNo, m_pMsg->callingNb, sizeof(pktBDY.callingNo));
			memcpy(pktBDY.callingNo, m_pMsg->callingNb, strlen(m_pMsg->callingNb));
                        memcpy(sendBuffer, (char*)&pktBDY, sizeof(RG_SERVICE_REQ));
			send(m_sockfd, sendBuffer, sizeof(RG_SERVICE_REQ), 0);
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendMsg() type=QUERY(%d), subnb=%s, callingNb=%s \n", m_nMsgId, m_pMsg->subnb, m_pMsg->callingNb);
			logprintf(DEBUG_LEVEL1, "RINGO_Manager::SendMsg() data=[%s] \n", sendBuffer);
//			g_nSend++;
			break;
	};
	m_SelectMutex.lock();
	m_SelectEvent.signal();
	m_SelectMutex.unlock();
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::SendMsg end...\n");
	return 0;
}

int RG_MANAGER::Event_Dispatch(short event)
{
        // 2011.03.10. CHIWOO 반환변수초기값 설정 추가
	int result = 1;

	logprintf(DEBUG_LEVEL1, "RINGO_Manager::Event_Dispatch begin (event=%s)...\n", event==SOCKET_EVENT ? "SOCKET" : "TIMER");
	switch(event)
	{
		case SOCKET_EVENT:
			result = RecvAck();
			while(result == 1)
				result = RecvAck();
 
		        delete m_pMsg;
		        m_pMsg = NULL;
			
			if ( result <0 )
				ResetConnection();
			m_SocketMutex.unlock();

			break;
		case TIMER_EVENT:
			switch(m_nCurrentReq)
			{
				case RG_ALIVE_MSG:
					if (m_nAliveCount>=m_nAliveLimit)
						ResetConnection();
					else
					{
						SendAlive();
					}
					break;
				case RG_QUERY_MSG:
					SendAlive();
					break;
				case RG_NONE_MSG:
					ResetConnection();
					return 0;
			};
			m_SocketMutex.unlock();
			break;
	};
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::Event_Dispatch end...\n");

	// 2011.03.10. CHIWOO 반환값 추가함.
	return result;
}

int RG_MANAGER::RecvAck()
{
	int nBoard = -1, nChannel = -1;
	unsigned int callid;
	int nLen, nread, nLeft, nStatus;
	SAM_HEAD newHEAD;
	char RecvBuffer[1024], SendBuffer[1024], ringID[128], resultcode[5], ChgBuffer[1024];
	char *ptr = &RecvBuffer[0];
	int strcmp_result;
	char strcmp_temp[21];

	RG_SERVICE_RES *srvBDY = (RG_SERVICE_RES*)&RecvBuffer[0];

	ALARM_MSG rgAlarm;

	logprintf(DEBUG_LEVEL1, "RINGO_Manager::RecvAck begin...\n");

	memset(RecvBuffer, 0x00, sizeof(RecvBuffer));

	/// 2011.03.07. CHIWOO  
	///1. Head/Body 나누어 읽고, body는 길이만큼 읽도록 수정 해야함. 
	///	(패킷>이 분리되어 수신되는 경우 오류발생)
	///2. 수신 해더가 정상 헤더 인지 검사 하고, 비정상인경우 세션종료.

	//if ((nread=recv(m_sockfd, RecvBuffer, sizeof(RG_MSG_HEADER), 0))<=0)
	if( (nread=tcpRecv(m_sockfd, sizeof(RG_MSG_HEADER), RecvBuffer, 1000)) <= 0)
	{
		logprintf(DEBUG_ERROR, "RINGO_Manager::RecvAck header recv error (%d) case#1...#%d\n", nread, __LINE__);
		if (m_pMsg)
		{
			nBoard = m_pMsg->board;
			nChannel = m_pMsg->channel;
			callid = m_pMsg->callid;
                //delete m_pMsg;
                //m_pMsg = NULL;
		}

		if (nBoard>=0&&nChannel>=0)
		{
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::return SRM... Board=%d, Channel=%d\n", nBoard, nChannel);
			newHEAD.id = EVENT_EXT_CALL;
			newHEAD.board = nBoard;
			newHEAD.channel = nChannel;
			newHEAD.callid = callid;
			memcpy(SendBuffer, &newHEAD, sizeof(SAM_HEAD));
			nread = sizeof(SAM_HEAD);
			nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 100, PARAM_ETX);
			msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
		}

		m_SelectMutex.unlock();
//		ResetConnection();
		return -1;
		//
	}

	nLen = nread;
	nLeft = atoi(srvBDY->header.length);

	logprintf(DEBUG_LEVEL2, "RINGO_Manager::RecvAck step#1... nLen=%d, nLeft=%d\n", nLen, nLeft);

	if(tcpRecv(m_sockfd, nLeft, RecvBuffer+sizeof(RG_MSG_HEADER), 1000)<0)
	{
		logprintf(DEBUG_ERROR, "RINGO_Manager::RecvAck body recv error case#2...#%d nLeft=%d, errno=%d\n", __LINE__, nLeft, errno);
                if (m_pMsg)
                {
                        nBoard = m_pMsg->board;
                        nChannel = m_pMsg->channel;
                        callid = m_pMsg->callid;
                //delete m_pMsg;
                //m_pMsg = NULL;
                }

                if (nBoard>=0&&nChannel>=0)
                {
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::return SRM... Board=%d, Channel=%d\n", nBoard, nChannel);
                        newHEAD.id = EVENT_EXT_CALL;
                        newHEAD.board = nBoard;
                        newHEAD.channel = nChannel;
                        newHEAD.callid = callid;
                        memcpy(SendBuffer, &newHEAD, sizeof(SAM_HEAD));
                        nread = sizeof(SAM_HEAD);
			nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 100, PARAM_ETX);
			msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
                }

		m_SelectMutex.unlock();
//		ResetConnection();
                return -1;
	}
#if 0

	ptr += nread;
	while(nLeft > 0)
       	{
		if((nread = recv(m_sockfd, ptr, nLeft, 0)) < 0)
		{
			if(errno == EINTR)  { nread = 0; }
			else 
			{ 
				logprintf(DEBUG_LEVEL1, "RINGO_Manager::RecvAck body recv error case#2...#%d nLeft=%d, errno=%d\n", __LINE__, nLeft, errno);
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
#endif

	if (m_pMsg)
	{
		nBoard = m_pMsg->board;
		nChannel = m_pMsg->channel;
		callid = m_pMsg->callid;
		//delete m_pMsg;
		//m_pMsg = NULL;
	}
	
	
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::header op_code=[%.4s] \n", srvBDY->header.op_code);
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::header contextID=[%.20s]\n", srvBDY->header.contextID);
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::       contextID=[%s]\n", contextID);

	changeRcvbuff(RecvBuffer, ChgBuffer, nLen+nLeft);
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::   recv=[%s]\n", RecvBuffer);
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::chgrecv=[%s]\n", ChgBuffer);
	
	switch(m_nCurrentReq)
	{
		case RG_REG_MSG:
			strcmp_result = strncmp(contextID, srvBDY->header.contextID, sizeof(srvBDY->header.contextID));
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::strcmp result=[%d] \n", strcmp_result);
			if (strncmp(srvBDY->header.op_code, "0011", sizeof(srvBDY->header.op_code)) != 0 || strcmp_result != 0)
			{
				logprintf(DEBUG_ERROR, "RINGO_Manager::Recv other data op_code=[%.4s], contextID=[%.20s] \n", srvBDY->header.op_code, srvBDY->header.contextID);
				logprintf(DEBUG_ERROR, "%.*s\n", nLen + nLeft, RecvBuffer);
				return 1;
			}
			memset(resultcode, 0x00, sizeof(resultcode));
                        strncpy(resultcode, srvBDY->resultCode, 4);
                        nStatus = atoi(resultcode);
//			logprintf(DEBUG_LEVEL1, "%s\n", RecvBuffer);
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::Recv data(%d) type=REG_ACK, Status=%.4s\n", nLen, srvBDY->resultCode);
			if(atoi(resultcode)!=0)
			{
				return -1;
//				ResetConnection();
			}
			else
			{
				m_bRGReady = true;
				logprintf(DEBUG_INFO, "RINGO_Manager::RG SERVICE START\n");
			}
			break;
		case RG_ALIVE_MSG:
			strcmp_result = strncmp(contextID, srvBDY->header.contextID, sizeof(srvBDY->header.contextID));
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::strcmp result=[%d] \n", strcmp_result);
			if ((strncmp(srvBDY->header.op_code, "0021", sizeof(srvBDY->header.op_code)) != 0) || (strcmp_result != 0))
			{
				logprintf(DEBUG_ERROR, "RINGO_Manager::Recv other data op_code=[%.4s], contextID=[%.20s] \n",srvBDY->header.op_code, srvBDY->header.contextID);
				return 1;
			}
			m_nAliveCount--;
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::Recv data(%d) type=ALIVE_ACK, AliveCount=%d\n", nLen, m_nAliveCount);
//			logprintf(DEBUG_LEVEL1, "%s\n", RecvBuffer);
			break;
		case RG_QUERY_MSG:
			strcmp_result = strncmp(contextID, srvBDY->header.contextID, sizeof(srvBDY->header.contextID));
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::strcmp result=[%d] \n", strcmp_result);
			if (strncmp(srvBDY->header.op_code, "0031", sizeof(srvBDY->header.op_code)) != 0 || strcmp_result != 0)
			{
				logprintf(DEBUG_ERROR, "RINGO_Manager::Recv other data op_code=[%.4s], contextID=[%.20s] \n",srvBDY->header.op_code, srvBDY->header.contextID);
				return 1;
			}
			memset(resultcode, 0x00, sizeof(resultcode));
			strncpy(resultcode, srvBDY->resultCode, 4);
			nStatus = atoi(resultcode);
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::Recv data(%d) type=QUERY_RESPONSE#1, Status=[%s](%d)\n", nLen, resultcode, nStatus);
//			logprintf(DEBUG_LEVEL1, "%s\n", RecvBuffer);
			if (nBoard>=0&&nChannel>=0)
			{
				newHEAD.id = EVENT_EXT_CALL;
				newHEAD.board = nBoard;
				newHEAD.channel = nChannel;
				newHEAD.callid = callid;
				memcpy(SendBuffer, &newHEAD, sizeof(SAM_HEAD));
				nread = sizeof(SAM_HEAD);
				memset(ringID, 0x00, sizeof(ringID));
				strncpy(ringID, srvBDY->RingoID, 21);
				logprintf(DEBUG_LEVEL1, "RINGO_Manager ringID[%.21s] \n", srvBDY->RingoID);
				if (atoi(ringID)==0)
				{
					strncpy(ringID, srvBDY->RingoID+21, 21);
					logprintf(DEBUG_LEVEL1, "RINGO_Manager ringID[%s] \n", ringID);
				}
				if (nStatus!=0)
				{
					nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nStatus, PARAM_ETX);
					msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
//					g_nRecvFail++;
				}
				else
				{
					nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
					nread += sprintf(SendBuffer+nread, EVENT_STRPARAM_FORMAT, "result.ringid", PARAM_STX, ringID, PARAM_ETX);
					msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
//					g_nRecvOK++;
				}
#ifdef _TEST_ONLY
				msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif
				logprintf(DEBUG_LEVEL2, "RINGO_Manager::Recv data(%d) type=QUERY_RESPONSE#2, SendToSRM board=%d, channel=%d, ringID=%s, result=%d\n", nLen, nBoard, nChannel, ringID, nStatus);
			}
			break;
	};
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::RecvAck end...\n");
	return 0;
}

int RG_MANAGER::ResetConnection()
{
	struct timeval tv;
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_INFO, "RINGO_Manager::ResetConnection begin...\n");
	if (doReset==false)
		doReset = true;	
	else
	{
		logprintf(DEBUG_ERROR, "RINGO_Manager::ResetConnection ignored...\n");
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
	m_bRGReady = false;

		m_lastAliveTime = 0;
		m_QueueLock.lock();
		logprintf(DEBUG_LEVEL2, "RINGO_Manager::ResetConnection Clear Queue (%d)...\n", m_MsgQueue.size());
		while (!m_MsgQueue.empty())
		{
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::ResetConnection continue...\n");
			m_pMsg = (RG_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			if (!m_pMsg) continue;
			if (m_pMsg->nType != RG_QUERY_MSG)
				continue;
			nBoard = m_pMsg->board;
			nChannel = m_pMsg->channel;
			logprintf(DEBUG_LEVEL2, "RINGO_Manager::ResetConnection data board=%c channel=%d...\n", nBoard, nChannel);
			callid = m_pMsg->callid;
			delete m_pMsg;
			m_pMsg = NULL;
			newHEAD.id = EVENT_EXT_CALL;
			newHEAD.board = nBoard;
			newHEAD.channel = nChannel;
			newHEAD.callid = callid;
			memcpy(SendBuffer, &newHEAD, sizeof(SAM_HEAD));
			nread = sizeof(SAM_HEAD);
			nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
#ifdef _TEST_ONLY
			msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif
		}
		m_QueueLock.unlock();
	
	sleep(m_nResTimer1);
	InitSocket();
	SendReg();
	doReset = false;	
	logprintf(DEBUG_INFO, "RINGO_Manager::ResetConnection end... m_sockfd = %d\n", m_sockfd);
	return 0;
}

int RG_MANAGER::RecvFail()
{	
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::RecvFail begin...\n");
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
		memcpy(SendBuffer, &newHEAD, sizeof(SAM_HEAD));
		nread = sizeof(SAM_HEAD);
		nread += sprintf(SendBuffer+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
#ifdef _TEST_ONLY
		msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif
	}
	logprintf(DEBUG_LEVEL1, "RINGO_Manager::RecvFail end...\n");
	return 0;
}

int RG_MANAGER::SendAlive()
{
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendAlive start...\n");
	m_lastAliveTime = time(NULL);
	m_nCurrentReq = RG_ALIVE_MSG;
	SendMsg();
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::SendAlive end...\n");
	return 0;
}

int RG_MANAGER::SendReg()
{
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::Send Register Message...\n");
	m_lastAliveTime = time(NULL);
	m_nCurrentReq = RG_REG_MSG;
	SendMsg();
	logprintf(DEBUG_LEVEL2, "RINGO_Manager::Send Register Message end...\n");
	return 0;
}



#ifdef _TEST_ONLY

void RG_MANAGER::logprintf(char nDebugLevel, char *fmt, ...)
{
//	if ( nDebugLevel<DEBUG_LEVEL2 ) return;
	if ( nDebugLevel<DEBUG_LEVEL3 ) return;

	va_list arg;

	va_start(arg, fmt);
	vprintf(fmt, arg);
	va_end(arg);
}

int main(int argc, char* argv[])
{
        signal(SIGHUP,  SIG_IGN);
        signal(SIGPIPE, SIG_IGN);
        signal(SIGALRM, SIG_IGN);
	pthread_t	tid;


	RG_MANAGER aManager;
	RG_MANAGER bManager;
//	RG_MANAGER cManager;
	char temp[32];
	long start, end;
	int nLoop, xLoop, nMax = 100;
	SAM_HEAD aHdr;

	if (argc==2) nMax = atoi(argv[1]);

	aManager.Init("211.33.129.218", 12348, 30, 3, 5, 3, 3);
//	aManager.Init("222.106.149.38", 9409, 30, 3, 5, 3, 3);
	bManager.Init("211.33.129.218", 12348, 30, 3, 5, 3, 3);
//	cManager.Init("222.106.149.38", 9409, 30, 3, 5, 3, 3);

#if 0
	aHdr.board = 0;
	aHdr.channel = 1234;
	aHdr.id = 1000+nLoop;
	aHdr.callid = 2000+nLoop;
	printf("init - step#1\n");
	sleep(2);
	printf("Send data...\n");
	aManager.SendMessage((char*)&aHdr, "", "07077259201", "07077003000", "119");
	printf("Send data end...\n");
	sleep(2);
//	bManager.SendMessage((char*)&aHdr, "", "010203410340", "0102311234", "119");
//	sleep(2);
//	cManager.SendMessage((char*)&aHdr, "", "010203410041", "0102311234", "119");
//	sleep(2);
//	aManager.SendMessage((char*)&aHdr, "", "010203410040", "0102311234", "119");
//	bManager.SendMessage((char*)&aHdr, "", "010203410040", "0102311234", "119");
//	cManager.SendMessage((char*)&aHdr, "", "010203410040", "0102311234", "119");
//	sleep(2);
//	if (nMax==0) exit(0);
#endif
	
	xLoop=0;
	while(true)
	{
	sleep(2);
#if 1
		for(nLoop=0;nLoop<nMax;nLoop++)
		{
			start = time(NULL);
			aHdr.board = xLoop%4;
			aHdr.channel =  nLoop;
			aHdr.id = 1000+nLoop;
			aHdr.callid = 2000+nLoop;
			if (aHdr.board==0)
				aManager.SendMessage((char*)&aHdr, "", "07077259201", "07077003000", "119");
			else if (aHdr.board==1)
				bManager.SendMessage((char*)&aHdr, "", "07077259201", "07077003000", "119");
			else if (aHdr.board==2)
				aManager.SendMessage((char*)&aHdr, "", "07077259201", "07077003000", "119");
			else if (aHdr.board==3)
				bManager.SendMessage((char*)&aHdr, "", "07077259201", "07077003000", "119");
			end = time(NULL);
		}
		printf("---------------board=%d Max=%d s:%u ~ e:%u----------------\n", xLoop%5, nMax, start, end);
		sleep(1);
		printf("---------------Send=%d\tRecvFail=%d\tRecvOK=%d ----------------\n", g_nSend, g_nRecvFail, g_nRecvOK);
#endif
		xLoop++;
	}
	printf("step#3\n");
}
#endif

/// 2011.03.07. CHIWOO 소켓 대기 함수 추가.
int waitForRead(int nHandle, int nTimeout)
{
  int i;
  fd_set          rSet;
  fd_set          eSet;
  struct          timeval timeout;
  struct          timeval* pttimeout = &timeout;

  if(nTimeout == 0) pttimeout = NULL;

  while( true )
  {
    FD_ZERO( &rSet );
    FD_ZERO( &eSet );

    FD_SET( nHandle, &rSet );
    FD_SET( nHandle, &eSet );

    timeout.tv_sec = nTimeout / 1000;
    timeout.tv_usec = (nTimeout % 1000) * 1000;
    i = select( nHandle+1, &rSet, NULL, &eSet, pttimeout );
    if(i < 0) return -1;
    if(i == 0) return 0;    // Timeout

    // 장애가 있는경우 eSet에 값이 저장되면서, i가 양수오는구나.
    if( FD_ISSET( nHandle, &eSet ) ) return -1;
    if( FD_ISSET( nHandle, &rSet ) ) break;  // Read Ready!!
  }

  FD_ZERO(&rSet);

  return 1;
}


int tcpRecv(int nSock, int nLength, char* lpData, int nTimeout)
{
  int nRecvLen, nRecvedLen;
  int nCode;

  nRecvedLen = 0;
  while(nLength > nRecvedLen)
  {
    nCode = waitForRead(nSock, nTimeout);
    logprintf(DEBUG_LEVEL2, "RINGO_Manager::tcpRecv nCode=(%d)\n", nCode);
    if(nCode == 0) return -1;
    if(nCode != 1) return -2;

    nRecvLen = ::recv(nSock, lpData+nRecvedLen, nLength - nRecvedLen, 0);
    logprintf(DEBUG_LEVEL2, "RINGO_Manager::tcpRecv nRecvLen=(%d)\n", nRecvLen);
    if(nRecvLen <= 0) return -3;
    nRecvedLen += nRecvLen;
  }

  *(lpData + nRecvedLen) = 0x00;

  return nRecvedLen;
}


int changeRcvbuff(char* Rcvbuf, char* chgbuf, int size)
{
	int NullCount = 0;
	memset(chgbuf, 0x00, sizeof(chgbuf));

	for(int i=0; i<size; i++)
	{
		if(Rcvbuf[i] == '\0')
		{
			chgbuf[i] = '.';
			NullCount++;
		}
		else
		{
			chgbuf[i] = Rcvbuf[i];
		}
	}

	chgbuf[size] = '\0';
	logprintf(DEBUG_LEVEL2, " NULL CHAR = (%d)\n", NullCount);
		
	return 0;
}
