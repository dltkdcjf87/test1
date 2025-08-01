/*****************************************************************
 * [ DGM ] version [ V1.0.0 ]                                     * 
 *                                                                *
 * Copyright ⓒ [2014] kt corp. All rights reserved.              *
 *                                                                *
 * This is a proprietary software of kt corp, and you             *
 * may not use this file except in compliance with license        *
 * agreement with kt corp. Any redistribution or use of           *
 * this software, with or without modification shall be           *
 * strictly prohibited without prior written approval of kt corp, *
 * and the copyright notice above does not evidence any actual    *
 * or intended publication of such software.                      *
 *****************************************************************/

#ifndef __INGW_MS_MANAGER_HEADER__
#define __INGW_MS_MANAGER_HEADER__

#include "ingw_msg_manager.h"

//#define MAX_TOKEN_LEN   64
#define MAX_TOKEN_LEN   256 //20220112 VACCINEPASS size add 64->256
#define MAX_INGW_SVC_LEN 24 //NEW FUNCION
#define MAX_RECV_BUF_SIZE   2048 //NEW FUNCION
#define MAX_INGW_SESSION_CNT 2 //NEW FUNCION
// 20220321 bible : MAX_INGW_CMD_CNT 값 수정
//#define MAX_INGW_CMD_CNT (22+1) //NEW FUNCION 20220110 VACCINEPASS add size 21->22
//#define MAX_INGW_CMD_CNT (23+1) //NEW FUNCION 20220110 VACCINEPASS add size 21->22
#define MAX_INGW_CMD_CNT (24+1) //NEW FUNCION 20220930 CALLPAY add size 23->24

using namespace std;

typedef unsigned int UINT;

typedef struct _ingw_svc_status{ //NEW FUNCION
    char svc_name[MAX_INGW_SVC_LEN];
    char status;
}INGW_SVC_STATUS;

typedef struct _ingw_session_info{ //NEW FUNCION
	short          index;  //INGW NO
	int            use;  //INGW USE: 1, UNUSE:0
	unsigned char  type;   //Master: ‘A’, Slave: ‘D’, Block: ’B’
	unsigned char  status; //연결: 0x02, 연결 진행중: 0x01, 비 연결: 0x00
	unsigned long  hb_stime;
	unsigned long  hb_etime;
	unsigned short hb_retry_cnt;
	int			   socket;
	char		   ip[64];
	int			   port;
	INGW_SVC_STATUS   ingw_svc_status[MAX_INGW_SVC_CNT];//NEW FUNCION	
}INGW_SESSION_INFO;

typedef struct _INGW_MSG
{
	short        session_index;  //INGW NO
	char         nType;
	char         data[512];
	char         sendtime[15];
	short        board;
	short        channel;
	unsigned int callid;
	LLONG_INT    tid;	
} INGW_MSG;

typedef struct _ingw_arsgw_mgr_{
	short        session_index;  //INGW NO
	unsigned int as_tid;
	short        board;
	short        channel;
	unsigned int callid;
	LLONG_INT    tid;
	char         calling[24+1];
	char         sendtime[15];
}INGW_ARSGW_MGR;
#define INGW_ARSGW_MGR_SIZE	sizeof(INGW_ARSGW_MGR)

typedef struct _ingw_infe_msg_{
    short        session_index;  //INGW NO
    short        board;
    short        channel;
    unsigned int callid;
    LLONG_INT    tid;
    char         as_tid[24+1];
    char         sendtime[15];
	char         data[MAX_RECV_BUF_SIZE];
}INGW_INFE_MSG;
#define INGW_INFE_MSG_SIZE sizeof(INGW_INFE_MSG)

typedef struct _recv_queue_buf{ //NEW FUNCION
	int	fd;
	char	buffer[MAX_RECV_BUF_SIZE];
}INGW_QUEUE_MSG;

class INGW_MS_MANAGER
{
	friend void*    ingw_dispatch_thread(void* arg);
	friend void*    ingw_fp_select_thread(void* arg);
	friend void*    ingw_timer_thread(void* arg);
	friend void*    ingw_recv_ack_thread(void* arg);
	friend void*    ingw_alive_check_thread(void* arg);
	friend void*    vn_msg_send_thread(void* arg);
	friend void* 	ingw_ha_check_thread(void* arg);
	friend void*    ingw_session_thread(void* arg); //NEW FUNCION
#ifdef  JSON_INGW_MODE
	friend void*    ingw_ppdb_stat_thread(void* arg); //NEW FUNCION
#endif
    private:
	char		m_nCurrentReq;

