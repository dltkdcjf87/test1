#ifndef __LS_MANAGER_HEADER__
#define __LS_MANAGER_HEADER__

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
#define LS_SOCKET_EVENT	0x01
#define LS_TIMER_EVENT	0x02

enum {
	LS_NONE_MSG = 0x00, 
	LS_SET_MSG = 0x01, LS_GET_MSG
};

const char* STR_GET_RESPONSE = { "<SetSoIPDongLoc>" };
const char* STR_SET_RESPONSE = { "<GetSoIPDongLoc>" };
const char* STR_LOCDONG_BEGIN = { "<locDong>" };
const char* STR_LOCDONG_END = { "</locDong>" };
const char* STR_RC_BEGIN = { "<rc>" };
const char* STR_RC_END = { "</rc>" };
const char* STR_RCMSG_BEGIN = { "<rcmsg>" };
const char* STR_RCMSG_END = { "</rcmsg>" };
const char  LOCDONG_LENGTH = 1;
const char  RC_LENGTH = 4;
const char  RCMSG_LENGTH = 100;

const char* SET_MSG_FORMAT = { 
"\r\n<?xml version=\"1.0\" encoding=\"euc-kr\"?>\r\n\
<SetSoIPDongLoc>\r\n\
<odate>%s</odate>\r\n\
<oid>%s</oid>\r\n\
<pSAID>%s</pSAID>\r\n\
<telUri>%s</telUri>\r\n\
<hDongCode>%s</hDongCode>\r\n\
</SetSoIPDongLoc>" };

const char* GET_MSG_FORMAT = { 
"\r\n<?xml version=\"1.0\" encoding=\"euc-kr\"?>\r\n\
<GetSoIPDongLoc>\r\n\
<odate>%s</odate>\r\n\
<telUri>%s</telUri>\r\n\
<IP>%s</IP>\r\n\
</GetSoIPDongLoc>" };


typedef struct _LS_MSG_HEADER
{
	char signature[4];
	int  length;
} LS_MSG_HEADER;

typedef struct _LS_MSG
{
	int nType;
	char psaid[32];
	char teluri[32];
	char dongcode[10];
	char ip[42];
	int board;
	int channel;
	unsigned int callid;
} LS_MSG;

class LS_MANAGER
{
	friend void*    wl_dispatch_thread(void* arg);
	friend void*    wl_select_thread(void* arg);
	friend void*    wl_timer_thread(void* arg);
private:
	LS_MSG*		m_pMsg;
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
//	char		m_strUserId[10];
//	char		m_strPasswd[10];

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
	LS_MANAGER();
	~LS_MANAGER();

	void	Init(char* serverAddr, int nPort, char* userid, char* passwd, int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2);
	int	SendMessage(char* hdr, char* bsid, char* mdn, char* calltype);

#ifdef	_TEST_ONLY
#endif
};
#endif

#endif

