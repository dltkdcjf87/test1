//=============================================================================
//                              XenumSample.c
//=============================================================================
// AUTHORITY	: XENER.COM
// MAKE : icc XenumSample.cpp -L. -lXenum.Linux -lpthread -lrt -lresolv
//=============================================================================
#define _XenumSample_c_

#include "enum_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5


int g_bENUM_SERVER;

extern unsigned char           g_nSelfId;
extern char			g_strENUM_LOCAL_IP[32];
extern unsigned int		g_nENUM_LOCAL_PORT;
extern char			g_strENUM_REMOTE_IP[32];
extern unsigned int		g_nENUM_REMOTE_PORT;
extern unsigned int		g_nMAX_CONN;
extern unsigned int		g_nMAX_TRANSC;
extern unsigned int		g_nCONN_GROW;
extern unsigned int		g_nTRANSC_GROW;
extern unsigned int		g_nRETRANS_INC;
extern unsigned int		g_nRETRANS_CNT;
extern void*                   g_ENUM_entity;
extern void*                   g_ENUM_connection;
#ifndef _TEST_ONLY
extern "C"
{
void logprintHex(char logLevel, char *buf, int cnt, char *info);
extern void logprintf(char nDebugLevel, char *fmt, ...);
}
#endif

static void enum_HandleRecv(void* entity, void* conn, void* trs, 
		XenumResponse* response, char* msg, xuint len, 
		char* qname, char* aus, char* userData);
static void enum_TrsHandleEvent(void* entity, void* conn, void* trs, 
		XenumTrsEvent event, char* qname, char* aus, char *userData);

void* enum_thread(void* arg)
{
	void*	userptr = NULL;
	int     argc=1; 
	char*   argv[1] = { "enum" };
	
	xenumInitSelect(argc, argv);

	g_bENUM_SERVER = 0;
	
	g_ENUM_entity = xenumInitEnt(g_strENUM_LOCAL_IP, g_nENUM_LOCAL_PORT, "/home/mcpas/cfg/ENUM.cfg",
			enum_HandleRecv, enum_TrsHandleEvent,
			g_nMAX_CONN, g_nMAX_TRANSC, sizeof(ENUM_MSG), g_nCONN_GROW, g_nTRANSC_GROW,
			g_nRETRANS_INC, g_nRETRANS_CNT, userptr);
	if (!g_ENUM_entity) {
		logprintf(DEBUG_ERROR, "xenumInitEnt() Fail\n");
		exit(1);
	} else {
		logprintf(DEBUG_LEVEL1, "xenumInitEnt() Success\n");
	}
	g_ENUM_connection = xenumEstabConn(g_ENUM_entity, g_strENUM_REMOTE_IP, g_nENUM_REMOTE_PORT, NULL);
	if (!g_ENUM_connection) {
		logprintf(DEBUG_ERROR, "xenumEstabConn() Fail\n");
	} else {
		logprintf(DEBUG_LEVEL1, "xenumEstabConn() Success\n");
	}
//============ FD Processing ===============================================	
	fd_set		rdSet, wrSet, exSet;
	struct timeval	seltout;
	struct timeval*	seltoutPtr;
	int		rcvNum = 0;
	int		saveError;
	int		maxFd;
	xBool		running;

	running = True;
	while(running == True) 
	{
		static struct timeval  longto = {1000000,999999};
    		static struct timeval  noto   = {0,0};
    		static fd_set   nobits;
    		static int  	count = 0;
		
		rdSet = wrSet = exSet = nobits;
		seltout = longto;
		maxFd = xenumMakeSelectRequest(&rdSet, &wrSet, &exSet, &seltout);
		//insert your FD setting precedure
		seltoutPtr = (seltout.tv_sec == longto.tv_sec && seltout.tv_usec == longto.tv_usec) ? (struct timeval *)NULL : &seltout;
		rcvNum = select(maxFd+1, &rdSet, &wrSet, &exSet, seltoutPtr);
		if (rcvNum < 0) {
			saveError = errno;
			logprintf(DEBUG_ERROR, "ENUM_THREAD::Select rcvNum -1 (%d,%s)\n", saveError, strerror(saveError));
			if(errno != EINTR) {
			}
			continue;
		}
		//insert your processing procedure
		xenumDispatchSelect(&rdSet, &wrSet, &exSet, seltoutPtr);
	}
	xenumTermSelect();
	return (void*)NULL;
}

