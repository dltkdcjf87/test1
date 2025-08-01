#ifndef __VN_MANAGER_HEADER__
#define __VN_MANAGER_HEADER__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <queue>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <netinet/in.h>

#include "SMP_data.h"
#include "btxbus3.h"
#include "libnet.h"
#include "libcfg.h"
#include "libthread.h"

enum {
	SRM_MSG_ID = 0x6001,
	DGM_MSG_ID = 0xD003,
	SOAP_MSG_ID = 0xD0F0,
	MMCM_MSG_ID = 0xD0F1,
	CLICKCALL_MSG_ID = 0xD0F2,
	CLICKSVC_MSG_ID = 0xD0F3,
	IPHONE_AUTH_ID = 0xD0F4,
	IPHONE_REAUTH_ID = 0xD0F5,
	CENTREX_SMS_ID = 0xD0F6,
	CENTREX_REPWD_ID = 0xD0F7,
	RELAY_MSG_ID = 0xD0FE,
	PINGPONG_MSG_ID = 0xD0FF
};

#ifdef VOIP_070
#define CMD_EXT_CALL 0x0207
#define EVENT_EXT_CALL 0x2207
#else
#define CMD_EXT_CALL 0x0208
#define EVENT_EXT_CALL 0x2208
#endif

#define PARAM_STX 0x01
#define PARAM_ETX 0x02
#define EVENT_HEADER "event=%cevent.%s%c "
#define EVENT_STRPARAM_FORMAT "%s=%c%s%c "
#define EVENT_CHARPARAM_FORMAT "%s=%c%c%c "
#define EVENT_UINTPARAM_FORMAT "%s=%c%u%c "
#define EVENT_INTPARAM_FORMAT "%s=%c%d%c "
#define EVENT_HEXPARAM_FORMAT "%s=%c0x%x%c "

#define SAM_HEAD_SIZE sizeof(SAM_HEAD)
#define MAX_KEY_LEN		64

typedef struct _SAM_HDR {
        short int board;
        short int channel;
        short int id;
        short int reserved;
        unsigned int callid;    
} SAM_HEAD;

using namespace std;

#define SOCKET_EVENT	0x01
#define TIMER_EVENT	0x02

enum {
	NONE_MSG = 0x00, 
	LOGON_MSG = 0x01, ALIVE_MSG, AUTHEN_MSG
};

typedef struct _VN_MSG
{
	char nType;
	char data[32];
	short board;
	short channel;
	unsigned int callid;
} VN_MSG;

class VN_MANAGER
{
	friend void*    vn_dispatch_thread(void* arg);
	friend void*    vn_select_thread(void* arg);
	friend void*    vn_timer_thread(void* arg);
private:
	VN_MSG*		m_pMsg;
	char		m_nCurrentReq;
	queue<int>	m_MsgQueue;	
	cMutex		m_QueueLock;
	cMutex		m_SocketMutex;
	cMutex		m_SelectMutex;
	cMutex		m_TimerMutex;
	cEvent		m_SelectEvent;
	long		m_Timer;
	int		m_sockfd;
	long		m_lastAliveTime;
	int		m_nAliveCount;
	int		m_nMsgId;
	bool		m_bReady;
	bool		m_bSelect;

	unsigned int	m_nAliveTimer;
	int		m_nAliveLimit;
	unsigned char	m_nConnectTimer;

	char		m_strServer[32];
	int		m_nPort;
	char		m_nASId;
	char		m_strUserId[10];
	char		m_strPasswd[10];

	pthread_t	m_DispatchThread;
	pthread_t	m_SelectThread;
	pthread_t	m_TimerThread;

	int		Dispatch_Thread();
	int		Select_Thread();
	int		Timer_Thread();
	int		Event_Dispatch(short event);

	int		InitSocket();
	int		RecvAck();
	int		SendMsg();
	int		ResetConnection();
	int		RecvFail();
	int		SendAlive();

	void		makesendtime(char* strData);

#ifdef	_TEST_ONLY
	void		logprintf(char nDebugLevel, const char *fmt, ...);
#endif

public:
	VN_MANAGER();
	~VN_MANAGER();

	void	Init(char* serverAddr, int nPort, char asId, char* userid, char* passwd, int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer);
	int	SendMessage(char* hdr, char* data);

#ifdef	_TEST_ONLY
#endif
};

#endif

