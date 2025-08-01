
#ifndef __CLI_SOCK_H__
#define __CLI_SOCK_H__

//----  TYPE DEFINE  ----
typedef unsigned char   BYTE;
typedef unsigned short  WORD;
typedef unsigned int    LONG;

#pragma pack(push,1) 
typedef struct _packet_header_{
	unsigned short	Length;
	unsigned short	SockFd;
	unsigned short	MsgID;
	BYTE	AsEmsID;
	BYTE	SvrID;
	BYTE	ModuleID;
	BYTE	Mode;
	BYTE	indxNum;
	BYTE	reserved;
}PACKET_HEADER;
#define PACKET_HEADER_SIZE	sizeof(PACKET_HEADER)

///// S -> C ////////////////
typedef struct _packet_state_{
	BYTE	aPharse;
	BYTE	Role;
}PACKET_STATE;
#define PACKET_STATE_SIZE	sizeof(PACKET_STATE)

typedef struct _packet_resource_{
	int		CPU;
	int		MEM;
	int		Network;
	int		Disk;
	unsigned short	ChUse;
	unsigned short	ChPer;
	int		LogTime;
	char	ChBlocked;
	BYTE	cpulevel;
	BYTE	memlevel;
	BYTE	disklevel;
	BYTE	channellevel;
	BYTE	sessionlevel;
	int	sessionCnt;
	int	tableUseAvg;
	BYTE	reserved[2];

}PACKET_RESOURCE;
#define PACKET_RESOURCE_SIZE	sizeof(PACKET_RESOURCE)

typedef struct _packet_alarm_{
	int		AlarmPhase;
	int		AlarmCode;
	int		LogTime;
	char	AlarmDesc[256];
	BYTE	MaskingOn;
	BYTE	ChassisNum;
	unsigned short	PortNum;
	unsigned short	CriticalCnt;
	unsigned short	MajorCnt;
	unsigned short	MinorCnt;
	unsigned short	WarningCnt;
	unsigned short	FaultCnt;
	unsigned short	MaskingCnt;
	unsigned short	RedunCnt;
}PACKET_ALARM;
#define PACKET_ALARM_SIZE	sizeof(PACKET_ALARM)
typedef struct _rebuilding_info_{
	int	LogTime;
	BYTE	alarmLevel;
	char	content[256];
}REBUILDING_INFO;
#define REBUILDING_INFO_SIZE	sizeof(REBUILDING_INFO)

typedef struct _packet_resourcetop_info_{
	char	Data[1024];
}PACKET_RESOURCETOP_INFO;
#define PACKET_RESOURCETOP_INFO_SIZE	sizeof(PACKET_RESOURCETOP_INFO)

typedef struct _packet_table_info_{
	char    Data[1024];
}PACKET_TABLE_INFO;
#define PACKET_TABLE_INFO_SIZE	sizeof(PACKET_TABLE_INFO)

typedef struct _service_channel_item_{
	char	ServiceKey[16];
	char	ServiceName[32];
	unsigned int	TotalChannel;
	unsigned int	BusyChannel;
	unsigned int	TotalUsage;
	unsigned int	TotalSuccess;
	BYTE	Flag;
}SVC_CHANNEL_ITEM;
#define SVC_CHANNEL_ITEM_SIZE 	sizeof(SVC_CHANNEL_ITEM)

typedef struct _packet_service_channel_{
	unsigned int		IsReady;
	unsigned int		CPS;
	unsigned int		TotalChannel;
	unsigned int		BusyChannel;
	unsigned int		Count;
	SVC_CHANNEL_ITEM	item[5];
}PACKET_SERVICE_CHANNEL;
#define	PACKET_SERVICE_CHANNEL_SIZE		sizeof(PACKET_SERVICE_CHANNEL)

typedef struct _packet_admin_login_result_{
	char	Level;
}PACKET_ADMIN_LOGIN_RESULT;
#define	PACKET_ADMIN_LOGIN_RESULT_SIZE	sizeof(PACKET_ADMIN_LOGIN_RESULT)

typedef struct _packet_mmc_{
	BYTE	color;
	char	msg[255];
}PACKET_MMC;
#define PACKET_MMC_SIZE	sizeof(PACKET_MMC)

typedef struct _trace_response_{
	unsigned short	type;
	unsigned short	responseCode;
	unsigned short	Direction;
	int				msgCount;
	char			From[32];
	char			To[32];
}TRACE_RESPONSE;
#define	TRACE_RESPONSE_SIZE	sizeof(TRACE_RESPONSE)