	queue<long>	m_MsgQueue;	
	queue<long>	m_RecvQueue;	

	cMutex		m_QueueLock;
	cMutex		m_RecvQueueLock;
	cMutex		m_SocketMutex;
	cMutex		m_SelectMutex;
	cMutex		m_TimerMutex;
	cMutex		m_MapMutex;//mw
	cMutex		m_MapArsgwMutex;//mw
	cMutex      m_IngwRecvMutex;//mw
	cMutex      m_IngwSendMutex;//mw
	cMutex      m_IngwSessionMutex;//NEW FUNCION
	cMutex      m_MapInfeMutex;//NEW FUNCION

	cEvent		m_SelectEvent;
	cEvent		m_IngwRecvEvent;//mw
	cEvent		m_IngwSendEvent;//mw
	std::map<LLONG_INT,INGW_MSG*> m_Ingw_map;//mw
	std::map<int,INGW_ARSGW_MGR*> m_Ingw_arsgw_map;//mw
	std::map<char*,INGW_INFE_MSG*> m_Ingw_infe_map;//mw

	typedef int (INGW_MS_MANAGER::*CmdFunc)(INGW_MSG*);
    CmdFunc m_CmdFuncList[60];

    
	INGW_SESSION_INFO m_session_info[MAX_INGW_SESSION_CNT]; //NEW FUNCION

	long			m_Timer;
	int				m_sockfd;
	long			m_lastAliveTime;
	int				m_nAliveCount;
	int				m_nMsgId;
	unsigned int  	m_nCallId;
	time_t			m_nTimer_chk;
	int				m_reg_flag; //default=0,ing=1,reg=2;
	int				m_hb_flag; //default=0,ing=1,hb=2;
	int				m_hb_chk_cnt;//min
	unsigned int	m_nAsTid;//min 13.12.10
	unsigned int 	m_nInitAsTid;
	unsigned int 	m_nMaxAsTid;

	bool		m_bReady;
	bool		m_bSelect;
	bool        m_bAlarmFlag;       // INGW 연동 실패 장애 관리
	// PlugInD LBS 응답 미수신 장애 관려
	bool        m_bLBSAlarmFlag;
	int         m_nLBSMsgGap;
	int         m_nIngw_LBS_Gap;     // LBS 요청 후 응답 미수신 시 알람 임계값
	// 2011.08.24. CHIWOO 송/수신 량을 기록하기위한 변수.
	int                 m_nLBSInCnt, m_nLBSOutCnt;
	pthread_mutex_t     m_pLBSMutex;

	// 2020.10.22 MIN PPDBSVC 송/수신량 기록
#ifdef	JSON_INGW_MODE
	int                 m_nINGWInCnt, m_nINGWOutCnt;
    int                 m_nSuccCnt, m_nTimeoutCnt, m_nErrorCnt;
	pthread_mutex_t     m_pINGWMutex;
    int                 m_nAlarmThreshold;
	bool        		m_bRateAlarmFlag;   // INGW 연동 실패률 장애 관리
#endif

	unsigned int	m_nAliveTimer;
	int				m_nAliveLimit;
	unsigned char	m_nConnectTimer;
	unsigned int    m_nLbsTimer;	

//20230601 sangchul add
	bool        m_nExternalInsertFlag;      // INGW 외부연동 상태  입력 여부


	char		m_strServer[32];
	int			m_nPort;
	char		m_nASId;
	char		m_strUserId[10];//as service name
	char		m_strPasswd[10];
	char		m_cCmdType[MAX_INGW_CMD_CNT]; //MIN 2018 ADD

	pthread_t	m_DispatchThread;
	pthread_t	m_SelectThread;
	pthread_t	m_TimerThread;
	pthread_t	m_MsgSendThread;
	pthread_t   m_RecvAckThread;
	pthread_t   m_AliveChkThread;
	pthread_t   m_HAChkThread;	
#ifdef  JSON_INGW_MODE	
	pthread_t   m_DBIfThread;
#endif

	INGW_MSG_MANAGER	m_ingw_msg_mgr;

	int		Dispatch_Thread();
	int		Select_Thread();
	int		Timer_Thread();
	int		Session_Thread();

	void			Event_Display(char ac_event,int ac_type);
	int				InitSocket(INGW_SESSION_INFO *axp_session_info);
	void 			regSvcRequest();
	int				RecvAck();
	int				SendMsg(INGW_MSG* apVnMsg);
	int				ResetConnection();
	int				RecvFail(INGW_MSG* aVNMsg,int aType);
	int				SendAlive();
	int 			HACheak();

