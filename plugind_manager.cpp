#include "DGM_main.h"
#include "plugind_manager.h"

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


#ifdef SRP_MODE
extern char g_nHA_State;
#endif

extern unsigned char	g_nASId;


#define NONE_SOCKET -1



void*    plugind_select_thread(void* arg)
{
	PLUGIND_MANAGER* ptrManager = (PLUGIND_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}


void*	plugind_dbif_thread(void *arg)
{
	PLUGIND_MANAGER* ptrManager = (PLUGIND_MANAGER*)arg;
	ptrManager->DBIf_Thread();
	return 0;  
}


void*	plugind_heartbeat_thread(void *arg)
{
	PLUGIND_MANAGER* ptrManager = (PLUGIND_MANAGER*)arg;
	ptrManager->HeartBeat_Thread();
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
	
	m_bAlarmFlag = false;

	m_bLBSAlarmFlag = false;
	m_nLBSMsgGap = 0;

	// 2011.08.24. CHIWOO  IN/OUT Traffic을 계산하기위한 누적치
	m_nLBSInCnt = m_nLBSOutCnt = 0;

	pthread_mutex_init(&m_pLBSMutex, NULL);
	
	nHBCount = 0;
	pthread_mutex_init(&m_pHBMutex, NULL);
	
	m_nPlugInDASID = 0;
	m_nPlugInType = 1899;

	m_nPlugInd_AliveTimer = 0;
	m_nPlugInd_AliveLimit = 0;
	m_nPlugInd_LBS_Gap = 0;		// LBS 요청 후 응답 미수신 시 알람 임계값
}


PLUGIND_MANAGER::~PLUGIND_MANAGER()
{
        if (m_bAlarmFlag)
		ReleaseConnectAlarm();

	if (m_bLBSAlarmFlag)
		ReleaseLBSAlarm();// 장애 해제

	CloseConnection();
	
	pthread_mutex_destroy(&m_pLBSMutex);
	pthread_mutex_destroy(&m_pHBMutex);
}


int	PLUGIND_MANAGER::ReleaseError(void)
{
//logprintf(DEBUG_LEVEL1, "@@@@@@@@@@@@@@--------------- ReleaseError 1 \n");
        if (m_bAlarmFlag)
                ReleaseConnectAlarm();

//logprintf(DEBUG_LEVEL1, "@@@@@@@@@@@@@@--------------- ReleaseError 2 \n");
        if (m_bLBSAlarmFlag)
                ReleaseLBSAlarm();// 장애 해제

//logprintf(DEBUG_LEVEL1, "@@@@@@@@@@@@@@--------------- ReleaseError 3 \n");
	return(0);
}


int	PLUGIND_MANAGER::RegisterConnectAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD disconnect
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)	// DGM-A Side
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_A;
	else			// DGM-B Side
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)	
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM_A;
	else
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM_B;
	rgAlarm.type = ALARM_ON;
	rgAlarm.alarmFlag = ALARM_ON;
	rgAlarm.extend[0] = 2;
	sprintf(rgAlarm.comment, "PlugInD connection : DOWN");
	logprintf(DEBUG_LEVEL2, "--------------- ALARM ON : DISCONNECTED \n");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

	m_bAlarmFlag = true;

	FILE	*fp;
	char	szErrFile[128];
	sprintf(szErrFile, "/home/mcpas/cfg/plugind.err");
	fp = fopen(szErrFile, "w");
	if (fp!=NULL)
	{
		fprintf(fp, "plugind-disconnect");
		fclose(fp);
	}

	return(0);
}	


int	PLUGIND_MANAGER::ReleaseConnectAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD connected
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_A;
	else
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM_A;
	else
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM_B;
	rgAlarm.type = ALARM_OFF;
	rgAlarm.alarmFlag = ALARM_OFF;
	rgAlarm.extend[0] = 0;
	sprintf(rgAlarm.comment, "PlugInD connection : UP");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

	m_bAlarmFlag = false;

	logprintf(DEBUG_LEVEL2, "--------------- ALARM OFF : CONNECTED \n");

        FILE    *fp;
        char    szErrFile[128], szCommand[128];
        sprintf(szErrFile, "/home/mcpas/cfg/plugind.err");
        fp = fopen(szErrFile, "r");
        if (fp!=NULL)
        {
                fclose(fp);
		sprintf(szCommand, "/bin/rm /home/mcpas/cfg/plugind.err");
		system(szCommand);
        }
	
	return(0);
}	


int	PLUGIND_MANAGER::RegisterLBSAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD disconnect
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.hdr.CmdNo = PLUGIND_LBS_NOT_RECEV_A;
	else
		rgAlarm.hdr.CmdNo = PLUGIND_LBS_NOT_RECEV_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.alarmId = PLUGIND_LBS_NOT_RECEV_A;
	else
		rgAlarm.alarmId = PLUGIND_LBS_NOT_RECEV_B;
	rgAlarm.type = ALARM_ON;
	rgAlarm.alarmFlag = ALARM_ON;
	rgAlarm.extend[0] = 2;
	sprintf(rgAlarm.comment, "PlugInD LBS-Response Not Received");
	logprintf(DEBUG_LEVEL2, "--------------- ALARM ON : LBS Response Not Received \n");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

	m_bLBSAlarmFlag = true;

        FILE    *fp;
        char    szErrFile[128];
        sprintf(szErrFile, "/home/mcpas/cfg/plugind_recv.err");
        fp = fopen(szErrFile, "w");
        if (fp!=NULL)
        {
                fprintf(fp, "plugind-received error");
                fclose(fp);
        }

	return(0);
}	