int ResolveEnum(char* data, char* strNumber)
{
	void*	trs;
	ENUM_MSG *newMsg;
	SAM_HEAD *pHdr = (SAM_HEAD*)data;
	logprintf(DEBUG_LEVEL1, "ENUM_MANAGER::ResolveEnum() begin...\n");
	if (!g_ENUM_entity || !g_ENUM_connection)
	{
		logprintf(DEBUG_LEVEL1, "ENUM_Manager not ready...\n");
		return -1;
	}
	newMsg = new ENUM_MSG;
	newMsg->board = pHdr->board;
	newMsg->channel = pHdr->channel;
	newMsg->callid = pHdr->callid;
	trs = xenumEstabTrs(g_ENUM_entity, g_ENUM_connection, (char*)newMsg, NULL);
	if (!trs) 
	{
		logprintf(DEBUG_ERROR, "xenumEstabTrs() Fail\n");
	} else 
	{
		logprintf(DEBUG_LEVEL1, "xenumEstabTrs() Seccess\n");
	}
	if(!xenumRequest(g_ENUM_entity, trs, xenumMakeAUS(strNumber))) 
	{
		logprintf(DEBUG_LEVEL1, "xenumRequest() Fail\n");
	}
	logprintf(DEBUG_LEVEL1, "ENUM_MANAGER::ResolveEnum() end...\n");
	return 0;
}

static void enum_HandleRecv(void* entity, void* conn, void* trs, 
		XenumResponse* response, char* msg, xuint len, 
		char* qname, char* aus, char* userData)
{
	char SendBuffer[2048], strTemp[32];
	ENUM_MSG *newMsg = (ENUM_MSG*)userData;
	SAM_HEAD recHEAD;
	XenumResult *rslt;
	ALARM_MSG spyAlarm;
	int i, nIndex;
	
	recHEAD.id = EVENT_EXT_CALL;
	recHEAD.board = newMsg->board;
	recHEAD.channel = newMsg->channel;
	recHEAD.callid = newMsg->callid;
	memset(SendBuffer, 0x00, sizeof(SendBuffer));
	memcpy(&SendBuffer, &recHEAD, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);
//	 printf("Recv Handler begin...(%d)\n", response->mRcode);
	if(!entity || !conn || !trs || !response || !msg || !qname || !aus) {
		logprintf(DEBUG_ERROR, "ENUM_MANAGER::Invalid NULL for exampleHandleRecv()\n");
		return;
	}
	switch (response->mRcode) {
	case XENUM_RCODE_NO_ERROR :
		if((rslt=xenumGetResult(entity, trs, NULL)) == NULL) {
//			logprintf(DEBUG_ERROR, "pdnsGetResult() Fail\n");
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 103, PARAM_ETX);
			msendsig(nIndex, SRM_00+newMsg->board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			return;
		} else {
#if 0
			printf("===============================================\n");
			printf("REQUEST:[%s]\n", aus);
			printf("QNAME:[%s] --> RCODE:[%d]\n", qname, response->mRcode);
			printf("RESULT: NNUM[%d]\n", rslt->mCnt);
			printf("===============================================\n");
#endif
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 0, PARAM_ETX);
			nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.count", PARAM_STX, rslt->mCnt, PARAM_ETX);
			for (i=0; i<rslt->mCnt; i++) 
			{
//				logprintf(DEBUG_LEVEL1, "SRV[%s] URI[%s]\n", rslt->mUris[i].mService, rslt->mUris[i].mUri);
				sprintf(strTemp,"result.enum[%d]", i+1);
				nIndex += sprintf(SendBuffer+nIndex, EVENT_STRPARAM_FORMAT, strTemp, PARAM_STX, rslt->mUris[i].mUri, PARAM_ETX);
			}
			msendsig(nIndex, SRM_00+newMsg->board, SRM_MSG_ID, (unsigned char*)SendBuffer);
			logprintf(DEBUG_LEVEL1, "ENUM_MANAGER::SUCCESS Board=%d %s\n", newMsg->board, SendBuffer+sizeof(SAM_HEAD));
		}
		break;
	case XENUM_RCODE_FORMAT_ERROR :
	case XENUM_RCODE_SERVER_FAILURE :
	case XENUM_RCODE_NAME_ERROR :
	case XENUM_RCODE_NOT_IMPLEMENTED :
	case XENUM_RCODE_REFUSED :
		 //insert procedure
	 	logprintf(DEBUG_ERROR, "ENUM_MANAGER::Recv Handler error code=%d...\n", response->mRcode);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 200+response->mRcode, PARAM_ETX);
		msendsig(nIndex, SRM_00+newMsg->board, SRM_MSG_ID, (unsigned char*)SendBuffer);
		break;
	default:
	 	logprintf(DEBUG_ERROR, "ENUM_MANAGER::Recv Handler other code=%d...\n", response->mRcode);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 200+response->mRcode, PARAM_ETX);
		msendsig(nIndex, SRM_00+newMsg->board, SRM_MSG_ID, (unsigned char*)SendBuffer);
	}
	if (g_bENUM_SERVER==0)
	{
		g_bENUM_SERVER = 1;
		memset(&spyAlarm, 0x00, sizeof(spyAlarm));
		spyAlarm.hdr.Len = sizeof(spyAlarm);
		spyAlarm.hdr.MsgID = MSG_ID_ALM;
		spyAlarm.hdr.CmdNo = ENUM_DISCONNECT_ALARM;
		spyAlarm.hdr.From = DGM_A+g_nSelfId*16;
		spyAlarm.hdr.Time = time(NULL);
		spyAlarm.hdr.To = MGM;
		spyAlarm.hdr.Type = MMC_TYPE_END;
		spyAlarm.type = ALARM_OFF;
		spyAlarm.location = DGM_A+g_nSelfId*16;
		spyAlarm.alarmFlag = ALARM_OFF;
		spyAlarm.alarmId = ENUM_DISCONNECT_ALARM;
		sprintf(spyAlarm.comment, "ENUM Server : UP");
		msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
	}
	if(!xenumTermTrs(entity, trs)) {
		logprintf(DEBUG_ERROR, "ENUM_MANAGER::xenumTermTrs() Fail\n");
		return;
	}