	void			sendRespLBSMsg(char *az_ingw_body);
	int		SendLBSMsg(INGW_MSG* axp_ingw_msg);
	void            putResMsgArsgwReq(int an_result,int an_as_tid,char *az_pay_id,LLONG_INT an_tid);//13.12.10//ingw v1.19
	int 		sendResMsgArsgwReq(INGW_MSG *axp_ingw_msg);//13.12.11	
	int      sendARSGWExitMsg(INGW_MSG *axp_ingw_msg);//13.12.11

	int 		sendARSGWKeepMsg(INGW_MSG* axp_ingw_msg);//13.12.10
	int 			getArsgwAsTid();//13.12.10
	int 			removeArsgwMsgMap(int an_idx);//13.12.10
	int             findArsgwkeepStatus(char *az_calling);//13.12.10
	INGW_ARSGW_MGR* findArsgwMsgMap(int an_as_tid,LLONG_INT an_tid);//13.12.10
	int             delArsgwMsgMap(int an_as_tid);
	int             addArsgwMsgMap(int an_as_tid,INGW_ARSGW_MGR *axp_ingw_arsgw_msg);//13.12.10
	void 			analysisArsgwMsg(INGW_FP_HEADER *axp_ingw_header,char *az_ingw_body);//13.12.10

	void        	ReqChannelALLOC(REQ_INGW_REROUTING*);//14.12.31TEST
	int         	analysisReqReroutingMsg(INGW_FP_HEADER *axp_ingw_header,char *az_ingw_body);//minwoo 15.01.
	int 		sendResMsgPBReq(INGW_MSG* axp_ingw_msg);//minwoo 15.01.
	int 			sendErrResMsgPBReq(char *az_calling,char *az_seq, char *az_comm_seq);
	int 			SetSmsTextLen(char *az_sms_text_len,int an_len);//minwoo.15.02
	int 		sendSmsMessage(INGW_MSG* axp_ingw_msg);

	//CCGENESYSGW MIN 2015.10.20
	void 			analysisSrMsg(char *az_ingw_body);
	int 		sendSRCmd1Message(INGW_MSG* axp_ingw_msg);
	int 		sendSRCmd10Message(INGW_MSG* axp_ingw_msg);
	int 		sendSRCmd11Message(INGW_MSG* axp_ingw_msg);
	int 		sendSRCmd12Message(INGW_MSG* axp_ingw_msg);
	int 		sendSRCmd3Message(INGW_MSG* axp_ingw_msg);

	void            analysisVDSMsg(char *az_ingw_body);
	int      sendVDSCmd1Message(INGW_MSG *axp_ingw_msg);
	int      sendVDSCmd7Message(INGW_MSG *axp_ingw_msg);

	//PPDBSVC MIN 2020.10.20
#ifdef  JSON_INGW_MODE
	int  sendPPDBMsg(INGW_MSG* axp_ingw_msg);
	void sendRespPPDBMsg(char *az_ingw_body);
	void sendTimeoutPPDBMsg(INGW_MSG *axp_ingw_msg);
	int RegisterINGWRecvAlarm(int nRate);
	int ReleaseINGWRecvAlarm(void);
    int UpdateTraffic(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus);
    int UpdateTraffic5min(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus, int nSuccCnt, int nTimeout, int nError);
	int DBIf_Thread();
#endif

	int			StrTok(char *aCmd,char (*str)[MAX_TOKEN_LEN],char *aDelim);
	int			StrTok2(char *aCmd,char (*str)[CTN_MAX_LEN],char *aDelim);
    int         StrTokParse(char *aCmd,char (*str)[MAX_TOKEN_LEN],char *aDelim); // 20220126 null parsing exception
	void 		makeSendTime(char* az_time);//min
	time_t 		convStringToTime(char *aDateTime);//min
	time_t 		getDiffTime(char *aDateStart, char *aDateEnd);//min
	INGW_MSG* 	getFindIngwMsg(LLONG_INT an_tid);	//min
	INGW_MSG* 	getFindIngwMsg2(LLONG_INT an_tid);	//min
	void 		delIngwMsg(LLONG_INT an_tid);
	int	 		getFindTimeOutIngwMsg();//min
	void 		printIngwMsg();//min
	int 		addIngwMsg(LLONG_INT an_tid,INGW_MSG *axp_ingw_msg);//min
	void 		removeIngwMsg(int an_idx);//min
	void 		sendTimeoutMsg(INGW_MSG *axp_ingw_msg);
	void 		setAsTid(int an_as_type);//13.12.18
	UINT 		getInitAsTid();//13.12.18
	UINT 		getMaxAsTid();//13.12.18
	UINT 		getAsTid();//13.12.18
	void 		getINFEAsTid(char *az_astid);
	int 		checkClient(char *az_client);