int	PLUGIND_MANAGER::ReleaseLBSAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD connected
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.hdr.CmdNo = PLUGIND_LBS_NOT_RECEV_A;
	else
		rgAlarm.hdr.CmdNo = PLUGIND_LBS_NOT_RECEV_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.alarmId = PLUGIND_LBS_NOT_RECEV_A;
	else
		rgAlarm.alarmId = PLUGIND_LBS_NOT_RECEV_B;
	rgAlarm.type = ALARM_OFF;
	rgAlarm.alarmFlag = ALARM_OFF;
	rgAlarm.extend[0] = 0;
	sprintf(rgAlarm.comment, "PlugInD LBS-Response Received");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

	m_bLBSAlarmFlag = false;

	logprintf(DEBUG_LEVEL2, "--------------- ALARM OFF : LBS Response Received \n");

        FILE    *fp;
        char    szErrFile[128], szCommand[128];
        sprintf(szErrFile, "/home/mcpas/cfg/plugind_recv.err");
        fp = fopen(szErrFile, "r");
        if (fp!=NULL)
        {
                fclose(fp);
                sprintf(szCommand, "/bin/rm /home/mcpas/cfg/plugind_recv.err");
                system(szCommand);
        }

	return(0);
}	


void PLUGIND_MANAGER::Init(char* pszServerAddr, int nPort, char *pszHostName, int nASID, int nINDRType, int nTimer, int nLimit, int nGap)
{
	//Initialization
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::Init() begin...\n");

	// 20130131 dgm 비정상 종료 시 장애 해제가 안됨...
        FILE    *fp;
        char    szErrFile[128], szCommand[128];
        sprintf(szErrFile, "/home/mcpas/cfg/plugind.err");
        fp = fopen(szErrFile, "r");
        if (fp!=NULL)
        {
                fclose(fp);
		ReleaseConnectAlarm();
        }
        sprintf(szErrFile, "/home/mcpas/cfg/plugind_recv.err");
        fp = fopen(szErrFile, "r");
        if (fp!=NULL)
        {
                fclose(fp);
		ReleaseLBSAlarm();
        }


	strcpy(m_strServer, pszServerAddr);
	m_nPort = nPort;
	strcpy(m_strHostName, pszHostName);
	m_nPlugInDASID = nASID;
	m_nPlugInType = nINDRType;

	m_nPlugInd_AliveTimer = nTimer;
	m_nPlugInd_AliveLimit = nLimit;
	m_nPlugInd_LBS_Gap = nGap;		// LBS 요청 후 응답 미수신 시 알람 임계값
	
	
	m_sockfd = NONE_SOCKET;
	if (g_nHA_State == HA_Active)
		InitSocket();


	pthread_create(&m_SelectThread, NULL, &plugind_select_thread, (void*)this);
	pthread_create(&m_DBIfThread, NULL, &plugind_dbif_thread, (void*)this);
	pthread_create(&m_KeepAliveThread, NULL, &plugind_heartbeat_thread, (void*)this);
	
	
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::Init() end...\n");
}


int PLUGIND_MANAGER::InitSocket()
{
	int nSocket = NONE_SOCKET;
	ALARM_MSG rgAlarm;

	logprintf(DEBUG_LEVEL3, "Connecting to PlugInD Server(%s:%d)...\n", m_strServer, m_nPort);
	nSocket = TCP_MakeClientEx(m_strServer, m_nPort, 3);
	if (nSocket<0)
	{
		logprintf(DEBUG_ERROR, "PlugInD Server - connect fail... (result=%d, err=%d)\n", nSocket, errno);

		if (!m_bAlarmFlag)
			RegisterConnectAlarm();
			
		return -1;
	}
	else
	{
		//Event set
		logprintf(DEBUG_LEVEL3, "PlugInD Server successfully connected...(sockfd=%d)\n", nSocket);
		m_sockfd = nSocket;
		m_bConnFlag = true;

		if (m_bAlarmFlag)
			ReleaseConnectAlarm();
				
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


	LBSLock();
	m_nLBSInCnt = m_nLBSOutCnt = 0;

	m_nLBSMsgGap = 0;	// 재접속 시 LBS 송수신 초기화
	LBSUnlock();
	
	
	return(0);
}


int PLUGIND_MANAGER::MakeSessionID(char *pszSessionID, int &nSeq, SAM_HEAD *precHEAD)
{
	unsigned short	nBoard, nChannel;
	char	szTemp[20];
	
	sprintf(pszSessionID, "1");		// SessionID 첫 자리는 1로 시작한다.

	// 20121218 Plugind 에서 구분할 수 있는 AS ID
	sprintf(szTemp, "%02d", m_nPlugInDASID);
	strcat(pszSessionID, szTemp); 	// 2자리 AS_ID(PINT_ID)
	
	nBoard = precHEAD->board;
	sprintf(szTemp, "%04x", nBoard);
	strcat(pszSessionID, szTemp);	// 4자리 Board ID
	
	nChannel = precHEAD->channel;
	sprintf(szTemp, "%04x", nChannel);
	strcat(pszSessionID, szTemp);	// 4 자리 Channel ID (4+4)
	
	sprintf(szTemp, "%08x", precHEAD->callid);
	strcat(pszSessionID, szTemp);	// 8 자리 Call ID (4+4+8)
	
	sprintf(szTemp, "%016d", time(NULL));
	strcat(pszSessionID, szTemp);	// 16 자리 시간 (4+4+8+16)
	
	m_CountLock.lock();
	sprintf(szTemp, "%02d", m_nCounter%100);
	nSeq = atoi(szTemp);
	strcat(pszSessionID, szTemp);	// 2 자리 (추후 발신번호+SEQ에서 사용할 SEQ)
	sprintf(szTemp, "%03d", m_nCounter++);
	strcat(pszSessionID, szTemp);	// 3 자리 Sequence (1+2+4+4+8+16+2+3)
	if (m_nCounter > 999)
		m_nCounter = 1;
	m_CountLock.unlock();
	
	return(0);
}


int PLUGIND_MANAGER::MakeSessionID(char *pszSessionID)
{
	char	szTemp[20];
	
	sprintf(pszSessionID, "1");		// SessionID 첫 자리는 1로 시작한다.

	// 20121218 Plugind 에서 구분할 수 있는 AS ID
	sprintf(szTemp, "%02d", m_nPlugInDASID);
	strcat(pszSessionID, szTemp); 	// 2자리 AS_ID(PINT_ID)
	
	sprintf(szTemp, "%04x", 9999);
	strcat(pszSessionID, szTemp);	// 4자리 Board ID
	
	sprintf(szTemp, "%04x", 9999);
	strcat(pszSessionID, szTemp);	// 4 자리 Channel ID (4+4)
	
	sprintf(szTemp, "%08x", 0);
	strcat(pszSessionID, szTemp);	// 8 자리 Call ID (4+4+8)
	
	sprintf(szTemp, "%016d", time(NULL));
	strcat(pszSessionID, szTemp);	// 16 자리 시간 (4+4+8+16)
	
	m_CountLock.lock();
	sprintf(szTemp, "%02d", m_nCounter%100);
	strcat(pszSessionID, szTemp);	// 2 자리 (추후 발신번호+SEQ에서 사용할 SEQ)
	sprintf(szTemp, "%03d", m_nCounter++);
	strcat(pszSessionID, szTemp);	// 3 자리 Sequence (1+2+4+4+8+16+2+3)
	if (m_nCounter > 999)
		m_nCounter = 1;
	m_CountLock.unlock();
	
	return(0);
}


int PLUGIND_MANAGER::ParseSessionID(char *pszSessionID, short &nBoard, short &nChannel, unsigned int &nCallID, char *pszTime, int &nSeq, int &nAS_Pint_ID)
{
	char	szTemp[30], *endptr;

	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, &pszSessionID[1], sizeof(char)*2);
	nAS_Pint_ID = atoi(szTemp);
	
	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, &pszSessionID[3], sizeof(char)*4);
	nBoard = (short)strtol(szTemp, &endptr, 16);
	
	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, &pszSessionID[7], sizeof(char)*4);
	nChannel = (short)strtol(szTemp, &endptr, 16);
	
	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, &pszSessionID[11], sizeof(char)*8);
	nCallID = (unsigned int)strtol(szTemp, &endptr, 16);
	
	memcpy(pszTime, &pszSessionID[19], sizeof(char)*16);
	
	memset(szTemp, 0, sizeof(szTemp));
	memcpy(szTemp, &pszSessionID[35], sizeof(char)*2);
	nSeq = atoi(szTemp);

	return(0);	
}


