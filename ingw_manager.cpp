#include "DGM_main.h"
#include "ingw_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5



extern "C"
{
extern unsigned char	g_nSelfId;
void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, char *fmt, ...);
extern void localSleep(int nSec, int nMSec);
extern char	g_strHost[32];
}

#ifdef	INGW_MODE
extern void ACC_SVCFlag_Save(int nValue);
#endif

#ifdef SRP_MODE
extern char g_nHA_State;
#endif

extern unsigned char	g_nASId;



#define NONE_SOCKET -1




void*	ingw_select_thread(void* arg)
{
	INGW_MANAGER* ptrManager = (INGW_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}


void*	ingw_dbif_thread(void *arg)
{
	INGW_MANAGER* ptrManager = (INGW_MANAGER*)arg;
	ptrManager->DBIf_Thread();
	return 0;  
}


void*	ingw_heartbeat_thread(void *arg)
{
	INGW_MANAGER* ptrManager = (INGW_MANAGER*)arg;
	ptrManager->HeartBeat_Thread();
	return 0;  
}


void*	ingw_checkmsg_thread(void *arg)
{
	INGW_MANAGER* ptrManager = (INGW_MANAGER*)arg;
	ptrManager->CheckMsg_Thread();
	return 0;  
}


INGW_MANAGER::INGW_MANAGER()
{
	m_bConnFlag 	= false;
	m_bLogInFlag 	= false;
	m_bAlarmFlag 	= false;
	m_bRateAlarmFlag= false;
	
	m_nCounter = 1;
	
	memset(m_strServer, 0, sizeof(m_strServer));
	m_nPort = 0;
	memset(m_strClientName, 0, sizeof(m_strClientName));
	
	m_nAliveTimer = 0;
	m_nAliveLimit = 0;
	m_nHBCount = 0;
	pthread_mutex_init(&m_pHBMutex, NULL);

	pthread_mutex_init(&m_pMapMutex, NULL);
	
	m_bPayPhoneSVC = false;

	m_nINGWInCnt = m_nINGWOutCnt = 0;
	m_nSuccCnt = m_nTimeoutCnt = m_nErrorCnt = 0;

	pthread_mutex_init(&m_pINGWMutex, NULL);
}


INGW_MANAGER::~INGW_MANAGER()
{
	CloseConnection();

	Clear_Ingw_Message();
	
	pthread_mutex_destroy(&m_pINGWMutex);
	pthread_mutex_destroy(&m_pHBMutex);
	pthread_mutex_destroy(&m_pMapMutex);
}


void INGW_MANAGER::Init(char* pszServerAddr, int nPort, char *pszClientName, int nAliveTimer, int nAliveLimit, int nThreshold)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "INGW_MANAGER::Init() begin...\n");

	strcpy(m_strServer, pszServerAddr);
	m_nPort = nPort;
	strcpy(m_strClientName, pszClientName);

	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	
	m_nAlarmThreshold = nThreshold;

	//////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////
	// Á×±âÀü¿¡ Àå¾Ö°¡ ÀÖ¾úÀ»Áö ¸ð¸£´Ï... ÀÏ´Ü ÇØÁ¦...
	ReleaseConnectAlarm();
	ReleaseINGWRecvAlarm();
	//////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////

/*20231101 sangchul add : ppdb external_info add
    int side = 0;
    if(g_nSelfId == 0 ) side = 106;
    else  side = 206;

    external_if_send_sql(0, side, "", "", 0, 0 , "");
    external_if_send_sql(1, side, "PPDB", m_strServer, m_nPort , 0, "INGW PPDB");
*/
	
	m_sockfd = NONE_SOCKET;
	if (g_nHA_State == HA_Active)
		InitSocket();

	pthread_create(&m_SelectThread, NULL, &ingw_select_thread, (void*)this);
	pthread_create(&m_DBIfThread, NULL, &ingw_dbif_thread, (void*)this);
	pthread_create(&m_KeepAliveThread, NULL, &ingw_heartbeat_thread, (void*)this);
	pthread_create(&m_ChkMsgThrad, NULL, &ingw_checkmsg_thread, (void*)this);
	
	
	logprintf(DEBUG_LEVEL1, "INGW_MANAGER::Init() end...\n");
}


int INGW_MANAGER::InitSocket()
{
	int nSocket = NONE_SOCKET;

	logprintf(DEBUG_LEVEL3, "Connecting to INGW Server(%s:%d)...\n", m_strServer, m_nPort);
	nSocket = TCP_MakeClientEx(m_strServer, m_nPort, 3);
	if (nSocket<0)
	{
		logprintf(DEBUG_ERROR, "INGW Server - connect fail... (result=%d, err=%d)\n", nSocket, errno);
		if (!m_bAlarmFlag)
			RegisterConnectAlarm();
/*20231101 sangchul add : ppdb external_info add
        int side = 0;
        if(g_nSelfId == 0 ) side = 106;
        else  side = 206;

        external_if_send_sql(2, side, "PPDB", m_strServer, m_nPort , 0, "INGW PPDB");
*/
		return -1;
	}
	else
	{
		//Event set
		logprintf(DEBUG_LEVEL3, "INGW Server successfully connected...(sockfd=%d)\n", nSocket);
		m_sockfd = nSocket;

		if (!Send_Ingw_LogIn())
			m_bConnFlag = false;
		else
			m_bConnFlag = true;
/*20231101 sangchul add : ppdb external_info add
        int side = 0;
        if(g_nSelfId == 0 ) side = 106;
        else  side = 206;

        external_if_send_sql(2, side, "PPDB", m_strServer, m_nPort , 1, "INGW PPDB");
*/
	}
	logprintf(DEBUG_LEVEL3, "InitSocket end..\n");
	
	return 0;
}



int INGW_MANAGER::CloseConnection()
{
	m_bConnFlag = false;
	m_bLogInFlag = false;
	
	close(m_sockfd);
	
	m_sockfd = NONE_SOCKET;
	if (!m_bAlarmFlag)
		RegisterConnectAlarm();
}


int INGW_MANAGER::ResetConnection()
{
	logprintf(DEBUG_LEVEL1, "INGW_MANAGER::ResetConnection begin...\n");


	CloseConnection();
	
	
	m_sockfd = NONE_SOCKET;
	if (g_nHA_State == HA_Active)
		InitSocket();

	logprintf(DEBUG_LEVEL1, "INGW_MANAGER::ResetConnection end... m_sockfd = %d\n", m_sockfd);

	INGWLock();
	m_nINGWInCnt = m_nINGWOutCnt = 0;
	m_nSuccCnt = m_nTimeoutCnt = m_nErrorCnt = 0;
	INGWUnlock();

	return(0);
}


int	INGW_MANAGER::RegisterConnectAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD disconnect
#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     alarmId = (g_nSelfId) ? INGW_DISCONNECT_ALARM_B : INGW_DISCONNECT_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));

    strcpy(szIp, m_strServer);

    sprintf(szCommentV5[0], "%s", szIp);
    sprintf(szCommentV5[1], "%s", "Fail");

    SEND_AlarmV2(MSG_ID_ALM, alarmId, DGM_A+g_nSelfId*16, alarmId, DGM_A+g_nSelfId*16, ALARM_ON, 2, szCommentV5);