typedef struct _trace_list_res_item{
    int 	index;
    char    From[32];
    char    To[32];
    int 	max;
    int 	count;
}TRACE_LIST_RES_ITEM;
#define TRACE_LIST_RES_ITEM_SIZE	 sizeof(TRACE_LIST_RES_ITEM)

typedef struct _trace_list_response_{
	int	count;
	TRACE_LIST_RES_ITEM item[10];
}TRACE_LIST_RESPONSE;
#define TRACE_LIST_RESPONSE_SIZE	sizeof(TRACE_LIST_RESPONSE)

typedef struct _overload_reject_{
	BYTE	alarmLevel;
	BYTE	reason;
}OVERLOAD_REJECT;
#define OVERLOAD_REJECT_SIZE	sizeof(OVERLOAD_REJECT)

typedef struct _chn_stat_item_{
    char            targetDate[10];
    unsigned int    TotalUsage;
    unsigned int    TotalSuccess;
}CHN_STAT_ITEM;
#define CHN_STAT_ITEM_SIZE  sizeof(CHN_STAT_ITEM)

typedef struct _packet_channel_statics_{
    char            ServiceKey[16];
    unsigned int    Count;
    CHN_STAT_ITEM   item[100];
}PACKET_CHANNEL_STATICS;
#define PACKET_CHANNEL_STATICS_SIZE sizeof(PACKET_CHANNEL_STATICS)

/////////////////////////////////////////////

/////// C -> S ////////////////////////////
typedef struct _packet_req_admin_login_{
	char	UserID[32];
	char	PassWord[32];
}PACKET_REQ_ADMIN_LOGIN;
#define PACKET_REQ_ADMIN_LOGIN_SIZE	sizeof(PACKET_REQ_ADMIN_LOGIN)

typedef struct _packet_req_module_control_{
	BYTE	Type;	
	BYTE	Mode;
}PACKET_REQ_MODULE_CONTROL;
#define PACKET_REQ_MODULE_CONTROL_SIZE	sizeof(PACKET_REQ_MODULE_CONTROL)

typedef struct _packet_req_resource_{
	BYTE	Type;
}PACKET_REQ_RESOURCE;
#define	PACKET_REQ_RESOURCE_SIZE	sizeof(PACKET_REQ_RESOURCE)

typedef struct _packet_req_block_{
	BYTE	Type;
	BYTE	Mode;
	char	ServiceKey[64];
}PACKET_REQ_BLOCK;
#define	PACKET_REQ_BLOCK_SIZE	sizeof(PACKET_REQ_BLOCK)

typedef struct _trace_request_{
	unsigned short	type;
	int				msgCount;
	char			from[32];
	char			to[32];
}TRACE_REQUEST;
#define	TRACE_REQUEST_SIZE	sizeof(TRACE_REQUEST)

typedef struct _top_req_5_{	
	BYTE	type;
}TOP_REQ_5;
#define	TOP_REQ_5_SIZE	sizeof(TOP_REQ_5)

typedef struct _packet_req_traffic_{
	char	ServiceKey[16];
	BYTE	type;
	char	from[10];
	char	to[10];
}PACKET_REQ_TRAFFIC;
#define PACKET_REQ_TRAFFIC_SIZE	sizeof(PACKET_REQ_TRAFFIC)
//////////////////////////////////////////////

typedef struct _req_traffic_msg_{
	PACKET_HEADER 		header;
	PACKET_REQ_TRAFFIC  body;
}REQ_TRAFFIC_MSG;
#define REQ_TRAFFIC_MSG_SIZE	sizeof(REQ_TRAFFIC_MSG)

typedef struct _test_msg_{
	PACKET_HEADER           header;
	PACKET_SERVICE_CHANNEL  body;
}T_MSG;

typedef struct _test_msg2_{
    PACKET_HEADER           header;
    PACKET_CHANNEL_STATICS  body;
}T_MSG2;

typedef struct _test_msg3_{
    PACKET_HEADER           header;
    PACKET_RESOURCE  		body;
}T_MSG3;

#pragma pack(pop)

int cliSockFdConnect(char *az_ip, int an_port);
int cliSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec);
int cliSockFdRead(int an_fd,char *az_read_buf,int an_maxsize);
int cliSockFdReadTimeWait( int an_sock,char  *azp_buff, int an_buff_leng,int an_timeout_sec,int an_timeout_usec);

#endif