int PLUGIND_MANAGER::Select_Thread()
{
	int		ret;
	fd_set 	readfds, expfds; 
	struct 	timeval timeout;
	ALARM_MSG rgAlarm;
	time_t tLastTime;

	tLastTime = 0;
	
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::Select_Thread started...\n");
	while(true)
	{
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::Select_Thread ha status... [%d]\n", g_nHA_State);
		if (g_nHA_State != HA_Active)
		{
			if (m_bConnFlag == true)	// Active->Standby 절체
			{
				CloseConnection();
				logprintf(DEBUG_LEVEL3, "PLUGIND_MANAGER::Select_Thread() Active->Standby, PlugInD disconnected...\n");
			}
			
			if (m_bAlarmFlag)	// PlugInD 장애가 있다면 일단 해제...
			{
				ReleaseConnectAlarm();			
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
		FD_ZERO(&expfds);
		FD_SET(m_sockfd, &readfds);
		FD_SET(m_sockfd, &expfds);
		timeout.tv_sec = 1;
		timeout.tv_usec= 0;
		
		logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER select working...\n");
		ret = select(m_sockfd+1, &readfds, NULL, &expfds, &timeout);
		if (ret == 0)
			continue;
			
		if (ret < 0)
		{
			// select error
			logprintf(DEBUG_LEVEL3, "PLUGIND_MANAGER select error(%d)...\n", errno);
//			if (RecvMsg() <= 0)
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
			logprintf(DEBUG_LEVEL3, "PLUGIND_MANAGER select error(exception)...\n");
			CloseConnection();
		}
	}
	
	return(0);
}


int PLUGIND_MANAGER::DBIf_Thread()
{
	int		nInCnt, nOutCnt;
	int 		TotalinCnt = 0, TotaloutCnt = 0; //5분 통계 변수
	
	while(true)
	{
		if (g_nHA_State == HA_Active)
		{
			// 2011.08.24. CHIWOO  Traffic  정보 Update
			if( time(NULL)%5 == 0 ) 
			{
				LBSLock();
				nInCnt = m_nLBSInCnt;
				nOutCnt = m_nLBSOutCnt;
				TotalinCnt = TotalinCnt + nInCnt;
				TotaloutCnt = TotaloutCnt + nOutCnt;
				m_nLBSInCnt = m_nLBSOutCnt = 0;
				if(time(NULL)%300 == 0)
				{
					UpdateTraffic5min(g_nASId, "LBS", TotaloutCnt, TotalinCnt, m_bConnFlag?1:0);
					TotalinCnt = TotaloutCnt = 0;
				}
				LBSUnlock();
				UpdateTraffic(g_nASId, "LBS", nOutCnt/MAX_TPS_TIME, nInCnt/MAX_TPS_TIME, m_bConnFlag?1:0);
			}
		}
		sleep(1);
	}
	
	return(0);
}


int PLUGIND_MANAGER::HeartBeat_Thread()
{
	int		nSvcKey;
	char	szBuf[MAX_PLUGIND_MSG_BUFFER], szSessionID[50];
	bool	bHeartBeatFlag;
	int		nCnt=0;

	bHeartBeatFlag = false;
	while(true)
	{
		if (g_nHA_State == HA_Active)
		{
			if (m_nPlugInd_LBS_Gap > 0)	// LBS 요청 및 응답 시 미수신 체크 여부			
			{
				LBSLock();
				if ( m_nLBSMsgGap > 0 && m_nLBSMsgGap >= m_nPlugInd_LBS_Gap)
				{
					if (!m_bLBSAlarmFlag)
						RegisterLBSAlarm();// 장애 발생
				}
				else
				{
					if (m_bLBSAlarmFlag)
					{
						usleep(400000); // 20130923 OAMS에서 장애 해제가 안되어 delay 추가
						ReleaseLBSAlarm();// 장애 해제
					}
				}
				LBSUnlock();
			}			
			
			if (m_nPlugInd_AliveLimit > 0)
			{
				HBLock();
				if (nHBCount >= m_nPlugInd_AliveLimit)
				{
					nHBCount = 0;
				
					if (!m_bAlarmFlag)
						RegisterConnectAlarm();

					//Re-Connect
					m_bConnFlag = false;
					
					HBUnlock();
					sleep(1);
					continue;
				}
				HBUnlock();
			}
		
			// m_nPlugInd_AliveTimer 주기로 전송	
			if( m_nPlugInd_AliveTimer && time(NULL)%m_nPlugInd_AliveTimer == 0 && m_bConnFlag == true)
			{
				if (bHeartBeatFlag == true)
				{
					usleep(100000);
					continue;
				}

				// HeartBeat 메시지 생성...
				if (m_nPlugInType == 1588)
					nSvcKey = serviceKey_1588;
				else
					nSvcKey = serviceKey_1899;

				// Set SessionID	
				memset(szSessionID, 0, sizeof(szSessionID));
				MakeSessionID(szSessionID);
	
				memset(szBuf, 0, sizeof(MAX_PLUGIND_MSG_BUFFER));
				sprintf(szBuf, FMT_howareyou_MSG, m_strHostName, nSvcKey, szSessionID); 	

				// HeartBeat 메시지 전송...
				if (send(m_sockfd, szBuf, strlen(szBuf), 0) <= 0)
				{
					logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::HeartBeat_Thread() HeartBeat send fail...\n");
				}
				HBLock();
				nHBCount++;
				logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::HeartBeat_Thread() HeartBeat-Info...(SessionID=%s, HBCount=%d)\n", 
							szSessionID, 
							nHBCount); 
				HBUnlock();
	
				bHeartBeatFlag = true;
			}
			else
				bHeartBeatFlag = false;
		}
		else
		{
			HBLock();
			nHBCount = 0;
			HBUnlock();

			// Active->Standby 전환 후 기존 장애 해제...
			if (m_bLBSAlarmFlag)
			{
				usleep(400000);	// 20130923 OAMS에서 장애 해제가 안되어 delay 추가
				ReleaseLBSAlarm();// 장애 해제
			}
		}

		usleep(100000);
//		sleep(1);
		
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		// 임시... LBS 응답 미수신 장애를 위해...
		// for Test
/*	
		nCnt++;
		if (nCnt >= 50)
{
		if (m_bConnFlag)
		{
			ForLBSTest();
			ForLBSTest();
			ForLBSTest();
			ForLBSTest();
			ForLBSTest();
			ForLBSTest();
			ForLBSTest();
			ForLBSTest();
			ForLBSTest();
			ForLBSTest();
		}
		nCnt = 0;
}
*/
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
		/////////////////////////////////////////////////
	}
	
	return(0);
}


int PLUGIND_MANAGER::RecvMsg(void)
{
	int		nSize = 0, nMsgCnt = 0;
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


	// 20130923 m_szRecvMsgBuf 버퍼에서 '\n' 이 없을때 까지 메시지 처리하도록 보완
/*
    pszEnd = (char *)memchr(m_szRecvMsgBuf, '\n', m_nEndPointer);
    if (pszEnd == NULL)
    {
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::RecvMsg() End of Message == NULL\n");
		return(nSize);
    }
*/
	nSize = 0;
	while((pszEnd = (char *)memchr(m_szRecvMsgBuf, '\n', m_nEndPointer)) != NULL)
	{
		nMsgCnt++;

	    *pszEnd = 0;
	    memset(szBuf, 0, sizeof(szBuf));
    	strcpy(szBuf, m_szRecvMsgBuf);
	    strcat(szBuf, "\n");
    
	    m_nEndPointer = m_nEndPointer - strlen(szBuf);
    	memmove(m_szRecvMsgBuf, pszEnd+1, m_nEndPointer);

		nSize += strlen(szBuf);
		
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::RecvMsg() msg[%s]\n", szBuf);
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////

		CMdParser *pmdParser;
		pmdParser = new CMdParser(szBuf);
	
		if (pmdParser->decode() < 0)
		{
			logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::RecvMsg() PlugInD-Message decoding error\n");
			delete pmdParser;
//			return(nSize);
			continue;
		}

		if (pmdParser->isDecoded)
		{
			if (pmdParser->protocol == "plugin")
			{
				if (pmdParser->opcode == "infoResp")
				{
					// LBS, CallCenter 착신요청 응답 처리
					ProcInfoResp(pmdParser);
				}
				else if (pmdParser->opcode == "connectReq")
				{
					// CallCenter 2차 상담원으로 호 전환 요청
					ProcConnectReq(pmdParser);
				}
				else if (pmdParser->opcode == "iamok")
				{
					HBLock();
/*
					nHBCount--;
					if (nHBCount < 0)
						nHBCount = 0;
*/
					nHBCount = 0;
					logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::RecvMsg() HeartBeat recv...(SessionID=%s, HBCount=%d)\n", 
							pmdParser->getValue("sessionId").c_str(), 
							nHBCount); 
					HBUnlock();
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
	}
	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::RecvMsg() %d bytes process, Message Cnt : %d\n", nSize, nMsgCnt);
	
	return(nSize);
}


int PLUGIND_MANAGER::ProcInfoResp(CMdParser *pPar)
{
	int		 nIndex;
	SAM_HEAD recHEAD;
	char 	 SendBuffer[2048];
	short	nBoard, nChannel;
	unsigned int nCallID;
	int		nResult, nSeq, nSvcKey, nAS_Pint_ID;
	char	szSessionID[50], szReturnData[100], szTime[50], szServiceKey[32], szTemp[10];

	memset(szTime, 0, sizeof(szTime));
	sprintf(szSessionID, "%s", pPar->getValue("sessionId").c_str());

	// 20121218 SessionID 가 40자리가 아니면 AS의 Message가 아님...
	if (strlen(szSessionID) != 40)
	{
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::ProcInfoResp() Unknown Session ID [%s](%d)\n", szSessionID, strlen(szSessionID));
		return(0);
	}

	ParseSessionID(szSessionID, nBoard, nChannel, nCallID, szTime, nSeq, nAS_Pint_ID);

	// 20121218 AS Pint ID가 다른 경우 메시지 무시
	if (nAS_Pint_ID != m_nPlugInDASID)
	{
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::ProcInfoResp() AS ID = %d, Unknown AS ID [%d]\n", m_nPlugInDASID, nAS_Pint_ID);
		return(0);
	}
	
	if ((time(NULL) - atoi(szTime)) > MAX_MSG_TIMEOUT)
	{
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::ProcInfoResp() (board=%d, channel=%d, SessionID=%s) Message Timeout, Message Ignored\n",
							   nBoard, nChannel, szSessionID);
		
		nSvcKey = atoi(pPar->getValue("serviceKey").c_str());
		switch(nSvcKey)
		{
		case 11:
		case 18:
	        LBSLock();
    	    // 2011.08.24. CHIWOO  수신량 산정을 위한 누적
        	m_nLBSInCnt++;

	        m_nLBSMsgGap--;
    	    if (m_nLBSMsgGap < 0)
        	    m_nLBSMsgGap = 0;

	        if (m_bLBSAlarmFlag)
    	        m_nLBSMsgGap = 0;   // 응답 미수신 장애 후 LBS 응답 시 장애 해제...

        	LBSUnlock();
			break;	
		}
		return(0); 
	}

	nSvcKey = atoi(pPar->getValue("serviceKey").c_str());

	recHEAD.board = nBoard;
	recHEAD.channel = nChannel;
	recHEAD.id = EVENT_EXT_CALL;
	recHEAD.reserved = 0;
	recHEAD.callid = nCallID;
	memset(SendBuffer, 0, sizeof(SendBuffer));
	memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);

	switch(nSvcKey)
	{
	case 11:		// 1588 LBS response
	case 18:		// LBS response
		LBSLock();
		// 2011.08.24. CHIWOO  수신량 산정을 위한 누적
		m_nLBSInCnt++;

		m_nLBSMsgGap--;
		if (m_nLBSMsgGap < 0)
			m_nLBSMsgGap = 0;
			
		if (m_bLBSAlarmFlag)
			m_nLBSMsgGap = 0;	// 응답 미수신 장애 후 LBS 응답 시 장애 해제...
			
		LBSUnlock();
		
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		// for Test
/*
		if(szSessionID[0] == '9')
			return(0);
*/
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
		/////////////////////////////////////////////////////
			
		nResult = atoi(pPar->getValue("result").c_str());
		if (nResult != 0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcInfoResp()-LBS_Response end...(board=%d, channel=%d, SessionID=%s, Result=%d)\n", 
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
	
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcInfoResp()-LBS_Response end...(board=%d, channel=%d, SessionID=%s, DongCode=%s)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								szSessionID,
								szReturnData);
		break;
	
	case 318:	// 20121212 건강보험공단	
	case 618:	// CallCenter 착신번호 응답
		nResult = atoi(pPar->getValue("result").c_str());
		if (nResult != 20)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcInfoResp()-CallCenter_Response end...(board=%d, channel=%d, SessionID=%s, Result=%d)\n", 
									recHEAD.board, 
									recHEAD.channel, 
									szSessionID,
									nResult);
			return(0);
		}
		
		memset(szReturnData, 0, sizeof(szReturnData));
		strcat(szReturnData, pPar->getValue("returnData1").c_str());
	
		memset(szServiceKey, 0, sizeof(szServiceKey));
		strcat(szServiceKey, pPar->getValue("serviceKey").c_str());
		
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.session_id", PARAM_STX, szSessionID, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.to_no", PARAM_STX, szReturnData, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.servicekey", PARAM_STX, szServiceKey, PARAM_ETX);
		sprintf(szTemp, "%02d", nSeq);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.seq", PARAM_STX, szTemp, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcInfoResp()-CallCenter_Response end...(board=%d, channel=%d, SessionID=%s, Result=%d, To_no=%s)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								szSessionID,
								nResult,
								szReturnData);
		break;
		
	default:
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcInfoResp() Unknown extInt = %d, infoResp message ignored...!!!\n", nSvcKey);
		break;
	}
		
	return(0);
}


