#include "plugind_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5


extern unsigned char	g_nSelfId;
void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, const char *fmt, ...);
extern void localSleep(int nSec, int nMSec);
extern char	g_strHost[32];

#ifdef SRP_MODE
extern char g_nHA_State;
#endif


#define NONE_SOCKET -1



void*    plugind_select_thread(void* arg)
{
	PLUGIND_MANAGER* ptrManager = (PLUGIND_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}


PLUGIND_MANAGER::PLUGIND_MANAGER()
{
	m_bConnFlag = false;
	m_nCounter = 1;
	
	memset(m_strServer, 0, sizeof(m_strServer));
	m_nPort = 0;
	memset(m_strHostName, 0, sizeof(m_strHostName));
	
	m_nEndPointer = 0;
	memset(m_szRecvMsgBuf, 0, sizeof(MAX_PLUGIND_RECV_BUFFER));
}


PLUGIND_MANAGER::~PLUGIND_MANAGER()
{
}


void PLUGIND_MANAGER::Init(char* pszServerAddr, int nPort, char *pszHostName)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::Init() begin...\n");

	strcpy(m_strServer, pszServerAddr);
	m_nPort = nPort;
	strcpy(m_strHostName, pszHostName);

	m_sockfd = NONE_SOCKET;
	if (g_nHA_State == HA_Active)
		InitSocket();

	pthread_create(&m_SelectThread, NULL, &plugind_select_thread, (void*)this);

	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::Init() end...\n");
}


int PLUGIND_MANAGER::InitSocket()
{
	int nSocket = NONE_SOCKET;
	ALARM_MSG rgAlarm;;

	logprintf(DEBUG_LEVEL3, "Connecting to PlugInD Server(%s:%d)...\n", m_strServer, m_nPort);
	nSocket = TCP_MakeClientEx(m_strServer, m_nPort, 3);
	if (nSocket<0)
	{
		logprintf(DEBUG_ERROR, "PlugInD Server - connect fail... (result=%d, err=%d)\n", nSocket, errno);
		
		//Send alarm - PlugInD disconnect
		memset(&rgAlarm, 0x00, sizeof(rgAlarm));
		rgAlarm.hdr.Len = sizeof(rgAlarm);
		rgAlarm.hdr.MsgID = MSG_ID_ALM;
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM;
		rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
		rgAlarm.hdr.Time = time(NULL);
		rgAlarm.hdr.To = MGM;
		rgAlarm.hdr.Type = MMC_TYPE_END;
		rgAlarm.location = DGM_A+g_nSelfId*16;
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM;
		rgAlarm.type = ALARM_ON;
		rgAlarm.alarmFlag = ALARM_ON;
		rgAlarm.extend[0] = 2;
		sprintf(rgAlarm.comment, "PlugInD connection : DOWN");
		logprintf(DEBUG_LEVEL2, "--------------- ALARM ON : DISCONNECTED \n");
		msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

		return -1;
	}
	else
	{
		//Event set
		logprintf(DEBUG_LEVEL3, "PlugInD Server successfully connected...(sockfd=%d)\n", nSocket);
		m_sockfd = nSocket;
		m_bConnFlag = true;
		
		//Send alarm - RINGO connected
		memset(&rgAlarm, 0x00, sizeof(rgAlarm));
		rgAlarm.hdr.Len = sizeof(rgAlarm);
		rgAlarm.hdr.MsgID = MSG_ID_ALM;
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM;
		rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
		rgAlarm.hdr.Time = time(NULL);
		rgAlarm.hdr.To = MGM;
		rgAlarm.hdr.Type = MMC_TYPE_END;
		rgAlarm.location = DGM_A+g_nSelfId*16;
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM;
		rgAlarm.type = ALARM_OFF;
		rgAlarm.alarmFlag = ALARM_OFF;
		rgAlarm.extend[0] = 0;
		sprintf(rgAlarm.comment, "PlugInD connection : UP");
		msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

		logprintf(DEBUG_LEVEL2, "--------------- ALARM OFF : CONNECTED \n");
	}
	logprintf(DEBUG_LEVEL3, "InitSocket end..\n");
	
	return 0;
}


int PLUGIND_MANAGER::CloseConnection()
{
	m_bConnFlag = false;
	close(m_sockfd);
	m_sockfd = NONE_SOCKET;
}


int PLUGIND_MANAGER::ResetConnection()
{
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::ResetConnection begin...\n");

	CloseConnection();
	
	m_sockfd = NONE_SOCKET;
	if (g_nHA_State == HA_Active)
		InitSocket();

	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::ResetConnection end... m_sockfd = %d\n", m_sockfd);
	
	return(0);
}


