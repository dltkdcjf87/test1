#ifndef __INGW_MANAGER_HEADER__
#define __INGW_MANAGER_HEADER__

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


#include	<string>
#include	<map>
using namespace std;


#define MAX_TPS_TIME		5
#define	MAX_MSG_BUFFER		4096


#define	PROTOCOL_VERSION	"V001"

#define  HH_SESSION 0x01
#define  GR_SESSION 0x02

#pragma pack(push, 1)
// INGW 연동 공통 Header
typedef struct 
{
	char			szMark[16];			// 'INGW' + space(0x20)
	char			szClientName[16];	// Client-Name + space(0x20)
	char			szServiceName[16];	// 'INGW' + space(0x20)
	char			szLength[16];		// (Total Size - 64) + space(0x20)
	char			szVersion[4];		// PROTOCOL_VERSION
	char			szSessionID[40];	
	unsigned int	nOpCode;
	unsigned int	nSvcOP;
	unsigned int	nProtoclID;
	unsigned int	nTotParamCount;
	unsigned int	nTotParamSize;
	char			szReserved[12];
} INGW_HEADER;


// INGW 연동 공통 Request - Header
typedef struct
{
	INGW_HEADER		head;
} INGW_COMMON_REQ;


// INGW 연동 공통 Response - Header
typedef struct
{
	INGW_HEADER		head;
	unsigned int	nErrCode;
} INGW_COMMON_RSP;


// INGW 연동 공통 Parameter 규격
typedef struct
{
	char			szParamID[3];	
	char			szParamType[1];
	unsigned int	nParamSize;
	char			szParamValue[1];	// Size 가변
} INGW_COMMON_PARAM;


////////////////////////////////////////////////
// INGW 서비스 등록 요청
typedef struct
{
	INGW_COMMON_REQ		common_Req;
} INGW_REGISTER_REQ;


// INGW 서비스 등록 응답
typedef struct
{
	INGW_COMMON_RSP		common_Rsp;
	INGW_COMMON_PARAM	common_Param;	// Error Code가 3인 경우만 유효
} INGW_REGISTER_RSP;


////////////////////////////////////////////////
// INGW 서비스 정보 요청
typedef struct
{
	INGW_COMMON_REQ		common_Req;
	INGW_COMMON_PARAM	common_Param;
} INGW_SVC_INFO_REQ;


// INGW 서비스 정보 응답
typedef struct
{
	INGW_COMMON_RSP		common_Rsp;
	char				pszParam[1];
} INGW_SVC_INFO_RSP;


////////////////////////////////////////////////
// INGW 서비스 해지 요청
typedef struct
{
	INGW_COMMON_REQ		common_Req;
} INGW_RELEASE_REQ;


// INGW 서비스 해지 응답
typedef struct
{
	INGW_COMMON_RSP		common_Rsp;
} INGW_RELEASE_RSP;


////////////////////////////////////////////////
// INGW Heartbeat 요청
typedef struct
{
	INGW_COMMON_REQ		common_Req;
} INGW_ALIVE_REQ;


// INGW Heartbeat 응답
typedef struct
{
	INGW_COMMON_RSP		common_Rsp;
	INGW_COMMON_PARAM	common_Param;
} INGW_ALIVE_RSP;

#pragma pack(pop)




typedef struct
{
	int				nBoard;
	int				nChannel;
	unsigned int	nCallID;
	unsigned int	nSendTime;	// 메시지 전송 시간
} INGW_MSG_INFO;


class INGW_MANAGER
{
	friend void*    ingw_select_thread(void* arg);
	friend void*    ingw_select_thread2(void* arg);
	friend void* 	ingw_dbif_thread(void *arg);
	friend void*	ingw_heartbeat_thread(void *arg);
	friend void*	ingw_heartbeat_thread2(void *arg);
	friend void*	ingw_checkmsg_thread(void *arg);
	
	
private:
	int			m_sockfd;
	int			m_sockfd2;
	bool		m_bConnFlag;		// INGW Tcp 연결 상태
	bool		m_bConnFlag2;		// INGW Tcp 연결 상태
	bool		m_bLogInFlag;		// INGW Login 성공 상태
	bool		m_bLogInFlag2;		// INGW Login 성공 상태
	char		m_status[2];        // INGW Status 상태 'A','B' ,'D'
	char		m_svc_status[2];        // INGW PPDB Status 상태 'A','B' ,'D'
	
	char		m_szSessionID[50];	// Login 성공 시 세션 ID return 받음
	