int PLUGIND_MANAGER::ProcConnectReq(CMdParser *pPar)
{
	int		 nIndex;
	SAM_HEAD recHEAD;
	char 	 SendBuffer[2048];
	short	nBoard, nChannel;
	unsigned int nCallID;
	int		nServiceKey, nSeq, nCmdType, nExtInt, nAS_Pint_ID;
	char	szSessionID[50], szCalledParty[100], szTime[50], szTemp[10];

	memset(szTime, 0, sizeof(szTime));
	sprintf(szSessionID, "%s", pPar->getValue("sessionId").c_str());

        // 20121218 SessionID 가 40자리가 아니면 AS의 Message가 아님...
        if (strlen(szSessionID) != 40)
        {
                logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::ProcConnectReq() Unknown Session ID [%s](%d)\n", szSessionID, strlen(szSessionID));
                return(0);
        }

	ParseSessionID(szSessionID, nBoard, nChannel, nCallID, szTime, nSeq, nAS_Pint_ID);

        // 20121218 AS Pint ID가 다른 경우 메시지 무시
        if (nAS_Pint_ID != m_nPlugInDASID)
        {
                logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::ProcConnectReq() AS ID = %d, Unknown AS ID [%d]\n", m_nPlugInDASID, nAS_Pint_ID);
                return(0);
        }

	nServiceKey = atoi(pPar->getValue("serviceKey").c_str());
	sprintf(szCalledParty, "%s", pPar->getValue("calledPartyNumber").c_str());
	nCmdType = atoi(pPar->getValue("option2").c_str());
//	nExtInt = atoi(pPar->getValue("extInt").c_str());
	nExtInt = nCmdType;	// connectReq의 option2값을 connectResp의 extInt에 보내기 위해...

	recHEAD.board = nBoard;
	recHEAD.channel = nChannel;
	recHEAD.id = 0x0300;
	recHEAD.reserved = 0;
	recHEAD.callid = nCallID;
	memset(SendBuffer, 0, sizeof(SendBuffer));
	memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);


	switch(nCmdType)
	{
	case 7:		// Re-라우팅 요청
	case 8:		// Re-라우팅, 컨설팅, 컨퍼런스, IVR 요청 취소
	case 11:
	case 9:		// 컨설팅 요청
	case 10:	// 컨설팅 해제
	case 6:		// 컨퍼런스 요청
	case 13:	// IVR 요청
	// 20121220 컨설팅 회수(B-C) 통화 중 C를 끊는 경우
	case 23:	// 컨설팅 회수
			
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Connect_Request", PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "event_code", PARAM_STX, 13059, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "session_id", PARAM_STX, szSessionID, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to_no2", PARAM_STX, szCalledParty, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "servicekey", PARAM_STX, nServiceKey, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "option2", PARAM_STX, nCmdType, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "extInt", PARAM_STX, nExtInt, PARAM_ETX);
		sprintf(szTemp, "%02d", nSeq);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "seq", PARAM_STX, szTemp, PARAM_ETX);
		
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcConnectReq()-Connect Request...(board=%d, channel=%d, SessionID=%s, to_no=%s, option2=%d, extInt=%d, seq=%d)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								szSessionID,
								szCalledParty,
								nCmdType,
								nExtInt,
								nSeq);
		break;
		
	default:
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcConnectReq() Unknown option2 = %d, connectReq message ignored...!!!\n", nCmdType);
		break;
	}
		
	return(0);
}


