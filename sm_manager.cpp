#include "sm_manager.h"

int	g_smSockfd[2];
#ifndef _TEST_ONLY
extern unsigned char	g_nASId;
extern unsigned char	g_nSelfId;
extern unsigned int	g_stsBind_Req;
extern unsigned int	g_stsBind_Success;
extern unsigned int	g_stsBind_Fail;
extern unsigned int	g_stsDeliver_Req;
extern unsigned int	g_stsDeliver_Success;
extern unsigned int	g_stsDeliver_Fail;
extern unsigned int	g_stsReport_Success;
extern unsigned int	g_stsReport_Invalid;
extern unsigned int	g_stsReport_Poweroff;
extern unsigned int	g_stsReport_Hidden;
extern unsigned int	g_stsReport_TermFull;
extern unsigned int	g_stsReport_Etc;
extern "C"
{
void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, char *fmt, ...);
extern void send_sql(char* strSQL);
extern void    localSleep(int nSec, int nMSec);
}
#else

#define SGM_ORCL_MSG_ID  0xD006

unsigned char           g_nASId=0;
unsigned char           g_nSelfId=0;
unsigned int		g_stsBind_Req = 0;
unsigned int		g_stsBind_Success = 0;
unsigned int		g_stsBind_Fail = 0;
unsigned int		g_stsDeliver_Req = 0;
unsigned int		g_stsDeliver_Success = 0;
unsigned int		g_stsDeliver_Fail = 0;
unsigned int		g_stsReport_Success = 0;
unsigned int		g_stsReport_Invalid = 0;
unsigned int		g_stsReport_Poweroff = 0;
unsigned int		g_stsReport_Hidden = 0;
unsigned int		g_stsReport_TermFull = 0;
unsigned int		g_stsReport_Etc = 0;
unsigned int		g_stsRingId_Req = 0;
unsigned int		g_stsRingId_Success = 0;
unsigned int		g_stsRingId_Fail = 0;

void send_sql(char* strSQL)
{
	int nIndex;
	char strQuery[984];
	memset(strQuery, 0x00, sizeof(strQuery));
	strQuery[0] = 1;
	nIndex = 16;
	nIndex += sprintf(strQuery+nIndex, "%s", strSQL);
	msendsig(nIndex, SGM, SGM_ORCL_MSG_ID, (unsigned char*)strQuery);
}

#endif

#define DBM_MSG_ID 0xC001

void dbm_send_sql(char* strSQL)
{
        char *msg;
        DBM_HDR *head;
        char *body;
        int nIndex;

        msg = new char[2048];   //ok
        head = (DBM_HDR*)(msg);
        body = msg + sizeof(DBM_HDR);

        memset(msg, 0x00, 2048);
        (*head).board = 0;
        (*head).channel = 0;

        nIndex = strlen(strSQL);
        memcpy(body, strSQL, nIndex);

        nIndex += sizeof(DBM_HDR);

        msendsig(nIndex, DBM, DBM_MSG_ID, (unsigned char*)msg);

        delete [] msg;
}


