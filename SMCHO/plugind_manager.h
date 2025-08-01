#ifndef __PLUGIND_MANAGER_HEADER__
#define __PLUGIND_MANAGER_HEADER__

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


#include "plugind_parser.h"


#define	MAX_PLUGIND_MSG_BUFFER		4096
#define MAX_PLUGIND_RECV_BUFFER		MAX_PLUGIND_MSG_BUFFER*2000


#define FMT_infoReq_MSG	"plugin://LBSCGW.%s/infoReq?calledPartyNo=%s&callingPartyNo=%s&endTime=%s&extInt=0&option1=0&option2=0&scpConnectionId=7&serviceKey=18&sessionId=%s&startTime=%s\n"
//#define FMT_infoReq_MSG	"plugin://LBSCGW.%s/infoReq?calledPartyNo=%s&callingPartyNo=%s&endTime=%s&extInt=0&option1=0&option2=12&scpConnectionId=7&serviceKey=18&sessionId=%s&startTime=%s\n"


class PLUGIND_MANAGER
{
	friend void*    plugind_select_thread(void* arg);

private:
	int			m_sockfd;
	bool		m_bConnFlag;
	
	cMutex		m_CountLock;
	int			m_nCounter;
	
	char		m_strServer[32];
	int			m_nPort;
	char		m_strHostName[32];

	int			m_nEndPointer;
	char		m_szRecvMsgBuf[MAX_PLUGIND_RECV_BUFFER];
	
	
	pthread_t	m_SelectThread;
	int			Select_Thread();

	int			InitSocket();
	int 		CloseConnection();
	int 		ResetConnection();
	int 		RecvMsg(void);
	int 		MakeSessionID(char *pszSessionID, SAM_HEAD *precHEAD);
	int 		ParseSessionID(char *pszSessionID, short &nBoard, short &nChannel, unsigned int &nCallID);

	int 		ProcInfoResp(CMdParser *pPar);

public:
	PLUGIND_MANAGER();
	~PLUGIND_MANAGER();

	void		Init(char* pszServerAddr, int nPort, char *pszHostName);
	int 		SendLBSReq(SAM_HEAD *precHEAD, char *pszSubNum, char *pszReqNum);
};

#endif