#else
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)	// DGM-A Side
		rgAlarm.hdr.CmdNo = INGW_DISCONNECT_ALARM_A;
	else				// DGM-B Side
		rgAlarm.hdr.CmdNo = INGW_DISCONNECT_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)	
		rgAlarm.alarmId = INGW_DISCONNECT_ALARM_A;
	else
		rgAlarm.alarmId = INGW_DISCONNECT_ALARM_B;
	rgAlarm.type = ALARM_ON;
	rgAlarm.alarmFlag = ALARM_ON;
	rgAlarm.extend[0] = 2;
	sprintf(rgAlarm.comment, "INGW connection : DOWN");
	logprintf(DEBUG_LEVEL2, "--------------- ALARM ON : DISCONNECTED \n");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif

	m_bAlarmFlag = true;

	return(0);
}	


int	INGW_MANAGER::ReleaseConnectAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD connected
#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     alarmId = (g_nSelfId) ? INGW_DISCONNECT_ALARM_B : INGW_DISCONNECT_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));

    strcpy(szIp, m_strServer);

    sprintf(szCommentV5[0], "%s", szIp);
    sprintf(szCommentV5[1], "%s", "Succ");

    SEND_AlarmV2(MSG_ID_ALM, alarmId, DGM_A+g_nSelfId*16, alarmId, DGM_A+g_nSelfId*16, ALARM_OFF, 2, szCommentV5);
#else
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)	// DGM-A Side
		rgAlarm.hdr.CmdNo = INGW_DISCONNECT_ALARM_A;
	else				// DGM-B Side
		rgAlarm.hdr.CmdNo = INGW_DISCONNECT_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)	
		rgAlarm.alarmId = INGW_DISCONNECT_ALARM_A;
	else
		rgAlarm.alarmId = INGW_DISCONNECT_ALARM_B;
	rgAlarm.type = ALARM_OFF;
	rgAlarm.alarmFlag = ALARM_OFF;
	rgAlarm.extend[0] = 0;
	sprintf(rgAlarm.comment, "INGW connection : UP");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif

	m_bAlarmFlag = false;

	logprintf(DEBUG_LEVEL2, "--------------- ALARM OFF : CONNECTED \n");

	return(0);
}	


int	INGW_MANAGER::RegisterINGWRecvAlarm(int nRate)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD disconnect
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)	// DGM-A Side
		rgAlarm.hdr.CmdNo = INGW_NOT_RECEV_ALARM_A;
	else				// DGM-B Side
		rgAlarm.hdr.CmdNo = INGW_NOT_RECEV_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)	
		rgAlarm.alarmId = INGW_NOT_RECEV_ALARM_A;
	else
		rgAlarm.alarmId = INGW_NOT_RECEV_ALARM_B;
	rgAlarm.type = ALARM_ON;
	rgAlarm.alarmFlag = ALARM_ON;
	rgAlarm.extend[0] = 2;
	sprintf(rgAlarm.comment, "INGW Interface : ÀÀ´ä½ÇÆÐ·ü ÀÓ°è°ª ÃÊ°ú(%d)", m_nAlarmThreshold);
	logprintf(DEBUG_LEVEL2, "--------------- ALARM ON : ÀÀ´ä½ÇÆÐ·ü %d, ÀÓ°è°ª ÀÌ»ó(%d) \n", nRate, m_nAlarmThreshold);
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

	m_bRateAlarmFlag = true;

	return(0);
}	


int	INGW_MANAGER::ReleaseINGWRecvAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD connected
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)	// DGM-A Side
		rgAlarm.hdr.CmdNo = INGW_NOT_RECEV_ALARM_A;
	else				// DGM-B Side
		rgAlarm.hdr.CmdNo = INGW_NOT_RECEV_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)	
		rgAlarm.alarmId = INGW_NOT_RECEV_ALARM_A;
	else
		rgAlarm.alarmId = INGW_NOT_RECEV_ALARM_B;
	rgAlarm.type = ALARM_OFF;
	rgAlarm.alarmFlag = ALARM_OFF;
	rgAlarm.extend[0] = 0;
	sprintf(rgAlarm.comment, "INGW Interface : ÀÀ´ä Á¤»ó");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

	m_bRateAlarmFlag = false;

	logprintf(DEBUG_LEVEL2, "--------------- ALARM OFF : ÀÀ´ä Á¤»ó \n");

	return(0);
}	


int	INGW_MANAGER::GetProtocolID(void)
{
	int		nID;
	
	m_CountLock.lock();
	nID = m_nCounter;
	m_nCounter++;
	if (m_nCounter >= 999999)
		m_nCounter = 1;
	m_CountLock.unlock();
	
	return(nID);
}


int INGW_MANAGER::Add_Ingw_Message(int nID, int nBoard, int nChannel, int nCallID)
{
	INGW_MSG_INFO						*pInfo;
	map<int, INGW_MSG_INFO*>::iterator	iter;
	
	MapLock();
	iter = m_MsgMap.find(nID);
	if (iter != m_MsgMap.end()) 
	{
		MapUnlock();
		return(0);
	}
	
	pInfo = new INGW_MSG_INFO;
	
	pInfo->nBoard = nBoard;
	pInfo->nChannel = nChannel;
	pInfo->nCallID = nCallID;
	pInfo->nSendTime = time(NULL);
	
	m_MsgMap.insert(map<int, INGW_MSG_INFO*>::value_type(nID, pInfo));
	
	MapUnlock();
	
	return(1);
}


INGW_MSG_INFO* INGW_MANAGER::Find_Ingw_Message(int nID)
{
	INGW_MSG_INFO *pInfo = NULL;
	map<int, INGW_MSG_INFO*>::iterator	iter;

	MapLock();
	iter = m_MsgMap.find(nID);
	if (iter == m_MsgMap.end()) 
	{
		MapUnlock();
		return(NULL);
	}
	pInfo = (*iter).second;

	m_MsgMap.erase(iter);

	MapUnlock();
	
	return(pInfo);
}


int INGW_MANAGER::Clear_Ingw_Message(void)
{
	INGW_MSG_INFO						*pInfo;
	map<int, INGW_MSG_INFO*>::iterator	iter;
	
	MapLock();
	for (iter = m_MsgMap.begin(); iter != m_MsgMap.end(); iter++)
	{
		pInfo = (*iter).second;
		delete pInfo;
	}
	
	m_MsgMap.clear();

	MapUnlock();
	
	return(1);
}