void*    sm_dispatch_thread(void* arg)
{
	SM_MANAGER* ptrManager = (SM_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}

void*    sm_select_thread(void* arg)
{
	SM_MANAGER* ptrManager = (SM_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void*    sm_timer_thread(void* arg)
{
	SM_MANAGER* ptrManager = (SM_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}

SM_MANAGER::SM_MANAGER()
{
	m_pMsg = NULL;
	g_smSockfd[0] = -1;
	g_smSockfd[1] = -1;
	m_lastAliveTime[0] = 0;
	m_lastAliveTime[1] = 0;
	m_nAliveCount[0] = 0;
	m_nAliveCount[1] = 0;
	m_nMsgId = 0;
	m_Timer[0] = 0;
	m_Timer[1] = 0;

	m_bReady[0] = false;
	m_bReady[1] = false;
	m_nCurrentReq = SM_NONE_MSG;

}

SM_MANAGER::~SM_MANAGER()
{
}

void SM_MANAGER::Suspend()
{
	int nSock;
	logprintf(DEBUG_LEVEL1, "SM_Manager::Suspend() begin...\n");

	m_Timer[0] = 0;
	m_Timer[1] = 0;
	if (g_smSockfd[0]>0)
	{
		nSock = g_smSockfd[0];
		g_smSockfd[0] = -1;
		close(nSock);
	}
	m_bReady[0] = false;
	if (g_smSockfd[1]>0)
	{
		nSock = g_smSockfd[1];
		g_smSockfd[1] = -1;
		close(nSock);
	}
	m_bReady[1] = false;
	m_lastAliveTime[0] = 0;
	m_lastAliveTime[1] = 0;
	m_nAliveCount[0] = 0;
	m_nAliveCount[1] = 0;
	if (m_pMsg!=NULL)
	{
		delete m_pMsg;
		m_pMsg = NULL;
	}
	m_nCurrentReq = SM_NONE_MSG;
	logprintf(DEBUG_LEVEL1, "SM_Manager::Suspend() end...\n");
}

void SM_MANAGER::Resume()
{
	logprintf(DEBUG_LEVEL1, "SM_Manager::Resume() begin...\n");
	InitSocket(2);
	logprintf(DEBUG_LEVEL1, "SM_Manager::Resume() end...\n");
}

int SM_MANAGER::InitSocket(int nSide)
{
	int nSocket = -1;
	SM_MSG *newMsg;
	struct timeval tv;
	ALARM_MSG ismcAlarm;

	logprintf(DEBUG_LEVEL1, "SM_Manager::InitSocket() begin (side=%d)...\n", nSide);
	if ((nSide==0||nSide==2)&&(g_smSockfd[0]<0))
	{
		logprintf(DEBUG_LEVEL3, "Connecting to ISMC Server_A(%s:%d)...\n", m_strServer_A, m_nPort);
		nSocket = TCP_MakeClientEx(m_strServer_A, m_nPort, m_nConnectTimer);
		if (nSocket<0)
		{
			//
			logprintf(DEBUG_ERROR, "ISMC Server_A(%s) - connect fail...\n",  m_strServer_A);
			m_Timer[0] = time(NULL)+m_nConnectTimer;
//			if (nSide==2)
			{
				//Send alarm - ISMC disconnect
#ifdef OAMSV5_MODE
                char    szCommentV5[8][64];

                memset(szCommentV5, 0x00, sizeof(szCommentV5));
                sprintf(szCommentV5[0], "%s", m_strServer_A);
                sprintf(szCommentV5[1], "%s", "Fail");
                SEND_AlarmV2(MSG_ID_ALM, ISMC_A_DISCONNECT_ALARM, DGM_A+g_nSelfId*16, ISMC_A_DISCONNECT_ALARM, DGM_A+g_nSelfId*16, ALARM_ON, 2, szCommentV5);
#else
				memset(&ismcAlarm, 0x00, sizeof(ismcAlarm));
				ismcAlarm.hdr.Len = sizeof(ismcAlarm);
				ismcAlarm.hdr.MsgID = MSG_ID_ALM;
				ismcAlarm.hdr.CmdNo = ISMC_A_DISCONNECT_ALARM;
				ismcAlarm.hdr.From = DGM_A+g_nSelfId*16;
				ismcAlarm.hdr.Time = time(NULL);
				ismcAlarm.hdr.To = MGM;
				ismcAlarm.hdr.Type = MMC_TYPE_END;
				ismcAlarm.location = DGM_A+g_nSelfId*16;
				ismcAlarm.alarmId = ISMC_A_DISCONNECT_ALARM;
				ismcAlarm.type = ALARM_ON;
				ismcAlarm.alarmFlag = ALARM_ON;
				ismcAlarm.extend[0] = 2;
				sprintf(ismcAlarm.comment, "ISMC Primary session : DOWN");
				msendsig(sizeof(ismcAlarm), MGM, MSG_ID_ALM, (BYTE*)&ismcAlarm);
#endif
			}
		}
		else
		{
			//Event set
			newMsg = new SM_MSG;
			newMsg->nType = SM_BIND_MSG_A;
			newMsg->data[0] = '\0';
			g_smSockfd[0] = nSocket;
			logprintf(DEBUG_LEVEL3, "ISMC Server_A(%s) successfully connected...(sockfd=%d)\n", m_strServer_A, nSocket);
			m_QueueLock.lock();
			m_MsgQueue.push((long)newMsg);
			m_QueueLock.unlock();
			//Reload Queue
			if (g_smSockfd[1]<0)
				ReloadQueue();
//			m_SocketMutex.unlock();
		}
	}
	nSocket = -1;
	if ((nSide==1||nSide==2)&&(g_smSockfd[1]<0))
	{
#ifdef _TEST_ONLY
		logprintf(DEBUG_LEVEL3, "Connecting to ISMC Server_B(%s:%d)...\n", m_strServer_B, m_nPort+1);
		nSocket = TCP_MakeClientEx(m_strServer_B, m_nPort+1, m_nConnectTimer);
#else
		logprintf(DEBUG_LEVEL3, "Connecting to ISMC Server_B(%s:%d)...\n", m_strServer_B, m_nPort);
		nSocket = TCP_MakeClientEx(m_strServer_B, m_nPort, m_nConnectTimer);
#endif
		if (nSocket<0)
		{
			//
			logprintf(DEBUG_ERROR, "ISMC Server_B(%s) - connect fail...\n", m_strServer_B);
			m_Timer[1] = time(NULL)+m_nConnectTimer;
//			if (nSide==2)
			{
				//Send alarm - ISMC disconnect
#ifdef OAMSV5_MODE
                char    szCommentV5[8][64];

                memset(szCommentV5, 0x00, sizeof(szCommentV5));
                sprintf(szCommentV5[0], "%s", m_strServer_B);
                sprintf(szCommentV5[1], "%s", "Fail");
                SEND_AlarmV2(MSG_ID_ALM, ISMC_B_DISCONNECT_ALARM, DGM_A+g_nSelfId*16, ISMC_B_DISCONNECT_ALARM, DGM_A+g_nSelfId*16, ALARM_ON, 2, szCommentV5);
#else
				memset(&ismcAlarm, 0x00, sizeof(ismcAlarm));
				ismcAlarm.hdr.Len = sizeof(ismcAlarm);
				ismcAlarm.hdr.MsgID = MSG_ID_ALM;
				ismcAlarm.hdr.CmdNo = ISMC_B_DISCONNECT_ALARM;
				ismcAlarm.hdr.From = DGM_A+g_nSelfId*16;
				ismcAlarm.hdr.Time = time(NULL);
				ismcAlarm.hdr.To = MGM;
				ismcAlarm.hdr.Type = MMC_TYPE_END;
				ismcAlarm.location = DGM_A+g_nSelfId*16;
				ismcAlarm.alarmId = ISMC_B_DISCONNECT_ALARM;
				ismcAlarm.type = ALARM_ON;
				ismcAlarm.alarmFlag = ALARM_ON;
				ismcAlarm.extend[0] = 2;
				sprintf(ismcAlarm.comment, "ISMC Secondary session : DOWN");
#ifndef MODEL
				msendsig(sizeof(ismcAlarm), MGM, MSG_ID_ALM, (BYTE*)&ismcAlarm);
#endif
#endif
			}
		}
		else
		{
			//Event set
			logprintf(DEBUG_LEVEL3, "ISMC Server_B(%s) successfully connected...(sockfd=%d)\n", m_strServer_B , nSocket);
			newMsg = new SM_MSG;
			newMsg->nType = SM_BIND_MSG_B;
			newMsg->data[0] = '\0';
			g_smSockfd[1] = nSocket;
			m_QueueLock.lock();
			m_MsgQueue.push((long)newMsg);
			m_QueueLock.unlock();
			//Reload Queue
			if (g_smSockfd[0]<0)
				ReloadQueue();
//			m_SocketMutex.unlock();
		}
	}
	logprintf(DEBUG_LEVEL1, "SM_Manager::InitSocket() end...\n");
	return 0;
}

void SM_MANAGER::Init(char* serverAddr1, char* serverAddr2, int nPort, char* aTID, 
		char* userid, char* passwd, char* userid2, char* passwd2, int nSelectTime,
		int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "SM_Manager::Init() begin...\n");
	m_SelectEvent.setMutex(&m_SelectMutex);
	strcpy(m_strServer_A, serverAddr1);
	strcpy(m_strServer_B, serverAddr2);
	strcpy(m_strUserId_A, userid);
	strcpy(m_strPasswd_A, passwd);
	strcpy(m_strUserId_B, userid2);
	strcpy(m_strPasswd_B, passwd2);
	m_nPort = nPort;
	strcpy(m_strTID, aTID);
	m_nSelectTime = nSelectTime;
	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
	m_nResTimer1 = nResTimer1;
	m_nResTimer2 = nResTimer2;
	pthread_create(&m_TimerThread, NULL, &sm_timer_thread, (void*)this);
	pthread_create(&m_DispatchThread, NULL, &sm_dispatch_thread, (void*)this);
	pthread_create(&m_SelectThread, NULL, &sm_select_thread, (void*)this);
	logprintf(DEBUG_LEVEL1, "SM_Manager::Init() end...(AliveTimer=%d, AliveLimit=%d, ConnectTimer=%d, resTimer1=%d, resTimer2=%d)\n",
			m_nAliveTimer, m_nAliveLimit, m_nConnectTimer, m_nResTimer1, m_nResTimer2);
}

int SM_MANAGER::SendMessage(char* hdr, char* from, char* to, char* callback, char* data, char* service)
{
	SM_MSG *newMsg;
	SAM_HEAD *pHdr = (SAM_HEAD*)hdr;
        long clock;
        struct tm* mydate;
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage() begin...\n");

	newMsg = new SM_MSG;
	newMsg->nType = SM_DELIVER_MSG;
	memset(newMsg->data, 0x00, sizeof(newMsg->data));
	newMsg->board = pHdr->board;
	newMsg->channel = pHdr->channel;
	newMsg->callid = pHdr->callid;
        time(&clock);
        mydate = localtime(&clock);
	m_nMsgId++;
//	strncpy(newMsg->service, service, sizeof(newMsg->service)-1); //by SH, add service triger for statistics
	if (strcmp(service, "V_FMCC") == 0 || strcmp(service, "IPHONE") == 0)
	{
		mydate->tm_hour = mydate->tm_hour+24;
		strncpy(newMsg->service, service, sizeof(newMsg->service)-1);
	}
	else
	{
		strcpy(newMsg->service, "V_MMCM");
	}
	sprintf(newMsg->SN, "%02d%02d%02d%03d", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, m_nMsgId%1000);
	strncpy(newMsg->from, from, sizeof(newMsg->from)-1);
	strncpy(newMsg->to, to, sizeof(newMsg->to)-1);
	strncpy(newMsg->callback, callback, sizeof(newMsg->callback)-1);
	if (strcmp(service, "V_FMCC") == 0)
		sMap.insert(make_pair(newMsg->SN, callback));
	else if(strcmp(service, "IPHONE") != 0)
		sMap.insert(make_pair(newMsg->SN, service));
//	logprintf(DEBUG_LEVEL2, "*********** check SN=[%s], newMsg->callback=[%s], callback=[%s]\n", newMsg->SN, newMsg->callback, callback);
	strncpy(newMsg->data, data, sizeof(newMsg->data)-1);
	SaveToFile(newMsg);
	if (!m_bReady[0]&&!m_bReady[1])
	{
		logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage() - board=%d, ch=%d, callid=%u exit because SM_Manager not ready...\n", newMsg->board, newMsg->channel, newMsg->callid);
		return -1;
	}
	m_QueueLock.lock();
	m_MsgQueue.push((long)newMsg);
	m_QueueLock.unlock();

	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage() end... size=%d sn=%s, board=%d, channel=%d, data=%s, service=%s\n", m_MsgQueue.size(), newMsg->SN, newMsg->board, newMsg->channel, data, newMsg->service);
	return 0;
}

int SM_MANAGER::SaveToFile(SM_MSG *newMsg)
{
	FILE* saveFile;
	char strFile[128];
	logprintf(DEBUG_LEVEL1, "SM_Manager::SaveToFile() begin...\n");

	sprintf(strFile, SM_QUEUE_FILE, newMsg->SN);
	saveFile = fopen(strFile, "w");
	if (saveFile==NULL)
	{
		//
		logprintf(DEBUG_LEVEL1, "SM_Manager::SaveToFile() - File[%s] open fail...\n", strFile);
		return -1;
	}
	fwrite((char*)newMsg, sizeof(SM_MSG), 1, saveFile);
	fclose(saveFile);
	logprintf(DEBUG_LEVEL1, "SM_Manager::SaveToFile() end...\n");
	return 1;
}

int SM_MANAGER::ReloadQueue()
{
	DIR *dp;
	FILE *qFile;
	struct dirent *dir_entry;
       	int count = 0;
	char strFile[128];
	SM_MSG *newMsg;
	logprintf(DEBUG_LEVEL1, "SM_Manager::ReloadQueue() begin...\n");

       	if((dp = opendir(SM_QUEUE_PATH)) == NULL) 
	{
                logprintf(DEBUG_ERROR, "SM_Manager::ReloadQueue() - Queue directory open fail...\n");
                return -1;
       	}

	while(true) 
	{
		if((dir_entry = readdir(dp)) == NULL) break;
		if((dir_entry->d_name[0]!='S')||(dir_entry->d_name[3]!='Q')) continue;
		
		sprintf(strFile, "%s%s", SM_QUEUE_PATH, dir_entry->d_name);
		qFile = fopen(strFile, "r");
		newMsg = new SM_MSG;
		fread((char*)newMsg, sizeof(SM_MSG), 1, qFile);
		fclose(qFile);
		logprintf(DEBUG_LEVEL1, "SM_Manager::ReloadQueue() name=[%s] msg=0x%x type=%d, board=%d, ch=%d, callid=%u\n\t+ from=%s, to=%s, callback=%s, data=[%s]\n", dir_entry->d_name, (char*)newMsg,	
			newMsg->nType, newMsg->board, newMsg->channel, newMsg->callid, 
			newMsg->from, newMsg->to, newMsg->callback, newMsg->data);
		m_QueueLock.lock();
		m_MsgQueue.push((long)newMsg);
		m_QueueLock.unlock();
                count++;
        }
	closedir(dp);
	logprintf(DEBUG_LEVEL2, "SM_Manager - ReloadQueue done(count=%d size=%d)...\n", count, m_MsgQueue.size());
	logprintf(DEBUG_LEVEL1, "SM_Manager::ReloadQueue() end...\n");
       	return count;
}

int SM_MANAGER::Dispatch_Thread()
{
	bool bEmpty;
	time_t aTime;
	int nCount;

	g_smSockfd[0] = -1;
	g_smSockfd[1] = -1;
	logprintf(DEBUG_LEVEL1, "SM_Manager::Dispatch_Thread started...\n");
	while(true)
	{
//		logprintf(DEBUG_LEVEL1, "SM_Manager::Dispatch_Thread running...\n");
		if (g_smSockfd[0]==-1&&g_smSockfd[1]==-1)
		{
			sleep(5);
			continue;
		}
		if (!m_bReady[0]&&m_nCurrentReq==SM_BIND_MSG_A)
			continue;
		if (!m_bReady[1]&&m_nCurrentReq==SM_BIND_MSG_B)
			continue;
		m_QueueLock.lock();
		bEmpty = m_MsgQueue.empty();
		m_QueueLock.unlock();
		if (!bEmpty && nCount<MAX_REPEAT_COUNT)
		{
			logprintf(DEBUG_LEVEL1, " + Queue dispatching step#0 ready=%d|%d (size=%d, current=%d)...\n", m_bReady[0], m_bReady[1], m_MsgQueue.size(), m_nCurrentReq);
			m_QueueLock.lock();
			m_pMsg = (SM_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			m_QueueLock.unlock();
			logprintf(DEBUG_LEVEL1, " + Queue dispatching step#1 (size=%d, type=%d, SN=%s)...\n", m_MsgQueue.size(), m_pMsg->nType, m_pMsg->SN);
//			m_SocketMutex.lock();
			if (m_pMsg==NULL)
			{
				logprintf(DEBUG_LEVEL1, " + Queue dispatching step#3 - pMsg is NULL...\n");
//				m_SocketMutex.unlock();
				continue;
			}
			m_nCurrentReq = m_pMsg->nType;
			if (m_bReady[0])
				m_lastAliveTime[0] = time(NULL);
			else if (m_bReady[1])
				m_lastAliveTime[1] = time(NULL);

			logprintf(DEBUG_LEVEL1, " + Queue dispatching step#2 (size=%d, type=%d)...\n", m_MsgQueue.size(), m_nCurrentReq);
			SendMsg();
			nCount++;
		}
		else
		{
			aTime = time(NULL);
			if (m_bReady[0] && m_lastAliveTime[0] + m_nAliveTimer < aTime)
			{
//				logprintf(DEBUG_LEVEL1, " + Queue dispatching step#1 Primary - ALIVE...\n");
//				m_SocketMutex.lock();
				m_lastAliveTime[0] = aTime;
				if (m_bReady[1] && m_lastAliveTime[1] + m_nAliveTimer < aTime)
					m_lastAliveTime[1] = aTime;
				m_nCurrentReq = SM_ALIVE_MSG;
				SendMsg();
			}
			else if ((!m_bReady[0] || nCount==MAX_REPEAT_COUNT) && m_bReady[1] && m_lastAliveTime[1] + m_nAliveTimer < aTime)
			{
				m_lastAliveTime[1] = aTime;
				m_nCurrentReq = SM_ALIVE_MSG;
				SendMsg();
			}
			else
			{
				localSleep(0, 100);
			}
			nCount = 0;
		}
	}
}

int SM_MANAGER::Select_Thread()
{
        int nLoop, ret, nMaxFd, nLen, xLoop, nSide = 0;
	fd_set readfds; 
	struct timeval timeout;
	struct timespec waittime;
	char buffer[4];
	g_smSockfd[0] = -1;
	g_smSockfd[1] = -1;
	logprintf(DEBUG_LEVEL1, "SM_Manager::Select_Thread started...\n");
	while(true)
	{
		waittime.tv_sec = time(NULL)+m_nSelectTime;
		waittime.tv_nsec = 0;
		ret = m_SelectEvent.timedwait(&waittime);
		if (g_smSockfd[0]==-1&&g_smSockfd[1]==-1)
		{
			sleep(1);
			continue;
		}
		FD_ZERO(&readfds);
		if (g_smSockfd[0]>0) FD_SET(g_smSockfd[0], &readfds);
		if (g_smSockfd[1]>0) FD_SET(g_smSockfd[1], &readfds);
		if (m_nCurrentReq==SM_BIND_MSG_A||m_nCurrentReq==SM_BIND_MSG_B)
			timeout.tv_sec = m_nResTimer2;
		else
			timeout.tv_sec = m_nResTimer1;
		timeout.tv_usec= 0;
		if (g_smSockfd[0]>g_smSockfd[1])
		{
			ret = select(g_smSockfd[0]+1, &readfds, NULL, NULL, &timeout);
		}
		else
		{
			ret = select(g_smSockfd[1]+1, &readfds, NULL, NULL, &timeout);
		}
		switch(ret)
		{
			case -1:
				//select error
				logprintf(DEBUG_LEVEL1, "SM_Manager select error(%d)...\n", errno);
				if (g_smSockfd[0]>0)
				{
					nLen = recv(g_smSockfd[0], buffer, 2, 0);
					if (nLen<0)
					{
						ResetConnection(0);
					}
				}
				if (g_smSockfd[1]>0)
				{
					nLen = recv(g_smSockfd[1], buffer, 2, 0);
					if (nLen<0)
					{
						ResetConnection(1);
					}
				}
				break;
			case 0:
				//time-out
				logprintf(DEBUG_LEVEL1, "SM_Manager select timeout...\n");
#if 0
				if (g_smSockfd[0]>g_smSockfd[1])
					Event_Dispatch(0, TIMER_EVENT);
				else
					Event_Dispatch(1, TIMER_EVENT);
#endif
//				m_SocketMutex.unlock();
				break;
			default:
				if (g_smSockfd[0]>0&&FD_ISSET(g_smSockfd[0], &readfds))
				{
					logprintf(DEBUG_LEVEL1, " + SM_Manager - select data from Primary[%d]...\n", g_smSockfd[0]);
					if (Event_Dispatch(0, SOCKET_EVENT)<0)
					{
						ResetConnection(0);
					}

				}
				else if (g_smSockfd[1]>0&&FD_ISSET(g_smSockfd[1], &readfds))
				{
					logprintf(DEBUG_LEVEL1, " + SM_Manager - select data from Secondary[%d]...\n", g_smSockfd[1]);
					if (Event_Dispatch(1, SOCKET_EVENT)<0)
					{
						ResetConnection(1);
					}
				}
//				m_SocketMutex.unlock();
				break;

		}
		logprintf(DEBUG_LEVEL1, "SM_Manager::Select_Thread wait again...\n");
	}
}

int SM_MANAGER::Timer_Thread()
{
	logprintf(DEBUG_LEVEL1, "SM_Manager::Timer_Thread started...\n");
	struct  timespec        timeout;
        struct  timeval         now;
        pthread_mutex_t         mut;
        pthread_cond_t          con;

	g_smSockfd[0] = -1;
	g_smSockfd[1] = -1;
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

		if (m_Timer[0]>0 && m_Timer[0] <= now.tv_sec+1)
		{
			logprintf(DEBUG_LEVEL2, "SM_Manager::Timer_Thread Alarmed_A(timer=%u)...\n", m_Timer[0]);
			m_Timer[0] = 0;
			InitSocket(0);
		}
		if (m_Timer[1]>0 && m_Timer[1] <= now.tv_sec+1)
		{
			logprintf(DEBUG_LEVEL2, "SM_Manager::Timer_Thread Alarmed_B(timer=%u)...\n", m_Timer[1]);
			m_Timer[1] = 0;
			InitSocket(1);
		}
	}
	pthread_mutex_destroy(&mut);
	pthread_cond_destroy(&con);
}

void SM_MANAGER::makesendtime(char* strData)
{
        long clock;
        struct tm* mydate;

        time(&clock);
        mydate = localtime(&clock);

        sprintf(strData, "%4d%02d%02d%02d%02d%02d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday,
                        mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
}

int SM_MANAGER::SendMsg()
{
	struct timeval tv;
	ISMC_BIND pktBIND;
	ISMC_HDR pktALIVE;
	ISMC_DELIVER pktDELIVER;
	ISMC_HDR pktREL;
	int trylock, ret;
	fd_set writefds, exceptfds; 
	struct timeval timeout;
	char strTemp[16];
	SM_MSG *pMsg;

	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg begin (CurrentReq=%d)...\n", m_nCurrentReq);
	switch(m_nCurrentReq)
	{
		case SM_BIND_MSG_A:
			sprintf(pktBIND.HDR.MSGTYPE, "%d", SM_BIND);
			sprintf(pktBIND.HDR.MSGLEN, "%d", 32);
			memset(pktBIND.ID, 0x20, sizeof(pktBIND.ID));
			memset(pktBIND.PWD, 0x20, sizeof(pktBIND.PWD));
			strcpy(pktBIND.ID, m_strUserId_A);
//			pktBIND.ID[strlen(m_strUserId_A)] = ' ';
			strcpy(pktBIND.PWD, m_strPasswd_A);
//			pktBIND.PWD[strlen(m_strPasswd_A)] = ' ';
			send(g_smSockfd[0], &pktBIND, sizeof(ISMC_BIND), 0);
//			logprintHex(DEBUG_LEVEL1, (char*)&pktBIND, sizeof(ISMC_BIND), "BIND");
			g_stsBind_Req++;
			logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg()_A type=BIND(%d)\n", m_nMsgId++);
			break;
		case SM_BIND_MSG_B:
			sprintf(pktBIND.HDR.MSGTYPE, "%d", SM_BIND);
			sprintf(pktBIND.HDR.MSGLEN, "%d", 32);
			memset(pktBIND.ID, 0x20, sizeof(pktBIND.ID));
			memset(pktBIND.PWD, 0x20, sizeof(pktBIND.PWD));
			strcpy(pktBIND.ID, m_strUserId_B);
//			pktBIND.ID[strlen(m_strUserId_B)] = ' ';
			strcpy(pktBIND.PWD, m_strPasswd_B);
//			pktBIND.PWD[strlen(m_strPasswd_B)] = ' ';
			send(g_smSockfd[1], &pktBIND, sizeof(ISMC_BIND), 0);
//			logprintHex(DEBUG_LEVEL1, (char*)&pktBIND, sizeof(ISMC_BIND), "BIND");
			g_stsBind_Req++;
			logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg()_B type=BIND(%d)\n", m_nMsgId++);
			break;
		case SM_ALIVE_MSG:
			if (m_bReady[0] && g_smSockfd[0]>0) 
			{
				sprintf(pktALIVE.MSGTYPE, "%d", SM_ALIVE);
				sprintf(pktALIVE.MSGLEN, "%d", 0);
				logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg(side[%d]=%d) type=ALIVE(%d)\n", 0, g_smSockfd[0], m_nMsgId++);
				FD_ZERO(&writefds);
				FD_ZERO(&exceptfds);
				FD_SET(g_smSockfd[0], &writefds);
				FD_SET(g_smSockfd[0], &exceptfds);
				timeout.tv_sec = 0;
				timeout.tv_usec= 10000;
				ret = select(g_smSockfd[0]+1, NULL, &writefds, &exceptfds, &timeout);
				switch(ret)
				{
					case -1: //select error
						logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg side=0 - error...\n");
						break;
					case 0: //time-out
						logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg side=0 - timeout...\n");
						break;
					default:
						send(g_smSockfd[0], &pktALIVE, sizeof(ISMC_HDR), 0);
						m_nAliveCount[0]++;
						break;
				}
			}
			if (m_bReady[1] && g_smSockfd[1]>0) 
			{
				sprintf(pktALIVE.MSGTYPE, "%d", SM_ALIVE);
				sprintf(pktALIVE.MSGLEN, "%d", 0);
				logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg(side[%d]=%d) type=ALIVE(%d)\n", 1, g_smSockfd[1], m_nMsgId++);
				FD_ZERO(&writefds);
				FD_ZERO(&exceptfds);
				FD_SET(g_smSockfd[1], &writefds);
				FD_SET(g_smSockfd[1], &writefds);
				timeout.tv_sec = 0;
				timeout.tv_usec= 10000;
				ret = select(g_smSockfd[1]+1, NULL, &writefds, &exceptfds, &timeout);
				switch(ret)
				{
					case -1: //select error
						logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg side=1 - error...\n");
						break;
					case 0: //time-out
						logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg side=1- timeout...\n");
						break;
					default:
						send(g_smSockfd[1], &pktALIVE, sizeof(ISMC_HDR), 0);
						m_nAliveCount[1]++;
						break;
				}
			}
			break;
		case SM_DELIVER_MSG:
			memset(&pktDELIVER, 0x20, sizeof(pktDELIVER));
			sprintf(pktDELIVER.HDR.MSGTYPE, "%d", SM_DELIVER);
			sprintf(pktDELIVER.HDR.MSGLEN, "%d", 310);
			strcpy(pktDELIVER.TID, m_strTID);
//			pktDELIVER.TID[strlen(m_strTID)] = ' ';
			strcpy(pktDELIVER.ORGADDR, m_pMsg->from);
//			pktDELIVER.ORGADDR[strlen(m_pMsg->from)] = ' ';
			strcpy(pktDELIVER.DSTADDR, m_pMsg->to);
//			pktDELIVER.DSTADDR[strlen(m_pMsg->to)] = ' ';
			strcpy(pktDELIVER.CALLBACK, m_pMsg->callback);
//			pktDELIVER.CALLBACK[strlen(m_pMsg->callback)] = ' ';
			strcpy(pktDELIVER.TEXT, m_pMsg->data);
//			pktDELIVER.TEXT[strlen(m_pMsg->data)] = ' ';
//			memcpy(pktDELIVER.SN, m_pMsg->SN, 10);
			strcpy(pktDELIVER.SN, m_pMsg->SN);
//			memcpy(pktDELIVER.SN, m_pMsg->SN, 10);
//			memset(strTemp, 0x00, sizeof(strTemp));
//			strcpy(strTemp, m_pMsg->service);
			//-------------------------------------------------------------------------------
			// add by godrm 2008.06.26
			// To save sending-log for ISMC
			memset(m_strSQL, 0x00, sizeof(m_strSQL));	
			sprintf(m_strSQL, "INSERT INTO TBL_SMS_LOG (AS_IDX, AS_SVC_CODE, SERIAL_NUM, ORIG_ADDR, TERM_ADDR, CALLBACK_ADDR, DELIVER_TIME) VALUES (%d, '%s', '%s', '%s', '%s', '%s', TO_CHAR(SYSDATE, 'YYYYMMDDHH24MISS'))", g_nASId, m_pMsg->service, pktDELIVER.SN, pktDELIVER.ORGADDR, pktDELIVER.DSTADDR, pktDELIVER.CALLBACK);
			send_sql(m_strSQL);
			//-------------------------------------------------------------------------------
			if (m_bReady[0])
				send(g_smSockfd[0], &pktDELIVER, sizeof(ISMC_DELIVER), 0);
			else if (m_bReady[1])
				send(g_smSockfd[1], &pktDELIVER, sizeof(ISMC_DELIVER), 0);
			g_stsDeliver_Req++;
			logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg() type=DELIVER(sn=%s), from=%s, to=%s, data=[%s]\n", m_pMsg->SN, m_pMsg->from, m_pMsg->to, m_pMsg->data);
			break;
	};
	if (m_pMsg)
	{
		pMsg = m_pMsg;
		m_pMsg = NULL;
		delete pMsg;
	}
	trylock = m_SelectMutex.trylock();
	m_SelectEvent.signal();
	if (trylock==0)
		m_SelectMutex.unlock();
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg end...\n");
	return 0;
}

int SM_MANAGER::Event_Dispatch(int nSide, short event)
{
	logprintf(DEBUG_LEVEL1, "SM_Manager::Event_Dispatch begin (side=%d, event=%s)...\n", nSide, event==SOCKET_EVENT ? "SOCKET" : "TIMER");
	switch(event)
	{
		case SOCKET_EVENT:
			if ( RecvAck(nSide)<0 )
			{
				logprintf(DEBUG_LEVEL1, "SM_Manager::Event_Dispatch reset end...\n");
				return -1;
			}
			break;
		case TIMER_EVENT:
			switch(m_nCurrentReq)
			{
				case SM_BIND_MSG_A:
				case SM_BIND_MSG_B:
					break;
				case SM_ALIVE_MSG:
					if (m_nAliveCount[nSide]>=m_nAliveLimit)
						ResetConnection(nSide);
					else
						SendAlive();
					break;
				case SM_DELIVER_MSG:
					SendAlive();
					RecvFail();
					break;
				case SM_NONE_MSG:
					ResetConnection(nSide);
					return 0;
			};
			break;
	};
	logprintf(DEBUG_LEVEL1, "SM_Manager::Event_Dispatch end...\n");
	return 0;
}

int SM_MANAGER::SendCDR(ISMC_REPORT *pREPORT)
{
	
	cstring aTemp;
        long clock, clock2;
        struct tm* mydate;
        struct tm* mydate2;
	char strOrg[33], strDst[33], strFullSN[11], strSN[11], strDeliverTime[15], strSendTime[15], strNow[10], strHH[3], tempSN[11], tempcallback[33], service[10];
	char sendbuff[1024], strSessionId[64];
	char *buff = sendbuff + sizeof(CGM_HDR);
	CGM_HDR *hdr = (CGM_HDR*)sendbuff;
	int length, nResult, hh_data;

	logprintf(DEBUG_LEVEL1, "SM_Manager::SendCDR begin...\n");

	aTemp.copyfrom(pREPORT->SN, sizeof(pREPORT->SN));
	strcpy(strSN, aTemp.strData.c_str());
	memset(strFullSN, 0x00, sizeof(strFullSN));
	strcpy(strFullSN, strSN);
	strSN[6] = '\0';
	memset(strHH, 0x00, sizeof(strHH));
	strncpy(strHH, strSN, 2);
	hh_data = atoi(strHH);
	aTemp.copyfrom(pREPORT->RESULT, sizeof(pREPORT->RESULT));
	strcpy(strNow, aTemp.strData.c_str());
	nResult = atoi(strNow);
//	if (nResult!=6)
	aTemp.copyfrom(pREPORT->ORGADDR, sizeof(pREPORT->ORGADDR));
	strcpy(strOrg, aTemp.strData.c_str());
//	sprintf(strOrg, "tel:%s", aTemp.strData.c_str());
	aTemp.copyfrom(pREPORT->DSTADDR, sizeof(pREPORT->DSTADDR));
	strcpy(strDst, aTemp.strData.c_str());
//	sprintf(strDst, "tel:%s", aTemp.strData.c_str());
	aTemp.copyfrom(pREPORT->DELIVERTIME, sizeof(pREPORT->DELIVERTIME));
	strcpy(strDeliverTime, aTemp.strData.c_str());
	//-------------------------------------------------------------------------------
	// add by godrm 2008.06.26
	// To save sending-log for ISMC
	memset(m_strSQL, 0x00, sizeof(m_strSQL));	
	sprintf(m_strSQL, "UPDATE TBL_SMS_LOG SET REPORT_TIME=TO_CHAR(SYSDATE, 'YYYYMMDDHH24MISS'), REPORT_RESULT=%d WHERE AS_IDX=%d AND SERIAL_NUM='%s' AND ORIG_ADDR='%s' AND TERM_ADDR='%s' ", nResult, g_nASId, strFullSN, strOrg, strDst );
	send_sql(m_strSQL);

//test	if (strNow[0]!='0')
	if (strNow[0]!='6')
	{
		logprintf(DEBUG_LEVEL2, "SM_Manager::SendCDR ignored sn=%s result=%s...\n", strSN, strNow);
		sMap.erase(strFullSN);
		return -1;
	}
	//by SH,add cdr off (V_FMCC)
	if(hh_data >= 24)
	{
		logprintf(DEBUG_LEVEL2, "cdr off sn=%s...\n", strFullSN);
		memset(m_strSQL, 0x00, sizeof(m_strSQL));

		cc_Map = sMap.find(strFullSN);
		if(cc_Map!=sMap.end())
		{
			sprintf(m_strSQL, "exec SP_V_CC_SMS_SETINFO('%s', '%s')", strOrg, (cc_Map->second).c_str());
			sMap.erase(strFullSN);
			logprintf(DEBUG_LEVEL2, "send DBM sql(%s)...\n",m_strSQL);
			dbm_send_sql(m_strSQL);
			return 0;
		}
		else
		{
			logprintf(DEBUG_LEVEL2, "NOT find data(SN)...\n");
			return -1;
		}
	}
	//-------------------------------------------------------------------------------
        time(&clock);
        mydate = localtime(&clock);
        sprintf(strNow, "%02d%02d%02d", mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
	if (strcmp(strSN, strNow)>0)
	{	//yesterday
        	time(&clock2);
		clock2 = clock2 - 24*60*60;
	        mydate2 = localtime(&clock2);
	        sprintf(strSendTime, "%4d%02d%02d%s", mydate2->tm_year+1900, mydate2->tm_mon+1, mydate2->tm_mday, strSN);
		logprintf(DEBUG_LEVEL2, "SM_Manager::SendCDR process sn=%s now=%s (yesterday=%d)...\n", strSN, strNow, mydate2->tm_mday);
	}
	else
	{	//today
	        sprintf(strSendTime, "%4d%02d%02d%s", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, strSN);
		logprintf(DEBUG_LEVEL2, "SM_Manager::SendCDR process sn=%s result=%d now=%s (today=%d)...\n", strSN, nResult, strNow, mydate->tm_mday);
	}

        initAVP(buff, 1024);

	sprintf(strSessionId, "%04d%02d%02d%s@ascs.bcn.kt.com", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, aTemp.strData.c_str());
	addAVP2(buff, 263, strSessionId);
	addAVP2(buff, 1, strOrg);
	sprintf(strSessionId, "%u", time(NULL));
	addAVP2(buff, 55, strSessionId);
	addAVP2(buff, 444, strOrg);
	addAVP2(buff, 450, "0");

	addAVP2(buff, 886, "");
	addAVP2(buff, 899, "1");
	addAVP2(buff, 897, strOrg);

       	addAVP2(buff, 1201, "");
       	addAVP2(buff, 899, "1");
       	addAVP2(buff, 897, strDst);

       	addAVP2(buff, 1211, "7");
       	addAVP2(buff, 1220, "0");

       	addAVP2(buff, 1101, "KT");

	//by SH, add service info in sms CDR data(a-server)
	memset(service, 0x00, sizeof(service));
	//default
	strcpy(service, "1898");

	cc_Map = sMap.find(strFullSN);
	if(cc_Map!=sMap.end())
	{
		logprintf(DEBUG_LEVEL2, "find sMap SN=[%s], service=[%s]\n", (cc_Map->first).c_str(), (cc_Map->second).c_str());
		strcpy(service, (cc_Map->second).c_str());
		sMap.erase(strFullSN);
	}

	addAVP2(buff, 1102, service);
        addAVP2(buff, 12010, strSendTime); 	//startime
        addAVP2(buff, 12011, strDeliverTime); 	//endtime

        length = getLengthAVP(buff);
        length = length + sizeof(CGM_HDR);
        
        (*hdr).event_id = CDR_EVENT_SMS;
        (*hdr).session_id = 0;
        (*hdr).bd = 0;
        (*hdr).ch = 0;
        (*hdr).reason = 0x00;
	msendsig(length, CGM, CGM_MSG_ID, (unsigned char*)sendbuff);

	logprintf(DEBUG_LEVEL1, "SM_Manager::SendCDR end (sn=%s, send=%s, delivery=%s)...\n", aTemp.strData.c_str(), strSendTime, strDeliverTime);
}

int SM_MANAGER::RecvAck(int nSide)
{
	short nBoard = -1, nChannel = -1;
	unsigned int callid;
	int nLen, nread, nLeft, nResult, nType;
	SAM_HEAD newHEAD;
	char RecvBuffer[256], SendBuffer[128];
	char *ptr = &RecvBuffer[0];
	SM_MSG *pMsg;
	ISMC_BIND_ACK *pBIND = (ISMC_BIND_ACK*)&RecvBuffer[0];
	ISMC_HDR *pALIVE = (ISMC_HDR*)&RecvBuffer[0];
	ISMC_DELIVER_ACK *pDELIVER = (ISMC_DELIVER_ACK*)&RecvBuffer[0];
	ISMC_REPORT *pREPORT = (ISMC_REPORT*)&RecvBuffer[0];
	ISMC_REPORT_ACK pktREPORT_ACK;
	cstring aTemp;

        int nLoop, ret, nMaxFd, xLoop;
	fd_set readfds; 
	struct timeval timeout;
	char buffer[16], SN[16];
	char strFile[128];
	ALARM_MSG ismcAlarm;

	logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck begin...\n");
RecvAgain:
	memset(RecvBuffer, 0x00, sizeof(RecvBuffer));
	ptr = &RecvBuffer[0];
	if ((nread=recv(g_smSockfd[nSide], RecvBuffer, 8, 0))<=0)
	{
		logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck error - side[%d] (%d) case#1...#%d\n", nSide, nread, __LINE__);
		return -1;
		//
	}

	memcpy(buffer, pALIVE->MSGTYPE, 4);
	buffer[4] = '\0';
	nType = atoi(buffer);
	nLeft = atoi(pALIVE->MSGLEN);
	nLen = nLeft;
//	nLeft = nLen - nread;
	ptr += nread;
	logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck recv continue(type=%d, left=%d)...\n", nType, nLeft);
	while(nLeft > 0)
       	{
		if((nread = recv(g_smSockfd[nSide], ptr, nLeft, 0)) < 0)
		{
			if(errno == EINTR)  { nread = 0; }
			else 
			{ 
				logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck error - side[%d] case#2...#%d\n", nSide, __LINE__);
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
	memcpy(buffer, pDELIVER->RESULT, 4);
	buffer[4] = '\0';
	nResult = atoi(buffer);
	if (nType==SM_REPORT)
	{
		aTemp.copyfrom(pREPORT->SN, 10);
		logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d) type=REPORT, sn=%s, result=%d\n", nLen, aTemp.strData.c_str(), nResult);
		//--->
		sprintf(pktREPORT_ACK.HDR.MSGTYPE, "%d", SM_REPORT_ACK);
		sprintf(pktREPORT_ACK.HDR.MSGLEN, "%d", 4);
		sprintf(pktREPORT_ACK.RESULT, "0");
		send(g_smSockfd[nSide], &pktREPORT_ACK, sizeof(ISMC_REPORT_ACK), 0);
		m_lastAliveTime[nSide] = time(NULL);
		switch(nResult)
		{
			case 6: //Success
				g_stsReport_Success++;
				break;
			case 7:
				g_stsReport_Invalid++;
				break;
			case 8:
				g_stsReport_Poweroff++;
				break;
			case 9:
				g_stsReport_Hidden++;
				break;
			case 10:
				g_stsReport_TermFull++;
				break;
			default:
				g_stsReport_Etc++;
				break;
		}
		SendCDR(pREPORT);
		logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg() type=REPORT_ACK\n");
		logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck end...\n");
		return 0;
	}
	switch(nType)
	{
		case SM_BIND_ACK:
			if (nSide==0)
			{
				logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d)_A type=BIND_ACK, result=%d\n", nLen, nResult);
				if (nResult==smE_OK)
				{
					m_bReady[0] = true;
					//.
					//Send alarm - ISMC connected
#ifdef OAMSV5_MODE
                    char    szCommentV5[8][64];

                    memset(szCommentV5, 0x00, sizeof(szCommentV5));
                    sprintf(szCommentV5[0], "%s", m_strServer_A);
                    sprintf(szCommentV5[1], "%s", "Succ");
                    SEND_AlarmV2(MSG_ID_ALM, ISMC_A_DISCONNECT_ALARM, DGM_A+g_nSelfId*16, ISMC_A_DISCONNECT_ALARM, DGM_A+g_nSelfId*16, ALARM_OFF, 2, szCommentV5);
#else
					memset(&ismcAlarm, 0x00, sizeof(ismcAlarm));
					ismcAlarm.hdr.Len = sizeof(ismcAlarm);
					ismcAlarm.hdr.MsgID = MSG_ID_ALM;
					ismcAlarm.hdr.CmdNo = ISMC_A_DISCONNECT_ALARM;
					ismcAlarm.hdr.From = DGM_A+g_nSelfId*16;
					ismcAlarm.hdr.Time = time(NULL);
					ismcAlarm.hdr.To = MGM;
					ismcAlarm.hdr.Type = MMC_TYPE_END;
					ismcAlarm.location = DGM_A+g_nSelfId*16;
					ismcAlarm.alarmId = ISMC_A_DISCONNECT_ALARM;
					ismcAlarm.type = ALARM_OFF;
					ismcAlarm.alarmFlag = ALARM_OFF;
					ismcAlarm.extend[0] = 0;
					sprintf(ismcAlarm.comment, "ISMC Primary session : UP");
					g_stsBind_Success++;
					msendsig(sizeof(ismcAlarm), MGM, MSG_ID_ALM, (BYTE*)&ismcAlarm);
#endif
				}
				else
				{
					g_stsBind_Fail++;
					return -2;
				}
				break;
			}
			else if (nSide==1)
			{
				logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d)_B type=BIND_ACK, result=%d\n", nLen, nResult);
				if (nResult==smE_OK)
				{
					m_bReady[1] = true;
					//.
					//Send alarm - ISMC connected
#ifdef OAMSV5_MODE
                    char    szCommentV5[8][64];

                    memset(szCommentV5, 0x00, sizeof(szCommentV5));
                    sprintf(szCommentV5[0], "%s", m_strServer_B);
                    sprintf(szCommentV5[1], "%s", "Succ");
                    SEND_AlarmV2(MSG_ID_ALM, ISMC_B_DISCONNECT_ALARM, DGM_A+g_nSelfId*16, ISMC_B_DISCONNECT_ALARM, DGM_A+g_nSelfId*16, ALARM_OFF, 2, szCommentV5);
#else
					memset(&ismcAlarm, 0x00, sizeof(ismcAlarm));
					ismcAlarm.hdr.Len = sizeof(ismcAlarm);
					ismcAlarm.hdr.MsgID = MSG_ID_ALM;
					ismcAlarm.hdr.CmdNo = ISMC_B_DISCONNECT_ALARM;
					ismcAlarm.hdr.From = DGM_A+g_nSelfId*16;
					ismcAlarm.hdr.Time = time(NULL);
					ismcAlarm.hdr.To = MGM;
					ismcAlarm.hdr.Type = MMC_TYPE_END;
					ismcAlarm.location = DGM_A+g_nSelfId*16;
					ismcAlarm.alarmId = ISMC_B_DISCONNECT_ALARM;
					ismcAlarm.type = ALARM_OFF;
					ismcAlarm.alarmFlag = ALARM_OFF;
					ismcAlarm.extend[0] = 0;
					sprintf(ismcAlarm.comment, "ISMC Secondary session : UP");
					g_stsBind_Success++;
					msendsig(sizeof(ismcAlarm), MGM, MSG_ID_ALM, (BYTE*)&ismcAlarm);
#endif
				}
				else
				{
					g_stsBind_Fail++;
					return -2;
				}
			}
			break;
		case SM_ALIVE_ACK:
			m_nAliveCount[nSide]--;
			if (m_nAliveCount[nSide]<0)
				m_nAliveCount[nSide]=0;
			logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d) type=ALIVE_ACK[%d], AliveCount=%d\n", nLen, nSide, m_nAliveCount[nSide]);
			break;
		case SM_DELIVER_ACK:
			aTemp.copyfrom(pREPORT->SN, 10);
			strcpy(SN, aTemp.strData.c_str());
#if 0
			if (m_pMsg)
			{
				pMsg = m_pMsg;
				nBoard = m_pMsg->board;
				nChannel = m_pMsg->channel;
				callid = m_pMsg->callid;
				m_pMsg = NULL;
				delete pMsg;
			}
#endif
			sprintf(strFile, SM_QUEUE_REMOVE, SN); 
			logprintf(DEBUG_LEVEL1, "SM_Manager::Recv data sn=%s, result=%d\n\t[%s]\n", SN, nResult, strFile);
			system(strFile);
			if (nResult==0)
				g_stsDeliver_Success++;
			else
				g_stsDeliver_Fail++;
			//-------------------------------------------------------------------------------
			// add by godrm 2008.06.26
			// To save sending-log for ISMC
			memset(m_strSQL, 0x00, sizeof(m_strSQL));
			sprintf(m_strSQL, "UPDATE TBL_SMS_LOG SET DELIVER_RESULT=%d WHERE AS_IDX=%d AND SERIAL_NUM='%s'", nResult, g_nASId, SN);
			send_sql(m_strSQL);
#if 0
			logprintf(DEBUG_LEVEL2, "****************** TEST *******************\n", nLen, SN, nResult);
			SendCDR(pREPORT);
#endif
			//-------------------------------------------------------------------------------
			logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d) type=DELIVER_ACK, sn=%s result=%d\n", nLen, SN, nResult);
			break;
	};

	FD_ZERO(&readfds);
	FD_SET(g_smSockfd[nSide], &readfds);
	timeout.tv_sec = 0;
	timeout.tv_usec= 10000;
	ret = select(g_smSockfd[nSide]+1, &readfds, NULL, NULL, &timeout);
	switch(ret)
	{
		case -1: //select error
			logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck - side=%d recv try#1...\n", nSide);
			break;
		case 0: //time-out
			logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck - side=%d recv try#2...\n", nSide);
			break;
		default:
			if (FD_ISSET(g_smSockfd[nSide], &readfds))
			{
				logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck recv again...\n");
				goto RecvAgain;
			}
			break;
	}
	if (g_smSockfd[1 - nSide]>0)
	{
		nSide = 1 - nSide;
		FD_ZERO(&readfds);
		FD_SET(g_smSockfd[nSide], &readfds);
		timeout.tv_sec = 0;
		timeout.tv_usec= 10000;
		ret = select(g_smSockfd[nSide]+1, &readfds, NULL, NULL, &timeout);
		switch(ret)
		{
			case -1: //select error
				logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck - side=%d recv try#3...\n", nSide);
				break;
			case 0: //time-out
				logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck - side=%d recv try#4...\n", nSide);
				break;
			default:
				if (FD_ISSET(g_smSockfd[nSide], &readfds))
				{
					logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck recv again...\n");
					goto RecvAgain;
				}
				break;
		}
	}
	logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck end...\n");
	return 0;
}

int SM_MANAGER::ResetConnection(int nSide)
{
	struct timeval tv;
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	SM_MSG* pMsg;
	ALARM_MSG ismcAlarm;
	char SendBuffer[128];

	logprintf(DEBUG_LEVEL1, "SM_Manager::ResetConnection begin (side=%d)...\n", nSide);
	if (g_smSockfd[nSide]>0)
	{
		m_bReady[nSide] = false;
		nread = g_smSockfd[nSide];
		g_smSockfd[nSide] = -1;
		close(nread);
		m_nAliveCount[nSide]=0;
		m_Timer[nSide] = time(NULL)+m_nConnectTimer;
		//.
		//Send alarm - ISMC disconnect
#ifdef OAMSV5_MODE
        char    szCommentV5[8][64];
        char    szIp[64]={0};
        int     alarmId = (nSide) ? ISMC_B_DISCONNECT_ALARM : ISMC_A_DISCONNECT_ALARM;

        memset(szCommentV5, 0x00, sizeof(szCommentV5));

        if(nSide == 0) strcpy(szIp, m_strServer_A);
        else strcpy(szIp, m_strServer_B);
        sprintf(szCommentV5[0], "%s", szIp);
        sprintf(szCommentV5[1], "%s", "Fail");
        SEND_AlarmV2(MSG_ID_ALM, alarmId, DGM_A+g_nSelfId*16, alarmId, DGM_A+g_nSelfId*16, ALARM_ON, 2, szCommentV5);
#else
		memset(&ismcAlarm, 0x00, sizeof(ismcAlarm));
		ismcAlarm.hdr.Len = sizeof(ismcAlarm);
		ismcAlarm.hdr.MsgID = MSG_ID_ALM;
		ismcAlarm.hdr.CmdNo = (nSide) ? ISMC_B_DISCONNECT_ALARM : ISMC_A_DISCONNECT_ALARM;
		ismcAlarm.hdr.From = DGM_A+g_nSelfId*16;
		ismcAlarm.hdr.Time = time(NULL);
		ismcAlarm.hdr.To = MGM;
		ismcAlarm.hdr.Type = MMC_TYPE_END;
		ismcAlarm.location = DGM_A+g_nSelfId*16;
		ismcAlarm.alarmId = (nSide) ? ISMC_B_DISCONNECT_ALARM : ISMC_A_DISCONNECT_ALARM;
		ismcAlarm.type = ALARM_ON;
		ismcAlarm.alarmFlag = ALARM_ON;
		ismcAlarm.extend[0] = 2;
		sprintf(ismcAlarm.comment, "ISMC %s session : DOWN", (nSide) ? "Secondary" : "Primary");
		msendsig(sizeof(ismcAlarm), MGM, MSG_ID_ALM, (BYTE*)&ismcAlarm);
#endif
		if (m_pMsg)
		{
			pMsg = m_pMsg;
			m_pMsg = NULL;
			delete pMsg;
		}
	}
	if ((!m_bReady[0])&&(!m_bReady[1]))
	{
		m_QueueLock.lock();
		logprintf(DEBUG_LEVEL1, "SM_Manager::ResetConnection Clear Queue (size=%d)...\n", m_MsgQueue.size());
		while (!m_MsgQueue.empty())
		{
			m_pMsg = (SM_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			if (m_pMsg->nType != SM_DELIVER_MSG)
				continue;
			nBoard = m_pMsg->board;
			nChannel = m_pMsg->channel;
			callid = m_pMsg->callid;
			delete m_pMsg;
			m_pMsg = NULL;
		}
		m_QueueLock.unlock();
	}
	logprintf(DEBUG_LEVEL1, "SM_Manager::ResetConnection end...\n");
	return 0;
}

int SM_MANAGER::RecvFail()
{	
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	SM_MSG* pMsg;
	logprintf(DEBUG_LEVEL1, "SM_Manager::RecvFail begin...\n");
	if (m_pMsg)
	{
		pMsg = m_pMsg;
		nBoard = m_pMsg->board;
		nChannel = m_pMsg->channel;
		callid = m_pMsg->callid;
		m_pMsg = NULL;
		delete pMsg;
	}
	logprintf(DEBUG_LEVEL1, "SM_Manager::RecvFail end...\n");
	return 0;
}

int SM_MANAGER::SendAlive()
{
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendAlive begin...\n");
	if (m_bReady[0])
		m_lastAliveTime[0] = time(NULL);
	else if (m_bReady[1])
		m_lastAliveTime[1] = time(NULL);
	m_nCurrentReq = SM_ALIVE_MSG;
	SendMsg();
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendAlive end...\n");
	return 0;
}

#ifdef _TEST_ONLY

void SM_MANAGER::logprintf(char nDebugLevel, char *fmt, ...)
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
	SM_MANAGER aManager;
	char temp[32], caller[52];
	long start, end;
	int nLoop;
	SAM_HEAD aHdr;

	printf("argc=%d\n", argc);
	aManager.Init("127.0.0.1", "0.0.0.0", 9409, "TID", "TRCT", "TRCT", "TRCT", "TRCT", 1, 5, 3, 5, 1, 5);
//	aManager.Init("100.100.105.23", "100.100.105.23", 9409, "TID", "user", "pass", "user", "pass", 2, 5, 3, 5, 3, 5);
	
	if (argc>1 && argv[1][0]=='1')
	{
		start = time(NULL);
		aHdr.board = 0;
		aHdr.channel = 0;
		aHdr.callid = 1;

//		sleep(5);
		aManager.Resume();
		sleep(5);
/*
		aManager.Suspend();
		sleep(5);
		aManager.Resume();
		sleep(5);
		aManager.Suspend();
		sleep(5);
		aManager.Resume();
*/
//		sleep(6);
		aManager.SendMessage((char*)&aHdr, "0251148023", "0162137678", "0251148023", "[KT ºÎÀçÁß¾Ë¸²]\n0251148023¹ø\nÀ¸·ÎºÎÅÍ ÀüÈ­°¡\n¿Ô¾ú½À´Ï´Ù.");

#if 0
		sleep(6);
		for(nLoop=4;nLoop<10;nLoop++)
		{
			sprintf(temp, "msg---%04d", nLoop);
			sprintf(caller, "010123%04d", nLoop);
			aHdr.channel = nLoop;
			aHdr.callid = nLoop;
			aManager.SendMessage((char*)&aHdr, caller, "0113459999", caller, temp );
//			if (nLoop%20==0)
//				sleep(rand()%5);
		}
		end = time(NULL);
//		printf("---------------s:%u ~ e:%u----------------\n", start, end);
#endif
	}
	while(true)
	{
		sleep(5);
	}
}
#endif
