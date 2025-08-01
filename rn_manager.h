#ifndef __RN_MANAGER_HEADER__
#define __RN_MANAGER_HEADER__

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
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

#include "RNSP_data.h"
#include "vn_manager.h"
#include "xref.h"

using namespace std;

#if 1
#define RN_SOCKET_EVENT	0x01
#define RN_TIMER_EVENT	0x02

enum {
	RN_NONE_MSG = 0x00, 
	RN_BIND_MSG = 0x01, RN_PINGPONG_MSG, RN_QUERY_MSG, RN_REL_MSG, RN_ERR_MSG
};

typedef struct _RN_MSG
{
	char nType;
	char data[32];
	short board;
	short channel;
	unsigned int callid;
} RN_MSG;

class RN_MANAGER
{
	friend void*    rn_dispatch_thread(void* arg);
	friend void*    rn_select_thread(void* arg);
	friend void*    rn_timer_thread(void* arg);
private:
	RN_MSG*		m_pMsg;
	char		m_nCurrentReq;
	queue<long>	m_MsgQueue;	
	cMutex		m_QueueLock;
	cMutex		m_SocketMutex;
	cMutex		m_SelectMutex;
	cMutex		m_TimerMutex;
	cEvent		m_SelectEvent;
	long		m_Timer;
	long		m_lastAliveTime;
	int		m_nAliveCount;
	unsigned int	m_nSID;
	unsigned int	m_nMsgId;
	bool		m_bReady;
	bool		m_bSelect;
	bool		m_bTimeout;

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
	int		SendERR();
	int		ResetConnection();
	int		RecvFail();
	int		SendAlive();

	void		makesendtime(char* strData);

#ifdef	_TEST_ONLY
	void		logprintf(char nDebugLevel, char *fmt, ...);
#endif

public:
	RN_MANAGER();
	~RN_MANAGER();

	void	Init(char* serverAddr, int nPort, char asId, char* userid, char* passwd, int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2);
	int	SendMessage(char* hdr, char* data);

#ifdef	_TEST_ONLY
#endif
};
#endif

#endif

