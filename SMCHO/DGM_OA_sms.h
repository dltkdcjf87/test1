#ifndef __SM_MANAGER_HEADER__
#define __SM_MANAGER_HEADER__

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
#include <dirent.h>
#include <netinet/in.h>
//add by SH, catchcall SN, callback data -> map
#include <map>

#include "xref.h"
#include "vn_manager.h"
#include "ISMC_data.h"
#include "AVPTools.h"

using namespace std;

#define SM_QUEUE_FILE	"/home/mcpas/mqueue/dgm_queue/SM_Q%s"
#define SM_QUEUE_PATH	"/home/mcpas/mqueue/dgm_queue/"
#define SM_QUEUE_REMOVE	"rm -rf /home/mcpas/mqueue/dgm_queue/SM_Q%s"

#define SM_SOCKET_EVENT	0x01
#define SM_TIMER_EVENT	0x02
#define MAX_REPEAT_COUNT 50

enum {
	SM_NONE_MSG     = 0x00, 
	SM_BIND_MSG_A   = 0x01, 
    SM_BIND_MSG_B, 
    SM_ALIVE_MSG, 
    SM_DELIVER_MSG
};

typedef struct _SM_MSG
{
	char    nType;
	char    from[32];
	char    to[32];
	char    callback[32];
	char    data[200];
	char    SN[16];
    
	char    service[10];        //by SH, service triger 
	short   board;
	short   channel;
	unsigned int    callid;
    // start add by SMCHO 111024
    char    oapiSN[16];         // serial_num... received from OpenAPI Platform
    char    tr_id[64];          // transaction_id
    // end add 111024
} SM_MSG;

typedef struct _DBM_HDR 
{
    int     board;
    int     channel;
    char    dumy[8];
} DBM_HDR;

class SM_MANAGER
{
	friend void *sm_dispatch_thread(void* arg);
	friend void *sm_select_thread(void* arg);
	friend void *sm_timer_thread(void* arg);
private:
	SM_MSG      *m_pMsg;
	char		m_nCurrentReq;
	queue<int>	m_MsgQueue;	
	cMutex		m_QueueLock;
	cMutex		m_SocketMutex;
	cMutex		m_SelectMutex;
	cMutex		m_TimerMutex;
	cEvent		m_SelectEvent;
	long		m_Timer[2];
	int         m_nAliveCount[2];
	long		m_lastAliveTime[2];
	unsigned int	m_nMsgId;
	bool		m_bReady[2];
	bool		m_bSelect;
    
	int         m_nSelectTime;
	unsigned int	m_nAliveTimer;
	int         m_nAliveLimit;
	unsigned char	m_nConnectTimer;
	long		m_nResTimer1;
	long		m_nResTimer2;
	unsigned int	m_nError;
    
	char		m_strSQL[1024];
	char		m_strServer_A[32];
	char		m_strServer_B[32];
	int         m_nPort;
	char		m_strTID[8];
	char		m_strUserId_A[10];
	char		m_strPasswd_A[10];
	char		m_strUserId_B[10];
	char		m_strPasswd_B[10];
    
	pthread_t	m_DispatchThread;
	pthread_t	m_SelectThread;
	pthread_t	m_TimerThread;
    
	map<string, string> sMap;
	map<string, string>::iterator cc_Map;
    
	int		Dispatch_Thread();
	int		Select_Thread();
	int		Timer_Thread();
	int		Event_Dispatch(int nSide, short event);
    
	int		InitSocket(int nSide);
	int		RecvAck(int nSide);
	int		SendMsg();
	int		SendCDR(ISMC_REPORT *pREPORT);
	int		ResetConnection(int nSide);
	int		RecvFail();
	int		SendAlive();
	int		SaveToFile(SM_MSG *newMsg);
    
    //	void    makesendtime(char* strData);
    
public:
	SM_MANAGER();
	~SM_MANAGER();
    
	void	Init(char* serverAddr1, char* serverAddr2, int nPort, char* aTID, 
                 char* userid, char* passwd, char* userid2, char* passwd2, int nSelectTime,
                 int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer, int nResTimer1, int nResTimer2);
	void	Suspend();
	void	Resume();
	int     SendMessage(char* hdr, char* from, char* to, char* callback, char* data, char* service);
	int     ReloadQueue();
    
    // start Add by SMCHO 111024
    void    SendReportACK_toISMC(int nSide, int result);
    void    CheckOpenApiSMSandDeleteFile(char *SN);
    int     SendMessage_OAPI(char *from, char *to, char *callback, char *data, char *oapiSN);
    // end 111024
};


extern unsigned char	g_nASId;
extern unsigned char	g_nSelfId;
extern unsigned int     g_stsBind_Req;
extern unsigned int     g_stsBind_Success;
extern unsigned int     g_stsBind_Fail;
extern unsigned int     g_stsDeliver_Req;
extern unsigned int     g_stsDeliver_Success;
extern unsigned int     g_stsDeliver_Fail;
extern unsigned int     g_stsReport_Success;
extern unsigned int     g_stsReport_Invalid;
extern unsigned int     g_stsReport_Poweroff;
extern unsigned int     g_stsReport_Hidden;
extern unsigned int     g_stsReport_TermFull;
extern unsigned int     g_stsReport_Etc;


extern void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, const char *fmt, ...);
extern void send_sql(char* strSQL);
extern void localSleep(int nSec, int nMSec);

#endif      //__SM_MANAGER_HEADER__