	bool		m_bAlarmFlag;		// INGW 연동 실패 장애 관리
	bool		m_bAlarmFlag2;		// INGW 연동 실패 장애 관리
	bool		m_bRateAlarmFlag;	// INGW 연동 실패률 장애 관리

	// Protocol ID 	
	cMutex		m_CountLock;
	int			m_nCounter;
	
	char		m_strServer[32];
	int			m_nPort;
	char		m_strClientName[32];
	char		m_strServer2[32];
	int			m_nPort2;
	char		m_strClientName2[32];


	pthread_t	m_SelectThread;
	int			Select_Thread();
	pthread_t	m_DBIfThread;
	int			DBIf_Thread();
	pthread_t	m_KeepAliveThread;
	int			HeartBeat_Thread();
	pthread_t	m_ChkMsgThrad;
	int			CheckMsg_Thread();

	pthread_t	m_SelectThread2;
	int			Select_Thread2();
	pthread_t	m_KeepAliveThread2;
	int			HeartBeat_Thread2();


	// Heartbeat Info
	int			m_nAliveTimer;
	int			m_nAliveLimit;
	int			m_nHBCount;	// HeartBeat 전송 Count
	int			m_nHBCount2;	// HeartBeat 전송 Count
	pthread_mutex_t	m_pHBMutex;
	pthread_mutex_t	m_pHBMutex2;
	
	
	map<int, INGW_MSG_INFO*>	m_MsgMap;
	pthread_mutex_t	m_pMapMutex;


	bool		m_bPayPhoneSVC;	// INGW 연동 실패 시 선불폰 서비스 소통(true) or 제한(false)
	
	int			GetProtocolID();
	int			InitSocket(int nSession);
	int 		CloseConnection(int nSession);
	int 		ResetConnection(int nSession);
	int			Send_Ingw_LogIn(int nSession);
	int			Send_Ingw_Heartbeat(int nSession);
	int			RecvMsg(int nSession);
	char* 		ParsingParameter(char *pBuf, char *pszParamID, char *pszValue);
    int         Get_Routing_idx();	

	int					m_nINGWInCnt, m_nINGWOutCnt;
	int					m_nSuccCnt, m_nTimeoutCnt, m_nErrorCnt;
	pthread_mutex_t 	m_pINGWMutex;
	int					m_nAlarmThreshold;
	
protected:
	void 	INGWLock() 		{	pthread_mutex_lock(&m_pINGWMutex); 		}
	void 	INGWUnlock() 	{	pthread_mutex_unlock(&m_pINGWMutex); 	}

	void 	HBLock() 		{	pthread_mutex_lock(&m_pHBMutex); 		}
	void 	HBUnlock() 	{	pthread_mutex_unlock(&m_pHBMutex); 	}

	void 	HBLock2() 		{	pthread_mutex_lock(&m_pHBMutex2); 		}
	void 	HBUnlock2() 	{	pthread_mutex_unlock(&m_pHBMutex2); 	}

	void 	MapLock() 		{	pthread_mutex_lock(&m_pMapMutex); 		}
	void 	MapUnlock() 	{	pthread_mutex_unlock(&m_pMapMutex); 	}
	int 	Add_Ingw_Message(int nID, int nBoard, int nChannel, int nCallID);
	INGW_MSG_INFO* Find_Ingw_Message(int nID);
	int 	Clear_Ingw_Message(void);
		
	// INGW 연결 장애 시 등록/해제
	int		RegisterConnectAlarm(int nSession);
	int		ReleaseConnectAlarm(int nSession);

	// INGW 연동 성공률 임계값 이하 시 장애 등록/해제
	int		RegisterINGWRecvAlarm(int nRate);
	int		ReleaseINGWRecvAlarm(void);
	

public:
	INGW_MANAGER();
	~INGW_MANAGER();

	void		Init(char* pszServerAddr, int nPort, char *pszClientName, char* pszServerAddr2, int nPort2, char *pszClientName2, int nAliveTimer, int nAliveLimit, int nThreshold);
//	void		InitSVCFlag(bool bFlag)	{	m_bPayPhoneSVC = bFlag;	}
	int 		Send_Ingw_SVC_Req(SAM_HEAD *precHEAD, char *pszCallNum);
	
	int 		UpdateTraffic(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus);
//	int         UpdateTraffic5min(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus);
	int 		UpdateTraffic5min(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus, int nSuccCnt, int nTimeout, int nError);

	// for TEST
	int 		TestSend_Ingw_SVC_Req(void);
};


#endif	//__INGW_MANAGER_HEADER__

