#include "DGM_main.h"
#include "acc_calllog.h"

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




void*    acc_select_thread(void* arg)
{
	ACC_CALLLOG* ptrManager = (ACC_CALLLOG*)arg;
	ptrManager->Select_Thread();
	return 0;  
}



ACC_CALLLOG::ACC_CALLLOG()
{
	memset(m_szCurFileName, 0, sizeof(m_szCurFileName));
	memset(m_szPath, 0, sizeof(m_szPath));
	memset(m_szUploadPath, 0, sizeof(m_szUploadPath));
	pthread_mutex_init(&m_pMutex, NULL);

	// Queue 초기화
	m_callQue.DeleteAll();
}



ACC_CALLLOG::~ACC_CALLLOG()
{
	pthread_mutex_destroy(&m_pMutex);

	// Queue Delete
	m_callQue.DeleteAll();
}



void ACC_CALLLOG::Init(char* pszSavePath, char *pszUploadPath)
{
	//Initialization
	sprintf(m_szPath, "%s", pszSavePath);
	sprintf(m_szUploadPath, "%s", pszUploadPath);
	
	pthread_create(&m_SelectThread, NULL, &acc_select_thread, (void*)this);
	
}



int ACC_CALLLOG::Select_Thread()
{
	FILE		*pfd;
	time_t 		tmTime;
	struct tm* 	pTm;

	char		szFilePath[1024], szFileName[512], szDataBuf[1024];;
	CallLog		*pCalllog;


	m_bSaveFlag = false;			
	logprintf(DEBUG_LEVEL1, "ACC_CALLLOG::Select_Thread started...\n");
	while(true)
	{
		// YYYYMMDDhh0000.txt 파일에 저장			
		time(&tmTime);
		pTm = localtime(&tmTime);
		

		if (g_nASId == 0)	// 가좌 (AS15)
			sprintf(szFileName, "1541_calllog_%04d%02d%02d%02d0000_15%d.txt", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, g_nSelfId);
		else				// 구로 (AS25)
			sprintf(szFileName, "1541_calllog_%04d%02d%02d%02d0000_25%d.txt", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, g_nSelfId);

			
		sprintf(szFilePath, "%s/%s", m_szPath, szFileName);

		if (strlen(m_szCurFileName) == 0)	// 초기화...
			sprintf(m_szCurFileName, "%s", szFileName);
		
		// 매시 0분에 call log를 mv한다...
		if (pTm->tm_min == 0 && strncmp(m_szCurFileName, szFileName, strlen(m_szCurFileName)))
		{
			char	srcPath[1024], dstPath[1024], szCmd[1024];
			
			if (m_bSaveFlag)
			{
				sprintf(srcPath, "%s/%s", m_szPath, m_szCurFileName);
				sprintf(dstPath, "%s/%s", m_szUploadPath, m_szCurFileName);
				sprintf(szCmd, "mv %s %s", srcPath, dstPath);
				
				// 이전 파일 move
				system(szCmd);

				logprintf(DEBUG_LEVEL3, "ACC_CALLLOG Move %s => %s\n", 
										srcPath,
										dstPath);
			}
			
			m_bSaveFlag = false;			
			sprintf(m_szCurFileName, "%s", szFileName);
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

			sprintf(szDataBuf, "%s,%s,%s,%s,%s,%s,%s,%s\n",
					pCalllog->szTime,
					pCalllog->szASid,
					pCalllog->szCallResult,
					pCalllog->szSSWid,
					pCalllog->szMSid,
					pCalllog->szCallType,
					pCalllog->szCaller,
					pCalllog->szCalled);

		
			// open file
			pfd = fopen(szFilePath, "a");

			// write
			fwrite(szDataBuf, sizeof(char), strlen(szDataBuf), pfd);
			m_bSaveFlag = true;			

			// close file
			fclose(pfd);
			
			logprintf(DEBUG_LEVEL2, "ACC_CALLLOG Insert Caller=%s, Called=%s, Result=%s into %s\n", 
									pCalllog->szCaller,
									pCalllog->szCalled,
									pCalllog->szCallResult,
									szFileName);
			delete pCalllog;
		}
	}
	
	return(0);
}



int ACC_CALLLOG::Set_ACC_CallLog(char *pTime, 
								 char *pAS_id, 
								 char *pCall_result, 
								 char *pSSW_id, 
								 char *pMS_id, 
								 char *pCall_type, 
								 char *pCaller, 
								 char *pCalled)
{
	CallLog		*pCalllog;
	
	pCalllog = new CallLog;
	
	memset(pCalllog, 0, sizeof(CallLog));
	sprintf(pCalllog->szTime, "%s", pTime);
	sprintf(pCalllog->szASid, "%s", pAS_id);
	sprintf(pCalllog->szCallResult, "%s", pCall_result);
	sprintf(pCalllog->szSSWid, "%s", pSSW_id);
	sprintf(pCalllog->szMSid, "%s", pMS_id);
	sprintf(pCalllog->szCallType, "%s", pCall_type);
	sprintf(pCalllog->szCaller, "%s", pCaller);
	sprintf(pCalllog->szCalled, "%s", pCalled);
	
	m_callQue.Push(pCalllog);
}
	
	


