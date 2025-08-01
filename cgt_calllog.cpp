#include "DGM_main.h"
#include "cgt_calllog.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5



extern "C"
{
extern unsigned char	g_nSelfId;
void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, char *fmt, ...);
extern void localSleep(int nSec, int nMSec);
extern char	g_strHost[32];
}



#ifdef SRP_MODE
extern char g_nHA_State;
#endif

extern unsigned char    g_nSelfId;
extern unsigned char	g_nASId;




void*    cgt_select_thread(void* arg)
{
	CGT_CALLLOG* ptrManager = (CGT_CALLLOG*)arg;
	ptrManager->Select_Thread();
	return 0;  
}



CGT_CALLLOG::CGT_CALLLOG()
{
	memset(m_szPath, 0, sizeof(m_szPath));
	memset(m_szUploadPath, 0, sizeof(m_szUploadPath));
	pthread_mutex_init(&m_pMutex, NULL);

	// Queue 초기화
	m_callQue.DeleteAll();
}



CGT_CALLLOG::~CGT_CALLLOG()
{
	pthread_mutex_destroy(&m_pMutex);

	// Queue Delete
	m_callQue.DeleteAll();
}



void CGT_CALLLOG::Init(char* pszSavePath,char* pszUploadPath)
{
	//Initialization
	sprintf(m_szPath, "%s", pszSavePath);
	sprintf(m_szUploadPath, "%s", pszUploadPath);
	
	pthread_create(&m_SelectThread, NULL, &cgt_select_thread, (void*)this);
	
}



int CGT_CALLLOG::Select_Thread()
{
	FILE		*pfd;
	time_t 		tmTime;
	struct tm* 	pTm;
	int 		nTempMin;

	char		szFilePath[1024], szFileName[512], szDataBuf[1024];
	CgtCallLog		*pCalllog;


	m_bSaveFlag = false;			
	logprintf(DEBUG_LEVEL1, "CGT_CALLLOG::Select_Thread started...\n");
	while(true)
	{
		// YYYYMMDDhh0000.txt 파일에 저장			
		time(&tmTime);
		pTm = localtime(&tmTime);
		
		
		// 매 5분 주기로 call log를 rename한다...
		if ( (pTm->tm_min % 5) == 0)
		{
			char szCmd[1024];
			
			if (m_bSaveFlag)
			{
	//			sprintf(szCmd, "%s/rename cgt_ f_cgt_ cgt_*",m_szPath);
								// 이전 파일 move
	//			system(szCmd);

				sprintf(szCmd, "mv %s/cgt_* %s",m_szPath,m_szUploadPath);
                system(szCmd);
				logprintf(DEBUG_LEVEL3, "CGT_CALLLOG Move finish!!!\n");
				logprintf(DEBUG_LEVEL3, "%s => %s",m_szPath,m_szUploadPath);
				
				m_bSaveFlag = false;
			}
					
		}else{
			m_bSaveFlag = true;
		}
		
		
		if (g_nHA_State != HA_Active)
		{
			sleep(1);
			continue;
		}
		
		// Queue에서 get_call_log
		if (!m_callQue.IsEmpty())
		{
			pCalllog = m_callQue.Pop();

			nTempMin = pTm->tm_min/5;
			nTempMin = nTempMin*5;

            sprintf(szFileName, "cgt_%s_%d%d_calllog_%04d%02d%02d%02d%02d00.txt",pCalllog->szSvcName, g_nASId,g_nSelfId, pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour,nTempMin);

			sprintf(szFilePath, "%s/%s", m_szPath, szFileName);

			sprintf(szDataBuf, "%s,%s,%s,%s,%s,%d\n",
    				pCalllog->szStartTime,
    				pCalllog->szEndTime,
    				pCalllog->szSubscriber,
    				pCalllog->szCaller,
    				pCalllog->szCalled,
    				pCalllog->cAgree);

		
			// open file
			pfd = fopen(szFilePath, "a");

			// write
			fwrite(szDataBuf, sizeof(char), strlen(szDataBuf), pfd);

			// close file
			fclose(pfd);
			
			logprintf(DEBUG_LEVEL2, "CGT_CALLLOG Insert Caller=%s, Called=%s into %s\n", 
									pCalllog->szCaller,
									pCalllog->szCalled,
									szFileName);
			delete pCalllog;
		}
	}
	
	return(0);
}



int CGT_CALLLOG::Set_CGT_CallLog(char *pSvcName, 
								 char *pStartTime, 
								 char *pEndTime, 
								 char *pSubscriber, 
								 char *pCaller, 
								 char *pCalled, 
								 int  cAgree)
{
	CgtCallLog		*pCalllog;
	
	pCalllog = new CgtCallLog;
	
	memset(pCalllog, 0x00, sizeof(CgtCallLog));
	sprintf(pCalllog->szSvcName, "%s", pSvcName);
	sprintf(pCalllog->szStartTime, "%s", pStartTime);
	sprintf(pCalllog->szEndTime, "%s", pEndTime);
	sprintf(pCalllog->szSubscriber, "%s",pSubscriber);
	sprintf(pCalllog->szCaller, "%s", pCaller);
	sprintf(pCalllog->szCalled, "%s", pCalled);
	pCalllog->cAgree = cAgree;
	
	m_callQue.Push(pCalllog);
}
	
	