int INGW_MANAGER::Send_Ingw_LogIn(void)
{
	int					nID;
	char				szTemp[50];
	INGW_REGISTER_REQ	reg_msg;
	
	m_bLogInFlag = false;
	memset(m_szSessionID, 0, sizeof(m_szSessionID));
	
	memset(&reg_msg, ' ', sizeof(INGW_REGISTER_REQ));
	memcpy(reg_msg.common_Req.head.szMark, "INGW_REQ", strlen("INGW_REQ"));
	memcpy(reg_msg.common_Req.head.szClientName, m_strClientName, strlen(m_strClientName));
	memcpy(reg_msg.common_Req.head.szServiceName, "INGW", strlen("INGW"));
	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%d", sizeof(INGW_REGISTER_REQ)-64);
	memcpy(reg_msg.common_Req.head.szLength, szTemp, strlen(szTemp));
	memcpy(reg_msg.common_Req.head.szVersion, PROTOCOL_VERSION, strlen(PROTOCOL_VERSION));
	reg_msg.common_Req.head.nOpCode = 0x00000001;
	reg_msg.common_Req.head.nSvcOP = 0x00000000;
	nID = GetProtocolID();
	reg_msg.common_Req.head.nProtoclID = nID;
	reg_msg.common_Req.head.nTotParamCount = 0;
	reg_msg.common_Req.head.nTotParamSize = 0;

	// Send Log-In
	if (send(m_sockfd, (char *)&reg_msg, sizeof(INGW_REGISTER_REQ), 0) <= 0)
	{
		logprintf(DEBUG_ERROR, "INGW_MANAGER::Send_Ingw_LogIn() send fail...(Packet ID=%d)\n", nID); 
		return(0);
	}
	logprintf(DEBUG_LEVEL2, "INGW_MANAGER::Send_Ingw_LogIn() send end...(Packet ID=%d)\n", nID); 

	return(1);
}


int INGW_MANAGER::Send_Ingw_Heartbeat(void)
{
	int					nID;
	char				szTemp[50];
	INGW_ALIVE_REQ		alive_msg;
	
	memset(&alive_msg, ' ', sizeof(INGW_ALIVE_REQ));
	memcpy(alive_msg.common_Req.head.szMark, "INGW_REQ", strlen("INGW_REQ"));
	memcpy(alive_msg.common_Req.head.szClientName, m_strClientName, strlen(m_strClientName));
	memcpy(alive_msg.common_Req.head.szServiceName, "INGW", strlen("INGW"));
	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%d", sizeof(INGW_ALIVE_REQ)-64);
	memcpy(alive_msg.common_Req.head.szLength, szTemp, strlen(szTemp));
	memcpy(alive_msg.common_Req.head.szVersion, PROTOCOL_VERSION, strlen(PROTOCOL_VERSION));
	memcpy(alive_msg.common_Req.head.szSessionID, m_szSessionID, sizeof(alive_msg.common_Req.head.szSessionID));
	alive_msg.common_Req.head.nOpCode = 0x00000008;
	alive_msg.common_Req.head.nSvcOP = 0x00000000;
	nID = GetProtocolID();
	alive_msg.common_Req.head.nProtoclID = nID;
	alive_msg.common_Req.head.nTotParamCount = 0;
	alive_msg.common_Req.head.nTotParamSize = 0;

	// Send Heartbeat
	if (send(m_sockfd, (char *)&alive_msg, sizeof(INGW_ALIVE_REQ), 0) <= 0)
	{
		logprintf(DEBUG_ERROR, "INGW_MANAGER::Send_Ingw_Heartbeat() send fail...(Packet ID=%d)\n", nID); 
		return(0);
	}
	logprintf(DEBUG_LEVEL2, "INGW_MANAGER::Send_Ingw_Heartbeat() send end...(Packet ID=%d)\n", nID); 

	return(1);
}