int PLUGIND_MANAGER::MakeSessionID(char *pszSessionID, SAM_HEAD *precHEAD)
{
	unsigned short	nBoard, nChannel;
	char	szTemp[20];
	
	nBoard = precHEAD->board;
	sprintf(szTemp, "%04x", nBoard);
	strcpy(pszSessionID, szTemp);	// 4자리 Board ID
	
	nChannel = precHEAD->channel;
	sprintf(szTemp, "%04x", nChannel);
	strcat(pszSessionID, szTemp);	// 4 자리 Channel ID (4+4)
	
	sprintf(szTemp, "%08x", precHEAD->callid);
	strcat(pszSessionID, szTemp);	// 8 자리 Call ID (4+4+8)
	
	sprintf(szTemp, "%016d", time(NULL));
	strcat(pszSessionID, szTemp);	// 16 자리 시간 (4+4+8+16)
	
	m_CountLock.lock();
	sprintf(szTemp, "%08d", m_nCounter++);
	strcat(pszSessionID, szTemp);	// 8 자리 Sequence (4+4+8+16+8)
	if (m_nCounter > 99999999)
		m_nCounter = 1;
	m_CountLock.unlock();
	
	return(0);
}


int PLUGIND_MANAGER::ParseSessionID(char *pszSessionID, short &nBoard, short &nChannel, unsigned int &nCallID)
{
	char	szTemp[30], *endptr;
	
	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, pszSessionID, sizeof(char)*4);
	nBoard = (short)strtol(szTemp, &endptr, 16);

	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, &pszSessionID[4], sizeof(char)*4);
	nChannel = (short)strtol(szTemp, &endptr, 16);

	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, &pszSessionID[8], sizeof(char)*8);
	nCallID = (unsigned int)strtol(szTemp, &endptr, 16);

	return(0);	
}


