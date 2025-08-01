#ifndef __PLUGIND_MANAGER_HEADER__
#define __PLUGIND_MANAGER_HEADER__

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <queue>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <netinet/in.h>

#include "vn_manager.h"
#include "xref.h"

using namespace std;


#include "plugind_parser.h"


#define	MAX_PLUGIND_MSG_BUFFER		4096
#define MAX_PLUGIND_RECV_BUFFER		MAX_PLUGIND_MSG_BUFFER*2000

#define	serviceKey_1588		11		// 1588 LBS 연동 ServiceKey
#define serviceKey_1899		18		// 1899/1577 LBS 연동 ServiceKey


#define FMT_infoReq_MSG	"plugin://LBSCGW.%s/infoReq?calledPartyNo=%s&callingPartyNo=%s&endTime=%s&extInt=0&option1=0&option2=0&scpConnectionId=7&serviceKey=%d&sessionId=%s&startTime=%s\n"


//#define FMT_infoReq_MSG	"plugin://LBSCGW.%s/infoReq?calledPartyNo=%s&callingPartyNo=%s&endTime=%s&extInt=0&option1=0&option2=12&scpConnectionId=7&serviceKey=18&sessionId=%s&startTime=%s\n"

// 콜센터 연동 MSG
#define FMT_CallCenter_infoReq_MSG "plugin://%s.%s/infoReq?calledPartyNo=%s&callingPartyNo=%s%02d&endTime=%s&extInt=0&option1=0&option2=%d&scpConnectionId=0&serviceKey=%s&sessionId=%s&startTime=%s\n"
// 20121212 opCode, info 삭제...
//#define FMT_CallCenter_notify_MSG  "plugin://%s.%s/notify?serviceKey=%s&opCode=12&info=0&sessionId=%s&method=0&companyCode=0&messageCount=0&result=%d&subscriberNumber=%s&calledPartyNumber=%s&callingPartyNumber=%s%02d\n"
#define FMT_CallCenter_notify_MSG  "plugin://%s.%s/notify?serviceKey=%s&sessionId=%s&method=0&companyCode=0&messageCount=0&result=%d&subscriberNumber=%s&calledPartyNumber=%s&callingPartyNumber=%s%02d&startTime=%s&endTime=%s\n"
#define FMT_CallCenter_connectResp "plugin://%s.%s/connectResp?serviceKey=%s&sessionId=%s&result=%d&extInt=%d&startTime=%s&endTime=%s\n"
//#define FMT_CallCenter_connectResp "plugin://%s.%s/connectResp?serviceKey=%s&opCode=12&info=0&sessionId=%s&result=%d&extInt=0&extNumber=%s%02d\n"
//#define FMT_CallCenter_consultResp "plugin://%s.%s/connectResp?serviceKey=%s&opCode=2&info=0&sessionId=%s&result=%d&extInt=0&extNumber=%s\n"


// Heartbeat Message
#define FMT_howareyou_MSG	"plugin://PLUGIND.%s/howareyou?serviceKey=%d&opCode=0&sessionId=%s\n"


#define MAX_MSG_TIMEOUT			5
#define MAX_TPS_TIME			5



class PLUGIND_MANAGER
{
	friend void*    plugind_select_thread(void* arg);
	friend void* 	plugind_dbif_thread(void *arg);
	friend void*	plugind_heartbeat_thread(void *arg);

private:
	int			m_sockfd;
	bool		m_bConnFlag;
	
	cMutex		m_CountLock;
	int			m_nCounter;
	
	char		m_strServer[32];
	int			m_nPort;
	char		m_strHostName[32];

	int			m_nEndPointer;
	char		m_szRecvMsgBuf[MAX_PLUGIND_RECV_BUFFER];
	
	bool		m_bAlarmFlag;

	pthread_t	m_SelectThread;
	int			Select_Thread();
	pthread_t	m_DBIfThread;
	int			DBIf_Thread();
	
	pthread_t	m_KeepAliveThread;
	int			HeartBeat_Thread();
	int			nHBCount;	// HeartBeat 전송 Count
	pthread_mutex_t	m_pHBMutex;
	
	int			InitSocket();
	int 		CloseConnection();
	int 		ResetConnection();
	int 		RecvMsg(void);
	int 		MakeSessionID(char *pszSessionID, int &nSeq, SAM_HEAD *precHEAD);
	int 		MakeSessionID(char *pszSessionID);
	int 		ParseSessionID(char *pszSessionID, short &nBoard, short &nChannel, unsigned int &nCallID, char *pszTime, int &nSeq, int &nAS_Pint_ID);

	int 		ProcInfoResp(CMdParser *pPar);
	int 		ProcConnectReq(CMdParser *pPar);

	// PlugInD LBS 응답 미수신 장애 관려
	bool		m_bLBSAlarmFlag;
	int			m_nLBSMsgGap;

	// 2011.08.24. CHIWOO 송/수신 량을 기록하기위한 변수.
	int					m_nLBSInCnt, m_nLBSOutCnt;
	pthread_mutex_t 	m_pLBSMutex;

	// 20130215 수정... member 변수로 포함
	int      	m_nPlugInDASID;
	int			m_nPlugInType;
	int			m_nPlugInd_AliveTimer;
	int			m_nPlugInd_AliveLimit;
	int			m_nPlugInd_LBS_Gap;		// LBS 요청 후 응답 미수신 시 알람 임계값
	
protected:
	void LBSLock() 		{	pthread_mutex_lock(&m_pLBSMutex); 		}
	void LBSUnlock() 	{	pthread_mutex_unlock(&m_pLBSMutex); 	}

	void HBLock() 		{	pthread_mutex_lock(&m_pHBMutex); 		}
	void HBUnlock() 	{	pthread_mutex_unlock(&m_pHBMutex); 	}
	
	// PlugInD 연결 장애 시 등록/해제
	int		RegisterConnectAlarm(void);
	int		ReleaseConnectAlarm(void);

	// PlugInD LBS 응답 메시지 미수신 시 장애 등록/해제
	int		RegisterLBSAlarm(void);
	int		ReleaseLBSAlarm(void);
	
	int 	ForLBSTest(void);

public:
	PLUGIND_MANAGER();
	~PLUGIND_MANAGER();

	void		Init(char* pszServerAddr, int nPort, char *pszHostName, int nASID, int nINDRType, int nTimer, int nLimit, int nGap);
	
	
	int 		SendLBSReq(SAM_HEAD *precHEAD, char *pszSubNum, char *pszReqNum);
	int 		CreateSessionInfo(SAM_HEAD *precHEAD);
	int 		SendCallCenterReq(SAM_HEAD *precHEAD, char *pszCCHost, char *pszCalled, char *pszCalling, char *pszOption2, char *pszServiceKey);
	int 		SendCallCenterResult(SAM_HEAD *precHEAD, char *pszCCHost, char *pszSessionID, char *pszResult, char *pszCalled, char *pszCalling, char *pszAgent, char *pszServiceKey, char *pszSeq);
	int 		SendCallCenterConnectResponse(SAM_HEAD *precHEAD, char *pszCCHost, char *pszSessionID, char *pszResult, char *pszServiceKey, char *pszOption2, char *pszExtInt);
	
	
	int 		UpdateTraffic(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus);
	int             UpdateTraffic5min(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus);

	int		ReleaseError(void);
};

#endif

