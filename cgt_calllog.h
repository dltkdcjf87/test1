#ifndef __CGT_CALLLOG_HEADER__
#define __CGT_CALLLOG_HEADER__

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

#include "de_queue.h"

using namespace std;


typedef struct {
	char	szSvcName[8];			// time	YYYYMMDDhhmmss
	char	szStartTime[24];			// time	YYYYMMDDhhmmss
	char	szEndTime[24];			// time	YYYYMMDDhhmmss
	char	szSubscriber[14];			// time	YYYYMMDDhhmmss
	char	szCaller[24];		// caller_num	발신번호
	char	szCalled[24];		// called_num	착신번호
    int    cAgree;
}CgtCallLog;

class CGT_CALLLOG
{
	friend void*    cgt_select_thread(void* arg);

private:
	pthread_t	m_SelectThread;
	int			Select_Thread();

	bool		m_bSaveFlag;
	char		m_szPath[512];
	char		m_szUploadPath[512];
	
	CQueueBase<CgtCallLog *> m_callQue;

	pthread_mutex_t 	m_pMutex;
	
protected:
	void LBSLock() 		{	pthread_mutex_lock(&m_pMutex); 		}
	void LBSUnlock() 	{	pthread_mutex_unlock(&m_pMutex); 	}
	
public:
	CGT_CALLLOG();
	~CGT_CALLLOG();

	void		Init(char* pszSavePath,char* pszUploadPath);
	int			Set_CGT_CallLog(char *pSvcName,
                                 char *pStartTime,
                                 char *pEndTime,    
                                 char *pSubscriber,
                                 char *pCaller,
                                 char *pCalled,   
                                 int  cAgree);
};

#endif	//__CGT_CALLLOG_HEADER__

