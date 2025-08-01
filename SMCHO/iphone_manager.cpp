#include "iphone_manager.h"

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

unsigned int           g_nSend=0;
unsigned int           g_nRecvOK=0;
unsigned int           g_nRecvFail=0;

#define NONE_SOCKET -1

unsigned char PushCIDMsg[]= "{\"aps\" : { \"alert\" : \"ÀüÈ­°¡ ¿Ô½À´Ï´Ù\" , \"badge\" : 1, \"sound\":\"test.caf\" }, \"date\" : \"%s\", \"action\" : \"sendcid\", \"cid\" : \"%s\", \"phoneno\" : \"%s\", \"qookme\" : \"%s\", \"channelid\" : \"%d\", \"boardid\" : \"%d\", \"asid\" : \"%d\"}";

unsigned char PushEndMsg[]= "{\"aps\" : { \"alert\" : \"ÀüÈ­°¡ ¿Ô½À´Ï´Ù\" , \"badge\" : 1, \"sound\":\"test.caf\" }, \"date\" : \"%s\", \"action\" : \"endcall\", \"cid\" : \"%s\", \"phoneno\" : \"%s\"}";

//unsigned char msg[]= "{\"aps\" : { \"alert\" : \"test\" , \"badge\" : 1, \"sound\":\"test.caf\"  }, \"phonenumber\" : \"01020316360\", \"qookme\":\"test!\"}";

unsigned char tokena[32]={
        0x89,0x8e,0x64,0xb7,0xc8,0x84,0x78,0xd1,
        0x97,0x86,0x5b,0x66,0x18,0xc8,0xf3,0x2d,
        0x14,0x18,0x33,0x71,0x24,0x54,0x23,0x75,
        0xcc,0xbd,0x46,0xaa,0xc9,0xc3,0x7a,0x58,
};

char    m_striphonePass[10];