/*
int PLUGIND_MANAGER::ProcConnectReq(CMdParser *pPar)
{
	int		 nIndex;
	SAM_HEAD recHEAD;
	char 	 SendBuffer[2048];
	short	nBoard, nChannel;
	unsigned int nCallID;
	int		nServiceKey, nSeq, nCmdType;
	char	szSessionID[50], szCalledParty[100], szTime[50];

	memset(szTime, 0, sizeof(szTime));
	sprintf(szSessionID, "%s", pPar->getValue("sessionId").c_str());
	ParseSessionID(szSessionID, nBoard, nChannel, nCallID, szTime, nSeq);


	nServiceKey = atoi(pPar->getValue("serviceKey").c_str());
	nCmdType = atoi(pPar->getValue("option2").c_str());
	

	recHEAD.board = nBoard;
	recHEAD.channel = nChannel;
	recHEAD.id = EVENT_EXT_CALL;
	recHEAD.reserved = 0;
	recHEAD.callid = nCallID;
	memset(SendBuffer, 0, sizeof(SendBuffer));
	memcpy(SendBuffer, &recHEAD, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);

	switch(nCmdType)
	{
	case 7:		// 2차 상담원 호전환 요청
		strcat(szCalledParty, pPar->getValue("calledPartyNumber").c_str());
		
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Transfer_request", PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "session_id", PARAM_STX, szSessionID, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to_no2", PARAM_STX, szCalledParty, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "servicekey", PARAM_STX, nServiceKey, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcConnectReq()-CallCenter Rerouting_Req end...(board=%d, channel=%d, SessionID=%s, Agent2=%s)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								szSessionID,
								szCalledParty);
		break;
		
	case 9:		// 컨설팅 요청
		strcat(szCalledParty, pPar->getValue("calledPartyNumber").c_str());
		
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Consult_start", PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "session_id", PARAM_STX, szSessionID, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to_no2", PARAM_STX, szCalledParty, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "servicekey", PARAM_STX, nServiceKey, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcConnectReq()-CallCenter Consult_Start end...(board=%d, channel=%d, SessionID=%s, Agent2=%s)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								szSessionID,
								szCalledParty);
		break;

	case 10:		// 컨설팅 해제 및 발신자 연결
		strcat(szCalledParty, pPar->getValue("calledPartyNumber").c_str());
		
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Consult_stop", PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "session_id", PARAM_STX, szSessionID, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to_no2", PARAM_STX, szCalledParty, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "servicekey", PARAM_STX, nServiceKey, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcConnectReq()-CallCenter Consult_stop end...(board=%d, channel=%d, SessionID=%s, Agent2=%s)\n", 
								recHEAD.board, 
								recHEAD.channel, 
								szSessionID,
								szCalledParty);
		break;
		
	default:
		logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ProcConnectReq() Unknown serviceKey = %d, connectReq message ignored...!!!\n", nServiceKey);
		break;
	}
		
	return(0);
}
*/


