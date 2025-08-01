


#include "DGM_OA_sms.h"

int	g_smSockfd[2];


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : strntoint
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : int
 * DESCRIPTION    : n byte string to integer 
 * REMARKS        : 
 **end*******************************************************/
int strntoint(char *str, int len)
{
	char	buf[32];
    
	if(len > 32) return(0);
    
	strncpy(buf, str, len);
	buf[len] = '\0';
    
	return(atoi(buf));
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SendAlarm_ISMC
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Send ISMC Link Alarm Info to MGM
 * REMARKS        : 
 **end*******************************************************/
void SendAlarm_ISMC(int cmdno, int alarm_flag, int ext, const char *comment)
{
    ALARM_MSG   ismcAlarm;
    
    //Send alarm - ISMC disconnect
    memset(&ismcAlarm, 0x00, sizeof(ismcAlarm));
    
    ismcAlarm.hdr.Len   = sizeof(ismcAlarm);
    ismcAlarm.hdr.MsgID = MSG_ID_ALM;
    ismcAlarm.hdr.CmdNo = cmdno;
    ismcAlarm.hdr.From  = DGM_A+g_nSelfId*16;
    ismcAlarm.hdr.Time  = time(NULL);
    ismcAlarm.hdr.To    = MGM;
    ismcAlarm.hdr.Type  = MMC_TYPE_END;
    ismcAlarm.location  = DGM_A+g_nSelfId*16;
    ismcAlarm.alarmId   = cmdno;
    ismcAlarm.type      = alarm_flag;
    ismcAlarm.alarmFlag = alarm_flag;
    ismcAlarm.extend[0] = ext;
    strcpy(ismcAlarm.comment, comment);
    
    msendsig(sizeof(ismcAlarm), MGM, MSG_ID_ALM, (BYTE*)&ismcAlarm);
}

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


void *sm_dispatch_thread(void* arg)
{
	SM_MANAGER* ptrManager = (SM_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}

void *sm_select_thread(void* arg)
{
	SM_MANAGER* ptrManager = (SM_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void *sm_timer_thread(void* arg)
{
	SM_MANAGER* ptrManager = (SM_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}

SM_MANAGER::SM_MANAGER()
{
    for(int i = 0; i < 2; i ++)
    {
        g_smSockfd[i]       = -1;
        m_Timer[i]          = 0;
        m_bReady[i]         = false;
        m_nAliveCount[i]    = 0;
        m_lastAliveTime[i]  = 0;
    }
    
	m_pMsg        = NULL;
	m_nMsgId      = 0;
    m_nCurrentReq = SM_NONE_MSG;
}

SM_MANAGER::~SM_MANAGER()
{
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Suspend
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : -
 * RET. VALUE     : -
 * DESCRIPTION    : close socket & init
 * REMARKS        : 
 **end*******************************************************/
void SM_MANAGER::Suspend()
{ 
	logprintf(DEBUG_LEVEL1, "SM_Manager::Suspend() ...\n");
    
    for(int i = 0; i < 2; i ++)
    {
        if(g_smSockfd[i] > 0) { close(g_smSockfd[i]); }
        
        g_smSockfd[i]       = -1;
        m_Timer[i]          = 0;
        m_bReady[i]         = false;
        m_nAliveCount[i]    = 0;
        m_lastAliveTime[i]  = 0;
    }
    
    if (m_pMsg != NULL)
	{
		delete m_pMsg;
		m_pMsg = NULL;
	}
    
	m_nCurrentReq = SM_NONE_MSG;
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Resume
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : -
 * RET. VALUE     : -
 * DESCRIPTION    : Init Socket
 * REMARKS        : 
 **end*******************************************************/
void SM_MANAGER::Resume()
{
	logprintf(DEBUG_LEVEL1, "SM_Manager::Resume() begin...\n");
	InitSocket(2);
	logprintf(DEBUG_LEVEL1, "SM_Manager::Resume() end...\n");
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : InitSocket
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN
 * RET. VALUE     : -
 * DESCRIPTION    : Init Socket
 * REMARKS        : 
 **end*******************************************************/
int SM_MANAGER::InitSocket(int nSide)
{
	int     nSocket;
	SM_MSG  *newMsg;
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::InitSocket() begin (side=%d)...\n", nSide);
    
    nSocket = -1;
	if ((nSide == 0 || nSide == 2) && (g_smSockfd[0] < 0))
	{
		logprintf(DEBUG_LEVEL3, "Connecting to ISMC Server_A(%s:%d)...\n", m_strServer_A, m_nPort);
        
		if((nSocket = TCP_MakeClientEx(m_strServer_A, m_nPort, m_nConnectTimer)) < 0)
		{
			logprintf(DEBUG_ERROR, "ISMC Server_A(%s) - connect fail...\n",  m_strServer_A);
            
			m_Timer[0] = time(NULL) + m_nConnectTimer;      // +60 SEC
            
            SendAlarm_ISMC(ISMC_A_DISCONNECT_ALARM, ALARM_ON, 2, "ISMC Primary session : DOWN");
		}
		else
		{
            logprintf(DEBUG_LEVEL3, "ISMC Server_A(%s) successfully connected...(sockfd=%d)\n", m_strServer_A, nSocket);
            
            g_smSockfd[0]   = nSocket;
            
            newMsg          = new SM_MSG;
			newMsg->nType   = SM_BIND_MSG_A;
			newMsg->data[0] = '\0';
            
            m_QueueLock.lock();
			m_MsgQueue.push((int)newMsg);
			m_QueueLock.unlock();
            
			if(g_smSockfd[1] < 0) { ReloadQueue(); }   // if other connection not exist, then reload Queue
		}
	}
    
	nSocket = -1;
	if((nSide == 1 || nSide== 2) && (g_smSockfd[1] < 0))
	{
		logprintf(DEBUG_LEVEL3, "Connecting to ISMC Server_B(%s:%d)...\n", m_strServer_B, m_nPort);
        
		if((nSocket = TCP_MakeClientEx(m_strServer_B, m_nPort, m_nConnectTimer)) < 0)
		{
			logprintf(DEBUG_ERROR, "ISMC Server_B(%s) - connect fail...\n", m_strServer_B);
            
			m_Timer[1] = time(NULL) + m_nConnectTimer;      // +60 SEC
            
            SendAlarm_ISMC(ISMC_B_DISCONNECT_ALARM, ALARM_ON, 2, "ISMC Secondary session : DOWN");
		}
		else
		{
			logprintf(DEBUG_LEVEL3, "ISMC Server_B(%s) successfully connected...(sockfd=%d)\n", m_strServer_B , nSocket);
            
            g_smSockfd[1]   = nSocket;
            
			newMsg          = new SM_MSG;
			newMsg->nType   = SM_BIND_MSG_B;
			newMsg->data[0] = '\0';
            
            m_QueueLock.lock();
			m_MsgQueue.push((int)newMsg);
			m_QueueLock.unlock();
            
            if(g_smSockfd[0] < 0) { ReloadQueue(); }   // if other connection not exist, then reload Queue
		}
	}
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::InitSocket() end...\n");
	return(0);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Init
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN IN IN IN IN IN IN IN IN IN IN IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Initialize & run thread
 * REMARKS        : 
 **end*******************************************************/
void SM_MANAGER::Init(char* serverAddr1, char* serverAddr2, int nPort, char* aTID, 
                      char* userid, char* passwd, char* userid2, char* passwd2, int nSelectTime,
                      int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2)
{
	m_SelectEvent.setMutex(&m_SelectMutex);
    
	strcpy(m_strServer_A,   serverAddr1);
	strcpy(m_strServer_B,   serverAddr2);
	strcpy(m_strUserId_A,   userid);
	strcpy(m_strPasswd_A,   passwd);
	strcpy(m_strUserId_B,   userid2);
	strcpy(m_strPasswd_B,   passwd2);
    strcpy(m_strTID,        aTID);
    
    m_nPort         = nPort;
	m_nSelectTime   = nSelectTime;
	m_nAliveTimer   = nAliveTimer;
	m_nAliveLimit   = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
	m_nResTimer1    = nResTimer1;
	m_nResTimer2    = nResTimer2;
    
	pthread_create(&m_TimerThread,    NULL, &sm_timer_thread,    (void *)this);
	pthread_create(&m_DispatchThread, NULL, &sm_dispatch_thread, (void *)this);
	pthread_create(&m_SelectThread,   NULL, &sm_select_thread,   (void *)this);
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::Init() ...(AliveTimer = %d, AliveLimit = %d, ConnectTimer = %d, resTimer1 = %d, resTimer2 = %d)\n", m_nAliveTimer, m_nAliveLimit, m_nConnectTimer, m_nResTimer1, m_nResTimer2);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SendMessage
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN IN IN IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Make Message and Push to Queue
 * REMARKS        : 
 **end*******************************************************/
int SM_MANAGER::SendMessage(char* hdr, char* from, char* to, char* callback, char* data, char* service)
{
	SM_MSG      *newMsg;
	SAM_HEAD    *pHdr = (SAM_HEAD *)hdr;
    long        clock;
    struct tm   *mydate;
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage() begin...\n");
    
	newMsg = new SM_MSG;
    bzero(newMsg, sizeof(SM_MSG));
    
	newMsg->nType   = SM_DELIVER_MSG;
	newMsg->board   = pHdr->board;
	newMsg->channel = pHdr->channel;
	newMsg->callid  = pHdr->callid;
    
    time(&clock);
    mydate = localtime(&clock);
	m_nMsgId++;
    
	if (strcmp(service, "V_FMCC") == 0 || strcmp(service, "IPHONE") == 0)
	{
		mydate->tm_hour = mydate->tm_hour + 24;         // use next.... by SH
		strncpy(newMsg->service, service, sizeof(newMsg->service)-1);
	}
	else
	{
		strcpy(newMsg->service, "V_MMCM");
	}
    
	sprintf(newMsg->SN, "%02d%02d%02d%03d", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, m_nMsgId % 1000);
	strncpy(newMsg->from,       from,       sizeof(newMsg->from)-1);
	strncpy(newMsg->to,         to,         sizeof(newMsg->to)-1);
	strncpy(newMsg->callback,   callback,   sizeof(newMsg->callback)-1);

    
	strncpy(newMsg->data, data, sizeof(newMsg->data)-1);
    
	SaveToFile(newMsg);
    
	if (!m_bReady[0] && !m_bReady[1])
	{
		logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage() - board=%d, ch=%d, callid=%u exit because SM_Manager not ready...\n", newMsg->board, newMsg->channel, newMsg->callid);
		return(-1);
	}
    
	if     (strcmp(service, "V_FMCC") == 0) { sMap.insert(make_pair(newMsg->SN, callback)); }
	else if(strcmp(service, "IPHONE") != 0) { sMap.insert(make_pair(newMsg->SN, service)); }
    
	m_QueueLock.lock();
	m_MsgQueue.push((int)newMsg);
	m_QueueLock.unlock();
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage() end... size=%d sn=%s, board=%d, channel=%d, data=%s, service=%s\n", m_MsgQueue.size(), newMsg->SN, newMsg->board, newMsg->channel, data, newMsg->service);
	return(0);
}

#define g_OA_AsID   "AS11"

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SendMessage_OAPI
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN IN IN IN
 * RET. VALUE     : 0/-1(ERR)
 * DESCRIPTION    : Make Message and Push to Queue
 * REMARKS        : use OpenAPI
 **end*******************************************************/
int SM_MANAGER::SendMessage_OAPI(char *from, char *to, char *callback, char *data, char *oapiSN)
{
	SM_MSG  *newMsg;
    long    clock;
    struct  tm   *mydate;
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage_OAPI() begin...\n");
    
	newMsg = new SM_MSG;
    bzero(newMsg, sizeof(SM_MSG));
    
	newMsg->nType   = SM_DELIVER_MSG;
	newMsg->board   = 0;
	newMsg->channel = 0;
	newMsg->callid  = 0;
    
    time(&clock);
    mydate = localtime(&clock);
	m_nMsgId++;
    
	sprintf(newMsg->SN,     "%02d%02d%02d%03d", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, m_nMsgId % 1000);
    sprintf(newMsg->tr_id,  "%sSMS%s%05d",      g_OA_AsID, from, m_nMsgId % 10000);
	strncpy(newMsg->from,       from,       sizeof(newMsg->from)-1);
	strncpy(newMsg->to,         to,         sizeof(newMsg->to)-1);
	strncpy(newMsg->callback,   callback,   sizeof(newMsg->callback)-1);
	strncpy(newMsg->data,       data,       sizeof(newMsg->data)-1);
	strncpy(newMsg->oapiSN,     oapiSN,     sizeof(newMsg->oapiSN)-1);
    strcpy (newMsg->service,    "MMCentrex");

	SaveToFile(newMsg);
    
	if (!m_bReady[0] && !m_bReady[1])
	{
		logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage_OAPI() - board=%d, ch=%d, callid=%u exit because SM_Manager not ready...\n", newMsg->board, newMsg->channel, newMsg->callid);
		return(-1);
	}
   
    sMap.insert(make_pair(newMsg->SN, newMsg->service));
    
	m_QueueLock.lock();
	m_MsgQueue.push((int)newMsg);
	m_QueueLock.unlock();
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMessage_OAPI() end... size=%d sn=%s, board=%d, channel=%d, data=%s, service=%s\n", m_MsgQueue.size(), newMsg->SN, newMsg->board, newMsg->channel, data, newMsg->service);
	return(0);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SaveToFile
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN 
 * RET. VALUE     : -
 * DESCRIPTION    : save SM_MSG to file
 * REMARKS        : file = /home/mcpas/mqueue/dgm_queue/SM_Qxxxxxxxx
 **end*******************************************************/
int SM_MANAGER::SaveToFile(SM_MSG *newMsg)
{
	FILE    *saveFile;
	char    strFile[128];
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::SaveToFile() begin...\n");
    
	sprintf(strFile, SM_QUEUE_FILE, newMsg->SN);
	if((saveFile = fopen(strFile, "w")) == NULL)
	{
		logprintf(DEBUG_LEVEL1, "SM_Manager::SaveToFile() - File[%s] open fail...\n", strFile);
		return(-1);
	}
    
	fwrite((char*)newMsg, sizeof(SM_MSG), 1, saveFile);
	fclose(saveFile);
	logprintf(DEBUG_LEVEL1, "SM_Manager::SaveToFile() end...\n");
	return(1);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : ReloadQueue
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN 
 * RET. VALUE     : -
 * DESCRIPTION    : read all files and push to Queue 
 * REMARKS        : file = /home/mcpas/mqueue/dgm_queue/SM_Qxxxxxxxx
 **end*******************************************************/
int SM_MANAGER::ReloadQueue()
{
	DIR     *dp;
	FILE    *qFile;
	struct  dirent *dir_entry;
    int     count = 0;
	char    strFile[128];
	SM_MSG  *newMsg;
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::ReloadQueue() begin...\n");
    
    if((dp = opendir(SM_QUEUE_PATH)) == NULL) 
	{
        logprintf(DEBUG_ERROR, "SM_Manager::ReloadQueue() - Queue directory open fail...\n");
        return(-1);
    }
    
	while(true) 
	{
		if((dir_entry = readdir(dp)) == NULL) break;
		if((dir_entry->d_name[0] != 'S') || (dir_entry->d_name[3] != 'Q')) continue;
		
        newMsg = new SM_MSG;
        sprintf(strFile, "%s%s", SM_QUEUE_PATH, dir_entry->d_name);
        qFile = fopen(strFile, "r");
		fread((char*)newMsg, sizeof(SM_MSG), 1, qFile);
		fclose(qFile);
        
		logprintf(DEBUG_LEVEL1, "SM_Manager::ReloadQueue() name=[%s] msg=0x%x type=%d, board=%d, ch=%d, callid=%u\n\t+ from=%s, to=%s, callback=%s, data=[%s]\n", dir_entry->d_name, (char*)newMsg,	
                  newMsg->nType, newMsg->board, newMsg->channel, newMsg->callid, 
                  newMsg->from, newMsg->to, newMsg->callback, newMsg->data);
        
		m_QueueLock.lock();
		m_MsgQueue.push((int)newMsg);
		m_QueueLock.unlock();
        count++;
    }
    
	closedir(dp);
	logprintf(DEBUG_LEVEL2, "SM_Manager - ReloadQueue done(count=%d size=%d)...\n", count, m_MsgQueue.size());
	logprintf(DEBUG_LEVEL1, "SM_Manager::ReloadQueue() end...\n");
    return(count);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Dispatch_Thread
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : - 
 * RET. VALUE     : -
 * DESCRIPTION    : Read Queue and Send SMS to ISMC
 * REMARKS        : Queue -> ::SendMsg() 
 **end*******************************************************/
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
		if((g_smSockfd[0] == -1) && (g_smSockfd[1] == -1))
		{
			sleep(5);
			continue;
		}
        
		if (!m_bReady[0] && (m_nCurrentReq == SM_BIND_MSG_A)) { continue; }
		if (!m_bReady[1] && (m_nCurrentReq == SM_BIND_MSG_B)) { continue; }
        
		m_QueueLock.lock();
		bEmpty = m_MsgQueue.empty();
		m_QueueLock.unlock();
        
		if (!bEmpty && (nCount < MAX_REPEAT_COUNT))
		{
			logprintf(DEBUG_LEVEL1, " + Queue dispatching step#0 ready=%d|%d (size=%d, current=%d)...\n", m_bReady[0], m_bReady[1], m_MsgQueue.size(), m_nCurrentReq);
            
			m_QueueLock.lock();
			m_pMsg = (SM_MSG *)m_MsgQueue.front();
			m_MsgQueue.pop();
			m_QueueLock.unlock();
            
			logprintf(DEBUG_LEVEL1, " + Queue dispatching step#1 (size=%d, type=%d, SN=%s)...\n", m_MsgQueue.size(), m_pMsg->nType, m_pMsg->SN);
            
			if (m_pMsg == NULL)
			{
				logprintf(DEBUG_LEVEL1, " + Queue dispatching step#3 - pMsg is NULL...\n");
				continue;
			}
			m_nCurrentReq = m_pMsg->nType;
            
			if      (m_bReady[0]) { m_lastAliveTime[0] = time(NULL); }
			else if (m_bReady[1]) { m_lastAliveTime[1] = time(NULL); }
            
			logprintf(DEBUG_LEVEL1, " + Queue dispatching step#2 (size=%d, type=%d)...\n", m_MsgQueue.size(), m_nCurrentReq);
            
			SendMsg();
			nCount++;
		}
		else
		{
			aTime = time(NULL);
            
            // m_nAliveTimer = 30 SEC   (send ALIVE packet every 30 SEC)
            // Last Send Time + 30 SEC < Current Time... then send ALIVE
            // FIXME: Link A, Link B send ALIVE same time..... (need to seperate... A, B)
			if((m_bReady[0]) && (m_lastAliveTime[0] + m_nAliveTimer < aTime))
			{
				m_lastAliveTime[0] = aTime;
				if (m_bReady[1] && m_lastAliveTime[1] + m_nAliveTimer < aTime)
					m_lastAliveTime[1] = aTime;
                
				m_nCurrentReq = SM_ALIVE_MSG;
				SendMsg();
			}
			else if ((!m_bReady[0] || nCount == MAX_REPEAT_COUNT) && m_bReady[1] && m_lastAliveTime[1] + m_nAliveTimer < aTime)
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

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Select_Thread
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : - 
 * RET. VALUE     : -
 * DESCRIPTION    : Select Message from ISMC
 * REMARKS        : Select -> ::Event_Dispatch() 
 **end*******************************************************/
int SM_MANAGER::Select_Thread()
{
    //    int nLoop, ret, nMaxFd, nLen, xLoop, nSide = 0;
    int     ret, nLen;
	fd_set  readfds; 
	struct  timeval timeout;
	struct  timespec waittime;
	char    buffer[4];
    
	g_smSockfd[0] = -1;
	g_smSockfd[1] = -1;
	logprintf(DEBUG_LEVEL1, "SM_Manager::Select_Thread started...\n");
    
	while(true)
	{
		waittime.tv_sec = time(NULL) + m_nSelectTime;   // +2 SEC
		waittime.tv_nsec = 0;
		ret = m_SelectEvent.timedwait(&waittime);
        
		if((g_smSockfd[0] == -1) && (g_smSockfd[1] == -1))
		{
			sleep(1);
			continue;
		}
        
		FD_ZERO(&readfds);
		if (g_smSockfd[0] > 0) { FD_SET(g_smSockfd[0], &readfds); }
        if (g_smSockfd[1] > 0) { FD_SET(g_smSockfd[1], &readfds); }
        
		if((m_nCurrentReq == SM_BIND_MSG_A) || (m_nCurrentReq == SM_BIND_MSG_B))
			timeout.tv_sec = m_nResTimer2;      // +5 SEC
		else
			timeout.tv_sec = m_nResTimer1;      // +3 SEC
        
		timeout.tv_usec= 0;
        
		if (g_smSockfd[0] > g_smSockfd[1])  { ret = select(g_smSockfd[0]+1, &readfds, NULL, NULL, &timeout); }
		else                                { ret = select(g_smSockfd[1]+1, &readfds, NULL, NULL, &timeout); }
        
		switch(ret)
		{
			case -1:    //select error
				logprintf(DEBUG_LEVEL1, "SM_Manager select error(%d)...\n", errno);
				if (g_smSockfd[0] > 0)
				{
                    if((nLen = recv(g_smSockfd[0], buffer, 2, 0)) <= 0) { ResetConnection(0); }
				}
                
				if (g_smSockfd[1] > 0)
				{
					if((nLen = recv(g_smSockfd[1], buffer, 2, 0)) <= 0) { ResetConnection(1); }
				}
				break;
                
			case 0:     // Time-Out
				break;
                
			default:
				if((g_smSockfd[0] > 0) && (FD_ISSET(g_smSockfd[0], &readfds)))
				{
                    if(Event_Dispatch(0, SOCKET_EVENT) < 0) { ResetConnection(0); }
                    
				}
				else if((g_smSockfd[1] > 0) && (FD_ISSET(g_smSockfd[1], &readfds)))
				{
                    if(Event_Dispatch(1, SOCKET_EVENT) < 0) { ResetConnection(1); }
				}
				break;
		}
	}
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Timer_Thread
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : - 
 * RET. VALUE     : -
 * DESCRIPTION    : Init Socket after m_Timer[]
 * REMARKS        : ex) reset... reconnect socket after 60 SEC
 **end*******************************************************/
int SM_MANAGER::Timer_Thread()
{
    struct  timespec    timeout;
    struct  timeval     now;
    pthread_mutex_t     mut;
    pthread_cond_t      con;
    
    logprintf(DEBUG_LEVEL1, "SM_Manager::Timer_Thread started...\n");
    
	g_smSockfd[0] = -1;
	g_smSockfd[1] = -1;
	pthread_mutex_init(&mut, NULL);
	pthread_cond_init(&con, NULL);
    
	while(true)
	{
		gettimeofday(&now, 0);
		timeout.tv_sec  = now.tv_sec + 1;
		timeout.tv_nsec = now.tv_usec * 1000;
        
		pthread_mutex_lock(&mut);
		pthread_cond_timedwait(&con, &mut, &timeout);
		pthread_mutex_unlock(&mut);
        
		if((m_Timer[0] > 0) && (m_Timer[0] <= now.tv_sec + 1))
		{
			logprintf(DEBUG_LEVEL2, "SM_Manager::Timer_Thread Alarmed_A(timer=%u)...\n", m_Timer[0]);
			m_Timer[0] = 0;
			InitSocket(0);
		}
        
		if((m_Timer[1] > 0) && (m_Timer[1] <= now.tv_sec+1))
		{
			logprintf(DEBUG_LEVEL2, "SM_Manager::Timer_Thread Alarmed_B(timer=%u)...\n", m_Timer[1]);
			m_Timer[1] = 0;
			InitSocket(1);
		}
	}
    
	pthread_mutex_destroy(&mut);
	pthread_cond_destroy(&con);
}

/*
 void SM_MANAGER::makesendtime(char* strData)
 {
 long clock;
 struct tm* mydate;
 
 time(&clock);
 mydate = localtime(&clock);
 
 sprintf(strData, "%4d%02d%02d%02d%02d%02d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday,
 mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
 }
 */

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SendMsg
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : - 
 * RET. VALUE     : -
 * DESCRIPTION    : Send Packet to ISMC
 * REMARKS        : 
 **end*******************************************************/
int SM_MANAGER::SendMsg()
{
	ISMC_BIND       pktBIND;
	ISMC_HDR        pktALIVE;
	ISMC_DELIVER    pktDELIVER;
    //	ISMC_HDR        pktREL;
	int     trylock, ret;
	fd_set  writefds, exceptfds; 
	struct  timeval timeout;
	SM_MSG  *pMsg;
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg begin (CurrentReq=%d)...\n", m_nCurrentReq);
	switch(m_nCurrentReq)
	{
		case SM_BIND_MSG_A:
            memset(&pktBIND, 0x20, sizeof(ISMC_BIND));      // fill SPACE
            
			sprintf(pktBIND.HDR.MSGTYPE, "%d", SM_BIND);
			sprintf(pktBIND.HDR.MSGLEN,  "%d", 32);
            
			strcpy(pktBIND.ID, m_strUserId_A);
			strcpy(pktBIND.PWD, m_strPasswd_A);
            
			send(g_smSockfd[0], &pktBIND, sizeof(ISMC_BIND), 0);
#ifdef SELF_TEST            // by SMCHO
            logprintHex(DEBUG_INFO, (char *)&pktBIND, sizeof(ISMC_BIND), "SEND SM_BIND_MSG_A TO ISMC");
#endif
			g_stsBind_Req++;
			logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg()_A type=BIND(%d)\n", m_nMsgId++);
			break;
            
		case SM_BIND_MSG_B:
            memset(&pktBIND, 0x20, sizeof(ISMC_BIND));      // fill SPACE
            
			sprintf(pktBIND.HDR.MSGTYPE, "%d", SM_BIND);
			sprintf(pktBIND.HDR.MSGLEN,  "%d", 32);
            
			strcpy(pktBIND.ID, m_strUserId_B);
			strcpy(pktBIND.PWD, m_strPasswd_B);
            
			send(g_smSockfd[1], &pktBIND, sizeof(ISMC_BIND), 0);
#ifdef SELF_TEST            // by SMCHO
            logprintHex(DEBUG_INFO, (char *)&pktBIND, sizeof(ISMC_BIND), "SEND SM_BIND_MSG_B TO ISMC");
#endif
			g_stsBind_Req++;
			logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg()_B type=BIND(%d)\n", m_nMsgId++);
			break;
            
		case SM_ALIVE_MSG:
			if((m_bReady[0]) && (g_smSockfd[0] > 0)) 
			{
				sprintf(pktALIVE.MSGTYPE, "%d", SM_ALIVE);
				sprintf(pktALIVE.MSGLEN,  "%d", 0);
				
				FD_ZERO(&writefds);
				FD_ZERO(&exceptfds);
				FD_SET(g_smSockfd[0], &writefds);
				FD_SET(g_smSockfd[0], &exceptfds);
				timeout.tv_sec = 0;
				timeout.tv_usec= 10000;
				ret = select(g_smSockfd[0]+1, NULL, &writefds, &exceptfds, &timeout);
				switch(ret)
				{
					case -1: logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg side=0 - error...\n");   break;
					case 0:  logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg side=0 - timeout...\n"); break;
					default:    // write ready...
						send(g_smSockfd[0], &pktALIVE, sizeof(ISMC_HDR), 0);
#ifdef SELF_TEST            // by SMCHO
                        logprintHex(DEBUG_INFO, (char *)&pktALIVE, sizeof(ISMC_HDR), "SEND SM_ALIVE_MSG_A TO ISMC");
#endif
						m_nAliveCount[0]++;
                        logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg(side[%d]=%d) type=ALIVE(%d)\n", 0, g_smSockfd[0], m_nMsgId++);
						break;
				}
                
			}
            
			if (m_bReady[1] && g_smSockfd[1]>0) 
			{
				sprintf(pktALIVE.MSGTYPE, "%d", SM_ALIVE);
				sprintf(pktALIVE.MSGLEN,  "%d", 0);
				
				FD_ZERO(&writefds);
				FD_ZERO(&exceptfds);
				FD_SET(g_smSockfd[1], &writefds);
				FD_SET(g_smSockfd[1], &writefds);
				timeout.tv_sec = 0;
				timeout.tv_usec= 10000;
				ret = select(g_smSockfd[1]+1, NULL, &writefds, &exceptfds, &timeout);
				switch(ret)
				{
					case -1: logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg side=1 - error...\n");   break;
					case 0:  logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg side=1 - timeout...\n"); break;
					default:
						send(g_smSockfd[1], &pktALIVE, sizeof(ISMC_HDR), 0);
#ifdef SELF_TEST            // by SMCHO
                        logprintHex(DEBUG_INFO, (char *)&pktALIVE, sizeof(ISMC_HDR), "SEND SM_ALIVE_MSG_B TO ISMC");
#endif
						m_nAliveCount[1]++;
                        logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg(side[%d]=%d) type=ALIVE(%d)\n", 1, g_smSockfd[1], m_nMsgId++);
						break;
				}
			}
			break;
            
		case SM_DELIVER_MSG:
			memset(&pktDELIVER, 0x20, sizeof(ISMC_DELIVER));
			sprintf(pktDELIVER.HDR.MSGTYPE, "%d", SM_DELIVER);
			sprintf(pktDELIVER.HDR.MSGLEN,  "%d", 310);
            
			strcpy(pktDELIVER.TID,      m_strTID);
			strcpy(pktDELIVER.ORGADDR,  m_pMsg->from);
			strcpy(pktDELIVER.DSTADDR,  m_pMsg->to);
			strcpy(pktDELIVER.CALLBACK, m_pMsg->callback);
			strcpy(pktDELIVER.TEXT,     m_pMsg->data);
			strcpy(pktDELIVER.SN,       m_pMsg->SN);
            
			//-------------------------------------------------------------------------------
			// add by godrm 2008.06.26
			// To save sending-log for ISMC
			memset(m_strSQL, 0x00, sizeof(m_strSQL));	
			sprintf(m_strSQL, "INSERT INTO TBL_SMS_LOG (AS_IDX, AS_SVC_CODE, SERIAL_NUM, ORIG_ADDR, TERM_ADDR, CALLBACK_ADDR, DELIVER_TIME) VALUES (%d, '%s', '%s', '%s', '%s', '%s', TO_CHAR(SYSDATE, 'YYYYMMDDHH24MISS'))", g_nASId, m_pMsg->service, pktDELIVER.SN, pktDELIVER.ORGADDR, pktDELIVER.DSTADDR, pktDELIVER.CALLBACK);
			send_sql(m_strSQL);
			//-------------------------------------------------------------------------------
            
			if      (m_bReady[0]) { send(g_smSockfd[0], &pktDELIVER, sizeof(ISMC_DELIVER), 0); }
			else if (m_bReady[1]) { send(g_smSockfd[1], &pktDELIVER, sizeof(ISMC_DELIVER), 0); }
#ifdef SELF_TEST            // by SMCHO
            logprintHex(DEBUG_INFO, (char *)&pktDELIVER, sizeof(ISMC_DELIVER), "SEND SM_DELIVER_MSG TO ISMC");
#endif
			g_stsDeliver_Req++;
			logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg() type=DELIVER(sn=%s), from=%s, to=%s, data=[%s]\n", m_pMsg->SN, m_pMsg->from, m_pMsg->to, m_pMsg->data);
			break;
	};
    
	if (m_pMsg) { delete m_pMsg; m_pMsg = NULL; }
    
	trylock = m_SelectMutex.trylock();              // ?? need ??
	m_SelectEvent.signal();                         // send signal to Selet_Thread()
	if(trylock == 0) { m_SelectMutex.unlock(); }      // ?? need ??
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendMsg end...\n");
	return(0);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Event_Dispatch
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN IN 
 * RET. VALUE     : -
 * DESCRIPTION    : Wait Receive Packet from ISMC
 * REMARKS        : .... maybe erase...??? 
 **end*******************************************************/
int SM_MANAGER::Event_Dispatch(int nSide, short event)
{
	logprintf(DEBUG_LEVEL1, "SM_Manager::Event_Dispatch begin (side=%d, event=%s)...\n", nSide, event==SOCKET_EVENT ? "SOCKET" : "TIMER");
    
	switch(event)
	{
		case SOCKET_EVENT:
			if(RecvAck(nSide) < 0)
			{
				logprintf(DEBUG_LEVEL1, "SM_Manager::Event_Dispatch reset end...\n");
				return(-1);
			}
			break;
            // ?? case TIMER_EVENT... may be unuse......            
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
	char strOrg[33], strDst[33], strFullSN[11], strSN[11], strDeliverTime[15], strSendTime[15], strNow[10], strHH[3],  service[10];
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
    
	aTemp.copyfrom(pREPORT->ORGADDR, sizeof(pREPORT->ORGADDR));
	strcpy(strOrg, aTemp.strData.c_str());
    
	aTemp.copyfrom(pREPORT->DSTADDR, sizeof(pREPORT->DSTADDR));
	strcpy(strDst, aTemp.strData.c_str());
    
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
	//by SH,add cdr off (V_FMCC), dose not make CDR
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
    addAVP2(buff, 12010, strSendTime);      //startime
    addAVP2(buff, 12011, strDeliverTime); 	//endtime
    
    length = getLengthAVP(buff);
    length = length + sizeof(CGM_HDR);
    
    (*hdr).event_id     = CDR_EVENT_SMS;
    (*hdr).session_id   = 0;
    (*hdr).bd           = 0;
    (*hdr).ch           = 0;
    (*hdr).reason       = 0x00;
	msendsig(length, CGM, CGM_MSG_ID, (unsigned char*)sendbuff);
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendCDR end (sn=%s, send=%s, delivery=%s)...\n", aTemp.strData.c_str(), strSendTime, strDeliverTime);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SendReportACK_toISMC
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN
 * RET. VALUE     : -
 * DESCRIPTION    : Receive Packet & Processing
 * REMARKS        :  
 **end*******************************************************/
void SM_MANAGER::SendReportACK_toISMC(int nSide, int result)
{
    ISMC_REPORT_ACK     pktREPORT_ACK;
    
    sprintf(pktREPORT_ACK.HDR.MSGTYPE,  "%d", SM_REPORT_ACK);
    sprintf(pktREPORT_ACK.HDR.MSGLEN,   "%d", 4);
    sprintf(pktREPORT_ACK.RESULT,       "0");
    
    send(g_smSockfd[nSide], &pktREPORT_ACK, sizeof(ISMC_REPORT_ACK), 0);
}

extern void OA_SendSMSResultRP_OP(char *tr_id, char *oapiSN, char *to);

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : CheckOpenApiSMSandDeleteFile
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN
 * RET. VALUE     : -
 * DESCRIPTION    : check DELIVER_ACK for OpenAPI or not
 * REMARKS        : if OpenAPI.. then sned SMSResult to OP(HTTP)
 **end*******************************************************/
void SM_MANAGER::CheckOpenApiSMSandDeleteFile(char *key)
{
    char    fname[128], delfile[128];
    FILE    *fp;
    SM_MSG  smMsg;
    
    sprintf(fname, SM_QUEUE_FILE, key);       // key == SN(serial_num)
    
    //
    // read file
    //
    if((fp = fopen(fname, "r")) == NULL) 
    { 
        logprintf(DEBUG_ERROR, "SM_MANAGER::CheckOpenApiSMSandDeleteFile can't open file name = %s\n", fname);
        return; 
    }
    
    fread((char *)&smMsg, sizeof(SM_MSG), 1, fp);
    fclose(fp);
    
    //
    // delete file
    //
    sprintf(delfile, "rm -rf %s", fname); 
    system(delfile);    // delete mqueue/dgm_queue/SM_Qxxxxx file
    
    if(strcmp(smMsg.service, "MMCentrex") != 0) { return; }     // if not OpenAPI SMS then return
    
    //
    // OpenAPI SMS processing start
    //
    logprintf(DEBUG_INFO, "SM_MANAGER::CheckOpenApiSMSandDeleteFile start !!!\n", fname);
    OA_SendSMSResultRP_OP(smMsg.tr_id, smMsg.oapiSN, smMsg.to);
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : RecvAck
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN
 * RET. VALUE     : -
 * DESCRIPTION    : Receive Packet & Processing
 * REMARKS        :  
 **end*******************************************************/
int SM_MANAGER::RecvAck(int nSide)
{
	int     nLen, nread, nLeft, nResult, nType;
	char    RecvBuffer[256];
	char    *ptr = &RecvBuffer[0];
    
	ISMC_HDR            *pALIVE = (ISMC_HDR*)&RecvBuffer[0];
	ISMC_DELIVER_ACK    *pDELIVER = (ISMC_DELIVER_ACK*)&RecvBuffer[0];
	ISMC_REPORT         *pREPORT = (ISMC_REPORT*)&RecvBuffer[0];
	ISMC_REPORT_ACK     pktREPORT_ACK;
	cstring             aTemp;
    
    int     ret;
	fd_set  readfds; 
	struct  timeval timeout;
	char    SN[16];
	char    strFile[128];
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck begin...\n");
    
RecvAgain:
	memset(RecvBuffer, 0x00, sizeof(RecvBuffer));
	ptr = &RecvBuffer[0];
    
	if ((nread = recv(g_smSockfd[nSide], RecvBuffer, 8, 0)) <= 0)
	{
		logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck error - side[%d] (%d) case#1...#%d\n", nSide, nread, __LINE__);
		return(-1);
	}
    
    nType = strntoint(pALIVE->MSGTYPE, 4);
    nLeft = strntoint(pALIVE->MSGLEN,  4);
    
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
		else if(nread == 0) { break; }
        
		nLeft -= nread;
		ptr   += nread;
	}
    
#ifdef SELF_TEST            // by SMCHO
    logprintHex(DEBUG_INFO, RecvBuffer, nLen + 8, "RCV DATA FROM ISMC");
#endif
    
    nResult = strntoint(pDELIVER->RESULT, 4);
    
	switch(nType)
	{
        case SM_REPORT:
            aTemp.copyfrom(pREPORT->SN, 10);
            logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d) type=REPORT, sn=%s, result=%d\n", nLen, aTemp.strData.c_str(), nResult);
            
            SendReportACK_toISMC(nSide, smE_OK);
            
            m_lastAliveTime[nSide] = time(NULL);
            switch(nResult)
        {
            case 6:  g_stsReport_Success++;     break;
            case 7:  g_stsReport_Invalid++;     break;
            case 8:  g_stsReport_Poweroff++;    break;
            case 9:  g_stsReport_Hidden++;      break;
            case 10: g_stsReport_TermFull++;    break;
            default: g_stsReport_Etc++;         break;
        }
            
            SendCDR(pREPORT);
            
            logprintf(DEBUG_LEVEL2, "SM_Manager::SendMsg() type=REPORT_ACK\n");
            logprintf(DEBUG_LEVEL1, "SM_Manager::RecvAck end...\n");
            return(0);
            
		case SM_BIND_ACK:
			if (nSide == 0)
			{
				logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d)_A type=BIND_ACK, result=%d\n", nLen, nResult);
				if (nResult==smE_OK)
				{
					m_bReady[0] = true;
                    
                    SendAlarm_ISMC(ISMC_A_DISCONNECT_ALARM, ALARM_OFF, 0, "ISMC Primary session : UP");
					g_stsBind_Success++;
                }
				else
				{
					g_stsBind_Fail++;
					return(-2);
				}
				break;
			}
			else if(nSide == 1)
			{
				logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d)_B type=BIND_ACK, result=%d\n", nLen, nResult);
				if (nResult == smE_OK)
				{
					m_bReady[1] = true;
                    
                    SendAlarm_ISMC(ISMC_B_DISCONNECT_ALARM, ALARM_OFF, 0, "ISMC Secondary session : UP");
					g_stsBind_Success++;
				}
				else
				{
					g_stsBind_Fail++;
					return -2;
				}
			}
			break;
            
		case SM_ALIVE_ACK:
			if((-- m_nAliveCount[nSide]) < 0) { m_nAliveCount[nSide] = 0; }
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
            
            // start add & delete by SMCHO 111024
            CheckOpenApiSMSandDeleteFile(SN);
            /*
             sprintf(strFile, SM_QUEUE_REMOVE, SN); 
             logprintf(DEBUG_LEVEL1, "SM_Manager::Recv data sn=%s, result=%d\n\t[%s]\n", SN, nResult, strFile);
             system(strFile);    // delete mqueue/dgm_queue/SM_Qxxxxx file
             */
            // end 111024
            
			if (nResult == smE_OK)  { g_stsDeliver_Success ++; }
			else                    { g_stsDeliver_Fail ++; }
            
			//-------------------------------------------------------------------------------
			// add by godrm 2008.06.26
			// To save sending-log for ISMC
			memset(m_strSQL, 0x00, sizeof(m_strSQL));
			sprintf(m_strSQL, "UPDATE TBL_SMS_LOG SET DELIVER_RESULT=%d WHERE AS_IDX=%d AND SERIAL_NUM='%s'", nResult, g_nASId, SN);
			send_sql(m_strSQL);
			//-------------------------------------------------------------------------------
            
			logprintf(DEBUG_LEVEL2, "SM_Manager::Recv data(%d) type=DELIVER_ACK, sn=%s result=%d\n", nLen, SN, nResult);
			break;
	}
    
    //
    // check receive buffer.. if remain data exist... repeat processing
    //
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
    
	if (g_smSockfd[1 - nSide] > 0)
	{
		nSide = 1 - nSide;      // other side, 0 -> 1, 1 -> 0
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

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : ResetConnection
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : IN
 * RET. VALUE     : -
 * DESCRIPTION    : Delete Connection
 * REMARKS        :  
 **end*******************************************************/
int SM_MANAGER::ResetConnection(int nSide)
{
    short   nBoard, nChannel;
	unsigned int callid, nread;
    SM_MSG  *pMsg;
    char    alarm_comment[32];
    int     alarm_cmdno;
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::ResetConnection begin (side=%d)...\n", nSide);
    
	if (g_smSockfd[nSide] > 0)
	{
		m_bReady[nSide] = false;
        
		close(g_smSockfd[nSide]);
        g_smSockfd[nSide] = -1;
        
		m_nAliveCount[nSide] = 0;
		m_Timer[nSide] = time(NULL) + m_nConnectTimer;      // retry after 60 SEC
        
		//Send alarm - ISMC disconnect
        alarm_cmdno = (nSide) ? ISMC_B_DISCONNECT_ALARM : ISMC_A_DISCONNECT_ALARM;
        sprintf(alarm_comment, "ISMC %s session : DOWN", (nSide) ? "Secondary" : "Primary");
        SendAlarm_ISMC(alarm_cmdno, ALARM_ON, 2, alarm_comment);
        
		if (m_pMsg) { delete m_pMsg; m_pMsg = NULL; }
	}
    
	if ((!m_bReady[0]) && (!m_bReady[1]))
	{
		logprintf(DEBUG_LEVEL1, "SM_Manager::ResetConnection Clear Queue (size=%d)...\n", m_MsgQueue.size());
        
        m_QueueLock.lock();
        while (!m_MsgQueue.empty())
		{
			m_pMsg = (SM_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			if(m_pMsg->nType != SM_DELIVER_MSG) { continue; }
            
            /*
             nBoard   = m_pMsg->board;
             nChannel = m_pMsg->channel;
             callid   = m_pMsg->callid;
             */
            
			delete m_pMsg;
			m_pMsg = NULL;
		}
		m_QueueLock.unlock();
	}
    
	logprintf(DEBUG_LEVEL1, "SM_Manager::ResetConnection end...\n");
	return(0);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : RecvFail
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : -
 * RET. VALUE     : -
 * DESCRIPTION    : 
 * REMARKS        :  
 **end*******************************************************/
int SM_MANAGER::RecvFail()
{
    logprintf(DEBUG_LEVEL1, "SM_Manager::RecvFail ...\n");
    
	if (m_pMsg) { delete m_pMsg; m_pMsg = NULL; } 	
    
	return(0);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SendAlive
 * CLASS-NAME     : SM_MANAGER
 * PARAMETER      : -
 * RET. VALUE     : -
 * DESCRIPTION    : 
 * REMARKS        :  
 **end*******************************************************/
int SM_MANAGER::SendAlive()
{
	logprintf(DEBUG_LEVEL1, "SM_Manager::SendAlive ...\n");
    
	if     (m_bReady[0]) { m_lastAliveTime[0] = time(NULL); } 
	else if(m_bReady[1]) { m_lastAliveTime[1] = time(NULL); }
    
	m_nCurrentReq = SM_ALIVE_MSG;
	SendMsg();
    
	return(0);
}
