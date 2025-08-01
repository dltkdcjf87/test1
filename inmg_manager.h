/*****************************************************************
* [ DGM ] version [ V1.0.0 ]                                     * 
*                                                                *
* Copyright ¨Ï [2014] kt corp. All rights reserved.              *
*                                                                *
* This is a proprietary software of kt corp, and you             *
* may not use this file except in compliance with license        *
* agreement with kt corp. Any redistribution or use of           *
* this software, with or without modification shall be           *
* strictly prohibited without prior written approval of kt corp, *
* and the copyright notice above does not evidence any actual    *
* or intended publication of such software.                      *
*****************************************************************/

#ifndef __INGW_MG_MANAGER_HEADER__
#define __INGW_MG_MANAGER_HEADER__

#include "ingw_msg_manager.h"

#define MAX_TOKEN_LEN   128
//#define MAX_TOKEN_LEN   24

using namespace std;

typedef unsigned int UINT;

typedef struct _INMG_MSG
{
	char nType;
	char key[64];
//	char data[256];
	char data[512];
	char sendtime[15];
	short board;
	short channel;
	unsigned int callid;
//	unsigned int tid; //primary key
	LLONG_INT tid;	
}INMG_MSG;

typedef struct _inmg_arsgw_mgr_{
	unsigned int as_tid;
	short board;
        short channel;
	unsigned int callid;
//	unsigned int tid;
	LLONG_INT tid;
	char calling[24+1];
	char sendtime[15];
}INMG_ARSGW_MGR;
#define INMG_ARSGW_MGR_SIZE	sizeof(INMG_ARSGW_MGR)

class INMG_MANAGER
{
	friend void*    inmg_dispatch_thread(void* arg);
	friend void*    inmg_mg_select_thread(void* arg);
	friend void*    inmg_timer_thread(void* arg);
	friend void*    inmg_recv_ack_thread(void* arg);
	friend void*    inmg_alive_check_thread(void* arg);
	friend void*    mg_msg_send_thread(void* arg);
	friend void* 	inmg_ha_check_thread(void* arg);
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
	cMutex      	m_IngwRecvMutex;//mw
	cMutex      	m_IngwSendMutex;//mw
	cEvent		m_SelectEvent;
	cEvent		m_IngwRecvEvent;//mw
	cEvent		m_IngwSendEvent;//mw
	std::map<LLONG_INT,INMG_MSG*> m_Ingw_map;//mw
	std::map<int,INMG_ARSGW_MGR*> m_Ingw_arsgw_map;//mw
	long		m_Timer;
	int		m_sockfd;
	long		m_lastAliveTime;
	int		m_nAliveCount;
	int		m_nMsgId;
	unsigned int  	m_nCallId;
	time_t		m_nTimer_chk;
	int		m_reg_flag; //default=0,ing=1,reg=2;
	int		m_hb_flag; //default=0,ing=1,hb=2;
	int		m_hb_chk_cnt;//min
	unsigned int	m_nAsTid;//min 13.12.10
	unsigned int 	m_nInitAsTid;
	unsigned int 	m_nMaxAsTid;

	bool		m_bReady;
	bool		m_bSelect;
	bool        m_bAlarmFlag;       

	unsigned int	m_nAliveTimer;
	int		m_nAliveLimit;
	unsigned char	m_nConnectTimer;

	char		m_strServer[32];
	int		m_nPort;
	char		m_nASId;
	char		m_strUserId[10];//as service name
	char		m_strPasswd[10];

	pthread_t	m_DispatchThread;
	pthread_t	m_SelectThread;
	pthread_t	m_TimerThread;
	pthread_t	m_MsgSendThread;
	pthread_t   	m_RecvAckThread;
	pthread_t   	m_AliveChkThread;
	pthread_t   	m_HAChkThread;

	INGW_MSG_MANAGER	m_ingw_msg_mgr;
 
	int     	SendMsg_Thread();
	int		Dispatch_Thread();
	int		Select_Thread();
	int		Timer_Thread();

