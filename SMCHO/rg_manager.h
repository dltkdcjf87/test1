#ifndef __RG_MANAGER_HEADER__
#define __RG_MANAGER_HEADER__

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
#define RG_SOCKET_EVENT	0x01
#define RG_TIMER_EVENT	0x02

enum {
	RG_NONE_MSG = 0x00, 
	RG_ALIVE_MSG, RG_QUERY_MSG, RG_REG_MSG
};


#if 0
const char RINGOGW_RINGID[64] = "name=\"ringID\" xsi:type=\"xsd:string\">";
const char RINGOGW_RESULT[64] = "name=\"resultCode\" xsi:type=\"xsd:string\">";
const char RINGOGW_RINGID_END[64] = "</rw:member>";
const char RINGOGW_RESULT_END[64] = "</rw:member>";
const int RINGOGW_RINGID_LENGTH = 37;
const int RINGOGW_RESULT_LENGTH = 40;

const char *RINGOGW_MSG_FORMAT = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\
<rw:sequence rw:count=\"1\" rw:element-type=\"rw:object\"\r\n\
     xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"\r\n\
     xmlns:xsi=\"http://www.w3.org/1999/XMLSchema-instance\"\r\n\
     xmlns:rw=\"http://www.roguewave.com/xmlstream\">\r\n\
     <rw:seq-element rw:pos=\"0\">\r\n\
       <rw:object rw:class=\"RingIDReq\" ID=\"I1\">\r\n\
         <rw:member rw:name=\"hostID\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
         <rw:member rw:name=\"svcID\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
         <rw:member rw:name=\"subnb\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
         <rw:member rw:name=\"callingNb\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
         <rw:member rw:name=\"ringType\" xsi:type=\"xsd:string\">%s</rw:member>\r\n\
       </rw:object>\r\n\
    </rw:seq-element>\r\n\
</rw:sequence>";
#endif

typedef struct _RG_MSG_HEADER
{
        char op_code[4];
        char sender[4];
        char receiver[4];
	char contextID[20];
        char length[4];
} RG_MSG_HEADER;

typedef struct _RG_REG_RES
{
	RG_MSG_HEADER header;
	char resultcode[4];
} RG_REG_RES;

typedef struct _RG_SERVICE_REQ
{
	RG_MSG_HEADER header;
	char subsNo[20];
	char callingNo[20];
} RG_SERVICE_REQ;

typedef struct _RG_SERVICE_RES
{
	RG_MSG_HEADER header;
	char resultCode[4];
	char subsNo[20];
	char RingoID[48];
} RG_SERVICE_RES;

typedef struct _RG_MSG
{
	int nType;
	char hostID[32];
	char subnb[32];
	char callingNb[32];
	int board;
	int channel;
	unsigned int callid;
} RG_MSG;

class RG_MANAGER
{
	friend void*    rg_dispatch_thread(void* arg);
	friend void*    rg_select_thread(void* arg);
	friend void*    rg_timer_thread(void* arg);
private:
	RG_MSG*		m_pMsg;
	char		m_nCurrentReq;
	char 		contextID[21];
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
	bool		m_bRGReady;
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
	char		m_strPasswd[10];

	char		m_strServerID[5];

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
	int		SendReg();

	int		GetStatusCode(char* recvBuffer);
	int		GetRingID(char* recvBuffer, char* ringID);

	void		makesendtime(char* strData);

#ifdef	_TEST_ONLY
	void		logprintf(char nDebugLevel, char *fmt, ...);
#endif

public:
	RG_MANAGER();
	~RG_MANAGER();

	void	Init(char* serverAddr, int nPort, int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2, char* serverID);
	int	SendMessage(char* hdr, char* svcID, char* subnb, char* callingNb, char* ringType);

#ifdef	_TEST_ONLY
#endif
};
#endif

#endif

