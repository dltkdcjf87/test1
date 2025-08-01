#ifndef __IPHONE_MANAGER_HEADER__
#define __IPHONE_MANAGER_HEADER__

#include <openssl/ssl.h>
#include <errno.h>
#include <sys/types.h>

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
#include <netinet/tcp.h>
#include <netdb.h>

#include "vn_manager.h"
#include "xref.h"


//#define HOST            "17.149.34.140:2195"
#define KEYFILE         "./certificate/ktcert.pem"
#define CALIST          "./certificate/ca.pem"
//#define PASSWORD        "pass00"

#define TOKEN_LENGTH    32
#define MAX_PAYLOAD     256


using namespace std;

#if 1
#define IPHONE_SOCKET_EVENT	0x01
#define IPHONE_TIMER_EVENT	0x02

enum {
	IPHONE_NONE_MSG = 0x00, 
	IPHONE_ALIVE_MSG, IPHONE_CID_MSG, IPHONE_END_MSG
};

typedef struct _IPHONE_MSG_RES
{
	char resultCode[4];
} IPHONE_MSG_RES;

typedef struct _IPHONE_MSG
{
	int nType;
	char cid[12];
	char phoneno[12];
	char token[180];
	char qookme[82];
	int asid;
	int board;
	int channel;
	unsigned int callid;
} IPHONE_MSG;

#ifdef _WIN32
#pragma pack(1)
#endif
typedef struct {
        unsigned char cmd;
        unsigned short token_length;
        unsigned char token[TOKEN_LENGTH];
        unsigned short payload_length;
        unsigned char payload[MAX_PAYLOAD];
        // 여기서부터는 편의를 위한 정보
        unsigned int activeLength;
}
#ifdef __GNUC__
__attribute__((__packed__))
#endif
PACKET;


class IPHONE_MANAGER
{
	friend void*    iphone_dispatch_thread(void* arg);
	friend void*    iphone_select_thread(void* arg);
	friend void*    iphone_timer_thread(void* arg);
private:
	BIO*		sbio;
	SSL* 		ssl;
	SSL_CTX* 	ctx;
	IPHONE_MSG*	m_pMsg;
	char		m_nCurrentReq;
	queue<int>	m_MsgQueue;	
	cMutex		m_QueueLock;
	cMutex		m_SocketMutex;
	cMutex		m_SelectMutex;
	cMutex		m_TimerMutex;
	cEvent		m_SelectEvent;

	unsigned int	contextNO;

	long		m_Timer;
	long		m_lastAliveTime;
	int		m_nAliveCount;
	unsigned int	m_nMsgId;
	bool		doReset;
	bool		m_bIPHONEReady;
	bool		m_bSelect;
	int		m_sockfd;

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
	void		logprintf(char nDebugLevel, char *fmt, ...);
#endif

public:

	IPHONE_MANAGER();
	~IPHONE_MANAGER();

	void	Init(char* serverHost, char* passwd, int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2);
	int 	SendMessage(char* hdr, char* cid, char* phoneno, char* token, char* qookme, int asid);
	int     SendMessage2(char* hdr, char* cid, char* phoneno, char* token);

#ifdef	_TEST_ONLY
#endif
};
#endif

#endif

