#ifndef __CDGW_MANAGER_HEADER__
#define __CDGW_MANAGER_HEADER__


/*Msg Type*/
#define REQ_LOGIN				0x01
#define RESP_LOGIN				0x02
#define REQ_HEARTBEAT			0x03
#define RESP_HEARTBEAT			0x04
#define REQ_SAMPLING_HISTORY	0x05
#define RESP_SAMPLING_HISTORY	0x06
#define REQ_RECODING_HISTORY    0X07
/*Session Status*/
#define DISCONNECT_STATUS		0X00
/**/
//#define MAX_SEQ_COUNT	99999
#define MAX_SEQ_COUNT	999
#define MAX_RECV_BUF_SIZE	(1024*4)

#define SCHEDULER_OFF       0x00
#define SCHEDULER_ON        0x01
#define MAX_EVENTTIME_LIST	10

/*String Length*/
#define SVC_LEN	18
#define SEQ_LEN	20
#define ADDR_LEN 16
#define DATE_LEN 15

/*Format*/
//#define SEQ_KEY_FORMAT "%04d%02d%02d%02d%02d%02d%05d"
#define SEQ_KEY_FORMAT "%04d%02d%02d%02d%02d%02d%d%d%03d"
#define TIME_FORMAT "%04d%02d%02d%02d%02d%02d"
#define SP_FILE_FORMAT "%s.sph"
#define SP_FILE_PATH "/home/mcpas/mqueue/dgm/sp_history"

/*Scheduling Type*/
#define HHMM_TYPE 0x01
#define MM_TYPE	  0x02


/*Queue Type*/
#define RQ_TYPE  (int)0x01
#define SQ_TYPE  (int)0x02
/*Queue API*/
#define pushSQueue(d) 	pushQueue(d,SQ_TYPE)
#define pushRQueue(d) 	pushQueue(d,RQ_TYPE)
#define popSQueue()	  	popQueue(SQ_TYPE)
#define popRQueue()	  	popQueue(RQ_TYPE)

#define MAX_REC_CNT  (10)
#define MAX_REC_LEN  (128)
#define DELIM_REC    ";"

typedef struct _cdgw_comm_header CDGW_LOGIN_REQ;
typedef struct _cdgw_comm_header CDGW_HB_REQ;

#pragma pack(push, 1)
typedef struct _cdgw_comm_header{
	char type;
	char as_id;
	char oms_id;
	char svc[SVC_LEN]; 
	char seq[SEQ_LEN]; // YYYYMMDDHHMMSS+5ÀÚ¸®
	int body_len;
}CDGW_COMM_H;

typedef struct _cdgw_login_resp{
	CDGW_COMM_H header;
	int			result;
}CDGW_LOGIN_RESP;

typedef struct _cdgw_sampling_history_req{
	CDGW_COMM_H header;
	int			board;
	int			channel;
	char		sampling_history[];
}CDGW_SP_REQ;

typedef struct _cdgw_recinfo{
    int         nRecNum;
    int         nRecCol;
    char        REC_DATA[MAX_REC_CNT][MAX_REC_LEN];
}REC_INFO;

typedef struct _cdgw_sampling_history_req4rd{
    CDGW_COMM_H header;
    int         board;
    int         channel;
    REC_INFO    Recinfo;
    char        sampling_history[];
}CDGW_SP_REQ4RD;

typedef struct _cdgw_sampling_history_resp{
	CDGW_COMM_H header;
	int			result;
}CDGW_SP_RESP;

#pragma pack(pop)

typedef struct _cdgw_retrans_time{
	char		type;
	int			use;
    int			tm_hour;
    int         tm_min;
}CDGW_RETRANS_TIME;


class CDGW_MANAGER
{
	friend void*    cdgw_session_thread(void* arg);
	friend void*    cdgw_server_thread(void* arg);
	friend void*    server_work_thread(void* arg);
	friend void*    cdgw_client_thread(void* arg);
	friend void*    cdgw_timer_thread(void* arg);
	friend void*    cdgw_retrans_thread(void* arg);
	
	private:

	char m_CdgwIP[ADDR_LEN];
	int  m_cdgwPort;
	int  m_hb_timeout;
	int  m_hb_limit;
	int  m_req_timeout;
	int  m_scheduler_flag;
	int  m_recovery_flag; //20220930 chul add

	int  m_socket;
	int	 m_seq_cnt;

	time_t  m_hb_sendtime;
	int     m_hb_count;
	CDGW_RETRANS_TIME m_retrans_time_list[MAX_EVENTTIME_LIST];	

	pthread_t   m_SessionThread;
	pthread_t   m_ServerThread;
	pthread_t   m_ServerWorkThread;
	pthread_t   m_ClientThread;
	pthread_t   m_TimerThread;
	pthread_t   m_RetransThread;

	cMutex      m_MapMutex;
	cMutex      m_QueueLock;
	cMutex      m_RQueueLock;

	queue<long>  m_MsgQueue;
	queue<long>  m_MsgRQueue;
	map<char*,CDGW_SP_REQ*> m_MsgMap;


	int 	Session_Thread();
	int 	Server_Thread();
	int 	ServerWork_Thread();
	int 	Client_Thread();
	int 	Timer_Thread();
	int 	Retrans_Thread();


	int 	InitSocket();
	int 	InitLoginAuth(int az_fd);
	int 	writeSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec);
	int 	writeSocketFd(int an_fd, char *az_write_buf,int an_len);
	int 	readSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec);
	int 	readSocketFd(int an_fd, char *az_read_buf,int an_header_size);
    int     readDataSize(int an_fd, char *az_read_buf,int an_read_size); //2020.10.27 MIN
	void 	SocketClose();

	char* 	getSequenceKey();
	char* 	getSequenceKey(char* az_seq);
	void 	getCurrentTime(char* az_time);
	time_t 	getDiffTime(char *aDateStart, char *aDateEnd);
	time_t 	convStringToTime(char *aDateTime);
	bool 	getRetransEvent(int an_type,int an_hour, int an_min);
	int     checkSeqkey(char* az_str1,char* az_str2, int an_len);

	void 	pushQueue(long an_msg,int an_type);
	char* 	popQueue(int an_type);
	int 	addMsgMap(char* az_seq,CDGW_SP_REQ* axp_sp_req);
	CDGW_SP_REQ* findMsgMap(char* az_seq);

	FILE* 	createSPHistoryFile(char* az_seq);	
    void    deleteSPHistoryFile(char* az_seq, int an_mode=0); //chul 2022930 an_mode add
	void 	moveSPHistoryFile(char* az_seq);
	int 	readSPHistoryFile(char** az_buffer,char* az_dir, char* az_file);
    void 	createDir();	
    void    createDirV2(int day=0/*default 0*/); //chul 20220930 add
    void    setRecoveryPath(char *path);//2022930 chul add

	public:
	CDGW_MANAGER();
    ~CDGW_MANAGER();	

	void 	InitSession(char* az_server_addr, int an_port, int an_hb_timeout, int an_hb_limit, int an_req_timeout);
//	int		InitSchedulingList(char an_type,int an_hour, int an_min);
    int     InitSchedulingList(int an_scheduler_flag,char an_type,int an_hour, int an_min);
    int     InitRecoveryFlag(int an_recovery_flag); //20220930 chul add
    int     SendMessage(char* az_hdr, char* az_svc,char* az_data);
	int 	SendMessage(char* az_hdr, char* az_svc, char* az_data, int nRecNum, int nRecCol, char* az_recdata);
};

#endif