int PLUGIND_MANAGER::Select_Thread()
{
	int		ret;
	fd_set 	readfds; 
	struct 	timeval timeout;
	
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::Select_Thread started...\n");
	while(true)
	{
		if (g_nHA_State != HA_Active)
		{
			if (m_bConnFlag == true)	// Active->Standby 절체
			{
				CloseConnection();
				logprintf(DEBUG_LEVEL3, "PLUGIND_MANAGER::Select_Thread() Active->Standby, PlugInD disconnected...\n");
			}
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
		FD_SET(m_sockfd, &readfds);
		timeout.tv_sec = 1;
		timeout.tv_usec= 0;
		
		logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER select working...\n");
		ret = select(m_sockfd+1, &readfds, NULL, NULL, &timeout);
		switch(ret)
		{
		case -1:	// select error
			logprintf(DEBUG_LEVEL3, "PLUGIND_MANAGER select error(%d)...\n", errno);
			if (RecvMsg() <= 0)
				CloseConnection();
			break;
		case 0:		//time-out
			break;
		default:
			if (FD_ISSET(m_sockfd, &readfds))
			{
				// Receive
				if (RecvMsg() <= 0)
					CloseConnection();
			}
			break;
		}
	}
	
	return(0);
}


int PLUGIND_MANAGER::RecvMsg(void)
{
	int		nSize = 0;
	char	*pszEnd;
	char	szBuf[MAX_PLUGIND_MSG_BUFFER];
	
    nSize = recv(m_sockfd, m_szRecvMsgBuf+m_nEndPointer, MAX_PLUGIND_RECV_BUFFER-m_nEndPointer, 0);
	if (nSize <= 0)
	{
		logprintf(DEBUG_LEVEL3, "PLUGIND_MANAGER::RecvMsg error (%d)\n", nSize);
		return(nSize);
	}

	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::RecvMsg() %d bytes read\n", nSize);
	
	if (nSize == (MAX_PLUGIND_RECV_BUFFER - m_nEndPointer))
		logprintf(DEBUG_LEVEL3, "PLUGIND_MANAGER::RecvMsg() Message-Buffer Full\n");

	m_nEndPointer = m_nEndPointer + nSize;


    pszEnd = (char *)memchr(m_szRecvMsgBuf, '\n', m_nEndPointer);
    if (pszEnd == NULL)
    {
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::RecvMsg() End of Message == NULL\n");
		return(nSize);
    }

    *pszEnd = 0;
    strcpy(szBuf, m_szRecvMsgBuf);
    strcat(szBuf, "\n");
    
    m_nEndPointer = m_nEndPointer - strlen(szBuf);
    memmove(m_szRecvMsgBuf, pszEnd+1, m_nEndPointer);

	CMdParser *pmdParser;
	pmdParser = new CMdParser(szBuf);
	
	if (pmdParser->decode() < 0)
	{
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::RecvMsg() PlugInD-Message decoding error\n");
		delete pmdParser;
		return(nSize);
	}
	if (pmdParser->isDecoded)
	{
		if (pmdParser->protocol == "plugin")
		{
			if (pmdParser->opcode == "infoResp")
			{
				// LBS 응답 처리
				ProcInfoResp(pmdParser);
			}
			else
				logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::RecvMsg() PlugInD-Message Unknown opCode (%s)\n", pmdParser->opcode.c_str());
		}
		else
			logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::RecvMsg() PlugInD-Message Unknown Protocol (%s)\n", pmdParser->protocol.c_str());
	}
	else
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::RecvMsg() PlugInD-Message Data not decoded\n");

	delete pmdParser;
			
	return(nSize);
}


int PLUGIND_MANAGER::SendLBSReq(SAM_HEAD *precHEAD, char *pszSubNum, char *pszReqNum)
{
	time_t 	tmTime;
	struct tm* pTm;
	char	szBuf[MAX_PLUGIND_MSG_BUFFER];
	char	szEndTime[16], szStartTime[16];
	char	szSessionID[50];
	
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendLBSReq() begin...\n");

	if (!m_bConnFlag)
	{
		logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendLBSReq() exit because PLUGIND_MANAGER not ready...\n");
		return(-1);
	}

	// Set StartTime, EndTime
	time(&tmTime);
	pTm = localtime(&tmTime);
	sprintf(szStartTime, "%04d%02d%02d%02d%02d%02d", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
	strcpy(szEndTime, szStartTime);
	
	// Set SessionID	
	memset(szSessionID, 0, sizeof(szSessionID));
	MakeSessionID(szSessionID, precHEAD);
	
	// Send infoReq-Message
	memset(szBuf, 0, sizeof(MAX_PLUGIND_MSG_BUFFER));
	sprintf(szBuf, FMT_infoReq_MSG, m_strHostName, pszSubNum, pszReqNum, szEndTime, szSessionID, szStartTime); 	
	if (send(m_sockfd, szBuf, strlen(szBuf), 0) <= 0)
	{
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::SendLBSReq() send fail...(board=%d, channel=%d, calledPartyNo=%s, callingPartyNo=%s)\n",
								precHEAD->board, 
								precHEAD->channel, 
								pszSubNum, 
								pszReqNum);
		return(-1);
	}

	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::SendLBSReq() end...(board=%d, channel=%d, calledPartyNo=%s, callingPartyNo=%s, SessionID=%s)\n", 
							precHEAD->board, 
							precHEAD->channel, 
							pszSubNum, 
							pszReqNum, 
							szSessionID);

	return(0);
}


int PLUGIND_MANAGER::ProcInfoResp(CMdParser *pPar)
{
	int		 nIndex;
	SAM_HEAD recHEAD;
	char 	 SendBuffer[2048];
	short	nBoard, nChannel;
	unsigned int nCallID;
	int		nResult;
	char	szSessionID[50], szReturnData[100];

	sprintf(szSessionID, "%s", pPar->getValue("sessionId").c_str());
	ParseSessionID(szSessionID, nBoard, nChannel, nCallID);
	recHEAD.board = nBoard;
	recHEAD.channel = nChannel;
	recHEAD.id = EVENT_EXT_CALL;
	recHEAD.reserved = 0;
	recHEAD.callid = nCallID;
	memset(SendBuffer, 0, sizeof(SendBuffer));
	memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);
		
	nResult = atoi(pPar->getValue("result").c_str());
	if (nResult != 0)
	{
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcInfoResp() end...(board=%d, channel=%d, SessionID=%s, Result=%d)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								szSessionID,
								nResult);
		return(0);
	}
	
	memset(szReturnData, 0, sizeof(szReturnData));
	strcat(szReturnData, pPar->getValue("returnData1").c_str());
	strcat(szReturnData, pPar->getValue("returnData2").c_str());

	nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
	nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.dongcode", PARAM_STX, szReturnData, PARAM_ETX);
	msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);

	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcInfoResp() end...(board=%d, channel=%d, SessionID=%s, DongCode=%s)\n", 
							recHEAD.board, 
							recHEAD.channel, 
							szSessionID,
							szReturnData);
	
	return(0);
}