	int			readSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec);//min
	int			readSocketFd(int an_fd, char *az_read_buf,int an_header_size);//min
    int         readDataSize(int an_fd, char *az_read_buf,int an_read_size);//min 2020.10.22
	void 		socketClose(int an_fd);
	void 		sessionClose(int an_fd);
	int 		ReleaseConnectAlarm(void);
	int 		RegisterConnectAlarm(void);
#ifdef MNB_MODE	
	int         RegisterLBSAlarm(void);
	int         ReleaseLBSAlarm(void);
#endif
	void        LBSLock()      {   pthread_mutex_lock(&m_pLBSMutex);       };
	void        LBSUnlock()    {   pthread_mutex_unlock(&m_pLBSMutex);     };
#ifdef  JSON_INGW_MODE
	void    	INGWLock()      {   pthread_mutex_lock(&m_pINGWMutex);      };
    void    	INGWUnlock()    {   pthread_mutex_unlock(&m_pINGWMutex);    };
#endif
	void		setIngwSvcStatus(int an_idx, char *az_body_msg); //NEW FUNCION
	void 		setIngwSvcList();
    void        setIngwAllSvcDefaultStatus(int an_session_idx);
	char 		getIngwSvcStatus(int an_idx,char *az_svc_name);
	int 		getSessionIndex(int an_fd); //NEW FUNCION
	int			getSessionFd(int an_index){ return m_session_info[an_index].socket; }; //NEW FUNCION
	void		setSessionStatus(int an_index,int an_status); //NEW FUNCION
	void		setSessionHbStatus(int an_index,char ac_type);//NEW FUNCION 
	int 		getRoutingSessionIdx(char *az_svc_name);
    int         getDefaultRoutingSessionIdx(char *az_svc_name);
	int 		writeSocketFd(int an_fd, char *az_write_buf,int an_len);//NEW FUNCION
	int 		writeSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec);//NEW FUNCION
	void 		setIngwCmdType();
	char 		getIngwCmdType(int an_type);
    int         addInfeMsgMap(char* az_as_tid,INGW_INFE_MSG *axp_ingw_infe_msg);
    INGW_INFE_MSG* findInfeMsgMap(char* az_as_tid);
    int         delInfeMsgMap(char* az_as_tid);
    int         delInfeMsgMap(int an_tid);
    int         removeInfeMsgMap(int an_idx);
    int         sendINFECCStartMessage(INGW_MSG *axp_ingw_msg);
    int         sendINFECCStatusUpdateMessage(INGW_MSG *axp_ingw_msg);
    int         sendINFECCEndMessage(INGW_MSG *axp_ingw_msg);
    int         sendINFECCResultMessage(INGW_MSG *axp_ingw_msg);
    void        analysisINFEMsg(int an_fd, char *az_ingw_body);    
    void        setIngwCmdFuncList();
    int         callBackCmdFunc(char ac_cmd, INGW_MSG* axp_ingw_msg);    
    int         SendVACCINEMsg(INGW_MSG* axp_ingw_msg); // 20220110 VACCINEPASS add
    void        sendRespVACCINEMsg(char *az_ingw_body); // 20220110 VACCINEPASS add
    int         SendSMALLORDERMsg(INGW_MSG* axp_ingw_msg); // 20220127 SMALLORDER add
    void        sendRespSMALLORDERMsg(char *az_ingw_body); // 20220127 SMALLORDER add
    int         SendCALLPAYMsg(INGW_MSG* axp_ingw_msg); // 20220930 CALLPAY add
    void        sendRespCALLPAYMsg(char *az_ingw_body); // 20220930 CALLPAY add



	public:

	INGW_MS_MANAGER();
	~INGW_MS_MANAGER();

	//	int             test_astid;
	LLONG_INT             test_astid;
void InitSession(int nUse1,char* serverAddr1, int nPort1, int nUse2,char* serverAddr2, int nPort2, int asId, char *nAsName,int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer,int nTimeOutTimer,int nTimeoutLbs,int nGap);	

	int	SendMessage(char* az_hdr, char* az_data,int an_msg_type);
  //PPDBSVC MIN 2020.10.20
#ifdef  JSON_INGW_MODE
    void setThresholdPPDBSVC(int an_threshold){ m_nAlarmThreshold = an_threshold; };
#endif

};

#endif

