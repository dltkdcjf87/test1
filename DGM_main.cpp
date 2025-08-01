#include "DGM_main.h"
#include "DGM_version.h"
#include "DGM_mmc.h"
#ifdef RADIUS_MODE
#include "Radius.h"
#endif
#ifdef ENUM_MODE
#include "enum_manager.h"
extern void* enum_thread(void* arg);
extern int ResolveEnum(char* data, char* strNumber);
#endif

#include <sys/resource.h>

#ifdef VGW_MODE
#include "cc_manager.h"
#endif

#ifdef	AVMS_MODE
#include "AVMS_DB.h"
char g_avmsConnStr[128] = {0,};
#endif

#ifdef XBUSv2
#define DGM	M_BUS_DGM
#define DBM	M_BUS_DBM
#define SCM	M_BUS_SCM
#define SRM_00	M_BUS_SRM
#endif

/*LOG Lolling Funtion add*/
pthread_mutex_t g_log_mutex;


/* 2023122 KDH TEST */
pthread_mutex_t g_simul_cnt_mutex;
int g_simul_cps_cnt = 0;
int g_simul_total_cnt = 0;

/*****************************************************
*      
*      Global Variables
*              
*****************************************************/
unsigned char           g_nSelfId;
unsigned char           g_nASId = 0;

int                     g_nDEBUG_LEVEL = 3;
bool                    g_bDEBUG_DISPLAY = TRUE;
bool                    g_bDEBUG_LOGFILE = TRUE;
bool                    g_bDEBUG_ANSIMODE = TRUE;
/*****************************************************/
char			g_strHSS_IP[16];
unsigned int		g_nHSS_Port;
char			g_strOriginHost[64];
char			g_strOriginRealm[32];
char			g_strDestHost[64];
char			g_strDestRealm[32];
char			g_strHostIP[16];
/*****************************************************/
char			g_strHost[32];
char			g_strEndPoint[64];
char			g_strSCPIP[64];
unsigned int		g_nSCPPort;
unsigned int		g_nSCP_Timeout = 3;
unsigned int		g_nSCP_FailCount = 0;
bool			g_nSCP_SERVER = 2;
/*****************************************************/
char			g_strConfHost[32];
char			g_strConfEndPoint[64];
char			g_strConfIP[64];
unsigned int		g_nConfPort;
unsigned int		g_nConf_Timeout = 3;
/*****************************************************/
char			g_strMM7VASPID[32];
char			g_strMM7VASID[32];
char			g_strMM7Host[32];
char			g_strMM7EndPoint[64];
char			g_strMM7IP[64];
unsigned int		g_nMM7Port;
unsigned int		g_nMM7_Timeout = 3;
/*****************************************************/
char			g_strPS_IP[32];
unsigned int		g_nPS_Port;
unsigned int		g_nPS_Timeout = 3;
/*****************************************************/
char			g_strRadius_IP[32];
unsigned int		g_nRadius_Port;
/*****************************************************/
char                    g_strClickCall[32];
char                    g_strClickSvc[32];
char                    g_strSMS[32];
/*****************************************************/
char			g_strVN_IP[32];
unsigned int		g_nVN_Port = 9409;
unsigned int		g_nVN_ASID = 0;//
char			g_strVN_User[16];
char			g_strVN_Passwd[16];
unsigned int		g_nVN_AliveTimer = 3;//sec
unsigned int		g_nVN_AliveLimit = 3;//repeat
unsigned char		g_nVN_ConnectTimer = 5;//sec
/*****************************************************/
char			g_strRN_IP[32];
unsigned int		g_nRN_Port = 9000;
char			g_strRN_User[16];
char			g_strRN_Passwd[16];
unsigned int		g_nRN_SID = 10;//Server Id
unsigned int		g_nRN_AliveTimer = 3;//sec
unsigned int		g_nRN_AliveLimit = 3;//repeat
unsigned char		g_nRN_ConnectTimer = 5;//sec
unsigned int		g_nRN_ResTimer1 = 3;//sec
unsigned int		g_nRN_ResTimer2 = 5;//sec
/*****************************************************/
char			g_strENUM_LOCAL_IP[32];
unsigned int		g_nENUM_LOCAL_PORT = 50001;
char			g_strENUM_REMOTE_IP[32];
unsigned int		g_nENUM_REMOTE_PORT = 53;
unsigned int		g_nMAX_CONN = 5;
unsigned int		g_nMAX_TRANSC = 1000;
unsigned int		g_nCONN_GROW = 5;
unsigned int		g_nTRANSC_GROW = 100;
unsigned int		g_nRETRANS_INC = 1;
unsigned int		g_nRETRANS_CNT = 2;
void*			g_ENUM_entity;
void*			g_ENUM_connection;
/*****************************************************/
bool                    g_bUseISMC = FALSE;
char			g_strSM_IP1[32];
char			g_strSM_IP2[32];
unsigned int		g_nSM_Port = 9000;
char			g_strSM_User[16];
char			g_strSM_Passwd[16];
char			g_strSM_User2[16];
char			g_strSM_Passwd2[16];
char			g_strSM_TID[16];//TId
int			g_nSM_SelectTime = 2;//sec
unsigned int		g_nSM_AliveTimer = 3;//sec
unsigned int		g_nSM_AliveLimit = 3;//repeat
unsigned char		g_nSM_ConnectTimer = 5;//sec
unsigned int		g_nSM_ResTimer1 = 3;//sec
unsigned int		g_nSM_ResTimer2 = 5;//sec
/*****************************************************/
char			g_strHDHHost[32];
char			g_strHDHEndPoint[64];
char			g_strHDHIP[64];
unsigned int		g_nHDHPort;
unsigned int		g_nHDH_Timeout = 3;
/*****************************************************/
char			g_strWLGW_IP[32];
unsigned int		g_nWLGW_Port = 9000;
char			g_strWLGW_User[16];
char			g_strWLGW_Passwd[16];
unsigned int		g_nWLGW_AliveTimer = 30;//sec
unsigned int		g_nWLGW_AliveLimit = 3;//repeat
unsigned char		g_nWLGW_ConnectTimer = 10;//sec
unsigned int		g_nWLGW_ResTimer1 = 3;//sec
unsigned int		g_nWLGW_ResTimer2 = 3;//sec
/*****************************************************/
char			g_strMMRIHost[64];
char                    g_strMMRIWHost[64];
char			g_strMMRIEndPoint[64];
char			g_strMMRIWEndPoint[64];
char			g_strMMRIIP[64];
char			g_strWMMRIIP[64];
unsigned int		g_nMMRIPort;
unsigned int		g_nWMMRIPort;
unsigned int		g_nMMRI_Timeout = 5;
/*****************************************************/
char                    g_strRG_IP[32];
unsigned int            g_nRG_Port = 9409;
char                    g_strRG_IP2[32];
unsigned int            g_nRG_Port2 = 9409;
unsigned int            g_nRG_AliveTimer = 30;//sec
unsigned int            g_nRG_AliveLimit = 3;//repeat
unsigned char           g_nRG_ConnectTimer = 5;//sec
unsigned int            g_nRG_ResTimer1 = 3;//sec
unsigned int            g_nRG_ResTimer2 = 3;//sec
unsigned int		round_check=0;
/*****************************************************/
char                    g_strLSHost[64];
char                    g_strLSendPoint[64];
char                    g_strLSIP[64];
unsigned int            g_nLSPort;
unsigned int            g_nLS_Timeout = 5;
unsigned int		g_nCILOC_FailCount = 0;
unsigned int		g_nCILOC_SERVER = 2;
/*****************************************************/
char                    g_strIPHONEHost[64];
char                    g_strIPHONEip[64];
char                    g_strasId[10];
//char                    g_strIPHONE_User[16];
//char                    g_strIPHONE_Passwd[16];
unsigned int            g_nIPHONEPort;
unsigned int            g_nIPHONE_AliveTimer = 30;//sec
unsigned int            g_nIPHONE_AliveLimit = 3;//repeat
unsigned char           g_nIPHONE_ConnectTimer = 10;//sec
unsigned int            g_nIPHONE_ResTimer1 = 3;//sec
unsigned int            g_nIPHONE_ResTimer2 = 3;//sec
/*****************************************************/

#ifdef VGW_MODE
/************ Added by hslee, Miraeson ***************/
/*
char                g_strVGW_IP[32];
unsigned int        g_nVGW_Port = 40010;
int                 g_sockfd = -1;
*/
extern char			g_strVGW_IP[];
extern unsigned int g_nVGW_Port;
extern int   		g_sockfd;
fd_set              g_readSet, g_writeSet;
/*****************************************************/
#endif


#ifdef	PINT_MODE
#include "plugind_manager.h"

int		g_nPlugInType;	// 1899, 1577, 1588
char	g_szPlugInDIP[64];
char	g_szPlugInDPort[10];
char	g_szPlugInDASName[32];

int		g_nPlugInd_AliveTimer;  // HeartBeat ¿¿	
int		g_nPlugInd_AliveLimit;  // HeartBeat ¿¿ ¿¿ ¿¿	

int		g_nPlugInd_LBS_Gap;	    // LBS ¿¿ ¿ ¿¿ ¿¿¿ ¿ ¿¿ ¿¿¿	


// 20121218 Plugind ¿¿ ¿¿¿ ¿ ¿¿ AS ID
int	g_nPlugInDASID;


PLUGIND_MANAGER	g_PlugInDMng;
#endif


#ifdef ACC_MODE
#include "acc_calllog.h"

char	g_szAccLogPath[512];
char	g_szAccUploadPath[512];


ACC_CALLLOG		g_AccCallMng;
#endif

#ifdef CGT_MODE
#include "cgt_calllog.h"

char    g_szCgtLogPath[512];
char    g_szCgtUploadPath[512];

CGT_CALLLOG     g_CgtCallMng;
#endif

// 20130205 1541 ¿¿¿ ¿¿ ¿¿ INGW ¿¿
#ifdef	INGW_MODE
#include "ingw_manager.h"

char	g_szIngwIP[64];
char	g_szIngwPort[10];
char	g_szIngwClientName[32];

char    g_szIngwIP2[64];
char    g_szIngwPort2[10];
char    g_szIngwClientName2[32];

int		g_nIngw_AliveTimer;	// HeartBeat ¿¿ 
int		g_nIngw_AliveLimit;	// HeartBeat ¿¿ ¿¿ ¿¿ 

//int		g_nIngw_SvcFlag;    // 1 ¿¿ INGW ¿¿ ¿ ¿¿¿(¿¿), 0 ¿¿ INGW ¿¿ ¿ ¿¿¿ ¿¿	
int		g_nIngw_Threshold;

INGW_MANAGER	g_IngwMng;
#endif

//20141105 MIN: LBS¿¿¿ INGW JSON ¿¿ ¿¿ 
#ifdef INGW_MS_MODE
#include "ingw_ms_manager.h"
INGW_MS_MANAGER    g_INGWManager;
int             g_nINGW_USE;
int             g_nINGW2_USE;
char            g_strINGW_IP[32];
char            g_strINGW2_IP[32];
int             g_nINGW_Port;
int             g_nINGW2_Port;
char            g_cINGW_AS_Id;
char            g_cINGW_AS_Name[12];
int             g_nINGW_Alive_Timer;
int             g_nINGW_Alive_Limit;
unsigned char   g_nINGW_Connect_Timer;
int             g_nINGW_TimeOut_Timer;
int             g_nINGW_LBS_TimeOut_Timer;
int             g_nINGW_LBS_GAP;
int				g_nINGW_Threshold;
#define EVENT_LONGPARAM_FORMAT "%s=%c%lld%c "

#endif

#ifdef CDGW_MODE
#include "cdgw_manager.h"
CDGW_MANAGER    g_CDGWManager;
char            g_strCDGW_IP[32];
int             g_nCDGW_Port;
int             g_nCDGW_Alive_Timer;
int             g_nCDGW_Alive_Limit;
int             g_nCDGW_TimeOut_Timer;
int             g_scheduling_flag;
char            g_scheduling_type;
int             g_scheduling_hour;
int             g_scheduling_min;
int             g_recovery_flag; //20220930 chul add

#endif

//20180910 MIN: INMG ¿¿
#ifdef INMG_MODE
#include "inmg_manager.h"

INMG_MANAGER g_INMGManager;

char            g_strINMG_IP[32];
int             g_nINMG_Port;
char            g_cINMG_AS_Id;
char            g_cINMG_AS_Name[12];
int             g_nINMG_Alive_Timer;
int             g_nINMG_Alive_Limit;
unsigned char   g_nINMG_Connect_Timer;
int             g_nINMG_TimeOut_Timer;
int             g_nINMG_LBS_TimeOut_Timer;
int             g_nINMG_LBS_GAP;
#endif



#ifdef HSS_MODE
SH_MANAGER		g_Manager;
#endif
bool			g_bConnected = FALSE;
bool			g_bProcess = FALSE;
#ifdef VN_MODE
VN_MANAGER		g_VNManager;
#endif
#ifdef RN_MODE
RN_MANAGER		g_RNManager;
#endif
#ifdef SM_MODE
SM_MANAGER		g_SMManager;
#endif
#ifdef WL_MODE
WL_MANAGER		g_WLManager;
#endif
#ifdef RG_MODE
RG_MANAGER              g_RGManager;
RG_MANAGER		g_RGManager2;
#endif
unsigned int		g_nReqIn = 0;
unsigned int		g_nReqOut = 0;
unsigned int		g_nResIn = 0;
unsigned int		g_nResOut = 0;
unsigned int		g_nAuth = 0;

/*****************************************************/
unsigned int		g_stsBind_Req = 0;
unsigned int		g_stsBind_Success = 0;
unsigned int		g_stsBind_Fail = 0;
unsigned int		g_stsDeliver_Req = 0;
unsigned int		g_stsDeliver_Success = 0;
unsigned int		g_stsDeliver_Fail = 0;
unsigned int		g_stsReport_Success = 0;
unsigned int		g_stsReport_Invalid = 0;
unsigned int		g_stsReport_Poweroff = 0;
unsigned int		g_stsReport_Hidden = 0;
unsigned int		g_stsReport_TermFull = 0;
unsigned int		g_stsReport_Etc = 0;
unsigned int		g_stsRingId_Req = 0;
unsigned int		g_stsRingId_Success = 0;
unsigned int		g_stsRingId_Fail = 0;
/*****************************************************/
unsigned int		g_nCDR_Interval = 300;
unsigned int		g_nCDRSeq = 0;
long			g_LastTime = 0;
/*****************************************************/


////////////////////////////////////////////////////////////////////////
// 20111220 XBus-buffer overwrite Çö»ó º¸¿Ï... ÀÓ½Ã
// 20111220 XBus-buffer overwrite ¿¿ ¿¿... ¿¿
#define     MAX_XBUS_DATA_CNT       1500 // 20220110 size 50->1500
#define		MAX_XBUS_DATA_BUF_SIZE	2048
int			nXBusBufIndex = 0;
char		szXBusBuffer[MAX_XBUS_DATA_CNT][MAX_XBUS_DATA_BUF_SIZE];
////////////////////////////////////////////////////////////////////////


int getSRMParam( char *sSrc, char *sParamName, char *sData );


// 20231218 KDH - CDGW TEST 
void* test_thread(void *arg);

#ifdef SRP_MODE
char g_nHA_State = HA_UnAssign;
char *constSTRHA[7] = { "Unknown", "UnAssign", "Active", "Standby", "AddStandby", "RemoveStandby", "END" };
#endif

vector  <int>		g_SocketList;
#ifdef SRP_MODE
void haUnassign(int arg)
{
        logprintf(DEBUG_INFO, "HA State [%s] --> [Unassign]\n", constSTRHA[g_nHA_State]);
        g_nHA_State = HA_UnAssign;
#ifdef SM_MODE
	if (g_bUseISMC)
	g_SMManager.Suspend();
#endif
}

void haActive(int arg)
{
        logprintf(DEBUG_INFO, "HA State [%s] --> [Active]\n", constSTRHA[g_nHA_State]);
        g_nHA_State = HA_Active;
#ifdef SM_MODE
	if (g_bUseISMC)
	g_SMManager.Resume();
#endif
}

void haStandby(int arg)
{
	logprintf(DEBUG_INFO, "HA State [%s] --> [Standby]\n", constSTRHA[g_nHA_State]);
        g_nHA_State = HA_Standby;
#ifdef SM_MODE
	if (g_bUseISMC)
	g_SMManager.Suspend();
#endif
}

void haAddStandby(int arg)
{
}

void haRemoveStandby(int arg)
{
}

void haModuleStateChange(BYTE moId, int state)
{
}
#endif

int rtrim(char *ptr, int len)
{
    int index = len;
    while( index>=0&&(*(ptr+index)==0x20||
            *(ptr+index)==0x00||*(ptr+index)=='\t') )
    {
        index--;
    }
    if (index<len)
        *(ptr+index+1) = '\0';
    return index;
}

void maketime(char* strData)
{
	long clock;
	struct tm* mydate;

	time(&clock);
	mydate = localtime(&clock);

	sprintf(strData, "%4d%02d%02d%02d%02d%02d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday,
                        mydate->tm_hour, mydate->tm_min, mydate->tm_sec);
}

int euckr2utf8(char *inbuf, char *outbuf)
{
    size_t inbytesleft;
    size_t outbyteleft;

    char *inbuf_p = inbuf;
    char *outbuf_p = outbuf;

    iconv_t cd = iconv_open("UTF8", "EUC-KR");

    if (cd < 0) {
        perror("iconv");
        return 1;
    }

    inbytesleft = strlen(inbuf);
    outbyteleft = 2048;
    iconv(cd, &inbuf_p, &inbytesleft, &outbuf_p, &outbyteleft);
    iconv_close(cd);
    return 0;
}

bool IsExistSocket(int fd)
{
	for(int nLoop=0; nLoop<(int)g_SocketList.size(); nLoop++)
	{
		if (fd == g_SocketList[nLoop])
			return true;
	}
	return false;
}

extern "C"
void    localSleep(int nSecond, int nMilliSecond)
{
        struct  timespec        timeout;
        struct  timeval         now;
        pthread_mutex_t         mut;
        pthread_cond_t          con;

        pthread_mutex_init(&mut, NULL);
        pthread_cond_init(&con, NULL);

	gettimeofday(&now, 0);
	timeout.tv_nsec = (now.tv_usec*1000 + nMilliSecond*1000000)%1000000000;
	timeout.tv_sec  = now.tv_sec + nSecond + (int)((now.tv_usec*1000 + nMilliSecond*1000000)/1000000000);

        pthread_mutex_lock(&mut);
        pthread_cond_timedwait(&con, &mut, &timeout);
        pthread_mutex_unlock(&mut);

        pthread_mutex_destroy(&mut);
        pthread_cond_destroy(&con);
}

#ifdef KTCARD_MODE
void *timer_thread(void *arg)
{	
	char	strFileName[256];
	long clock;
	struct tm* mydate;
	long nNowDate, nLastDate = 0;
	FILE* cdrFile = NULL;

	time(&clock);
	mydate = localtime(&clock);
	nNowDate = g_nCDR_Interval - clock%g_nCDR_Interval;
	g_nCDRSeq = (int)((mydate->tm_hour*60+mydate->tm_min)*60/g_nCDR_Interval);

	if( g_nASId == 0 )
	  sprintf(strFileName, KTCARD_CDRFILE_KJ_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, g_nCDRSeq);
    else
	  sprintf(strFileName, KTCARD_CDRFILE_KY_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, g_nCDRSeq);

	cdrFile = fopen(strFileName, "a+");
	fclose(cdrFile);
	logprintf(DEBUG_LEVEL1, "KTCard thread. first-sleep=%u Sequence=%u\n", nNowDate, g_nCDRSeq);
	localSleep(nNowDate, 0);

	while(true)
	{
		time(&clock);
		mydate = localtime(&clock);
		g_nCDRSeq = (int)((mydate->tm_hour*60+mydate->tm_min)*60/g_nCDR_Interval);
		logprintf(DEBUG_LEVEL1, "KTCard thread. time=%d:%d, Sequence=%u\n", mydate->tm_hour, mydate->tm_min, g_nCDRSeq);
	    if( g_nASId == 0 )
		  sprintf(strFileName, KTCARD_CDRFILE_KJ_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, g_nCDRSeq);
        else
		  sprintf(strFileName, KTCARD_CDRFILE_KY_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, g_nCDRSeq);

		cdrFile = fopen(strFileName, "a+");
		fclose(cdrFile);
		//
		localSleep(g_nCDR_Interval, 0);
	}
}
#endif

void *DispatchEDBM(void *arg)
{	
	int nLoop, ret, nMaxFd, nLen, xLoop;
	fd_set readfds;
	char   strPINGPONG[10] = "PING-PONG";
	struct timeval timeout;
	DGM_MSG recvBuffer;
	NOTY_MSG* recvPtr;
	IPHONE_AUTH_SMS* authsms;
	V3PCC_MSG* v3pccPtr;
	CLICKSVC_MSG* clicksvcPtr;
	OTHERALLOCREQ sendBuffer;
	cstring strPhoneNo1;

	char soip_no[12];
	char iphone_no[12];
	char sms_key[7];
	char* sms_data="[½º¸¶Æ®´ç°Ü¹Þ±â]\nÀÎÁõÄÚµå[%s]\n%s ´Ü¸»·ÎºÎÅÍ µî·Ï ¿äÃ»µÇ¾ú½À´Ï´Ù.";
	char send_data[200];

	while(true)
	{
		if (g_SocketList.size()==0)
		{
			sleep(1);
			continue;
		}

		FD_ZERO(&readfds);
		for(nLoop=0; nLoop<(int)g_SocketList.size(); nLoop++)
		{       
			FD_SET(g_SocketList[nLoop], &readfds);
		}
                
                /* timeout= 100 msecs */
		timeout.tv_sec = 3;
		timeout.tv_usec= 0;//100000;

		nMaxFd = g_SocketList[g_SocketList.size()-1]+1;
		ret = select(nMaxFd, &readfds, NULL, NULL, &timeout);
		switch(ret)
		{
			case -1 :       //error
				logprintf(DEBUG_ERROR, "Select Error..\n");
				for(nLoop=0; nLoop<(int)g_SocketList.size(); nLoop++)
				{
						//read data
					memset(&recvBuffer, 0x00, sizeof(DGM_MSG));
					nLen = TCP_ReadDataWORD(g_SocketList[nLoop], (char*)&recvBuffer, sizeof(DGM_MSG));
					if (nLen<0)
					{
						for(xLoop=0; xLoop<(int)g_SocketList.size(); xLoop++)
							close(g_SocketList[xLoop]);
						g_SocketList.clear();
						logprintf(DEBUG_ERROR, "EDBM disconnected (select error)...\n");
						break;
					}
				}
				break;  
			case 0 :        //timeout
//                              logprintf(DEBUG_INFO, "Select Time-out [ASID_%d]\n", m_nAS_Index);
				for(nLoop=0; nLoop<(int)g_SocketList.size(); nLoop++)
				{
					memset(&recvBuffer, 0x00, sizeof(DGM_MSG));
					nLen = sprintf(recvBuffer.param, "%s", strPINGPONG);
					recvBuffer.hdr.msgId = PINGPONG_MSG_ID;
					recvBuffer.hdr.threadId = 0;
					recvBuffer.hdr.len = sizeof(DGM_HDR)+nLen;
					if (TCP_WriteData(g_SocketList[nLoop], (char*)&recvBuffer, (int)recvBuffer.hdr.len) < 0)
					{
//						logprintf(DEBUG_LEVEL3, "fd=%d ---PING-PONG Error---\n", g_SocketList[nLoop]);
						for(xLoop=0; xLoop<(int)g_SocketList.size(); xLoop++)
							close(g_SocketList[xLoop]);
						g_SocketList.clear();
						logprintf(DEBUG_ERROR, "EDBM disconnected (ping-ping)...\n");
						break;
					}
				}
				break;  
			default :       //
				for(nLoop=0; nLoop<(int)g_SocketList.size(); nLoop++)
				{
					if (FD_ISSET(g_SocketList[nLoop], &readfds))
					{       
						//read data
						memset(&recvBuffer, 0x00, sizeof(DGM_MSG));
						nLen = TCP_ReadDataWORD(g_SocketList[nLoop], (char*)&recvBuffer, sizeof(DGM_MSG));
						if (nLen<0)
						{
							for(xLoop=0; xLoop<(int)g_SocketList.size(); xLoop++)
								close(g_SocketList[xLoop]);
							g_SocketList.clear();
//							logprintf(DEBUG_ERROR, "EDBM disconnected (read-fail=%d)...\n", nLen);
							break;
						}
						if (recvBuffer.hdr.msgId == DGM_MSG_ID)
						{
							recvBuffer.hdr.sockFd = g_SocketList[nLoop];
#ifdef SRP_MODE
							if (g_nHA_State == HA_Active)
							{
#endif
								ret = msendsig(nLen, DBM, DGM_MSG_ID, (unsigned char*)&recvBuffer);
								logprintf(DEBUG_LEVEL3, "DGM nLen=%d, fd=%d, threadId=%d\n", nLen, g_SocketList[nLoop], recvBuffer.hdr.threadId);
#ifdef SRP_MODE
							}
#endif
//							logprintf(DEBUG_LEVEL2, "   %s\n", recvBuffer.param);
						}
						else if (recvBuffer.hdr.msgId == MMCM_MSG_ID)
						{
							recvPtr = (NOTY_MSG*)(&recvBuffer);
							memset(&sendBuffer, 0x00, sizeof(sendBuffer));
							sendBuffer.hdr.id = OTHER_ALLOC_REQ;
							sprintf((char*)sendBuffer.serviceKey,"SMS_SIP");
							strPhoneNo1.copyfrom(recvPtr->caller_no, sizeof(recvPtr->caller_no));
							strcpy((char*)sendBuffer.userId, strPhoneNo1.strData.c_str());
							memcpy(sendBuffer.userdata, recvBuffer.param, 218); 
#ifdef SRP_MODE
							if (g_nHA_State == HA_Active)
							{
#endif
								ret = msendsig(sizeof(sendBuffer), SCM, SCM_MSG, (unsigned char*)&sendBuffer);
								TCP_WriteData(g_SocketList[nLoop], (char*)&recvBuffer, nLen);
#ifdef SRP_MODE
							}
#endif
							logprintf(DEBUG_LEVEL3, "SOAP Message nLen=%d, fd=%d\n", nLen, g_SocketList[nLoop]);
						}
						else if (recvBuffer.hdr.msgId == RELAY_MSG_ID)
						{
							g_nReqIn++;
							recvBuffer.hdr.sockFd = g_SocketList[nLoop];

							if (recvBuffer.hdr.relay_ToId==DGM)
							{
#ifdef IPHONE_MODE
								if (recvBuffer.hdr.relay_MsgId==IPHONE_AUTH_ID)
								{
									SAM_HEAD *aHdr;
									aHdr->board = 0;
									aHdr->channel = 0;
									aHdr->callid = 0;
									
									authsms = (IPHONE_AUTH_SMS*)(&recvBuffer);
									memset(&iphone_no, 0x00, sizeof(iphone_no));
									memset(&soip_no, 0x00, sizeof(soip_no));
									memset(&sms_key, 0x00, sizeof(sms_key));
									memcpy(soip_no, authsms->soip_no, sizeof(authsms->soip_no));
									memcpy(sms_key, authsms->auth_key, sizeof(authsms->auth_key));
									memcpy(iphone_no, authsms->iphone_no, sizeof(authsms->iphone_no));
									rtrim(soip_no, sizeof(soip_no)-1);
									rtrim(sms_key, sizeof(sms_key)-1);
									rtrim(iphone_no, sizeof(iphone_no)-1);
									sprintf(send_data, sms_data, sms_key, iphone_no);	

									if (g_nHA_State == HA_Active)
									{
										if (g_SMManager.SendMessage((char*)aHdr, soip_no, soip_no, iphone_no, send_data, "IPHONE") < 0 )
										{
											logprintf(DEBUG_LEVEL2, "SendSMS() Server Error - Content=%s, To=%s, From=%s, Callback=%s, service=%s\n", 
												send_data, soip_no, soip_no, soip_no, "IPHONE_AUTH_SMS");
										}
										else
										{
                        								logprintf(DEBUG_LEVEL2, "SendSMS() Success - Content=%s, To=[%s], From=[%s], Callback=[%s], service=%s\n", 
												send_data, soip_no, soip_no, soip_no, "IPHONE_AUTH_SMS");
										}
										TCP_WriteData(g_SocketList[nLoop], (char*)&recvBuffer, nLen);
									}
								}
#endif
								if (recvBuffer.hdr.relay_MsgId==CLICKCALL_MSG_ID)
								{
									v3pccPtr = (V3PCC_MSG*)(&recvBuffer);
									memset(&sendBuffer, 0x00, sizeof(sendBuffer));
									sendBuffer.hdr.id = OTHER_ALLOC_REQ;
									sprintf((char*)sendBuffer.serviceKey,g_strClickCall);
									strPhoneNo1.copyfrom(v3pccPtr->caller_no, sizeof(v3pccPtr->caller_no));
									strcpy((char*)sendBuffer.userId, strPhoneNo1.strData.c_str());
									memcpy(sendBuffer.userdata, recvBuffer.param, 212); 
#ifdef SRP_MODE
									if (g_nHA_State == HA_Active)
									{
#endif
										ret = msendsig(sizeof(sendBuffer), SCM, SCM_MSG, (unsigned char*)&sendBuffer);
										TCP_WriteData(g_SocketList[nLoop], (char*)&recvBuffer, nLen);
										logprintf(DEBUG_LEVEL3, "CLICKCALL Message nLen=%d, fd=%d\n", nLen, g_SocketList[nLoop]);
#ifdef SRP_MODE
									}
									else
										logprintf(DEBUG_LEVEL3, "CLICKCALL Message ignored nLen=%d, fd=%d\n", nLen, g_SocketList[nLoop]);
#endif
								}
								else if (recvBuffer.hdr.relay_MsgId==CLICKSVC_MSG_ID)
								{
									clicksvcPtr = (CLICKSVC_MSG*)(&recvBuffer);
									memset(&sendBuffer, 0x00, sizeof(sendBuffer));
									sendBuffer.hdr.id = OTHER_ALLOC_REQ;
									sprintf((char*)sendBuffer.serviceKey,g_strClickSvc);
									strPhoneNo1.copyfrom(clicksvcPtr->caller_no, sizeof(clicksvcPtr->caller_no));
									strcpy((char*)sendBuffer.userId, strPhoneNo1.strData.c_str());
#if 0//def	DEBUG
		logprintHex(DEBUG_LEVEL2, (char*)&recvBuffer, nLen, "CLICKToSERVICE Response1");
//		aUDA.ShowHex();
#endif
									memcpy(sendBuffer.userdata, recvBuffer.param, 357);
#if 0//def	DEBUG
		logprintHex(DEBUG_LEVEL2, (char*)&recvBuffer, nLen, "CLICKToSERVICE Response2");
//		aUDA.ShowHex();
#endif
#ifdef SRP_MODE
									if (g_nHA_State == HA_Active)
									{
#endif
										ret = msendsig(sizeof(sendBuffer), SCM, SCM_MSG, (unsigned char*)&sendBuffer);
										TCP_WriteData(g_SocketList[nLoop], (char*)&recvBuffer, nLen);
										logprintf(DEBUG_LEVEL3, "CLICKToSERVICE Message nLen=%d, fd=%d\n", nLen, g_SocketList[nLoop]);
#ifdef SRP_MODE
									}
									else
										logprintf(DEBUG_LEVEL3, "CLICKToSERVICE Message ignored nLen=%d, fd=%d\n", nLen, g_SocketList[nLoop]);
#endif
								}
							}
							else
#ifdef SRP_MODE
	                        if (g_nHA_State == HA_Active)
#endif
							{
								ret = msendsig(nLen, recvBuffer.hdr.relay_ToId, RELAY_MSG_ID, (unsigned char*)&recvBuffer);
								logprintf(DEBUG_LEVEL3, "RELAY to=%d, nLen=%d, fd=%d, threadId=%d\n", recvBuffer.hdr.relay_ToId, nLen, g_SocketList[nLoop], recvBuffer.hdr.threadId);
								logprintf(DEBUG_LEVEL2, "   %s\n", recvBuffer.param);
							}
#ifdef SRP_MODE
							else
								logprintf(DEBUG_LEVEL3, "RELAY ignored(standby) to=%d, nLen=%d, fd=%d, threadId=%d\n", recvBuffer.hdr.relay_ToId, nLen, g_SocketList[nLoop], recvBuffer.hdr.threadId);
#endif
							g_nReqOut++;
						}
					}
					else
					{
//						logprintf(DEBUG_LEVEL3, "fd=%d ---PING-PONG (read)---\n", g_SocketList[nLoop]);
						memset(&recvBuffer, 0x00, sizeof(DGM_MSG));
						nLen = sprintf(recvBuffer.param, "%s", strPINGPONG);
						recvBuffer.hdr.msgId = PINGPONG_MSG_ID;
						recvBuffer.hdr.threadId = 0;
						recvBuffer.hdr.len = sizeof(DGM_HDR)+nLen;
						if (TCP_WriteData(g_SocketList[nLoop], (char*)&recvBuffer, (int)recvBuffer.hdr.len) < 0)
						{
							for(xLoop=0; xLoop<(int)g_SocketList.size(); xLoop++)
								close(g_SocketList[xLoop]);
							g_SocketList.clear();
							logprintf(DEBUG_ERROR, "EDBM disconnected (else-case)...\n");
							break;
						}
					}
				}
				break;
		}
	}
}

#ifdef HSS_MODE
bool ConnectHSS()
{
	SH_CER	aCER;
	char	pBuffer[512];
	int	ret;

	if (g_Manager.Connect()<0)
	{
                logprintf(DEBUG_ERROR, "DGM HSS Connection fail.\n");
		return FALSE;
	}
	else
	{
        	aCER.Init();
		aCER.SetOriginHost(g_strOriginHost);
		aCER.SetOriginRealm(g_strOriginRealm);
		aCER.SetHostIPAddress(g_strHostIP);
		aCER.SetVendorId(TGPP_VENDOR);
		aCER.SetProductName("MCPAS");

		ret = g_Manager.SendMessage(&aCER, pBuffer);
		if (ret < 0)
		{
			g_Manager.Disconnect();
			logprintf(DEBUG_ERROR, "DGM HSS Capability Exchange fail.\n");
			return FALSE;
		}
	}
	return TRUE;
}
#endif

#ifdef	HSS_MODE
int	GetSCSCFName(char* strPhoneNo, char* strServerName)
{
	char pBuffer[1024], strTemp[256], *pStart, *pEnd;
        int nResult, nValue;
	SH_UDR aUDR;
	SH_UDA aUDA;

	logprintf(DEBUG_LEVEL2, "GetSCSCFName step#1\n");
	if (!g_bConnected)
	{
		g_bConnected = ConnectHSS();
		if (!g_bConnected)
		{
			return -1;
		}
	}

	logprintf(DEBUG_LEVEL2, "GetSCSCFName step#2\n");
	aUDR.Init();
	aUDR.SetSessionId("as1oms.octave.com");
	aUDR.SetOriginHost(g_strOriginHost);
	aUDR.SetOriginRealm(g_strOriginRealm);
	aUDR.SetDestHost(g_strDestHost);
	aUDR.SetDestRealm(g_strDestRealm);
	aUDR.SetUserId(strPhoneNo);
	aUDR.SetDataReference(S_CSCFName);

	logprintf(DEBUG_LEVEL2, "GetSCSCFName step#3\n");
	nResult = g_Manager.SendMessage(&aUDR, pBuffer);
	if (nResult<0)
	{
		return nResult;
	}
	else
	{
		logprintf(DEBUG_LEVEL2, "GetSCSCFName step#4 (%d)\n", nResult);
		aUDA.CopyFromPacket((unsigned char*)pBuffer, nResult);
#ifdef	DEBUG
		SPY_showHex(pBuffer, nResult, "SendMessage Result");
//		aUDA.ShowHex();
#endif
		nValue = 0;
		logprintf(DEBUG_LEVEL2, "GetSCSCFName step#5\n");
		aUDA.GetExperimentalResult(&nValue);
		logprintf(DEBUG_LEVEL2, "GetSCSCFName step#6 (%d)\n", nValue);
		if (nValue==4100)
		{	//USER_DATA_NOT_AVAILABLE
			return -12;
		}
		else if (nValue==5001)
		{	//UNKNOWN_USER
			return -13;
		}
		else
		{
			aUDA.GetResultCode(&nValue);
			if (nValue==2001)
			{
				memset(strTemp, 0x00, sizeof(strTemp));
				aUDA.GetUserData(strTemp);
				pStart = strstr(strTemp, "<SCSCFName>");
				pEnd = strstr(strTemp, "</SCSCFName>");
				if (pStart&&pEnd)
				{
					strncpy(strServerName, pStart+11, pEnd-pStart-11);
				}
			}
			else 
				return -14;
		} 
	}
	return 0;
}

int	UpdateProfile(char* strPhoneNo, char* strSvc, char* strFlag)
{
	char pBuffer[1024], strTemp[256], *pStart, *pEnd;
        int nResult, nValue;
	SH_PUR aPUR;
	SH_PUA aPUA;

	logprintf(DEBUG_LEVEL2, "UpdateProfile step#1\n");
	if (!g_bConnected)
	{
		g_bConnected = ConnectHSS();
		if (!g_bConnected)
		{
			return -1;
		}
	}

	logprintf(DEBUG_LEVEL2, "UpdateProfile step#2\n");
	aPUR.Init();
	aPUR.SetSessionId("as1oms.octave.com");
	aPUR.SetOriginHost(g_strOriginHost);
	aPUR.SetOriginRealm(g_strOriginRealm);
	aPUR.SetDestHost(g_strDestHost);
	aPUR.SetDestRealm(g_strDestRealm);
	aPUR.SetUserId(strPhoneNo);
//	aPUR.SetUserData(S_CSCFName);

	logprintf(DEBUG_LEVEL2, "UpdateProfile step#3\n");
	nResult = g_Manager.SendMessage(&aPUR, pBuffer);
	if (nResult<0)
	{
		return nResult;
	}
	else
	{
		logprintf(DEBUG_LEVEL2, "UpdateProfile step#4 (%d)\n", nResult);
		aPUA.CopyFromPacket((unsigned char*)pBuffer, nResult);
#ifdef	DEBUG
		SPY_showHex(pBuffer, nResult, "SendMessage Result");
//		aPUA.ShowHex();
#endif
		nValue = 0;
		logprintf(DEBUG_LEVEL2, "UpdateProfile step#5\n");
		aPUA.GetExperimentalResult(&nValue);
		logprintf(DEBUG_LEVEL2, "UpdateProfile step#6 (%d)\n", nValue);
		if (nValue==4100)
		{	//USER_DATA_NOT_AVAILABLE
			return -12;
		}
		else if (nValue==5001)
		{	//UNKNOWN_USER
			return -13;
		}
		else
		{
			aPUA.GetResultCode(&nValue);
			if (nValue==2001)
			{
#if 0
				memset(strTemp, 0x00, sizeof(strTemp));
				aPUA.GetUserData(strTemp);
				pStart = strstr(strTemp, "<SCSCFName>");
				pEnd = strstr(strTemp, "</SCSCFName>");
				if (pStart&&pEnd)
				{
					strncpy(strServerName, pStart+11, pEnd-pStart-11);
				}
#endif
			}
			else 
				return -14;
		} 
	}
	return 0;
}
#endif


#ifdef SCP_MODE
int	GetRingId(char* strSvc, char* strPhone, char* strCaller, char* strType, char* strRingId)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
Accept: application/soap+xml, application/dime, multipart/related, text/*\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s:%d\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
SOAPAction: \"RingIDReq\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><soapenv:Envelope xmlns:soapenv=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"><soapenv:Body><ns1:RingIDRequest soapenv:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" xmlns:ns1=\"http://ringoweb.voip.kt.com\"><HostID xsi:type=\"xsd:string\">%s</HostID><SvcID xsi:type=\"xsd:string\">%s</SvcID><subnb xsi:type=\"xsd:string\">%s</subnb><callingNb xsi:type=\"xsd:string\">%s</callingNb><RingType xsi:type=\"xsd:string\">%s</RingType></ns1:RingIDRequest></soapenv:Body></soapenv:Envelope>";

	char strBuffer[2048], strPage[1024], strRecvBuffer[2048], *ptrIndex, strTemp[16], *ptrEnd;
	int nSize1, nSize2, fd, nIndex, nRtn;
	struct timeval timeout;
	fd_set readfds;

//	nSize1 = sprintf(strPage, strBody, "as.kt.co.kr", strSvc, strPhone, strType);
	nSize1 = sprintf(strPage, strBody, g_strHost, strSvc, strPhone, strCaller, strType);
//	nSize2 = sprintf(strBuffer, strFormat, "/axis/services/RingIDPort", "147.6.26.175", 8103, nSize1, strPage);
	nSize2 = sprintf(strBuffer, strFormat, g_strEndPoint, g_strSCPIP, g_nSCPPort, nSize1, strPage);

	fd = TCP_ClientSendDataEx(g_strSCPIP, g_nSCPPort, nSize2, strBuffer, 2);//g_nSCP_Timeout);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nSCP_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nSCP_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "GetRingId(%d) recv=%s\n", nIndex, strRecvBuffer);

	nIndex = 101;
	ptrIndex = strstr(strRecvBuffer, SOAP_SCP_RINGID);
	ptrEnd = strstr(strRecvBuffer, SOAP_SCP_RINGID_END);
	if (ptrIndex&&ptrEnd)
	{
		strncpy(strRingId, ptrIndex+30, ptrEnd-ptrIndex-30);
	}
	ptrIndex = strstr(strRecvBuffer, SOAP_SCP_RESULT);
	ptrEnd = strstr(strRecvBuffer, SOAP_SCP_RESULT_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+34, ptrEnd-ptrIndex-34);
		nIndex = atoi(strTemp);
	}
	return nIndex;
}
#endif

int	SendMM7(char* strContent, char* strCaller, char* strPhoneNo, char* strError)
{
	char *strFormat = "POST %s HTTP/1.1\r\n\
Content-Type: multipart/related; boundary=\"%s\"; type=text/xml; start=\"%s\"\r\n\
Host: %s\r\n\
SOAPAction: \r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "--%s\r\n\
Content-Type: text/xml; charset=EUC-KR\r\n\
Content-ID: %s\r\n\r\n\
<?xml version=\"1.0\"?>\r\n\
<env:Envelope xmlns:env=\"http://schemas.xmlsoap.org/soap/envelope/\">\r\n\
   <env:Header>\r\n\
      <mm7:TransactionID xmlns:mm7=\"http://www.3gpp.org/ftp/Specs/archive/23_series/23.140/schema/REL-5-MM7-1-3\">%s</mm7:TransactionID>\r\n\
   </env:Header>\r\n\
   <env:Body>\r\n\
      <SubmitReq xmlns=\"http://www.3gpp.org/ftp/Specs/archive/23_series/23.140/schema/REL-5-MM7-1-3\">\r\n\
         <MM7Version>5.6.0</MM7Version>\r\n\
         <SenderIdentification>\r\n\
            <VASPID>%s</VASPID>\r\n\
            <VASID>%s</VASID>\r\n\
         </SenderIdentification>\r\n\
         <Recipients>\r\n\
            <To>\r\n\
               <Number>%s</Number>\r\n\
            </To>\r\n\
         </Recipients>\r\n\
         <PushIndicator>Push</PushIndicator>\r\n\
         <Presentation>Standard</Presentation>\r\n\
         <NotiIndicator>Normal</NotiIndicator>\r\n\
         <DeliveryReport>False</DeliveryReport>\r\n\
         <ReadReply>False</ReadReply>\r\n\
         <MessageClass>Personal</MessageClass>\r\n\
         <Priority>Normal</Priority>\r\n\
         <Content href=\"cid:%s\" allowAdaptations=\"true\"/>\r\n\
      </SubmitReq>\r\n\
   </env:Body>\r\n\
</env:Envelope>\r\n\r\n\
--%s\r\n\
Content-Type: multipart/mixed; boundary=\"%s\"\r\n\
Content-ID: <%s>\r\n\r\n\
--%s\r\n\
Content-Type: text/plain; charset=EUC-KR\r\n\
Content-Transfer-Encoding: 8bit\r\n\r\n\
%s\r\n\r\n\
--%s--\r\n\
--%s--";

	char strBuffer[4096], strPage[2048], strRecvBuffer[2048], *ptrIndex, strTemp[16], *ptrEnd;
	char strBoundary1[64], strBoundary2[64], strBoundary3[64], strBoundary4[64], strTID[64];
	int nSize1, nSize2, fd, nIndex, nRtn;
	struct timeval timeout;
	fd_set readfds;

        struct tm* mydate;
        long clock;
        struct timeval LogTime;
                
        time(&clock);
        mydate = localtime(&clock);
        gettimeofday( &LogTime, NULL );
	//Boundary1,2,3,4
	sprintf(strBoundary1, "--=_NextPart_001_%02d%02d_%x.%x", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, LogTime.tv_usec);  
	sprintf(strBoundary2, "%x_%x_%s_NextPort2", mydate->tm_sec, LogTime.tv_usec, strCaller);  
	sprintf(strBoundary3, "%x.%x_%s_NextPart3", mydate->tm_sec, LogTime.tv_usec, strCaller);  
	sprintf(strBoundary4, "--=_NextPart_004_%02d%02d_%x.%x", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, LogTime.tv_usec);  
	//TID
	sprintf(strTID, "TID_%s_%x.%x", strCaller, mydate->tm_sec, LogTime.tv_usec);  

	nSize1 = sprintf(strPage, strBody, strBoundary1, strBoundary2, strTID, g_strMM7VASPID, g_strMM7VASID, 
			strPhoneNo, strBoundary3, strBoundary1, strBoundary4, strBoundary3, strBoundary4, 
			strContent, strBoundary4, strBoundary1);
	nSize2 = sprintf(strBuffer, strFormat, g_strMM7EndPoint, strBoundary1, strBoundary2, g_strMM7Host, nSize1, strPage);

	fd = TCP_ClientSendData(g_strMM7IP, g_nMM7Port, nSize2, strBuffer);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nMM7_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
#if 0
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nConf_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
#endif
	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "SendMM7(%d) recv=%s\n", nIndex, strRecvBuffer);

	nIndex = 0;
	ptrIndex = strstr(strRecvBuffer, SOAP_MM7_ERROR);
	ptrEnd = strstr(strRecvBuffer, SOAP_MM7_ERROR_END);
	if (ptrIndex&&ptrEnd)
	{
		strncpy(strError, ptrIndex+12, ptrEnd-ptrIndex-12);
	}
	else
		nIndex = 103;
	return nIndex;
}

//		nResult = CheckConference(strSessionId, strPasswd, strCaller, strTemp);
int	CheckConference(char* strSID, char* strPasswd, char* strCaller, char* strError)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s:%d\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
SOAPAction: \"http://%s/checkConference\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?><soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"><soap:Body><checkConference xmlns=\"http://%s/\"><argRequestString>&lt;?xml version=&quot;1.0&quot; encoding=&quot;euc-kr&quot;?&gt;&lt;checkConference&gt;&lt;conferenceSessionID&gt;%s&lt;/conferenceSessionID&gt;&lt;passwd&gt;%s&lt;/passwd&gt;&lt;participant&gt;%s&lt;/participant&gt;&lt;/checkConference&gt;</argRequestString></checkConference></soap:Body></soap:Envelope>";

	char strBuffer[2048], strPage[1024], strRecvBuffer[2048], *ptrIndex, strTemp[16], *ptrEnd;
	int nSize1, nSize2, fd, nIndex, nRtn;
	struct timeval timeout;
	fd_set readfds;

//	nSize1 = sprintf(strPage, strBody, "as.kt.co.kr", strSvc, strPhone, strType);
	nSize1 = sprintf(strPage, strBody, g_strConfHost, strSID, strPasswd, strCaller);
//	nSize2 = sprintf(strBuffer, strFormat, "/axis/services/RingIDPort", "147.6.26.175", 8103, nSize1, strPage);
	nSize2 = sprintf(strBuffer, strFormat, g_strConfEndPoint, g_strConfIP, g_nConfPort, g_strConfIP, nSize1, strPage);

	fd = TCP_ClientSendData(g_strConfIP, g_nConfPort, nSize2, strBuffer);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nConf_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
#if 0
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nConf_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
#endif
	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "CheckConference(%d) recv=%s\n", nIndex, strRecvBuffer);

	nIndex = 0;
	ptrIndex = strstr(strRecvBuffer, SOAP_CONF_ERROR);
	ptrEnd = strstr(strRecvBuffer, SOAP_CONF_ERROR_END);
	if (ptrIndex&&ptrEnd)
	{
		strncpy(strError, ptrIndex+17, ptrEnd-ptrIndex-17);
	}
	else
		nIndex = 103;
	return nIndex;
}

//nResult = ReserveConference(strState, strConfDesc, strConfMediaType, strStartTime, strEndTime, strPhoneNo, strParticipant, strTemp);
int	ReserveConference(char* strType, char* strDesc, char* strMediaType, char* strPasswd, 
		char* strStartTime, char* strEndTime, char* strPhoneNo, char strParticipant[8][32], char* strError)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s:%d\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
SOAPAction: \"http://%s/reserveConference\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strPart = "&lt;participant&gt;%s&lt;/participant&gt;";

	char *strBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?><soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"><soap:Body><reserveConference xmlns=\"http://%s/\"><argRequestString>&lt;?xml version=\"1.0\" encoding=\"utf-8\"?&gt;&lt;reserveConference&gt;&lt;reserveType&gt;%s&lt;/reserveType&gt;&lt;conferenceMediaType&gt;%s&lt;/conferenceMediaType&gt;&lt;conferenceDescription&gt;%s&lt;/conferenceDescription&gt;&lt;passwd&gt;%s&lt;/passwd&gt;&lt;startTime&gt;%s&lt;/startTime&gt;&lt;endTime&gt;%s&lt;/endTime&gt;&lt;owner&gt;%s&lt;/owner&gt;%s&lt;/reserveConference&gt;</argRequestString></reserveConference></soap:Body></soap:Envelope>";

	char strBuffer[2048], strPage[1024], strFull[512], strRecvBuffer[2048], *ptrIndex, strTemp[16], *ptrEnd;
	int nSize1, nSize2, fd, nIndex, nRtn, nLoop;
	struct timeval timeout;
	fd_set readfds;

	nIndex = 0;
	for(nLoop=0;nLoop<8;nLoop++)
	{
		if(strParticipant[nLoop][0]!='\0')
			nIndex += sprintf(strFull+nIndex, strPart, strParticipant[nLoop]);
	}

	nSize1 = sprintf(strPage, strBody, g_strConfHost, strType, strMediaType, strDesc, strPasswd, strStartTime, strEndTime, strPhoneNo, strFull);
//	nSize2 = sprintf(strBuffer, strFormat, "/axis/services/RingIDPort", "147.6.26.175", 8103, nSize1, strPage);
	nSize2 = sprintf(strBuffer, strFormat, g_strConfEndPoint, g_strConfIP, g_nConfPort, g_strConfIP, nSize1, strPage);

	fd = TCP_ClientSendData(g_strConfIP, g_nConfPort, nSize2, strBuffer);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nConf_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
#if 0
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nConf_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
#endif
	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "ReserveConference(%d) recv=%s\n", nIndex, strRecvBuffer);

	nIndex = 0;
	ptrIndex = strstr(strRecvBuffer, SOAP_CONF_ERROR);
	ptrEnd = strstr(strRecvBuffer, SOAP_CONF_ERROR_END);
	if (ptrIndex&&ptrEnd)
	{
		strncpy(strError, ptrIndex+17, ptrEnd-ptrIndex-17);
	}
	else
		nIndex = 103;
	return nIndex;
}

int	GetPresence(char* strPhoneNo)
{
	char* strFormat = "GET /pidf-manipulation/users/%s/index/~~/presence/dm:person/status/basic?xmlns(dm=\"urn:ietf:params:xml:ns:pidf:data-model\")\r\n";
	char strBody[256], strRecvBuffer[256], *ptrIndex, *ptrEnd;
	int nSize, fd, nIndex, nRtn;
	struct timeval timeout;
	fd_set readfds;

	nSize = sprintf(strBody, strFormat, strPhoneNo);
	logprintf(DEBUG_LEVEL1, "GetPresence_REQ Step#1 data(%d)=%s\n", nSize, strBody);
	fd = TCP_ClientSendData(g_strPS_IP, g_nPS_Port, nSize, strBody);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nPS_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					close(fd);
					return 102;
				}
			}
	}
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "GetPresence_RES Step#2 data(%d)=%s\n", nIndex, strRecvBuffer);
	close(fd);
//	ptrIndex = strchr(strRecvBuffer, '\r');
//	if (ptrIndex)
	{
//		memset(strBody, 0x00, sizeof(strBody));
//		memcpy(strBody, strRecvBuffer, ptrIndex-strRecvBuffer);
//		if (strcmp(strBody, "HTTP/1.1 200 OK")==0)
		{
			ptrIndex = strstr(strRecvBuffer, "<basic>closed</basic>");
			return (ptrIndex==NULL) ? 1 : 101;
//			return (ptrIndex==NULL);
		}
	}
	return 103;
}

int	PutPresence(char* strPhoneNo, char* strSvcFlag, char* strMentId, char* strTransferNo)
{
	char *strFormat = "PUT /pidf-manipulation/users/%s/index/~~/presence/tuple%%5b@id=%%22teleservice%%22%%5d HTTP/1.1\r\n\
Content-Type: application/xcap-el+xml\r\n\
X-3GPP-Asserted-Identity: %s\r\n\
Host: %s\r\n\
Content-Length: %d\r\n\r\n%s";

	char *fmtSvcFlag = "<tuple id=\"teleservice\">\r\n<r:svc_flag>%s</r:svc_flag>\r\n<r:ment_id>%s</r:ment_id>\r\n<r:CF_no>%s</r:CF_no>\r\n</tuple>\r\n";

	char strBuffer[1024], strBody[256], strRecvBuffer[512], *ptrIndex, strTemp[16], *ptrEnd;
	int nSize1, nSize2, fd, nIndex, nRtn;
	struct timeval timeout;
	fd_set readfds;

	nSize1 = sprintf(strBody, fmtSvcFlag, strSvcFlag, strMentId, strTransferNo);
	nSize2 = sprintf(strBuffer, strFormat, strPhoneNo, strPhoneNo, g_strPS_IP, nSize1, strBody);
	logprintf(DEBUG_LEVEL1, "PutPresence_REQ Step#1-SvcFlag(%d) data=%s\n", nSize2, strBuffer);
	fd = TCP_ClientSendData(g_strPS_IP, g_nPS_Port, nSize2, strBuffer);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nPS_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					close(fd);
					return 102;
				}
			}
	}
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "PutPresence_RES Step#2-SvcFlag(%d) data=%s\n", nIndex, strRecvBuffer);

/*
	if (*strSvcFlag=='0')
	{
	}
	else if (*strSvcFlag=='1')
	{
 		memset(strBody,0x00,sizeof(strBody));
		nSize1 = sprintf(strBody, fmtMentId, strMentId);
 		memset(strBuffer,0x00,sizeof(strBuffer));
		nSize2 = sprintf(strBuffer, strFormat, strPhoneNo, PS_MENT_ID, strPhoneNo, g_strPS_IP, nSize1, strBody);
		logprintf(DEBUG_LEVEL1, "PutPresence_REQ Step#2-MentId(%d) data=%s\n", nIndex, strBuffer);
		if(!TCP_WriteData(fd, strBuffer, nSize2))
		{
			close(fd);
			return 102;
		}
		FD_ZERO(&readfds);
		FD_SET(fd, &readfds);
		timeout.tv_sec = g_nPS_Timeout;
		timeout.tv_usec = 0;
		nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
		switch (nRtn)
		{
			case -1 : //error
			case 0  : //timeout
				close(fd);
				return 102;
			case 1  :
				if (FD_ISSET(fd, &readfds))
				{
					nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
					if (nIndex<0)
					{
						return 102;
					}
				}
		}
		strRecvBuffer[nIndex] = '\0';
		logprintf(DEBUG_LEVEL1, "PutPresence_RES Step#2-MentId(%d) data=%s\n", nIndex, strRecvBuffer);
	}
	else if (*strSvcFlag=='3')
	{
 		memset(strBody,0x00,sizeof(strBody));
		nSize1 = sprintf(strBody, fmtTransferNo, strTransferNo);
 		memset(strBuffer,0x00,sizeof(strBuffer));
		nSize2 = sprintf(strBuffer, strFormat, strPhoneNo, PS_CF_NO, strPhoneNo, g_strPS_IP, nSize1, strBody);
		logprintf(DEBUG_LEVEL1, "PutPresence_REQ Step#2-TransferNo(%d) data=%s\n", nIndex, strBuffer);
		if(!TCP_WriteData(fd, strBuffer, nSize2))
		{
			close(fd);
			return 102;
		}
		FD_ZERO(&readfds);
		FD_SET(fd, &readfds);
		timeout.tv_sec = g_nPS_Timeout;
		timeout.tv_usec = 0;
		nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
		switch (nRtn)
		{
			case -1 : //error
			case 0  : //timeout
				close(fd);
				return 102;
			case 1  :
				if (FD_ISSET(fd, &readfds))
				{
					nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
					if (nIndex<0)
					{
						return 102;
					}
				}
		}
		strRecvBuffer[nIndex] = '\0';
		logprintf(DEBUG_LEVEL1, "PutPresence_RES Step#2-TransferNo(%d) data=%s\n", nIndex, strRecvBuffer);
	}
*/
	close(fd);
	ptrIndex = strchr(strRecvBuffer, '\r');
	if (ptrIndex)
		*ptrIndex = '\0';
	if (strcmp(strRecvBuffer, "HTTP/1.1 200 OK")==0)
		return 0;
//	ptrIndex = strstr(strRecvBuffer, "HTTP/1.1 200 OK");
//	if (ptrIndex)
//		return 0;
	return 103;
}

#ifdef	RADIUS_MODE
// 1.   ¿¿¿¿¿¿ (¿¿¿¿, ¿¿¿¿)
int iUserAuthRadius(const char *username, const char *passwd, const char *caller, const char *callee )
{
	unsigned char id;
	Radius::RADIUS rad;
	int nLen;

	id = Radius::initRadiusPacket(&rad, 1);

	// User-Name(1)
    nLen = strlen(username); if(nLen > 20) nLen = 20;
 	Radius::addAttribute(&rad, 1, nLen, (unsigned char*)username);

	// User-Password(2)
    nLen = strlen(passwd); if(nLen > 18) nLen = 18;
 	Radius::addAttribute(&rad, 2, nLen, (unsigned char*)passwd);

	// NAS-IP-Address(4)
    unsigned long lServerIP = inet_addr(g_strRadius_IP);
    Radius::addAttribute(&rad, 4, sizeof(lServerIP), (unsigned char*)&lServerIP);  // ¿¿¿¿ IP

	// NAS-Port(5)
    unsigned int nServerPort = htonl((short)g_nRadius_Port);
    Radius::addAttribute(&rad, 5, sizeof(nServerPort), (unsigned char*)&nServerPort); // ¿¿¿¿ Port 

	// Called-Station-Id(30)
    Radius::trim((char*)callee);
    nLen = strlen(callee); if(nLen > 20) nLen = 20;
    Radius::addAttribute(&rad, 30, nLen, (unsigned char*)callee);  // ¿¿¿¿ 

	// Calling-Station-Id(31)
	Radius::trim((char*)caller);
    nLen = strlen(caller); if(nLen > 20) nLen = 20;
    Radius::addAttribute(&rad, 31, strlen(caller), (unsigned char*)caller); // ¿¿¿¿ 

    int nLength = rad.len;
 	Radius::finishRadiusPacket(&rad);

    Radius::sendData(id, &rad, nLength, Radius::m_szRadiusTxIP, Radius::m_nRadiusTxPort, 3);

	logprintf(DEBUG_LEVEL1, "UserAuthRadius request : %d\n", id);

	return 0;
}

int UserAuthRadius(const char *username, const char *passwd, const char *caller, const char *callee)
{
	unsigned char buff[128] = {0,};
	int nLen, nNum;
	iUserAuthRadius(username, passwd, caller, callee);
	Radius::RADIUS *pRad;
	if(Radius::receiveResp(pRad)) 
	{
		if((*pRad).code == 2) 
		{   // ¿¿¿¿¿¿¿¿ Access-Accept(2)
			Radius::getAttribute(pRad, 27, nLen, buff); // Session-Timeout(27), ¿¿:¿¿,¿¿:-1 
			nNum = atoi((char*)buff);
			if (nNum<0) return -1;
			else return nNum;
		} 
		else if((*pRad).code == 3) // ¿¿¿¿¿¿¿¿ Access-Reject(3) 
			return -2;
		free(pRad);
	} else {
		return -3;
	}
	return -4;
}

// 3.   ¿¿¿¿ (¿¿¿¿, ¿¿¿¿)
int iChargeAccountRadius(const char *caller, int serviceType, const char *session_id, const char *state, const char *sclass, const char *callStartTime, const char *callEndTime )
{
	unsigned char id;
	Radius::RADIUS rad;
	int nLen;

	id = Radius::initRadiusPacket(&rad, 4);

	// Calling-Station-Id(31)
	Radius::trim((char*)caller);
    nLen = strlen(caller); if(nLen > 20) nLen = 20;
    Radius::addAttribute(&rad, 31, strlen(caller), (unsigned char*)caller); // ¿¿¿¿ 

	// Service-Type(6)
    unsigned int nServiceType = htonl((short)serviceType);
    Radius::addAttribute(&rad, 6, sizeof(nServiceType), (unsigned char*)&nServiceType); // ¿¿¿¿ Port 

    // Acct-Session-Id (44) : 070-, ¿¿¿¿¿¿
	Radius::trim((char*)session_id);
    nLen = strlen(session_id); if(nLen > 20) nLen = 20;
    Radius::addAttribute(&rad, 44, strlen(session_id), (unsigned char*)session_id); // session ID

	// State(24) : 82
    nLen = strlen(state); if(nLen > 20) nLen = 20;
 	Radius::addAttribute(&rad, 24, nLen, (unsigned char*)state);

    // Class(25) : ¿¿¿¿
    nLen = strlen(sclass); if(nLen > 20) nLen = 20;
 	Radius::addAttribute(&rad, 24, nLen, (unsigned char*)sclass);

    // unassigned(17) : ¿¿¿¿¿¿
	nLen = strlen(callStartTime); if(nLen > 14) nLen = 14;
    Radius::addAttribute(&rad, 17, nLen ,(unsigned char*)callStartTime); // ¿¿¿¿¿¿ 

    // unassigned(21) : ¿¿¿¿¿¿
	nLen = strlen(callEndTime); if(nLen > 14) nLen = 14;
    Radius::addAttribute(&rad, 21, nLen ,(unsigned char*)callEndTime); // ¿¿¿¿¿¿ 



    int nLength = rad.len;
 	Radius::finishRadiusPacket(&rad);

    Radius::sendData(id, &rad, nLength, Radius::m_szRadiusTxIP, Radius::m_nRadiusTxPort, 3);

	logprintf(DEBUG_LEVEL1, "ChargeAccountRadius request : %d\n", id);

	return 0;
}

int ChargeAccountRadius(const char *caller, int serviceType, const char *session_id, const char *state, const char *sclass, const char *callStartTime, const char *callEndTime )
{
	unsigned char buff[128] = {0,};
	int nLen = 10;
	iChargeAccountRadius(caller, serviceType, session_id, state, sclass, callStartTime, callEndTime);
	Radius::RADIUS *pRad;
	if(Radius::receiveResp(pRad)) 
	{
		if((*pRad).code == 5) // ¿¿¿¿¿¿ Account-Response(5) 
			nLen = 0;
		else	
			nLen = 102;
		free(pRad);
	}
	else 
	{
		nLen = 10;
	}
	return nLen;
}
#endif

#ifdef HDH_MODE
int	KeywordSearch(SAM_HEAD* pHead, char* strKeyword, int nPage)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s:%d\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
SOAPAction: \"urn:hangulsdl#kwordSearch3\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?><soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"><soap:Body><ns2321:kwordSearch3 xmlns:ns2321=\"urn:hangulsdl/\"><query xsi:type=\"xsd:string\">%s</query><page xsi:type=\"xsd:string\">%d</page><scale xsi:type=\"xsd:string\">%d</scale></ns2321:kwordSearch3></soap:Body></soap:Envelope>";

	char strBuffer[2048], strPage[1024], strRecvBuffer[8192], *ptrNext, *ptrIndex, strTemp[512], *ptrEnd;
	int nSize1, nSize2, fd, nCount, nIndex, nRtn, nXBus, nResult=0, nCurrentPage=0;
	struct timeval timeout;
	fd_set readfds;

//	nSize1 = sprintf(strPage, strBody, "keyword");
	nSize1 = sprintf(strPage, strBody, strKeyword, nPage, 5);
//	nSize2 = sprintf(strBuffer, strFormat, "/hangul_pilot_server/hangul_server.php", "211.113.32.78", 80, nSize1, strPage);
	nSize2 = sprintf(strBuffer, strFormat, g_strHDHEndPoint, g_strHDHIP, g_nHDHPort, nSize1, strPage);

	logprintf(DEBUG_LEVEL1, "KeywordSearch DEBUG Step#1\n%s\n", strBuffer);
	fd = TCP_ClientSendDataEx(g_strHDHIP, g_nHDHPort, nSize2, strBuffer, 5);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nHDH_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	logprintf(DEBUG_LEVEL1, "KeywordSearch DEBUG Step#2\n");
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
	
	nSize2 = 3;
	ptrIndex = strstr(strRecvBuffer, "\r\nContent-Length:");
	if (ptrIndex)
	{
			sscanf(ptrIndex+2, "Content-Length: %d", &nCount);
			ptrEnd = strstr(strRecvBuffer, "\r\n\r\n");
			nSize1 = nIndex - (ptrEnd-strRecvBuffer); //body
			logprintf(DEBUG_LEVEL1, "KeywordSearch DEBUG Step#3 Content-Length=%d\n", nCount);
			//add delay
			while ((nCount-nSize1)>0)
			{
				FD_ZERO(&readfds);
				FD_SET(fd, &readfds);
				timeout.tv_sec = 0;
				timeout.tv_usec = 400000;
				nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
				nIndex += read(fd, strRecvBuffer+nIndex, nSize1);
				nSize1 = nIndex - (ptrEnd-strRecvBuffer); //body
				nSize2--;
				if (nSize2==0) break;
			}
	}

#if 0
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nConf_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex += read(fd, strRecvBuffer+nIndex, sizeof(strRecvBuffer));
				IF (nIndex<0)
				{
					return 102;
				}
			}
	}
#endif
	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "KeywordSearch(%d) recv=%s\n", nIndex, strRecvBuffer);

	//<RESULT_CNT xsi:type="xsd:string">4</RESULT_CNT><TOTAL_CNT xsi:type="xsd:string">14</TOTAL_CNT><PAGE xsi:type="xsd:string">1</PAGE><SITEM xsi:type="SOAP-ENC:Array"
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_RESULT);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_RESULT_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+32, ptrEnd-ptrIndex-32);
		nRtn = atoi(strTemp);
	}
	else
		nRtn = 103;
	nCount = 0;
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_COUNT);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_COUNT_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+33, ptrEnd-ptrIndex-33);
		nCount = atoi(strTemp);
	}
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_RESULT_COUNT);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_RESULT_COUNT_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+34, ptrEnd-ptrIndex-34);
		nResult = atoi(strTemp);
	}
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_PAGE);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_PAGE_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+28, ptrEnd-ptrIndex-28);
		nCurrentPage = atoi(strTemp);
	}
	logprintf(DEBUG_LEVEL1, "KeywordSearch DEBUG Step#4, code=%d, total=%d, count=%d, page=%d\n", nRtn, nCount, nResult, nCurrentPage);
//	nXBus = 0;
	if (nRtn==200)
	{
		memcpy(&strBuffer, pHead, sizeof(SAM_HEAD));
		nIndex = sizeof(SAM_HEAD);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.total", PARAM_STX, nCount, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.count", PARAM_STX, nResult, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.page", PARAM_STX, nCurrentPage, PARAM_ETX);
		if (nCount>0)
		{
			ptrNext = strstr(strRecvBuffer, SOAP_HDH_ITEM);
			nCount = 0;
			while(ptrNext&&nIndex<1920)
			{
				ptrIndex = strstr(ptrNext, SOAP_HDH_KORURL);
				ptrEnd = strstr(ptrNext, SOAP_HDH_KORURL_END);
				if (ptrIndex&&ptrEnd)
				{
					if (ptrEnd-ptrIndex-30>320)
					{
						if (nIndex>1600) break; //%ED%95%99%EA%B5%90.%ED%99%88
                                                strncpy(strTemp, ptrIndex+30, 320);
                                                strTemp[320] = 0x00;
					}
					else
                                        {
						if (ptrEnd-ptrIndex-30+nIndex>1920) break; 
                                                strncpy(strTemp, ptrIndex+30, ptrEnd-ptrIndex-30);
                                                strTemp[ptrEnd-ptrIndex-30] = 0x00;
                                        }
					nIndex += sprintf(strBuffer+nIndex, "result.korurl[%d]=%c%s%c ", nCount, PARAM_STX, strTemp, PARAM_ETX);
					ptrNext = strstr(ptrEnd, SOAP_HDH_ITEM);
				}
				else break;
				nCount++;
			}
		}
		nXBus = msendsig(nIndex, SRM_00+pHead->board, SRM_MSG_ID, (unsigned char*)strBuffer);
		nRtn = 0;
	}
	logprintf(DEBUG_LEVEL2, "KeywordSearch Result(%d) board=%d ch=%d\n%s\n", nRtn, pHead->board, pHead->channel, strBuffer+sizeof(SAM_HEAD));
	return nRtn;
}

int	KeywordSearch5(SAM_HEAD* pHead, char* strKeyword, int nPage, char* strDongCode)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s:%d\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
SOAPAction: \"urn:hangulsdl#kwordSearch5\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?><soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"><soap:Body><ns2321:kwordSearch5 xmlns:ns2321=\"urn:hangulsdl/\"><query xsi:type=\"xsd:string\">%s</query><page xsi:type=\"xsd:string\">%d</page><scale xsi:type=\"xsd:string\">%d</scale><dong_cd xsi:type=\"xsd:string\">%s</dong_cd></ns2321:kwordSearch5></soap:Body></soap:Envelope>";

	char strBuffer[2048], strPage[1024], strRecvBuffer[8192], *ptrNext, *ptrIndex, strTemp[512], *ptrEnd;
	int nSize1, nSize2, fd, nCount, nIndex, nRtn, nXBus, nResult=0, nCurrentPage=0;
	struct timeval timeout;
	fd_set readfds;

//	nSize1 = sprintf(strPage, strBody, "keyword");
	nSize1 = sprintf(strPage, strBody, strKeyword, nPage, 5, strDongCode);
//	nSize2 = sprintf(strBuffer, strFormat, "/hangul_pilot_server/hangul_server.php", "211.113.32.78", 80, nSize1, strPage);
	nSize2 = sprintf(strBuffer, strFormat, g_strHDHEndPoint, g_strHDHIP, g_nHDHPort, nSize1, strPage);

	logprintf(DEBUG_LEVEL1, "KeywordSearch5 DEBUG Step#1\n%s\n", strBuffer);
	fd = TCP_ClientSendDataEx(g_strHDHIP, g_nHDHPort, nSize2, strBuffer, 5);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nHDH_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	logprintf(DEBUG_LEVEL1, "KeywordSearch5 DEBUG Step#2\n");
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
	
	nSize2 = 3;
	ptrIndex = strstr(strRecvBuffer, "\r\nContent-Length:");
	if (ptrIndex)
	{
			sscanf(ptrIndex+2, "Content-Length: %d", &nCount);
			ptrEnd = strstr(strRecvBuffer, "\r\n\r\n");
			nSize1 = nIndex - (ptrEnd-strRecvBuffer); //body
			logprintf(DEBUG_LEVEL1, "KeywordSearch5 DEBUG Step#3 Content-Length=%d\n", nCount);
			//add delay
			while ((nCount-nSize1)>0)
			{
				FD_ZERO(&readfds);
				FD_SET(fd, &readfds);
				timeout.tv_sec = 0;
				timeout.tv_usec = 400000;
				nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
				nIndex += read(fd, strRecvBuffer+nIndex, nSize1);
				nSize1 = nIndex - (ptrEnd-strRecvBuffer); //body
				nSize2--;
				if (nSize2==0) break;
			}
	}

#if 0
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nConf_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex += read(fd, strRecvBuffer+nIndex, sizeof(strRecvBuffer));
				IF (nIndex<0)
				{
					return 102;
				}
			}
	}
#endif
	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "KeywordSearch5(%d) recv=%s\n", nIndex, strRecvBuffer);

	//<RESULT_CNT xsi:type="xsd:string">4</RESULT_CNT><TOTAL_CNT xsi:type="xsd:string">14</TOTAL_CNT><PAGE xsi:type="xsd:string">1</PAGE><SITEM xsi:type="SOAP-ENC:Array"
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_RESULT);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_RESULT_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+32, ptrEnd-ptrIndex-32);
		nRtn = atoi(strTemp);
	}
	else
		nRtn = 103;
	nCount = 0;
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_COUNT);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_COUNT_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+33, ptrEnd-ptrIndex-33);
		nCount = atoi(strTemp);
	}
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_RESULT_COUNT);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_RESULT_COUNT_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+34, ptrEnd-ptrIndex-34);
		nResult = atoi(strTemp);
	}
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_PAGE);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_PAGE_END);
	if (ptrIndex&&ptrEnd)
	{
		memset(strTemp, 0x00, sizeof(strTemp));
		strncpy(strTemp, ptrIndex+28, ptrEnd-ptrIndex-28);
		nCurrentPage = atoi(strTemp);
	}
	logprintf(DEBUG_LEVEL1, "KeywordSearch5 DEBUG Step#4, code=%d, total=%d, count=%d, page=%d\n", nRtn, nCount, nResult, nCurrentPage);
//	nXBus = 0;
	if (nRtn==200)
	{
		memcpy(&strBuffer, pHead, sizeof(SAM_HEAD));
		nIndex = sizeof(SAM_HEAD);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.total", PARAM_STX, nCount, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.count", PARAM_STX, nResult, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.page", PARAM_STX, nCurrentPage, PARAM_ETX);
		if (nCount>0)
		{
			ptrNext = strstr(strRecvBuffer, SOAP_HDH_ITEM5);
			nCount = 0;
			while(ptrNext&&nIndex<1920)
			{
				ptrIndex = strstr(ptrNext, SOAP_HDH_KORURL);
				ptrEnd = strstr(ptrNext, SOAP_HDH_KORURL_END);
				if (ptrIndex&&ptrEnd)
				{
					if (ptrEnd-ptrIndex-30>320)
					{
						if (nIndex>1600) break; //%ED%95%99%EA%B5%90.%ED%99%88
                                                strncpy(strTemp, ptrIndex+30, 320);
                                                strTemp[320] = 0x00;
					}
					else
                                        {
						if (ptrEnd-ptrIndex-30+nIndex>1920) break; 
                                                strncpy(strTemp, ptrIndex+30, ptrEnd-ptrIndex-30);
                                                strTemp[ptrEnd-ptrIndex-30] = 0x00;
                                        }
					nIndex += sprintf(strBuffer+nIndex, "result.korurl[%d]=%c%s%c ", nCount, PARAM_STX, strTemp, PARAM_ETX);
				}
				ptrIndex = strstr(ptrNext, SOAP_HDH_DONG);
				ptrEnd = strstr(ptrNext, SOAP_HDH_DONG_END);
				if (ptrIndex&&ptrEnd)
				{
					if (ptrEnd-ptrIndex-30>320)
					{
						if (nIndex>1600) break; //%ED%95%99%EA%B5%90.%ED%99%88
                                                strncpy(strTemp, ptrIndex+31, 320);
                                                strTemp[320] = 0x00;
					}
					else
                                        {
						if (ptrEnd-ptrIndex-31+nIndex>1920) break; 
                                                strncpy(strTemp, ptrIndex+31, ptrEnd-ptrIndex-31);
                                                strTemp[ptrEnd-ptrIndex-31] = 0x00;
                                        }
					nIndex += sprintf(strBuffer+nIndex, "result.dongname[%d]=%c%s%c ", nCount, PARAM_STX, strTemp, PARAM_ETX);
				}
				// add by sungho.
				// 2009.11.30
				ptrIndex = strstr(ptrNext, SOAP_HDH_TELNUM);
				ptrEnd = strstr(ptrNext, SOAP_HDH_TELNUM_END);
				if (ptrIndex&&ptrEnd)
				{
					if (ptrEnd-ptrIndex-30>320)
					{
						if(nIndex>1600) break;
						strncpy(strTemp, ptrIndex+28, 320);
						strTemp[320] = 0x00;
					}
					else
					{
						if(ptrEnd-ptrIndex-28+nIndex>1920) break;
						strncpy(strTemp, ptrIndex+28, ptrEnd-ptrIndex-28);
						strTemp[ptrEnd-ptrIndex-28] = 0x00;
					}
					nIndex += sprintf(strBuffer+nIndex, "result.telnum[%d]=%c%s%c ", nCount, PARAM_STX, strTemp, PARAM_ETX);
				}
				else break;
				ptrNext = strstr(ptrEnd, SOAP_HDH_ITEM5);
				nCount++;
			}
		}
		nXBus = msendsig(nIndex, SRM_00+pHead->board, SRM_MSG_ID, (unsigned char*)strBuffer);
		nRtn = 0;
	}
	logprintf(DEBUG_LEVEL2, "KeywordSearch5 Result(%d) board=%d ch=%d\n%s\n", nRtn, pHead->board, pHead->channel, strBuffer+sizeof(SAM_HEAD));
	return nRtn;
}

int	GetPNumInfo(SAM_HEAD* pHead, char* strKORURL)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s:%d\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
SOAPAction: \"urn:hangulsdl#getPnumInfo\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?><soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"><soap:Body><ns4886:getPnumInfo xmlns=\"urn:hangulsdl\"><korurl xsi:type=\"xsd:string\">%s</korurl></ns4886:getPnumInfo></soap:Body></soap:Envelope>";

	char strBuffer[2048], strPage[1024], strRecvBuffer[2048], *ptrIndex, strTemp[16], *ptrEnd;
	int nSize1, nSize2, fd, nIndex, nRtn;
	struct timeval timeout;
	fd_set readfds;

//	nSize1 = sprintf(strPage, strBody, "KORURL");
	nSize1 = sprintf(strPage, strBody, strKORURL);
//	nSize2 = sprintf(strBuffer, strFormat, "/hangul_pilot_server/hangul_server.php", "211.113.32.78", 80, nSize1, strPage);
	nSize2 = sprintf(strBuffer, strFormat, g_strHDHEndPoint, g_strHDHIP, g_nHDHPort, nSize1, strPage);

	fd = TCP_ClientSendData(g_strHDHIP, g_nHDHPort, nSize2, strBuffer);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nHDH_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
#if 0
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nConf_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
#endif
	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "GetPNumInfo(%d) recv=%s\n", nIndex, strRecvBuffer);

	nRtn = 103;
	memset(strTemp, 0x00, sizeof(strTemp));
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_RESULT);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_RESULT_END);
	if (ptrIndex&&ptrEnd)
	{
		strncpy(strTemp, ptrIndex+32, ptrEnd-ptrIndex-32);
		nRtn = atoi(strTemp);
	}
	memset(strTemp, 0x00, sizeof(strTemp));
	ptrIndex = strstr(strRecvBuffer, SOAP_HDH_PNUM);
	ptrEnd = strstr(strRecvBuffer, SOAP_HDH_PNUM_END);
	if (ptrIndex&&ptrEnd)
	{
		strncpy(strTemp, ptrIndex+28, ptrEnd-ptrIndex-28);
	}
	logprintf(DEBUG_LEVEL2, "GetPNumInfo Result(%d) pnum=%s\n", nRtn, strTemp);
	if (nRtn==200)
	{
		memcpy(&strBuffer, pHead, sizeof(SAM_HEAD));
		nIndex = sizeof(SAM_HEAD);
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.pnum", PARAM_STX, strTemp, PARAM_ETX);
		msendsig(nIndex, SRM_00+pHead->board, SRM_MSG_ID, (unsigned char*)strBuffer);
		nRtn = 0;
	}
	return nRtn;
}
#endif

#ifdef MMRI_MODE
int	MMRISearch(SAM_HEAD* pHead, char* strFUNC, char* strMODE, char* strQUERY, char* strINDEX, char* strPG, 
				char* strSCALE, char* strZIPCODE, char* strCURR_PG, char* strREQ_PG, char* strTQUERY)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=ISO-8859-1\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s\r\n\
Cache-Control: no-cache\r\n\
SOAPAction: \"urn:wsdl#HomeHub\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"ISO-8859-1\"?><SOAP-ENV:Envelope SOAP-ENV:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" xmlns:SOAP-ENV=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:SOAP-ENC=\"http://schemas.xmlsoap.org/soap/encoding/\"><SOAP-ENV:Body><HomeHub><FUNC xsi:type=\"xsd:string\">%s</FUNC><MODE xsi:type=\"xsd:string\">%s</MODE><QUERY xsi:type=\"xsd:string\">%s</QUERY><INDEX xsi:type=\"xsd:string\">%s</INDEX><PG xsi:type=\"xsd:string\">%s</PG><SCALE xsi:type=\"xsd:string\">%s</SCALE><ZIPCODE xsi:type=\"xsd:string\">%s</ZIPCODE><CURR_PG xsi:type=\"xsd:string\">%s</CURR_PG><REQ_PG xsi:type=\"xsd:string\">%s</REQ_PG><T_QUERY xsi:type=\"xsd:string\">%s</T_QUERY></HomeHub></SOAP-ENV:Body></SOAP-ENV:Envelope>";

	char strBuffer[4096], strPage[2048], strRecvBuffer[8192], *ptrNext, *ptrIndex, strTemp[1024], *ptrEnd;
	int nSize1, nSize2, fd, nCount, nIndex, nRtn, nXBus, nResult=0, nCurrentPage=0;
	struct timeval timeout;
	fd_set readfds;

	memset(strPage, 0x00, sizeof(strPage));
	memset(strBuffer, 0x00, sizeof(strBuffer));
	nSize1 = sprintf(strPage, strBody, strFUNC, strMODE, strQUERY, strINDEX, strPG, strSCALE, strZIPCODE, strCURR_PG, strREQ_PG, strTQUERY);
	nSize2 = sprintf(strBuffer, strFormat, g_strMMRIEndPoint, g_strMMRIHost, nSize1, strPage);

	logprintf(DEBUG_LEVEL1, "MMRI-Search DEBUG Step#1 full size=%d, data size=%d\n%s\n", nSize2, nSize1, strBuffer);
	fd = TCP_ClientSendDataEx(g_strMMRIIP, g_nMMRIPort, nSize2, strBuffer, 5);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nMMRI_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	logprintf(DEBUG_LEVEL1, "MMRI-Search DEBUG Step#2\n");
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
	
	nSize2 = 3;
	ptrIndex = strstr(strRecvBuffer, "\r\nContent-Length:");
	if (ptrIndex)
	{
			sscanf(ptrIndex+2, "Content-Length: %d", &nCount);
			ptrEnd = strstr(strRecvBuffer, "\r\n\r\n");
			nSize1 = nIndex - (ptrEnd-strRecvBuffer); //body
			logprintf(DEBUG_LEVEL1, "MMRI-Search DEBUG Step#3 Content-Length=%d\n", nCount);
			//add delay
			while ((nCount-nSize1)>0)
			{
				FD_ZERO(&readfds);
				FD_SET(fd, &readfds);
				timeout.tv_sec = 0;
				timeout.tv_usec = 500000;
				nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
				nIndex += read(fd, strRecvBuffer+nIndex, nSize1);
				nSize1 = nIndex - (ptrEnd-strRecvBuffer); //body
				nSize2--;
				if (nSize2==0) break;
			}
	}

	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "MMRI-Search(%d) recv=%s\n", nIndex, strRecvBuffer);

	memset(strTemp, 0x00, sizeof(strTemp));
	ptrIndex = strstr(strRecvBuffer, SOAP_MMRI_RESULT);
	if (ptrIndex)
	{
		ptrEnd = strchr(ptrIndex+12, '\"');
		if (ptrEnd)
		{
			strncpy(strTemp, ptrIndex+11, ptrEnd-ptrIndex-11);
			nResult = atoi(strTemp);
			if (nResult==0)
				nRtn = 100;
			else
				nRtn = nResult;
		}
	}
	else
		nRtn = 103;
	ptrIndex = strstr(strRecvBuffer, SOAP_MMRI_COLLECT);
	ptrEnd = strstr(strRecvBuffer, SOAP_MMRI_COLLECT_END);
	memset(strTemp, 0x00, sizeof(strTemp));
	if (ptrIndex&&ptrEnd)
	{
		if (ptrEnd-ptrIndex>sizeof(strTemp))
			strncpy(strTemp, ptrIndex+3, sizeof(strTemp)-3);
		else
			strncpy(strTemp, ptrIndex+3, ptrEnd-ptrIndex-3);
	}
	else
	{
		nRtn = 103;
	}
	logprintf(DEBUG_LEVEL1, "MMRI-Search DEBUG Step#4, code=%d, collection=%s\n", nRtn, strTemp);
	memcpy(&strBuffer, pHead, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);
	if (nRtn==100)
	{
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.collection", PARAM_STX, strTemp, PARAM_ETX);
	}
	else
	{
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nRtn, PARAM_ETX);
	}
	nXBus = msendsig(nIndex, SRM_00+pHead->board, SRM_MSG_ID, (unsigned char*)strBuffer);
	nRtn = 0;
	logprintf(DEBUG_LEVEL2, "MMRI-Search Result(%d) board=%d ch=%d\n%s\n", nRtn, pHead->board, pHead->channel, strBuffer+sizeof(SAM_HEAD));
	return nRtn;
}


int base64_decode(char *text, unsigned char *dst, int numBytes)
{
	const char* cp;
	int space_idx, phase;
	int d, prev_d = 0;
	unsigned char c;

	space_idx = 0;
	phase = 0;

	for(cp = text; *cp != '\0'; ++cp)
	{
		d = DecodeMimeBase64[(int) *cp];
		if(d != -1)
		{
			switch(phase)
			{
				case 0:
					++phase;
					break;
				case 1:
					c = ((prev_d << 2) | ((d & 0x30) >> 4));
					if(space_idx < numBytes)
						dst[space_idx++] = c;
					++phase;
					break;
				case 2:
					c = (((prev_d & 0xf) << 4) | ((d & 0x3c) >> 2));
					if(space_idx < numBytes)
						dst[space_idx++] = c;
					++phase;
					break;
				case 3:
					c = (((prev_d & 0x03) << 6) | d);
					if(space_idx < numBytes)
						dst[space_idx++] = c;
					phase = 0;
					break;
			}
			prev_d = d;
		}
	}

	return space_idx;

}


int MMRIWSearch(SAM_HEAD* pHead, char* strFUNC, char* strMODE, char* strQUERY, char* strINDEX, char* strPG,
                         char* strSCALE, char* strZIPCODE, char* strCURR_PG, char* strREQ_PG, char* strTQUERY)
{

	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=euc-kr\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s\r\n\
Cache-Control: no-cache\r\n\
SOAPAction: \"urn:wsdl#SVC_LIFE_WEATHER\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"euc-kr\"?><SOAP-ENV:Envelope SOAP-ENV:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" xmlns:SOAP-ENV=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:SOAP-ENC=\"http://schemas.xmlsoap.org/soap/encoding/\" xmlns:tns=\"urn:LIFE_WEATHER\"><SOAP-ENV:Body><LIFE_WEATHER><FUNC xsi:type=\"xsd:string\">%s</FUNC><MODE xsi:type=\"xsd:string\">%s</MODE><QUERY xsi:type=\"xsd:string\">%s</QUERY><INDEX xsi:type=\"xsd:string\">%s</INDEX><PG xsi:type=\"xsd:string\">%s</PG><SCALE xsi:type=\"xsd:string\">%s</SCALE><AREACODE xsi:type=\"xsd:string\">%s</AREACODE><CURR_PG xsi:type=\"xsd:string\">%s</CURR_PG><REQ_PG xsi:type=\"xsd:string\">%s</REQ_PG><T_QUERY xsi:type=\"xsd:string\">%s</T_QUERY></LIFE_WEATHER></SOAP-ENV:Body></SOAP-ENV:Envelope>";

	char strBuffer[4096], strPage[2048], strRecvBuffer[8192], *ptrNext, *ptrIndex, strTemp[2048], *ptrEnd;
	int nSize1, nSize2, fd, nCount, nIndex, nRtn, nXBus, nResult=0, nCurrentPage=0;
	int len_b64;
	char temp_base64[1024];	
	struct timeval timeout;
	fd_set readfds;

	memset(strPage, 0x00, sizeof(strPage));
	memset(strBuffer, 0x00, sizeof(strBuffer));
	nSize1 = sprintf(strPage, strBody, strFUNC, strMODE, strQUERY, strINDEX, strPG, strSCALE, strZIPCODE, strCURR_PG, strREQ_PG, strTQUERY);
	nSize2 = sprintf(strBuffer, strFormat, g_strMMRIWEndPoint, g_strMMRIWHost, nSize1, strPage);

	logprintf(DEBUG_LEVEL1, "MMRI-Weather-Search DEBUG Step#1 full size=%d, data size=%d\n%s\n", nSize2, nSize1, strBuffer);

	fd = TCP_ClientSendDataEx(g_strWMMRIIP, g_nWMMRIPort, nSize2, strBuffer, 5);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nMMRI_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	logprintf(DEBUG_LEVEL1, "MMRI-Weather-Search DEBUG Step#2\n");
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}

	nSize2 = 3;
	ptrIndex = strstr(strRecvBuffer, "\r\nContent-Length:");
	if (ptrIndex)
	{
			sscanf(ptrIndex+2, "Content-Length: %d", &nCount);
			ptrEnd = strstr(strRecvBuffer, "\r\n\r\n");
			nSize1 = nIndex - (ptrEnd-strRecvBuffer); //body
			logprintf(DEBUG_LEVEL1, "MMRI-Wearther-Search DEBUG Step#3 Content-Length=%d\n", nCount);
			//add delay
			while ((nCount-nSize1)>0)
			{
				FD_ZERO(&readfds);
				FD_SET(fd, &readfds);
				timeout.tv_sec = 0;
				timeout.tv_usec = 500000;
				nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
				nIndex += read(fd, strRecvBuffer+nIndex, nSize1);
				nSize1 = nIndex - (ptrEnd-strRecvBuffer); //body
				nSize2--;
				if (nSize2==0) break;
			}
	}

	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "MMRI-Weather-Search(%d) recv=%s\n", nIndex, strRecvBuffer);

	// Base64Decoding 

//	char test_data[2048]="<?xml version=\"1.0\" encoding=\"ISO-8859-1\"?><soapenv:Envelope xmlns:soapenv=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"><soapenv:Body><LIFE_WEATHERResponse xmlns=\"http://homehub.service\"><LIFE_WEATHERReturn>PD94bWwgdmVyc2lvbj0iMS4wIiBlbmNvZGluZz0iZXVjLWtyIj8+CjxyZXN1bHQ+Cgk8bXNnIGNvZGU9JzAnPjwhW0NEQVRBW09LXV0+PC9tc2c+Cgk8UkVRVUVTVF9JTkZPPgoJCTxGVU5DPjwvRlVOQz4KCQk8TU9ERT48L01PREU+CgkJPFFVRVJZPjwvUVVFUlk+CgkJPElOREVYPjwvSU5ERVg+CgkJPFBHPjwvUEc+CgkJPFNDQUxFPjwvU0NBTEU+CgkJPEFSRUFDT0RFPjwvQVJFQUNPREU+CgkJPENVUlJfUEc+PC9DVVJSX1BHPgoJCTxSRVFfUEc+PC9SRVFfUEc+CgkJPFRfUVVFUlk+PC9UX1FVRVJZPgoJPC9SRVFVRVNUX0lORk8+Cgk8Qz4KCQk8TT48L00+CgkJPFRRPjwvVFE+CgkJPEw+vK2/7y+w5rHiILytv+88L0w+CgkJPFIgdHA9IjEiIHA9IjEiPgoJCQk8TiBuPSIxIj6/wLTDs6++vjwvTj4KCQkJPE4gbj0iMiI+s7vAz7Ovvr48L04+CgkJCTxOIG49IjMiPsHWsKOzr76+PC9OPgoJCQk8TiBuPSI0Ij7B9r+qvLPBpDwvTj4KCQk8L1I+Cgk8L0M+CjwvcmVzdWx0Pg==</LIFE_WEATHERReturn></LIFE_WEATHERResponse></soapenv:Body></soapenv:Envelope>";

	memset(strTemp, 0x00, sizeof(strTemp));
	memset(temp_base64, 0x00, sizeof(temp_base64));
	ptrIndex = strstr(strRecvBuffer, SOAP_MMRI_WEATHER);
	ptrEnd = strstr(strRecvBuffer, SOAP_MMRI_WEATHER_END);
//	ptrIndex = strstr(test_data, SOAP_MMRI_WEATHER);
//	ptrEnd = strstr(test_data, SOAP_MMRI_WEATHER_END);

	if(ptrIndex&&ptrEnd)
	{
		if(ptrEnd-ptrIndex > sizeof(strTemp))
			strncpy(strTemp, ptrIndex+29, sizeof(strTemp)-29);
		else
			strncpy(strTemp, ptrIndex+29, ptrEnd-ptrIndex-29);	
	}

	len_b64 = base64_decode(strTemp, (unsigned char*)temp_base64, strlen(strTemp));
	logprintf(DEBUG_LEVEL2, "MMRI-Weather-Search(step#4) data=%s\n", temp_base64);

	memset(strTemp, 0x00, sizeof(strTemp));
	ptrIndex = strstr(temp_base64, SOAP_MMRI_RESULT);
	if (ptrIndex)
	{
		ptrEnd = strchr(ptrIndex+12, '\"');
		if (ptrEnd)
                {
			strncpy(strTemp, ptrIndex+11, ptrEnd-ptrIndex-11);
			nResult = atoi(strTemp);
			if (nResult==0)
				nRtn = 100;
			else
				nRtn = nResult;
		}
	}
	else
		nRtn = 103;
	ptrIndex = strstr(temp_base64, SOAP_MMRI_COLLECT);
	ptrEnd = strstr(temp_base64, SOAP_MMRI_COLLECT_END);
	
	memset(strTemp, 0x00, sizeof(strTemp));
	if (ptrIndex&&ptrEnd)
	{
		if (ptrEnd-ptrIndex>sizeof(strTemp))
		{
			strncpy(strTemp, ptrIndex+3, sizeof(strTemp)-3);
		}
		else
		{
			strncpy(strTemp, ptrIndex+3, ptrEnd-ptrIndex-3);
		}
	}
//      logprintf(DEBUG_LEVEL1, "MMRI-Search DEBUG Step#4, code=%d, collection=%s\n", nRtn, strTemp);

	memcpy(&strBuffer, pHead, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);
	if (nRtn==100)
	{
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		nIndex += sprintf(strBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.collection", PARAM_STX, strTemp, PARAM_ETX);
	}
	else
	{
		nIndex += sprintf(strBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nRtn, PARAM_ETX);
	}
	nXBus = msendsig(nIndex, SRM_00+pHead->board, SRM_MSG_ID, (unsigned char*)strBuffer);
	nRtn = 0;
	logprintf(DEBUG_LEVEL2, "MMRI-Weather-Search Result(%d) board=%d ch=%d\n%s\n", nRtn, pHead->board, pHead->channel, strBuffer+sizeof(SAM_HEAD));
	return nRtn;

}
#endif

#ifdef LS_MODE
int GetSoIPDongLoc(SAM_HEAD* pHead, char* strpSAID, char* strTeluri, char* strIP, char* strlocDong)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Host: %s\r\n\
User-Agent: Axis/1.2\r\n\
Cache-Control: no-cache\r\n\
Content-Type: text/xml; charset=UTF-8\r\n\
SOAPAction: \"urn:wsdl#MultiringOpenApi\"\r\n\
Content-Length: %d\r\n\r\n%s";


char *strBody = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><SOAP-ENV:Envelope SOAP-ENV:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" xmlns:SOAP-ENV=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:SOAP-ENC=\"http://schemas.xmlsoap.org/soap/encoding/\"><SOAP-ENV:Body><GetSoIPDongLoc><odate xsi:type=\"xsd:string\">%s</odate><pSAID xsi:type=\"xsd:string\">%s</pSAID><telUri xsi:type=\"xsd:string\">%s</telUri><IP xsi:type=\"xsd:string\">%s</IP></GetSoIPDongLoc></SOAP-ENV:Body></SOAP-ENV:Envelope>";


	char strBuffer[2048], strPage[1024], strRecvBuffer[1024], *ptrNext, *ptrIndex, strTemp[101], *ptrEnd;
	char odate[15], temptime[15], telnum[15], change_utf[2048];
	int nSize1, nSize2, nSize3, fd, nCount, nIndex, nRtn, nXBus, nResult=0, nCurrentPage=0, temp_num;
	struct timeval timeout;
        fd_set readfds;

	memset(strPage, 0x00, sizeof(strPage));
        memset(strBuffer, 0x00, sizeof(strBuffer));
	memset(odate, 0x00, sizeof(odate));
	memset(telnum, 0x00, sizeof(telnum));
	memset(change_utf, 0x00, sizeof(change_utf));

	

	if(strTeluri[1] != '7')
	{
//		temp_num = atoi(strTeluri);
//		sprintf(telnum, "%d", temp_num);
		strcpy(telnum, &strTeluri[1]);
//		logprintf(DEBUG_LEVEL1, " DEBUG Step#0 strTeluri=%s, temp_num=%d, telnum=%s\n%s\n",strTeluri, temp_num, telnum); // 20240426 kdh - del
		logprintf(DEBUG_LEVEL1, " DEBUG Step#0 strTeluri=%s, temp_num=%d, telnum=%s\n\n",strTeluri, temp_num, telnum); // 20240426 kdh - log param mismatch
	}
	else
	{
		strcpy(telnum, strTeluri);
	}

	maketime(temptime);
	strncpy(odate, temptime, sizeof(temptime)-1);
	nSize1 = sprintf(strPage, strBody, odate, strpSAID, telnum, strIP);
	nSize2 = sprintf(strBuffer, strFormat, g_strLSendPoint, g_strLSHost, nSize1, strPage);

	logprintf(DEBUG_LEVEL1, "MTRG-GetSoIPDongLoc DEBUG Step#1 full size=%d, data size=%d\n%s\n",nSize2, nSize1, strBuffer);

	fd = TCP_ClientSendDataEx(g_strLSIP, g_nLSPort, nSize2, strBuffer, 5);
	if(fd < 0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nLS_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	logprintf(DEBUG_LEVEL1, "MTRG-GetSoIPDongLoc DEBUG Step#2\n");
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if(FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if(nIndex<0)
				{
					return 102;
				}
			}	
	}

	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL1, "MTRG-GetSoIPDongLoc(%d) recv=%s\n", nIndex, strRecvBuffer);

	nIndex = 103;
	memset(strTemp, 0x00, sizeof(strTemp));
	memset(strlocDong, 0x00, sizeof(strlocDong));
	ptrIndex = strstr(strRecvBuffer, STR_LOCDONG_BEGIN);
	ptrEnd = strstr(strRecvBuffer, STR_LOCDONG_END);

	if(ptrIndex&&ptrEnd)
	{
		strncpy(strlocDong, ptrIndex+9, ptrEnd-ptrIndex-9);
		logprintf(DEBUG_LEVEL1, "######## strlocDong=%s ###########\n", strlocDong);
	}
	
	ptrIndex = strstr(strRecvBuffer, STR_RC_BEGIN);
	ptrEnd = strstr(strRecvBuffer, STR_RC_END);
	if(ptrIndex&&ptrEnd)
	{
		strncpy(strTemp, ptrIndex+4, ptrEnd-ptrIndex-4);
		nIndex = atoi(strTemp);
	}

	if(nIndex != 200 && nIndex != 103)
	{
	        ptrIndex = strstr(strRecvBuffer, STR_RCMSG_BEGIN);
	        ptrEnd = strstr(strRecvBuffer, STR_RCMSG_END);
		memset(strTemp, 0x00, sizeof(strTemp));
		
		if(ptrIndex&&ptrEnd)
		{
			strncpy(strTemp, ptrIndex+7, ptrEnd-ptrIndex-7);
			logprintf(DEBUG_LEVEL2, "MTRG-GetSoIPDongLoc fail(%d) rcmsg=%s\n", nIndex, strTemp);
		}
	}

	return nIndex;
}
#endif

#ifdef IPHONE_MODE
int IPHONE_SEND_CID(char* callerNum, char* callId, char* asId, char* notiPhoneType, char* notiReturnToken)
{
        char *strFormat = "POST /services/callControl?wsdl HTTP/1.0\r\n\
Host: %s\r\n\
SOAPAction: \"\"\r\n\
Accept: application/soap+xml, application/dime, multipart/related, text/*\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
Content-Type: text/xml; charset=UTF-8\r\n\
Content-Length: %d\r\n\r\n%s";

char *strBody = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><env:Envelope xmlns:env=\"http://schemas.xmlsoap.org/soap/envelope/\"><env:Body><ns:sendNotiCID xmlns:ns=\"urn:iPhoneAPI\"><callerNum>%s</callerNum><callerInfo></callerInfo><callId>%s</callId><asId>%s</asId><notiPhoneType>%s</notiPhoneType><notiReturnToken>%s</notiReturnToken><action>sendNotiCID</action></ns:sendNotiCID></env:Body></env:Envelope>";

        char strBuffer[2048], strPage[1024], strRecvBuffer[1024], *ptrNext, *ptrIndex, strTemp[101], *ptrEnd;
        char odate[15], rc[5], rmsg[1000];
        int nSize1, nSize2, nSize3, fd, nCount, nIndex, nRtn, nXBus, nResult=0, nCurrentPage=0, temp_num;
        struct timeval timeout;
        fd_set readfds;

        memset(strPage, 0x00, sizeof(strPage));
        memset(strBuffer, 0x00, sizeof(strBuffer));
        memset(odate, 0x00, sizeof(odate));

	logprintf(DEBUG_LEVEL2, "test1\n");

        nSize1 = sprintf(strPage, strBody, callerNum, callId, asId, notiPhoneType, notiReturnToken);
     
	logprintf(DEBUG_LEVEL2, "test2\n");

        nSize2 = sprintf(strBuffer, strFormat, g_strIPHONEHost, nSize1, strPage);

        logprintf(DEBUG_LEVEL1, "IPHONE sendNotiCID DEBUG Step#1 full size=%d, data size=%d\n%s\n",nSize2, nSize1, strBuffer);

        fd = TCP_ClientSendDataEx(g_strIPHONEip, g_nIPHONEPort, nSize2, strBuffer, 5);
        if(fd < 0)
        {
                return 101;
        }
        FD_ZERO(&readfds);
        FD_SET(fd, &readfds);
        timeout.tv_sec = g_nLS_Timeout;
        timeout.tv_usec = 0;
        nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
        logprintf(DEBUG_LEVEL1, "IPHONE sendNotiCID DEBUG Step#2\n");
        switch (nRtn)
        {
                case -1 : //error
                case 0  : //timeout
                        close(fd);
                        return 102;
                case 1  :
                        if(FD_ISSET(fd, &readfds))
                        {
                                nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
                                if(nIndex<0)
                                {
                                        return 102;
                                }
                        }
        }

        close(fd);
        strRecvBuffer[nIndex] = '\0';
        logprintf(DEBUG_LEVEL1, "sendNotiCID (%d) recv=%s\n", nIndex, strRecvBuffer);

        nIndex = 103;
        memset(rmsg, 0x00, sizeof(strTemp));
        memset(rc, 0x00, sizeof(rc));

        ptrIndex = strstr(strRecvBuffer, STR_IPHONE_RC_BEGIN);
        ptrEnd = strstr(strRecvBuffer, STR_IPHONE_RC_END);

        if(ptrIndex&&ptrEnd)
        {
                strncpy(rc, ptrIndex+34, ptrEnd-ptrIndex-34);
                nIndex = atoi(rc);
        }

        if(nIndex != 200)
        {

                ptrIndex = strstr(strRecvBuffer, STR_IPHONE_MSG_BEGIN);
                ptrEnd = strstr(strRecvBuffer, STR_IPHONE_MSG_END);
                if(ptrIndex&&ptrEnd)
                {
                        strncpy(rmsg, ptrIndex+33, ptrEnd-ptrIndex-33);
                        logprintf(DEBUG_LEVEL2, "IPHONE sendNotiCID fail(%d) rcmsg=%s\n", nIndex, rmsg);
                }
		return nIndex;
        }

        logprintf(DEBUG_LEVEL2, "IPHONE sendNotiCID success(%d)\n", nIndex);
        return nIndex;
}


int IPHONE_END_CID(SAM_HEAD* pHead, char* callerNum, char* cause, char* notiPhoneType, char* notiReturnToken)
{
        char *strFormat = "POST /services/callControl?wsdl HTTP/1.0\r\n\
Host: %s\r\n\
SOAPAction: \"\"\r\n\
Accept: application/soap+xml, application/dime, multipart/related, text/*\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
Content-Type: text/xml; charset=UTF-8\r\n\
Content-Length: %d\r\n\r\n%s";

char *strBody = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><env:Envelope xmlns:env=\"http://schemas.xmlsoap.org/soap/envelope/\"><env:Body><ns:sendTermCID xmlns:ns=\"urn:iPhoneAPI\"><callerNum>%s</callerNum><cause>%s</cause><notiPhoneType>%s</notiPhoneType><notiReturnToken>%s</notiReturnToken><action>sendTermCID</action></ns:sendTermCID></env:Body></env:Envelope>";

        char strBuffer[2048], strPage[1024], strRecvBuffer[1024], *ptrNext, *ptrIndex, strTemp[101], *ptrEnd;
        char odate[15], rc[5], rmsg[1000];
        int nSize1, nSize2, nSize3, fd, nCount, nIndex, nRtn, nXBus, nResult=0, nCurrentPage=0, temp_num;
        struct timeval timeout;
        fd_set readfds;

        memset(strPage, 0x00, sizeof(strPage));
        memset(strBuffer, 0x00, sizeof(strBuffer));
        memset(odate, 0x00, sizeof(odate));

        nSize1 = sprintf(strPage, strBody, callerNum, cause, notiPhoneType, notiReturnToken);
        nSize2 = sprintf(strBuffer, strFormat, g_strIPHONEHost, nSize1, strPage);

        logprintf(DEBUG_LEVEL1, "IPHONE sendTermCID DEBUG Step#1 full size=%d, data size=%d\n%s\n",nSize2, nSize1, strBuffer);

        fd = TCP_ClientSendDataEx(g_strIPHONEip, g_nIPHONEPort, nSize2, strBuffer, 5);
        if(fd < 0)
        {
                return 101;
        }
        FD_ZERO(&readfds);
        FD_SET(fd, &readfds);
        timeout.tv_sec = g_nLS_Timeout;
        timeout.tv_usec = 0;
        nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
        logprintf(DEBUG_LEVEL1, "IPHONE sendTermCID DEBUG Step#2\n");

        switch (nRtn)
        {
                case -1 : //error
                case 0  : //timeout
                        close(fd);
                        return 102;
                case 1  :
                        if(FD_ISSET(fd, &readfds))
                        {
                                nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
                                if(nIndex<0)
                                {
                                        return 102;
                                }
                        }
        }

        close(fd);
        strRecvBuffer[nIndex] = '\0';
        logprintf(DEBUG_LEVEL1, "sendTermCID (%d) recv=%s\n", nIndex, strRecvBuffer);

        nIndex = 103;
        memset(rmsg, 0x00, sizeof(strTemp));
        memset(rc, 0x00, sizeof(rc));

        ptrIndex = strstr(strRecvBuffer, STR_IPHONE_RC_BEGIN);
        ptrEnd = strstr(strRecvBuffer, STR_IPHONE_RC_END);

        if(ptrIndex&&ptrEnd)
        {
                strncpy(rc, ptrIndex+34, ptrEnd-ptrIndex-34);
                nIndex = atoi(rc);
        }

        if(nIndex != 200)
        {

                ptrIndex = strstr(strRecvBuffer, STR_IPHONE_MSG_BEGIN);
                ptrEnd = strstr(strRecvBuffer, STR_IPHONE_MSG_END);
                if(ptrIndex&&ptrEnd)
                {
                        strncpy(rmsg, ptrIndex+33, ptrEnd-ptrIndex-33);
                        logprintf(DEBUG_LEVEL2, "IPHONE sendTermCID fail(%d) rcmsg=%s\n", nIndex, rmsg);
                }
		return nIndex;
        }

        logprintf(DEBUG_LEVEL2, "IPHONE sendTermCID success(%d)\n", nIndex);
        return nIndex;
}

#endif


#ifdef MCTS_MODE
int ParseSOAPAddress(char* strReqAddr, char* strHost, char* strPort, char* strEndPoint)
{
	char *ptrHost, *ptrIndex, *ptrEnd;
	//    http:// HOST : PORT / EndPoint
	strcpy(strPort, "80");
	if (strstr(strReqAddr, "http://")==strReqAddr)
	{
		ptrHost = strReqAddr+7;
	}
	else
	{
		ptrHost = strReqAddr;
	}
	ptrIndex = strchr(ptrHost, ':');
	ptrEnd = strchr(ptrHost, '/');
	if (!ptrEnd)
			return -1;
	if (ptrIndex)
	{
		strncpy(strHost, ptrHost, ptrIndex-ptrHost);
		strncpy(strPort, ptrIndex+1, ptrEnd-ptrIndex-1);
		strcpy(strEndPoint, ptrEnd);
	}
	else
	{
		strncpy(strHost, ptrHost, ptrEnd-ptrHost);
		strcpy(strEndPoint, ptrEnd);
	}
	return 0;
}

int	SendMCTSResult(char* strResult, char* strReqId, char* strReqAddr, char* strTime, char* strEndTime,
				char* strDuration, char* strCaller, char* strCallee)
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s:%s\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
SOAPAction: \"\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?><soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"><soap:Body><ns1:ClickToCallResult xmlns:ns1=\"ASRPC\"><String_1 xsi:type=\"xsd:string\">%s</String_1></ns1:ClickToCallResult></soap:Body></soap:Envelope>";

	char *strXML = "&lt;?xml version=&apos;1.0&apos; encoding=&apos;utf-8&apos;?&gt;&lt;asdocument&gt;&lt;type&gt;Request&lt;/type&gt;&lt;date&gt;20041019173504&lt;/date&gt;&lt;action&gt;connect&lt;/action&gt;&lt;phoneno&gt;%s&lt;/phoneno&gt;&lt;billno&gt;%s&lt;/billno&gt;&lt;data&gt;&lt;req_id&gt;%s&lt;/req_id&gt;&lt;caller_no&gt;%s&lt;/caller_no&gt;&lt;callee_no&gt;%s&lt;/callee_no&gt;&lt;call_time&gt;%s&lt;/call_time&gt;&lt;call_duration&gt;%s&lt;/call_duration&gt;&lt;call_result&gt;%s&lt;/call_result&gt;&lt;/data&gt;&lt;/asdocument&gt;";

	char strBuffer[2048], strData[1024], strPage[1024], strRecvBuffer[2048];
	char strEndPoint[128], strHost[32], strPort[8];
	int nSize1, nSize2, fd, nIndex, nRtn, nPort;
	struct timeval timeout;
	fd_set readfds;
	
#if 0
	memset(strBuffer, 0x00, sizeof(strBuffer));	
	sprintf(strBuffer, "INSERT TBL_CLICKTOCALL_LOG (REQ_ID, CALLEE_NO, CALL_START, CALL_END, RESULT) values ('%s', '%s', '%s', '%s', '%s')", 
			strReqId, strCallee, strTime, strEndTime, strResult);
	send_sql(strBuffer);
#endif

	memset(strHost, 0x00, sizeof(strHost));
	memset(strPort, 0x00, sizeof(strPort));
	memset(strEndPoint, 0x00, sizeof(strEndPoint));
	nRtn = ParseSOAPAddress(strReqAddr, strHost, strPort, strEndPoint);
//	logprintf(DEBUG_LEVEL2, "SendMCTS Parse result=%d, host=%s:%s, EndPoint=%s\n", nRtn, strHost, strPort, strEndPoint);
	if (nRtn<0)
			return 101;
	sprintf(strData, strXML, strCaller, strCaller, strReqId, strCaller, strCallee, strTime, strDuration, strResult);
	nSize1 = sprintf(strPage, strBody, strData);
	nSize2 = sprintf(strBuffer, strFormat, strEndPoint, strHost, strPort, nSize1, strPage);

	nPort = atoi(strPort);
	fd = TCP_ClientSendDataEx(strHost, nPort, nSize2, strBuffer, 5);
	if (fd<0)
	{
		return 101;
	}
	FD_ZERO(&readfds);
	FD_SET(fd, &readfds);
	timeout.tv_sec = g_nHDH_Timeout;
	timeout.tv_usec = 0;
	nRtn = select(fd+1, &readfds, NULL, NULL, &timeout);
	switch (nRtn)
	{
		case -1 : //error
		case 0  : //timeout
			close(fd);
			return 102;
		case 1  :
			if (FD_ISSET(fd, &readfds))
			{
				nIndex = read(fd, strRecvBuffer, sizeof(strRecvBuffer));
				if (nIndex<0)
				{
					return 102;
				}
			}
	}
	close(fd);
	strRecvBuffer[nIndex] = '\0';
	logprintf(DEBUG_LEVEL2, "SendMCTS Result Success. host=%s:%d endpoint=%s\n", strHost, nPort, strEndPoint);
	return 0;
}
#endif

#ifdef	CDR_MODE
int	SaveKTCardCDR(char* svc_type, char* resel_id, char* card_no, char* start_date, char* end_date, 
		char* b_num, char* a_cat, char* a_num, char* use_amt, char* left_amt, char* access_no, char* desc)
{
	char	strFileName[256];
	long clock;
	struct tm* mydate;
	long nNowDate, nLastDate = 0;
	FILE* cdrFile = NULL;

	time(&clock);
	mydate = localtime(&clock);
	logprintf(DEBUG_LEVEL1, "KTCardCDR before. clock=%u, lastTime=%u, Sequence=%u\n", clock, g_LastTime, g_nCDRSeq);
/*
	if (nNowDate!=nLastDate)
	{
		g_nCDRSeq = 0;
		g_LastTime = clock - clock%g_nCDR_Interval;
	}
	else if (clock>=g_LastTime+g_nCDR_Interval)
	{
		g_nCDRSeq++;
		g_LastTime = clock - clock%g_nCDR_Interval;
	}
*/
	g_nCDRSeq = (int)((mydate->tm_hour*60+mydate->tm_min)*60/g_nCDR_Interval);
	logprintf(DEBUG_LEVEL1, "KTCard thread. time=%d:%d, Sequence=%u\n", mydate->tm_hour, mydate->tm_min, g_nCDRSeq);
    if( g_nASId == 0 )
  	  sprintf(strFileName, KTCARD_CDRFILE_KJ_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, g_nCDRSeq);
    else
  	  sprintf(strFileName, KTCARD_CDRFILE_KY_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, g_nCDRSeq);
	cdrFile = fopen(strFileName, "a+");
	if (cdrFile==NULL) return -1;
	fprintf(cdrFile, "%3s%3s%-17s%17s%17s%-28s%6s%-28s%15s%15s%-28s%-28s\r\n",
		svc_type, resel_id, card_no, start_date, end_date,
                b_num, a_cat, a_num, use_amt, left_amt, access_no, desc);
	fclose(cdrFile);
	return 0;
}
#endif

void*	SRM_ExtThread(void *arg)
{
// 20111220 XBus-buffer overwrite ¿¿ ¿¿... ¿¿
//	char	*data = (char*)arg;
	char	data[MAX_XBUS_DATA_BUF_SIZE];
	char	*ptrData, *ptrIndex, *ptrSTX, *ptrETX, SendBuffer[2048], strPhoneNo[64], strSvc[64], token[180], callId[10],
		strTemp[64], strCmd[64], strCaller[32], strRingId[256], strCallee[32], strSessionId[32], 
		strState[32], strStartTime[32], strEndTime[32],  
		strParticipant[8][32],
		strConfDesc[64], strConfMediaType[24], strPolicy[32], strCharging[32];
    char    strCardNo[17], strExpDate[5], strJuminNo[14], strCardType[2], strAmount[10], strCdrKey[16], strDbInfo[41];
    char    strPin[32], strPinExp[16], strPinRecharge[24], strANI[32];

// 20111220 XBus-buffer overwrite ¿¿ ¿¿... ¿¿
	memcpy(data, (char *)arg, sizeof(char)*MAX_XBUS_DATA_BUF_SIZE);
	
	SAM_HEAD *sam_msg = (SAM_HEAD*)data;
	SAM_HEAD recHEAD;
	ALARM_MSG spyAlarm;
	SRM_Msg srm_msg;
	ptrData = data+sizeof(SAM_HEAD);
	int nResult, nLoop, nMax, nIndex, nSvc, nLen;

#ifdef DEBUG
//	SPY_showHex(ptrData, len-sizeof(SAM_HEAD), "SRM_MSG");
#endif
	memcpy(&recHEAD, data, sizeof(SAM_HEAD));
	recHEAD.id = EVENT_EXT_CALL;
	memcpy(&SendBuffer, &recHEAD, sizeof(SAM_HEAD));
	nLen = strlen(data+sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);
	ptrIndex = strstr(ptrData, "cmd=");
	if (ptrIndex)
	{ 
		ptrETX = strchr(ptrIndex, PARAM_ETX);
		memset(strCmd, 0x00, sizeof(strCmd));
		memcpy(strCmd, ptrIndex+5, ptrETX-ptrIndex-5);
	}
	else
	{
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		pthread_exit((void*)-1);
	}

	logprintf(DEBUG_LEVEL2, "SRM_ExtCommand cmd=%s, board=%d, channel=%d\n", strCmd, recHEAD.board, recHEAD.channel);
	logprintf(DEBUG_LEVEL1, "%s\n", ptrData);
	if (strcmp(strCmd, "GetSCSCFName")==0)
	{
#ifdef HSS_MODE
		ptrIndex = strstr(ptrData, "phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		memset(strTemp, 0x00, sizeof(strTemp));
		nResult = GetSCSCFName(strPhoneNo, strTemp);
		logprintf(DEBUG_LEVEL2, "Get_S-CSCF_Name Request(%d) phoneno=%s result=%d server=%s\n", g_bConnected, strPhoneNo, nResult, strTemp);
		if (nResult<0&&nResult>-4)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 11, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		else if (nResult == -12)
		{	//NOT-REGISTER
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 12, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		else if (nResult == -13)
		{	//UNKNOW-USER
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 203, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		else if (nResult != 0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 11, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.servername", PARAM_STX, strTemp, PARAM_ETX);
#else
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
#endif
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		logprintf(DEBUG_LEVEL2, "Get_S-CSCF_Name Response phoneno=%s, server=%s\n", strPhoneNo, strTemp);
	}
#ifdef HSS_MODE
	else if (strcmp(strCmd, "UpdateProfile")==0)
	{
		ptrIndex = strstr(ptrData, "phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "service=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSvc, 0x00, sizeof(strSvc));
			memcpy(strSvc, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "flag=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+6, ptrETX-ptrIndex-6);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		logprintf(DEBUG_LEVEL2, "UpdateProfile Request(%d) phoneno=%s svc=%s flag=%s\n", g_bConnected, strPhoneNo, strSvc, strTemp);
		nResult = UpdateProfile(strPhoneNo, strSvc, strTemp);
		if (nResult<0&&nResult>-4)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 11, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		else if (nResult == -12)
		{	//NOT-REGISTER
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 12, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		else if (nResult == -13)
		{	//UNKNOW-USER
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 203, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		else if (nResult != 0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 11, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		logprintf(DEBUG_LEVEL2, "UpdateProfile Response phoneno=%s svc=%s flag=%s result=%d\n", strPhoneNo, strSvc, strTemp, nResult);
	}
#endif
	else if (strcmp(strCmd, "GetPresence")==0)
	{
		ptrIndex = strstr(ptrData, "phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		nResult = GetPresence(strPhoneNo);
		logprintf(DEBUG_LEVEL2, "GetPresence(%d) phoneno=%s\n", nResult, strPhoneNo);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
	else if (strcmp(strCmd, "PutPresence")==0)
	{
		ptrIndex = strstr(ptrData, "user.phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.status=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSvc, 0x00, sizeof(strSvc));
			memcpy(strSvc, ptrIndex+13, ptrETX-ptrIndex-13);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		if (strSvc[0]!='0'&&strSvc[0]!='1'&&strSvc[0]!='3')
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		memset(strTemp, 0x00, sizeof(strTemp));
		ptrIndex = strstr(ptrData, "user.mentid=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strTemp, ptrIndex+13, ptrETX-ptrIndex-13);
		}
		memset(strCaller, 0x00, sizeof(strCaller));
		ptrIndex = strstr(ptrData, "user.transferno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCaller, ptrIndex+17, ptrETX-ptrIndex-17);
		}
		nResult = PutPresence(strPhoneNo, strSvc, strTemp, strCaller);
		logprintf(DEBUG_LEVEL2, "PutPresence(%d) phoneno=%s, status=%s, mentid=%s, transferno=%s\n", nResult, strPhoneNo, strSvc, strTemp, strCaller);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
#ifdef	IPHONE_MODE
	else if (strcmp(strCmd, "End_Call")==0)
	{
		ptrIndex = strstr(ptrData, "cid=");
                if (ptrIndex)
                {
                        ptrETX = strchr(ptrIndex, PARAM_ETX);
                        memset(strSvc, 0x00, sizeof(strSvc));
                        memcpy(strSvc, ptrIndex+5, ptrETX-ptrIndex-5);
                }
                else
                {
			logprintf(DEBUG_LEVEL2, "cid fail\n");
                        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
                        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                        pthread_exit((void*)-1);
                }
                ptrIndex = strstr(ptrData, "phoneno=");
                if (ptrIndex)
                {
                        ptrETX = strchr(ptrIndex, PARAM_ETX);
                        memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
                        memcpy(strPhoneNo, ptrIndex+9, ptrETX-ptrIndex-9);
                }
                ptrIndex = strstr(ptrData, "token=");
                if (ptrIndex)
                {
                        ptrETX = strchr(ptrIndex, PARAM_ETX);
                        memset(token, 0x00, sizeof(token));
                        memcpy(token, ptrIndex+7, ptrETX-ptrIndex-7);
                }
                else
                {
			logprintf(DEBUG_LEVEL2, "token fail\n");
                        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
                        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                        pthread_exit((void*)-1);
                }
		ptrIndex = strstr(ptrData, "cause=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
                        memcpy(strTemp, ptrIndex+7, ptrETX-ptrIndex-7);
			logprintf(DEBUG_LEVEL2, "cause = %s\n", strTemp);
		}
                ptrIndex = strstr(ptrData, "itype=");
                if (ptrIndex)
                {
                        ptrETX = strchr(ptrIndex, PARAM_ETX);
                        memset(strCallee, 0x00, sizeof(strCallee));
                        memcpy(strCallee, ptrIndex+7, ptrETX-ptrIndex-7);
                }

		if(IPHONE_END_CID(0, strSvc, strTemp, strCallee, token)==200)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
                        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                        logprintf(DEBUG_LEVEL2, "Success End_call : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                        pthread_exit((void*)-1);
		}
		else
                {
                        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
                        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                        logprintf(DEBUG_LEVEL2, "Fail End_call : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                        pthread_exit((void*)-1);
                }
	}
	else if (strcmp(strCmd, "Send_CID")==0)
	{
		//orig number
		ptrIndex = strstr(ptrData, "cid=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSvc, 0x00, sizeof(strSvc));
			memcpy(strSvc, ptrIndex+5, ptrETX-ptrIndex-5);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		//iphone number
		ptrIndex = strstr(ptrData, "phoneno=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		ptrIndex = strstr(ptrData, "token=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(token, 0x00, sizeof(token));
			memcpy(token, ptrIndex+7, ptrETX-ptrIndex-7);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "itype=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+7, ptrETX-ptrIndex-7);
		}
		else
                {
                        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
                        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                        pthread_exit((void*)-1);
                }

		//callId = board(2) + channel(5)
		sprintf(callId, "%02d%05d", recHEAD.board, recHEAD.channel);
		logprintf(DEBUG_LEVEL2, "############### callId : %s ###################\n", callId);
		logprintf(DEBUG_LEVEL2, "############### strSvc : %s ###################\n", strSvc);
		logprintf(DEBUG_LEVEL2, "############### g_strasId : %s ###################\n", g_strasId);
		logprintf(DEBUG_LEVEL2, "############### strTemp : %s ###################\n", strTemp);
		logprintf(DEBUG_LEVEL2, "############### token : %s ###################\n", token);

		if(IPHONE_SEND_CID(strSvc, callId, g_strasId, strTemp, token)==200)
		{
                        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
                        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                        logprintf(DEBUG_LEVEL2, "Success Send_CID : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                        pthread_exit((void*)-1);
                }
                else
                {
                        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
                        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                        logprintf(DEBUG_LEVEL2, "Fail Send_CID : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                        pthread_exit((void*)-1);
                }

        //channel, board¿ SAM_HEAD ¿¿
        //ASID¿ role.def g_nASId¿¿
#if 0
		if (g_IPHONEManager.SendMessage(data, strSvc, strPhoneNo, token, strTemp, g_nASId)<0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_ERROR, "Send_CID push server connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
			pthread_exit((void*)-1);
		}
#endif
	}
#endif
#ifdef	RG_MODE	//SCP MODE
	else if (strcmp(strCmd, "GetRingId")==0)
	{
		ptrIndex = strstr(ptrData, "user.svcid=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSvc, 0x00, sizeof(strSvc));
			memcpy(strSvc, ptrIndex+12, ptrETX-ptrIndex-12);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		memset(strCaller, 0x00, sizeof(strCaller));
		ptrIndex = strstr(ptrData, "user.callerno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCaller, ptrIndex+15, ptrETX-ptrIndex-15);
		}
/*		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			return -1;
		}
*/
		ptrIndex = strstr(ptrData, "user.type=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+11, ptrETX-ptrIndex-11);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		memset(strRingId, 0x00, sizeof(strRingId));
#ifdef  RG_MODE
		if(round_check%2 == 0)
		{
			logprintf(DEBUG_LEVEL2, "CALL FIRST RGManager::SendMessage in MAIN \n");
			if (g_RGManager.SendMessage(data, strSvc, strPhoneNo, strCaller, strTemp)<0)
			{
				logprintf(DEBUG_LEVEL2, "CALL SECOND RGManager::SendMessage in MAIN \n");
				if (g_RGManager2.SendMessage(data, strSvc, strPhoneNo, strCaller, strTemp)<0);
				{
					nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
					msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
					logprintf(DEBUG_ERROR, "GetRingoID connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
					pthread_exit((void*)-1);
				}
			}
		}
		else
		{
			logprintf(DEBUG_LEVEL2, "CALL SECOND RGManager::SendMessage in MAIN \n");
			if (g_RGManager2.SendMessage(data, strSvc, strPhoneNo, strCaller, strTemp)<0)
			{
				logprintf(DEBUG_LEVEL2, "CALL FIRST RGManager::SendMessage in MAIN \n");
				if (g_RGManager.SendMessage(data, strSvc, strPhoneNo, strCaller, strTemp)<0)
				{
					nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
					msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
					logprintf(DEBUG_ERROR, "GetRingoID connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
					pthread_exit((void*)-1);
				}
                        }
		}
		round_check++;
#endif

#if 0	//SCP 0
		else
		{
			logprintf(DEBUG_LEVEL2, "GetRingId(%d) svc=%s, phoneno=%s, caller=%s, type=%s\n", nResult, strSvc, strPhoneNo, strCaller, strTemp);
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		}
#endif

#if 0	//SCP 1
		g_stsRingId_Req++;
		nResult = GetRingId(strSvc, strPhoneNo, strCaller, strTemp, strRingId);
		logprintf(DEBUG_LEVEL2, "GetRingId(%d) svc=%s, phoneno=%s, caller=%s, type=%s, ringId=%s\n", nResult, strSvc, strPhoneNo, strCaller, strTemp, strRingId);
		if (nResult!=101&&nResult!=102)
			g_stsRingId_Success++;
		else
			g_stsRingId_Fail++;

		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.ringid", PARAM_STX, strRingId, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
#endif

#if 0	//SCP 1
		memset(&spyAlarm, 0x00, sizeof(spyAlarm));
		spyAlarm.hdr.Len = sizeof(spyAlarm);
		spyAlarm.hdr.MsgID = MSG_ID_ALM;
		spyAlarm.hdr.CmdNo = PINT_DISCONNECT_ALARM;
		spyAlarm.hdr.From = DGM_A+g_nSelfId*16;
		spyAlarm.hdr.Time = time(NULL);
		spyAlarm.hdr.To = MGM;
		spyAlarm.hdr.Type = MMC_TYPE_END;
		spyAlarm.location = DGM_A+g_nSelfId*16;
		spyAlarm.alarmId = PINT_DISCONNECT_ALARM;
		if (nResult!=101 && nResult!=102)
		{ //Success
			if (g_nSCP_SERVER==0)
			{
				spyAlarm.type = ALARM_OFF;
				spyAlarm.alarmFlag = ALARM_OFF;
				spyAlarm.extend[0] = 0;
				sprintf(spyAlarm.comment, "SCP Server : UP");
				msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
			}
			g_nSCP_FailCount = 0;
			g_nSCP_SERVER = 1;
		}
		else
		{ //Fail

			g_nSCP_SERVER = 0;
			g_nSCP_FailCount++;
			if (g_nSCP_FailCount==3)
			{
				spyAlarm.type = ALARM_ON;
				spyAlarm.alarmFlag = ALARM_ON;
				spyAlarm.extend[0] = 2;
				sprintf(spyAlarm.comment, "SCP Server : DOWN");
				msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
			}
		
                        spyAlarm.hdr.MsgID = MSG_ID_FLT;
                        spyAlarm.hdr.CmdNo = 0;
                        spyAlarm.type = 0;
                        spyAlarm.alarmFlag = ALARM_ON;
                        spyAlarm.alarmId = 256;
                        spyAlarm.extend[0] = 2;
                        sprintf(spyAlarm.comment, "SCP/PINT RingoId Á¶È¸ ½ÇÆÐ (User=%s)", strPhoneNo);
#ifndef MODEL
                        msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
#endif
		}
#endif
	}
#endif
#ifdef	RADIUS_MODE
	else if (strcmp(strCmd, "UserAuthRadius")==0)
	{
		ptrIndex = strstr(ptrData, "user.card=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+11, ptrETX-ptrIndex-11);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.passwd=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSvc, 0x00, sizeof(strSvc));
			memcpy(strSvc, ptrIndex+13, ptrETX-ptrIndex-13);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCaller, 0x00, sizeof(strPhoneNo));
			memcpy(strCaller, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.calleeno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCallee, 0x00, sizeof(strCallee));
			memcpy(strCallee, ptrIndex+15, ptrETX-ptrIndex-15);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		nResult = UserAuthRadius(strPhoneNo, strSvc, strCaller, strCallee);
		logprintf(DEBUG_LEVEL2, "UserAuthRadius(%d) card=%s, phoneno=%s, passwd=%d, callee=%s\n", nResult, strPhoneNo, strCaller, strSvc, strCallee);

		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
	else if (strcmp(strCmd, "ChargeAccountRadius")==0)
	{
		ptrIndex = strstr(ptrData, "user.phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.servicetype=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSvc, 0x00, sizeof(strSvc));
			memcpy(strSvc, ptrIndex+18, ptrETX-ptrIndex-18);
			nSvc = atoi(strSvc);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.sessionid=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSessionId, 0x00, sizeof(strSessionId));
			memcpy(strSessionId, ptrIndex+16, ptrETX-ptrIndex-16);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.state=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strState, 0x00, sizeof(strState));
			memcpy(strState, ptrIndex+12, ptrETX-ptrIndex-12);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.calleeno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCallee, 0x00, sizeof(strCallee));
			memcpy(strCallee, ptrIndex+15, ptrETX-ptrIndex-15);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.starttime=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strStartTime, 0x00, sizeof(strState));
			memcpy(strStartTime, ptrIndex+16, ptrETX-ptrIndex-16);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.endtime=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strStartTime, 0x00, sizeof(strState));
			memcpy(strStartTime, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		nResult = ChargeAccountRadius(strPhoneNo, nSvc, strSessionId, strState, strCallee, strStartTime, strEndTime);
		logprintf(DEBUG_LEVEL2, "ChargeAccountRadius(%d) phoneno=%s, svc=%s, session=%s, state=%s, callee=%s, starttime=%s, endtime=%s\n", nResult, strPhoneNo, strSvc, strSessionId, strState, strCallee, strStartTime, strEndTime);

		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
#endif
#ifdef	RN_MODE
	else if (strcmp(strCmd, "GetNPDBNo")==0)
	{
		ptrIndex = strstr(ptrData, "user.phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		if (g_RNManager.SendMessage(data, strPhoneNo)<0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_ERROR, "GetNPDBNo connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
			pthread_exit((void*)-1);
		}

		logprintf(DEBUG_LEVEL2, "GetNPDB() phoneno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
	}
#endif
#ifdef	VN_MODE
	else if (strcmp(strCmd, "GetVirtualNo")==0)
	{
		ptrIndex = strstr(ptrData, "user.userno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+13, ptrETX-ptrIndex-13);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_ERROR, "GetVirtualNo() Unknown-userno : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
			pthread_exit((void*)-1);
		}

		if (g_VNManager.SendMessage(data, strPhoneNo)<0)
		{
//			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 100, PARAM_ETX);
			nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.jumin", PARAM_STX, "7100001234567", PARAM_ETX);
//			nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.jumin", PARAM_STX, "8010252075410", PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_ERROR, "GetVirtualNo() connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
			pthread_exit((void*)-1);
		}

		logprintf(DEBUG_LEVEL2, "GetVirtualNo() userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
	}
#endif
#ifdef VGW_MODE
    else if(!strcmp(strCmd, "ApprCheckCard"))
    {       
		strANI[0] = strPin[0] = strPinExp[0] = strPinRecharge[0] = 0x00;

        ptrIndex = strstr(ptrData, "user.cardno=");
        if(ptrIndex)
        {   
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strCardNo, 0x00, sizeof(strCardNo));
            memcpy(strCardNo, ptrIndex+13, ptrETX-ptrIndex-13);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.edate=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strExpDate, 0x00, sizeof(strExpDate));
            memcpy(strExpDate, ptrIndex+12, ptrETX-ptrIndex-12);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.jumin=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strJuminNo, 0x00, sizeof(strJuminNo));
            memcpy(strJuminNo, ptrIndex+12, ptrETX-ptrIndex-12);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.cardtype=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strCardType, 0x00, sizeof(strCardType));
            memcpy(strCardType, ptrIndex+15, ptrETX-ptrIndex-15);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.amount=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strAmount, 0x00, sizeof(strAmount));
            memcpy(strAmount, ptrIndex+13, ptrETX-ptrIndex-13);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.cdrkey=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strCdrKey, 0x00, sizeof(strCdrKey));
            memcpy(strCdrKey, ptrIndex+13, ptrETX-ptrIndex-13);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }

        // 2011.09.08. CHIWOO KTCard ¿¿¿¿¿¿¿.
		bool bCard = false;
        ptrIndex = strstr(ptrData, "user.pin=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strPin, 0x00, sizeof(strPin));
            memcpy(strPin, ptrIndex+10, ptrETX-ptrIndex-10);
			bCard = true;
        }
		
		if( bCard == true )
 	  	{
	        ptrIndex = strstr(ptrData, "user.pin_exp=");
			if(ptrIndex)
			{
				ptrETX = strchr(ptrIndex, PARAM_ETX);
				memset(strPinExp, 0x00, sizeof(strPinExp));
				memcpy(strPinExp, ptrIndex+14, ptrETX-ptrIndex-14);
			}
			else
			{
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
				msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
				pthread_exit((void*)-1);
			}
			ptrIndex = strstr(ptrData, "user.pin_recharge=");
			if(ptrIndex)
			{
				ptrETX = strchr(ptrIndex, PARAM_ETX);
				memset(strPinRecharge, 0x00, sizeof(strPinRecharge));
				memcpy(strPinRecharge, ptrIndex+19, ptrETX-ptrIndex-19);
			}
			else
			{
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
				msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
				pthread_exit((void*)-1);
			}
			ptrIndex = strstr(ptrData, "user.ani=");
			if(ptrIndex)
			{
				ptrETX = strchr(ptrIndex, PARAM_ETX);
				memset(strANI, 0x00, sizeof(strANI));
				memcpy(strANI, ptrIndex+10, ptrETX-ptrIndex-10);
			}
			else
			{
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
				msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
				pthread_exit((void*)-1);
			}
		}

        nResult = ApprCheckCard(recHEAD.board, recHEAD.channel, strCardNo, strExpDate, strJuminNo, strCardType, strAmount, strCdrKey, strPin, strPinExp, strPinRecharge, strANI);

        logprintf(DEBUG_LEVEL2, "APPR> REQ  ApprCheckCard(%d) bd=%d ch=%d Expiry=%s, JuminNo=%s, CardType=%s, Amount=%s, CdrKey=%s PIN=%s PIN_EXP=%s PIN_Recharge=%s ANI=%s\n", nResult, recHEAD.board, recHEAD.channel, strExpDate, strJuminNo, strCardType, strAmount, strCdrKey, strPin, strPinExp, strPinRecharge, strANI);
        // nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
        // msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
    }
    else if(!strcmp(strCmd, "AuthCheckCard"))
    {
        ptrIndex = strstr(ptrData, "user.cardno=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strCardNo, 0x00, sizeof(strCardNo));
            memcpy(strCardNo, ptrIndex+13, ptrETX-ptrIndex-13);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.edate=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strExpDate, 0x00, sizeof(strExpDate));
            memcpy(strExpDate, ptrIndex+12, ptrETX-ptrIndex-12);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.jumin=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strJuminNo, 0x00, sizeof(strJuminNo));
            memcpy(strJuminNo, ptrIndex+12, ptrETX-ptrIndex-12);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.cardtype=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strCardType, 0x00, sizeof(strCardType));
            memcpy(strCardType, ptrIndex+15, ptrETX-ptrIndex-15);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        ptrIndex = strstr(ptrData, "user.cdrkey=");
        if(ptrIndex)
        {
            ptrETX = strchr(ptrIndex, PARAM_ETX);
            memset(strCdrKey, 0x00, sizeof(strCdrKey));
            memcpy(strCdrKey, ptrIndex+13, ptrETX-ptrIndex-13);
        }
        else
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, -4, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            pthread_exit((void*)-1);
        }
        memset(&strDbInfo, 0x00, sizeof(strDbInfo));
        nResult = AuthCheckCard(recHEAD.board, recHEAD.channel, strCardNo, strExpDate, strJuminNo, strCardType, strCdrKey, &strDbInfo[0]);
        logprintf(DEBUG_LEVEL3, "AUTH> REQ  AuthCheckCard(%d) bd=%d ch=%d Expiry=%s, JuminNo=%s, CardType=%s, cdrkey=%s, dbinfo0=%s\n", nResult, recHEAD.board, recHEAD.channel, strExpDate, strJuminNo, strCardType, strCdrKey, strDbInfo);
	/*
        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
        nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.dbinfo0", PARAM_STX, strDbInfo, PARAM_ETX);
        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	*/
    }
#endif
#ifdef MM7_MODE
	else if (strcmp(strCmd, "SendMM7")==0)
	{
		ptrIndex = strstr(ptrData, "user.content=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strRingId, 0x00, sizeof(strRingId));
			memcpy(strRingId, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.to=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.from=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCaller, 0x00, sizeof(strCaller));
			memcpy(strCaller, ptrIndex+11, ptrETX-ptrIndex-11);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		memset(strTemp, 0x00, sizeof(strTemp));
		nResult = SendMM7(strRingId, strCaller, strPhoneNo, strTemp);
		logprintf(DEBUG_LEVEL2, "SendMM7(%d) Content=%s, To=%s, From=%s, error=%s\n", nResult, strRingId, strPhoneNo, strCaller, strTemp);

//		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.data", PARAM_STX, strSvc, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.error", PARAM_STX, strTemp, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
#endif
#ifdef	CONF_MODE
	else if (strcmp(strCmd, "CheckConference")==0)
	{
		ptrIndex = strstr(ptrData, "user.sessionid=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSessionId, 0x00, sizeof(strSessionId));
			memcpy(strSessionId, ptrIndex+16, ptrETX-ptrIndex-16);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
		ptrIndex = strstr(ptrData, "user.passwd=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strPhoneNo, ptrIndex+13, ptrETX-ptrIndex-13);
		}
#if 0
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
#endif
		memset(strCaller, 0x00, sizeof(strCaller));
		ptrIndex = strstr(ptrData, "user.participant=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCaller, ptrIndex+18, ptrETX-ptrIndex-18);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		memset(strSvc, 0x00, sizeof(strSvc));
		memset(strTemp, 0x00, sizeof(strTemp));
		memset(strRingId, 0x00, sizeof(strRingId));
		nResult = CheckConference(strSessionId, strPhoneNo, strCaller, strTemp);
		logprintf(DEBUG_LEVEL2, "CheckConference(%d) SessionID=%s, passwd=%s, participant=%s, error=%s\n", nResult, strSessionId, strPhoneNo, strCaller, strTemp);

//		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.data", PARAM_STX, strSvc, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.error", PARAM_STX, strTemp, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
	else if (strcmp(strCmd, "ReserveConference")==0)
	{
		ptrIndex = strstr(ptrData, "user.type=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strState, 0x00, sizeof(strState));
			memcpy(strState, ptrIndex+11, ptrETX-ptrIndex-11);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		memset(strConfDesc, 0x00, sizeof(strConfDesc));
		ptrIndex = strstr(ptrData, "user.desc=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strConfDesc, ptrIndex+11, ptrETX-ptrIndex-11);
		}
		ptrIndex = strstr(ptrData, "user.mediatype=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strConfMediaType, 0x00, sizeof(strConfMediaType));
			memcpy(strConfMediaType, ptrIndex+16, ptrETX-ptrIndex-16);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		memset(strStartTime, 0x00, sizeof(strStartTime));
		ptrIndex = strstr(ptrData, "user.starttime=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strStartTime, ptrIndex+16, ptrETX-ptrIndex-16);
		}
#if 0
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
#endif
		memset(strEndTime, 0x00, sizeof(strEndTime));
		ptrIndex = strstr(ptrData, "user.endtime=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strEndTime, ptrIndex+14, ptrETX-ptrIndex-14);
		}
#if 0
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
#endif
		ptrIndex = strstr(ptrData, "user.owner=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+12, ptrETX-ptrIndex-12);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		memset(strCaller, 0x00, sizeof(strCaller));
		ptrIndex = strstr(ptrData, "user.passwd=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCaller, ptrIndex+13, ptrETX-ptrIndex-13);
		}
#if 0
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
#endif
		nMax = 0;
		ptrIndex = strstr(ptrData, "user.count=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+12, ptrETX-ptrIndex-12);
			nMax = atoi(strTemp);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		for(nLoop=0;nLoop<8;nLoop++)
			memset(strParticipant[nLoop], 0x00, sizeof(strParticipant[nLoop]));
		for(nLoop=0;nLoop<nMax;nLoop++)
		{
			nSvc = sprintf(strTemp, "user.participant[%d]=", nLoop+1);
			nSvc++;
			ptrIndex = strstr(ptrData, strTemp);
			if (ptrIndex)
			{ 
				ptrETX = strchr(ptrIndex, PARAM_ETX);
				memcpy(strParticipant[nLoop], ptrIndex+nSvc, ptrETX-ptrIndex-nSvc);
			}
			else
			{
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
				msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
				pthread_exit((void*)-1);
			}
		}

		memset(strSvc, 0x00, sizeof(strSvc));
		memset(strTemp, 0x00, sizeof(strTemp));
		memset(strRingId, 0x00, sizeof(strRingId));
		nResult = ReserveConference(strState, strConfDesc, strConfMediaType, strCaller, strStartTime, strEndTime, strPhoneNo, strParticipant, strTemp);
		logprintf(DEBUG_LEVEL2, "ReserveConference(%d) type=%s, desc=%s, mediatype=%s, passwd=%s, start=%s, end=%s, owner=%s\n\
	+ p[0]=%s, p[1]=%s, p[2]=%s, p[3]=%s, p[4]=%s, p[5]=%s, p[6]=%s, p[7]=%s, error=%s\n", 
			nResult, strState, strConfDesc, strConfMediaType, strCaller, strStartTime, strEndTime, strPhoneNo, 
			strParticipant[0], strParticipant[1], strParticipant[2], strParticipant[3],
			strParticipant[4], strParticipant[5], strParticipant[6], strParticipant[7], strTemp);

//		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.data", PARAM_STX, strSvc, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.error", PARAM_STX, strTemp, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
#endif
#ifdef	ENUM_MODE
	else if (strcmp(strCmd, "GetENUM")==0)
	{
		ptrIndex = strstr(ptrData, "phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		ResolveEnum(data, strPhoneNo);
		logprintf(DEBUG_LEVEL2, "GetENUM() userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
	}
#endif
#ifdef SM_MODE
	else if (strcmp(strCmd, "SendSMS")==0)
	{
		ptrIndex = strstr(ptrData, "user.content=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strRingId, 0x00, sizeof(strRingId));
			memcpy(strRingId, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.to=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		ptrIndex = strstr(ptrData, "user.from=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strCaller));
			memcpy(strTemp, ptrIndex+11, ptrETX-ptrIndex-11);
			if (strTemp[0]!='0')
				sprintf(strCaller, "0%s", strTemp);	
			else
				strcpy(strCaller, strTemp);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		ptrIndex = strstr(ptrData, "user.callback=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCallee, 0x00, sizeof(strCaller));
			memcpy(strCallee, ptrIndex+15, ptrETX-ptrIndex-15);
		}
		else
		{
			strcpy(strCallee, strCaller);
		}
		//by SH, add service triger for statistics
		ptrIndex = strstr(ptrData, "user.service=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSessionId, 0x00, sizeof(strSessionId));
			memcpy(strSessionId, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		if (g_SMManager.SendMessage(data, strCaller, strPhoneNo, strCallee, strRingId, strSessionId)<0)
		{
			logprintf(DEBUG_LEVEL2, "SendSMS() Server Error - Content=%s, To=%s, From=%s, Callback=%s, service=%s\n", strRingId, strPhoneNo, strCaller, strCallee, strSessionId);
		}
		else
			logprintf(DEBUG_LEVEL2, "SendSMS() Success - Content=%s, To=%s, From=%s, Callback=%s\n", strRingId, strPhoneNo, strCaller, strCallee);
//			nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.error", PARAM_STX, strTemp, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);

	}
#endif
#ifdef	HDH_MODE
	else if (strcmp(strCmd, "KeywordSearch5")==0)
	{
		ptrIndex = strstr(ptrData, "keyword=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strRingId, 0x00, sizeof(strRingId));
			memcpy(strRingId, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_LEVEL1, "KeywordSearch() keyword FAIL board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
			pthread_exit((void*)-1);
		}
		strCaller[0] = '\0';
		ptrIndex = strstr(ptrData, "dongcode=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCaller, 0x00, sizeof(strCaller));
			memcpy(strCaller, ptrIndex+10, ptrETX-ptrIndex-10);
		}
#if 0
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_LEVEL1, "KeywordSearch() dongcode FAIL keyword=%s board=%d, channel=%d\n", strRingId, recHEAD.board, recHEAD.channel);
			pthread_exit((void*)-1);
		}
#endif
		nMax = 1;
		ptrIndex = strstr(ptrData, "page=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+6, ptrETX-ptrIndex-6);
			nMax = atoi(strTemp);
		}

		logprintf(DEBUG_LEVEL2, "KeywordSearch() keyword=%s, page=%d, dongcode=%s, board=%d, channel=%d\n", strRingId, nMax, strCaller, recHEAD.board, recHEAD.channel);
		nResult = KeywordSearch5(&recHEAD, strRingId, nMax, strCaller);
		if (nResult!=0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
	}
	else if (strcmp(strCmd, "KeywordSearch")==0)
	{
		ptrIndex = strstr(ptrData, "keyword=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strRingId, 0x00, sizeof(strRingId));
			memcpy(strRingId, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		nMax = 1;
		ptrIndex = strstr(ptrData, "page=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+6, ptrETX-ptrIndex-6);
			nMax = atoi(strTemp);
		}

		logprintf(DEBUG_LEVEL2, "KeywordSearch() keyword=%s, page=%d, board=%d, channel=%d\n", strRingId, nMax, recHEAD.board, recHEAD.channel);
		nResult = KeywordSearch(&recHEAD, strRingId, nMax);
		if (nResult!=0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
	}
	else if (strcmp(strCmd, "GetPNumInfo")==0)
	{
		ptrIndex = strstr(ptrData, "korurl=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strRingId, 0x00, sizeof(strRingId));
			memcpy(strRingId, ptrIndex+8, ptrETX-ptrIndex-8);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		logprintf(DEBUG_LEVEL2, "GetPNumInfo() korurl=%s, board=%d, channel=%d\n", strRingId, recHEAD.board, recHEAD.channel);
		nResult = GetPNumInfo(&recHEAD, strRingId);
		if (nResult!=0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
	}
#endif
#ifdef MCTS_MODE
	else if (strcmp(strCmd, "SendMCTSResult")==0)
	{
		srm_msg.SetReceivedMsg(data+sizeof(SAM_HEAD), nLen);
		//call.result - strState
		ptrIndex = srm_msg.GetOtherParam("call.result");
		if (ptrIndex)
		{ 
				strcpy(strState, ptrIndex);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		//call.req_id - strSessionId
		ptrIndex = srm_msg.GetOtherParam("call.req_id");
		if (ptrIndex)
		{ 
				strcpy(strSessionId, ptrIndex);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		//call.req_addr - strRindId
		ptrIndex = srm_msg.GetOtherParam("call.req_addr");
		if (ptrIndex)
		{ 
				strcpy(strRingId, ptrIndex);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		//call.time - strStartTime
		ptrIndex = srm_msg.GetOtherParam("call.time");
		if (ptrIndex)
		{ 
				strcpy(strStartTime, ptrIndex);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		//call.endtime - strEndTime
		memset(strEndTime, 0x00, sizeof(strEndTime));
		ptrIndex = srm_msg.GetOtherParam("call.endtime");
		if (ptrIndex)
		{ 
				strcpy(strEndTime, ptrIndex);
		}
		//call.duration - strTemp
		ptrIndex = srm_msg.GetOtherParam("call.duration");
		if (ptrIndex)
		{ 
				strcpy(strTemp, ptrIndex);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		//call.caller - strCaller
		ptrIndex = srm_msg.GetOtherParam("call.caller");
		if (ptrIndex)
		{ 
				strcpy(strCaller, ptrIndex);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
		//call.callee - strCallee
		ptrIndex = srm_msg.GetOtherParam("call.callee");
		if (ptrIndex)
		{ 
				strcpy(strCallee, ptrIndex);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		SendMCTSResult(strState, strSessionId, strRingId, strStartTime, strEndTime, strTemp, strCaller, strCallee);
		logprintf(DEBUG_LEVEL2, "SendMCTS() result=%s, req_id=%s, time=%s, duration=%s, caller=%s, callee=%s, req_addr=%s\n", strState, strSessionId, strStartTime, strEndTime, strCaller, strCallee, strRingId);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
#endif
#ifdef	MMRI_MODE
	else if (strcmp(strCmd, "MMRISearch")==0)
	{
		strPhoneNo[0] = '\0';
		ptrIndex = strstr(ptrData, "func=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+6, ptrETX-ptrIndex-6);
		}
		strCaller[0] = '\0';
		ptrIndex = strstr(ptrData, "mode=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCaller, 0x00, sizeof(strCaller));
			memcpy(strCaller, ptrIndex+6, ptrETX-ptrIndex-6);
		}
		strSvc[0] = '\0';
		ptrIndex = strstr(ptrData, " query=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSvc, 0x00, sizeof(strSvc));
			memcpy(strSvc, ptrIndex+8, ptrETX-ptrIndex-8);
		}
		strTemp[0] = '\0';
		ptrIndex = strstr(ptrData, "index=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+7, ptrETX-ptrIndex-7);
		}
		strCmd[0] = '\0';
		ptrIndex = strstr(ptrData, "pg=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCmd, 0x00, sizeof(strCmd));
			memcpy(strCmd, ptrIndex+4, ptrETX-ptrIndex-4);
		}
		strSessionId[0] = '\0';
		ptrIndex = strstr(ptrData, "scale=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSessionId, 0x00, sizeof(strSessionId));
			memcpy(strSessionId, ptrIndex+7, ptrETX-ptrIndex-7);
		}
		strCallee[0] = '\0';
		ptrIndex = strstr(ptrData, "zipcode=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCallee, 0x00, sizeof(strCallee));
			memcpy(strCallee, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		strStartTime[0] = '\0';
		ptrIndex = strstr(ptrData, "curr_pg=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strStartTime, 0x00, sizeof(strStartTime));
			memcpy(strStartTime, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		strEndTime[0] = '\0';
		ptrIndex = strstr(ptrData, "req_pg=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strEndTime, 0x00, sizeof(strEndTime));
			memcpy(strEndTime, ptrIndex+8, ptrETX-ptrIndex-8);
		}
		strRingId[0] = '\0';
		ptrIndex = strstr(ptrData, "t_query=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strRingId, 0x00, sizeof(strRingId));
			memcpy(strRingId, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		logprintf(DEBUG_LEVEL2, "MMRISearch() board=%d, channel=%d, FUNC=%s, MODE=%s, QUERY=%s, INDEX=%s, PG=%s, SCALE=%s, ZIPCODE=%s, CURR_PG=%s, REQ_PG=%s, T_QUERY=%s\n", recHEAD.board, recHEAD.channel,
				strPhoneNo, strCaller, strSvc, strTemp, strCmd, 
				strSessionId, strCallee, strStartTime, strEndTime, strRingId);

#if 0
		// NETWORK TEST
		int test_suc=0;
		int test_fail=0;
		int icount=0;

		for(icount; icount<100; icount++)
		{
#endif
			nResult = MMRISearch(&recHEAD, strPhoneNo, strCaller, strSvc, strTemp, strCmd, 
				strSessionId, strCallee, strStartTime, strEndTime, strRingId);

#if 0			
			if(nResult==0)
				test_suc++;
			else
				test_fail++;
		}

		logprintf(DEBUG_LEVEL1, "######    MMRI NETWORK TEST TOTAL_COUNT=%d, SUCCESS=%d, FAIL=%d    ######\n", icount, test_suc, test_fail);
#endif

		if (nResult!=0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
	}

	else if(strcmp(strCmd, "MMRIWSearch")==0)
	{
		strPhoneNo[0] = '\0';
		ptrIndex = strstr(ptrData, "func=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+6, ptrETX-ptrIndex-6);
                }
		strCaller[0] = '\0';
		ptrIndex = strstr(ptrData, "mode=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCaller, 0x00, sizeof(strCaller));
			memcpy(strCaller, ptrIndex+6, ptrETX-ptrIndex-6);
                }
		strSvc[0] = '\0';
		ptrIndex = strstr(ptrData, " query=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSvc, 0x00, sizeof(strSvc));
			memcpy(strSvc, ptrIndex+8, ptrETX-ptrIndex-8);
		}
		strTemp[0] = '\0';
		ptrIndex = strstr(ptrData, "index=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+7, ptrETX-ptrIndex-7);
		}
		strCmd[0] = '\0';
		ptrIndex = strstr(ptrData, "pg=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCmd, 0x00, sizeof(strCmd));
			memcpy(strCmd, ptrIndex+4, ptrETX-ptrIndex-4);
		}
		strSessionId[0] = '\0';
		ptrIndex = strstr(ptrData, "scale=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strSessionId, 0x00, sizeof(strSessionId));
			memcpy(strSessionId, ptrIndex+7, ptrETX-ptrIndex-7);
		}
		strCallee[0] = '\0';
		ptrIndex = strstr(ptrData, "areacode=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strCallee, 0x00, sizeof(strCallee));
			memcpy(strCallee, ptrIndex+10, ptrETX-ptrIndex-10);
		}
		strStartTime[0] = '\0';
		ptrIndex = strstr(ptrData, "curr_pg=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strStartTime, 0x00, sizeof(strStartTime));
			memcpy(strStartTime, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		strEndTime[0] = '\0';
		ptrIndex = strstr(ptrData, "req_pg=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strEndTime, 0x00, sizeof(strEndTime));
			memcpy(strEndTime, ptrIndex+8, ptrETX-ptrIndex-8);
		}
		strRingId[0] = '\0';
		ptrIndex = strstr(ptrData, "t_query=");
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strRingId, 0x00, sizeof(strRingId));
			memcpy(strRingId, ptrIndex+9, ptrETX-ptrIndex-9);
		}
		logprintf(DEBUG_LEVEL2, "MMRIWSearch() board=%d, channel=%d, FUNC=%s, MODE=%s, QUERY=%s, INDEX=%s, PG=%s, SCALE=%s, AREACODE=%s, CURR_PG=%s, REQ_PG=%s, T_QUERY=%s\n", recHEAD.board, recHEAD.channel,
				strPhoneNo, strCaller, strSvc, strTemp, strCmd,
				strSessionId, strCallee, strStartTime, strEndTime, strRingId);
		nResult = MMRIWSearch(&recHEAD, strPhoneNo, strCaller, strSvc, strTemp, strCmd,
				strSessionId, strCallee, strStartTime, strEndTime, strRingId);
		if (nResult!=0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}
	}
#endif
#ifdef LS_MODE
	else if(strcmp(strCmd, "GetRegister")==0)
	{
		ptrIndex = strstr(ptrData, "ip=");
		memset(strSvc, 0x00, sizeof(strSvc));
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strSvc, ptrIndex+4, ptrETX-ptrIndex-4);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		ptrIndex = strstr(ptrData, "telnum=");
		memset(strCmd, 0x00, sizeof(strCmd));
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCmd, ptrIndex+8, ptrETX-ptrIndex-8);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		ptrIndex = strstr(ptrData, "psaid=");
		memset(strCallee, 0x00, sizeof(strEndTime));
		if (ptrIndex)
		{
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCallee, ptrIndex+7, ptrETX-ptrIndex-7);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		logprintf(DEBUG_LEVEL2, "MTRG()-GetRegister psaid=%s, ip=%s, telnum=%s\n", strCallee, strSvc, strCmd);
                nResult = GetSoIPDongLoc(&recHEAD, strCallee, strCmd, strSvc, strPhoneNo);

		nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "result.locDong", PARAM_STX, strPhoneNo, PARAM_ETX);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nResult, PARAM_ETX);		
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);

#if 1
                memset(&spyAlarm, 0x00, sizeof(spyAlarm));
                spyAlarm.hdr.Len = sizeof(spyAlarm);
                spyAlarm.hdr.MsgID = MSG_ID_ALM;
                spyAlarm.hdr.CmdNo = CILOC_DISCONNECT_ALARM;
                spyAlarm.hdr.From = DGM_A+g_nSelfId*16;
                spyAlarm.hdr.Time = time(NULL);
                spyAlarm.hdr.To = MGM;
                spyAlarm.hdr.Type = MMC_TYPE_END;
                spyAlarm.location = DGM_A+g_nSelfId*16;
                spyAlarm.alarmId = CILOC_DISCONNECT_ALARM;
                if (nResult!=101 && nResult!=102)
                { //Success
                        if (g_nCILOC_SERVER==0 || g_nCILOC_SERVER==2)
                        {
                                spyAlarm.type = ALARM_OFF;
                                spyAlarm.alarmFlag = ALARM_OFF;
                                spyAlarm.extend[0] = 0;
                                sprintf(spyAlarm.comment, "CILOC(Local Server) : UP");
                                msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
                        }
                        g_nCILOC_FailCount = 0;
                        g_nCILOC_SERVER = 1;
                }
                else
                { //Fail

                        g_nCILOC_SERVER = 0;
                        g_nCILOC_FailCount++;
                        if (g_nCILOC_FailCount==3)
                        {
                                spyAlarm.type = ALARM_ON;
                                spyAlarm.alarmFlag = ALARM_ON;
                                spyAlarm.extend[0] = 2;
                                sprintf(spyAlarm.comment, "CILOC(Local Server) : DOWN");
                                msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
                        }

                        spyAlarm.hdr.MsgID = MSG_ID_FLT;
                        spyAlarm.hdr.CmdNo = 0;
                        spyAlarm.type = 0;
                        spyAlarm.alarmFlag = ALARM_ON;
                        spyAlarm.alarmId = 256;
                        spyAlarm.extend[0] = 2;
                        sprintf(spyAlarm.comment, "CILOC(Local Server) DONG-CODE Á¶È¸ FAIL (User=%s)", strPhoneNo);
#ifndef MODEL
                        msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
#endif
                }
#endif

	}
#endif
#ifdef	CDR_MODE
	else if (strcmp(strCmd, "SaveKTCardCDR")==0)
	{
#if 0
	strPhoneNo[64], strSvc[64], strTemp[64], strCmd[64], strCaller[32], 
	strRingId[256], strCallee[32], strSessionId[32], 
	strState[32], strStartTime[32], strEndTime[32],  strParticipant[8][32],
	strConfDesc[64], strConfMediaType[24], strPolicy[32], strCharging[32];
#endif
		ptrIndex = strstr(ptrData, "user.svc_type=");
		memset(strSvc, 0x00, sizeof(strSvc));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strSvc, ptrIndex+15, ptrETX-ptrIndex-15);
		}
		ptrIndex = strstr(ptrData, "user.resel_id=");
		memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strPhoneNo, ptrIndex+15, ptrETX-ptrIndex-15);
		}
		ptrIndex = strstr(ptrData, "user.card_no=");
		memset(strCardNo, 0x00, sizeof(strCardNo));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCardNo, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		ptrIndex = strstr(ptrData, "user.start_date=");
		memset(strStartTime, 0x00, sizeof(strStartTime));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+17, ptrETX-ptrIndex-17);
			sprintf(strStartTime,"00%15s\0",strTemp);
		}
		ptrIndex = strstr(ptrData, "user.end_date=");
		memset(strEndTime, 0x00, sizeof(strEndTime));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+15, ptrETX-ptrIndex-15);
			sprintf(strEndTime,"00%15s\0",strTemp);
		}
		ptrIndex = strstr(ptrData, "user.b_num=");
		memset(strCallee, 0x00, sizeof(strCallee));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCallee, ptrIndex+12, ptrETX-ptrIndex-12);
		}
		ptrIndex = strstr(ptrData, "user.a_cat=");
		memset(strSessionId, 0x00, sizeof(strSessionId));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+12, ptrETX-ptrIndex-12);
			sprintf(strSessionId,"%06d",atoi(strTemp));
		}
		ptrIndex = strstr(ptrData, "user.a_num=");
		memset(strCaller, 0x00, sizeof(strCaller));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strCaller, ptrIndex+12, ptrETX-ptrIndex-12);
		}
		ptrIndex = strstr(ptrData, "user.use_amt=");
		memset(strCharging, 0x00, sizeof(strCharging));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+14, ptrETX-ptrIndex-14);
			sprintf(strCharging,"%015u",atoi(strTemp));
		}
		ptrIndex = strstr(ptrData, "user.left_amt=");
		memset(strPolicy, 0x00, sizeof(strPolicy));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+15, ptrETX-ptrIndex-15);
			sprintf(strPolicy,"%015u",atoi(strTemp));
		}
		ptrIndex = strstr(ptrData, "user.access_no=");
		memset(strState, 0x00, sizeof(strState));
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memcpy(strState, ptrIndex+16, ptrETX-ptrIndex-16);
		}
		ptrIndex = strstr(ptrData, "user.desc=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strTemp, 0x00, sizeof(strTemp));
			memcpy(strTemp, ptrIndex+11, ptrETX-ptrIndex-11);
		}
		logprintf(DEBUG_LEVEL2, "SaveKTCardCDR() board=%d, channel=%d, svc_type=%s, resel_id=%s, card_no=%s, start_date=%s, end_date=%s, b_num=%s, a_cat=%s, a_num=%s, use_amt=%s, left_amt=%s, access_no=%s, desc=%s\n", recHEAD.board, recHEAD.channel,
				strSvc, strPhoneNo, strCardNo, strStartTime, strEndTime, 
				strCallee, strSessionId, strCaller, strCharging, strPolicy, strState, strTemp);

		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
		SaveKTCardCDR(strSvc, strPhoneNo, strCardNo, strStartTime, strEndTime, 
				strCallee, strSessionId, strCaller, strCharging, strPolicy, strState, strTemp);
		msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
#endif

#ifdef	AVMS_MODE
	else if (strcmp(strCmd, "GETVMSINFO")==0) // 
    {
      // IN gSubs_id
      // OUT gVoice_cnt, gNorecpt_cnt
      // OUT gPersonal_Grting_dir, gPersonal_Grting_file
      // OUT gVoice_info1 (gVoice_dir, gVoice_file, gReg_date, gVoice_State, gCaller_no, gPager_no, gNotifying), gVoice_info2, ...
      char gSubs_id[32];
      char gGrtingDir[21], gGrtingFile[61], gGrtingYN[2];
      int  gVoiceCnt, gNorecptCnt;
      int  nVoiceCnt;
      VoiceData voiceData[32];
      char sInfoName[32], sInfoVal[150];

      getSRMParam( ptrData, "user.gsubs_id", gSubs_id );

      getAVMSSubInfo( gSubs_id, gGrtingDir, gGrtingFile, gGrtingYN );
      getAVMSVoiceStateInfo( gSubs_id, &gVoiceCnt, &gNorecptCnt );
      getAVMSVoiceInfo( gSubs_id, &nVoiceCnt, voiceData );

      nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "gVoice_cnt", PARAM_STX, gVoiceCnt, PARAM_ETX);
      nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "gNorecpt_cnt", PARAM_STX, gNorecptCnt, PARAM_ETX);
      nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "gPersonal_Grting_dir", PARAM_STX, gGrtingDir, PARAM_ETX);
      nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "gPersonal_Grting_file", PARAM_STX, gGrtingFile, PARAM_ETX);

      for(int i = 0; i < nVoiceCnt && i < 20; i++ ) {
        sprintf( sInfoName, "gVoice_info[%d]", i+1 );
        sprintf( sInfoVal, "%s,%s,%s,%d,%s,%s,%d", voiceData[i].d_sVoiceDir, voiceData[i].d_sVoiceFile, voiceData[i].d_sRegDate
          , voiceData[i].d_State, voiceData[i].d_sCaller, voiceData[i].d_sPager, voiceData[i].d_Notify );
        nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, sInfoName, PARAM_STX, sInfoVal, PARAM_ETX);
      }

      logprintf(DEBUG_LEVEL2, "[AVMS] getAVMSSubInfo subid=%s result=[%s]\n", gSubs_id, SendBuffer+sizeof(SAM_HEAD));

      msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
      
    }
	else if (strcmp(strCmd, "GETVMSINFONEXT")==0) // 
    {
      // IN gSubs_id
      // OUT gVoice_cnt, gNorecpt_cnt
      // OUT gPersonal_Grting_dir, gPersonal_Grting_file
      // OUT gVoice_info1 (gVoice_dir, gVoice_file, gReg_date, gVoice_State, gCaller_no, gPager_no, gNotifying), gVoice_info2, ...
      char gSubs_id[32];
      char gGrtingDir[21], gGrtingFile[61], gGrtingYN[2];
      int  gVoiceCnt, gNorecptCnt;
      int  nVoiceCnt;
      VoiceData voiceData[32];
      char sInfoName[32], sInfoVal[150];

      getSRMParam( ptrData, "user.gsubs_id", gSubs_id );

      getAVMSSubInfo( gSubs_id, gGrtingDir, gGrtingFile, gGrtingYN );
      getAVMSVoiceStateInfo( gSubs_id, &gVoiceCnt, &gNorecptCnt );
      getAVMSVoiceInfo( gSubs_id, &nVoiceCnt, voiceData );

      nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "gVoice_cnt", PARAM_STX, gVoiceCnt, PARAM_ETX);
      nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "gNorecpt_cnt", PARAM_STX, gNorecptCnt, PARAM_ETX);
      nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "gPersonal_Grting_dir", PARAM_STX, gGrtingDir, PARAM_ETX);
      nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "gPersonal_Grting_file", PARAM_STX, gGrtingFile, PARAM_ETX);

      if( nVoiceCnt > 20 )
      { 
        for(int i = 20; i < nVoiceCnt; i++ ) {
          sprintf( sInfoName, "gVoice_info[%d]", i+1 );
          sprintf( sInfoVal, "%s,%s,%s,%d,%s,%s,%d", voiceData[i].d_sVoiceDir, voiceData[i].d_sVoiceFile, voiceData[i].d_sRegDate
            , voiceData[i].d_State, voiceData[i].d_sCaller, voiceData[i].d_sPager, voiceData[i].d_Notify );
          nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, sInfoName, PARAM_STX, sInfoVal, PARAM_ETX);
        }
      }

      logprintf(DEBUG_LEVEL2, "[AVMS] getAVMSSubInfoNext subid=%s result=[%s]\n", gSubs_id, SendBuffer+sizeof(SAM_HEAD));

      msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
      
    }
	else if (strcmp(strCmd, "UPDATE_CONFIRM")==0)
    {
      // IN gSubs_id, gVoice_file
      // OUT gResult ??? 0:??
      char gSubs_id[32], gVoice_file[64];
      int nCode;

      getSRMParam( ptrData, "user.gsubs_id", gSubs_id );
      getSRMParam( ptrData, "user.gvoice_file", gVoice_file );

      nCode = setAVMSVoiceInfo( gSubs_id, "", gVoice_file );

      nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "gResult", PARAM_STX, nCode<0?100:0, PARAM_ETX);
      msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);

    }
	else if (strcmp(strCmd, "DEL_MESSAGE")==0)
    {
      // IN gSubs_id, gVoice_file
      // OUT gResult 0:??
      char gSubs_id[32], gVoice_file[64];
      int nCode;

      getSRMParam( ptrData, "user.gsubs_id", gSubs_id );
      getSRMParam( ptrData, "user.gvoice_file", gVoice_file );

      nCode = delAVMSVoiceInfo( gSubs_id, "", gVoice_file );

      nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "gResult", PARAM_STX, nCode<0?100:0, PARAM_ETX);
      msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
    }
	else if (strcmp(strCmd, "DEL_GRTING")==0)
    {
      // IN gSubs_id
      // OUT gResult 
      char gSubs_id[32];
      int nCode;

      getSRMParam( ptrData, "user.gsubs_id", gSubs_id );

      nCode = setAVMSSubInfo( gSubs_id, "", "", "2");      

      nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "gResult", PARAM_STX, nCode<0?100:0, PARAM_ETX);
      msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
    }
	else if (strcmp(strCmd, "INPUT_GRTING")==0)
    {
      // IN gSubs_id, gNew_Grting_file
      // OUT gResult
      char gSubs_id[32], gNew_Grting_file[64];
      int nCode;

      getSRMParam( ptrData, "user.gsubs_id", gSubs_id );
      getSRMParam( ptrData, "user.gnew_grting_file", gNew_Grting_file );

      nCode = setAVMSSubInfo( gSubs_id, gSubs_id, gNew_Grting_file, "1");      

      nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "gResult", PARAM_STX, nCode<0?100:0, PARAM_ETX);
      msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
    }
#endif

#ifdef	WL_MODE
#if 0
	else if (strcmp(strCmd, "GetDongCode")==0)
	{
		ptrIndex = strstr(ptrData, "user.phoneno=");
		if (ptrIndex)
		{ 
			ptrETX = strchr(ptrIndex, PARAM_ETX);
			memset(strPhoneNo, 0x00, sizeof(strPhoneNo));
			memcpy(strPhoneNo, ptrIndex+14, ptrETX-ptrIndex-14);
		}
		else
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 104, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			pthread_exit((void*)-1);
		}

		if (g_RNManager.SendMessage(data, strPhoneNo)<0)
		{
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_ERROR, "GetNPDBNo connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
			pthread_exit((void*)-1);
		}

		logprintf(DEBUG_LEVEL2, "GetDongCode() phoneno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
	}
#endif
#endif

#ifdef	PINT_MODE 
	else if (strcmp(strCmd, "LBS_Call")==0) //20141105 MIN: json ingw ¿¬µ¿ º¯°æµÊ
	{
		char	szSubNumber[32], szReqNumber[32];
		
		if (g_nHA_State == HA_Active)	// Active-DGM¿¡¼­ LBS_CallÀ» Ã³¸®ÇÑ´Ù...
		{
			// Get subscriberNumber
			getSRMParam(ptrData, "subscribernumber", szSubNumber);
			// Get requestedNumber
			getSRMParam(ptrData, "requestednumber", szReqNumber);
			
			// Send To PlugInd
			if (g_PlugInDMng.SendLBSReq(&recHEAD, szSubNumber, szReqNumber) < 0)
			{
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
				msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
				logprintf(DEBUG_ERROR, "LBS_Call connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
				pthread_exit((void*)-1);
			}
			logprintf(DEBUG_LEVEL2, "LBS_Call - board=%d, channel=%d, callid=%d - subscriberNumber=%s, requestedNumber=%s\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid,
									szSubNumber,
									szReqNumber);
		}
		else
			logprintf(DEBUG_LEVEL2, "LBS_Call Ignored (HA_Standby) - board=%d, channel=%d, callid=%d\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid);
	}

	// 201110125 for ÄÝ¼¾ÅÍ Âø½Å¹øÈ£ ¿äÃ»
	else if (strcmp(strCmd, "CallCenter_req")==0)
	{
		char	szCalledParty[32], szCallingParty[32], szCCHost[32], szOption2[32], szServiceKey[32];
		
		if (g_nHA_State == HA_Active)	// Active-DGM¿¡¼­ CallCenter_reqÀ» Ã³¸®ÇÑ´Ù...
		{
			// Get HostName
			getSRMParam(ptrData, "host", szCCHost);
			// Get CalledPartyNumber
			getSRMParam(ptrData, "indr_no", szCalledParty);
			// Get CallingPartyNumber
			getSRMParam(ptrData, "from_no", szCallingParty);
			// Get Option2
			getSRMParam(ptrData, "option2", szOption2);
			// Get ServiceKey
			getSRMParam(ptrData, "servicekey", szServiceKey);
			
			// Send To PlugInd
			if (g_PlugInDMng.SendCallCenterReq(&recHEAD, szCCHost, szCalledParty, szCallingParty, szOption2, szServiceKey) < 0)
			{
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 101, PARAM_ETX);
				msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
				logprintf(DEBUG_ERROR, "CallCenter_req connection-fail : board=%d, channel=%d - CC_Host=%s, Called=%s, Calling=%s\n", 
									   recHEAD.board, 
									   recHEAD.channel,
									   szCCHost,
									   szCalledParty,
									   szCallingParty);
				pthread_exit((void*)-1);
			}
			logprintf(DEBUG_LEVEL2, "CallCenter_req - board=%d, channel=%d, callid=%d - CC_Host=%s, Called=%s, Calling=%s\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid,
									szCCHost,
									szCalledParty,
									szCallingParty);
		}
		else
			logprintf(DEBUG_LEVEL2, "CallCenter_req Ignored (HA_Standby) - board=%d, channel=%d, callid=%d\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid);
	}
	
	// 201110125 for ÄÝ¼¾ÅÍ Âø½Å°á°ú Àü¼Û
	else if (strcmp(strCmd, "CallCenter_result")==0)
	{
		int		nRet = 0;
		char	szCCHost[32], szSessionID[64], szCallResult[10], szIndrNo[32], szFromNo[32], szToNo[32], szServiceKey[32], szSeq[32];
		
		if (g_nHA_State == HA_Active)	// Active-DGM¿¡¼­ CallCenter_resultÀ» Ã³¸®ÇÑ´Ù...
		{
			// Get HostName
			getSRMParam(ptrData, "host", szCCHost);
			// Get Session ID
			getSRMParam(ptrData, "session_id", szSessionID);
			// Get Call Result
			getSRMParam(ptrData, "call_result", szCallResult);
			// Get ´ëÇ¥¹øÈ£
			getSRMParam(ptrData, "indr_no", szIndrNo);
			// Get ¹ß½Å¹øÈ£
			getSRMParam(ptrData, "from_no", szFromNo);
			// Get Sequence ¹øÈ£
			getSRMParam(ptrData, "seq", szSeq);
			// Get »ó´ã¿ø Âø½Å¹øÈ£
			getSRMParam(ptrData, "to_no", szToNo);
			// Get ServiceKey
			getSRMParam(ptrData, "servicekey", szServiceKey);

			// Send To PlugInd
			if ((nRet = g_PlugInDMng.SendCallCenterResult(&recHEAD, szCCHost, szSessionID, szCallResult, szIndrNo, szFromNo, szToNo, szServiceKey, szSeq)) < 0)
			{
				nRet = 101;
				logprintf(DEBUG_ERROR, "CallCenter_result connection-fail : board=%d, channel=%d - CC_Host=%s, Called=%s, Calling=%s, Agent=%s\n", 
									   recHEAD.board, 
									   recHEAD.channel,
									   szCCHost,
									   szIndrNo,
									   szFromNo,
									   szToNo);
			}
			else
			{
				logprintf(DEBUG_LEVEL2, "CallCenter_result - board=%d, channel=%d, callid=%d - CC_Host=%s, Called=%s, Calling=%s, Agent=%s, Result=%s\n", 
										recHEAD.board, 
										recHEAD.channel,
										recHEAD.callid,
										szCCHost,
										szIndrNo,
										szFromNo,
										szToNo,
										szCallResult);
			}
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nRet, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		}
		else
			logprintf(DEBUG_LEVEL2, "CallCenter_result Ignored (HA_Standby) - board=%d, channel=%d, callid=%d\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid);
	}

    // 20111209 Get SessionID, Sequence ¿¿
	else if (strcmp(strCmd, "Get_SessionID")==0)
	{
		if (g_nHA_State == HA_Active)  // Active-DGM¿¿ CallCenter_result¿ ¿¿¿¿...	
		{
			g_PlugInDMng.CreateSessionInfo(&recHEAD);
		}
		else
			logprintf(DEBUG_LEVEL2, "Get_SessionID Ignored (HA_Standby) - board=%d, channel=%d, callid=%d\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid);
	}

    // 20111209 for ConnectReq¿ ¿¿ ConnectResp ¿¿	
	else if (strcmp(strCmd, "Connect_Response")==0)
	{
		int		nRet = 0;
		char	szCCHost[32], szSessionID[64], szCallResult[10], szFromNo[32], szServiceKey[32], szOption2[32], szExtInt[32], szSeq[32];
		
		if (g_nHA_State == HA_Active)   // Active-DGM¿¿ Transfer_reponse¿ ¿¿¿¿...	
		{
			// Get HostName
			getSRMParam(ptrData, "host", szCCHost);
			// Get Session ID
			getSRMParam(ptrData, "session_id", szSessionID);
			// Get Call Result
			getSRMParam(ptrData, "call_result", szCallResult);
            // Get ¿¿¿¿
			getSRMParam(ptrData, "from_no", szFromNo);
			// Get ServiceKey
			getSRMParam(ptrData, "servicekey", szServiceKey);
			// Get option2
			getSRMParam(ptrData, "option2", szOption2);
			// Get extInt
			getSRMParam(ptrData, "extint", szExtInt);
			// Get seq
			getSRMParam(ptrData, "seq", szSeq);
			

			// Send To PlugInd
			if ((nRet = g_PlugInDMng.SendCallCenterConnectResponse(&recHEAD, szCCHost, szSessionID, szCallResult, szServiceKey, szOption2, szExtInt)) < 0)
			{
				nRet = 101;
				logprintf(DEBUG_ERROR, "Connect_Response connection-fail : board=%d, channel=%d - CC_Host=%s, Option2=%s, Calling=%s\n", 
									   recHEAD.board, 
									   recHEAD.channel,
									   szCCHost,
									   szOption2,
									   szFromNo);
			}
			else
			{
				logprintf(DEBUG_LEVEL2, "Connect_Response - board=%d, channel=%d, callid=%d - CC_Host=%s, Option2=%s, Calling=%s, Result=%s\n", 
										recHEAD.board, 
										recHEAD.channel,
										recHEAD.callid,
										szCCHost,
										szOption2,
										szFromNo,
										szCallResult);
			}
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nRet, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		}
		else
			logprintf(DEBUG_LEVEL2, "Connect_Response Ignored (HA_Standby) - board=%d, channel=%d, callid=%d\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid);
	}
	
#endif

#ifdef	ACC_MODE
	else if (strcmp(strCmd, "Set_1541CallLog")==0)
	{
		int		nRet = 0;
		char	szTime[32], szASid[32], szCallResult[32];
		char	szSSWid[32], szMSid[32], szCallType[32];
		char	szCaller[32], szCalled[32];
		
		if (g_nHA_State == HA_Active)    // Active-DGM¿¿ Call Log ¿¿	
		{
			getSRMParam(ptrData, "calltime", szTime);
			getSRMParam(ptrData, "as_id", szASid);
			getSRMParam(ptrData, "call_result", szCallResult);
			getSRMParam(ptrData, "ssw_id", szSSWid);
			getSRMParam(ptrData, "ms_id", szMSid);
			getSRMParam(ptrData, "call_type", szCallType);
			getSRMParam(ptrData, "caller_num", szCaller);
			getSRMParam(ptrData, "called_num", szCalled);

			// Save 1541 Call Log
			if (g_AccCallMng.Set_ACC_CallLog(szTime, szASid, szCallResult, szSSWid, szMSid, szCallType, szCaller, szCalled) < 0)
			{
				nRet = 101;
				logprintf(DEBUG_ERROR, "Set_ACC_CallLog fail : board=%d, channel=%d - Caller=%s, Called=%s, Result=%s\n", 
									   recHEAD.board, 
									   recHEAD.channel,
									   szCaller,
									   szCalled,
									   szCallResult);
			}
			else
			{
				logprintf(DEBUG_LEVEL2, "Set_ACC_CallLog - board=%d, channel=%d, callid=%d - Caller=%s, Called=%s, Result=%s\n", 
										recHEAD.board, 
										recHEAD.channel,
										recHEAD.callid,
										szCaller,
										szCalled,
										szCallResult);
			}
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nRet, PARAM_ETX);
			msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		}
		else
			logprintf(DEBUG_LEVEL2, "Set_ACC_CallLog Ignored (HA_Standby) - board=%d, channel=%d, callid=%d\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid);
	}
#endif

//20150820 MIN
#ifdef  CGT_MODE
    else if (strcmp(strCmd, "Set_CgtCallLog")==0)
    {
        int     nRet = 0;
        char    szStartTime[32], szEndTime[32], szSvcName[32];
        char    szSubScriber[32], szCaller[32], szCalled[32];
        char    szAgree[12];
        int    cAgree;
        if (g_nHA_State == HA_Active)   // Active-DGM¿¿ Call Log ¿¿ 
        {
            getSRMParam(ptrData, "svc_name", szSvcName);
            getSRMParam(ptrData, "start_time", szStartTime);
            getSRMParam(ptrData, "end_time", szEndTime);
            getSRMParam(ptrData, "subscriber", szSubScriber);
            getSRMParam(ptrData, "caller_num", szCaller);
            getSRMParam(ptrData, "called_num", szCalled);
            getSRMParam(ptrData, "agree", szAgree);
			
			cAgree = atoi(szAgree);
			

            // Save Cgt Call Log
            if (g_CgtCallMng.Set_CGT_CallLog(szSvcName,szStartTime,szEndTime,szSubScriber,szCaller,szCalled,cAgree) < 0)
            {
                nRet = 101;
                logprintf(DEBUG_ERROR, "Set_CGT_CallLog fail : board=%d, channel=%d\n",
                                       recHEAD.board, 
                                       recHEAD.channel);
            }
            else
            {
                logprintf(DEBUG_LEVEL2, "Set_CGT_CallLog - board=%d, channel=%d, callid=%d\n",
                                        recHEAD.board,
                                        recHEAD.channel,
                                        recHEAD.callid);
            }
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, nRet, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
        }
        else
            logprintf(DEBUG_LEVEL2, "Set_CGT_CallLog Ignored (HA_Standby) - board=%d, channel=%d, callid=%d\n",
                                    recHEAD.board,
                                    recHEAD.channel,
                                    recHEAD.callid);
    }
#endif


#ifdef INGW_MS_MODE
// else if(strcmp(strCmd, "GetLBSCGW")==0)
   else if(strcmp(strCmd, "LBS_Call")==0)
    {       
            logprintf(DEBUG_LEVEL3, "LBS_Call() into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int field_find_f = 0,ret;
            char ReqBuf[256];          
            char mdn[24],Calling[24],Subscriber[24];
                                       
            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(Calling,0x00,sizeof(Calling));
            memset(mdn,0x00,sizeof(mdn));
            memset(Subscriber,0x00,sizeof(Subscriber));
            
            ret = getSRMParam( ptrData, "lbs.mdn",mdn );
            if (ret) field_find_f += 1; 
            else field_find_f += 2;     
            ret = getSRMParam( ptrData, "lbs.calling",Calling );
            if (ret) field_find_f += 10;
            else field_find_f += 20;    
                                        
            ret = getSRMParam( ptrData, "lbs.subscriber",Subscriber);
            if (ret) field_find_f += 100;
            else field_find_f += 200; 
        
            if(field_find_f != 111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "GetLBSCGW() Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    //      pthread_exit((void*)-1);
            }

			 sprintf(ReqBuf,"%s,%s,%s",mdn,Calling,Subscriber);
            logprintf(DEBUG_LEVEL2, "GetLBSCGW() Req body = %s\n",ReqBuf);

            if (g_INGWManager.SendMessage(data, ReqBuf,1)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "GetLBSCGW() connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    //      pthread_exit((void*)-1);
            }
            logprintf(DEBUG_LEVEL2, "GetLBSCGW() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            logprintf(DEBUG_LEVEL2, "GetLBSCGW() mdn=%s\n", mdn);
            logprintf(DEBUG_LEVEL2, "GetLBSCGW() Calling = %s\n", Calling);
            logprintf(DEBUG_LEVEL2, "GetLBSCGW() Subscriber = %s\n", Subscriber);

    }
	else if(strcmp(strCmd, "ReqARSGWKeep")==0)
    {
            logprintf(DEBUG_LEVEL3, "ReqARSGWKeep into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char Called[24],Calling[24],Subscriber[24];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(Called,0x00,sizeof(Called));
            memset(Calling,0x00,sizeof(Calling));
            memset(Subscriber,0x00,sizeof(Subscriber));

            ln_ret = getSRMParam( ptrData, "arsgw_keep.called",Called);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "arsgw_keep.calling",Calling);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            ln_ret = getSRMParam( ptrData, "arsgw_keep.subscriber",Subscriber);
            if(ln_ret) field_find_f += 100;
            else field_find_f +=200;

            if(field_find_f != 111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ReqARSGWKeep Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

			sprintf(ReqBuf,"%s,%s,%s",Calling,Called,Subscriber);
            logprintf(DEBUG_LEVEL2, "ReqARSGWKeep Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,2)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ReqARSGWKeep connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            logprintf(DEBUG_LEVEL2, "ReqARSGWKeep() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            logprintf(DEBUG_LEVEL2, "ReqARSGWKeep() Called=%s\n", Called);
            logprintf(DEBUG_LEVEL2, "ReqARSGWKeep() Calling = %s\n", Calling);
            logprintf(DEBUG_LEVEL2, "ReqARSGWKeep() Subscriber = %s\n", Subscriber);

    }
	else if(strcmp(strCmd, "ReqARSGWExit")==0)
    {
            logprintf(DEBUG_LEVEL3, "ReqARSGWExit into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char AsTid[24];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(AsTid,0x00,sizeof(AsTid));

            ln_ret = getSRMParam( ptrData, "arsgw_exit.astid",AsTid);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            if(field_find_f != 1)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ReqARSGWExit Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
            sprintf(ReqBuf,"%s", AsTid);
            logprintf(DEBUG_LEVEL2, "ReqARSGWExit Req body = %s\n",ReqBuf);

			if(g_INGWManager.SendMessage(data, ReqBuf,3)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ReqARSGWExit connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);

            logprintf(DEBUG_LEVEL2, "ReqARSGWExit() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            logprintf(DEBUG_LEVEL2, "ReqARSGWExit() AsTid=%s\n", AsTid);

    }	
	else if(strcmp(strCmd, "ResARSGW")==0)
    {
            logprintf(DEBUG_LEVEL3, "ReqARSGW into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char Result[24],AsTid[24],PayId[24];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(Result,0x00,sizeof(Result));
            memset(AsTid,0x00,sizeof(AsTid));
            memset(PayId,0x00,sizeof(PayId));

            ln_ret = getSRMParam( ptrData, "arsgw.result",Result);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "arsgw.astid",AsTid);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            ln_ret = getSRMParam( ptrData, "arsgw.payid",PayId);
            if(ln_ret) field_find_f += 100;
            else field_find_f +=200;

            if(field_find_f != 111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ResARSGW Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
			
            sprintf(ReqBuf,"%s,%s,%s",Result,AsTid,PayId);
            logprintf(DEBUG_LEVEL2, "ResARSGW Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,4)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ResARSGW connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            logprintf(DEBUG_LEVEL2, "ResARSGW() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            logprintf(DEBUG_LEVEL2, "ResARSGW() Result = %s\n", Result);
            logprintf(DEBUG_LEVEL2, "ResARSGW() AsTid = %s\n", AsTid);
            logprintf(DEBUG_LEVEL2, "ResARSGW() Payid = %s\n", PayId);

    }

	else if(strcmp(strCmd, "ResPBRR")==0)
    {
            logprintf(DEBUG_LEVEL3, "ResPBRR into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char Result[24],Calling[24],Seq[45],CommSeq[45];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(Result,0x00,sizeof(Result));
            memset(Calling,0x00,sizeof(Calling));
            memset(Seq,0x00,sizeof(Seq));
            memset(CommSeq,0x00,sizeof(CommSeq));

            ln_ret = getSRMParam( ptrData, "pb.result",Result);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "pb.calling",Calling);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            ln_ret = getSRMParam( ptrData, "pb.seq",Seq);
            if(ln_ret) field_find_f += 100;
            else field_find_f +=200;
            
			ln_ret = getSRMParam( ptrData, "pb.commseq",CommSeq);
            if(ln_ret) field_find_f += 1000;
            else field_find_f +=2000;

            if(field_find_f != 1111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ResPBRR Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
			sprintf(ReqBuf,"%s,%s,%s,%s",Result,Calling,Seq,CommSeq);
            logprintf(DEBUG_LEVEL2, "ResPBRR Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,5)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ResPBRR connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            logprintf(DEBUG_LEVEL2, "ResPBRR() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            logprintf(DEBUG_LEVEL2, "ResPBRR() Result = %s\n", Result);
            logprintf(DEBUG_LEVEL2, "ResPBRR() Calling = %s\n", Calling);
            logprintf(DEBUG_LEVEL2, "ResPBRR() Seq = %s\n", Seq);

    }
	else if(strcmp(strCmd, "Passwd_Cmp")==0)
    {
            logprintf(DEBUG_LEVEL3, "Passwd_Cmp into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
			int ln_code=401;
           
            char Passwd1[45],Passwd2[45];

            memset(Passwd1,0x00,sizeof(Passwd1));
            memset(Passwd2,0x00,sizeof(Passwd2));
            
            ln_ret = getSRMParam( ptrData, "pb.passwd1",Passwd1);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;
            
            ln_ret = getSRMParam( ptrData, "pb.passwd2",Passwd2);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;
            
            
            if(field_find_f != 11)
            {       
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 401, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ResPBRR Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
			
			if(!strcmp(Passwd1,Passwd2)){          
				ln_code =200;
			}
			
			logprintf(DEBUG_LEVEL3, "Passwd_Cmp Passwd1 =[%s], Passwd2=[%s]\n",Passwd1,Passwd2);
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX,ln_code , PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_LEVEL3, "Passwd_Cmp Passwd Check Success: board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
 
			
	}
    // 20220110 VACCINE PASS add
    else if(strcmp(strCmd, "VACCINEGW")==0)
    {
        logprintf(DEBUG_LEVEL3, "VACCINEGW into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
        int field_find_f = 0,ret;
        char ReqBuf[512];
        // 20220126 CustName, CustNo add
        char Cmd[3],Calling[24],Callback[24],Called[24],RcsCallback[24],CallId[256],SmsPlatform[2],CustName[60+1],CustNo[20+1];

        memset(ReqBuf,0x00,sizeof(ReqBuf));
        memset(Cmd,0x00,sizeof(Cmd));           
        memset(Calling,0x00,sizeof(Calling));
        memset(Callback,0x00,sizeof(Callback));
        memset(Called,0x00,sizeof(Called));     
        memset(RcsCallback,0x00,sizeof(RcsCallback));   
        memset(CallId,0x00,sizeof(CallId));             
        memset(SmsPlatform,0x00,sizeof(SmsPlatform));
        memset(CustName,0x00,sizeof(CustName));
        memset(CustNo,0x00,sizeof(CustNo));
    
        ret = getSRMParam( ptrData, "vaccine.cmd",Cmd );
        if (ret) field_find_f += 1;
        else field_find_f += 2;
        ret = getSRMParam( ptrData, "vaccine.calling",Calling );
        if (ret) field_find_f += 10;
        else field_find_f += 20;
        ret = getSRMParam( ptrData, "vaccine.callback",Callback);
        if (ret) field_find_f += 100;
        else field_find_f += 200;
        ret = getSRMParam( ptrData, "vaccine.called",Called);
        if (ret) field_find_f += 1000;
        else field_find_f += 2000;
        ret = getSRMParam( ptrData, "vaccine.rcscallback",RcsCallback);
        ret = getSRMParam( ptrData, "vaccine.callid",CallId);
        if (ret) field_find_f += 10000;
        else field_find_f += 20000;
        ret = getSRMParam( ptrData, "vaccine.smsplatform",SmsPlatform);
        // 20220126 CustName, CustNo add
        ret = getSRMParam( ptrData, "vaccine.custname",CustName);
        ret = getSRMParam( ptrData, "vaccine.custno",CustNo);
   
        if(field_find_f != 11111)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "VACCINEGW() Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            //20220126 message error exception 
            pthread_exit((void*)-1);

        }  

        // 20220126 CustName, CustNo add
        sprintf(ReqBuf,"%d,%s,%s,%s,%s,%s,%d,%s,%s",atoi(Cmd),Calling,Callback,Called,RcsCallback,CallId,atoi(SmsPlatform),CustName,CustNo);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() Req body = %s\n",ReqBuf);
    
        if (g_INGWManager.SendMessage(data, ReqBuf,22)<0)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "VACCINEGW() connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            //20220126 message error exception 
            pthread_exit((void*)-1);
        }
        logprintf(DEBUG_LEVEL2, "VACCINEGW() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() cmd=%s\n", Cmd);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() Calling  = %s\n", Calling);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() Callback = %s\n", Callback);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() Called   = %s\n", Called);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() RcsCallback = %s\n", RcsCallback);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() CallId = %s\n", CallId);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() SmsPlatform = %s\n", SmsPlatform);
        // 20220126 CustName, CustNo add
        logprintf(DEBUG_LEVEL2, "VACCINEGW() CustName = %s\n", CustName);
        logprintf(DEBUG_LEVEL2, "VACCINEGW() CustNo = %s\n", CustNo);

        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
        logprintf(DEBUG_LEVEL3, "VACCINEGW Success: board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
    }
    // 20220126 SMALLORDER add
    else if(strcmp(strCmd, "SMALLORDERGW")==0)
    {
        logprintf(DEBUG_LEVEL3, "SMALLORDERGW into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
        int field_find_f = 0,ret;
        char ReqBuf[512];
        char Cmd[3],Calling[24],Callback[24],Called[24],RcsCallback[24],CallId[256],SmsPlatform[2],CustName[60+1],CustNo[20+1];

        memset(ReqBuf,0x00,sizeof(ReqBuf));
        memset(Cmd,0x00,sizeof(Cmd));
        memset(Calling,0x00,sizeof(Calling));
        memset(Callback,0x00,sizeof(Callback));
        memset(Called,0x00,sizeof(Called));
        memset(RcsCallback,0x00,sizeof(RcsCallback));
        memset(CallId,0x00,sizeof(CallId));
        memset(SmsPlatform,0x00,sizeof(SmsPlatform));
        memset(CustName,0x00,sizeof(CustName));
        memset(CustNo,0x00,sizeof(CustNo));

        ret = getSRMParam( ptrData, "smallorder.cmd",Cmd );
        if (ret) field_find_f += 1;
        else field_find_f += 2;
        ret = getSRMParam( ptrData, "smallorder.calling",Calling );
        if (ret) field_find_f += 10;
        else field_find_f += 20;
        ret = getSRMParam( ptrData, "smallorder.callback",Callback);
        if (ret) field_find_f += 100;
        else field_find_f += 200;
        ret = getSRMParam( ptrData, "smallorder.called",Called);
        if (ret) field_find_f += 1000;
        else field_find_f += 2000;
        ret = getSRMParam( ptrData, "smallorder.rcscallback",RcsCallback);
        ret = getSRMParam( ptrData, "smallorder.callid",CallId);
        if (ret) field_find_f += 10000;
        else field_find_f += 20000;
        ret = getSRMParam( ptrData, "smallorder.smsplatform",SmsPlatform);
        ret = getSRMParam( ptrData, "smallorder.custname",CustName);
        ret = getSRMParam( ptrData, "smallorder.custno",CustNo);

        if(field_find_f != 11111)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "SMALLORDERGW() Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);

        }

        sprintf(ReqBuf,"%d,%s,%s,%s,%s,%s,%d,%s,%s",atoi(Cmd),Calling,Callback,Called,RcsCallback,CallId,atoi(SmsPlatform),CustName,CustNo);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() Req body = %s\n",ReqBuf);

        if (g_INGWManager.SendMessage(data, ReqBuf,23)<0)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "SMALLORDERGW() connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() cmd=%s\n", Cmd);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() Calling  = %s\n", Calling);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() Callback = %s\n", Callback);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() Called   = %s\n", Called);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() RcsCallback = %s\n", RcsCallback);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() CallId = %s\n", CallId);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() SmsPlatform = %s\n", SmsPlatform);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() CustName = %s\n", CustName);
        logprintf(DEBUG_LEVEL2, "SMALLORDERGW() CustNo = %s\n", CustNo);

        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
        logprintf(DEBUG_LEVEL3, "SMALLORDERGW Success: board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
    }
    // 20220930 CALLPAY add
    else if(strcmp(strCmd, "CALLPAYGW")==0)
    {
        logprintf(DEBUG_LEVEL3, "CALLPAYGW into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
        int field_find_f = 0,ret;
        char ReqBuf[512];
        char Cmd[3],CallingNb[20+1],CalledNb[20+1],CustNo[20+1],CallbackNb[20+1],ServOpt[64+1],UserClass[2+1],FreeSsCnt[10+1],UseAmt[10+1],TerminalNb[20+1],BusNb[20+1],OfficeName[60+1];

        memset(ReqBuf,0x00,sizeof(ReqBuf));
        memset(Cmd,0x00,sizeof(Cmd));
        memset(CallingNb,0x00,sizeof(CallingNb));
        memset(CalledNb,0x00,sizeof(CalledNb));
        memset(CustNo,0x00,sizeof(CustNo));
        memset(CallbackNb,0x00,sizeof(CallbackNb));
        memset(ServOpt,0x00,sizeof(ServOpt));
        memset(UserClass,0x00,sizeof(UserClass));
        memset(FreeSsCnt,0x00,sizeof(FreeSsCnt));
        memset(UseAmt,0x00,sizeof(UseAmt));
        memset(TerminalNb,0x00,sizeof(TerminalNb));
        memset(BusNb,0x00,sizeof(BusNb));
        memset(OfficeName,0x00,sizeof(OfficeName));

        ret = getSRMParam( ptrData, "callpay.cmd",Cmd );
        if (ret) field_find_f += 1;
        else field_find_f += 2;
 
        ret = getSRMParam( ptrData, "callpay.callingnb",CallingNb );
        if (ret) field_find_f += 10;
        else field_find_f += 20;
        ret = getSRMParam( ptrData, "callpay.callednb",CalledNb);
        if (ret) field_find_f += 100;
        else field_find_f += 200;
        ret = getSRMParam( ptrData, "callpay.custno",CustNo);
        ret = getSRMParam( ptrData, "callpay.callbacknb",CallbackNb);
        ret = getSRMParam( ptrData, "callpay.servopt",ServOpt);
        ret = getSRMParam( ptrData, "callpay.userclass",UserClass);
        ret = getSRMParam( ptrData, "callpay.freesscnt",FreeSsCnt);
        ret = getSRMParam( ptrData, "callpay.useamt",UseAmt);
        ret = getSRMParam( ptrData, "callpay.terminalnb",TerminalNb);
        ret = getSRMParam( ptrData, "callpay.busnb",BusNb);
        ret = getSRMParam( ptrData, "callpay.officename",OfficeName);

        if(field_find_f != 111)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "CALLPAYGW() Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);

        }

        sprintf(ReqBuf,"%d,%s,%s,%s,%s,%s,%s,%d,%d,%s,%s,%s",atoi(Cmd),CallingNb,CalledNb,CustNo,CallbackNb,ServOpt,UserClass,atoi(FreeSsCnt),atoi(UseAmt),TerminalNb,BusNb,OfficeName);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() Req body = %s\n",ReqBuf);

        if (g_INGWManager.SendMessage(data, ReqBuf,24)<0)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "CALLPAYGW() connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() cmd=%s\n", Cmd);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() CallingNb  = %s\n", CallingNb);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() CalledNb   = %s\n", CalledNb);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() CustNo     = %s\n", CustNo);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() CallbackNb = %s\n", CallbackNb);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() ServOpt    = %s\n", ServOpt);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() UserClass  = %s\n", UserClass);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() FreeSsCnt  = %s\n", FreeSsCnt);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() UseAmt     = %s\n", UseAmt);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() TerminalNb = %s\n", TerminalNb);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() BusNb      = %s\n", BusNb);
        logprintf(DEBUG_LEVEL2, "CALLPAYGW() OfficeName = %s\n", OfficeName);

        if(strcmp(Cmd, "1")==0) {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_LEVEL3, "CALLPAYGW Success: board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
        }
    }
#ifndef INMG_MODE
	else if(strcmp(strCmd, "SendToSMS")==0){
			logprintf(DEBUG_LEVEL3, "SendToSMS into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
			int ln_sms_type=0;
			int ln_msg_type=0;

            char Buf[256];
            char Type[24];

            memset(Buf,0x00,sizeof(Buf));
            memset(Type,0x00,sizeof(Type));

            ln_ret = getSRMParam( ptrData, "sms_type",Type);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "desc",Buf);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            if(field_find_f != 11)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "SendToSMS Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

			ln_sms_type = atoi(Type);

			if(ln_sms_type == 1)
				ln_msg_type = 6;
			else
				ln_msg_type = 7;
	
	
			if(g_INGWManager.SendMessage(data, Buf,ln_msg_type)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ResPBRR connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_LEVEL3, "SendToSMS() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
	}
#endif
	else if(strcmp(strCmd, "SR_ROUTING")==0){
            logprintf(DEBUG_LEVEL3, "SR_ROUTING into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
			int ln_error=0;
            int ln_msg_type=0, ln_cmd;
           
			char lz_buf[512]; 
            char lz_cmd[8], lz_seq_key[24], lz_calling[24], lz_called[24], lz_subscriber[24];
			char lz_start_time[24],lz_end_time[24];
			char lz_routing_list[128],lz_result_list[128];
			char lz_end_code[24];
           
            
            memset(lz_buf,0x00,sizeof(lz_buf));
            memset(lz_cmd,0x00,sizeof(lz_cmd));
            memset(lz_seq_key,0x00,sizeof(lz_seq_key));
            memset(lz_calling,0x00,sizeof(lz_calling));
            memset(lz_called,0x00,sizeof(lz_called));
            memset(lz_subscriber,0x00,sizeof(lz_subscriber));
            memset(lz_routing_list,0x00,sizeof(lz_routing_list));
            memset(lz_result_list,0x00,sizeof(lz_result_list));
			memset(lz_start_time,0x00,sizeof(lz_start_time));
			memset(lz_end_time,0x00,sizeof(lz_end_time));
			memset(lz_end_code,0x00,sizeof(lz_end_code));
            
            ln_ret = getSRMParam( ptrData, "sr_cmd",lz_cmd);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;
			
			ln_cmd = atoi(lz_cmd);
		
			if(ln_cmd == 1){
				ln_msg_type = 8;

				ln_ret = getSRMParam( ptrData, "calling",lz_calling);
            	if(ln_ret) field_find_f += 10;
            	else field_find_f +=20;
			
				ln_ret = getSRMParam( ptrData, "called",lz_called);
                if(ln_ret) field_find_f += 100;
                else field_find_f +=20;
				
				ln_ret = getSRMParam( ptrData, "subscriber",lz_subscriber);
                if(ln_ret) field_find_f += 1000;
                else field_find_f +=2000;
			
				if(field_find_f != 1111){ ln_error=1;}
				else{
					sprintf(lz_buf,"%s,%s,%s",lz_calling,lz_called,lz_subscriber);
            		logprintf(DEBUG_LEVEL2, " SR_ROUTING Cmd: %d, body = %s\n",ln_cmd,lz_buf);	
				}
			}
			else if(ln_cmd == 3 || ln_cmd == 5 || ln_cmd == 7){
				if(ln_cmd == 3) ln_msg_type = 9;
				else ln_msg_type = 10;
	
				ln_ret = getSRMParam( ptrData, "seq_key",lz_seq_key);
                if(ln_ret) field_find_f += 10;
                else field_find_f +=20;

				ln_ret = getSRMParam( ptrData, "calling",lz_calling);
                if(ln_ret) field_find_f += 100;
                else field_find_f +=200;

                ln_ret = getSRMParam( ptrData, "called",lz_called);
                if(ln_ret) field_find_f += 1000;
                else field_find_f +=2000;

                ln_ret = getSRMParam( ptrData, "subscriber",lz_subscriber);
                if(ln_ret) field_find_f += 10000;
                else field_find_f +=20000;

                ln_ret = getSRMParam( ptrData, "routing_nbs",lz_routing_list);
                if(ln_ret) field_find_f += 100000;
                else field_find_f +=200000;
			
				ln_ret = getSRMParam( ptrData, "results",lz_result_list);
                if(ln_ret) field_find_f += 1000000;
                else field_find_f +=2000000;
				
				if(ln_cmd == 3){
					ln_msg_type = 9;
					ln_ret = getSRMParam( ptrData, "start_time",lz_start_time);
                	if(ln_ret) field_find_f += 10000000;
                	else field_find_f +=20000000;

                 	ln_ret = getSRMParam( ptrData, "end_time",lz_end_time);
                	if(ln_ret) field_find_f += 100000000;
                	else field_find_f +=200000000;		
					
					if(field_find_f != 111111111){ ln_error=1;}
                    else{
                        sprintf(lz_buf,"%d,%s,%s,%s,%s,%s,%s,%s,%s",ln_cmd,lz_seq_key,lz_calling,lz_called,lz_subscriber,lz_routing_list,lz_result_list,lz_start_time,lz_end_time);
                        logprintf(DEBUG_LEVEL2, " SR_ROUTING Cmd: %d, body = %s\n",ln_cmd,lz_buf);
                    }
				}
				else{
              		if(ln_cmd == 5) ln_msg_type = 10;
					else ln_msg_type = 11;

					if(field_find_f != 1111111){ ln_error=1;}
                	else{
                    	sprintf(lz_buf,"%d,%s,%s,%s,%s,%s,%s",ln_cmd,lz_seq_key,lz_calling,lz_called,lz_subscriber,lz_routing_list,lz_result_list);
            			logprintf(DEBUG_LEVEL2, " SR_ROUTING Cmd: %d, body = %s\n",ln_cmd,lz_buf);	
                	}
				}
			}           
			else if(ln_cmd == 10){
                
                ln_msg_type = 12;

                ln_ret = getSRMParam( ptrData, "seq_key",lz_seq_key);
                if(ln_ret) field_find_f += 10;
                else field_find_f +=20;

                ln_ret = getSRMParam( ptrData, "calling",lz_calling);
                if(ln_ret) field_find_f += 100;
                else field_find_f +=200;

                ln_ret = getSRMParam( ptrData, "called",lz_called);
                if(ln_ret) field_find_f += 1000;
                else field_find_f +=2000;

                ln_ret = getSRMParam( ptrData, "subscriber",lz_subscriber);
                if(ln_ret) field_find_f += 10000;
                else field_find_f +=20000;

                ln_ret = getSRMParam( ptrData, "routing_nbs",lz_result_list);
                if(ln_ret) field_find_f += 100000;
                else field_find_f +=200000;

				ln_ret = getSRMParam( ptrData, "start_time",lz_start_time);
                if(ln_ret) field_find_f += 1000000;
                else field_find_f +=2000000;

				 ln_ret = getSRMParam( ptrData, "end_time",lz_end_time);
                if(ln_ret) field_find_f += 10000000;
                else field_find_f +=20000000;

				 ln_ret = getSRMParam( ptrData, "end_code",lz_end_code);
                if(ln_ret) field_find_f += 100000000;
                else field_find_f +=200000000;

                if(field_find_f != 111111111){ ln_error=1;}
                else{
                    sprintf(lz_buf,"%s,%s,%s,%s,%s,%s,%s,%s",lz_seq_key,lz_calling,lz_called,lz_subscriber,lz_result_list,lz_start_time,lz_end_time,lz_end_code);
            		logprintf(DEBUG_LEVEL2, " SR_ROUTING Cmd: %d, body = %s\n",ln_cmd,lz_buf);	
                }
            }
			else if(ln_cmd == 11){
                ln_msg_type = 13;

                ln_ret = getSRMParam( ptrData, "calling",lz_calling);
                if(ln_ret) field_find_f += 10;
                else field_find_f +=20;

                ln_ret = getSRMParam( ptrData, "called",lz_called);
                if(ln_ret) field_find_f += 100;
                else field_find_f +=20;

                ln_ret = getSRMParam( ptrData, "subscriber",lz_subscriber);
                if(ln_ret) field_find_f += 1000;
                else field_find_f +=2000;

                if(field_find_f != 1111){ ln_error=1;}
                else{
                    sprintf(lz_buf,"%s,%s,%s",lz_calling,lz_called,lz_subscriber);
                    logprintf(DEBUG_LEVEL2, " SR_ROUTING Cmd: %d, body = %s\n",ln_cmd,lz_buf);
                }
            } 
			else if(ln_cmd == 12){
                ln_msg_type = 14;

				ln_ret = getSRMParam( ptrData, "seq_key",lz_seq_key);
                if(ln_ret) field_find_f += 10;
                else field_find_f +=20;

                ln_ret = getSRMParam( ptrData, "calling",lz_calling);
                if(ln_ret) field_find_f += 100;
                else field_find_f +=200;

                ln_ret = getSRMParam( ptrData, "called",lz_called);
                if(ln_ret) field_find_f += 1000;
                else field_find_f +=2000;

                ln_ret = getSRMParam( ptrData, "subscriber",lz_subscriber);
                if(ln_ret) field_find_f += 10000;
                else field_find_f +=20000;

                if(field_find_f != 11111){ ln_error=1;}
                else{
                    sprintf(lz_buf,"%s,%s,%s,%s",lz_seq_key,lz_calling,lz_called,lz_subscriber);
                    logprintf(DEBUG_LEVEL2, " SR_ROUTING Cmd: %d, body = %s\n",ln_cmd,lz_buf);
                }
            }           
 
            if(ln_error == 1)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "SR_ROUTING Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }       
                
            if(g_INGWManager.SendMessage(data, lz_buf,ln_msg_type)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "SR_ROUTING connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
			
			if(ln_cmd == 1 || ln_cmd == 11){}
			else{
				nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
            	msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			}
            logprintf(DEBUG_LEVEL3, "SR_ROUTING board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
    }

	else if (strcmp(strCmd, "Req_VD_Rerouting")==0)
        {
	    logprintf(DEBUG_LEVEL3, "Req_VD_Rerouting into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char CallingNb[24],RoutingNb[24];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(CallingNb,0x00,sizeof(CallingNb));
            memset(RoutingNb,0x00,sizeof(RoutingNb));

            ln_ret = getSRMParam( ptrData, "calling_nb",CallingNb);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "routing_nb",RoutingNb);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            if(field_find_f != 11)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_VD_Rerouting Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            sprintf(ReqBuf,"%s,%s",CallingNb,RoutingNb);
            logprintf(DEBUG_LEVEL2, "Req_VD_Rerouting Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,15)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_VD_Rerouting connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

	}
	else if (strcmp(strCmd, "Res_VD_Rerouting")==0)
        {
            logprintf(DEBUG_LEVEL3, "Res_VD_Rerouting into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char SeqKey[27],CallingNb[24],Result[24];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(CallingNb,0x00,sizeof(CallingNb));
            memset(SeqKey,0x00,sizeof(SeqKey));
            memset(Result,0x00,sizeof(Result));
                
            ln_ret = getSRMParam( ptrData, "seq_key",SeqKey);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "calling_id",CallingNb);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;
                    
            ln_ret = getSRMParam( ptrData, "result",Result);
            if(ln_ret) field_find_f += 100;
            else field_find_f +=200;
                    
            if(field_find_f != 111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Res_VD_Rerouting Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
    
            sprintf(ReqBuf,"%s,%s,%s",SeqKey,CallingNb,Result);
            logprintf(DEBUG_LEVEL2, "Res_VD_Rerouting Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,16)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Res_VD_Rerouting connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 200, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
        else if (strcmp(strCmd, "Req_CC_Start")==0)
        {
            logprintf(DEBUG_LEVEL3, "Req_CC_Start into board=%d, channel=%d\n",recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char CallingNb[24],CalledNb[24],SubScriberNb[24];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(CallingNb,0x00,sizeof(CallingNb));
            memset(CalledNb,0x00,sizeof(CalledNb));
            memset(SubScriberNb,0x00,sizeof(SubScriberNb));

            ln_ret = getSRMParam( ptrData, "calling_nb",CallingNb);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "called_nb",CalledNb);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            ln_ret = getSRMParam( ptrData, "subscriber_nb",SubScriberNb);
            if(ln_ret) field_find_f += 100;
            else field_find_f +=200;

            if(field_find_f != 111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_CC_Start Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            sprintf(ReqBuf,"%s,%s,%s",CallingNb,CalledNb,SubScriberNb);
            logprintf(DEBUG_LEVEL2, "Req_CC_Start Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,17)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Res_VD_Rerouting connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
        }
	else if (strcmp(strCmd, "Req_CC_Status_Update")==0)
        {
            logprintf(DEBUG_LEVEL3, "Req_CC_Status_Update into board=%d, channel=%d\n",recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char AsTid[24],CallingNb[24],CalledNb[24],SubScriberNb[24];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(AsTid,0x00,sizeof(AsTid));
            memset(CallingNb,0x00,sizeof(CallingNb));
            memset(CalledNb,0x00,sizeof(CalledNb));
            memset(SubScriberNb,0x00,sizeof(SubScriberNb));

            ln_ret = getSRMParam( ptrData, "as_tid",AsTid);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "calling_nb",CallingNb);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            ln_ret = getSRMParam( ptrData, "called_nb",CalledNb);
            if(ln_ret) field_find_f += 100;
            else field_find_f +=200;

            ln_ret = getSRMParam( ptrData, "subscriber_nb",SubScriberNb);
            if(ln_ret) field_find_f += 1000;
            else field_find_f +=2000;

            if(field_find_f != 1111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_CC_Status_Update Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            sprintf(ReqBuf,"%s,%s,%s,%s",AsTid,CallingNb,CalledNb,SubScriberNb);
            logprintf(DEBUG_LEVEL2, "Req_CC_Status_Update Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,18)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_CC_Status_Update connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 200, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
        }
        else if (strcmp(strCmd, "Req_CC_End")==0)
        {
            logprintf(DEBUG_LEVEL3, "Req_CC_End into board=%d, channel=%d\n",recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char AsTid[24],CallingNb[24],CalledNb[24],SubScriberNb[24],Result[8];
                
            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(AsTid,0x00,sizeof(AsTid));
            memset(CallingNb,0x00,sizeof(CallingNb));
            memset(CalledNb,0x00,sizeof(CalledNb));
            memset(SubScriberNb,0x00,sizeof(SubScriberNb));
            memset(Result,0x00,sizeof(Result));

            ln_ret = getSRMParam( ptrData, "as_tid",AsTid);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;
            
            ln_ret = getSRMParam( ptrData, "calling_nb",CallingNb);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            ln_ret = getSRMParam( ptrData, "called_nb",CalledNb);
            if(ln_ret) field_find_f += 100;
            else field_find_f +=200;

            ln_ret = getSRMParam( ptrData, "subscriber_nb",SubScriberNb);
            if(ln_ret) field_find_f += 1000;
            else field_find_f +=2000;

            ln_ret = getSRMParam( ptrData, "result",Result);
            if(ln_ret) field_find_f += 10000;
            else field_find_f +=20000;

            if(field_find_f != 11111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_CC_End Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            sprintf(ReqBuf,"%s,%s,%s,%s,%s",AsTid,CallingNb,CalledNb,SubScriberNb,Result);
            logprintf(DEBUG_LEVEL2, "Req_CC_End Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,19)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_CC_End connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 200, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
        }
        else if (strcmp(strCmd, "Req_CC_Result")==0)
        {
            logprintf(DEBUG_LEVEL3, "Req_CC_Result into board=%d, channel=%d\n",recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            char ReqBuf[256];
            char AsTid[24],CallingNb[24],CalledNb[24],SubScriberNb[24],Result[8];
            char Method[24],MethodSeq[12],MethodReturn[12],RoutedNb[24];

            memset(ReqBuf,0x00,sizeof(ReqBuf));
            memset(AsTid,0x00,sizeof(AsTid));
            memset(CallingNb,0x00,sizeof(CallingNb));
            memset(CalledNb,0x00,sizeof(CalledNb));
            memset(SubScriberNb,0x00,sizeof(SubScriberNb));
            memset(Result,0x00,sizeof(Result));

            ln_ret = getSRMParam( ptrData, "as_tid",AsTid);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "calling_nb",CallingNb);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            ln_ret = getSRMParam( ptrData, "called_nb",CalledNb);
            if(ln_ret) field_find_f += 100;
            else field_find_f +=200;

            ln_ret = getSRMParam( ptrData, "subscriber_nb",SubScriberNb);
            if(ln_ret) field_find_f += 1000;
            else field_find_f +=2000;

            ln_ret = getSRMParam( ptrData, "result",Result);
            if(ln_ret) field_find_f += 10000;
            else field_find_f +=20000;

            ln_ret = getSRMParam( ptrData, "method",Method);
            if(ln_ret) field_find_f += 100000;
            else field_find_f +=200000;

            ln_ret = getSRMParam( ptrData, "method_seq",MethodSeq);
            if(ln_ret) field_find_f += 1000000;
            else field_find_f +=2000000;

            ln_ret = getSRMParam( ptrData, "method_return",MethodReturn);
            if(ln_ret) field_find_f += 10000000;
            else field_find_f +=20000000;

            getSRMParam( ptrData, "routed_nb",RoutedNb);

            if(field_find_f != 11111111)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_CC_Result Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            sprintf(ReqBuf,"%s,%s,%s,%s,%s,%s,%s,%s,%s",AsTid,CallingNb,CalledNb,SubScriberNb,Result,Method,MethodSeq,MethodReturn,RoutedNb);
            logprintf(DEBUG_LEVEL2, "Req_CC_Result Req body = %s\n",ReqBuf);

            if(g_INGWManager.SendMessage(data, ReqBuf,20)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "Req_CC_Result connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 200, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
        }
#ifndef INMG_MODE
		else if(strcmp(strCmd, "SendToSMS")==0){
            logprintf(DEBUG_LEVEL3, "SendToSMS into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
            int ln_ret,field_find_f = 0;
            int ln_sms_type=0;
            int ln_msg_type=0;

            char Buf[256];
            char Type[24];

            memset(Buf,0x00,sizeof(Buf));
            memset(Type,0x00,sizeof(Type));

            ln_ret = getSRMParam( ptrData, "sms_type",Type);
            if(ln_ret) field_find_f += 1;
            else field_find_f +=2;

            ln_ret = getSRMParam( ptrData, "desc",Buf);
            if(ln_ret) field_find_f += 10;
            else field_find_f +=20;

            if(field_find_f != 11)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "SendToSMS Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            ln_sms_type = atoi(Type);

            if(ln_sms_type == 1)
                ln_msg_type = 6;
            else
                ln_msg_type = 7;

            if(g_INGWManager.SendMessage(data, Buf,ln_msg_type)<0)
            {
                    nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                    msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
                    logprintf(DEBUG_ERROR, "ResPBRR connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
                    pthread_exit((void*)-1);
            }

            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_LEVEL3, "SendToSMS() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
    }
#endif
#ifndef  INGW_MODE
    #ifdef JSON_INGW_MODE
    else if(strcmp(strCmd, "Req_PrepayPhone")==0)
    {
        logprintf(DEBUG_LEVEL3, "Req_PrepayPhone() into  board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
        int field_find_f = 0,ret;
        char Calling[32];

        memset(Calling,0x00,sizeof(Calling));

        ret = getSRMParam( ptrData, "called_num",Calling );
        if (ret) field_find_f += 1;
        else field_find_f += 2;

        if(field_find_f != 1)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 90, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "Req_PrepayPhone() Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }

        logprintf(DEBUG_LEVEL2, "Req_PrepayPhone() Req Called Num = %s\n",Calling);

        if (g_INGWManager.SendMessage(data, Calling,21)<0)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 90, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "Req_PrepayPhone() connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }

    }

    #endif
#endif

#endif
#ifdef INMG_MODE
    else if(strcmp(strCmd, "SendToSMS")==0){
        logprintf(DEBUG_LEVEL3, "SendToSMS into  userno=%s, board=%d, channel=%d\n", strPhoneNo, recHEAD.board, recHEAD.channel);
        int ln_ret,field_find_f = 0;
        int ln_sms_type=0;
        int ln_msg_type=0;

        char Buf[256];
        char key_buf[64];
        char Type[24];

        memset(Buf,0x00,sizeof(Buf));
        memset(Type,0x00,sizeof(Type));
        memset(key_buf,0x00,sizeof(key_buf));

        ln_ret = getSRMParam( ptrData, "sms_type",Type);
        if(ln_ret) field_find_f += 1;
        else field_find_f +=2;

        ln_ret = getSRMParam( ptrData, "desc",Buf);
        if(ln_ret) field_find_f += 10;
        else field_find_f +=20;

        ln_ret = getSRMParam( ptrData, "key",key_buf);
        if(ln_ret) field_find_f += 100;
        else field_find_f +=200;

        if(field_find_f != 111)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "SendToSMS Unknown-msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }

        ln_sms_type = atoi(Type);

        if(ln_sms_type == 1)
            ln_msg_type = 6;
        else if(ln_sms_type == 2)
            ln_msg_type = 7;
        else
            ln_msg_type = 8;

        if(g_INMGManager.SendMessage(data, Buf, ln_msg_type, key_buf) < 0)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, -1, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "ResPBRR connection-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }
        logprintf(DEBUG_LEVEL3, "SendToSMS() board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
    }
#endif
#ifdef	INGW_MODE
	else if (strcmp(strCmd, "Req_PrepayPhone")==0)
	{
		char	szCalledNum[32];
		
		if (g_nHA_State == HA_Active)  // Active-DGM¿¿ LBS_Call¿ ¿¿¿¿...	
		{
			getSRMParam(ptrData, "called_num", szCalledNum);
			
			if (g_IngwMng.Send_Ingw_SVC_Req(&recHEAD, szCalledNum) < 0)
			{
				logprintf(DEBUG_ERROR, "Send_Ingw_SVC_Req() fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
				pthread_exit((void*)-1);
			}
			logprintf(DEBUG_LEVEL2, "Send_Ingw_SVC_Req - board=%d, channel=%d, callid=%d - called num=%s\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid,
									szCalledNum);
		}
		else
			logprintf(DEBUG_LEVEL2, "Send_Ingw_SVC_Req Ignored (HA_Standby) - board=%d, channel=%d, callid=%d\n", 
									recHEAD.board, 
									recHEAD.channel,
									recHEAD.callid);
	}
#endif
#ifdef CDGW_MODE
    else if (strcmp(strCmd, "Req_Sampling")==0){
        logprintf(DEBUG_LEVEL3, "Req_Sampling into board=%d, channel=%d\n",recHEAD.board, recHEAD.channel);
        int ln_ret,field_find_f = 0;
        char SvcName[18];
        char ReqBuf[1024];

        memset(SvcName,0x00,sizeof(SvcName));
        memset(ReqBuf,0x00,sizeof(ReqBuf));

        ln_ret = getSRMParam( ptrData, "svc_name",SvcName);
        if(ln_ret) field_find_f += 1;
        else field_find_f +=2;

        ln_ret = getSRMParam( ptrData, "sampling",ReqBuf);
        if(ln_ret) field_find_f += 10;
        else field_find_f +=20;

        if(field_find_f != 11)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 300, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "Req_Sampling No data msg : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }

        logprintf(DEBUG_LEVEL2, "Req_Sampling Req body = %s\n",ReqBuf);

        if(g_CDGWManager.SendMessage((char*)&recHEAD, SvcName,ReqBuf)<0)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 300, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "Req_Sampling send-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }
        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 200, PARAM_ETX);
        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);

    }
    else if (strcmp(strCmd, "Req_Sampling4Rd")==0){
        logprintf(DEBUG_LEVEL3, "Req_Sampling4Rd into board=%d, channel=%d\n",recHEAD.board, recHEAD.channel);
        int ln_ret,field_find_f = 0;
        char SvcName[18];
        char ReqBuf[1024];
        char RecNum[8];
        char RecCol[8];
        char ReqRecBuf[1024];
        int nRecNum = 0, nRecCol = 0;

        memset(SvcName,0x00,sizeof(SvcName));
        memset(ReqBuf,0x00,sizeof(ReqBuf));
        memset(RecNum,0x00,sizeof(RecNum));
        memset(RecCol,0x00,sizeof(RecCol));

        memset(ReqRecBuf,0x00,sizeof(ReqRecBuf));

        ln_ret = getSRMParam( ptrData, "svc_name",SvcName);
        if(ln_ret) field_find_f += 1;
        else field_find_f += 2;

        ln_ret = getSRMParam( ptrData, "sampling",ReqBuf);
        if(ln_ret) field_find_f += 10;
        else field_find_f += 20;

        ln_ret = getSRMParam( ptrData, "recoding_num",RecNum);  //Recording Cnt 
        if(ln_ret) field_find_f += 100;
        else field_find_f +=200;

        ln_ret = getSRMParam( ptrData, "recoding_col",RecCol);   //Recoding Total Count
        if(ln_ret) field_find_f += 1000;
        else field_find_f += 2000;

        ln_ret = getSRMParam( ptrData, "recoding",ReqRecBuf);   //Recoding Data(DELIM = ';')
        if(ln_ret) field_find_f += 10000;
        else field_find_f += 20000;

        nRecNum = atoi(RecNum);
        nRecCol = atoi(RecCol);

        logprintf(DEBUG_LEVEL2, "Req_Sampling4rd recoding_num = %d, recoding_col = %d\n",nRecNum, nRecCol);
        logprintf(DEBUG_LEVEL2, "Req_Sampling4rd Req Sampling body = %s\n",ReqBuf);
        logprintf(DEBUG_LEVEL2, "Req_Sampling4rd Req Recoding body = %s\n",ReqRecBuf);

        if( (field_find_f != 11111) || ((nRecNum < 0) || (nRecNum > 10)) )
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 300, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "Req_Sampling4rd error data msg : board=%d, channel=%d, ErrorReason=%d nRec=%d\n", recHEAD.board, recHEAD.channel,field_find_f, nRecNum);
            pthread_exit((void*)-1);
        }
        if(g_CDGWManager.SendMessage((char*)&recHEAD, SvcName, ReqBuf, nRecNum, nRecCol, ReqRecBuf)<0)
        {
            nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 300, PARAM_ETX);
            msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);
            logprintf(DEBUG_ERROR, "Req_Sampling send-fail : board=%d, channel=%d\n", recHEAD.board, recHEAD.channel);
            pthread_exit((void*)-1);
        }

        nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX, 200, PARAM_ETX);
        msendsig(nIndex, SRM_00+recHEAD.board, SRM_MSG_ID, (unsigned char*)SendBuffer);

    }
#endif

	pthread_exit((void*)0);
}

int getSRMParam( char *sSrc, char *sParamName, char *sData )
{
  char *pPos, *pEPos;
  char sTmp[64];
  int  nNameLen, nDataLen;

  nDataLen = 0;
  nNameLen = sprintf( sTmp, "%s=", sParamName );

  pPos = strstr(sSrc, sTmp);
  sData[0] = 0x00;

  if( pPos )
  { 
	pPos++;
    pEPos = strchr(pPos, PARAM_ETX);
    nDataLen = (pEPos-pPos)-nNameLen;
    memcpy(sData, pPos+nNameLen, nDataLen);
    sData[ nDataLen ] = 0x00;
  }

  return nDataLen;
}


int	SRM_ExtCommand(char* data, int len)
{
	int			nIndex;
	pthread_t 	extThread;

// 20111220 XBus-buffer overwrite ¿¿ ¿¿... ¿¿
	nIndex = nXBusBufIndex;
	memset(szXBusBuffer[nIndex], 0, sizeof(char)*MAX_XBUS_DATA_BUF_SIZE);
	memcpy(szXBusBuffer[nIndex], data, len);

// 20111220 XBus-buffer overwrite ¿¿ ¿¿... ¿¿
//	pthread_create(&extThread, NULL, &SRM_ExtThread, (void*)data);
	pthread_create(&extThread, NULL, &SRM_ExtThread, (void*)szXBusBuffer[nIndex]);
	pthread_detach(extThread);

// 20111220 XBus-buffer overwrite ¿¿ ¿¿... ¿¿
	nXBusBufIndex++;
	if (nXBusBufIndex >= MAX_XBUS_DATA_CNT)
		nXBusBufIndex = 0;
		
	return 0;
}

/***************************************************************************
 * Function Name :	set_mmchead
 * ------------------------------------------------------------------------
 * General :  	setting MMC Header
 *
 * Return Value : 	-
 * ------------------------------------------------------------------------
 * Arguments
 *     Input:	response	- header to send
 *     		request		- received header
 *     		len		- size of response message
 *     Output:
 ***************************************************************************/
void set_mmchead(MMCHD* response, MMCHD* request, int len, bool bContinue)
{
	response->Len = len;
	response->MsgID = request->MsgID;
	response->CmdNo = request->CmdNo;
	response->From  = DGM_A+g_nSelfId*16;	//DGM
	response->To    = request->From;
	response->Type  = bContinue ? MMC_TYPE_CONTINUE : MMC_TYPE_END;
	response->JobNo = request->JobNo;
	response->arg1 = request->arg1;
	response->arg2 = request->arg2;
	response->Time  = (LONG)time(NULL);
	response->SockFD= request->SockFD;
}

/***************************************************************************
 * Function Name :	send_config_mmc()
 * ------------------------------------------------------------------------
 * General :  	Sending MMC Config-Message
 *
 * Return Value : 	-
 * ------------------------------------------------------------------------
 * Arguments
 *     Input:	
 *     Output:
 ***************************************************************************/
void	send_config_mmc(MMCPDU *msg_MMC)
{
	DIS_CONFIG_DGM	msg_CONFIG_DGM;
	memset(&msg_CONFIG_DGM, 0x00, sizeof(msg_CONFIG_DGM));	
	set_mmchead(&msg_CONFIG_DGM.mmc_head, &msg_MMC->Head, sizeof(msg_CONFIG_DGM), false);
	msg_CONFIG_DGM.LogFile	  = g_bDEBUG_LOGFILE;
	msg_CONFIG_DGM.DebugLevel = g_nDEBUG_LEVEL;
	msendsig(sizeof(msg_CONFIG_DGM), MGM, MSG_ID_MMC, (BYTE *)&msg_CONFIG_DGM);	
}

/***************************************************************************
 * Function Name :	send_stat_mmc()
 * ------------------------------------------------------------------------
 * General :  	Sending MMC Statistics-Message
 *
 * Return Value : 	-
 * ------------------------------------------------------------------------
 * Arguments
 *     Input:	
 *     Output:
 ***************************************************************************/
void	send_stat_mmc(MMCPDU *msg_MMC)
{
	DIS_STAT_DGM	msg_STAT_DGM;
	memset(&msg_STAT_DGM, 0x00, sizeof(msg_STAT_DGM));	
	set_mmchead(&msg_STAT_DGM.mmc_head, &msg_MMC->Head, sizeof(msg_STAT_DGM), false);
	msg_STAT_DGM.nRelayReqIn_Counts = g_nReqIn;
	msg_STAT_DGM.nRelayReqOut_Counts = g_nReqOut;
	msg_STAT_DGM.nRelayResIn_Counts = g_nResIn;
	msg_STAT_DGM.nRelayResOut_Counts = g_nResOut;
	msg_STAT_DGM.nPortalAuthReq_Counts = g_nAuth;
	msendsig(sizeof(msg_STAT_DGM), MGM, MSG_ID_MMC, (BYTE *)&msg_STAT_DGM);	
//	logprintHex(DEBUG_LEVEL2, (char*)&msg_STAT_DGM, sizeof(msg_STAT_DGM), "MMC DIS-STAT-DGM");
}

/***************************************************************************
 * Function Name :	send_stat_sts()
 * ------------------------------------------------------------------------
 * General :  	Sending STS Statistics to SGM
 *
 * Return Value : 	-
 * ------------------------------------------------------------------------
 * Arguments
 *     Input:	
 *     Output:
 ***************************************************************************/
void	send_stat_sts(unsigned char nCommand)
{
	DGM_STS	msg_STS_DGM;

	if (nCommand==STS_RST)
	{
		g_stsBind_Req = 0;
		g_stsBind_Success = 0;
		g_stsBind_Fail = 0;
		g_stsDeliver_Req = 0;
		g_stsDeliver_Success = 0;
		g_stsDeliver_Fail = 0;
		g_stsReport_Success = 0;
		g_stsReport_Invalid = 0;
		g_stsReport_Poweroff = 0;
		g_stsReport_Hidden = 0;
		g_stsReport_TermFull = 0;
		g_stsReport_Etc = 0;
		g_stsRingId_Req = 0;
		g_stsRingId_Success = 0;
		g_stsRingId_Fail = 0;
		return;
	}	

	memset(&msg_STS_DGM, 0x00, DGM_STS_LEN);
	msg_STS_DGM.hdr.len = DGM_STS_LEN;
	msg_STS_DGM.hdr.rstFlag = STS_RESULT;
	msg_STS_DGM.Bind_Req = g_stsBind_Req;
	msg_STS_DGM.Bind_Success = g_stsBind_Success;
	msg_STS_DGM.Bind_Fail = g_stsBind_Fail;
	msg_STS_DGM.Deliver_Req = g_stsDeliver_Req;
	msg_STS_DGM.Deliver_Success = g_stsDeliver_Success;
	msg_STS_DGM.Deliver_Fail = g_stsDeliver_Fail;
	msg_STS_DGM.Report_Success = g_stsReport_Success;
	msg_STS_DGM.Report_Invalid = g_stsReport_Invalid;
	msg_STS_DGM.Report_Poweroff = g_stsReport_Poweroff;
	msg_STS_DGM.Report_Hidden = g_stsReport_Hidden;
	msg_STS_DGM.Report_TermFull = g_stsReport_TermFull;
	msg_STS_DGM.Report_Etc = g_stsReport_Etc;
	msg_STS_DGM.RingId_Req = g_stsRingId_Req;
	msg_STS_DGM.RingId_Success = g_stsRingId_Success;
	msg_STS_DGM.RingId_Fail = g_stsRingId_Fail;
	msendsig(DGM_STS_LEN, SGM, SGM_STAT_MSG_ID, (unsigned char*)&msg_STS_DGM);
	
	if (nCommand==STS_SEND_RST)
	{
		g_stsBind_Req = 0;
		g_stsBind_Success = 0;
		g_stsBind_Fail = 0;
		g_stsDeliver_Req = 0;
		g_stsDeliver_Success = 0;
		g_stsDeliver_Fail = 0;
		g_stsReport_Success = 0;
		g_stsReport_Invalid = 0;
		g_stsReport_Poweroff = 0;
		g_stsReport_Hidden = 0;
		g_stsReport_TermFull = 0;
		g_stsReport_Etc = 0;
		g_stsRingId_Req = 0;
		g_stsRingId_Success = 0;
		g_stsRingId_Fail = 0;
	}
}

/***************************************************************************
 * Function Name :      readFunc
 * ------------------------------------------------------------------------
 * General :    x-busAC s-bus Callback Funtion
 *
 * Return Value :       -
 * ------------------------------------------------------------------------
 * Arguments
 *     Input:   len - size of received msg
 *              msg_ptr - pointer of received msg
 *     Output:
 ***************************************************************************/
int readFunc(int len, unsigned char *msg_ptr)
{
	return 1;
}

/***************************************************************************
 * Function Name :      mreadFunc
 * ------------------------------------------------------------------------
 * General :    x-busAC m-bus Callback Function
 *
 * Return Value :       -
 * ------------------------------------------------------------------------
 * Arguments
 *     Input:   len - size of received msg
 *              msg_ptr - pointer of received msg
 *     Output:  
 ***************************************************************************/
int mreadFunc(int len, unsigned char *msg_ptr)
{
	XBUS_MSG *xbus_msg = (XBUS_MSG*)msg_ptr;
	DGM_MSG *dgm_msg = (DGM_MSG*)xbus_msg->Data;
	STS_MSG	*msg_STS_DGM = (STS_MSG*)xbus_msg->Data;
	CMIM_PACKET *cmim_msg = (CMIM_PACKET*)xbus_msg->Data;
	int fd = dgm_msg->hdr.sockFd, nIndex, nLength;
	OTHERALLOCRESP *bgame_msg = (OTHERALLOCRESP*)xbus_msg->Data;
	cstring	strCallerNo, strCalleeNo, strTransferNo, strMessage;
#ifdef  VOIP_070        
        cstring strUserId, strCallerCID, strCalleeCID, strChargeType, strMaxLength, strCPID, strCPRegID;
#endif  
	cstring	strReqId, strReqAddr, strCallee1, strCallee2, strCallee3, strCallee4, strCallee5, strCallee6, strCallee7, strCallee8;
	char chService, chMediaType, chChargeType, chTerminalType;
	MMCPDU	*msg_MMC = (MMCPDU*)xbus_msg->Data;
	SAM_HEAD recHEAD;
	SET_CONFIG_DGM *msg_CONFIG_DGM = (SET_CONFIG_DGM*)xbus_msg->Data;
	char strToAddr[64];

//	SPY_showHex((char*)msg_ptr, len, "mreadFunc");
	*(msg_ptr+len) = '\0';
//	logprintf(DEBUG_LEVEL1, "DGM xbus recv msgId=%x\n", xbus_msg->hdr.MsgId);
	switch(xbus_msg->hdr.MsgId)
	{
		case DGM_MSG_ID:
			dgm_msg->hdr.len = len - XBUS_MSG_HDR_LEN;
			if (IsExistSocket(fd))
			{
				TCP_WriteData(fd, (char *)dgm_msg, (int)len-XBUS_MSG_HDR_LEN);
//				logprintf(DEBUG_LEVEL2, "DBM MBusCallback(%d)=%s\n", dgm_msg->hdr.len, dgm_msg->param);
			}
			break;
		case RELAY_MSG_ID:
			dgm_msg->hdr.len = len - XBUS_MSG_HDR_LEN;
			if (IsExistSocket(fd))
			{
				g_nResIn++;
				TCP_WriteData(fd, (char *)dgm_msg, (int)len-XBUS_MSG_HDR_LEN);
				logprintf(DEBUG_LEVEL2, "RELAY MBusCallback(%d) fd=%d, %s\n", dgm_msg->hdr.len, fd, dgm_msg->param);
				g_nResOut++;
			}
			break;
		case SCM_MSG:
//			SPY_showHex(xbus_msg->Data, len - XBUS_MSG_HDR_LEN, "xbus callback");
			if (strcmp((char*)bgame_msg->serviceKey,g_strSMS)==0)
			{
				strCallerNo.copyfrom( (char*)&bgame_msg->userdata[0], 30);
				strCalleeNo.copyfrom( (char*)&bgame_msg->userdata[30], 30);
				strTransferNo.copyfrom( (char*)&bgame_msg->userdata[60], 30);
				strMessage.copyfrom( (char*)&bgame_msg->userdata[90], 128);
				if (bgame_msg->board==255) 
				{
					logprintf(DEBUG_ERROR, "SCM Channel Allocation Fail!\n");
					break;
				}
				recHEAD.board = bgame_msg->board;
				recHEAD.channel = bgame_msg->ch;
				recHEAD.id = 0x0300;
				recHEAD.callid = rand();
				char sendBuffer[1024];
				memset(sendBuffer, 0x00, sizeof(sendBuffer));
				memcpy(sendBuffer, &recHEAD, SAM_HEAD_SIZE);
				nIndex = SAM_HEAD_SIZE;
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "event", PARAM_STX, "cmd.SMS_SIP", PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "svckey", PARAM_STX, "SMS_SIP", PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "board", PARAM_STX, bgame_msg->board, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "channel", PARAM_STX, bgame_msg->ch, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "from", PARAM_STX, strCallerNo.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to", PARAM_STX, strCalleeNo.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "transferno", PARAM_STX, strTransferNo.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "message", PARAM_STX, strMessage.strData.c_str(), PARAM_ETX);
				logprintf(DEBUG_LEVEL3, "SOAP Message to SRM nLen=%d | %s\n", nIndex, &sendBuffer[SAM_HEAD_SIZE]);
				msendsig(nIndex, SRM_00+bgame_msg->board, 0x6001, (unsigned char*)&sendBuffer);

			}
			else if (strcmp((char*)bgame_msg->serviceKey,g_strClickCall)==0)
			{
				strCallerNo.copyfrom( (char*)&bgame_msg->userdata[0], 30);
				strCalleeNo.copyfrom( (char*)&bgame_msg->userdata[30], 30);
#ifdef VOIP_070         
				strCallerCID.copyfrom( (char*)&bgame_msg->userdata[60], 30);
				strCalleeCID.copyfrom( (char*)&bgame_msg->userdata[90], 30);
				strChargeType.copyfrom( (char*)&bgame_msg->userdata[120], 16);
				strMaxLength.copyfrom( (char*)&bgame_msg->userdata[136], 16);
				strCPID.copyfrom( (char*)&bgame_msg->userdata[152], 30);
				strCPRegID.copyfrom( (char*)&bgame_msg->userdata[182], 30);
#endif
				if (bgame_msg->board==255) 
				{
					logprintf(DEBUG_ERROR, "SCM Channel Allocation Fail!\n");
					break;
				}
				recHEAD.board = bgame_msg->board;
				recHEAD.channel = bgame_msg->ch;
				recHEAD.id = 0x0300;
				recHEAD.callid = rand();
				char sendBuffer[1024];
				memset(sendBuffer, 0x00, sizeof(sendBuffer));
				memcpy(sendBuffer, &recHEAD, SAM_HEAD_SIZE);
				nIndex = SAM_HEAD_SIZE;
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "event", PARAM_STX, "cmd.ClickCall", PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "svckey", PARAM_STX, g_strClickCall, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "board", PARAM_STX, bgame_msg->board, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "channel", PARAM_STX, bgame_msg->ch, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "from", PARAM_STX, strCallerNo.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to", PARAM_STX, strCalleeNo.strData.c_str(), PARAM_ETX);
#ifdef VOIP_070                 
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "caller_cid", PARAM_STX, strCallerCID.strData.c_str(), PARAM_ETX);      
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "callee_cid", PARAM_STX, strCalleeCID.strData.c_str(), PARAM_ETX);      
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "charge_type", PARAM_STX, strChargeType.strData.c_str(), PARAM_ETX);    
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "max_length", PARAM_STX, strMaxLength.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "cp_id", PARAM_STX, strCPID.strData.c_str(), PARAM_ETX);        
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "cp_regid", PARAM_STX, strCPRegID.strData.c_str(), PARAM_ETX);
#endif
				logprintf(DEBUG_LEVEL3, "SOAP Message to SRM nLen=%d | %s\n", nIndex, &sendBuffer[SAM_HEAD_SIZE]);
				msendsig(nIndex, SRM_00+bgame_msg->board, 0x6001, (unsigned char*)&sendBuffer);
			}
			else if (strcmp((char*)bgame_msg->serviceKey,g_strClickSvc)==0)
			{
				strReqId.copyfrom( (char*)&bgame_msg->userdata[0], 10);
				strReqAddr.copyfrom( (char*)&bgame_msg->userdata[10], 128);
				chMediaType = bgame_msg->userdata[138];
				chChargeType = bgame_msg->userdata[139];
				chTerminalType = bgame_msg->userdata[140];
				strCallerNo.copyfrom( (char*)&bgame_msg->userdata[141], 24);
				strCallee1.copyfrom( (char*)&bgame_msg->userdata[165], 24);
				strCallee2.copyfrom( (char*)&bgame_msg->userdata[189], 24);
				strCallee3.copyfrom( (char*)&bgame_msg->userdata[213], 24);
				strCallee4.copyfrom( (char*)&bgame_msg->userdata[237], 24);
				strCallee5.copyfrom( (char*)&bgame_msg->userdata[261], 24);
				strCallee6.copyfrom( (char*)&bgame_msg->userdata[285], 24);
				strCallee7.copyfrom( (char*)&bgame_msg->userdata[309], 24);
				strCallee8.copyfrom( (char*)&bgame_msg->userdata[333], 24);
				if (bgame_msg->board==255) 
				{
					logprintf(DEBUG_ERROR, "SCM Channel Allocation Fail!\n");
					//------------------- 
					//
					break;
				}
				recHEAD.board = bgame_msg->board;
				recHEAD.channel = bgame_msg->ch;
				recHEAD.id = 0x0300;
				recHEAD.callid = rand();
				char sendBuffer[1024];
				memset(sendBuffer, 0x00, sizeof(sendBuffer));
				memcpy(sendBuffer, &recHEAD, SAM_HEAD_SIZE);
				nIndex = SAM_HEAD_SIZE;
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "event", PARAM_STX, "cmd.ClickToService", PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "svckey", PARAM_STX, g_strClickSvc, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "board", PARAM_STX, bgame_msg->board, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "channel", PARAM_STX, bgame_msg->ch, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "req_id", PARAM_STX, strReqId.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "req_addr", PARAM_STX, strReqAddr.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_CHARPARAM_FORMAT, "media_type", PARAM_STX, chMediaType, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_CHARPARAM_FORMAT, "charge_type", PARAM_STX, chChargeType, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_CHARPARAM_FORMAT, "terminal_type", PARAM_STX, chTerminalType, PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "from", PARAM_STX, strCallerNo.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to1", PARAM_STX, strCallee1.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to2", PARAM_STX, strCallee2.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to3", PARAM_STX, strCallee3.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to4", PARAM_STX, strCallee4.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to5", PARAM_STX, strCallee5.strData.c_str(), PARAM_ETX);
				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to6", PARAM_STX, strCallee6.strData.c_str(), PARAM_ETX);
//				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to7", PARAM_STX, strCallee7.strData.c_str(), PARAM_ETX);
//				nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to8", PARAM_STX, strCallee8.strData.c_str(), PARAM_ETX);
				logprintf(DEBUG_LEVEL3, "SOAP Message to SRM nLen=%d | %s\n", nIndex, &sendBuffer[SAM_HEAD_SIZE]);
				msendsig(nIndex, SRM_00+bgame_msg->board, 0x6001, (unsigned char*)&sendBuffer);
			}

			//20141231 minwoo 
	//		else if (strcmp((char*)bgame_msg->serviceKey,"PBTEST")==0)
			else if (strcmp((char*)bgame_msg->serviceKey,"INPB")==0)
            {

                if (bgame_msg->board==255)
                {
                    logprintf(DEBUG_ERROR, "SCM Channel Allocation Fail!\n");
                    break;
                }
                recHEAD.board = bgame_msg->board;
                recHEAD.channel = bgame_msg->ch;
                recHEAD.id = 0x0300;
                recHEAD.callid = rand();
			
                char sendBuffer[1024];
				REQ_INGW_REROUTING lx_ingw_rerouting;

				memset(&lx_ingw_rerouting,0x00,sizeof(REQ_INGW_REROUTING));
                memset(sendBuffer, 0x00, sizeof(sendBuffer));
                memcpy(sendBuffer, &recHEAD, SAM_HEAD_SIZE);
				memcpy(&lx_ingw_rerouting,(char*)&bgame_msg->userdata,sizeof(REQ_INGW_REROUTING));			

                nIndex = SAM_HEAD_SIZE;
                nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "event", PARAM_STX, "cmd.PhoneBill", PARAM_ETX);
//                nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "svckey", PARAM_STX, "PBTEST", PARAM_ETX);
                nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "svckey", PARAM_STX, "INPB", PARAM_ETX);
                nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "board", PARAM_STX, bgame_msg->board, PARAM_ETX);
                nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "channel", PARAM_STX, bgame_msg->ch, PARAM_ETX);
				
                nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "from", PARAM_STX, lx_ingw_rerouting.Calling, PARAM_ETX);
                nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "to", PARAM_STX,lx_ingw_rerouting.Calling, PARAM_ETX);
                nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "seq", PARAM_STX,lx_ingw_rerouting.Seq, PARAM_ETX);
                nIndex += sprintf(sendBuffer+nIndex, EVENT_STRPARAM_FORMAT, "passwd", PARAM_STX,lx_ingw_rerouting.Passwd, PARAM_ETX);
                nIndex += sprintf(sendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "payment", PARAM_STX, lx_ingw_rerouting.Payment, PARAM_ETX);
                nIndex += sprintf(sendBuffer+nIndex, EVENT_LONGPARAM_FORMAT, "commseq", PARAM_STX,lx_ingw_rerouting.seq, PARAM_ETX);

               logprintf(DEBUG_LEVEL3, "Phone Bill  Message to SRM nLen=%d | %s\n", nIndex, &sendBuffer[SAM_HEAD_SIZE]);
                msendsig(nIndex, SRM_00+bgame_msg->board, 0x6001, (unsigned char*)&sendBuffer);
            }          


			break;
		case SRM_MSG_ID:
#ifdef SRP_MODE
                        if (g_nHA_State == HA_Active)
#endif
				SRM_ExtCommand(xbus_msg->Data, (int)len-XBUS_MSG_HDR_LEN);
			break;
		case MSG_ID_MMC:
			if (msg_CONFIG_DGM->Side == g_nSelfId||
					msg_CONFIG_DGM->Side==2)
			switch(msg_MMC->Head.CmdNo)
			{
				case MSG_DIS_CONFIG:
                       			logprintf(DEBUG_LEVEL2, "MMC Display Config Command Request\n");
					send_config_mmc(msg_MMC);

					break;
				case MSG_DIS_STAT:
                       			logprintf(DEBUG_LEVEL2, "MMC Display Statistics Command Request\n");
					send_stat_mmc(msg_MMC);
#if 0
		static int aAlarm = 0;
		aAlarm = !aAlarm; 
		ALARM_MSG spyAlarm;
		memset(&spyAlarm, 0x00, sizeof(spyAlarm));
		spyAlarm.hdr.Len = sizeof(spyAlarm);
		spyAlarm.hdr.MsgID = MSG_ID_ALM;
		spyAlarm.hdr.CmdNo = 0x135;
		spyAlarm.hdr.From = DGM_A+g_nSelfId*16;
		spyAlarm.hdr.Time = time(NULL);
		spyAlarm.hdr.To = MGM;
		spyAlarm.hdr.Type = MMC_TYPE_END;
		spyAlarm.type = aAlarm;
		spyAlarm.location = DGM_A+g_nSelfId*16;
		spyAlarm.alarmFlag = aAlarm;
		spyAlarm.alarmId = 0x135;
		sprintf(spyAlarm.comment, "ENUM Server : UP");
		msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
#endif
#if 0
					SAM_HEAD recHEAD;					
					recHEAD.board = 0;					
					recHEAD.channel = 1;					
					recHEAD.id = 1;					
					recHEAD.callid = 1;					
				logprintf(DEBUG_LEVEL2, "MMC Debug#1... %d\n", 
					KeywordSearch(&recHEAD, "%E3%85%87%E3%85%87.", 1));
#endif
#if 0
				logprintf(DEBUG_LEVEL2, "MMC Debug... %d\n", 
					GetPNumInfo(&recHEAD, "%ED%99%8D%EA%B8%B8%EB%8F%99.%EB%8B%98"));
//					g_RNManager.SendMessage((char*)&recHEAD, "0162137678");
				logprintf(DEBUG_LEVEL2, "MMC Debug#2... %d\n", 
					SendMCTSResult("0", "1234qwer", "http://222.106.149.45:8103/services/ASRPCPort", "20080919123400", "60", "07077163000", "07077163001"));
#endif
					break;
				case MSG_SET_CONFIG:
					g_bDEBUG_LOGFILE = msg_CONFIG_DGM->LogFile ? TRUE : FALSE;
					g_nDEBUG_LEVEL = msg_CONFIG_DGM->DebugLevel;
           			logprintf(DEBUG_LEVEL2, "MMC Set Config Command Request... LogFile=%s, Level=%d\n", g_bDEBUG_LOGFILE ? "TRUE" : "FALSE", g_nDEBUG_LEVEL);
					memset(strToAddr, 0x00, sizeof(strToAddr));
					strToAddr[0] = 1;
					nIndex = 16;
					nIndex += sprintf(strToAddr+nIndex, "begin sp_setLogLevel(%d, %d, %d); end;", g_nASId, DGM_A+g_nSelfId*16, (g_bDEBUG_LOGFILE) ? g_nDEBUG_LEVEL : 0);
					msendsig(nIndex, SGM, SGM_ORCL_MSG_ID, (unsigned char*)strToAddr);
                       			logprintf(DEBUG_LEVEL1, "Log Level Update ... cmd=%s\n", strToAddr+16);
					send_config_mmc(msg_MMC);
					break;
				case MSG_RELOAD_SM:
#ifdef SM_MODE
					nIndex = g_SMManager.ReloadQueue();
                       			logprintf(DEBUG_LEVEL2, "MMC Reload Queue(SMS) Command Request... (reload count=%d)\n", nIndex);
#endif
					break;
			}
			break;
		case SGM_STAT_MSG_ID:
#ifdef SRP_MODE
			if (g_nHA_State == HA_Active)
#endif
				send_stat_sts(msg_STS_DGM->hdr.rstFlag);
			logprintf(DEBUG_LEVEL2, "STS Statistics Send Request...(%d)\n", msg_STS_DGM->hdr.rstFlag);
			break;
		default:
			break;
	}

	return 1;
}

/* Function Header
*pdh********************************************************
  PROCEDURE-NAME : SavePid
  PARAMETER      :
  RET. VALUE     :
  RECEIVED MSG.  :
  SENT  MSG.     :
  PROCEDURES     :
  DESCRIPTION    :
  REMARKS        :
*end*******************************************************/
int SavePid(void)
{
	FILE    *fp;
	char    psname[128];

	snprintf(psname, 127, "/var/run/dgm.pid");
	fp = fopen(psname, "w");
	if(fp == NULL)
	{
		printf("SavePid() fail file=%s\n", psname);
		exit(0);
	}
	fprintf(fp, "%d", getpid());
	fclose(fp);
	return 1;
}

/* Function Header
*pdh********************************************************
  PROCEDURE-NAME : DelPid
  PARAMETER      :
  RET. VALUE     :
  RECEIVED MSG.  :
  SENT  MSG.     :
  PROCEDURES     :
  DESCRIPTION    :
  REMARKS        :
*end*******************************************************/
int DelPid(void)
{
	FILE    *fp;
	char    psname[128], command[256];

	sprintf(psname, "/var/run/dgm.pid");
	fp = fopen(psname, "r");
	if(fp)
	{       
		fclose(fp);
		sprintf(command, "/bin/rm %s", psname);
		system(command);
		return 1;
	}
	return 0;
}
/*****************************************************
 *
 *****************************************************/
void logprintHex(char logLevel, char *buf, int cnt, char *info)
{
    char title[70];
    char tempTitle[] = {
        "##########################################################################\n"};

    int len;
    int noOfItem = 16;
    int Li, LMax, ToDo, Bi, Ai;
    char Ascii[80];
    unsigned char B;
    int tlen, t1len;
    char tStr[256];

    if(cnt <= 0){
        return;
    }

    len = strlen(info);
    if(len > 48){
        strcpy(title, " [");
        strncat(title, info, 48);
        strcat(title, "] ");
    } else sprintf(title, " [%s:%04d] ", info, cnt);

    bcopy(title, tempTitle + ((strlen(tempTitle)/2) - (strlen(title)/2)),
        strlen(title));
    logprintf(logLevel, tempTitle);

    /* Dump to std out in hex followed by ascii */
    for(ToDo = cnt, Bi = 0 ; ToDo > 0 ; ToDo -= LMax){
        bzero(tStr, sizeof(tStr));                  /* initilize tStr[] */

        LMax = (ToDo > noOfItem) ? noOfItem : ToDo; /* max bytes this line */
        tlen = sprintf(tStr, "%04X| ", Bi);
        Ai = 0;
        for(Li = 0; Li < LMax; Li++){           /* each byte this line */
            B = *buf++;                         /* next byte to show */
            t1len = sprintf(tStr + tlen, "%02X ", B);
            tlen += t1len;
            if(!isprint(B))     B = '.';        /* printable ascii? */
            Ascii[Ai++] = B;                    /* into ascii portiob */
        }                                       /* for Li */
        for(Li = LMax ; Li < noOfItem ; Li++){  /* pad short ln if necessary */
            t1len = sprintf(tStr + tlen, "   ");
            tlen += t1len;
        }
        Ascii[Ai] = 0;                          /* terminate the ascii */
        sprintf(tStr + tlen, "%s", Ascii);
        logprintf(logLevel, "%s\n", tStr);

        Bi += LMax;
    }

    /* # length = 70 */
    logprintf(logLevel, "##########################################################################\n");
}

int renameLogFile(void)
{
#define MAX_LOGFILE_SIZE  (1024 * 1024 * 100)
//#define MAX_LOGFILE_SIZE  (1024 * 30)

    static int m_year = 0;
    static int m_mon  = 0;
    static int m_day  = 0;
    static int m_log_count  = 0;

    char temp[256];
    char temp2[256];
    char cmd[256];
    time_t  cTime;
    struct tm _tm;
    struct stat buffer;
    int         status;

    time( &cTime );
    localtime_r(&cTime, &_tm);

    memset(temp, 0x00, sizeof(temp));

    if(m_year =! _tm.tm_year || m_mon != _tm.tm_mon || m_day != _tm.tm_mday) m_log_count = 0;

    m_year = _tm.tm_year;
    m_mon = _tm.tm_mon;
    m_day = _tm.tm_mday;

    sprintf(temp, DGM_LOGFILE_FORMAT, _tm.tm_year+1900, _tm.tm_mon+1, _tm.tm_mday);


    if((status = stat(temp, &buffer)) != -1) {
        if(buffer.st_size >= MAX_LOGFILE_SIZE) {
            while(true)
            {
                sprintf (temp2, "%s.%03d", temp, m_log_count);
                if((status = stat(temp2, &buffer)) != -1) {
                    if(buffer.st_size >= MAX_LOGFILE_SIZE) { m_log_count++; continue; }
                }
                sprintf(cmd, "mv %s %s", temp, temp2);
                system(cmd);
                break;
            }
            return 1;
        }
    }

    return 0;
}

void logprintf(char nDebugLevel, char *fmt, ...)
{
    if ( nDebugLevel<g_nDEBUG_LEVEL ) return;

    pthread_mutex_lock(&g_log_mutex); //MIN 20180814 ADD

    va_list arg;
    int nIndex=0;
    long clock;
    struct tm* mydate;
    FILE* logFile = NULL;
    char strLogFile[128];
    struct timeval LogTime;

    time(&clock);
    mydate = localtime(&clock);
    gettimeofday( &LogTime, NULL );

    sprintf(strLogFile, DGM_LOGFILE_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday);

    if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
        logFile = fopen(strLogFile, "a+");
    if (logFile==NULL){ pthread_mutex_unlock(&g_log_mutex); return; } //MIN 20180814 ADD

	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
	{
		if (g_bDEBUG_ANSIMODE)
			nIndex = fprintf(logFile, "^[s^[[=10F^[[=2F%02d:%02d:%02d^[[=6F.%06d^[[=10F][%s] ^[[0m^[u", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, (int)LogTime.tv_usec, DEBUG_LEVEL_STRING[nDebugLevel]);
		else
			nIndex = fprintf(logFile, "[%02d:%02d:%02d.%06d][%s] ", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, (int)LogTime.tv_usec, DEBUG_LEVEL_STRING[nDebugLevel]);
	}

	va_start(arg, fmt);
	// 20160722 bible
	// //  if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_DISPLAY)
	// //      vprintf(fmt, arg);
	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
	{
		vfprintf(logFile, fmt, arg);
		fclose(logFile);
	}
	va_end(arg);

	renameLogFile(); //MIN 20180814 ADD
	pthread_mutex_unlock(&g_log_mutex); //MIN 20180814 ADD
}



/*
void logprintf(char nDebugLevel, char *fmt, ...)
{
	if ( nDebugLevel<g_nDEBUG_LEVEL ) return;

	va_list arg;
	int nIndex=0;
	long clock;
	struct tm* mydate;
	FILE* logFile = NULL;
	char strLogFile[128];
	struct timeval LogTime;

	time(&clock);
	mydate = localtime(&clock);
	gettimeofday( &LogTime, NULL );

	sprintf(strLogFile, DGM_LOGFILE_FORMAT, mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday);

	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
		logFile = fopen(strLogFile, "a+");
	if (logFile==NULL) return;

	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
	{
		if (g_bDEBUG_ANSIMODE)
			nIndex = fprintf(logFile, "s[=10F[=2F%02d:%02d:%02d[=6F.%06d[=10F][%s] [0mu", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, (int)LogTime.tv_usec, DEBUG_LEVEL_STRING[nDebugLevel]);
		else
			nIndex = fprintf(logFile, "[%02d:%02d:%02d.%06d][%s] ", mydate->tm_hour, mydate->tm_min, mydate->tm_sec, (int)LogTime.tv_usec, DEBUG_LEVEL_STRING[nDebugLevel]);
	}

	va_start(arg, fmt);
	// 20160722 bible
//	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_DISPLAY)
//		vprintf(fmt, arg);
	if (nDebugLevel>DEBUG_LEVEL3||g_bDEBUG_LOGFILE)
	{
		vfprintf(logFile, fmt, arg);
		fclose(logFile);
	}
	va_end(arg);
}
*/

void send_sql(char* strSQL)
{
	int nIndex;
	char strQuery[984];
	memset(strQuery, 0x00, sizeof(strQuery));
	strQuery[0] = 1;
	nIndex = 16;
	nIndex += sprintf(strQuery+nIndex, "%s", strSQL);
       	logprintf(DEBUG_LEVEL1, "Send SQL to SGM =%s\n", strSQL);
	msendsig(nIndex, SGM, SGM_ORCL_MSG_ID, (unsigned char*)strQuery);
}
//20230518 sangchul add
void external_if_send_sql(unsigned int cmd, int ext_type, char *name, char *ip, int port, unsigned int nStatus, char *desc)
{
    char strQuery[984];
    int nIndex = 0;

    memset(strQuery, 0x00, sizeof(strQuery));

    /* ext_type =  1:ISMC 2:OFCS 103+(100+side):FNPS 104+(100*side):ROME ... */
    if( (port == NULL || ip == NULL) && cmd !=0 || ext_type < 0)
    {
        logprintf(DEBUG_INFO,"external_if_send_sql CMD:%d:argument ERROR\n", cmd);
        return;
    }

    /*03+(100+side):FNPS 104+(100*side):ROME ONLY*/
    // 20170109 bible : 105 - CCS Interface ?ß°?
    if(ext_type == 103 || ext_type == 104 || ext_type == 105)
        ext_type = ext_type+(100 * g_nSelfId);

    strQuery[0] = 1;
    nIndex = 16;
    if(cmd == 0)
    {
        nIndex += sprintf(strQuery+nIndex, "begin sp_External_IF_Init('%d', '%d'); end;", g_nASId, ext_type);
    }
    else if(cmd == 1)
    {
        nIndex += sprintf(strQuery+nIndex, "begin sp_External_IF_Add('%d', '%d', '%s', '%s', '%d', 0, '%s'); end;",
                            g_nASId, ext_type, name, ip, port, desc);
    }
    else if(cmd == 2)
    {
        nIndex += sprintf(strQuery+nIndex, "begin sp_External_IF_Update('%d', '%d' ,'%s', '%s', '%d', '%d'); end;",
                            g_nASId, ext_type, name, ip, port, nStatus);
    }
    msendsig(nIndex, SGM, SGM_ORCL_MSG_ID, (unsigned char*)strQuery);
    logprintf(DEBUG_LEVEL2, "external_if_send_sql CMD:%d: %s\n", cmd, strQuery+16);

    return;
}

void closeDGM(int option)
{
/*
#ifdef  PINT_MODE
	g_PlugInDMng.ReleaseError();
	sleep(5);
#endif
*/
	DelPid();
        exit(-1);
        //                                                                                                        
}

void LoadConfig()
{
	int i;
    char lz_temp[64];
    char lz_temp_value[16];
    char lz_cdgw_value[3];
	char strDGMConfigFile[128];
	csectioninifile myini;
 
       	logprintf(DEBUG_INFO, "************************ Configuration File Information ***************************\n");
       	logprintf(DEBUG_INFO, "Version = %d.%d.%d\n", nVersion_Major, nVersion_Minor, nVersion_Micro);
       	logprintf(DEBUG_INFO, "Date    = %s\n", strUpdate_Date);
       	logprintf(DEBUG_INFO, "Owner  = %s\n", strUpdate_Owner);
       	logprintf(DEBUG_INFO, "Desc    = %s\n", strUpdate_Desc);
	logprintf(DEBUG_INFO, "...................................................................................\n");
       	myini.open(ROLE_CONFIG_FILE);
       	if (myini.ExistName("AS.INDEX"))
       	{
       		g_nASId = myini["AS.INDEX"].toint();
		logprintf(DEBUG_INFO, "AS.INDEX = %d\n", g_nASId);
	}
       	if (myini.ExistName("SERVER.OMS"))
       	{
       		g_nSelfId = myini["SERVER.OMS"].toint();
		logprintf(DEBUG_INFO, "SERVER.OMS = %d\n", g_nSelfId);
	}
	myini.clear();

	memset(strDGMConfigFile, 0x00, sizeof(strDGMConfigFile));
	sprintf(strDGMConfigFile, DGM_CONFIG_FILE, g_nSelfId);

	myini.open(strDGMConfigFile);
	if (myini.ExistName("DEBUG.ANSIMODE"))
	{
		g_bDEBUG_ANSIMODE = myini["DEBUG.ANSIMODE"].tobool();
		logprintf(DEBUG_INFO, "DEBUG.ANSIMODE = %s\n", myini["DEBUG.ANSIMODE"].strData.c_str());
	}
	if (myini.ExistName("DEBUG.DISPLAY"))
	{
		g_bDEBUG_DISPLAY = myini["DEBUG.DISPLAY"].tobool();
		logprintf(DEBUG_INFO, "DEBUG.DISPLAY = %s\n", myini["DEBUG.DISPLAY"].strData.c_str());
	}
	if (myini.ExistName("DEBUG.LOGFILE"))
	{       
		g_bDEBUG_LOGFILE = myini["DEBUG.LOGFILE"].tobool();
		logprintf(DEBUG_INFO, "DEBUG.LOGFILE = %s\n", myini["DEBUG.LOGFILE"].strData.c_str());
	}
	if (myini.ExistName("DEBUG.LEVEL"))
	{
		g_nDEBUG_LEVEL = myini["DEBUG.LEVEL"].toint();
		if (g_nDEBUG_LEVEL<1) g_nDEBUG_LEVEL = 1;
		else if (g_nDEBUG_LEVEL>DEBUG_LEVEL3) g_nDEBUG_LEVEL = DEBUG_LEVEL3;
		logprintf(DEBUG_INFO, "DEBUG.LEVEL = %d\n", g_nDEBUG_LEVEL);
	}
#ifdef HSS_MODE
	logprintf(DEBUG_INFO, ".................................... HSS ..........................................\n");
#endif
	if (myini.ExistName("SERVER.HSS_IP"))
	{
		strcpy(g_strHSS_IP,myini["SERVER.HSS_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "SERVER.HSS_IP = %s\n", g_strHSS_IP);
	}
	if (myini.ExistName("SERVER.HSS_PORT"))
	{
		g_nHSS_Port = myini["SERVER.HSS_PORT"].toint();
		logprintf(DEBUG_INFO, "SERVER.HSS_PORT = %d\n", g_nHSS_Port);
	}
	if (myini.ExistName("SERVER.ORIGIN_HOST"))
	{
		strcpy(g_strOriginHost,(char*)myini["SERVER.ORIGIN_HOST"].strData.c_str());
		logprintf(DEBUG_INFO, "SERVER.ORIGIN_HOST = %s\n", g_strOriginHost);
	}
	if (myini.ExistName("SERVER.ORIGIN_REALM"))
	{
		strcpy(g_strOriginRealm,myini["SERVER.ORIGIN_REALM"].strData.c_str());
		logprintf(DEBUG_INFO, "SERVER.ORIGIN_REALM = %s\n", g_strOriginRealm);
	}
	if (myini.ExistName("SERVER.DEST_HOST"))
	{
		strcpy(g_strDestHost,myini["SERVER.DEST_HOST"].strData.c_str());
		logprintf(DEBUG_INFO, "SERVER.DEST_HOST = %s\n", g_strDestHost);
	}
	if (myini.ExistName("SERVER.DEST_REALM"))
	{
		strcpy(g_strDestRealm,myini["SERVER.DEST_REALM"].strData.c_str());
		logprintf(DEBUG_INFO, "SERVER.DEST_REALM = %s\n", g_strDestRealm);
	}
	if (myini.ExistName("SERVER.HOST_IP"))
	{
		strcpy(g_strHostIP,myini["SERVER.HOST_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "SERVER.HOST_IP = %s\n", g_strHostIP);
	}
#ifdef SCP_MODE
	logprintf(DEBUG_INFO, ".................................... SCP ..........................................\n");
#endif
	if (myini.ExistName("SCP.HOST"))
	{
		strcpy(g_strHost,myini["SCP.HOST"].strData.c_str());
		logprintf(DEBUG_INFO, "SCP.HOST= %s\n", g_strHost);
	}
	if (myini.ExistName("SCP.ENDPOINT"))
	{
		strcpy(g_strEndPoint,myini["SCP.ENDPOINT"].strData.c_str());
		logprintf(DEBUG_INFO, "SCP.ENDPOINT= %s\n", g_strEndPoint);
	}
	if (myini.ExistName("SCP.SCP_IP"))
	{
		strcpy(g_strSCPIP,myini["SCP.SCP_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "SCP.SCP_IP= %s\n", g_strSCPIP);
	}
	if (myini.ExistName("SCP.SCP_PORT"))
	{
		g_nSCPPort = myini["SCP.SCP_PORT"].toint();
		logprintf(DEBUG_INFO, "SCP.SCP_PORT = %d\n", g_nSCPPort);
	}
	if (myini.ExistName("SCP.SCP_TIMEOUT"))
	{
		g_nSCP_Timeout = myini["SCP.SCP_TIMEOUT"].toint();
		logprintf(DEBUG_INFO, "SCP.SCP_TIMEOUT = %d\n", g_nSCP_Timeout);
	}
	logprintf(DEBUG_INFO, ".................................... PRESENCE .....................................\n");
	if (myini.ExistName("PRESENCE.SERVER_IP"))
	{
                strcpy(g_strPS_IP,myini["PRESENCE.SERVER_IP"].strData.c_str());
                logprintf(DEBUG_INFO, "PRESENCE.SERVER_IP= %s\n", g_strPS_IP);
	}
	if (myini.ExistName("PRESENCE.SERVER_PORT"))
	{
		g_nPS_Port = myini["PRESENCE.SERVER_PORT"].toint();
		logprintf(DEBUG_INFO, "PRESENCE.SERVER_PORT = %d\n", g_nPS_Port);
	}
#ifdef RADIUS_MODE
	logprintf(DEBUG_INFO, ".................................... RADIUS .......................................\n");
#endif
	if (myini.ExistName("RADIUS.SERVER_IP"))
	{
                strcpy(g_strRadius_IP,myini["RADIUS.SERVER_IP"].strData.c_str());
                logprintf(DEBUG_INFO, "RADIUS.SERVER_IP= %s\n", g_strRadius_IP);
	}
	if (myini.ExistName("RADIUS.SERVER_PORT"))
	{
		g_nRadius_Port = myini["RADIUS.SERVER_PORT"].toint();
		logprintf(DEBUG_INFO, "RADIUS.SERVER_PORT = %d\n", g_nRadius_Port);
	}
#ifdef VN_MODE
	logprintf(DEBUG_INFO, ".................................... VNDB .........................................\n");
#endif
	if (myini.ExistName("VNDB.SERVER_IP"))
	{
		strcpy(g_strVN_IP,myini["VNDB.SERVER_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "VNDB.SERVER_IP= %s\n", g_strVN_IP);
	}
	if (myini.ExistName("VNDB.SERVER_PORT"))
	{
		g_nVN_Port = myini["VNDB.SERVER_PORT"].toint();
		logprintf(DEBUG_INFO, "VNDB.SERVER_PORT = %d\n", g_nVN_Port);
	}
	if (myini.ExistName("VNDB.ASID"))
	{
		g_nVN_ASID = myini["VNDB.ASID"].toint();
		logprintf(DEBUG_INFO, "VNDB.ASID= %d\n", g_nVN_ASID);
	}
	if (myini.ExistName("VNDB.USERID"))
	{
		strcpy(g_strVN_User,myini["VNDB.USERID"].strData.c_str());
		logprintf(DEBUG_INFO, "VNDB.USREID= %s\n", g_strVN_User);
	}
	if (myini.ExistName("VNDB.PASSWD"))
	{
		strcpy(g_strVN_Passwd,myini["VNDB.PASSWD"].strData.c_str());
		logprintf(DEBUG_INFO, "VNDB.PASSWD= %s\n", g_strVN_Passwd);
	}
	if (myini.ExistName("VNDB.ALIVE_TIMER"))
	{
		g_nVN_AliveTimer = myini["VNDB.ALIVE_TIMER"].toint();
		logprintf(DEBUG_INFO, "VNDB.ALIVE_TIMER = %d\n", g_nVN_AliveTimer);
	}
	if (myini.ExistName("VNDB.ALIVE_LIMIT"))
	{
		g_nVN_AliveLimit = myini["VNDB.ALIVE_LIMIT"].toint();
		logprintf(DEBUG_INFO, "VNDB.ALIVE_LIMIT = %d\n", g_nVN_AliveLimit);
	}
	if (myini.ExistName("VNDB.CONNECT_TIMER"))
	{
		g_nVN_ConnectTimer = myini["VNDB.CONNECT_TIMER"].toint();
		logprintf(DEBUG_INFO, "VNDB.CONNECT_TIMER = %d\n", g_nVN_ConnectTimer);
	}
#ifdef RN_MODE
	logprintf(DEBUG_INFO, "..................................... RNSP ........................................\n");
#endif
	sprintf(g_strRN_IP, "0.0.0.0");
	if (myini.ExistName("RNSP.SERVER_IP"))
	{
		strcpy(g_strRN_IP,myini["RNSP.SERVER_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "RNSP.SERVER_IP= %s\n", g_strRN_IP);
	}
	if (myini.ExistName("RNSP.SERVER_PORT"))
	{
		g_nRN_Port = myini["RNSP.SERVER_PORT"].toint();
		logprintf(DEBUG_INFO, "RNSP.SERVER_PORT = %d\n", g_nRN_Port);
	}
	if (myini.ExistName("RNSP.USERID"))
	{
		strcpy(g_strRN_User,myini["RNSP.USERID"].strData.c_str());
		logprintf(DEBUG_INFO, "RNSP.USREID= %s\n", g_strRN_User);
	}
	if (myini.ExistName("RNSP.PASSWD"))
	{
		strcpy(g_strRN_Passwd,myini["RNSP.PASSWD"].strData.c_str());
		logprintf(DEBUG_INFO, "RNSP.PASSWD= %s\n", g_strRN_Passwd);
	}
	if (myini.ExistName("RNSP.SID"))
	{
		g_nRN_SID = myini["RNSP.SID"].toint();
		logprintf(DEBUG_INFO, "RNSP.SID = %d\n", g_nRN_SID);
	}
	if (myini.ExistName("RNSP.ALIVE_TIMER"))
	{
		g_nRN_AliveTimer = myini["RNSP.ALIVE_TIMER"].toint();
		logprintf(DEBUG_INFO, "RNSP.ALIVE_TIMER = %d\n", g_nRN_AliveTimer);
	}
	if (myini.ExistName("RNSP.ALIVE_LIMIT"))
	{
		g_nRN_AliveLimit = myini["RNSP.ALIVE_LIMIT"].toint();
		logprintf(DEBUG_INFO, "RNSP.ALIVE_LIMIT = %d\n", g_nRN_AliveLimit);
	}
	if (myini.ExistName("RNSP.CONNECT_TIMER"))
	{
		g_nRN_ConnectTimer = myini["RNSP.CONNECT_TIMER"].toint();
		logprintf(DEBUG_INFO, "RNSP.CONNECT_TIMER = %d\n", g_nRN_ConnectTimer);
	}
	if (myini.ExistName("RNSP.RESPONSE_TIMER1"))
	{
		g_nRN_ResTimer1 = myini["RNSP.RESPONSE_TIMER1"].toint();
		logprintf(DEBUG_INFO, "RNSP.RESPONSE_TIMER1 = %d\n", g_nRN_ResTimer1);
	}
	if (myini.ExistName("RNSP.RESPONSE_TIMER2"))
	{
		g_nRN_ResTimer2 = myini["RNSP.RESPONSE_TIMER2"].toint();
		logprintf(DEBUG_INFO, "RNSP.RESPONSE_TIMER2 = %d\n", g_nRN_ResTimer2);
	}
#ifdef CONF_MODE
	logprintf(DEBUG_INFO, ".................................... CONF .........................................\n");
#endif
	if (myini.ExistName("CONF.HOST"))
	{
		strcpy(g_strConfHost,myini["CONF.HOST"].strData.c_str());
		logprintf(DEBUG_INFO, "CONF.HOST= %s\n", g_strConfHost);
	}
	if (myini.ExistName("CONF.ENDPOINT"))
	{
		strcpy(g_strConfEndPoint,myini["CONF.ENDPOINT"].strData.c_str());
		logprintf(DEBUG_INFO, "CONF.ENDPOINT= %s\n", g_strConfEndPoint);
	}
	if (myini.ExistName("CONF.CONF_IP"))
	{
		strcpy(g_strConfIP,myini["CONF.CONF_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "CONF.CONF_IP= %s\n", g_strConfIP);
	}
	if (myini.ExistName("CONF.CONF_PORT"))
	{
		g_nConfPort = myini["CONF.CONF_PORT"].toint();
		logprintf(DEBUG_INFO, "CONF.CONF_PORT = %d\n", g_nConfPort);
	}
	if (myini.ExistName("CONF.CONF_TIMEOUT"))
	{
		g_nConf_Timeout = myini["CONF.CONF_TIMEOUT"].toint();
		logprintf(DEBUG_INFO, "CONF.CONF_TIMEOUT = %d\n", g_nConf_Timeout);
	}
#ifdef MM7_MODE
	logprintf(DEBUG_INFO, "...................................... MMS ........................................\n");
#endif
	if (myini.ExistName("MMS.VASPID"))
	{
		strcpy(g_strMM7VASPID,myini["MMS.VASPID"].strData.c_str());
		logprintf(DEBUG_INFO, "MMS.VASPID= %s\n", g_strMM7VASPID);
	}
	if (myini.ExistName("MMS.VASID"))
	{
		strcpy(g_strMM7VASID,myini["MMS.VASID"].strData.c_str());
		logprintf(DEBUG_INFO, "MMS.VASID= %s\n", g_strMM7VASID);
	}
	if (myini.ExistName("MMS.HOST"))
	{
		strcpy(g_strMM7Host,myini["MMS.HOST"].strData.c_str());
		logprintf(DEBUG_INFO, "MMS.HOST= %s\n", g_strMM7Host);
	}
	if (myini.ExistName("MMS.ENDPOINT"))
	{
		strcpy(g_strMM7EndPoint,myini["MMS.ENDPOINT"].strData.c_str());
		logprintf(DEBUG_INFO, "MMS.ENDPOINT= %s\n", g_strMM7EndPoint);
	}
	if (myini.ExistName("MMS.MM7_IP"))
	{
		strcpy(g_strMM7IP,myini["MMS.MM7_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "MMS.MM7_IP= %s\n", g_strMM7IP);
	}
	if (myini.ExistName("MMS.MM7_PORT"))
	{
		g_nMM7Port = myini["MMS.MM7_PORT"].toint();
		logprintf(DEBUG_INFO, "MMS.MM7_PORT = %d\n", g_nMM7Port);
	}
	if (myini.ExistName("MMS.MM7_TIMEOUT"))
	{
		g_nMM7_Timeout = myini["MMS.MM7_TIMEOUT"].toint();
		logprintf(DEBUG_INFO, "MMS.MM7_TIMEOUT = %d\n", g_nMM7_Timeout);
	}
#ifdef SM_MODE
	logprintf(DEBUG_INFO, "...................................... SMS ........................................\n");
#endif
	if (myini.ExistName("SMS.USE"))
	{
		g_bUseISMC = myini["SMS.USE"].tobool();
		logprintf(DEBUG_INFO, "SMS.USE = %s\n", myini["SMS.USE"].strData.c_str());
	}
	if (myini.ExistName("SMS.TID"))
	{
		strcpy(g_strSM_TID,myini["SMS.TID"].strData.c_str());
		logprintf(DEBUG_INFO, "SMS.TID= %s\n", g_strSM_TID);
	}
	if (myini.ExistName("SMS.IP1"))
	{
		strcpy(g_strSM_IP1,myini["SMS.IP1"].strData.c_str());
		logprintf(DEBUG_INFO, "SMS.IP1= %s\n", g_strSM_IP1);
	}
	if (myini.ExistName("SMS.IP2"))
	{
		strcpy(g_strSM_IP2,myini["SMS.IP2"].strData.c_str());
		logprintf(DEBUG_INFO, "SMS.IP2= %s\n", g_strSM_IP2);
	}
	if (myini.ExistName("SMS.PORT"))
	{
		g_nSM_Port = myini["SMS.PORT"].toint();
		logprintf(DEBUG_INFO, "SMS.PORT = %d\n", g_nSM_Port);
	}
	if (myini.ExistName("SMS.ID1"))
	{
		strcpy(g_strSM_User,myini["SMS.ID1"].strData.c_str());
		logprintf(DEBUG_INFO, "SMS.ID1= %s\n", g_strSM_User);
	}
	if (myini.ExistName("SMS.PWD1"))
	{
		strcpy(g_strSM_Passwd,myini["SMS.PWD1"].strData.c_str());
		logprintf(DEBUG_INFO, "SMS.PWD1= %s\n", g_strSM_Passwd);
	}
	if (myini.ExistName("SMS.ID2"))
	{
		strcpy(g_strSM_User2,myini["SMS.ID2"].strData.c_str());
		logprintf(DEBUG_INFO, "SMS.ID2= %s\n", g_strSM_User2);
	}
	if (myini.ExistName("SMS.PWD2"))
	{
		strcpy(g_strSM_Passwd2,myini["SMS.PWD2"].strData.c_str());
		logprintf(DEBUG_INFO, "SMS.PWD2= %s\n", g_strSM_Passwd2);
	}
	if (myini.ExistName("SMS.SELECT_TIME"))
	{
		g_nSM_SelectTime = myini["SMS.SELECT_TIME"].toint();
		logprintf(DEBUG_INFO, "SMS.SELECT_TIME = %d\n", g_nSM_SelectTime);
	}
	if (myini.ExistName("SMS.ALIVE_TIMER"))
	{
		g_nSM_AliveTimer = myini["SMS.ALIVE_TIMER"].toint();
		logprintf(DEBUG_INFO, "SMS.ALIVE_TIMER = %d\n", g_nSM_AliveTimer);
	}
	if (myini.ExistName("SMS.ALIVE_LIMIT"))
	{
		g_nSM_AliveLimit = myini["SMS.ALIVE_LIMIT"].toint();
		logprintf(DEBUG_INFO, "SMS.ALIVE_LIMIT = %d\n", g_nSM_AliveLimit);
	}
	if (myini.ExistName("SMS.CONNECT_TIMER"))
	{
		g_nSM_ConnectTimer = myini["SMS.CONNECT_TIMER"].toint();
		logprintf(DEBUG_INFO, "SMS.CONNECT_TIMER = %d\n", g_nSM_ConnectTimer);
	}
	if (myini.ExistName("SMS.RESPONSE_TIMER1"))
	{
		g_nSM_ResTimer1 = myini["SMS.RESPONSE_TIMER1"].toint();
		logprintf(DEBUG_INFO, "SMS.RESPONSE_TIMER1 = %d\n", g_nSM_ResTimer1);
	}
	if (myini.ExistName("SMS.RESPONSE_TIMER2"))
	{
		g_nSM_ResTimer2 = myini["SMS.RESPONSE_TIMER2"].toint();
		logprintf(DEBUG_INFO, "SMS.RESPONSE_TIMER2 = %d\n", g_nSM_ResTimer2);
	}
#ifdef ENUM_MODE
	logprintf(DEBUG_INFO, ".................................... ENUM .........................................\n");
#endif
	if (myini.ExistName("ENUM.LOCAL_IP"))
	{
		strcpy(g_strENUM_LOCAL_IP,myini["ENUM.LOCAL_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "ENUM.LOCAL_IP= %s\n", g_strENUM_LOCAL_IP);
	}
	if (myini.ExistName("ENUM.LOCAL_PORT"))
	{
		g_nENUM_LOCAL_PORT = myini["ENUM.LOCAL_PORT"].toint();
		logprintf(DEBUG_INFO, "ENUM.LOCAL_PORT = %d\n", g_nENUM_LOCAL_PORT);
	}
	if (myini.ExistName("ENUM.REMOTE_IP"))
	{
		strcpy(g_strENUM_REMOTE_IP,myini["ENUM.REMOTE_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "ENUM.REMOTE_IP= %s\n", g_strENUM_REMOTE_IP);
	}
	if (myini.ExistName("ENUM.REMOTE_PORT"))
	{
		g_nENUM_REMOTE_PORT = myini["ENUM.REMOTE_PORT"].toint();
		logprintf(DEBUG_INFO, "ENUM.REMOTE_PORT = %d\n", g_nENUM_REMOTE_PORT);
	}
	if (myini.ExistName("ENUM.MAX_CONN"))
	{
		g_nMAX_CONN = myini["ENUM.MAX_CONN"].toint();
		logprintf(DEBUG_INFO, "ENUM.MAX_CONN = %d\n", g_nMAX_CONN);
	}
	if (myini.ExistName("ENUM.MAX_TRANSC"))
	{
		g_nMAX_TRANSC = myini["ENUM.MAX_TRANSC"].toint();
		logprintf(DEBUG_INFO, "ENUM.MAX_TRANSC = %d\n", g_nMAX_TRANSC);
	}
#ifdef HDH_MODE
	logprintf(DEBUG_INFO, ".................................... HDH ..........................................\n");
#endif
	if (myini.ExistName("HDH.HOST"))
	{
		strcpy(g_strHDHHost,myini["HDH.HOST"].strData.c_str());
		logprintf(DEBUG_INFO, "HDH.HOST= %s\n", g_strHDHHost);
	}
	if (myini.ExistName("HDH.ENDPOINT"))
	{
		strcpy(g_strHDHEndPoint,myini["HDH.ENDPOINT"].strData.c_str());
		logprintf(DEBUG_INFO, "HDH.ENDPOINT= %s\n", g_strHDHEndPoint);
	}
	if (myini.ExistName("HDH.HDH_IP"))
	{
		strcpy(g_strHDHIP,myini["HDH.HDH_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "HDH.HDH_IP= %s\n", g_strHDHIP);
	}
	if (myini.ExistName("HDH.HDH_PORT"))
	{
		g_nHDHPort = myini["HDH.HDH_PORT"].toint();
		logprintf(DEBUG_INFO, "HDH.HDH_PORT = %d\n", g_nHDHPort);
	}
	if (myini.ExistName("HDH.HDH_TIMEOUT"))
	{
		g_nHDH_Timeout = myini["HDH.HDH_TIMEOUT"].toint();
		logprintf(DEBUG_INFO, "HDH.HDH_TIMEOUT = %d\n", g_nHDH_Timeout);
	}
#ifdef MMRI_MODE
	logprintf(DEBUG_INFO, ".................................... MMRI ..........................................\n");
#endif
	if (myini.ExistName("MMRI.HOST"))
	{
		strcpy(g_strMMRIHost,myini["MMRI.HOST"].strData.c_str());
		logprintf(DEBUG_INFO, "MMRI.HOST= %s\n", g_strMMRIHost);
	}
	if (myini.ExistName("MMRI.WHOST"))
        {
                strcpy(g_strMMRIWHost,myini["MMRI.WHOST"].strData.c_str());
                logprintf(DEBUG_INFO, "MMRI.WHOST= %s\n", g_strMMRIWHost);
        }
	if (myini.ExistName("MMRI.ENDPOINT"))
	{
		strcpy(g_strMMRIEndPoint,myini["MMRI.ENDPOINT"].strData.c_str());
		logprintf(DEBUG_INFO, "MMRI.ENDPOINT= %s\n", g_strMMRIEndPoint);
	}
	if (myini.ExistName("MMRI.WENDPOINT"))
	{
		strcpy(g_strMMRIWEndPoint,myini["MMRI.WENDPOINT"].strData.c_str());
		logprintf(DEBUG_INFO, "MMRI.WENDPOINT= %s\n", g_strMMRIWEndPoint);
	}
	if (myini.ExistName("MMRI.MMRI_IP"))
	{
		strcpy(g_strMMRIIP,myini["MMRI.MMRI_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "MMRI.MMRI_IP= %s\n", g_strMMRIIP);
	}
	if (myini.ExistName("MMRI.MMRI_PORT"))
	{
		g_nMMRIPort = myini["MMRI.MMRI_PORT"].toint();
		logprintf(DEBUG_INFO, "MMRI.MMRI_PORT = %d\n", g_nMMRIPort);
	}
	if (myini.ExistName("MMRI.MMRI_TIMEOUT"))
	{
		g_nMMRI_Timeout = myini["MMRI.MMRI_TIMEOUT"].toint();
		logprintf(DEBUG_INFO, "MMRI.MMRI_TIMEOUT = %d\n", g_nMMRI_Timeout);
	}
	if (myini.ExistName("MMRI.WMMRI_IP"))
        {
                strcpy(g_strWMMRIIP,myini["MMRI.WMMRI_IP"].strData.c_str());
                logprintf(DEBUG_INFO, "MMRI.WMMRI_IP= %s\n", g_strWMMRIIP);
        }
	if (myini.ExistName("MMRI.WMMRI_PORT"))
        {
                g_nWMMRIPort = myini["MMRI.WMMRI_PORT"].toint();
                logprintf(DEBUG_INFO, "MMRI.WMMRI_PORT = %d\n", g_nWMMRIPort);
        }

#ifdef WL_MODE
	logprintf(DEBUG_INFO, "..................................... WLGW ........................................\n");
#endif
	sprintf(g_strWLGW_IP, "0.0.0.0");
	if (myini.ExistName("WLGW.SERVER_IP"))
	{
		strcpy(g_strWLGW_IP,myini["WLGW.SERVER_IP"].strData.c_str());
		logprintf(DEBUG_INFO, "WLGW.SERVER_IP= %s\n", g_strWLGW_IP);
	}
	if (myini.ExistName("WLGW.SERVER_PORT"))
	{
		g_nWLGW_Port = myini["WLGW.SERVER_PORT"].toint();
		logprintf(DEBUG_INFO, "WLGW.SERVER_PORT = %d\n", g_nWLGW_Port);
	}
	if (myini.ExistName("WLGW.USERID"))
	{
		strcpy(g_strWLGW_User,myini["WLGW.USERID"].strData.c_str());
		logprintf(DEBUG_INFO, "WLGW.USREID= %s\n", g_strWLGW_User);
	}
	if (myini.ExistName("WLGW.PASSWD"))
	{
		strcpy(g_strWLGW_Passwd,myini["WLGW.PASSWD"].strData.c_str());
		logprintf(DEBUG_INFO, "WLGW.PASSWD= %s\n", g_strWLGW_Passwd);
	}
	if (myini.ExistName("WLGW.ALIVE_TIMER"))
	{
		g_nWLGW_AliveTimer = myini["WLGW.ALIVE_TIMER"].toint();
		logprintf(DEBUG_INFO, "WLGW.ALIVE_TIMER = %d\n", g_nWLGW_AliveTimer);
	}
	if (myini.ExistName("WLGW.ALIVE_LIMIT"))
	{
		g_nWLGW_AliveLimit = myini["WLGW.ALIVE_LIMIT"].toint();
		logprintf(DEBUG_INFO, "WLGW.ALIVE_LIMIT = %d\n", g_nWLGW_AliveLimit);
	}
	if (myini.ExistName("WLGW.CONNECT_TIMER"))
	{
		g_nWLGW_ConnectTimer = myini["WLGW.CONNECT_TIMER"].toint();
		logprintf(DEBUG_INFO, "WLGW.CONNECT_TIMER = %d\n", g_nWLGW_ConnectTimer);
	}
	if (myini.ExistName("WLGW.RESPONSE_TIMER1"))
	{
		g_nWLGW_ResTimer1 = myini["WLGW.RESPONSE_TIMER1"].toint();
		logprintf(DEBUG_INFO, "WLGW.RESPONSE_TIMER1 = %d\n", g_nWLGW_ResTimer1);
	}
	if (myini.ExistName("WLGW.RESPONSE_TIMER2"))
	{
		g_nWLGW_ResTimer2 = myini["WLGW.RESPONSE_TIMER2"].toint();
		logprintf(DEBUG_INFO, "WLGW.RESPONSE_TIMER2 = %d\n", g_nWLGW_ResTimer2);
	}
#ifdef RG_MODE
        logprintf(DEBUG_INFO, "..................................... RG ........................................\n");
	if (myini.ExistName("RG.SERVER_IP"))
        {
                strcpy(g_strRG_IP, myini["RG.SERVER_IP"].strData.c_str());
                logprintf(DEBUG_INFO, "RG.SERVER_IP= %s\n", g_strRG_IP);
        }
	if (myini.ExistName("RG.SERVER_IP2"))
        {
                strcpy(g_strRG_IP2, myini["RG.SERVER_IP2"].strData.c_str());
                logprintf(DEBUG_INFO, "RG.SERVER_IP2= %s\n", g_strRG_IP2);
        }
        if (myini.ExistName("RG.SERVER_PORT"))
        {
                g_nRG_Port = myini["RG.SERVER_PORT"].toint();
                logprintf(DEBUG_INFO, "RG.SERVER_PORT = %d\n", g_nRG_Port);
        }
	if (myini.ExistName("RG.SERVER_PORT2"))
        {
                g_nRG_Port2 = myini["RG.SERVER_PORT2"].toint();
                logprintf(DEBUG_INFO, "RG.SERVER_PORT = %d\n", g_nRG_Port2);
        }
	if (myini.ExistName("RG.ALIVE_TIMER"))
        {
                g_nRG_AliveTimer = myini["RG.ALIVE_TIMER"].toint();
                logprintf(DEBUG_INFO, "RG.ALIVE_TIMER = %d\n", g_nRG_AliveTimer);
        }
        if (myini.ExistName("RG.ALIVE_LIMIT"))
        {
                g_nRG_AliveLimit = myini["RG.ALIVE_LIMIT"].toint();
                logprintf(DEBUG_INFO, "RG.ALIVE_LIMIT = %d\n", g_nRG_AliveLimit);
        }
        if (myini.ExistName("RG.CONNECT_TIMER"))
        {
                g_nRG_ConnectTimer = myini["RG.CONNECT_TIMER"].toint();
                logprintf(DEBUG_INFO, "RG.CONNECT_TIMER = %d\n", g_nRG_ConnectTimer);
        }
        if (myini.ExistName("RG.RESPONSE_TIMER1"))
        {
                g_nRG_ResTimer1 = myini["RG.RESPONSE_TIMER1"].toint();
                logprintf(DEBUG_INFO, "RG.RESPONSE_TIMER1 = %d\n", g_nRG_ResTimer1);
        }
        if (myini.ExistName("RG.RESPONSE_TIMER2"))
        {
                g_nRG_ResTimer2 = myini["RG.RESPONSE_TIMER2"].toint();
                logprintf(DEBUG_INFO, "RG.RESPONSE_TIMER2 = %d\n", g_nRG_ResTimer2);
        }
#endif
#ifdef LS_MODE
	logprintf(DEBUG_INFO, ".................................. MTRG(CILOC) ........................................\n");
	if (myini.ExistName("CILOC.HOST"))
	{
		memset(g_strLSHost, 0x00, sizeof(g_strLSHost));
		strcpy(g_strLSHost, myini["CILOC.HOST"].strData.c_str());
		logprintf(DEBUG_INFO, "CILOC.HOST = %s\n", g_strLSHost);
	}
	if (myini.ExistName("CILOC.IP"))
	{
		memset(g_strLSIP, 0x00, sizeof(g_strLSIP));
		strcpy(g_strLSIP, myini["CILOC.IP"].strData.c_str());
		logprintf(DEBUG_INFO, "CILOC.IP = %s\n", g_strLSIP);
	}
	if (myini.ExistName("CILOC.PORT"))
	{
		g_nLSPort = myini["CILOC.PORT"].toint();
		logprintf(DEBUG_INFO, "CILOC.PORT = %s\n", myini["CILOC.PORT"].strData.c_str());
	}
	if (myini.ExistName("CILOC.ENDPOINT"))
	{
		memset(g_strLSendPoint, 0x00, sizeof(g_strLSendPoint));
		strcpy(g_strLSendPoint, myini["CILOC.ENDPOINT"].strData.c_str());
		logprintf(DEBUG_INFO, "CILOC.ENDPOINT = %s\n", g_strLSendPoint);
	}
	if (myini.ExistName("CILOC.TIMEOUT"))
	{
		g_nLS_Timeout =  myini["CILOC.TIMEOUT"].toint();
		logprintf(DEBUG_INFO, "CILOC.TIMEOUT = %s\n", myini["CILOC.TIMEOUT"].strData.c_str());
	}
#endif
#ifdef IPHONE_MODE
	logprintf(DEBUG_INFO, "..................................... IPHONE ........................................\n");
	if (myini.ExistName("IPHONE.HOST"))
        {
                strcpy(g_strIPHONEHost, myini["IPHONE.HOST"].strData.c_str());
                logprintf(DEBUG_INFO, "IPHONE.HOST = %s\n", g_strIPHONEHost);
        }
        if (myini.ExistName("IPHONE.IP"))
        {
                strcpy(g_strIPHONEip, myini["IPHONE.IP"].strData.c_str());
                logprintf(DEBUG_INFO, "IPHONE.IP = %s\n", g_strIPHONEip);
        }
        if (myini.ExistName("IPHONE.PORT"))
	{
		g_nIPHONEPort = myini["IPHONE.PORT"].toint();
		logprintf(DEBUG_INFO, "IPHONE.PORT = %d\n", g_nIPHONEPort);
	}
	if (myini.ExistName("IPHONE.ASID"))
	{
		strcpy(g_strasId, myini["IPHONE.ASID"].strData.c_str());
		logprintf(DEBUG_INFO, "IPHONE.ASID = %s\n", g_strasId);
	}
#endif

#ifdef AVMS_MODE
	logprintf(DEBUG_INFO, "..................................... AVMS ........................................\n");
	if (myini.ExistName("AVMS.DBCONNSTR"))
	{
		strcpy(g_avmsConnStr, myini["AVMS.DBCONNSTR"].strData.c_str());
		logprintf(DEBUG_INFO, "AVMS.DBCONNSTR = %s\n", g_avmsConnStr);
	}
#endif

#ifdef KTCARD_MODE
	logprintf(DEBUG_INFO, ".................................. KTCARD ........................................\n");
	if (myini.ExistName("KTCARD.CDR_INTERVAL"))
	{
		g_nCDR_Interval = myini["KTCARD.CDR_INTERVAL"].toint();
		logprintf(DEBUG_INFO, "KTCARD.CDR_INTERVAL = %d\n", g_nCDR_Interval);
	}
#endif

	logprintf(DEBUG_INFO, ".................................. SERVICE ........................................\n");
	if (myini.ExistName("SERVICE.SMS"))
	{
		strcpy(g_strSMS,myini["SERVICE.SMS"].strData.c_str());
		logprintf(DEBUG_INFO, "SERVICE.SMS= %s\n", g_strSMS);
	}
	if (myini.ExistName("SERVICE.CLICKCALL"))
	{
		strcpy(g_strClickCall,myini["SERVICE.CLICKCALL"].strData.c_str());
		logprintf(DEBUG_INFO, "SERVICE.CLICKCALL= %s\n", g_strClickCall);
	}
	if (myini.ExistName("SERVICE.CLICKSVC"))
	{
		strcpy(g_strClickSvc,myini["SERVICE.CLICKSVC"].strData.c_str());
	}
	else
		strcpy(g_strClickSvc,"V_MCTS");
	logprintf(DEBUG_INFO, "SERVICE.CLICKSVC= %s\n", g_strClickSvc);

#ifdef VGW_MODE 
    logprintf(DEBUG_INFO, ".................................... VDISPD(VGW) .........................................\n");
    if (myini.ExistName("VDISPD.SERVER_IP"))
    {               
        strcpy(g_strVGW_IP,myini["VDISPD.SERVER_IP"].strData.c_str());
        logprintf(DEBUG_INFO, "VDISPD.SERVER_IP= %s\n", g_strVGW_IP);
    }           
    if (myini.ExistName("VDISPD.SERVER_PORT"))
    {               
        g_nVGW_Port = myini["VDISPD.SERVER_PORT"].toint();
        logprintf(DEBUG_INFO, "VDISPD.SERVER_PORT = %d\n", g_nVGW_Port);
    }
#endif

#ifdef	PINT_MODE
    logprintf(DEBUG_INFO, ".................................... PlugInD .........................................\n");

	g_nPlugInType = 0;
	if (myini.ExistName("PINT.PLUGIND_TYPE"))
	{
		g_nPlugInType = myini["PINT.PLUGIND_TYPE"].toint();
		switch(g_nPlugInType)
		{
		case 1899:
		case 1577:
		case 1588:
			logprintf(DEBUG_INFO, "PINT.PLUGIND_TYPE= %d\n", g_nPlugInType);
			break;
		default:
			logprintf(DEBUG_ERROR, "PINT.PLUGIND_TYPE= %d, Unknown Service Type\n", g_nPlugInType);
			g_nPlugInType = 0;
			break;
		}
	}
	else
		logprintf(DEBUG_ERROR, "PINT.PLUGIND_TYPE= %d, Inactive PlugInd-Service\n", g_nPlugInType);


    if (myini.ExistName("PINT.PLUGIND_IP"))
    {               
        strcpy(g_szPlugInDIP, myini["PINT.PLUGIND_IP"].strData.c_str());
        logprintf(DEBUG_INFO, "PINT.PLUGIND_IP= %s\n", g_szPlugInDIP);
    }           
    if (myini.ExistName("PINT.PLUGIND_PORT"))
    {               
        strcpy(g_szPlugInDPort, myini["PINT.PLUGIND_PORT"].strData.c_str());
        logprintf(DEBUG_INFO, "PINT.PLUGIND_PORT= %s\n", g_szPlugInDPort);
    }           
    if (myini.ExistName("PINT.AS_NAME"))
    {               
        strcpy(g_szPlugInDASName, myini["PINT.AS_NAME"].strData.c_str());
        logprintf(DEBUG_INFO, "PINT.AS_NAME= %s\n", g_szPlugInDASName);
    }           
	if (myini.ExistName("PINT.AS_ID"))
	{
		g_nPlugInDASID = myini["PINT.AS_ID"].toint();
		logprintf(DEBUG_INFO, "PINT.AS_ID= %d\n", g_nPlugInDASID);
	}

	g_nPlugInd_AliveTimer = 5;	// Default
	if (myini.ExistName("PINT.ALIVE_TIMER"))
	{
		g_nPlugInd_AliveTimer = myini["PINT.ALIVE_TIMER"].toint();
		logprintf(DEBUG_INFO, "PINT.ALIVE_TIMER= %d\n", g_nPlugInd_AliveTimer);
	}
	
	g_nPlugInd_AliveLimit = 0;	// Default
	if (myini.ExistName("PINT.ALIVE_LIMIT"))
	{
		g_nPlugInd_AliveLimit = myini["PINT.ALIVE_LIMIT"].toint();
		logprintf(DEBUG_INFO, "PINT.ALIVE_LIMIT= %d\n", g_nPlugInd_AliveLimit);
	}	
	
	g_nPlugInd_LBS_Gap = 0;
	if (myini.ExistName("PINT.LBS_MSG_GAP"))
	{
		g_nPlugInd_LBS_Gap = myini["PINT.LBS_MSG_GAP"].toint();
		logprintf(DEBUG_INFO, "PINT.LBS_MSG_GAP= %d\n", g_nPlugInd_LBS_Gap);
	}	
	
#endif

#ifdef	ACC_MODE
    logprintf(DEBUG_INFO, ".................................... ACC Call Log .........................................\n");

	memset(g_szAccLogPath, 0, sizeof(g_szAccLogPath));
    if (myini.ExistName("ACC_CALLLOG.SAVE_PATH"))
    {               
        strcpy(g_szAccLogPath, myini["ACC_CALLLOG.SAVE_PATH"].strData.c_str());
        logprintf(DEBUG_INFO, "ACC_CALLLOG.SAVE_PATH= %s\n", g_szAccLogPath);
    }       
    memset(g_szAccUploadPath, 0, sizeof(g_szAccUploadPath));
    if (myini.ExistName("ACC_CALLLOG.UPLOAD_PATH"))
    {
        strcpy(g_szAccUploadPath, myini["ACC_CALLLOG.UPLOAD_PATH"].strData.c_str());
        logprintf(DEBUG_INFO, "ACC_CALLLOG.UPLOAD_PATH= %s\n", g_szAccUploadPath);
    }    
#endif

//20150820 MIN
#ifdef CGT_MODE
	logprintf(DEBUG_INFO, ".................................... CGT Call Log .........................................\n");

	memset(g_szCgtLogPath, 0, sizeof(g_szCgtLogPath));
    if (myini.ExistName("CGT_CALLLOG.SAVE_PATH"))
    {               
        strcpy(g_szCgtLogPath, myini["CGT_CALLLOG.SAVE_PATH"].strData.c_str());
        logprintf(DEBUG_INFO, "CGT_CALLLOG.SAVE_PATH= %s\n", g_szCgtLogPath);
    }    

	memset(g_szCgtUploadPath, 0,sizeof(g_szCgtUploadPath));
	if (myini.ExistName("CGT_CALLLOG.UPLOAD_PATH"))
    {          
        strcpy(g_szCgtUploadPath, myini["CGT_CALLLOG.UPLOAD_PATH"].strData.c_str());
        logprintf(DEBUG_INFO, "CGT_CALLLOG.UPLOAD_PATH= %s\n", g_szCgtUploadPath);
    }
 
#endif

//20141105 MIN
#ifdef INGW_MS_MODE
   logprintf(DEBUG_INFO, ".................................... INGW MS Interface .........................................\n");

    g_nINGW_USE = 0; // Default
    if (myini.ExistName("NEW_INGW.SESSION1_USE"))
    {
        g_nINGW_USE = myini["NEW_INGW.SESSION1_USE"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.SESSION1_USE= %d\n", g_nINGW_USE);
    }
    if (myini.ExistName("NEW_INGW.SESSION1_IP"))
    {
        strcpy(g_strINGW_IP, myini["NEW_INGW.SESSION1_IP"].strData.c_str());
        logprintf(DEBUG_INFO, "NEW_INGW.SESSION1_IP= %s\n", g_strINGW_IP);
    }
    g_nINGW2_USE = 0; // Default
    if (myini.ExistName("NEW_INGW.SESSION2_USE"))
    {
        g_nINGW2_USE = myini["NEW_INGW.SESSION2_USE"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.SESSION2_USE= %d\n", g_nINGW2_USE);
    }
	if (myini.ExistName("NEW_INGW.SESSION2_IP"))
    {
        strcpy(g_strINGW2_IP, myini["NEW_INGW.SESSION2_IP"].strData.c_str());
        logprintf(DEBUG_INFO, "NEW_INGW.SESSION2_IP= %s\n", g_strINGW2_IP);
    }
    g_nINGW_Port = 10004; // Default
    if (myini.ExistName("NEW_INGW.SESSION1_PORT"))
    {
        g_nINGW_Port = myini["NEW_INGW.SESSION1_PORT"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.SESSION1_PORT= %d\n", g_nINGW_Port);
    }
	g_nINGW2_Port = 10004; // Default
    if (myini.ExistName("NEW_INGW.SESSION2_PORT"))
    {
        g_nINGW2_Port = myini["NEW_INGW.SESSION2_PORT"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.SESSION2_PORT= %d\n", g_nINGW2_Port);
    }
    g_cINGW_AS_Id = 1; // Default
    if (myini.ExistName("NEW_INGW.AS_ID"))
    {
        g_cINGW_AS_Id = myini["NEW_INGW.AS_ID"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.AS_ID= %d\n", g_cINGW_AS_Id);
    }

    if (myini.ExistName("NEW_INGW.AS_NAME"))
    {
        strcpy(g_cINGW_AS_Name, myini["NEW_INGW.AS_NAME"].strData.c_str());
        logprintf(DEBUG_INFO, "NEW_INGW.AS_NAME= %s\n", g_cINGW_AS_Name);
    }
    g_nINGW_Alive_Timer = 5; // Default
    if (myini.ExistName("NEW_INGW.ALIVE_TIMER"))
    {
        g_nINGW_Alive_Timer = myini["NEW_INGW.ALIVE_TIMER"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.ALIVE_TIMER= %d\n", g_nINGW_Alive_Timer);
    }
    g_nINGW_Alive_Limit = 3;
    if (myini.ExistName("NEW_INGW.ALIVE_LIMIT"))
    {
        g_nINGW_Alive_Limit = myini["NEW_INGW.ALIVE_LIMIT"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.ALIVE_LIMIT= %d\n", g_nINGW_Alive_Limit);
    }
	g_nINGW_Connect_Timer = 5; // Default
    if (myini.ExistName("NEW_INGW.CONNECT_TIMER"))
    {
        g_nINGW_Connect_Timer = myini["NEW_INGW.CONNECT_TIMER"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.CONNECT_TIMER= %d\n", g_nINGW_Connect_Timer);
    }
    g_nINGW_TimeOut_Timer = 2; // Default
    if (myini.ExistName("NEW_INGW.TIMEOUT_TIMER"))
    {
        g_nINGW_TimeOut_Timer = myini["NEW_INGW.TIMEOUT_TIMER"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.TIMEOUT_TIMER= %d\n", g_nINGW_TimeOut_Timer);
    }
    g_nINGW_LBS_TimeOut_Timer = 5; // Default
    if (myini.ExistName("NEW_INGW.LBS_TIMER"))
    {
        g_nINGW_LBS_TimeOut_Timer = myini["NEW_INGW.LBS_TIMER"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.LBS_TIMER= %d\n", g_nINGW_LBS_TimeOut_Timer);
    }
	g_nINGW_LBS_GAP = 5;
    if (myini.ExistName("NEW_INGW.LBS_MSG_GAP"))
    {
        g_nINGW_LBS_GAP = myini["NEW_INGW.LBS_MSG_GAP"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.LBS_MSG_GAP= %d\n", g_nINGW_LBS_GAP);
    }
#ifdef  JSON_INGW_MODE
	g_nINGW_Threshold = 0;  // Default
    if (myini.ExistName("NEW_INGW.INGW_THRES"))
    {
        g_nINGW_Threshold = myini["NEW_INGW.INGW_THRES"].toint();
        logprintf(DEBUG_INFO, "NEW_INGW.INGW_THRES=%d\n",g_nINGW_Threshold);
    }
#endif

#endif

    //20180910 MIN: INMG ¼ö¿ë
#ifdef INMG_MODE
    logprintf(DEBUG_INFO, ".................................... INMG Interface .........................................\n");

    if (myini.ExistName("INMG.INMG_IP"))
    {
        strcpy(g_strINMG_IP, myini["INMG.INMG_IP"].strData.c_str());
        logprintf(DEBUG_INFO, "INMG.INMG_IP= %s\n", g_strINMG_IP);
    }

    g_nINMG_Port = 10004; // Default
    if (myini.ExistName("INMG.INMG_PORT"))
    {
        g_nINMG_Port = myini["INMG.INMG_PORT"].toint();
        logprintf(DEBUG_INFO, "INMG.INMG_PORT= %d\n", g_nINMG_Port);
    }
    g_cINMG_AS_Id = 1; // Default
    if (myini.ExistName("INMG.INMG_AS_ID"))
    {
        g_cINMG_AS_Id = myini["INMG.INMG_AS_ID"].toint();
        logprintf(DEBUG_INFO, "INMG.INMG_AS_ID= %d\n", g_cINMG_AS_Id);
    }

    if (myini.ExistName("INMG.INMG_AS_NAME"))
    {
        strcpy(g_cINMG_AS_Name, myini["INMG.INMG_AS_NAME"].strData.c_str());
        logprintf(DEBUG_INFO, "INMG.INMG_AS_NAME= %s\n", g_cINMG_AS_Name);
    }

    g_nINMG_Alive_Timer = 5; // Default
    g_nINMG_Connect_Timer = 5; // Default
    g_nINMG_TimeOut_Timer = 2; // Default

#endif

#ifdef CDGW_MODE
logprintf(DEBUG_INFO, ".................................... CDGW Interface .........................................\n");

    if (myini.ExistName("CDGW.IP"))
    {
        strcpy(g_strCDGW_IP, myini["CDGW.IP"].strData.c_str());
        logprintf(DEBUG_INFO, "CDGW.IP= %s\n", g_strCDGW_IP);
    }

    g_nCDGW_Port = 17000;
     if (myini.ExistName("CDGW.PORT"))
    {
        g_nCDGW_Port = myini["CDGW.PORT"].toint();
        logprintf(DEBUG_INFO, "CDGW.PORT = %d\n", g_nCDGW_Port);
    }
    if (myini.ExistName("CDGW.ALIVE_TIMER"))
    {
        g_nCDGW_Alive_Timer = myini["CDGW.ALIVE_TIMER"].toint();
        logprintf(DEBUG_INFO, "CDGW.ALIVE_TIMER = %d\n", g_nCDGW_Alive_Timer);
    }
    if (myini.ExistName("CDGW.ALIVE_LIMIT"))
    {
        g_nCDGW_Alive_Limit = myini["CDGW.ALIVE_LIMIT"].toint();
        logprintf(DEBUG_INFO, "CDGW.ALIVE_LIMIT = %d\n", g_nCDGW_Alive_Limit);
    }
    if (myini.ExistName("CDGW.TIMEOUT_TIMER"))
    {
        g_nCDGW_TimeOut_Timer = myini["CDGW.TIMEOUT_TIMER"].toint();
        logprintf(DEBUG_INFO, "CDGW.TIMEOUT_TIMER = %d\n", g_nCDGW_TimeOut_Timer);
    }
    g_scheduling_flag = 0;//default: off
    if (myini.ExistName("CDGW.SCHEDULER_FLAG"))
    {
        g_scheduling_flag = myini["CDGW.SCHEDULER_FLAG"].toint();
        logprintf(DEBUG_INFO, "CDGW.SCHEDULER_FLAG = %d\n", g_scheduling_flag);
    }
    //20220930 chul add
    g_recovery_flag = 0;//default: off
    if (myini.ExistName("CDGW.RECOVERY_FLAG"))
    {
        g_recovery_flag = myini["CDGW.RECOVERY_FLAG"].toint();
        logprintf(DEBUG_INFO, "CDGW.RECOVERY_FLAG = %d\n", g_recovery_flag);
        g_CDGWManager.InitRecoveryFlag(g_recovery_flag);
    }


    for(i = 0; i < MAX_EVENTTIME_LIST; i++){
        sprintf(lz_temp,"CDGW.EVENT_TIME_%d",i);
        if (myini.ExistName(lz_temp))
        {
            strcpy(lz_temp_value, myini[lz_temp].strData.c_str());
            logprintf(DEBUG_INFO, "%s= %s\n", lz_temp,lz_temp_value);

            memset(lz_cdgw_value,0x00,sizeof(lz_cdgw_value));
            strncpy(lz_cdgw_value,lz_temp_value,1);
            g_scheduling_type = atoi(lz_cdgw_value);

            strncpy(lz_cdgw_value,&lz_temp_value[1],2);
            g_scheduling_hour = atoi(lz_cdgw_value);

            strncpy(lz_cdgw_value,&lz_temp_value[3],2);
            g_scheduling_min = atoi(lz_cdgw_value);

			g_CDGWManager.InitSchedulingList(g_scheduling_flag,g_scheduling_type,g_scheduling_hour,g_scheduling_min);
            logprintf(DEBUG_INFO, "Type = %d, Hour = %02d, Min = %02d\n",g_scheduling_type,g_scheduling_hour,g_scheduling_min);
        }

    }
#endif

// 20130205 1541 ¿¿¿ ¿¿ ¿¿ INGW ¿¿
#ifdef	INGW_MODE
    logprintf(DEBUG_INFO, ".................................... ACC-INGW Interface .........................................\n");

    if (myini.ExistName("ACC_INGW.INGW_IP"))
    {               
        strcpy(g_szIngwIP, myini["ACC_INGW.INGW_IP"].strData.c_str());
        logprintf(DEBUG_INFO, "ACC_INGW.INGW_IP= %s\n", g_szIngwIP);
    }           
    if (myini.ExistName("ACC_INGW.INGW_PORT"))
    {               
        strcpy(g_szIngwPort, myini["ACC_INGW.INGW_PORT"].strData.c_str());
        logprintf(DEBUG_INFO, "ACC_INGW.INGW_PORT= %s\n", g_szIngwPort);
    }           
    if (myini.ExistName("ACC_INGW.CLIENT_NAME"))
    {               
        strcpy(g_szIngwClientName, myini["ACC_INGW.CLIENT_NAME"].strData.c_str());
        logprintf(DEBUG_INFO, "ACC_INGW.CLIENT_NAME= %s\n", g_szIngwClientName);
    }           
/*
	if (myini.ExistName("ACC_INGW.INGW2_IP"))
    {
        strcpy(g_szIngwIP2, myini["ACC_INGW.INGW2_IP"].strData.c_str());
        logprintf(DEBUG_INFO, "ACC_INGW.INGW2_IP= %s\n", g_szIngwIP2);
    }
    if (myini.ExistName("ACC_INGW.INGW2_PORT"))
    {
        strcpy(g_szIngwPort2, myini["ACC_INGW.INGW2_PORT"].strData.c_str());
        logprintf(DEBUG_INFO, "ACC_INGW.INGW2_PORT= %s\n", g_szIngwPort2);
    }
    if (myini.ExistName("ACC_INGW.CLIENT2_NAME"))
    {
        strcpy(g_szIngwClientName2, myini["ACC_INGW.CLIENT2_NAME"].strData.c_str());
        logprintf(DEBUG_INFO, "ACC_INGW.CLIENT2_NAME= %s\n", g_szIngwClientName2);
    }
*/
	g_nIngw_AliveTimer = 5;	// Default
	if (myini.ExistName("ACC_INGW.ALIVE_TIMER"))
	{
		g_nIngw_AliveTimer = myini["ACC_INGW.ALIVE_TIMER"].toint();
		logprintf(DEBUG_INFO, "ACC_INGW.ALIVE_TIMER= %d\n", g_nIngw_AliveTimer);
	}

	g_nIngw_AliveLimit = 0;	// Default
	if (myini.ExistName("ACC_INGW.ALIVE_LIMIT"))
	{
		g_nIngw_AliveLimit = myini["ACC_INGW.ALIVE_LIMIT"].toint();
		logprintf(DEBUG_INFO, "ACC_INGW.ALIVE_LIMIT= %d\n", g_nIngw_AliveLimit);
	}	
	
//	g_nIngw_SvcFlag = 0;	// Default
//	if (myini.ExistName("ACC_INGW.SVC_FLAG"))
//	{
//		g_nIngw_SvcFlag = myini["ACC_INGW.SVC_FLAG"].toint();
//		logprintf(DEBUG_INFO, "ACC_INGW.SVC_FLAG= %d\n", g_nIngw_SvcFlag);
//	}	
	
	g_nIngw_Threshold = 0;	// Default
	if (myini.ExistName("ACC_INGW.INGW_THRES"))
	{
		g_nIngw_Threshold = myini["ACC_INGW.INGW_THRES"].toint();
		logprintf(DEBUG_INFO, "ACC_INGW.INGW_THRES=%d\n", g_nIngw_Threshold);
	}
#endif


	myini.clear();
	logprintf(DEBUG_INFO, "***********************************************************************************\n");
}

bool CheckQueue()
{
	FILE* tempFile;
	tempFile = fopen("/home/mcpas/mqueue/dgm_temp", "w+");
	if (tempFile==NULL)
	{
		mkdir("/home/mcpas/mqueue/", 0755);
	}
	else
	{
		fclose(tempFile);
		system("rm -rf /home/mcpas/mqueue/dgm_temp");
	}
	tempFile = fopen("/home/mcpas/mqueue/dgm_queue/dgm_temp", "w+");
	if (tempFile==NULL)
	{
		mkdir("/home/mcpas/mqueue/dgm_queue/", 0755);
		return false;
	}
	fclose(tempFile);
	system("rm -rf /home/mcpas/mqueue/dgm_queue/dgm_temp");
	return true;
}

bool checkargv(int argc, char* argv[])
{
	if (argc==2&&strcmp(argv[1],"-version")==0)
	{
		printf("................... DGM Module Infomation ..................\n");
		printf("Version = %d.%d.%d\n", nVersion_Major, nVersion_Minor, nVersion_Micro);
		printf("Date    = %s\n", strUpdate_Date);
		printf("Owner   = %s\n", strUpdate_Owner);
		printf("Desc    = %s\n", strUpdate_Desc);
		printf("Build   = %s %s\n", __DATE__, __TIME__);
#ifdef HSS_MODE
		printf("........................ HSS Mode ...........................\n");
#endif
#ifdef RADIUS_MODE
		printf("...................... RADIUS Mode ..........................\n");
#endif
#ifdef VN_MODE
		printf("......................... VN Mode ...........................\n");
#endif
#ifdef RN_MODE
		printf("......................... RN Mode ...........................\n");
#endif
#ifdef WL_MODE
		printf("......................... WL Mode ...........................\n");
#endif
#ifdef RG_MODE
                printf("......................... RG Mode ...........................\n");
#endif
#ifdef SCP_MODE
		printf("......................... SCP Mode ..........................\n");
#endif
#ifdef CONF_MODE
		printf("........................ CONF Mode ..........................\n");
#endif
#ifdef MM7_MODE
		printf("......................... MM7 Mode ..........................\n");
#endif
#ifdef SM_MODE
		printf("......................... SM Mode ...........................\n");
#endif
#ifdef HDH_MODE
		printf("........................ HDH Mode ..........................\n");
#endif
#ifdef MMRI_MODE
		printf("........................ MMRI Mode ..........................\n");
#endif
#ifdef IPHONE_MODE
                printf("........................ IPHONE Mode ..........................\n");
#endif
#ifdef MCTS_MODE
		printf("....................... MCTS Mode ..........................\n");
#endif
#ifdef ENUM_MODE
		printf("........................ ENUM Mode ..........................\n");
#endif
#ifdef SRP_MODE
		printf("......................... HA Mode ...........................\n");
#else
		printf("....................... Single Mode .........................\n");
#endif
#ifdef AVMS_MODE
		printf("....................... AVMS Mode ..........................\n");
#endif
#ifdef VGW_MODE
		printf("....................... VGW Mode ..........................\n");
#endif
		return true;
	}
	return false;
}
#ifdef OAMSV5_MODE
int SEND_AlarmV2(int type, int cmd_no, int xbusId, int alarmId, int indexId, int alarmFlag, int commentCnt, const char comments[][64])
{
    ALM_MSG_V2   alarm;

    bzero(&alarm, sizeof(alarm));

    alarm.header.Len    = sizeof(alarm);
    alarm.header.MsgID  = type;    //MSG_ID_ALM/MSG_ID_FLT
    alarm.header.CmdNo  = cmd_no;
    alarm.header.From   = xbusId;
    alarm.header.Time   = (int)time(NULL);
    alarm.header.To     = MGM;
    alarm.header.Type   = MMC_TYPE_END;

    alarm.alarmId       = alarmId;
    alarm.indexId       = indexId;
    alarm.alarmFlag     = alarmFlag;
    alarm.commentCnt    = commentCnt;

    for (int i = 0; i < commentCnt && i < 8; ++i) {
        if (comments[i] != NULL) {
            strncpy(alarm.comment[i], comments[i], sizeof(alarm.comment[i]) - 1);
            alarm.comment[i][sizeof(alarm.comment[i]) - 1] = '\0';
        } else {
            alarm.comment[i][0] = '\0';
        }
    }

    logprintf(DEBUG_LEVEL2, "SEND_AlarmV2 alarmId=%d, xbusId=%d,  indexId=%d, alarmFlag=%d commentCnt=%d \n", alarm.alarmId, xbusId,  alarm.indexId, alarm.alarmFlag, alarm.commentCnt);
    return(msendsig(sizeof(alarm), MGM, type, (uint8_t *)&alarm));
}
#endif



int main(int argc, char* argv[])
{
	char strToAddr[64];
	int ret;
	int ServerSock, ClientSock, nRcv;
        socklen_t peerlen;
        struct sockaddr_in peer;
	pthread_t 	m_DispatchThread;
	pthread_t	m_HttpThread;
#ifdef ENUM_MODE
	pthread_t	m_EnumThread;
#endif
	pthread_t	m_TimerThread;

// 20231218 KDH - CDGW TEST
	pthread_t   m_TestThread;
	pthread_mutex_init(&g_simul_cnt_mutex, NULL);

	//MIN 20180814 ADD
	pthread_mutex_init(&g_log_mutex, NULL);

	if (checkargv(argc, argv))
		exit(-1);


	struct rlimit rlim;

    rlim.rlim_cur = -1;
    rlim.rlim_max = -1;

    setrlimit( RLIMIT_CORE, &rlim );

    rlim.rlim_cur = 40960;
    rlim.rlim_max = 40960;
    setrlimit( RLIMIT_NOFILE, &rlim );


	//
	LoadConfig();
	//
	SavePid();

        /* Register Shutdown task.. */
        signal(SIGINT,  closeDGM);
        signal(SIGTERM, closeDGM);
        signal(SIGKILL, closeDGM);
        signal(SIGQUIT, closeDGM);
        signal(SIGHUP,  SIG_IGN);
        signal(SIGPIPE, SIG_IGN);
        signal(SIGALRM, SIG_IGN);

#ifdef SRP_MODE
        reg_callback(HA_UnAssign, haUnassign);
        reg_callback(HA_Active, haActive);
        reg_callback(HA_Standby, haStandby);
//      reg_callback(HA_AddStandby, haAddStandby);
//      reg_callback(HA_RemoveStandby, haRemoveStandby);
#endif

	if (g_nSelfId==0)
		ret = init_btxbus(DGM_A, readFunc, mreadFunc);
	else
		ret = init_btxbus(DGM_B, readFunc, mreadFunc);

	if(ret)
        {
		logprintf(DEBUG_ERROR, "init_btxbus() failed\n");
		closeDGM(0);
        }

	set_module_version(nVersion_Major, nVersion_Minor, nVersion_Micro, strUpdate_Date, strUpdate_Owner, strUpdate_Desc);

#ifdef SRP_MODE
//        reg_mod_state_change(mdStateChange);
#endif

        ServerSock = TCP_MakeServer(DGM_PORT, 10);
        if (ServerSock<0)
        {
                logprintf(DEBUG_ERROR, "DGM TCP-Server create error\n");
		closeDGM(0);
        }
        nRcv = 4096 * 100;
        setsockopt(ServerSock, SOL_SOCKET, SO_RCVBUF, &nRcv, sizeof(nRcv));
        setsockopt(ServerSock, SOL_SOCKET, SO_SNDBUF, &nRcv, sizeof(nRcv));

        logprintf(DEBUG_INFO, "DGM TCP-Server is created successfully.\n");
	g_nReqIn = 0;
	g_nReqOut = 0;
	g_nResIn = 0;
	g_nResOut = 0;
	g_nAuth = 0;
        sleep(1);

#ifdef HSS_MODE
	g_Manager.Init(g_strHSS_IP, g_nHSS_Port, FALSE);
//	g_bConnected = ConnectHSS();
	if (g_bConnected)
	       	logprintf(DEBUG_LEVEL3, "DGM HSS Successfully connected... (%s)\n", g_strHSS_IP);
#endif
#ifdef	RN_MODE
	if (strcmp(g_strRN_IP,"0.0.0.0")!=0)
	g_RNManager.Init(g_strRN_IP, g_nRN_Port, g_nRN_SID, g_strRN_User, g_strRN_Passwd, 
			g_nRN_AliveTimer, g_nRN_AliveLimit, g_nRN_ConnectTimer, g_nRN_ResTimer1, g_nRN_ResTimer2);
#endif
#ifdef	SM_MODE
	CheckQueue();
	g_SMManager.Init(g_strSM_IP1, g_strSM_IP2, g_nSM_Port, g_strSM_TID, 
			g_strSM_User, g_strSM_Passwd, g_strSM_User2, g_strSM_Passwd2, g_nSM_SelectTime,
			g_nSM_AliveTimer, g_nSM_AliveLimit, g_nSM_ConnectTimer, g_nSM_ResTimer1, g_nSM_ResTimer2);
#ifdef SRP_MODE
#else
	if (g_bUseISMC)
	g_SMManager.Resume();
#endif
#endif
#ifdef	VN_MODE
	if (strcmp(g_strVN_IP,"0.0.0.0")!=0)
	g_VNManager.Init(g_strVN_IP, g_nVN_Port, g_nVN_ASID, g_strVN_User, g_strVN_Passwd, g_nVN_AliveTimer, g_nVN_AliveLimit, g_nVN_ConnectTimer);
#endif
#ifdef VGW_MODE
	//InitializeSocket(g_strVGW_IP, (unsigned int)g_nVGW_Port);
	InitCCMgr();
#endif
#ifdef	WL_MODE
	if (strcmp(g_strWLGW_IP,"0.0.0.0")!=0)
	g_WLManager.Init(g_strWLGW_IP, g_nWLGW_Port, g_strWLGW_User, g_strWLGW_Passwd, 
			g_nWLGW_AliveTimer, g_nWLGW_AliveLimit, g_nWLGW_ConnectTimer, g_nWLGW_ResTimer1, g_nWLGW_ResTimer2);
#endif
#ifdef  RG_MODE
        if (strcmp(g_strRG_IP,"0.0.0.0")!=0)
        g_RGManager.Init(g_strRG_IP, g_nRG_Port, g_nRG_AliveTimer, g_nRG_AliveLimit, g_nRG_ConnectTimer, g_nRG_ResTimer1, g_nRG_ResTimer2);
	if (strcmp(g_strRG_IP,"0.0.0.0")!=0)
	g_RGManager2.Init(g_strRG_IP2, g_nRG_Port2, g_nRG_AliveTimer, g_nRG_AliveLimit, g_nRG_ConnectTimer, g_nRG_ResTimer1, g_nRG_ResTimer2);
#endif
#ifdef	RADIUS_MODE
	Radius::m_nRadiusRxPort = g_nRadius_Port;
	Radius::initialize(Radius::m_nRadiusRxPort, true);
#endif
#ifdef	ENUM_MODE
	pthread_create(&m_EnumThread, NULL, &enum_thread, (void*)NULL);
#endif
	pthread_create(&m_DispatchThread, NULL, &DispatchEDBM, (void*)NULL);

#ifdef KTCARD_MODE
	pthread_create(&m_TimerThread, NULL, &timer_thread, (void*)NULL);
#endif

#ifdef AVMS_MODE
    initAVMSLink();


/*
sleep(15);
     char tmp[32], gSubs_id[128];
     char gGrtingDir[128], gGrtingFile[128], gGrtingYN[3];
     int code;
     VoiceData voiceData[20];
     int nVoiceCnt;

     sprintf(tmp, "user.gsubs_id=\1%s\2", "580909");
      getSRMParam( tmp, "user.gsubs_id", gSubs_id );
      code = getAVMSSubInfo( gSubs_id, gGrtingDir, gGrtingFile, gGrtingYN );
     code = getAVMSVoiceInfo( gSubs_id, &nVoiceCnt, voiceData );
     printf("Count:%d, %d \n", nVoiceCnt, code);
      //printf("***%d : %s,%s,%s,%s\n", code, gSubs_id, gGrtingDir, gGrtingFile, gGrtingYN);
*/
#endif

	// 20231218 KDH - CDGW TEST
//	pthread_create(&m_TestThread, NULL, &test_thread, (void*)NULL);


#ifdef PINT_MODE
		if (g_nPlugInType == 0)
		{
			logprintf(DEBUG_ERROR, "Unknown PlugInd-Type, Inactive PlugInd-Interface\n");
		}
		else
		{
			logprintf(DEBUG_LEVEL2, "Start PlugInd-Interface(%s:%d)\n", g_szPlugInDIP, g_szPlugInDPort);
			g_PlugInDMng.Init(g_szPlugInDIP, atoi(g_szPlugInDPort), g_szPlugInDASName, g_nPlugInDASID, g_nPlugInType, g_nPlugInd_AliveTimer, g_nPlugInd_AliveLimit, g_nPlugInd_LBS_Gap);
		}
#endif

#ifdef ACC_MODE
		g_AccCallMng.Init(g_szAccLogPath, g_szAccUploadPath);
#endif

//20150820 MIN
#ifdef CGT_MODE
		g_CgtCallMng.Init(g_szCgtLogPath,g_szCgtUploadPath);
#endif 
// 20130205 1541 ¿¿¿ ¿¿ ¿¿ INGW ¿¿
#ifdef	INGW_MODE

		logprintf(DEBUG_LEVEL2, "Start ACC-INGW-Interface(%s:%d)\n", g_szIngwIP, g_szIngwPort);
/*
		logprintf(DEBUG_LEVEL2, "Start ACC-INGW2-Interface(%s:%d)\n", g_szIngwIP2, g_szIngwPort2);
        g_IngwMng.Init(g_szIngwIP, atoi(g_szIngwPort), g_szIngwClientName,g_szIngwIP2, atoi(g_szIngwPort2), g_szIngwClientName2 ,g_nIngw_AliveTimer, g_nIngw_AliveLimit, g_nIngw_Threshold);
*/
		g_IngwMng.Init(g_szIngwIP, atoi(g_szIngwPort), g_szIngwClientName, g_nIngw_AliveTimer, g_nIngw_AliveLimit, g_nIngw_Threshold);
//		g_IngwMng.InitSVCFlag(g_nIngw_SvcFlag?true:false);
			
#endif

//20141105 MIN: ¿¿¿¿ LBS ¿¿¿ JSON INGW ¿¿
#ifdef INGW_MS_MODE
    logprintf(DEBUG_LEVEL2, "Start NEW INGW-1 Interface(%s:%d)\n", g_strINGW_IP, g_nINGW_Port);
    logprintf(DEBUG_LEVEL2, "Start NEW INGW-2 Interface(%s:%d)\n", g_strINGW2_IP, g_nINGW2_Port);

//  g_INGWManager.Init("192.168.0.2",17000,0x01,2,10,5,6,10);
#ifdef  JSON_INGW_MODE
    g_INGWManager.setThresholdPPDBSVC(g_nINGW_Threshold);
#endif
    g_INGWManager.InitSession(g_nINGW_USE,g_strINGW_IP,g_nINGW_Port,g_nINGW2_USE, g_strINGW2_IP,g_nINGW2_Port, g_cINGW_AS_Id,g_cINGW_AS_Name,g_nINGW_Alive_Timer,g_nINGW_Alive_Limit,g_nINGW_Connect_Timer,g_nINGW_TimeOut_Timer,g_nINGW_LBS_TimeOut_Timer,g_nINGW_LBS_GAP);
#endif

#ifdef CDGW_MODE
    logprintf(DEBUG_LEVEL2, "Start CDGW Interface(%s:%d)\n", g_strCDGW_IP,g_nCDGW_Port);
    g_CDGWManager.InitSession(g_strCDGW_IP,g_nCDGW_Port,g_nCDGW_Alive_Timer,g_nCDGW_Alive_Limit,g_nCDGW_TimeOut_Timer);
#endif

//20180910 MIN: INMG ¿¿
#ifdef INMG_MODE
    logprintf(DEBUG_LEVEL2, "Start INMG -Interface(%s:%d)\n", g_strINMG_IP, g_nINMG_Port);
    g_INMGManager.Init(g_strINMG_IP,g_nINMG_Port,g_cINMG_AS_Id,g_cINMG_AS_Name,g_nINMG_Alive_Timer,g_nINMG_Alive_Limit,g_nINMG_Connect_Timer,g_nINMG_TimeOut_Timer,g_nINMG_LBS_TimeOut_Timer,g_nINMG_LBS_GAP);
#endif

		memset(strToAddr, 0x00, sizeof(strToAddr));
		strToAddr[0] = 1;
		ret = 16;
		ret += sprintf(strToAddr+ret, "begin sp_setLogLevel(%d, %d, %d); end;", g_nASId, DGM_A+g_nSelfId*16, (g_bDEBUG_LOGFILE) ? g_nDEBUG_LEVEL : 0);
		msendsig(ret, SGM, SGM_ORCL_MSG_ID, (unsigned char*)strToAddr);
   		logprintf(DEBUG_LEVEL1, "Log Level Update ... cmd=%s\n", strToAddr+16);

        peerlen = sizeof(peer);
        while(true)
        {
                ClientSock = accept(ServerSock, (struct sockaddr *)&peer, &peerlen);
                if (ClientSock<0)
                {
			usleep(100000);
                        continue;
                }
		g_SocketList.push_back(ClientSock);
        	logprintf(DEBUG_LEVEL3, "DGM accepted new connection...[%d:%d]\n", g_SocketList.size(), ClientSock);
	}
        close(ServerSock);

		pthread_mutex_destroy(&g_log_mutex);//MIN 20180814 ADD
        return RETURN_SUCCESS;
}


// 20130205 1541 ¿¿¿ ¿¿ ¿¿ INGW ¿¿
#ifdef	INGW_MODE
void ACC_SVCFlag_Save(int nValue)
{
	char strDGMConfigFile[128], szTemp[256];
	csectioninifile myini;
 
 
	memset(strDGMConfigFile, 0x00, sizeof(strDGMConfigFile));
	sprintf(strDGMConfigFile, DGM_CONFIG_FILE, g_nSelfId);

	myini.open(strDGMConfigFile);
	if (myini.ExistName("ACC_INGW.SVC_FLAG"))
	{
		sprintf(szTemp, "%d", nValue);
		myini["ACC_CALLLOG.SAVE_PATH"] = szTemp;
	}
	myini.save(strDGMConfigFile);
	myini.clear();
}
#endif

// 20231218 KDH - CDGW TEST
void test_case()
{
    char cdbi_sampling_test[2048];
    char cdbi_svckey[32];
    SAM_HEAD recHEAD;

    memset(cdbi_sampling_test, 0x00, sizeof(cdbi_sampling_test));
    memset(cdbi_svckey, 0x00, sizeof(cdbi_svckey));
    memset(&recHEAD, 0x00, sizeof(recHEAD));

    recHEAD.board = 0;
    recHEAD.channel = 0;

    sprintf(cdbi_svckey,"%d", 1551);
    sprintf(cdbi_sampling_test, "%s", "1.1,6,d, ,0,IN1551, , ,025671036,222.106.21.25,18113099, ,070, ,1, ,1,025671036,1, , , , ,200,322,20231218160519,20231218160524,000000000000000000000000000000,000000000000000000000000000000, , , ,51000,20910A,02, , ,4505021v00240,0, ");

    g_CDGWManager.SendMessage((char*)&recHEAD, cdbi_svckey, cdbi_sampling_test);
}

// 20231218 KDH - CDGW TEST
void* test_thread2(void* arg)
{
    int CPS = 100;

    struct timespec start_time, end_time;
    double elapsed_time;
    double target_time = 1.0;

    int i;


    while (1)
    {
        clock_gettime(CLOCK_MONOTONIC, &start_time);

        for (i = 0; i < CPS; ++i)
        {
            test_case();
        }

		pthread_mutex_lock(&g_simul_cnt_mutex);
		g_simul_cps_cnt += i;
		g_simul_total_cnt += i;
		if(g_simul_total_cnt >= 80000000)
		{
			logprintf(DEBUG_INFO, "test_thread2() :: total cnt = [%d]\n", g_simul_total_cnt);
			pthread_mutex_unlock(&g_simul_cnt_mutex);
			return NULL;
		}
		pthread_mutex_unlock(&g_simul_cnt_mutex);


        clock_gettime(CLOCK_MONOTONIC, &end_time);
        elapsed_time = (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1e9;

        if (elapsed_time < target_time)
        {
            double remaining_time = target_time - elapsed_time;
            int microseconds = (int)(remaining_time * 1e6);
            usleep(microseconds);
        }
    }
}
// 20231218 KDH - CDGW TEST

typedef struct
{
	pthread_t   st_testThread;
} TEMP_PTHREAD_T;


void* test_thread(void* arg)
{
	int CPS = 1000 / 100;

	TEMP_PTHREAD_T l_testThread[CPS];

	sleep(5);
	
	for(int i = 0 ; i < CPS ; i++ )
	{
		pthread_create(&(l_testThread[i].st_testThread), NULL, &test_thread2, (void*)NULL);
	}

	while(1)
	{
		if(g_simul_cps_cnt >= 1000)
		{
			pthread_mutex_lock(&g_simul_cnt_mutex);
			logprintf(DEBUG_INFO, "@@@ CPS CHECK !! cnt=[%d] @@@\n", g_simul_cps_cnt);
			g_simul_cps_cnt = 0;
	        if(g_simul_total_cnt >= 80000000)
	        {
     	       logprintf(DEBUG_INFO, "test_thread() :: total cnt = [%d]\n", g_simul_total_cnt);
				pthread_mutex_unlock(&g_simul_cnt_mutex);
				return NULL;
        	}
			pthread_mutex_unlock(&g_simul_cnt_mutex);
		}
		usleep(1000 * 100);
	}
}