int PLUGIND_MANAGER::SendLBSReq(SAM_HEAD *precHEAD, char *pszSubNum, char *pszReqNum)
{
	time_t 	tmTime;
	struct tm* pTm;
	char	szBuf[MAX_PLUGIND_MSG_BUFFER];
	char	szEndTime[16], szStartTime[16];
	char	szSessionID[50];
	int		nSeq, nSvcKey = 0;
	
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
	MakeSessionID(szSessionID, nSeq, precHEAD);

	if (m_nPlugInType == 1588)
		nSvcKey = serviceKey_1588;
	else
		nSvcKey = serviceKey_1899;
	
	// Send infoReq-Message
	memset(szBuf, 0, sizeof(MAX_PLUGIND_MSG_BUFFER));
	sprintf(szBuf, FMT_infoReq_MSG, m_strHostName, pszSubNum, pszReqNum, szEndTime, nSvcKey, szSessionID, szStartTime); 	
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
							
							
	LBSLock();
	// 2011.08.24. CHIWOO  전송량 산정을 위한 누적
	m_nLBSOutCnt++;
	
	m_nLBSMsgGap++;
	if (m_nLBSMsgGap <= 0)
		m_nLBSMsgGap = 1;
		
	LBSUnlock();
	
	
	return(0);
}