int INGW_MANAGER::Send_Ingw_SVC_Req(SAM_HEAD *precHEAD, char *pszCallNum)
{
	int			nID, nParamSize = 0, nResult;
	char			szTemp[50];
	char			szSendMsg[512];
	INGW_SVC_INFO_REQ	*svc_req;

	int			nIndex = 0;
	SAM_HEAD 		recHEAD;
	char 	 		SendBuffer[2048];
	
	logprintf(DEBUG_LEVEL1, "INGW_MANAGER::Send_Ingw_SVC_Req() begin...\n");

	if (!m_bConnFlag || !m_bLogInFlag)
	{
/*		
		if (m_bPayPhoneSVC == true)	// ¼±ºÒÆù ¼­ºñ½º ¼ÒÅë
			nResult = 91;
		else
*/			nResult = 90;

		recHEAD.board = precHEAD->board;
		recHEAD.channel = precHEAD->channel;
		recHEAD.id = EVENT_EXT_CALL;
		recHEAD.reserved = 0;
		recHEAD.callid = precHEAD->callid;
		memset(SendBuffer, 0, sizeof(SendBuffer));
		memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
		nIndex = sizeof(SAM_HEAD);

		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		logprintf(DEBUG_LEVEL2, "INGW_MANAGER::Send_Ingw_SVC_Req() - INGW interface fail...(board=%d, channel=%d, Result=%d)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								nResult);
		return(-1);
	}

	memset(szSendMsg, ' ', sizeof(szSendMsg));	
	svc_req = (INGW_SVC_INFO_REQ *) szSendMsg;
//	memset(svc_req, ' ', sizeof(INGW_SVC_INFO_REQ));

	// Set Parameter
	memcpy(svc_req->common_Param.szParamID, "MDN", strlen("MDN"));
	svc_req->common_Param.szParamType[0] = 'A';
	sprintf(svc_req->common_Param.szParamValue, "%s", pszCallNum);
	svc_req->common_Param.nParamSize = strlen(svc_req->common_Param.szParamValue);
	nParamSize = 3 + 1 + 4 + svc_req->common_Param.nParamSize;

	memcpy(svc_req->common_Req.head.szMark, "INGW_REQ", strlen("INGW_REQ"));
	memcpy(svc_req->common_Req.head.szClientName, m_strClientName, strlen(m_strClientName));
	memcpy(svc_req->common_Req.head.szServiceName, "PPDBSVC", strlen("PPDBSVC"));

	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%d", sizeof(INGW_COMMON_REQ)+nParamSize-64);
	memcpy(svc_req->common_Req.head.szLength, szTemp, strlen(szTemp));

	memcpy(svc_req->common_Req.head.szVersion, PROTOCOL_VERSION, strlen(PROTOCOL_VERSION));
	memcpy(svc_req->common_Req.head.szSessionID, m_szSessionID, sizeof(svc_req->common_Req.head.szSessionID));
	svc_req->common_Req.head.nOpCode = 0x00000004;
	svc_req->common_Req.head.nSvcOP = 0x00000001;
	nID = GetProtocolID();
	svc_req->common_Req.head.nProtoclID = nID;
	svc_req->common_Req.head.nTotParamCount = 1;
	svc_req->common_Req.head.nTotParamSize = nParamSize;


// 20130502 - Àü¼Û ÈÄ ¹Ù·Î ÀÀ´äÀÌ ¿À¸é Map¿¡¼­ Ã£Áö´Â ¸øÇÏ´Â Çö»ó º¸¿Ï
	Add_Ingw_Message(nID, precHEAD->board, precHEAD->channel, precHEAD->callid);


	// Send Heartbeat
	int	nSendSize;
//	if ((nSendSize = send(m_sockfd, (char *)&svc_req, sizeof(INGW_COMMON_REQ)+nParamSize, 0)) <= 0)
	if ((nSendSize = send(m_sockfd, szSendMsg, sizeof(INGW_COMMON_REQ)+nParamSize, 0)) <= 0)
	{
		logprintf(DEBUG_ERROR, "INGW_MANAGER::Send_Ingw_SVC_Req() send fail...(Packet ID=%d, board=%d, channel=%d, called=%s)\n", 
								nID,
								precHEAD->board,
								precHEAD->channel, 
								pszCallNum); 


		// 20130502 - Àü¼Û ÈÄ ¹Ù·Î ÀÀ´äÀÌ ¿À¸é Map¿¡¼­ Ã£Áö´Â ¸øÇÏ´Â Çö»ó º¸¿Ï - Map¿¡ »èÁ¦
		INGW_MSG_INFO       *pInfo;
		pInfo = NULL;
		if ( (pInfo = Find_Ingw_Message(nID)) != NULL)
			delete pInfo;
		//


/*
		if (m_bPayPhoneSVC == true)	// ¼±ºÒÆù ¼­ºñ½º ¼ÒÅë
			nResult = 91;
		else
*/			nResult = 90;

		recHEAD.board = precHEAD->board;
		recHEAD.channel = precHEAD->channel;
		recHEAD.id = EVENT_EXT_CALL;
		recHEAD.reserved = 0;
		recHEAD.callid = precHEAD->callid;
		memset(SendBuffer, 0, sizeof(SendBuffer));
		memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
		nIndex = sizeof(SAM_HEAD);

		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		logprintf(DEBUG_LEVEL2, "INGW_MANAGER::Send_Ingw_SVC_Req() - INGW interface : send fail...(board=%d, channel=%d, Result=%d)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								nResult);

		return(-1);
	}
	logprintf(DEBUG_LEVEL2, "INGW_MANAGER::Send_Ingw_SVC_Req() size (send %d, head %d, tot %d)\n", nSendSize, sizeof(INGW_COMMON_REQ)+nParamSize-64, sizeof(INGW_COMMON_REQ)+nParamSize);
	logprintf(DEBUG_LEVEL2, "INGW_MANAGER::Send_Ingw_SVC_Req() send end...(Packet ID=%d, board=%d, channel=%d, called=%s)\n",
							nID,
							precHEAD->board,
							precHEAD->channel, 
							pszCallNum); 

// 20130502 - Àü¼Û ÈÄ ¹Ù·Î ÀÀ´äÀÌ ¿À¸é Map¿¡¼­ Ã£Áö´Â ¸øÇÏ´Â Çö»ó º¸¿Ï
//	Add_Ingw_Message(nID, precHEAD->board, precHEAD->channel, precHEAD->callid);

	INGWLock();
	m_nINGWOutCnt++;
	INGWUnlock();
	
	return(1);
}


int INGW_MANAGER::DBIf_Thread()
{
	int		nInCnt, nOutCnt, nSuccCnt, nTimeoutCnt, nErrorCnt;
	int 	TotalinCnt = 0, TotaloutCnt = 0, TotalSuccCnt = 0, TotalTimeout = 0, TotalError = 0; //5ºÐ Åë°è º¯¼ö
	int		nRate = 0;
	
	while(true)
	{
		if (g_nHA_State == HA_Active)
		{
			if( time(NULL)%5 == 0 ) 
			{
				INGWLock();
				nInCnt 		= m_nINGWInCnt;
				nOutCnt 	= m_nINGWOutCnt;
				nSuccCnt 	= m_nSuccCnt;
				nTimeoutCnt = m_nTimeoutCnt;
				nErrorCnt 	= m_nErrorCnt;
				
				m_nINGWInCnt 	= 0;
				m_nINGWOutCnt 	= 0;
				m_nSuccCnt 		= 0;
				m_nTimeoutCnt 	= 0;
				m_nErrorCnt 	= 0;
				INGWUnlock();

				TotalinCnt 		= TotalinCnt + nInCnt;
				TotaloutCnt 	= TotaloutCnt + nOutCnt;
				TotalSuccCnt 	= TotalSuccCnt + nSuccCnt;
				TotalTimeout 	= TotalTimeout + nTimeoutCnt;
				TotalError 		= TotalError + nErrorCnt;

				// ¼º°ø·ü Àå¾Ö....
				if (m_nAlarmThreshold != 0)
				{
					if (nOutCnt == 0)
					{
						// Àå¾Ö ÇØÁ¦...
						if (m_bRateAlarmFlag)
							ReleaseINGWRecvAlarm();
					}
					else
					{	
						nRate = (nTimeoutCnt+nErrorCnt) * 100 / nOutCnt;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::DBIf_Thread() Fail-Rate = (%d + %d) * 100 / %d =  %d\n", nTimeoutCnt, nErrorCnt, nOutCnt, nRate);
						if ( nRate > m_nAlarmThreshold)	// ½ÇÆÐ·üÀÌ ÀÓ°è°ª ÀÌ»óÀÏ °æ¿ì
						{
							// Àå¾Ö µî·Ï
							if (!m_bRateAlarmFlag)
								RegisterINGWRecvAlarm(nRate);
						}
						else
						{
							// Àå¾Ö ÇØÁ¦
							if (m_bRateAlarmFlag)
								ReleaseINGWRecvAlarm();
						}
					}
				}
				
				// 5ºÐ Åë°è...
				if(time(NULL)%300 == 0)
				{
					UpdateTraffic5min(g_nASId, "PREPAY", TotaloutCnt, TotalinCnt, m_bConnFlag?1:0, TotalSuccCnt, TotalTimeout, TotalError);
					TotalinCnt = TotaloutCnt = TotalSuccCnt = TotalTimeout = TotalError = 0;
				}
//				UpdateTraffic(g_nASId, "PREPAY", nOutCnt/MAX_TPS_TIME, nInCnt/MAX_TPS_TIME, m_bConnFlag?1:0);
				UpdateTraffic(g_nASId, "PREPAY", nOutCnt, nInCnt, m_bConnFlag?1:0);
			}
		}
		else	// Active->Standby ÀÎ°æ¿ì Àå¾Ö ÇØÁ¦...
		{
			if (m_bRateAlarmFlag)
				ReleaseINGWRecvAlarm();
		}
		sleep(1);
	}
	
	return(0);
}


int INGW_MANAGER::HeartBeat_Thread()
{
	int		nSvcKey;
	char	szBuf[MAX_MSG_BUFFER], szSessionID[50];
	bool	bHeartBeatFlag;

	bHeartBeatFlag = false;
	while(true)
	{
		if (g_nHA_State == HA_Active)
		{
			if (m_nAliveLimit > 0)
			{
				HBLock();
				if (m_nHBCount >= m_nAliveLimit)
				{
					m_nHBCount = 0;

					//Re-Connect
					m_bConnFlag = false;
					
					HBUnlock();
					sleep(1);
					continue;
				}
				HBUnlock();
			}
			
			if( m_nAliveTimer && time(NULL)%m_nAliveTimer == 0 && m_bConnFlag == true && m_bLogInFlag == true)
			{
				if ( bHeartBeatFlag == true)
				{
					usleep(100000);
					continue;
				}

				// HeartBeat ¸Þ½ÃÁö Àü¼Û...
				Send_Ingw_Heartbeat();

				HBLock();
				m_nHBCount++;
				logprintf(DEBUG_LEVEL1, "INGW_MANAGER::HeartBeat_Thread() HeartBeat-Info...(HBCount=%d)\n", m_nHBCount); 
				HBUnlock();

				bHeartBeatFlag = true;
			}
			else
				bHeartBeatFlag = false;
		}
		else
		{
			HBLock();
			m_nHBCount = 0;
			HBUnlock();
		}

//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
// for TEST		
/*
		if (time(NULL)%2 == 0)
			TestSend_Ingw_SVC_Req();
*/
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
//////////////////////////////////////////////////////
			
//		sleep(1);
		usleep(100000);
	}
	
	return(0);
}


int INGW_MANAGER::CheckMsg_Thread()
{
	int									nID;
	INGW_MSG_INFO						*pInfo;
	map<int, INGW_MSG_INFO*>::iterator	iter;

	int					nIndex = 0, nResult;
	SAM_HEAD 			recHEAD;
	char 	 			SendBuffer[2048];

	int					nTotCnt, nDelCnt;
	while(true)
	{
		sleep(2);
		if (g_nHA_State == HA_Active)
		{
			// Message Map °Ë»ç...
			MapLock();
			nTotCnt = nDelCnt = 0;
			for (iter = m_MsgMap.begin(); iter != m_MsgMap.end(); iter++)
			{
				nTotCnt++;
				
				nID = (*iter).first;
				pInfo = (*iter).second;
				
				if ((time(NULL) - pInfo->nSendTime) >= 5)
				{
					nDelCnt++;

					INGWLock();
					m_nTimeoutCnt++;
					INGWUnlock();
					
/*					// return to ½Ã³ª¸®¿À...
					if (m_bPayPhoneSVC == true)	// ¼±ºÒÆù ¼­ºñ½º ¼ÒÅë
						nResult = 91;
					else
*/						nResult = 90;
			
					recHEAD.board = pInfo->nBoard;
					recHEAD.channel = pInfo->nChannel;
					recHEAD.id = EVENT_EXT_CALL;
					recHEAD.reserved = 0;
					recHEAD.callid = pInfo->nCallID;
					memset(SendBuffer, 0, sizeof(SendBuffer));
					memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
					nIndex = sizeof(SAM_HEAD);
			
					nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
					msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
					logprintf(DEBUG_LEVEL3, "INGW_MANAGER::CheckMsg_Thread() - Response Timeout, ID=%d, Board=%d, Channel=%d, Result=%d\n", 
											nID,
											recHEAD.board, 
											recHEAD.channel, 
											nResult);
					
					delete pInfo;
					m_MsgMap.erase(iter);
				}
			}
			logprintf(DEBUG_LEVEL2, "INGW_MANAGER::CheckMsg_Thread() - Waiting Message Count, Total=%d, Delete=%d\n", 
									nTotCnt,
									nDelCnt);
					
			MapUnlock();
		}
//////////////////////////////////////////
//////////////////////////////////////////
//////////////////////////////////////////
		// Standby ÀÏ¶§... map ¿¡ ³²¾Æ ÀÖ´Â ¸Þ½ÃÁö Ã³¸® ¹æ¾È
		else
		{
			MapLock();
			for (iter = m_MsgMap.begin(); iter != m_MsgMap.end(); iter++)
			{
				nID = (*iter).first;
				pInfo = (*iter).second;
				
			
/*				// return to ½Ã³ª¸®¿À...
				if (m_bPayPhoneSVC == true)	// ¼±ºÒÆù ¼­ºñ½º ¼ÒÅë
					nResult = 91;
				else
*/					nResult = 90;
			
				recHEAD.board = pInfo->nBoard;
				recHEAD.channel = pInfo->nChannel;
				recHEAD.id = EVENT_EXT_CALL;
				recHEAD.reserved = 0;
				recHEAD.callid = pInfo->nCallID;
				memset(SendBuffer, 0, sizeof(SendBuffer));
				memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
				nIndex = sizeof(SAM_HEAD);
			
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
				msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
				logprintf(DEBUG_LEVEL2, "INGW_MANAGER::CheckMsg_Thread() - Standby State, ID=%d, Board=%d, Channel=%d, Result=%d\n", 
							nID,
							recHEAD.board, 
							recHEAD.channel, 
							nResult);
				
				delete pInfo;
				m_MsgMap.erase(iter);
			}
			MapUnlock();
		}	
	}
	
	return(0);
}


int INGW_MANAGER::Select_Thread()
{
	int		ret;
	fd_set 	readfds, expfds; 
	struct 	timeval timeout;
	time_t tLastTime;

	tLastTime = 0;
	
	logprintf(DEBUG_LEVEL1, "INGW_MANAGER::Select_Thread started...\n");
	while(true)
	{
		logprintf(DEBUG_LEVEL1, "INGW_MANAGER::Select_Thread ha status... [%d]\n", g_nHA_State);
		if (g_nHA_State != HA_Active)
		{
			if (m_bConnFlag == true) // Active->Standby ¿¿	
			{
				CloseConnection();
				logprintf(DEBUG_LEVEL3, "INGW_MANAGER::Select_Thread() Active->Standby, INGW disconnected...\n");
			}
			if (m_bAlarmFlag) // INGW ¿¿¿ ¿¿¿ ¿¿ ¿¿...	
			{
				ReleaseConnectAlarm();			
			}
/*20231101 sangchul add : ppdb external_info add
            int side = 0;
            if(g_nSelfId == 0 ) side = 106;
            else  side = 206;

            external_if_send_sql(2, side, "PPDB", m_strServer, m_nPort , 1, "INGW PPDB");
*/
			sleep(1);
			continue;
		}
		
		if (m_bConnFlag == false)
		{
			sleep(1);
			ResetConnection();
			continue;
		}

		FD_ZERO(&readfds);
		FD_ZERO(&expfds);
		FD_SET(m_sockfd, &readfds);
		FD_SET(m_sockfd, &expfds);
		timeout.tv_sec = 5;
		timeout.tv_usec= 0;
		
		logprintf(DEBUG_LEVEL1, "INGW_MANAGER select working...\n");
		ret = select(m_sockfd+1, &readfds, NULL, &expfds, &timeout);
		if (ret == 0)
		{
			if (!m_bLogInFlag)  // LogIn response ¿¿¿ ¿ ¿ ¿¿	
			{
				ResetConnection();
			}
			continue;
		}
		
		if (ret < 0)
		{
			// select error
			logprintf(DEBUG_LEVEL3, "INGW_MANAGER select error(%d)...\n", errno);
			CloseConnection();
			continue;
		}

		if (FD_ISSET(m_sockfd, &readfds))
		{
			// Receive
			if (RecvMsg() <= 0)
				CloseConnection();
		}
		else if (FD_ISSET(m_sockfd, &expfds))
		{
			logprintf(DEBUG_LEVEL3, "INGW_MANAGER select error(exception)...\n");
			CloseConnection();
		}
	}
	
	return(0);
}


int INGW_MANAGER::RecvMsg(void)
{
	int				nLen, nHeaderSize = 0, nBodySize = 0, nID, nResult = 0;
	char			*pszEnd;
	char			szBuf[MAX_MSG_BUFFER], szTemp[256];
	INGW_HEADER		*pHead;
	unsigned int	*pValue;

	int				nIndex = 0;
	SAM_HEAD 		recHEAD;
	char 	 		SendBuffer[2048];

	char			*pParamPtr;
	char			szParamID[10];
	char			szParamValue[256];
	
	// Read Header(64bytes)
	memset(szBuf, ' ', sizeof(char)*MAX_MSG_BUFFER);
	nHeaderSize = recv(m_sockfd, szBuf, sizeof(INGW_HEADER), 0);
	if (nHeaderSize <= 0)
	{
		logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg error (%d)\n", nHeaderSize);
		return(nHeaderSize);
	}
	if (nHeaderSize != sizeof(INGW_HEADER))
	{
		logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg, Receive Header-size =%d, Invalid Header Size (%d != %d)\n", 
								nHeaderSize,
								nHeaderSize,
								sizeof(INGW_HEADER));
		return(1);
	}
	
	pHead = (INGW_HEADER *)szBuf;
	if (strncmp(pHead->szMark, "INGW", strlen("INGW")))
	{
		logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg, Invalid Header Mark [%-16.16s]\n", pHead->szMark);
		return(1);
	}
	
	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, pHead->szLength, sizeof(pHead->szLength));
	nLen = atoi(szTemp);
	nLen -= (sizeof(INGW_HEADER) - 64);
	if (nLen > 0)
	{
		nBodySize = recv(m_sockfd, &szBuf[nHeaderSize], nLen, 0);
		if (nBodySize <= 0)
		{
			logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg Message-Body error (%d)\n", nBodySize);
			return(nBodySize);
		}
		if (nBodySize != nLen)
		{
			logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg, Receive Body-size =%d, Invalid Body Size (%d != %d)\n", 
									nBodySize,
									nBodySize,
									nLen);
			return(1);
		}
	}
	
	switch(pHead->nOpCode)
	{
		case 0x00000001:    // ¿¿¿ ¿¿ ¿¿¿ ¿¿ ¿¿	
			if (pHead->nSvcOP != 0x00000000)
				break;

			INGW_REGISTER_RSP	*pRegiRsp;
			
			pRegiRsp = (INGW_REGISTER_RSP *) szBuf;
			if (pRegiRsp->common_Rsp.nErrCode == 3 && !strncmp(pRegiRsp->common_Param.szParamID, "IP", strlen("IP")))   // ¿¿¿...	
			{
				sprintf(szTemp, "%.*s", pRegiRsp->common_Param.nParamSize, pRegiRsp->common_Param.szParamValue);
				logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg, Change INGW IP (%s -> %s)\n", m_strServer, szTemp);
				sprintf(m_strServer, szTemp);
				return(0);
			}
			if (pRegiRsp->common_Rsp.nErrCode != 0)
			{
				logprintf(DEBUG_ERROR, "INGW_MANAGER::RecvMsg, INGW Register fail, error code %d\n", pRegiRsp->common_Rsp.nErrCode);
				return(0);
			}
			
			memcpy(m_szSessionID, pHead->szSessionID, sizeof(pHead->szSessionID));
			
			m_bLogInFlag = true;
			logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg, INGW Register success\n");
			if (m_bAlarmFlag)
				ReleaseConnectAlarm();
			break;
			
		case 0x00000002:    // ¿¿¿ ¿¿ ¿¿¿ ¿¿ ¿¿	
			break;		    // ¿¿ ¿¿ ¿¿(¿¿¿ ¿¿ ¿¿ case¿ ¿¿)	
			
		case 0x00000004:    // ¿¿¿ ¿¿ ¿¿¿ ¿¿ ¿¿	
			if (pHead->nSvcOP != 0x00000001)
			{
				logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg, Invalid SVCOP : 0x%x, Message Ignored !!!!\n", pHead->nSvcOP);
				break;
			}

			INGW_SVC_INFO_RSP	*pSvcRsp;
			INGW_MSG_INFO		*pInfo;
			INGW_COMMON_PARAM	*pParam;
			int					nErrCode;

			
			pSvcRsp = (INGW_SVC_INFO_RSP *) szBuf;
			
			nID = pSvcRsp->common_Rsp.head.nProtoclID;
			// find info to map
			pInfo = NULL;
			if ( (pInfo = Find_Ingw_Message(nID)) == NULL)
			{
				logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg, Not found INGW-Message (ID:%d)\n", nID);
			}
			else
			{
		        INGWLock();
	        	m_nINGWInCnt++;
	        	INGWUnlock();

				nResult = -1;
				switch(pSvcRsp->common_Rsp.nErrCode)
				{
					case 0:  // ¿¿	
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = ¼º°ø)\n");
					
                        // Parameter ¿¿...
						pParamPtr = pSvcRsp->pszParam;
						memset(szParamID, 0, sizeof(szParamID));
						memset(szParamValue, 0, sizeof(szParamValue));
						pParamPtr = ParsingParameter(pParamPtr, szParamID, szParamValue);
						if (!strncmp(szParamID, "P02", strlen("P02")))
							nResult = atoi(szParamValue);

						memset(szParamID, 0, sizeof(szParamID));
						memset(szParamValue, 0, sizeof(szParamValue));
						pParamPtr = ParsingParameter(pParamPtr, szParamID, szParamValue);
                        if (!strncmp(szParamID, "P02", strlen("P02")))
                            nResult = atoi(szParamValue);

						memset(szParamID, 0, sizeof(szParamID));
						memset(szParamValue, 0, sizeof(szParamValue));
						pParamPtr = ParsingParameter(pParamPtr, szParamID, szParamValue);
                        if (!strncmp(szParamID, "P02", strlen("P02")))
                            nResult = atoi(szParamValue);
		
//						nResult = atoi(szParamValue);
						switch(nResult)
						{
							case 1: // ¿¿¿¿ ¿¿	
								nResult = 1;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = ¼±ºÒ°í°´ °¡ÀÔ)\n");
								break;
							case 2: // ¿¿¿¿ ¿¿	
								nResult = 2;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = ¼±ºÒ°í°´ ÇØÁö)\n");
								break;
							case 3: // ¿¿¿¿ ¿¿¿¿ ¿¿	
								nResult = 3;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = ¼±ºÒ°í°´ ¹øÈ£ÀÌµ¿ °¡ÀÔ)\n");
								break;
							case 4: // ¿¿¿¿ ¿¿¿¿ ¿¿	
								nResult = 4;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = ¼±ºÒ°í°´ ¹øÈ£ÀÌµ¿ ÇØÁö)\n");
								break;
							case 5: // ¿¿¿¿ -> ¿¿¿¿	
								nResult = 5;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = ÈÄºÒ°í°´ -> ¼±ºÒ°í°´)\n");
								break;
							case 6: // ¿¿¿¿ -> ¿¿¿¿	
								nResult = 6;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = ¼±ºÒ°í°´ -> ÈÄºÒ°í°´)\n");
								break;
							case 7: // ¿¿¿¿ ¿¿	
								nResult = 7;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = °¡»ó¹øÈ£ µî·Ï)\n");
								break;
							case 8: // ¿¿¿¿ ¿¿	
								nResult = 8;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = °¡»ó¹øÈ£ ÇØÁö)\n");
								break;
							default:
								nResult = 99;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Result = 99 - ±âÅ¸ ¼±ºÒÆù ÀÀ´ä)\n");
								break;
						}
						break; 
					case 1: // ¿¿¿ ¿¿ ¿¿	
						nResult = -1;
						nErrCode = 0;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = ¼­ºñ½º »óÅÂ ¿À·ù)\n");
						
						pParamPtr = pSvcRsp->pszParam;
						memset(szParamID, 0, sizeof(szParamID));
						memset(szParamValue, 0, sizeof(szParamValue));
						pParamPtr = ParsingParameter(pParamPtr, szParamID, szParamValue);
                        if (!strncmp(szParamID, "ERR", strlen("ERR")))
                            nErrCode = atoi(szParamValue);
						
						memset(szParamID, 0, sizeof(szParamID));
						memset(szParamValue, 0, sizeof(szParamValue));
						pParamPtr = ParsingParameter(pParamPtr, szParamID, szParamValue);
                        if (!strncmp(szParamID, "ERR", strlen("ERR")))
                            nErrCode = atoi(szParamValue);
						
						switch(nErrCode)
						{
							case 101:	// MDN/SERVER mismatch
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Error Code = MDN/SERVER mismatch)\n");
								break;
							case 102:   // ¿¿ MDN ¿¿	
								nResult = 0;
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Error Code = Âø½Å MDN °á¹ø - ÈÄºÒÆù Ã³¸®)\n");
								break;
							case 103:	// Parameter missing
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Error Code = Parameter missing)\n");
								break;
							case 104:	// Parameter error
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Error Code = Parameter error)\n");
								break;
							default:
								logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(Error Code = Unknown Err-Parameter-Value)\n");
								break;
						}			
						break; 
					case 2: // ¿¿ ¿¿¿¿ ¿¿ ¿¿	
						nResult = -1;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = ¿äÃ» ÇÁ·ÎÅäÄÝ ±¸¹® ¿À·ù)\n");
						break; 
					case 3: // ¿¿¿ ¿¿¿¿ INGW ¿¿¿¿¿ ¿¿¿¿ ¿¿	
						nResult = -1;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = ¿øÇÏ´Â ¼­ºñ½º°¡ INGW ½Ã½ºÅÛ¿¡¼­ Á¦°øµÇÁö ¾ÊÀ½)\n");
						break; 
					case 4: // ¿¿¿ ¿¿ ¿¿¿ ¿¿ ¿¿¿	
						nResult = -1;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = ¼­ºñ½º »ç¿ë µî·ÏÀ» Áßº¹ ¿äÃ»ÇÔ)\n");
						break; 
					case 5: // ¿¿¿ ¿¿ ¿¿ ¿¿ ¿¿ ¿¿¿¿¿ ¿¿¿	
						nResult = -1;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = ¼­ºñ½º »ç¿ë µî·Ï Àü¿¡ ´Ù¸¥ ÇÁ·ÎÅäÄÝÀ» ¿äÃ»ÇÔ)\n");
						break; 
					case 6: // Client Name¿ ¿¿¿¿ ¿¿	
						nResult = -1;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = Client NameÀÌ µî·ÏµÇÁö ¾ÊÀ½)\n");
						break; 
					case 7: // ¿ ¿¿ Session ID¿ ¿¿¿	
						nResult = -1;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = Àß ¸øµÈ Session ID¸¦ ÀÔ·ÂÇÔ)\n");
						break; 
					default:
						nResult = -1;
						logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(result = Unknown Error Code(%d))\n", pSvcRsp->common_Rsp.nErrCode);
						break; 
				}
				if (nResult == -1)
				{
					INGWLock();
					m_nErrorCnt++;
					INGWUnlock();
/*					
					if (m_bPayPhoneSVC == true)  // ¿¿¿ ¿¿¿ ¿¿	
						nResult = 91;
					else
*/						nResult = 90;
				}
				else
				{
					INGWLock();
					m_nSuccCnt++;
					INGWUnlock();
				}
				
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
// for TEST
/*
				if ( !strncmp(pSvcRsp->common_Rsp.head.szServiceName, "PPDBSVC_TEST", strlen("PPDBSVC_TEST")) )
				{
					delete pInfo;
					return(1);
				}
*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////				
				
				recHEAD.board = pInfo->nBoard;
				recHEAD.channel = pInfo->nChannel;
				recHEAD.id = EVENT_EXT_CALL;
				recHEAD.reserved = 0;
				recHEAD.callid = pInfo->nCallID;
				memset(SendBuffer, 0, sizeof(SendBuffer));
				memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
				nIndex = sizeof(SAM_HEAD);
		
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
				msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
				logprintf(DEBUG_LEVEL2, "INGW_MANAGER::RecvMsg() - INGW SVC Response...(board=%d, channel=%d, Result=%d)\n", 
										recHEAD.board, 
										recHEAD.channel, 
										nResult);
										
				delete pInfo;
			}
			break;
			
		case 0x00000008:	// Heartbeat ¿¿ 
			if (pHead->nSvcOP != 0x00000000)
				break;

			INGW_ALIVE_RSP	*pAliveRsp;
			
			pAliveRsp = (INGW_ALIVE_RSP *) szBuf;
			
			HBLock();
			m_nHBCount = 0;
			logprintf(DEBUG_LEVEL1, "INGW_MANAGER::RecvMsg() HeartBeat recv...(HBCount=%d)\n", m_nHBCount);
			HBUnlock();

			if (!strncmp(pAliveRsp->common_Param.szParamID, "STA", strlen("STA")))
			{
				pValue = (unsigned int *) pAliveRsp->common_Param.szParamValue;
				logprintf(DEBUG_LEVEL3, "INGW_MANAGER::RecvMsg, INGW State (%s)\n", (int)(*pValue) ? "Busy" : "Idle");
			}
			
			break;
	}
	
	return(nHeaderSize+nBodySize);
}


char* INGW_MANAGER::ParsingParameter(char *pBuf, char *pszParamID, char *pszValue)
{
	INGW_COMMON_PARAM	*pParam;
	unsigned int		*pUINT, nResult;
	int			nSize = 0;
	
	pParam = (INGW_COMMON_PARAM *) pBuf;
	
	switch(pParam->szParamType[0])
	{
		case 'B':
		        sprintf(pszParamID, "%.3s", pParam->szParamID);
       			logprintf(DEBUG_LEVEL2, "INGW_MANAGER::ParsingParameter() - Parameter ID : %s\n", pszParamID);
			pUINT = (unsigned int *) pParam->szParamValue;
			nResult = (int)(*pUINT);
			sprintf(pszValue, "%d", nResult);
		        logprintf(DEBUG_LEVEL2, "INGW_MANAGER::ParsingParameter() - Parameter Type : %c\n", pParam->szParamType[0]);
        		logprintf(DEBUG_LEVEL2, "INGW_MANAGER::ParsingParameter() - Parameter Value : %s\n", pszValue);
			nSize = 3+1+4+pParam->nParamSize;
			break;
		case 'A':
		case 'V':
		        sprintf(pszParamID, "%.3s", pParam->szParamID);
        		logprintf(DEBUG_LEVEL2, "INGW_MANAGER::ParsingParameter() - Parameter ID : %s\n", pszParamID);
			sprintf(pszValue, "%.*s", pParam->nParamSize, pParam->szParamValue);
		        logprintf(DEBUG_LEVEL2, "INGW_MANAGER::ParsingParameter() - Parameter Type : %c\n", pParam->szParamType[0]);
        		logprintf(DEBUG_LEVEL2, "INGW_MANAGER::ParsingParameter() - Parameter Value : %s\n", pszValue);	
			nSize = 3+1+4+pParam->nParamSize;		
			break;
		default:
			break;
	}
	
	return(pBuf+nSize);
}


// sSVCCD     : 'PREPAY'
// LinkStatus : 1(Normal), 0(Down)
int INGW_MANAGER::UpdateTraffic(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus)
{
	char sSql[1024];
	int nLen;

	memset(sSql, 0x00, sizeof(sSql));
	sSql[0] = 1;
	nLen = 16;
	nLen += sprintf(sSql+nLen, "begin sp_dgm_traffic(%d, '%s', %d, %d, %d); end;", nASID, sSVCCD, nOUTCnt, nINCnt, !(nLinkStatus) );
	msendsig(nLen, SGM, SGM_ORCL_MSG_ID, (unsigned char*)sSql);

	return 0;
}


int INGW_MANAGER::UpdateTraffic5min(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus, int nSuccCnt, int nTimeout, int nError)
{
        char sSql[1024];
        int nLen;

        memset(sSql, 0x00, sizeof(sSql));
        sSql[0] = 1;
        nLen = 16;
    // ¿¿¿¿ ¿¿ in-¿¿(OutCnt), out-¿¿(InCnt) ¿¿¿....
//        nLen += sprintf(sSql+nLen, "begin sp_dgm_traffic5min(%d, '%s', %d, %d, %d, %d, %d, %d); end;", nASID, sSVCCD, nINCnt, nOUTCnt, !(nLinkStatus), nSuccCnt, nTimeout, nError);
        nLen += sprintf(sSql+nLen, "begin sp_dgm_traffic5min(%d, '%s', %d, %d, %d, %d, %d, %d); end;", nASID, sSVCCD, nOUTCnt, nINCnt, !(nLinkStatus), nSuccCnt, nTimeout, nError);
        msendsig(nLen, SGM, SGM_ORCL_MSG_ID, (unsigned char*)sSql);

        return 0;
}



// for TEST
int INGW_MANAGER::TestSend_Ingw_SVC_Req(void)
{
	int					nID, nParamSize = 0, nResult;
	char				szTemp[50];
	INGW_SVC_INFO_REQ	svc_req;

	int					nIndex = 0;
	SAM_HEAD 			recHEAD;
	char 	 			SendBuffer[2048];
	
	logprintf(DEBUG_LEVEL1, "INGW_MANAGER::TestSend_Ingw_SVC_Req() begin...\n");


	if (!m_bConnFlag || !m_bLogInFlag)
	{
/*		
		INGWLock();
		m_nErrorCnt++;
		INGWUnlock();
*/		
		return(-1);
	}

	memset(&svc_req, ' ', sizeof(INGW_SVC_INFO_REQ));

	// Set Parameter
	memcpy(svc_req.common_Param.szParamID, "MDN", strlen("MDN"));
	svc_req.common_Param.szParamType[0] = 'A';
	sprintf(svc_req.common_Param.szParamValue, "%s", "0112084546");
	svc_req.common_Param.nParamSize = strlen(svc_req.common_Param.szParamValue);
	nParamSize = 3 + 1 + 4 + svc_req.common_Param.nParamSize;

	memcpy(svc_req.common_Req.head.szMark, "INGW_REQ", strlen("INGW_REQ"));
	memcpy(svc_req.common_Req.head.szClientName, m_strClientName, strlen(m_strClientName));
	memcpy(svc_req.common_Req.head.szServiceName, "PPDBSVC_TEST", strlen("PPDBSVC_TEST"));

	memset(szTemp, 0, sizeof(szTemp));
	sprintf(szTemp, "%d", sizeof(INGW_COMMON_REQ)+nParamSize-64);
	memcpy(svc_req.common_Req.head.szLength, szTemp, strlen(szTemp));

	memcpy(svc_req.common_Req.head.szVersion, PROTOCOL_VERSION, strlen(PROTOCOL_VERSION));
	memcpy(svc_req.common_Req.head.szSessionID, m_szSessionID, sizeof(svc_req.common_Req.head.szSessionID));
	svc_req.common_Req.head.nOpCode = 0x00000004;
	svc_req.common_Req.head.nSvcOP = 0x00000001;
	nID = GetProtocolID();
	svc_req.common_Req.head.nProtoclID = nID;
	svc_req.common_Req.head.nTotParamCount = 1;
	svc_req.common_Req.head.nTotParamSize = nParamSize;


	// Send Heartbeat
	int	nSendSize;
	if ((nSendSize = send(m_sockfd, (char *)&svc_req, sizeof(INGW_COMMON_REQ)+nParamSize, 0)) <= 0)
	{
		logprintf(DEBUG_ERROR, "INGW_MANAGER::TestSend_Ingw_SVC_Req() send fail...(Packet ID=%d)\n", 
								nID);
/*
		INGWLock();
		m_nErrorCnt++;
		INGWUnlock();
*/
		return(-1);
	}
	logprintf(DEBUG_LEVEL2, "INGW_MANAGER::TestSend_Ingw_SVC_Req() size (send %d, head %d, tot %d)\n", nSendSize, sizeof(INGW_COMMON_REQ)+nParamSize-64, sizeof(INGW_COMMON_REQ)+nParamSize);
	logprintf(DEBUG_LEVEL2, "INGW_MANAGER::TestSend_Ingw_SVC_Req() send end...(Packet ID=%d)\n", nID);

	Add_Ingw_Message(nID, 0, 1, 2);

	INGWLock();
	m_nINGWOutCnt++;
	INGWUnlock();
	
	return(1);
}