//	printf("Recv Handler end...\n");
	return;
}

static void enum_TrsHandleEvent(void* entity, void* conn, void* trs, 
		XenumTrsEvent event, char* qname, char* aus, char *userData)
{
	char SendBuffer[2048], strTemp[32];
	ENUM_MSG *newMsg = (ENUM_MSG*)userData;
	SAM_HEAD recHEAD;
	ALARM_MSG spyAlarm;
	int i, nIndex;
	
	recHEAD.id = EVENT_EXT_CALL;
	recHEAD.board = newMsg->board;
	recHEAD.channel = newMsg->channel;
	recHEAD.callid = newMsg->callid;
	memset(SendBuffer, 0x00, sizeof(SendBuffer));
	memcpy(&SendBuffer, &recHEAD, sizeof(SAM_HEAD));
	nIndex = sizeof(SAM_HEAD);
	if (!entity || !conn || !trs || !qname || !aus) {
		logprintf(DEBUG_ERROR, "ENUM_MANAGER::Invalid NULL for exampleTrsHandleEvent()\n");
		return;
	}
	if (event == xenumTrsEvent_RtrnsNumOver) 
	{
		logprintf(DEBUG_ERROR, "ENUM_MANAGER::Time out - no response for [%s]\n", aus);
		nIndex += sprintf(SendBuffer+nIndex, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, 102, PARAM_ETX);
		msendsig(nIndex, SRM_00+newMsg->board, SRM_MSG_ID, (unsigned char*)SendBuffer);

		g_bENUM_SERVER = 0;
		memset(&spyAlarm, 0x00, sizeof(spyAlarm));
		spyAlarm.hdr.Len = sizeof(spyAlarm);
		spyAlarm.hdr.MsgID = MSG_ID_ALM;
		spyAlarm.hdr.CmdNo = ENUM_DISCONNECT_ALARM;
		spyAlarm.hdr.From = DGM_A+g_nSelfId*16;
		spyAlarm.hdr.Time = time(NULL);
		spyAlarm.hdr.To = MGM;
		spyAlarm.hdr.Type = MMC_TYPE_END;
		spyAlarm.type = ALARM_ON;
		spyAlarm.location = DGM_A+g_nSelfId*16;
		spyAlarm.alarmFlag = ALARM_ON;
		spyAlarm.alarmId = ENUM_DISCONNECT_ALARM;
		sprintf(spyAlarm.comment, "ENUM Server : DOWN");
		msendsig(sizeof(spyAlarm), MGM, MSG_ID_ALM, (BYTE*)&spyAlarm);
		if(!xenumTermTrs(entity, trs)) {
			logprintf(DEBUG_ERROR, "ENUM_MANAGER::xenumTermTrs() Fail\n");
			return;
		}
	} else if (event == xenumTrsEvent_RtrnsOccured) {
		logprintf(DEBUG_ERROR,"ENUM_MANAGER::retransmission occured for [%s]\n", aus);
	} else {
		logprintf(DEBUG_ERROR,"ENUM_MANAGER::invalid event type for xenumTrsHandleEvent\n");
		return;
	}
	return;	
}
