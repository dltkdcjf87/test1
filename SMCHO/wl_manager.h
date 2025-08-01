#ifndef __WL_MANAGER_HEADER__
#define __WL_MANAGER_HEADER__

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

#if 1
#define WL_SOCKET_EVENT	0x01
#define WL_TIMER_EVENT	0x02

enum {
	WL_NONE_MSG = 0x00, 
	WL_LOGIN_MSG = 0x01, WL_ALIVE_MSG, WL_LOGOUT_MSG, WL_QUERY_MSG
};

const char* STR_LOGIN_RESPONSE = { "<LoginResponse>" };
const char* STR_QUERY_RESPONSE = { "<DongCodeResponse>" };
const char* STR_LOGOUT_RESPONSE = { "<LogoutResponse>" };
const char* STR_STATUSCODE_BEGIN = { "<StatusCode>" };
const char* STR_STATUSCODE_END = { "</StatusCode>" };
const char  STATUSCODE_LENGTH = 12;
const char* STR_DONGCODE_BEGIN = { "<DongCode>" };
const char* STR_DONGCODE_END = { "</DongCode>" };
const char  DONGCODE_LENGTH = 10;

const char* LOGIN_MSG_FORMAT = { 
"\r\n<?xml version=\"1.0\" encoding=\"euc-kr\"?>\r\n\
<LoginRequest>\r\n\
<Identifier>%s</Identifier>\r\n\
<Password>%s</Password>\r\n\
</LoginRequest>" };

const char* QUERY_MSG_FORMAT = { 
"\r\n<?xml version=\"1.0\" encoding=\"euc-kr\"?>\r\n\
<DongCodeRequest>\r\n\
<Bsid>%s</Bsid>\r\n\
<Mdn>%s</Mdn>\r\n\
<CallType>%s</CallType>\r\n\
</DongCodeRequest>" };

const char* LOGOUT_MSG_FORMAT = { 
"\r\n<?xml version=\"1.0\" encoding=\"euc-kr\"?>\r\n\
<LogoutRequest>\r\n\
<Identifier>%s</Identifier>\r\n\
<Password>%s</Password>\r\n\
</LogoutRequest>" };

const char* KEEPALIVE_MSG_FORMAT = { 
"\r\n<?xml version=\"1.0\" encoding=\"euc-kr\"?>\r\n\
<KeepAliveRequest>\r\n\
<Time>%s</Time>\r\n\
</KeepAliveRequest>" };

typedef struct _WL_MSG_HEADER
{
	char signature[4];
	int  length;
} WL_MSG_HEADER;

typedef struct _WL_MSG
{
	int nType;
	char bsid[32];
	char mdn[32];
	char calltype[16];
	int board;
	int channel;
	unsigned int callid;
} WL_MSG;

class WL_MANAGER
{
	friend void*    wl_dispatch_thread(void* arg);
	friend void*    wl_select_thread(void* arg);
	friend void*    wl_timer_thread(void* arg);
private:
	WL_MSG*		m_pMsg;
	char		m_nCurrentReq;
	queue<int>	m_MsgQueue;	
	cMutex		m_QueueLock;
	cMutex		m_SocketMutex;
	cMutex		m_SelectMutex;
	cMutex		m_TimerMutex;
	cEvent		m_SelectEvent;
	long		m_Timer;
	long		m_lastAliveTime;
	int		m_nAliveCount;
	unsigned int	m_nMsgId;
	bool		m_bReady;
	bool		m_bSelect;

	unsigned int	m_nAliveTimer;
	int		m_nAliveLimit;
	unsigned char	m_nConnectTimer;
	long		m_nResTimer1;
	long		m_nResTimer2;
	unsigned int	m_nError;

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

	int		GetStatusCode(char* recvBuffer);
	int		GetDongCode(char* recvBuffer, char* dongCode);

	void		makesendtime(char* strData);

#ifdef	_TEST_ONLY
	void		logprintf(char nDebugLevel, char *fmt, ...);
#endif

public:
	WL_MANAGER();
	~WL_MANAGER();

	void	Init(char* serverAddr, int nPort, char* userid, char* passwd, int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2);
	int	SendMessage(char* hdr, char* bsid, char* mdn, char* calltype);

#ifdef	_TEST_ONLY
#endif
};
#endif

#endif