int PLUGIND_MANAGER::CreateSessionInfo(SAM_HEAD *precHEAD)
{
	char 	SendBuffer[2048];
	char	szSessionID[50], szTemp[10];
	int		nSeq, nIndex;
	
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::CreateSessionInfo() begin...\n");

	
	// Set SessionID	
	memset(szSessionID, 0, sizeof(szSessionID));
	MakeSessionID(szSessionID, nSeq, precHEAD);
	
	memset(SendBuffer, 0, sizeof(SendBuffer));
	memcpy(SendBuffer, precHEAD, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);
	
	
	nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
	nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.session_id", PARAM_STX, szSessionID, PARAM_ETX);
	sprintf(szTemp, "%02d", nSeq);
	nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.seq", PARAM_STX, szTemp, PARAM_ETX);
	msendsig(nIndex, SRM_00+precHEAD->board, SRM_MSG_ID, (unsigned char*)SendBuffer);

	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::CreateSessionInfo() end...(board=%d, channel=%d, SessionID=%s, Sequence=%d)\n", 
							precHEAD->board, 
							precHEAD->channel, 
							szSessionID,
							nSeq);
	
	return(0);
}


int PLUGIND_MANAGER::SendCallCenterReq(SAM_HEAD *precHEAD, char *pszCCHost, char *pszCalled, char *pszCalling, char *pszOption2, char *pszServiceKey)
{
	time_t 	tmTime;
	struct tm* pTm;
	char	szBuf[MAX_PLUGIND_MSG_BUFFER];
	char	szEndTime[16], szStartTime[16];
	char	szSessionID[50];
	int		nSeq;
	
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterReq() begin...\n");

	if (!m_bConnFlag)
	{
		logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterReq() exit because PLUGIND_MANAGER not ready...\n");
		return(-1);
	}

	// Set StartTime, EndTime
	time(&tmTime);
	pTm = localtime(&tmTime);
	sprintf(szStartTime, "%04d%02d%02d%02d%02d%02d", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
	strcpy(szEndTime, szStartTime);
	
	// Set SessionID	
	memset(szSessionID, 0, sizeof(szSessionID));
	MakeSessionID(szSessionID, nSeq, precHEAD);
	
	// Send infoReq-Message
	memset(szBuf, 0, sizeof(MAX_PLUGIND_MSG_BUFFER));
	sprintf(szBuf, FMT_CallCenter_infoReq_MSG, pszCCHost, m_strHostName, pszCalled, pszCalling, nSeq, szEndTime, atoi(pszOption2), pszServiceKey, szSessionID, szStartTime); 	
	if (send(m_sockfd, szBuf, strlen(szBuf), 0) <= 0)
	{
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::SendCallCenterReq() send fail...(board=%d, channel=%d, CCHost=%s, calledPartyNo=%s, callingPartyNo=%s)\n",
								precHEAD->board, 
								precHEAD->channel, 
								pszCCHost,
								pszCalled, 
								pszCalling);
		return(-1);
	}

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterReq() msg[%s]\n", szBuf);
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::SendCallCenterReq() end...(board=%d, channel=%d, CCHost=%s, calledPartyNo=%s, callingPartyNo=%s, SessionID=%s)\n", 
							precHEAD->board, 
							precHEAD->channel, 
							pszCCHost,
							pszCalled, 
							pszCalling, 
							szSessionID);
							
							
//	LBSLock();
//	// 2011.08.24. CHIWOO  전송량 산정을 위한 누적
//	m_nLBSOutCnt++;
//	LBSUnlock();
	
	
	return(0);
}


int PLUGIND_MANAGER::SendCallCenterResult(SAM_HEAD *precHEAD, char *pszCCHost, char *pszSessionID, char *pszResult, char *pszCalled, char *pszCalling, char *pszAgent, char *pszServiceKey, char *pszSeq)
{
        time_t  tmTime;
        struct tm* pTm;
	
	char	szBuf[MAX_PLUGIND_MSG_BUFFER], szTime[50];;
	short	nBoard, nChannel;
	unsigned int nCallID;
	int		nSeq, nAS_Pint_ID;
	char    szEndTime[16], szStartTime[16];
	
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterResult() begin...\n");

	if (!m_bConnFlag)
	{
		logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterResult() exit because PLUGIND_MANAGER not ready...\n");
		return(-1);
	}


	ParseSessionID(pszSessionID, nBoard, nChannel, nCallID, szTime, nSeq, nAS_Pint_ID);

        time(&tmTime);
        pTm = localtime(&tmTime);
        sprintf(szStartTime, "%04d%02d%02d%02d%02d%02d", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
        strcpy(szEndTime, szStartTime);
	
	// Send infoReq-Message
	memset(szBuf, 0, sizeof(MAX_PLUGIND_MSG_BUFFER));

//	sprintf(szBuf, FMT_CallCenter_notify_MSG, pszCCHost, m_strHostName, pszServiceKey, pszSessionID, atoi(pszResult), pszCalled, pszAgent, pszCalling, atoi(pszSeq)); 	
	sprintf(szBuf, FMT_CallCenter_notify_MSG, pszCCHost, m_strHostName, pszServiceKey, pszSessionID, atoi(pszResult), pszCalled, pszAgent, pszCalling, atoi(pszSeq), szStartTime, szEndTime);

/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterResult() msg[%s]\n", szBuf);
/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

	if (send(m_sockfd, szBuf, strlen(szBuf), 0) <= 0)
	{
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::SendCallCenterResult() send fail...(board=%d, channel=%d, CCHost=%s, calledPartyNo=%s, callingPartyNo=%s, Agent=%s)\n",
								precHEAD->board, 
								precHEAD->channel, 
								pszCCHost,
								pszCalled, 
								pszCalling,
								pszAgent);
		return(-1);
	}

	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::SendCallCenterResult() end...(board=%d, channel=%d, CCHost=%s, calledPartyNo=%s, callingPartyNo=%s, Agent=%s, SessionID=%s)\n", 
							precHEAD->board, 
							precHEAD->channel, 
							pszCCHost,
							pszCalled, 
							pszCalling,
							pszAgent, 
							pszSessionID);
							
							