void*    iphone_dispatch_thread(void* arg)
{
	IPHONE_MANAGER* ptrManager = (IPHONE_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}
#if 0
void*    iphone_select_thread(void* arg)
{
	IPHONE_MANAGER* ptrManager = (IPHONE_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void*    iphone_timer_thread(void* arg)
{
	IPHONE_MANAGER* ptrManager = (IPHONE_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}
#endif

static int password_cb(char *buf, int num, int rwflag, void *userdata)
{
        static char* passwd = m_striphonePass;
        if(num<(int)strlen(passwd)+1)
                return 0;

        strcpy(buf,passwd);
        return(strlen(passwd));
}


IPHONE_MANAGER::IPHONE_MANAGER()
{
	m_pMsg = NULL;
	m_lastAliveTime = 0;
	m_nAliveCount = 0;
	m_nMsgId = 0;
	m_Timer = 0;

	contextNO = 0;

	m_bIPHONEReady = false;
	doReset = false;
	m_nCurrentReq = IPHONE_NONE_MSG;
}

IPHONE_MANAGER::~IPHONE_MANAGER()
{
	SSL_CTX_free(ctx);
}

#if 0
int IPHONE_MANAGER::InitSocket()
{
	int nSocket = 100;
	IPHONE_MSG *newMsg;
	struct timeval tv;
	ALARM_MSG iphoneAlarm;;

	logprintf(DEBUG_LEVEL3, "Connecting to SCP/PINT Server(%s:%d)...\n", m_strServer, m_nPort);
	m_Timer = time(NULL)+m_nConnectTimer;
	nSocket = TCP_MakeClientEx(m_strServer, m_nPort, 3);
	if (nSocket<0)
	{
		logprintf(DEBUG_ERROR, "SCP/PINT Server - connect fail... (result=%d, err=%d)\n", nSocket, errno);
		m_nCurrentReq = IPHONE_NONE_MSG;
		 m_lastAliveTime = time(NULL);
		//Send alarm - SCP/PINT disconnect
		memset(&iphoneAlarm, 0x00, sizeof(iphoneAlarm));
		iphoneAlarm.hdr.Len = sizeof(iphoneAlarm);
		iphoneAlarm.hdr.MsgID = MSG_ID_ALM;
		iphoneAlarm.hdr.CmdNo = PINT_DISCONNECT_ALARM;
		iphoneAlarm.hdr.From = DGM_A+g_nSelfId*16;
		iphoneAlarm.hdr.Time = time(NULL);
		iphoneAlarm.hdr.To = MGM;
		iphoneAlarm.hdr.Type = MMC_TYPE_END;
		iphoneAlarm.location = DGM_A+g_nSelfId*16;
		iphoneAlarm.alarmId = PINT_DISCONNECT_ALARM;
		iphoneAlarm.type = ALARM_ON;
		iphoneAlarm.alarmFlag = ALARM_ON;
		iphoneAlarm.extend[0] = 2;
		sprintf(iphoneAlarm.comment, "SCP/PINT connection : DOWN");
		logprintf(DEBUG_LEVEL1, "--------------- ALARM ON : DISCONNECTED \n");
		msendsig(sizeof(iphoneAlarm), MGM, MSG_ID_ALM, (BYTE*)&iphoneAlarm);
		return -1;
	}
	else
	{
		//Event set
		m_nAliveCount = 0;
		logprintf(DEBUG_LEVEL3, "SCP/PINT Server successfully connected...(sockfd=%d)\n", nSocket);
		m_SocketMutex.unlock();
		m_sockfd = nSocket;
		m_Timer = 0;
		//Send alarm - IPHONE connected
		memset(&iphoneAlarm, 0x00, sizeof(iphoneAlarm));
		iphoneAlarm.hdr.Len = sizeof(iphoneAlarm);
		iphoneAlarm.hdr.MsgID = MSG_ID_ALM;
		iphoneAlarm.hdr.CmdNo = PINT_DISCONNECT_ALARM;
		iphoneAlarm.hdr.From = DGM_A+g_nSelfId*16;
		iphoneAlarm.hdr.Time = time(NULL);
		iphoneAlarm.hdr.To = MGM;
		iphoneAlarm.hdr.Type = MMC_TYPE_END;
		iphoneAlarm.location = DGM_A+g_nSelfId*16;
		iphoneAlarm.alarmId = PINT_DISCONNECT_ALARM;
		iphoneAlarm.type = ALARM_OFF;
		iphoneAlarm.alarmFlag = ALARM_OFF;
		iphoneAlarm.extend[0] = 0;
		sprintf(iphoneAlarm.comment, "SCP/PINT connection : UP");
		msendsig(sizeof(iphoneAlarm), MGM, MSG_ID_ALM, (BYTE*)&iphoneAlarm);
		m_bIPHONEReady = true;
		logprintf(DEBUG_LEVEL1, "--------------- ALARM OFF : CONNECTED \n");
	}
	logprintf(DEBUG_LEVEL3, "InitSocket end..\n");
	return 0;
}
#endif

int IPHONE_MANAGER::InitSocket()
{
        int ret;

        // OpenSSL ÃÊ±âÈ­
        SSL_load_error_strings();
        ERR_load_BIO_strings();
        OpenSSL_add_all_algorithms();
#ifdef SSLeay_add_all_algorithms
        SSLeay_add_all_algorithms();
        SSLeay_add_ssl_algorithms();
#endif
	logprintf(DEBUG_LEVEL2, "IPHONE_MANAGER OpenSSL init\n");

        // SSL ÄÁÅØ½ºÆ® »ý¼º
        ctx = SSL_CTX_new(SSLv23_client_method());
        if(ctx == NULL)
        {
                logprintf(DEBUG_ERROR, "IPHONE_MANAGER Failed to create context\n");
                return 1;
        }
	logprintf(DEBUG_LEVEL2, "IPHONE_MANAGER create context success\n");

        // Çª½¬¼­¹ö¿¡°Ô º¸³¾ Å¬¶óÀÌ¾ðÆ® ÀÎÁõ¼­¸¦ ·ÎµåÇÔ
        if(!(SSL_CTX_use_certificate_chain_file(ctx,KEYFILE))) {
                SSL_CTX_free(ctx);
                logprintf(DEBUG_ERROR, "IPHONE_MANAGER Can't load certificate chain file\n");
                return 1;
        }
	logprintf(DEBUG_LEVEL2, "IPHONE_MANAGER load certificate\n");

        SSL_CTX_set_default_passwd_cb(ctx,password_cb);
        if(!(SSL_CTX_use_PrivateKey_file(ctx,KEYFILE,SSL_FILETYPE_PEM)))
        {
                SSL_CTX_free(ctx);
                logprintf(DEBUG_ERROR, "IPHONE_MANAGER Failed to set to use private key file\n");
                return 2;
        }

	logprintf(DEBUG_LEVEL2, "IPHONE_MANAGER Set to use private key file\n");

        //¼­¹ö ÀÎÁõ¼­¸¦ °Ë»çÇÒ CA ¸ñ·Ï
        if(!(SSL_CTX_load_verify_locations(ctx,CALIST,0))) {
                logprintf(DEBUG_ERROR, "IPHONE_MANAGER Failed to locate CA list\n");
        }
	logprintf(DEBUG_LEVEL2, "IPHONE_MANAGER locate CA list\n");


        sbio = BIO_new_ssl_connect(ctx);
        BIO_get_ssl(sbio, &ssl);
        SSL_set_mode(ssl, SSL_MODE_AUTO_RETRY);
        BIO_set_conn_hostname(sbio, m_strServer);

        // Çª½¬¼­¹ö·Î ¿¬°á

        if(BIO_do_connect(sbio)<=0)
        {
                logprintf(DEBUG_ERROR, "IPHONE_MANAGER failed to connect\n");
                SSL_CTX_free(ctx);
		m_bIPHONEReady = false;
//		m_sockfd = NONE_SOCKET;
                return -1;
        }
	else
	{
		m_nAliveCount = 0;
		m_Timer = 0;
//		m_sockfd = 100;
		m_bIPHONEReady = true;
		logprintf(DEBUG_LEVEL2, "IPHONE_MANAGER success to connect push server \n");
		return 0;
	}

}

void IPHONE_MANAGER::Init(char* serverHost, char* passwd, 
		int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "IPHONE_MANAGER::Init() begin...\n");
	m_SelectEvent.setMutex(&m_SelectMutex);
	strcpy(m_strServer, serverHost);
//	strcpy(m_strUserId, userid);
	strcpy(m_striphonePass, passwd);
//	m_nPort = nPort;
	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
	m_nResTimer1 = nResTimer1;
	m_nResTimer2 = nResTimer2;
//	m_sockfd = NONE_SOCKET;
//	pthread_create(&m_TimerThread, NULL, &iphone_timer_thread, (void*)this);
	pthread_create(&m_DispatchThread, NULL, &iphone_dispatch_thread, (void*)this);
//	pthread_create(&m_SelectThread, NULL, &iphone_select_thread, (void*)this);
	InitSocket();
	logprintf(DEBUG_LEVEL1, "IPHONE_MANAGER::Init() end...(AliveTimer=%d, AliveLimit=%d, ConnectTimer=%d, resTimer1=%d, resTimer2=%d)\n",
			m_nAliveTimer, m_nAliveLimit, m_nConnectTimer, m_nResTimer1, m_nResTimer2);
}

int IPHONE_MANAGER::SendMessage(char* hdr, char* cid, char* phoneno, char* token, char* qookme, int asid)
{
	IPHONE_MSG *newMsg;
	SAM_HEAD *pHdr = (SAM_HEAD*)hdr;
	logprintf(DEBUG_LEVEL1, "IPHONE_MANAGER::SendMessage() begin...\n");
	if (!m_bIPHONEReady)
	{
		logprintf(DEBUG_LEVEL1, "SendMessage() exit because IPHONE_Manager not ready...\n");
		return -1;
	}

	newMsg = new IPHONE_MSG;
	newMsg->nType = IPHONE_CID_MSG;
	memset(newMsg->cid, 0x00, sizeof(newMsg->cid));
	memset(newMsg->phoneno, 0x00, sizeof(newMsg->phoneno));
	memset(newMsg->token, 0x00, sizeof(newMsg->token));
	memset(newMsg->qookme, 0x00, sizeof(newMsg->qookme));
	newMsg->board = pHdr->board;
	newMsg->channel = pHdr->channel;
	newMsg->callid = pHdr->callid;
	newMsg->asid = asid;
	strncpy(newMsg->cid, cid, sizeof(newMsg->cid)-1);
	strncpy(newMsg->phoneno, phoneno, sizeof(newMsg->phoneno)-1);
	strncpy(newMsg->token, token, sizeof(newMsg->token)-1);
	strncpy(newMsg->qookme, qookme, sizeof(newMsg->qookme)-1);
	m_QueueLock.lock();
	m_MsgQueue.push((int)newMsg);
	m_QueueLock.unlock();

	logprintf(DEBUG_LEVEL1, "IPHONE_MANAGER::SendMessage(IPHONE_CID_MSG) end...(asid=%d, board=%d, channel=%d, CID=%s, phoneno=%s, token=%s, qookme=%s\n", 
		newMsg->asid, newMsg->board, newMsg->channel, cid, phoneno, token, qookme);
	return 0;
}

int IPHONE_MANAGER::SendMessage2(char* hdr, char* cid, char* phoneno, char* token)
{
        IPHONE_MSG *newMsg;
        SAM_HEAD *pHdr = (SAM_HEAD*)hdr;
        logprintf(DEBUG_LEVEL1, "IPHONE_MANAGER::SendMessage() begin...\n");
        if (!m_bIPHONEReady)
        {
                logprintf(DEBUG_LEVEL1, "SendMessage() exit because IPHONE_Manager not ready...\n");
                return -1;
        }

        newMsg = new IPHONE_MSG;
        newMsg->nType = IPHONE_END_MSG;
        memset(newMsg->cid, 0x00, sizeof(newMsg->cid));
        memset(newMsg->phoneno, 0x00, sizeof(newMsg->phoneno));
        memset(newMsg->token, 0x00, sizeof(newMsg->token));
        newMsg->board = pHdr->board;
        newMsg->channel = pHdr->channel;
        newMsg->callid = pHdr->callid;
        strncpy(newMsg->cid, cid, sizeof(newMsg->cid)-1);
        strncpy(newMsg->phoneno, phoneno, sizeof(newMsg->phoneno)-1);
        strncpy(newMsg->token, token, sizeof(newMsg->token)-1);
        m_QueueLock.lock();
        m_MsgQueue.push((int)newMsg);
        m_QueueLock.unlock();

        logprintf(DEBUG_LEVEL1, "IPHONE_MANAGER::SendMessage(IPHONE_END_MSG) end...(asid=%d, board=%d, channel=%d, CID=%s, phoneno=%s, token=%s\n",
                newMsg->asid, newMsg->board, newMsg->channel, cid, phoneno, token);
        return 0;
}

int IPHONE_MANAGER::Dispatch_Thread()
{
	bool bEmpty;
	time_t aTime;

	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Dispatch_Thread started...\n");
	while(true)
	{
//		logprintf(DEBUG_LEVEL1, "IPHONE_Manager::m_sockfd = %s\n");
//		if (m_sockfd==NONE_SOCKET)
//		{
			sleep(1);
			logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Dispatch_Thread sleep\n");
//			continue;
//		}
//		logprintf(DEBUG_LEVEL1, "Queue dispatching working... currentType=%d\n", m_nCurrentReq);
//		m_SocketMutex.lock();
//		m_SocketMutex.unlock();
		m_QueueLock.lock();
		bEmpty = m_MsgQueue.empty();
		m_QueueLock.unlock();
		if (!bEmpty)
		{
			m_QueueLock.lock();
			m_pMsg = (IPHONE_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			m_QueueLock.unlock();
			if( m_pMsg == 0x00 ) continue;
//			printf("msg : %p\n", m_pMsg);
//			m_SocketMutex.lock();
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
//			logprintf(DEBUG_LEVEL1, "Queue dispatching ready=%d , alive time=%d...\n", m_bIPHONEReady, aTime);
			if (m_bIPHONEReady&&(m_lastAliveTime + m_nAliveTimer < aTime))
			{
//				m_SocketMutex.lock();
				m_lastAliveTime = aTime;
				m_nCurrentReq = IPHONE_ALIVE_MSG;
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
#if 0
int IPHONE_MANAGER::Select_Thread()
{
        int nLoop, ret, nMaxFd, nLen, xLoop;
	fd_set readfds; 
	struct timeval timeout;
	char buffer[4];
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Select_Thread started...\n");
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
		timeout.tv_sec = m_nResTimer2;
		timeout.tv_usec= 0;
		logprintf(DEBUG_LEVEL1, "IPHONE_Manager select working...\n");
		ret = select(m_sockfd+1, &readfds, NULL, NULL, &timeout);
		switch(ret)
		{
			case -1:
				//select error
				logprintf(DEBUG_LEVEL1, "IPHONE_Manager select error(%d)...\n", errno);
				nLen = recv(m_sockfd, buffer, 2, 0);
				if (nLen<0)
				{
					ResetConnection();
				}
				break;
			case 0:
				//time-out
				logprintf(DEBUG_LEVEL1, "IPHONE_Manager select timeout...\n");
				Event_Dispatch(TIMER_EVENT);
				break;
			default:
				if (FD_ISSET(m_sockfd, &readfds))
				{
					logprintf(DEBUG_LEVEL1, "IPHONE_Manager select data...\n");
					Event_Dispatch(SOCKET_EVENT);
				}
				break;

		}
	}
}

int IPHONE_MANAGER::Timer_Thread()
{
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Timer_Thread started...\n");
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

		logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Timer_Thread working...last=%d, now=%d\n", m_lastAliveTime, now.tv_sec);
		//CONNECT Timeout
		if (m_Timer>0 && m_Timer < now.tv_sec+1)
		{
			logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Timer_Thread connect timeout...\n");
			m_Timer = 0;
			Event_Dispatch(TIMER_EVENT);
		}
#if 1
		//PING-PONG Timeout
		else if (m_lastAliveTime>0 && m_lastAliveTime < now.tv_sec-m_nAliveTimer*m_nAliveLimit)
		{
			logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Timer_Thread alive timeout...\n");
			m_Timer = 0;
			m_SelectMutex.unlock();
			m_nCurrentReq = IPHONE_NONE_MSG;
			Event_Dispatch(TIMER_EVENT);
		}
#endif
	}
	pthread_mutex_destroy(&mut);
	pthread_cond_destroy(&con);
}
#endif
void IPHONE_MANAGER::makesendtime(char* strData)
{
        long clock;
        struct tm* mydate;

        time(&clock);
        mydate = localtime(&clock);

        sprintf(strData, "%4d%02d%02d%02d%02d%02d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday,
                        mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
}

int IPHONE_MANAGER::SendMsg()
{
	struct timeval tv;
//	IPHONE_MSG pktBDY;
	int nSendLength, nIndex;
	unsigned char sendBuffer[1024];
	char cidtime[15], SendToSrm[1024];
	long clock;
	struct tm* mydate;
	int nWrite, nStatus, nread;
	int nBoard = -1, nChannel = -1;
        unsigned int callid;
	SAM_HEAD newHEAD;

	BIO *sbio;
	PACKET toSend;

	mydate = localtime(&clock);
	
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::SendMsg begin (CurrentReq=%d)...\n", m_nCurrentReq);
//	if (m_sockfd==NONE_SOCKET)
//	{
//		logprintf(DEBUG_LEVEL1, "IPHONE_Manager::SendMsg exit (socket not ready)...\n");
//		return -1;
//	}
//	printf("sendmsg :%d\n", m_nCurrentReq);

	switch(m_nCurrentReq)
	{
		case IPHONE_CID_MSG:
			memset(sendBuffer, 0x00, sizeof(sendBuffer));
			makesendtime(cidtime);
			nSendLength = sprintf((char*)sendBuffer, (char*)PushCIDMsg, cidtime, m_pMsg->cid, m_pMsg->phoneno, m_pMsg->qookme, m_pMsg->channel, m_pMsg->board, m_pMsg->asid);
//			logprintf(DEBUG_LEVEL1, "IPHONE_Manager sendBuffer(%d) = [%s]\n", nSendLength, sendBuffer);
#if 0
			// º¸³¾ ¸Þ¼¼Áö ±¸¼º
			toSend.cmd = 0;
			toSend.token_length = TOKEN_LENGTH;
			memcpy(toSend.token,token,TOKEN_LENGTH);
			toSend.payload_length = strlen((char*)msg);
			memcpy(toSend.payload, msg, toSend.payload_length);
			toSend.activeLength = toSend.token_length + toSend.payload_length + 5;
			logprintf(DEBUG_LEVEL1, "IPHONE_Manager toSend.token(%d)[%s], toSend.payload(%d)[%s]\n", toSend.token_length, toSend.token, toSend.payload_length, toSend.payload);
			// ¿£µð¾ð º¯È¯
			toSend.token_length = htons(toSend.token_length);
			toSend.payload_length = htons(toSend.payload_length);
			
			nWrite = BIO_write(sbio, &toSend, toSend.activeLength);
			logprintf(DEBUG_LEVEL2, "IPHONE_Manager nWrite=%d, toSend.activeLength=%d \n", nWrite, toSend.activeLength);
			if (nWrite != toSend.activeLength) 
			{
//				if(! BIO_should_retry(sbio))
//				{
					logprintf(DEBUG_LEVEL2, "IPHONE_Manager Failed to send packet.\n");
					nStatus = -1;
//				}
			} 
			else 
			{
				logprintf(DEBUG_LEVEL2, "IPHONE_Manager Packet have been sent successfully!\n");
				nStatus = 0;
			}
//			g_nSend++;
			SSL_CTX_free(ctx);
#endif
			    toSend.cmd = 0;
			    toSend.token_length = TOKEN_LENGTH;
			    memcpy(toSend.token,tokena,TOKEN_LENGTH);
			    toSend.payload_length = strlen((char*)PushCIDMsg);
			    memcpy(toSend.payload, PushCIDMsg, toSend.payload_length);
			    toSend.activeLength = toSend.token_length + toSend.payload_length + 5;

    // ì~Të~Tì¸ ë³~@í~X
			    toSend.token_length = htons(toSend.token_length);
			    toSend.payload_length = htons(toSend.payload_length);
			    {
			        int nWrite = BIO_write(sbio,&toSend,toSend.activeLength);
			        if (nWrite != toSend.activeLength) {
			            logprintf(DEBUG_ERROR,"Failed to send packet.\n");
			        } else {
			            logprintf(DEBUG_LEVEL1,"Packet have been sent successfully!\n");
			        }
			    }
			    SSL_CTX_free(ctx);
			break;
		case IPHONE_END_MSG:
			memset(sendBuffer, 0x00, sizeof(sendBuffer));
			makesendtime(cidtime);
			nSendLength = sprintf((char*)sendBuffer, (char*)PushEndMsg, cidtime, m_pMsg->cid, m_pMsg->phoneno);
//			logprintf(DEBUG_LEVEL1, "sendBuffer(%d) = [%s]\n", nSendLength, sendBuffer);

			toSend.cmd = 0;
                        toSend.token_length = strlen(m_pMsg->token);
                        memcpy(toSend.token,m_pMsg->token,toSend.token_length);
                        toSend.payload_length = nSendLength;
                        memcpy(toSend.payload, sendBuffer, toSend.payload_length);
                        toSend.activeLength = toSend.token_length + toSend.payload_length + 5;
			logprintf(DEBUG_LEVEL1, "IPHONE_Manager toSend.token(%d)[%s], toSend.payload(%d)[%s]\n", toSend.token_length, toSend.token, toSend.payload_length, toSend.payload);

			toSend.token_length = htons(toSend.token_length);
                        toSend.payload_length = htons(toSend.payload_length);

                        nWrite = BIO_write(sbio,&toSend,toSend.activeLength);
                        if (nWrite != toSend.activeLength) {
                                logprintf(DEBUG_LEVEL2, "Failed to send packet.\n");
				nStatus = -1;
                        }
                        else
                        {
                                logprintf(DEBUG_LEVEL2, "Packet have been sent successfully!\n");
				nStatus = 0;
                        }
//                      g_nSend++;
			SSL_CTX_free(ctx);
                        break;
	};
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::SendMsg end...\n");

	memset(SendToSrm, 0x00, sizeof(SendToSrm));

	if (m_pMsg)
	{
		nBoard = m_pMsg->board;
		nChannel = m_pMsg->channel;
		callid = m_pMsg->callid;
		delete m_pMsg;
		m_pMsg = NULL;
	}
	if (nBoard>=0&&nChannel>=0)
	{
		newHEAD.id = EVENT_EXT_CALL;
		newHEAD.board = nBoard;
		newHEAD.channel = nChannel;
		newHEAD.callid = callid;
		memcpy(&SendToSrm, &newHEAD, sizeof(SAM_HEAD));
	}
	nread = sizeof(SAM_HEAD);
	if (nStatus!=0)
	{
		nread += sprintf(SendToSrm+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nStatus, PARAM_ETX);
		msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendToSrm);
		//g_nRecvFail++;
	}
	else
	{
		nread += sprintf(SendToSrm+nread, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendToSrm);
	}
	m_SelectMutex.lock();
	m_SelectEvent.signal();
	m_SelectMutex.unlock();
	logprintf(DEBUG_LEVEL2, "IPHONE_Manager SendToSRM board=%d, channel=%d, result=%d\n", nBoard, nChannel, nStatus);

	return 0;
}

#if 0
int IPHONE_MANAGER::Event_Dispatch(short event)
{
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Event_Dispatch begin (event=%s)...\n", event==SOCKET_EVENT ? "SOCKET" : "TIMER");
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
				case IPHONE_ALIVE_MSG:
					if (m_nAliveCount>=m_nAliveLimit)
						ResetConnection();
					else
					{
						SendAlive();
					}
					break;
				case IPHONE_CID_MSG:
					SendAlive();
					break;
				case IPHONE_NONE_MSG:
					ResetConnection();
					return 0;
			};
			m_SocketMutex.unlock();
			break;
	};
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::Event_Dispatch end...\n");
}

int IPHONE_MANAGER::RecvAck()
{
	int nBoard = -1, nChannel = -1;
	unsigned int callid;
	int nLen, nread, nLeft, nStatus;
	SAM_HEAD newHEAD;
	char RecvBuffer[1024], SendBuffer[1024], ringID[128], resultcode[5];
	char *ptr = &RecvBuffer[0];
//	IPHONE_MSG_HEADER *pHDR = (IPHONE_MSG_HEADER*)&RecvBuffer[0];
//	IPHONE_MSG_HEADER *srvBDY = (IPHONE_MSG_HEADER*)&RecvBuffer[0];
	IPHONE_MSG_RES *srvBDY = (IPHONE_MSG_RES*)&RecvBuffer[0];
	ALARM_MSG iphoneAlarm;

	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::RecvAck begin...\n");
	memset(RecvBuffer, 0x00, sizeof(RecvBuffer));
	if ((nread=recv(m_sockfd, RecvBuffer, sizeof(IPHONE_MSG_RES), 0))<=0)
	{
		logprintf(DEBUG_LEVEL1, "IPHONE_Manager::RecvAck error (%d) case#1...#%d\n", nread, __LINE__);
		ResetConnection();
		return -1;
		//
	}
	nLen = nread;
//	pHDR->length[15] = '\0';
//	nLeft = atoi(srvBDY->length);
//	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::RecvAck step#1... nLen=%d, nLeft=%d\n", nLen, nLeft);
#if 0
	ptr += nread - nLeft;
	while(nLeft > 0)
       	{
		if((nread = recv(m_sockfd, ptr, nLeft, 0)) < 0)
		{
			if(errno == EINTR)  { nread = 0; }
			else 
			{ 
				logprintf(DEBUG_LEVEL1, "IPHONE_Manager::RecvAck error case#2...#%d nLeft=%d, errno=%d\n", __LINE__, nLeft, errno);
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
		delete m_pMsg;
		m_pMsg = NULL;
	}
	switch(m_nCurrentReq)
	{
		case IPHONE_ALIVE_MSG:
			m_nAliveCount--;
			logprintf(DEBUG_LEVEL2, "IPHONE_Manager::Recv data(%d) type=ALIVE_ACK, AliveCount=%d\n", nLen, m_nAliveCount);
			logprintf(DEBUG_LEVEL1, "%s\n", RecvBuffer);
			break;
		case IPHONE_CID_MSG:
			memset(resultcode, 0x00, sizeof(srvBDY->resultCode));
			strncpy(resultcode, srvBDY->resultCode, 4);
			nStatus = atoi(resultcode);
			logprintf(DEBUG_LEVEL2, "IPHONE_Manager::Recv data(%d) type=QUERY_RESPONSE#1, Status=[%s](%d)\n", nLen, resultcode, nStatus);
			logprintf(DEBUG_LEVEL1, "%s\n", RecvBuffer);
			if (nBoard>=0&&nChannel>=0)
			{
				newHEAD.id = EVENT_EXT_CALL;
				newHEAD.board = nBoard;
				newHEAD.channel = nChannel;
				newHEAD.callid = callid;
				memcpy(SendBuffer, &newHEAD, sizeof(SAM_HEAD));
				nread = sizeof(SAM_HEAD);
//				strncpy(ringID, srvBDY->RingoID, 21);
//				logprintf(DEBUG_LEVEL2, "IPHONE_Manager ringID[%s] \n", srvBDY->RingoID);
//				if (atoi(ringID)==0)
				{
//					strncpy(ringID, srvBDY->RingoID+21, 21);
//					logprintf(DEBUG_LEVEL2, "IPHONE_Manager ringID[%s] \n", ringID);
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
				logprintf(DEBUG_LEVEL2, "IPHONE_Manager::Recv data(%d) type=QUERY_RESPONSE#2, SendToSRM board=%d, channel=%d, ringID=%s, result=%d\n", nLen, nBoard, nChannel, ringID, nStatus);
			}
			break;
	};
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::RecvAck end...\n");
	return 0;
}
#endif

int IPHONE_MANAGER::ResetConnection()
{
	struct timeval tv;
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::ResetConnection begin...\n");
	if (doReset==false)
		doReset = true;	
	else
	{
		logprintf(DEBUG_LEVEL1, "IPHONE_Manager::ResetConnection ignored...\n");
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
	m_bIPHONEReady = false;

		m_lastAliveTime = 0;
		m_QueueLock.lock();
		logprintf(DEBUG_LEVEL1, "IPHONE_Manager::ResetConnection Clear Queue (%d)...\n", m_MsgQueue.size());
		while (!m_MsgQueue.empty())
		{
			logprintf(DEBUG_LEVEL1, "IPHONE_Manager::ResetConnection continue...\n");
			m_pMsg = (IPHONE_MSG*)m_MsgQueue.front();
			m_MsgQueue.pop();
			if (!m_pMsg) continue;
			if (m_pMsg->nType != IPHONE_CID_MSG)
				continue;
			nBoard = m_pMsg->board;
			nChannel = m_pMsg->channel;
			logprintf(DEBUG_LEVEL1, "IPHONE_Manager::ResetConnection data board=%c channel=%d...\n", nBoard, nChannel);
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
	doReset = false;	
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::ResetConnection end... m_sockfd = %d\n", m_sockfd);
	return 0;
}

#if 0 
int IPHONE_MANAGER::RecvFail()
{	
	short nBoard, nChannel;
	unsigned int callid, nread;
	SAM_HEAD newHEAD;
	char SendBuffer[128];
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::RecvFail begin...\n");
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
#ifdef _TEST_ONLY
		msendsig(nread, SRM_00+nBoard, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif
	}
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::RecvFail end...\n");
	return 0;
}

int IPHONE_MANAGER::SendAlive()
{
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::SendAlive end...\n");
	m_lastAliveTime = time(NULL);
	m_nCurrentReq = IPHONE_ALIVE_MSG;
	SendMsg();
	logprintf(DEBUG_LEVEL1, "IPHONE_Manager::SendAlive end...\n");
	return 0;
}

#endif

#ifdef _TEST_ONLY

void IPHONE_MANAGER::logprintf(char nDebugLevel, char *fmt, ...)
{
//	if ( nDebugLevel<DEBUG_LEVEL2 ) return;
	if ( nDebugLevel<DEBUG_LEVEL3 ) return;

	va_list aiphone;

	va_start(aiphone, fmt);
	vprintf(fmt, aiphone);
	va_end(aiphone);
}

int main(int aiphonec, char* argv[])
{
        signal(SIGHUP,  SIG_IGN);
        signal(SIGPIPE, SIG_IGN);
        signal(SIGALRM, SIG_IGN);
	pthread_t	tid;

	IPHONE_MANAGER aManager;
//	IPHONE_MANAGER bManager;
//	IPHONE_MANAGER cManager;
	char temp[32];
	long start, end;
	int nLoop, xLoop, nMax = 100;
	SAM_HEAD aHdr;

	if (aiphonec==2) nMax = atoi(argv[1]);

	aManager.Init("17.149.34.140:2195", "pass00", 30, 3, 5, 3, 3);
//	aManager.Init("222.106.149.38", 9409, 30, 3, 5, 3, 3);
//	bManager.Init("211.33.129.218", 12348, 30, 3, 5, 3, 3);
//	cManager.Init("222.106.149.38", 9409, 30, 3, 5, 3, 3);

#if 1
	aHdr.board = 0;
	aHdr.channel = 1234;
	aHdr.id = 1000+nLoop;
	aHdr.callid = 2000+nLoop;
	printf("init - step#1\n");
	sleep(2);
	printf("Send data...\n");
	aManager.SendMessage((char*)&aHdr, "07077003000", "010166676194", (char*)token, "¾È³çÇÏ¼¼¿ä", 0);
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
#if 0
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