	void		Event_Display(char ac_event,int ac_type);
	int		InitSocket();
	void 		regSvcRequest();
	int		RecvAck();
	int		SendMsg(INMG_MSG* apVnMsg);
	int		ResetConnection();
	int		RecvFail(INMG_MSG* aVNMsg,int aType);
	int		SendAlive();
	int 	HACheak();

//add hwang
	void		RespHBMsg(char *az_ingw_body);

	void        ReqChannelALLOC(REQ_INGW_REROUTING*);//14.12.31TEST
    int         analysisReqReroutingMsg(INGW_FP_HEADER *axp_ingw_header,char *az_ingw_body);//minwoo 15.01.
	int 		sendResMsgPBReq(INMG_MSG* axp_ingw_msg);//minwoo 15.01.
	int 		sendErrResMsgPBReq(char *az_calling,char *az_seq, char *az_comm_seq);
	int 		SetSmsTextLen(char *az_sms_text_len,int an_len);//minwoo.15.02
	int 		sendSmsMessage(INMG_MSG* axp_ingw_msg);

	//CCGENESYSGW MIN 2015.10.20
	void 		analysisSrMsg(char *az_ingw_body);
	int 		sendSRCmd1Message(INMG_MSG* axp_ingw_msg);
	int 		sendSRCmd10Message(INMG_MSG* axp_ingw_msg);
	int 		sendSRCmd11Message(INMG_MSG* axp_ingw_msg);
	int 		sendSRCmd12Message(INMG_MSG* axp_ingw_msg);
	int 		sendSRCmd3Message(INMG_MSG* axp_ingw_msg);

        void            analysisVDSMsg(char *az_ingw_body);
	int             sendVDSCmd1Message(INMG_MSG *axp_ingw_msg);
	int             sendVDSCmd7Message(INMG_MSG *axp_ingw_msg);



	int		StrTok(char *aCmd,char (*str)[MAX_TOKEN_LEN],char *aDelim);
	int		StrTok2(char *aCmd,char (*str)[CTN_MAX_LEN],char *aDelim);
	void 		makeSendTime(char* az_time);//min
	time_t 		convStringToTime(char *aDateTime);//min
	time_t 		getDiffTime(char *aDateStart, char *aDateEnd);//min
	INMG_MSG* 	getFindIngwMsg(LLONG_INT an_tid);	//min
	INMG_MSG* 	getFindIngwMsg2(LLONG_INT an_tid);	//min
	void 		delIngwMsg(LLONG_INT an_tid);
	int	 	getFindTimeOutIngwMsg();//min
	void 		printIngwMsg();//min
	int 		addIngwMsg(LLONG_INT an_tid,INMG_MSG *axp_ingw_msg);//min
	void 		removeIngwMsg();//min
	void 		sendTimeoutMsg(INMG_MSG *axp_ingw_msg);
	
	void 		setAsTid(int an_as_type);//13.12.18
	UINT 		getInitAsTid();//13.12.18
	UINT 		getMaxAsTid();//13.12.18
	UINT 		getAsTid();//13.12.18
	int 		checkClient(char *az_client);

    int     readDataSize(int an_fd, char *az_read_buf,int an_read_size);//2020.10.29 MIN
	int		readSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec);//min
	int		readSocketFd(int an_fd, char *az_read_buf,int an_header_size);//min
	void 		socketClose();
    int 		ReleaseConnectAlarm(void);
	int 		RegisterConnectAlarm(void);

public:
	INMG_MANAGER();
	~INMG_MANAGER();
	
//	int             test_astid;
	LLONG_INT             test_astid;
	int	INMG_HB_STATUS;
	void	Init(char* serverAddr, int nPort, int asId, char *nAsName, int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer,int nTimeOutTimer,int nTimeoutLbs,int nGap);

	int	SendMessage(char* az_hdr, char* az_data, int an_msg_type, char* az_key);

};

#endif

