#ifndef __ACC_CALLLOG_HEADER__
#define __ACC_CALLLOG_HEADER__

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
	char	szTime[24];			// time	YYYYMMDDhhmmss
	char	szASid[10];			// as_id	AS 신호점(4자리 숫자)
	char	szCallResult[10];	// call_result	호처리 결과코드
	char	szSSWid[10];		// ssw_id	SSW 신호점
	char	szMSid[10];			// ms_id	MS 신호점
	char	szCallType[10];		// call_type	call type
	char	szCaller[24];		// caller_num	발신번호
	char	szCalled[24];		// called_num	착신번호
} CallLog;

class ACC_CALLLOG
{
	friend void*    acc_select_thread(void* arg);

private:
	pthread_t	m_SelectThread;
	int			Select_Thread();

	bool		m_bSaveFlag;
	char		m_szPath[512];
	char		m_szUploadPath[512];
	char		m_szCurFileName[512];
	
	CQueueBase<CallLog *> m_callQue;

	pthread_mutex_t 	m_pMutex;
	
protected:
	void LBSLock() 		{	pthread_mutex_lock(&m_pMutex); 		}
	void LBSUnlock() 	{	pthread_mutex_unlock(&m_pMutex); 	}
	
public:
	ACC_CALLLOG();
	~ACC_CALLLOG();

	void		Init(char* pszSavePath, char *pszUploadPath);
	int 		Set_ACC_CallLog(char *pTime, 
								char *pAS_id, 
								char *pCall_result, 
								char *pSSW_id, 
								char *pMS_id, 
								char *pCall_type, 
								char *pCaller, 
								char *pCalled);
};

#endif	//__ACC_CALLLOG_HEADER__