//	LBSLock();
//	// 2011.08.24. CHIWOO  전송량 산정을 위한 누적
//	m_nLBSOutCnt++;
//	LBSUnlock();
	
	
	return(0);
}


int PLUGIND_MANAGER::SendCallCenterConnectResponse(SAM_HEAD *precHEAD, char *pszCCHost, char *pszSessionID, char *pszResult, char *pszServiceKey, char *pszOption2, char *pszExtInt)
{
	time_t 	tmTime;
	struct tm* pTm;
	char	szBuf[MAX_PLUGIND_MSG_BUFFER];
	char	szEndTime[16], szStartTime[16];
	
	logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterConnectResponse() begin...\n");

	if (!m_bConnFlag)
	{
		logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterConnectResponse() exit because PLUGIND_MANAGER not ready...\n");
		return(-1);
	}


	// Set StartTime, EndTime
	time(&tmTime);
	pTm = localtime(&tmTime);
	sprintf(szStartTime, "%04d%02d%02d%02d%02d%02d", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
	strcpy(szEndTime, szStartTime);

	
	// Send infoReq-Message
	memset(szBuf, 0, sizeof(MAX_PLUGIND_MSG_BUFFER));
	sprintf(szBuf, FMT_CallCenter_connectResp, pszCCHost, m_strHostName, pszServiceKey, pszSessionID, atoi(pszResult), atoi(pszOption2), szStartTime, szEndTime); 	

///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
logprintf(DEBUG_LEVEL1, "PLUGIND_MANAGER::SendCallCenterConnectResponse() msg[%s]\n", szBuf);
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////

	if (send(m_sockfd, szBuf, strlen(szBuf), 0) <= 0)
	{
		logprintf(DEBUG_ERROR, "PLUGIND_MANAGER::SendCallCenterConnectResponse() send fail...(board=%d, channel=%d, CCHost=%s, SessionID=%s, option2=%s)\n",
								precHEAD->board, 
								precHEAD->channel, 
								pszCCHost,
								pszSessionID,
								pszOption2);
		return(-1);
	}

	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::SendCallCenterConnectResponse() end...(board=%d, channel=%d, CCHost=%s, SessionID=%s, option2=%s)\n", 
							precHEAD->board, 
							precHEAD->channel, 
							pszCCHost,
							pszSessionID,
							pszOption2);
							
							
//	LBSLock();
//	// 2011.08.24. CHIWOO  전송량 산정을 위한 누적
//	m_nLBSOutCnt++;
//	LBSUnlock();
	
	
	return(0);
}




// 2011.08.24. CHIWOO  LBS 질의 Traffic 저장을 위한 함수 추가.
// sSVCCD     : 'LBS', 'CCSVC'
// LinkStatus : 1(Normal), 0(Down)
int PLUGIND_MANAGER::UpdateTraffic(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus)
{
	char sSql[1024];
	int nLen;

//	logprintf(DEBUG_LEVEL1, "@@@@@ sp_dgm_traffic = in %d, out %d\n", nINCnt, nOUTCnt);

	memset(sSql, 0x00, sizeof(sSql));
	sSql[0] = 1;
	nLen = 16;
	nLen += sprintf(sSql+nLen, "begin sp_dgm_traffic(%d, '%s', %d, %d, %d); end;", nASID, sSVCCD, nOUTCnt, nINCnt, !(nLinkStatus) );
	msendsig(nLen, SGM, SGM_ORCL_MSG_ID, (unsigned char*)sSql);

	return 0;
}

int PLUGIND_MANAGER::UpdateTraffic5min(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus)
{
        char sSql[1024];
        int nLen;

        memset(sSql, 0x00, sizeof(sSql));
        sSql[0] = 1;
        nLen = 16;
        nLen += sprintf(sSql+nLen, "begin sp_dgm_traffic5min(%d, '%s', %d, %d, %d); end;", nASID, sSVCCD, nOUTCnt, nINCnt, !(nLinkStatus) );
        msendsig(nLen, SGM, SGM_ORCL_MSG_ID, (unsigned char*)sSql);

        return 0;
}


int PLUGIND_MANAGER::ForLBSTest(void)
{
	time_t 	tmTime;
	struct tm* pTm;
	char	szBuf[MAX_PLUGIND_MSG_BUFFER];
	char	szEndTime[16], szStartTime[16];
	char	szSessionID[50];
	int		nSeq, nSvcKey = 0;
	

	if (!m_bConnFlag)
		return(-1);

	// Set StartTime, EndTime
	time(&tmTime);
	pTm = localtime(&tmTime);
	sprintf(szStartTime, "%04d%02d%02d%02d%02d%02d", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
	strcpy(szEndTime, szStartTime);
	
	// Set SessionID	
	memset(szSessionID, 0, sizeof(szSessionID));
	MakeSessionID(szSessionID);
	szSessionID[0] = '9';
	
	if (m_nPlugInType == 1588)
		nSvcKey = serviceKey_1588;
	else
		nSvcKey = serviceKey_1899;
	
	// Send infoReq-Message
	memset(szBuf, 0, sizeof(MAX_PLUGIND_MSG_BUFFER));
	sprintf(szBuf, FMT_infoReq_MSG, m_strHostName, "0234304165", "01099490357", szEndTime, nSvcKey, szSessionID, szStartTime); 	
	send(m_sockfd, szBuf, strlen(szBuf), 0);
					
	logprintf(DEBUG_LEVEL2, "PLUGIND_MANAGER::ForLBSTest() Send LBS Request SessionID=%s\n", 
							szSessionID);
							
							
	LBSLock();
	// 2011.08.24. CHIWOO  전송량 산정을 위한 누적
	m_nLBSOutCnt++;
	
	m_nLBSMsgGap++;
	if (m_nLBSMsgGap <= 0)
		m_nLBSMsgGap = 1;

	LBSUnlock();
	
	
	return(0);
}





