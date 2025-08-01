/*****************************************************************
 * [ DGM ] version [ V1.0.0 ]                                     * 
 *                                                                *
 * Copyright ?? [2014] kt corp. All rights reserved.              *
 *                                                                *
 * This is a proprietary software of kt corp, and you             *
 * may not use this file except in compliance with license        *
 * agreement with kt corp. Any redistribution or use of           *
 * this software, with or without modification shall be           *
 * strictly prohibited without prior written approval of kt corp, *
 * and the copyright notice above does not evidence any actual    *
 * or intended publication of such software.                      *
 *****************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <queue>
#include <map>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <netinet/in.h>


#include "ingw_msg_manager.h"
#include "btxbus3.h"
#include "libnet.h"
#include "libthread.h"

#ifdef VOIP_070
#define CMD_EXT_CALL 0x0207
#define EVENT_EXT_CALL 0x2207
#else
#define CMD_EXT_CALL 0x0208
#define EVENT_EXT_CALL 0x2208
#endif

#define PARAM_STX 0x01
#define PARAM_ETX 0x02
#define EVENT_HEADER "event=%cevent.%s%c "
#define EVENT_STRPARAM_FORMAT "%s=%c%s%c "
#define EVENT_CHARPARAM_FORMAT "%s=%c%c%c "
#define EVENT_UINTPARAM_FORMAT "%s=%c%u%c "
#define EVENT_INTPARAM_FORMAT "%s=%c%d%c "
#define EVENT_LONGPARAM_FORMAT "%s=%c%lld%c "
#define EVENT_HEXPARAM_FORMAT "%s=%c0x%x%c "

#define SAM_HEAD_SIZE sizeof(SAM_HEAD)
#define MAX_KEY_LEN		64
//#define MAX_VNMSG_CNT	99999
//#define MAX_VNCALLID_CNT 99999999
//#define MAX_TOKEN_LEN	24
//#define MAX_TOKEN_LEN	64
#define START_ASTID	1000000
#define INIT_ASTID	100000001
#define INIT_ASTID2	200000001
#define MAX_ASTID       199999999
#define MAX_ASTID2      299999999
#define MAX_INFE_ASTID  10000

/*
   typedef struct _SAM_HDR {
   short int board;
   short int channel;
   short int id;
   short int reserved;
   unsigned int callid;
   } SAM_HEAD;
   */
#define SOCKET_EVENT    0x01
#define TIMER_EVENT 0x02
#define MSG_SEND_EVENT  0x03
#define MSG_RECV_EVENT  0x04

#define REG_MSG_TID 0x03B9ACA01
#define HB_MSG_TID  0x04190AB01

//arsgw error code
#define ARSGW_SYS_ERR_CODE  100
#define ARSGW_NOT_FIND_CODE 101
#define ARSGW_SUCC_CODE     200
#define ARSGW_NOT_CALLING_CODE  404
#define ARSGW_AS_ERR1_CODE  500//??Ï≤òÎ¶¨Ï§ë ??Î•ò
#define ARSGW_AS_ERR2_CODE  486//Ï∞©?~K???????~Y~T??~Q
#define ARSGW_AS_ERR3_CODE  408//Ï∞©?~K????Î¨¥?~]~Q?|5
#define ARSGW_AS_ERR4_CODE  405//Ï∞©?~K????Í≤∞Î≤à
#define ARSGW_AS_ERR5_CODE  407//Ï∞©?~K???????~O???
#define ARSGW_AS_ERR6_CODE  403//Í≤∞?????~Q??~\ ?~@Í∏∞?~K~\??~D ??~H??|<
#define ARSGW_AS_ERR7_CODE  402//??~@?~E?~P??????~Y~T??~D??????~L|(
#define ARSGW_AS_ERR8_CODE  401//??~H??Í∏∞??~@ ???~Y~T??~\ ???~Z??~^~P ??Í≤∞ ???~L|(
#define ARSGW_AS_ERR9_CODE  400//??~@?~E?~P ARS ???~U???? ?~\??~D Í≤ΩÍ≥º,Í≥µÏ§ë?~D?~T ??~\???W~P ?~@?~\??????~X Í±∞???
#define ARSGW_AS_ERR10_CODE 489//???~Z??~^~P ???~O?Í∏∞

//infe result code
#define INFE_SUCCESS    200
#define INFE_NOT_EXIST_ASTID    701

#define SESSION_USE     0x01

//Session Status value
#define MASTER_SESSION 0x41
#define BLOCK_SESSION  0x42
#define SLAVE_SESSION  0x44


// 20220110 VACCINEPASS add
// 20220126 SMALLORDER add
// 20220930 CALLPAY add
enum {
	//    NONE_MSG = 0x00,
	GW2_REG_MSG = 0x01, GW2_HEARTBEAT_MSG, GW2_SND_MSG,
	GW2_UNREG_MSG, LBS_SEND_MSG, ARSGW_KEEP_SEND_MSG ,ARSGW_EXIT_SEND_MSG,ARSGW_RES_SEND_MSG, REG_MSG_SEND_ERR,
	HEARTBEAT_MSG_SEND_ERR,LBS_SEND_MSG_ERR, ARSGW_KEEP_SEND_MSG_ERR,ARSGW_EXIT_SEND_MSG_ERR,ARSGW_RES_SEND_MSG_ERR,
	MAP_INSERT_ERR,PB_RR_RES_SEND_MSG,PV_CREAT_SMS_SNED_MSG,PV_STAT_SMS_SNED_MSG,SR_ROUTING_CMD1_MSG,SR_ROUTING_CMD3_MSG,
	SR_ROUTING_CMD5_MSG,SR_ROUTING_CMD7_MSG,SR_ROUTING_CMD10_MSG,SR_ROUTING_CMD11_MSG,SR_ROUTING_CMD12_MSG,
	VDS_ROUTING_CMD1_MSG,VDS_ROUTING_CMD7_MSG,CC_START_CMD_MSG, CC_STATUS_UPDATE_CMD_MSG, CC_EMD_CMD_MSG,CC_RESULT_CMD_MSG,PPDB_SEND_MSG,VACCINE_SEND_MSG,SMALLORDER_SEND_MSG,CALLPAY_SEND_MSG,MAX_INGW_CMD_MSG_CNT
};
// 20220110 VACCINEPASS add
// 20220126 SMALLORDER add
// 20220930 CALLPAY add
enum {
	REG_MSG_RES_OK = 0x01, REG_MSG_RES_ERR = 0x02, HEARTBEAT_MSG_RES,
	LBS_SEND_MSG_RES, ARSGW_KEEP_SEND_MSG_RES, ARSGW_EXIT_SEND_MSG_RES, ARSGW_REQ_RECV_MSG,SRM_LBS_SEND_MSG_ERR, LBS_MSG_FIND_ERR,
	ARSGW_KEEP_MSG_FIND_ERR,ARSGW_ASTID_FIND_ERR,ARSGW_EXIT_MSG_FIND_ERR, PPDB_MSG_FIND_ERR, MSG_PARSING_ERR,XBUS_SEND_SUCC, XBUS_SEND_ERR,SOCKET_CLOSE,VACCINE_SEND_MSG_RES,
    VACCINE_MSG_FIND_ERR,SMALLORDER_SEND_MSG_RES,SMALLORDER_MSG_FIND_ERR,CALLPAY_SEND_MSG_RES,CALLPAY_MSG_FIND_ERR,UNKNOWN_MSG
};

enum { SESSION_CLOSE = 0x00, SESSION_CONNECTING, SESSION_CONNECT };//NEW FUNCIO

#include "DGM_main.h"
#include "ingw_ms_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5

#define DEBUG_INGW 1

//#ifdef SRP_MODE
extern char g_nHA_State;
//#endif
//080 ?◊Ω?∆Æ ????
//int g_xbus_recv_cnt=0;
int g_xbus_sned_cnt=0;
int g_squeue_push_cnt=0;
int g_rqueue_push_cnt=0;
int g_send_ingw_cnt=0;
int g_recv_ingw_cnt=0;

#ifndef _TEST_ONLY
extern "C"
{
	extern unsigned char     g_nASId;
	extern unsigned char     g_nSelfId;
	extern void logprintf(char nDebugLevel, char *fmt, ...);
}
#else
unsigned char           g_nASId=0;
unsigned char           g_nSelfId=0;
#endif

void*    ingw_session_thread(void* arg)//NEW FUNCION
{
	INGW_MS_MANAGER* ptrManager = (INGW_MS_MANAGER*)arg;
	ptrManager->Session_Thread();
	return 0;
}

void*    ingw_dispatch_thread(void* arg)
{
	INGW_MS_MANAGER* ptrManager = (INGW_MS_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}

void*    ingw_fp_select_thread(void* arg)
{
	INGW_MS_MANAGER* ptrManager = (INGW_MS_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void*    ingw_timer_thread(void* arg)
{
	INGW_MS_MANAGER* ptrManager = (INGW_MS_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}
void*    ingw_recv_ack_thread(void* arg)
{   
	INGW_MS_MANAGER* ptrManager = (INGW_MS_MANAGER*)arg;
	ptrManager->RecvAck();
	return 0;  
}
void* ingw_ha_check_thread(void* arg)
{
	INGW_MS_MANAGER* ptrManager = (INGW_MS_MANAGER*)arg;
	ptrManager->HACheak();
	return 0;
}
#ifdef  JSON_INGW_MODE   
void*   ingw_ppdb_stat_thread(void *arg)
{
	INGW_MS_MANAGER* ptrManager = (INGW_MS_MANAGER*)arg;
    ptrManager->DBIf_Thread();
    return 0;
}
#endif


INGW_MS_MANAGER::INGW_MS_MANAGER()
{

	m_sockfd = 0;
	m_lastAliveTime = 0;
	m_nAliveCount = 0;
	m_nMsgId = 0;
	m_nCallId = 0;
	m_Timer = 0;
	m_bAlarmFlag = false;
//20230601 sangchul add
    m_nExternalInsertFlag = false; 

#ifdef MNB_MODE    
	m_bLBSAlarmFlag = false; 
	m_nLBSMsgGap = 0;           //min.20141107

	// 2011.08.24. CHIWOO  IN/OUT Traffic¿ª ?????œ±?¿ß?? ????ƒ°
	m_nLBSInCnt = m_nLBSOutCnt = 0;
	m_nIngw_LBS_Gap = 0;     // LBS ??√ª ?? ?¿¥? ?Ãº??? ?? ?À∂? ?”∞Ë∞™              
	pthread_mutex_init(&m_pLBSMutex, NULL);
#endif
	//	m_nAsTid = INIT_ASTID;

	//	m_bReady = false; //Ï†ëÏÜçÏù¥ ÎÅäÏñ¥ÏßÄÎ©¥ falseÎ°ú Î≥ÄÍ≤ΩÌïúÎã§.

    //PPDBSVC MIN 2020.10.20
#ifdef  JSON_INGW_MODE
	pthread_mutex_init(&m_pINGWMutex, NULL);
	m_nINGWInCnt = m_nINGWOutCnt = 0;
    m_nSuccCnt = m_nTimeoutCnt = m_nErrorCnt = 0;
    m_bRateAlarmFlag= false;
#endif

	setDelimJsonDf();
	setIngwCmdType();
    setIngwCmdFuncList();

}

INGW_MS_MANAGER::~INGW_MS_MANAGER()
{
#ifdef MNB_MODE
	//min.20141107
	if (m_bAlarmFlag)
		ReleaseConnectAlarm();

	if (m_bLBSAlarmFlag)
		ReleaseLBSAlarm();// ???? ??¡¶

	pthread_mutex_destroy(&m_pLBSMutex);
#endif
}

int INGW_MS_MANAGER::writeSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec)
{
    int             ln_ret;
    fd_set          lx_write_set;
    fd_set          lx_except_set;
    struct timeval  lx_time;

    FD_ZERO(&lx_write_set);
    FD_ZERO(&lx_except_set);
    FD_SET(an_sock, &lx_write_set);
    FD_SET(an_sock, &lx_except_set);

    if(an_timeout_sec <= 0) an_timeout_sec = 1;

    lx_time.tv_sec  = an_timeout_sec;
    lx_time.tv_usec = an_timeout_usec;

    ln_ret = select(an_sock+1, NULL ,&lx_write_set, &lx_except_set, &lx_time);
    if(ln_ret ==0) return 0;
    if(ln_ret < 0) return -1;

    if( FD_ISSET( an_sock, &lx_except_set ) ) return -2;
    if( FD_ISSET( an_sock, &lx_write_set ) ) return 1;

    return 1;

}


int INGW_MS_MANAGER::readSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec)
{
	int             ln_ret;
	fd_set          lx_read_set;
	fd_set			lx_except_set;
	struct timeval  lx_time;

	FD_ZERO(&lx_read_set);
	FD_ZERO(&lx_except_set);
	FD_SET(an_sock, &lx_read_set);
	FD_SET(an_sock, &lx_except_set);

	if(an_timeout_sec <= 0) an_timeout_sec = 1;

	lx_time.tv_sec  = an_timeout_sec;
	lx_time.tv_usec = an_timeout_usec;

	ln_ret = select(an_sock+1, &lx_read_set, NULL, &lx_except_set, &lx_time);
	if(ln_ret ==0) return 0;
	if(ln_ret < 0) return -1;

	if( FD_ISSET( an_sock, &lx_except_set ) ) return -2;
	if( FD_ISSET( an_sock, &lx_read_set ) ) return 1;

	return 1;

}
int INGW_MS_MANAGER::writeSocketFd(int an_fd, char *az_write_buf,int an_len)
{
	int ln_ret;
	int ln_total_len,ln_send_len;
    int ln_write_len;

	ln_send_len = 0;
	ln_total_len = an_len;

	while(ln_total_len > ln_send_len){
		ln_ret = writeSockFdWaitForEvent(an_fd,1,0);
		if(ln_ret <= 0) return -2;		
		ln_write_len = write(an_fd,az_write_buf+ln_send_len,(ln_total_len - ln_send_len));
		if(ln_write_len <= 0) return -1;
		ln_send_len += ln_write_len; 
	}
	return ln_send_len;
}
/*read api bug modify*/
int INGW_MS_MANAGER::readDataSize(int an_fd, char *az_read_buf,int an_read_size)
{
    int ret;
    int ln_read_len=0;
    int ln_sum_read=0;
    int ln_payload_len=0;

    ln_payload_len = an_read_size;

    if(ln_payload_len <= 0){ 
        logprintf(DEBUG_LEVEL1, "INGW_JSON_MANAGER: [SKIP] Read Step(fd:%d, read size = %d)\n",an_fd,an_read_size); 
        return 0; 
    }

    while(ln_payload_len>0){
        ret = readSockFdWaitForEvent(an_fd, 10,0);
        if (ret <= 0) {
            logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: Read wait Timeout!!!(error: %d)\n",ret);
            return(-1);
        }
        ln_read_len = read(an_fd,az_read_buf,ln_payload_len);
        if(ln_read_len<=0){
            logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: Read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
            return (-2);
        }
        ln_sum_read += ln_read_len;
        ln_payload_len -= ln_read_len;
        az_read_buf += ln_read_len;
        logprintf(DEBUG_LEVEL1, "INGW_JSON_MANAGER: Data read (fd:%d, read len = %d)\n",an_fd,ln_read_len);

    }
    logprintf(DEBUG_LEVEL1, "INGW_JSON_MANAGER: Data read success(fd:%d, read len = %d)\n",an_fd,ln_sum_read);
    return ln_sum_read;
}

int INGW_MS_MANAGER::readSocketFd(int an_fd, char *az_read_buf,int an_header_size)
{
	int ln_read_len=0;
	int ln_sum_read=0;
	int ln_payload_len=0;

	char lz_temp_v[17];
	char lz_size_v[17];
	INGW_FP_HEADER lx_ingw_header;
	char *lcp_read_buf;

	memset(&lx_ingw_header,0x00,INGW_FP_HEADER_SIZE);
	memset(lz_temp_v,0x00,sizeof(lz_temp_v));
	memset(lz_size_v,0x00,sizeof(lz_size_v));

	lcp_read_buf = az_read_buf;

    logprintf(DEBUG_LEVEL2, "INGW_JSON_MANAGER: Header Read Data Size(fd:%d, read size = %d)\n",an_fd,an_header_size);
    ln_read_len = readDataSize(an_fd,lcp_read_buf,an_header_size);
    if(ln_read_len < 0) {
        logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: Header Data read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
        return -1;//error...read
    }

	m_ingw_msg_mgr.getRespHeaderMsg(lcp_read_buf,&lx_ingw_header);

	ln_payload_len = atoi(lx_ingw_header.body_size);
	if(ln_payload_len >= (MAX_RECV_BUF_SIZE - an_header_size)){ //NEW FUNCION
		logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: MAX_RECV_BUF_SIZE(%d) Length Exceeded\n",MAX_RECV_BUF_SIZE);
		return -1;
	}

	ln_sum_read +=ln_read_len;
	lcp_read_buf = az_read_buf+ln_read_len;
    ln_read_len = 0;

    logprintf(DEBUG_LEVEL2, "INGW_JSON_MANAGER: Body Read Data Size(fd:%d, read size = %d)\n",an_fd,ln_payload_len);
    ln_read_len = readDataSize(an_fd,lcp_read_buf,ln_payload_len);
    if(ln_read_len < 0){
        logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: Body Data read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
        return (-1);
    }
    ln_sum_read += ln_read_len;

	logprintf(DEBUG_LEVEL2, "INGW_JSON_MANAGER: Total Data read success(fd:%d, len = %d)\n",an_fd,ln_sum_read);
	return ln_sum_read;

}

/********************/
/*
int INGW_MS_MANAGER::readSocketFd(int an_fd, char *az_read_buf,int an_header_size)
{
	int ret;
	int ln_read_len=0;
	int ln_sum_read=0;
	int ln_packet_h_len;
	int ln_payload_len=0;

	char lz_temp_v[17];
	char lz_size_v[17];
	INGW_FP_HEADER lx_ingw_header;
	char *lcp_read_buf;

	memset(&lx_ingw_header,0x00,INGW_FP_HEADER_SIZE);
	memset(lz_temp_v,0x00,sizeof(lz_temp_v));
	memset(lz_size_v,0x00,sizeof(lz_size_v));

	ln_packet_h_len=an_header_size;
	lcp_read_buf = az_read_buf;

	ret = readSockFdWaitForEvent(an_fd, 2,0);
	if (ret <= 0) {
		logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: Header Data read Timeout!!!(error: %d)\n",ret);
		return 0;
	}

	ln_read_len = read(an_fd,lcp_read_buf,ln_packet_h_len);
	if(ln_read_len<=0) {
		logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: Header Data read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
		return -1;//error...read
	}

	m_ingw_msg_mgr.getRespHeaderMsg(lcp_read_buf,&lx_ingw_header);

	ln_payload_len = atoi(lx_ingw_header.body_size);
	if(ln_payload_len >= (MAX_RECV_BUF_SIZE - INGW_FP_HEADER_SIZE)){ //NEW FUNCION
		logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: MAX_RECV_BUF_SIZE(%d) Length Exceeded\n",MAX_RECV_BUF_SIZE);
		return -1;
	}
	ln_sum_read +=ln_read_len;
	lcp_read_buf += ln_read_len;
	while(ln_payload_len>0){
		ret = readSockFdWaitForEvent(an_fd, 2,0);
		if (ret <= 0) {
			logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: Body Data read Timeout!!!(error: %d)\n",ret);
			return(-1);
		}


		ln_read_len = read(an_fd,lcp_read_buf,ln_payload_len);
		if(ln_read_len<=0){
			logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER: Body Data read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
			return (-1);
		}


		ln_sum_read += ln_read_len;
		ln_payload_len -= ln_read_len;
		lcp_read_buf += ln_read_len;

	}
	logprintf(DEBUG_LEVEL1, "INGW_JSON_MANAGER: Data read success(fd:%d, len = %d)\n",an_fd,ln_sum_read);
	return ln_sum_read;

}
*/
int INGW_MS_MANAGER::InitSocket(INGW_SESSION_INFO *axp_session_info) //NEW FUNCION
{
    int idx;
	int ln_socket = 0;

	INGW_MSG *ln_new_msg;	

	ln_socket = TCP_MakeClientEx(axp_session_info->ip, axp_session_info->port, 5);
	if(ln_socket < 0){
		logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER:: INGW Connection failed(%s:%d) INGW Connection failed(%d)!!!\n",axp_session_info->ip, axp_session_info->port, m_bAlarmFlag);

        if (!m_bAlarmFlag){
            for(idx = 0; idx < MAX_INGW_SESSION_CNT; idx++){
                if(m_session_info[idx].status != SESSION_CLOSE){
                    return ln_socket;
                }
            }
			RegisterConnectAlarm();
        }

		return ln_socket;
	}

	axp_session_info->socket = ln_socket;
	axp_session_info->status = SESSION_CONNECTING;
	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER: Session[%d] IP(%s) Port[%d] Connection success(fd:%d)!!!\n",axp_session_info->index,axp_session_info->ip, axp_session_info->port,ln_socket);

#ifdef MNB_MODE 
	if (m_bAlarmFlag) //min.20141107
		ReleaseConnectAlarm();
#endif

	ln_new_msg = new INGW_MSG;
	ln_new_msg->session_index = axp_session_info->index;
	ln_new_msg->nType = GW2_REG_MSG;
//    logprintf(DEBUG_INFO,"INGW_JSON_MANAGER::Session[%d] Register Message Send \n%s\n",ln_new_msg->session_index); 20240405 kdh - del
	logprintf(DEBUG_INFO,"INGW_JSON_MANAGER::Session[%d] Register Message Send\n",ln_new_msg->session_index); // 20240405 kdh - dgm down

	m_QueueLock.lock();
	m_MsgQueue.push((long)ln_new_msg);
	m_QueueLock.unlock();

	return 0;
}



void INGW_MS_MANAGER::regSvcRequest()
{
#ifdef DEBUG_INGW
	logprintf(DEBUG_LEVEL2, "INGW_JSON_MANAGER::Send Register Message...\n");
#else
	printf("INGW_JSON_MANAGER::Send Register Message...\n");
#endif

	INGW_MSG *ln_new_msg;

	ln_new_msg = new INGW_MSG;
	ln_new_msg->nType = GW2_REG_MSG;

	m_QueueLock.lock();
	m_MsgQueue.push((long)ln_new_msg);
	m_QueueLock.unlock();

	//   m_IngwSendMutex.lock();//minwoo
	//   m_IngwSendEvent.signal();//minwoo
	//   m_IngwSendMutex.unlock();//minwoo


	return;

}
int INGW_MS_MANAGER::checkClient(char *az_client)
{
	char *lz_client;

	lz_client = m_ingw_msg_mgr.getASClientName();

	//	printf("req: %s, res: %s\n",az_client,lz_client);

	if(!strcmp(az_client,lz_client)){
		return 0;
	}	

	return -1;
}

void INGW_MS_MANAGER::InitSession(int nUse1,char* serverAddr1, int nPort1, int nUse2,char* serverAddr2, int nPort2, int asId, char *nAsName,int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer,int nTimeOutTimer,int nTimeoutLbs,int nGap)
{
	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER:: InitSession Begin...\n");

#ifdef MNB_MODE 
// 20230627 bible : Delete ingw_lbs.err, ingw_lbs_recv.err ∞¸∑√ ∑Œ¡˜ -> æÀ∂˜¿∫ external_if_send_sql()∑Œ ∞¸∏Æ
/*
	// 20130131 dgm ??¡§?? ¡æ?? ?? ???? ??¡¶?? ?»µ?...
	FILE    *fp;
	char    szErrFile[128], szCommand[128];
	sprintf(szErrFile, "/home/mcpas/cfg/ingw_lbs.err");
	fp = fopen(szErrFile, "r");
	if (fp!=NULL)
	{   
		fclose(fp);
		ReleaseConnectAlarm();
	}
	sprintf(szErrFile, "/home/mcpas/cfg/ingw_lbs_recv.err");
	fp = fopen(szErrFile, "r");
	if (fp!=NULL)
	{
		fclose(fp);
		ReleaseLBSAlarm();
	}
*/
#else
	// ?◊±????? ???÷∞? ?÷æ?¿ª?? ?∏£¥?... ?œ¥? ??¡¶...
	ReleaseConnectAlarm();
#endif
#ifdef  JSON_INGW_MODE
	ReleaseINGWRecvAlarm();
#endif

    m_Ingw_map.clear(); //20250717

	m_IngwRecvEvent.setMutex(&m_IngwRecvMutex);//min
	m_IngwSendEvent.setMutex(&m_IngwSendMutex);//min

	m_session_info[0].index = 0;
	m_session_info[0].use = nUse1;
	m_session_info[0].type = BLOCK_SESSION;
	m_session_info[0].status = SESSION_CLOSE;
	strcpy(m_session_info[0].ip,serverAddr1);
	m_session_info[0].port = nPort1;

	m_session_info[1].index = 1;
	m_session_info[1].use = nUse2;
	m_session_info[1].type = BLOCK_SESSION;
	m_session_info[1].status = SESSION_CLOSE;
	strcpy(m_session_info[1].ip,serverAddr2);
	m_session_info[1].port = nPort2;

    setIngwSvcList();

	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
	m_nTimer_chk    =  nTimeOutTimer;
	m_nLbsTimer     =  nTimeoutLbs;
	m_nIngw_LBS_Gap = nGap;      // 20141107 LBS ??√ª ?? ?¿¥? ?Ãº??? ?? ?À∂? ?”∞Ë∞™	

	m_bReady = false;
	m_reg_flag = 0;
	m_hb_flag = 0;
	m_hb_chk_cnt = 0;
	m_sockfd = 0;
	
	m_ingw_msg_mgr.setASClientName(nAsName);
	setAsTid(asId);
	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER:: Client Name = %s, InitAsTid = %d, MaxAsTid = %d\n",m_ingw_msg_mgr.getASClientName(),getInitAsTid(),getMaxAsTid());

	pthread_create(&m_TimerThread, NULL, &ingw_timer_thread, (void*)this);
	pthread_detach(m_TimerThread);
	pthread_create(&m_DispatchThread, NULL, &ingw_dispatch_thread, (void*)this);
	pthread_detach(m_DispatchThread);
	pthread_create(&m_SelectThread, NULL, &ingw_fp_select_thread, (void*)this);
	pthread_detach(m_SelectThread);
	pthread_create(&m_RecvAckThread, NULL, &ingw_recv_ack_thread, (void*)this);
	pthread_detach(m_RecvAckThread);
	pthread_create(&m_HAChkThread, NULL, &ingw_ha_check_thread, (void*)this);
	pthread_detach(m_HAChkThread);
	pthread_create(&m_AliveChkThread, NULL, &ingw_session_thread, (void*)this);
	pthread_detach(m_AliveChkThread);
#ifdef  JSON_INGW_MODE
	pthread_create(&m_DBIfThread, NULL, &ingw_ppdb_stat_thread, (void*)this);
	pthread_detach(m_DBIfThread);
#endif
	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER:: AliveTimer = [%d], AliveLimit = [%d], ConnectTimer = [%d], TimeOutTimer = [%d]\n",m_nAliveTimer,m_nAliveLimit,m_nConnectTimer,m_nTimer_chk);
	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER:: InitSession() End...\n");

    //20230602 sangchul : ingw status check
    int side = 0, i;
    char szName[10 + 1];
    memset(szName, 0x00, sizeof(szName));
    if(g_nSelfId == 0 ) side = 106;
    else  side = 206;

    external_if_send_sql(0, side, "", "", 0, 0 , "");

    m_nExternalInsertFlag = true;
    for(i = 0; i < MAX_INGW_SESSION_CNT; i++){
        if(m_session_info[i].use == 1) {
            sprintf(szName, "INGW %d", i+1);
            external_if_send_sql(1, side, szName, m_session_info[i].ip, m_session_info[i].port , 0, "INGW");
        }
    }
}

int INGW_MS_MANAGER::SendMessage(char* az_hdr, char* az_data,int an_msg_type)
{
	int ln_ret;
	char* lz_index;
	char* lz_etx;
	char lz_str_cmd[64];
	INGW_MSG *ln_new_msg;
	SAM_HEAD *lxp_hdr = (SAM_HEAD*)az_hdr;

	if (!m_bReady)
	{
		logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER::SendMessage() Skip  because INGW_MS_MANAGER not ready... [flag:%d]\n",m_bReady);
		return -1;
	}

	ln_new_msg = new INGW_MSG;
	memset(ln_new_msg, 0x00, sizeof(INGW_MSG));

	ln_new_msg->board = lxp_hdr->board;
	ln_new_msg->channel = lxp_hdr->channel;
	ln_new_msg->callid = lxp_hdr->callid;
	strncpy(ln_new_msg->data,az_data,strlen(az_data));

	ln_new_msg->nType = getIngwCmdType(an_msg_type);

	logprintf(DEBUG_LEVEL1, "INGW_JSON_MANAGER:: Push Msg Type = %d  (board=%d, channel=%d, callid=%d, az_data=%s)\n",
			an_msg_type, ln_new_msg->board, ln_new_msg->channel,ln_new_msg->callid,az_data);

	m_QueueLock.lock();
	m_MsgQueue.push((long)ln_new_msg);
	m_QueueLock.unlock();


	//	m_IngwSendMutex.lock();//minwoo
	//       m_IngwSendEvent.signal();//minwoo
	//       m_IngwSendMutex.unlock();//minwoo


	return 0;
}
int INGW_MS_MANAGER::Session_Thread()//NEW FUNCION
{
	int idx;
	int ln_ret;
	time_t ln_tdiff;
	struct timespec lx_tcurr;
	INGW_MSG *lxp_new_msg;
	INGW_SESSION_INFO *lxp_session_info;

    //20230602 sangchul : ingw status check
    int side = 0, i;
    char szName[10 + 1];
    memset(szName, 0x00, sizeof(szName));
    if(g_nSelfId == 0 ) side = 106;
    else  side = 206;

	while(true)
	{
		clock_gettime(CLOCK_MONOTONIC, &lx_tcurr);
		m_IngwSessionMutex.lock();
		for(idx = 0; idx < MAX_INGW_SESSION_CNT; idx++)
		{
			lxp_session_info = &m_session_info[idx];
            if(lxp_session_info->use != SESSION_USE)
				continue;

			if(lxp_session_info->status == SESSION_CLOSE)
			{
				if (g_nHA_State != HA_Active){
					usleep(1000*1000);
					continue;
                }
                //20230601 sangchul add
                sprintf(szName, "INGW %d", idx+1); 
                external_if_send_sql(2, side, szName, lxp_session_info->ip, lxp_session_info->port , 0, "INGW");

				ln_ret = InitSocket(lxp_session_info);
				if(ln_ret < 0)
				{
					usleep(1000*1000);
					continue;
				}
			}
			else if(lxp_session_info->status == SESSION_CONNECT)
			{
				if (g_nHA_State != HA_Active)
				{
					sessionClose(lxp_session_info->socket);
					continue;
				}
				if(lxp_session_info->hb_stime == 0)
				{
					lxp_new_msg = new INGW_MSG;
					lxp_session_info->hb_stime = lx_tcurr.tv_sec;
					lxp_session_info->hb_retry_cnt++;

					lxp_new_msg->session_index = lxp_session_info->index;
					lxp_new_msg->nType = GW2_HEARTBEAT_MSG;
					m_QueueLock.lock();
					m_MsgQueue.push((long)lxp_new_msg);
					m_QueueLock.unlock();
                    //20230601 sangchul add
                    sprintf(szName, "INGW %d", idx+1);
                    external_if_send_sql(2, side, szName, lxp_session_info->ip, lxp_session_info->port , 1, "INGW");

				}
				else
				{
					ln_tdiff = lx_tcurr.tv_sec - lxp_session_info->hb_stime;
					if(ln_tdiff >= m_nAliveTimer)
					{
						if(lxp_session_info->hb_etime != 0)
						{
							lxp_session_info->hb_etime = 0;
							lxp_session_info->hb_retry_cnt = 0;
						}
						else
						{
							delIngwMsg(HB_MSG_TID+lxp_session_info->index);
						}
						lxp_session_info->hb_stime = lx_tcurr.tv_sec;
						lxp_session_info->hb_retry_cnt++;
						if(lxp_session_info->hb_retry_cnt >= m_nAliveLimit)
						{
							logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] Heartbeat Retry Limit(%d) exceed\n",idx, m_nAliveLimit);
							sessionClose(lxp_session_info->socket);
							continue;
						}
						logprintf(DEBUG_INFO,"INGW_JSON_MANAGER::Session[%d] Heartbeat Request(count:%d)\n",idx,lxp_session_info->hb_retry_cnt);
						lxp_new_msg = new INGW_MSG;
						lxp_new_msg->session_index = lxp_session_info->index;
						lxp_new_msg->nType = GW2_HEARTBEAT_MSG;
						m_QueueLock.lock();
						m_MsgQueue.push((long)lxp_new_msg);
						m_QueueLock.unlock();
                        //20230601 sangchul add
                        external_if_send_sql(2, side, szName, lxp_session_info->ip, lxp_session_info->port , 1, "INGW");
					}
				}
			}
		}
		m_IngwSessionMutex.unlock();
		usleep(1000*500);
	}
	return 0;
}

int INGW_MS_MANAGER::Dispatch_Thread()
{
	int m_pMsg_id;
	bool bEmpty;
	time_t aTime;
//	INGW_MSG *lxp_temp;
	INGW_MSG *lxp_ingw_msg;

	logprintf(DEBUG_INFO,"INGW_JSON_MANAGER::Dispatch_Thread started...\n");

	while(true)
	{
		//	m_IngwSendEvent.wait();//minwoo
		m_QueueLock.lock();
		bEmpty = m_MsgQueue.empty();
		m_QueueLock.unlock();
		if (!bEmpty)
		{
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Dispatching Msg Queue size = %d\n",m_MsgQueue.size());

			m_QueueLock.lock();
//			lxp_temp = (INGW_MSG*)m_MsgQueue.front();			
			lxp_ingw_msg = (INGW_MSG*)m_MsgQueue.front();			
			m_MsgQueue.pop();
			m_QueueLock.unlock();

			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::Dispatching Msg Queue Pop INGW Msg : type= %d ,  call id= %d, board = %d , channel = %d\n",
					lxp_ingw_msg->nType, lxp_ingw_msg->callid,lxp_ingw_msg->board,lxp_ingw_msg->channel);

			SendMsg(lxp_ingw_msg);
		}
		usleep(100);//minwoo
	}
	return 0;
}



int INGW_MS_MANAGER::Select_Thread()
{
	INGW_QUEUE_MSG* lxp_queue;
	fd_set la_fds, la_rfds,la_wfds, la_efds;
	struct timeval timeout;
	struct timeval* pttimeout = &timeout;

	int ln_max_fd, ln_fd;
	int ln_fdset_cnt;
	int i,j;
	int ln_sock_ret, ln_sel_ret;
	int ln_timeout;

	char lz_sock_read_buf[MAX_RECV_BUF_SIZE];	

	sleep(2);
	logprintf(DEBUG_INFO,"INGW_JSON_MANAGER:: Select_Thread started...\n");

	ln_timeout = 10 * 1000;

	while(true)
	{
		ln_max_fd = ln_fd = ln_fdset_cnt = 0;
		FD_ZERO( &la_fds );

		for(i=0; i < MAX_INGW_SESSION_CNT ; i++){
            if(m_session_info[i].use != SESSION_USE) continue;
			ln_fd = m_session_info[i].socket;
			if(ln_fd <=0) continue;
			if(m_session_info[i].status == SESSION_CLOSE) continue;
			FD_SET(ln_fd, &la_fds );
			if(ln_max_fd < ln_fd) ln_max_fd = ln_fd;
			ln_fdset_cnt++;
		}
		if(ln_fdset_cnt==0){ usleep(100 * 1000); continue; }

		timeout.tv_sec = ln_timeout / 1000;
		timeout.tv_usec = (ln_timeout % 1000) * 1000;

		la_rfds = la_wfds = la_efds = la_fds;
		ln_sel_ret = select( ln_max_fd + 1, &la_rfds, NULL, &la_efds, pttimeout );
		if(ln_sel_ret < 0){ sleep(1); continue;}
		else if( ln_sel_ret == 0){ continue; }

		for( i = 1; i <= ln_max_fd; i++){
			if(FD_ISSET(i,&la_rfds)){
				memset(lz_sock_read_buf,0x00,sizeof(lz_sock_read_buf));

				ln_sock_ret = readSocketFd(i, lz_sock_read_buf,(INGW_FP_HEADER_SIZE-4));
				if(ln_sock_ret == 0){
					continue;
				}
				else if(ln_sock_ret < 0){
					logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER:: Fail to read data!!!\n");
					socketClose(i);
				}
				else{
					//lz_temp_buf = new char[1024];
					lxp_queue = new INGW_QUEUE_MSG;
					lxp_queue->fd = i;
					memcpy(lxp_queue->buffer,lz_sock_read_buf,sizeof(lz_sock_read_buf));
                    //20221130 
					logprintf(DEBUG_LEVEL3, "INGW_JSON_MANAGER:: Push Rcve Queue!!!\n");

					m_RecvQueueLock.lock();
					m_RecvQueue.push((long)lxp_queue);
					m_RecvQueueLock.unlock();

					//		m_IngwRecvMutex.lock(); //minwoo
					//                    m_IngwRecvEvent.signal();//minwoo
					//                    m_IngwRecvMutex.unlock();//minwoo

					g_rqueue_push_cnt=g_rqueue_push_cnt+1;//080 ?◊Ω?∆Æ ????

				}
			}//fd_isset
			else if( FD_ISSET( i, &la_efds) ) {
				logprintf(DEBUG_ERROR, "INGW_JSON_MANAGER:: Read Data Exception[fd:%d]\n",i);
				socketClose(i);
			}
		}//for
	}
	return 0;
}
#ifdef  JSON_INGW_MODE
int INGW_MS_MANAGER::DBIf_Thread()
{
    int     nInCnt, nOutCnt, nSuccCnt, nTimeoutCnt, nErrorCnt;
    int     TotalinCnt = 0, TotaloutCnt = 0, TotalSuccCnt = 0, TotalTimeout = 0, TotalError = 0; //5∫– ≈Î∞Ë ∫Øºˆ
    int     nRate = 0;

    while(true)
    {
        if (g_nHA_State == HA_Active)
        {
            //20230601 sangchul add
            if(m_nExternalInsertFlag == false) { 
                m_nExternalInsertFlag = true;
                int side = 0, i;
                char szName[10 + 1];
                memset(szName, 0x00, sizeof(szName));
                if(g_nSelfId == 0 ) side = 106;
                else  side = 206;


                for(i = 0; i < MAX_INGW_SESSION_CNT; i++){
                    if(m_session_info[i].use == 1) {
                        sprintf(szName, "INGW %d", i+1);
                        external_if_send_sql(1, side, szName, m_session_info[i].ip, m_session_info[i].port , 0, "INGW");
                    }
                }
            }
            if( time(NULL)%5 == 0 )
            {
                INGWLock();
                nInCnt      = m_nINGWInCnt;
                nOutCnt     = m_nINGWOutCnt;
                nSuccCnt    = m_nSuccCnt;
                nTimeoutCnt = m_nTimeoutCnt;
                nErrorCnt   = m_nErrorCnt;

                m_nINGWInCnt    = 0;
                m_nINGWOutCnt   = 0;
                m_nSuccCnt      = 0;
                m_nTimeoutCnt   = 0;
                m_nErrorCnt     = 0;
                INGWUnlock();

                TotalinCnt      = TotalinCnt + nInCnt;
                TotaloutCnt     = TotaloutCnt + nOutCnt;
                TotalSuccCnt    = TotalSuccCnt + nSuccCnt;
                TotalTimeout    = TotalTimeout + nTimeoutCnt;
                TotalError      = TotalError + nErrorCnt;

                if (m_nAlarmThreshold != 0)
                {
                    if (nOutCnt == 0)
                    {
                      
                        if (m_bRateAlarmFlag)
                            ReleaseINGWRecvAlarm();
                    }
                    else
                    {
                        nRate = (nTimeoutCnt+nErrorCnt) * 100 / nOutCnt;
                        logprintf(DEBUG_LEVEL2, "INGW_MANAGER::DBIf_Thread() Fail-Rate = (%d + %d) * 100 / %d =  %d\n", nTimeoutCnt, nErrorCnt, nOutCnt, nRate);
                        if ( nRate > m_nAlarmThreshold) // Ω«∆–∑¸¿Ã ¿”∞Ë∞™ ¿ÃªÛ¿œ ∞ÊøÏ
                        {
                           
                            if (!m_bRateAlarmFlag)
                                RegisterINGWRecvAlarm(nRate);
                        }
                        else
                        {
                          
                            if (m_bRateAlarmFlag)
                                ReleaseINGWRecvAlarm();
                        }
                    }
                }

                if(time(NULL)%300 == 0)
                {
                    UpdateTraffic5min(g_nASId, "PREPAY", TotaloutCnt, TotalinCnt, m_bAlarmFlag?1:0, TotalSuccCnt, TotalTimeout, TotalError);
                    TotalinCnt = TotaloutCnt = TotalSuccCnt = TotalTimeout = TotalError = 0;
                }
                UpdateTraffic(g_nASId, "PREPAY", nOutCnt, nInCnt, m_bAlarmFlag?1:0);
            }
        }
        else    // Active->Standby ¿Œ∞ÊøÏ ¿Âæ÷ «ÿ¡¶...
        {
            if (m_bRateAlarmFlag)
                ReleaseINGWRecvAlarm();

            //20230602 sangchul : ingw status check
            if(m_nExternalInsertFlag == true) { 
                int side = 0;
                if(g_nSelfId == 0 ) side = 106;
                else  side = 206;

                external_if_send_sql(0, side, "", "", 0, 0 , "");
                m_nExternalInsertFlag = false;
            }

        }
        sleep(1);
    }

    return(0);
}
#endif

int  INGW_MS_MANAGER::RecvAck()
{
	bool lb_empty;
	int  ln_ingw_body_size;
	INGW_QUEUE_MSG *lxp_recv_queue;
	char lz_ingw_cmd[17],lz_ingw_svc[17],lz_ingw_client[17],lz_ingw_size[17];
	char lz_ingw_msg_buf[MAX_RECV_BUF_SIZE],lz_ingw_body_buf[MAX_RECV_BUF_SIZE];
	char lc_hb_type;
	LLONG_INT ln_tid;
	int ln_ret,ln_head_len;
	int ln_sess_idx;
	short ln_board,ln_channel;
	unsigned int ln_callid;
	SAM_HEAD lx_sam_msg_head;
	INGW_MSG *lxp_uningw_msg;

	char lz_send_buf[256];	

	INGW_FP_HEADER lx_ingw_header;
	INGW_MSG      *lxp_ingw_msg;
	INGW_COMM_BODY lxp_comm_body;

	while(true)
	{ 
		//		m_IngwRecvEvent.wait();/minwoo
		m_RecvQueueLock.lock();
		lb_empty = m_RecvQueue.empty();
		m_RecvQueueLock.unlock();

		if (!lb_empty)
		{
			m_RecvQueueLock.lock();
			lxp_recv_queue = (INGW_QUEUE_MSG*)m_RecvQueue.front();
			m_RecvQueue.pop();
			m_RecvQueueLock.unlock();
            //20221130
			logprintf(DEBUG_LEVEL3, "INGW_JSON_MANAGER:: Pop Rcve Queue!!!\n");

			g_recv_ingw_cnt=g_recv_ingw_cnt+1;//080 ?◊Ω?∆Æ ????

			memset(lz_ingw_cmd,0x00,sizeof(lz_ingw_cmd));
			memset(lz_ingw_svc,0x00,sizeof(lz_ingw_svc));
			memset(lz_ingw_client,0x00,sizeof(lz_ingw_client));
			memset(&lx_ingw_header,0x00,sizeof(lx_ingw_header));
			memset(lz_ingw_msg_buf,0x00,sizeof(lz_ingw_msg_buf));
			memcpy(lz_ingw_msg_buf,lxp_recv_queue->buffer,MAX_RECV_BUF_SIZE);

			m_ingw_msg_mgr.getRespHeaderMsg(lz_ingw_msg_buf,&lx_ingw_header);
			strcpy(lz_ingw_cmd,lx_ingw_header.cmd);
			strcpy(lz_ingw_svc,lx_ingw_header.svc_name);
			strcpy(lz_ingw_client,lx_ingw_header.client);
			
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: [FD:%d]Read Message\n %s\n",lxp_recv_queue->fd, lz_ingw_msg_buf);
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: [Header Info] Cmd = %s, Svc(REQ:Client) = %s, Client(REQ:Svc) = %s\n", lx_ingw_header.cmd,lx_ingw_header.svc_name,lx_ingw_header.client);


			memset(lz_ingw_size,0x00,sizeof(lz_ingw_size));
			memset(lz_ingw_body_buf,0x00,sizeof(lz_ingw_body_buf));

			strcpy(lz_ingw_size,lx_ingw_header.body_size);
			ln_ingw_body_size = atoi((char *)lz_ingw_size);

			if(ln_ingw_body_size > 0)
			{
				 memcpy(lz_ingw_body_buf,lz_ingw_msg_buf+(INGW_FP_HEADER_SIZE-4),ln_ingw_body_size);
			}

			if(!strcmp(lz_ingw_cmd, INGW_SERVICE_REG_OK))
			{
				ln_sess_idx = getSessionIndex(lxp_recv_queue->fd);

				if(ln_sess_idx >= 0)
				{ 
					lxp_ingw_msg = getFindIngwMsg(REG_MSG_TID+ln_sess_idx);
					logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER: Find Session = %d\n",ln_sess_idx);
					if(!lxp_ingw_msg)
					{
						Event_Display(MSG_RECV_EVENT,LBS_MSG_FIND_ERR);
					}
					else
					{
						logprintf(DEBUG_INFO,"INGW_JSON_MANAGER: Session[%d] Login Success\n",ln_sess_idx);
                        if(ln_ingw_body_size > 0)
						{
						    m_ingw_msg_mgr.getRespHBBodyMsg(lz_ingw_body_buf,"Status",&lc_hb_type);
                            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Session[%d] Heartbeat Response(Type: '%c' )\n",ln_sess_idx,lc_hb_type);
                            setSessionHbStatus(ln_sess_idx,lc_hb_type);
                            setIngwSvcStatus(ln_sess_idx,lz_ingw_body_buf);
                        }
                        else
						{
							setIngwAllSvcDefaultStatus(ln_sess_idx);
						}
						setSessionStatus(ln_sess_idx, SESSION_CONNECT);
                        
						m_bReady = true;
						if (m_bAlarmFlag)
						{
							ReleaseConnectAlarm();
						}

						Event_Display(MSG_RECV_EVENT,REG_MSG_RES_OK);
						delete lxp_ingw_msg;//MIN 20161208 ADD
					}
				}
			}
			else if(!strcmp(lz_ingw_cmd, INGW_SERVICE_REG_ERR))
			{
				Event_Display(MSG_RECV_EVENT,REG_MSG_RES_ERR);
				ln_sess_idx = getSessionIndex(lxp_recv_queue->fd);
				if(ln_sess_idx >= 0)
				{
					logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER: Session[%d] Login Fail\n",ln_sess_idx);
					socketClose(lxp_recv_queue->fd);
				}
			}			
			else if(!strcmp(lz_ingw_cmd, INGW_HEARTBEAT_REQ_RES))
			{
				ln_sess_idx = getSessionIndex(lxp_recv_queue->fd);
				if(ln_sess_idx >= 0)
				{
					lxp_ingw_msg = getFindIngwMsg(HB_MSG_TID+ln_sess_idx);
					if(!lxp_ingw_msg)
					{
						Event_Display(MSG_RECV_EVENT,LBS_MSG_FIND_ERR);
					}
					else
					{
                        if(ln_ingw_body_size > 0)
						{
						    m_ingw_msg_mgr.getRespHBBodyMsg(lz_ingw_body_buf,"Status",&lc_hb_type);
						    Event_Display(MSG_RECV_EVENT,HEARTBEAT_MSG_RES);
						    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Session[%d] Heartbeat Response(Type: '%c' )\n",ln_sess_idx,lc_hb_type);
						    setSessionHbStatus(ln_sess_idx,lc_hb_type);
						    setIngwSvcStatus(ln_sess_idx,lz_ingw_body_buf);
                        }
                        else
						{
							setIngwAllSvcDefaultStatus(ln_sess_idx);
						}
						delete lxp_ingw_msg;//MIN 20161208 ADD
					}
				}
			}
			else if(!strcmp(lz_ingw_cmd, INGW_SVC_INFO_REQ_RES))
			{
				if(!strcmp(lz_ingw_svc, INGW_SVC_LBS))
				{
					Event_Display(MSG_RECV_EVENT,LBS_SEND_MSG_RES);
					sendRespLBSMsg(lz_ingw_body_buf);				
				}
				else if(!strcmp(lz_ingw_client,INGW_SVC_PB) || !strcmp(lz_ingw_svc,INGW_SVC_PB))
				{
					analysisReqReroutingMsg(&lx_ingw_header, lz_ingw_body_buf);	
				}
				else if(!strcmp(lz_ingw_svc,INGW_SVC_ARSGW))
				{
					analysisArsgwMsg(&lx_ingw_header,lz_ingw_body_buf);	
				}
				else if(!strcmp(lz_ingw_client,INGW_SVC_ARSGW))
				{
					analysisArsgwMsg(&lx_ingw_header,lz_ingw_body_buf);
				}
				else if(!strcmp(lz_ingw_svc,INGW_SVC_SR))
				{
					analysisSrMsg(lz_ingw_body_buf);
				}
				else if(!strcmp(lz_ingw_svc,INGW_SVC_VD))
				{
					analysisVDSMsg(lz_ingw_body_buf);
				}
				else if(!strcmp(lz_ingw_svc,INGW_SVC_INFE))
				{
					analysisINFEMsg(lxp_recv_queue->fd,lz_ingw_body_buf);
				}
				else if(!strcmp(lz_ingw_svc,INGW_SVC_VACCINE)) // 20220110 VACCINE PASS add
				{ 
                    Event_Display(MSG_RECV_EVENT,VACCINE_SEND_MSG_RES);
					sendRespVACCINEMsg(lz_ingw_body_buf);				
				}
                else if(!strcmp(lz_ingw_svc,INGW_SVC_SMALLORDER)) // 20220126 SMALLORDER add 
				{ 
                    Event_Display(MSG_RECV_EVENT,SMALLORDER_SEND_MSG_RES);
                    sendRespSMALLORDERMsg(lz_ingw_body_buf);
                }
                else if(!strcmp(lz_ingw_svc,INGW_SVC_CALLPAY)) // 2022930 CALLPAY add 
				{ 
                    Event_Display(MSG_RECV_EVENT,CALLPAY_SEND_MSG_RES);
                    sendRespCALLPAYMsg(lz_ingw_body_buf);
                }
#ifdef  JSON_INGW_MODE
				else if(!strcmp(lz_ingw_svc,INGW_SVC_PPDB))
				{
					sendRespPPDBMsg(lz_ingw_body_buf);
				}
#endif
				else
				{
					logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER: Command:[%s] - Unkown Service Name[%s]!!!\n",INGW_SVC_INFO_REQ_RES,lz_ingw_svc);
					logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER: [%s]\n",lz_ingw_body_buf);
				}
			}
			else{ }
			delete lxp_recv_queue;
		}//if(!lb_empty)

		usleep(100);//minwoo
	}//while()
	return 0;
}

void INGW_MS_MANAGER::sendTimeoutMsg(INGW_MSG *axp_ingw_msg)
{
	int ln_head_len = 0;
	int ln_ret;
	short ln_board,ln_channel;
	unsigned int ln_callid;
	LLONG_INT ln_tid;

	INGW_MSG      *lxp_ingw_msg;
	SAM_HEAD      lx_sam_msg_head;

	char lz_send_buf[256];


	memset(lz_send_buf,0x00,sizeof(lz_send_buf));
	memset(&lx_sam_msg_head,0x00,sizeof(SAM_HEAD));


	ln_board = axp_ingw_msg->board;
	ln_channel = axp_ingw_msg->channel;
	ln_callid = axp_ingw_msg->callid;

	if(ln_board >=0 && ln_channel >=0){
		lx_sam_msg_head.id = EVENT_EXT_CALL;
		lx_sam_msg_head.board = ln_board;
		lx_sam_msg_head.channel = ln_channel;
		lx_sam_msg_head.callid = ln_callid;

		ln_head_len = sizeof(SAM_HEAD);
		memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 17, PARAM_ETX);
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER: Timeout Response Message(bd:%d, ch:%d)\n",ln_board,ln_channel);
		msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
	}

}
#ifdef  JSON_INGW_MODE
void INGW_MS_MANAGER::sendTimeoutPPDBMsg(INGW_MSG *axp_ingw_msg) 
{
    int ln_head_len = 0;
    int ln_ret;
    short ln_board,ln_channel;
    unsigned int ln_callid;
    LLONG_INT ln_tid;

    INGW_MSG      *lxp_ingw_msg;
    SAM_HEAD      lx_sam_msg_head;

    char lz_send_buf[256];


    memset(lz_send_buf,0x00,sizeof(lz_send_buf));
    memset(&lx_sam_msg_head,0x00,sizeof(SAM_HEAD));


    ln_board = axp_ingw_msg->board;
    ln_channel = axp_ingw_msg->channel;
    ln_callid = axp_ingw_msg->callid;

    if(ln_board >=0 && ln_channel >=0){
        lx_sam_msg_head.id = EVENT_EXT_CALL;
        lx_sam_msg_head.board = ln_board;
        lx_sam_msg_head.channel = ln_channel;
        lx_sam_msg_head.callid = ln_callid;

        ln_head_len = sizeof(SAM_HEAD);
        memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

        ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 90, PARAM_ETX);
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER: Timeout Response Message(bd:%d, ch:%d)\n",ln_board,ln_channel);
        msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
    }

}
#endif

void INGW_MS_MANAGER::analysisArsgwMsg(INGW_FP_HEADER *axp_ingw_header,char *az_ingw_body)
{
	int ln_arsgw_type;
	int ln_as_tid;
	LLONG_INT ln_tid;
	int ln_result,ln_head_len;
	short ln_board,ln_channel;
	unsigned int ln_callid;
	SAM_HEAD lx_sam_msg_head;
	INGW_MSG *lxp_ingw_msg;
	INGW_ARSGW_MGR* lxp_ingw_arsgw_msg;
	INGW_COMM_BODY lx_comm_body;
	RES_INGW_ARSGW lx_res_ingw_arsgw;
	REQ_INGW_ARSGW lx_req_ingw_arsgw;

	char lz_send_buf[256];
	char *lz_req_client,*lz_res_client;

	lz_req_client = axp_ingw_header->svc_name;
	lz_res_client = axp_ingw_header->client;


	memset(&lx_comm_body,0x00,INGW_COMM_BODY_SIZE);
	memset(&lx_res_ingw_arsgw,0x00,RES_INGW_ARSGW_SIZE);
	memset(&lx_req_ingw_arsgw,0x00,REQ_INGW_ARSGW_SIZE);
	memset(&lx_sam_msg_head,0x00,sizeof(SAM_HEAD));
	memset(lz_send_buf,0x00,sizeof(lz_send_buf));

	ln_arsgw_type = m_ingw_msg_mgr.getCmdARSGWBodyMsg(az_ingw_body);

	if(ln_arsgw_type == CMD_ARSGW_KEEP){
		Event_Display(MSG_RECV_EVENT,ARSGW_KEEP_SEND_MSG_RES);
		ln_result = m_ingw_msg_mgr.getArsgwTransBodyMsg(az_ingw_body,&lx_comm_body,&lx_res_ingw_arsgw);
		if(ln_result < 0){
			Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
			return;
		}
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ===========CMD_ARSGW_KEEP BODY PARSING============\n");	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Svc: %lld, Tid: %lld, Seq: %lld, Result: %lld\n",lx_comm_body.svc,lx_comm_body.tid,lx_comm_body.seq,lx_comm_body.result);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Cmd: %d, As Tid: %d\n",lx_res_ingw_arsgw.Cmd,lx_res_ingw_arsgw.AsTid);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================================================\n");	

		ln_tid = lx_comm_body.tid;
		lxp_ingw_msg = getFindIngwMsg(ln_tid);
		if(!lxp_ingw_msg){
			Event_Display(MSG_RECV_EVENT,ARSGW_KEEP_MSG_FIND_ERR);
			return;
		}

		ln_board = lxp_ingw_msg->board;
		ln_channel = lxp_ingw_msg->channel;
		ln_callid = lxp_ingw_msg->callid;

		if(ln_board >=0 && ln_channel >=0){
			lx_sam_msg_head.id = EVENT_EXT_CALL;
			lx_sam_msg_head.board = ln_board;
			lx_sam_msg_head.channel = ln_channel;
			lx_sam_msg_head.callid = ln_callid;

			ln_head_len = sizeof(SAM_HEAD);
			memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

			if(lx_comm_body.result != 0){
				//	ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: CMD_ARSGW_KEEP FAILED\n");
			}
			else{

				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "astid", PARAM_STX, lx_res_ingw_arsgw.AsTid, PARAM_ETX);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBus Msg = [%s]\n",lz_send_buf+sizeof(SAM_HEAD));
//				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBus Msg 1#Len = %d\n",ln_head_len);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBus Msg = [%s]\n",lz_send_buf+sizeof(SAM_HEAD)+17);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: CMD_ARSGW_KEEP SUCCESS\n");                
			}
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBus Msg Len = %d,Msg = [%s]\n",ln_head_len,lz_send_buf+sizeof(SAM_HEAD));
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: CMD_ARSGW_KEEP Send!!! board = %d, channel = %d, callid = %d\n",ln_board,ln_channel,ln_callid);
			msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);

			delete lxp_ingw_msg;
			Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);

			g_xbus_sned_cnt=g_xbus_sned_cnt+1;//080 ?◊Ω?∆Æ ????

		}
		else{
			delete lxp_ingw_msg;
			Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
		}			


	}
	else if(ln_arsgw_type == CMD_ARSGW_EXIT){
		Event_Display(MSG_RECV_EVENT,ARSGW_EXIT_SEND_MSG_RES);
		ln_result = m_ingw_msg_mgr.getArsgwTransBodyMsg(az_ingw_body,&lx_comm_body,&lx_res_ingw_arsgw);
		if(ln_result < 0){
			Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
			return;
		}

		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ===========CMD_ARSGW_EXIT BODY PARSING============\n");
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Svc: %lld, Tid: %lld, Seq: %lld, Result: %lld\n",lx_comm_body.svc,lx_comm_body.tid,lx_comm_body.seq,lx_comm_body.result);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Cmd: %d, As Tid: %d\n",lx_res_ingw_arsgw.Cmd,lx_res_ingw_arsgw.AsTid);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================================================\n");

		ln_tid = lx_comm_body.tid;
		lxp_ingw_msg = getFindIngwMsg(ln_tid);
		if(!lxp_ingw_msg){
			Event_Display(MSG_RECV_EVENT,ARSGW_EXIT_MSG_FIND_ERR);
			return;
		}

		ln_board = lxp_ingw_msg->board;
		ln_channel = lxp_ingw_msg->channel;
		ln_callid = lxp_ingw_msg->callid;

		if(ln_board >=0 && ln_channel >=0){
			lx_sam_msg_head.id = EVENT_EXT_CALL;
			lx_sam_msg_head.board = ln_board;
			lx_sam_msg_head.channel = ln_channel;
			lx_sam_msg_head.callid = ln_callid;

			ln_head_len = sizeof(SAM_HEAD);
			memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

			if(lx_comm_body.result != 0){
				// ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);
			}
			else{
				//	if(lx_comm_body.result == 0)lx_comm_body.result=200;
				//ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "astid", PARAM_STX, lx_res_ingw_arsgw.AsTid, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);

			}
			msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: CMD_ARSGW_EXIT Send!!! board = %d, channel = %d, callid = %d\n",ln_board,ln_channel,ln_callid);
			delete lxp_ingw_msg;
			Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);
			g_xbus_sned_cnt=g_xbus_sned_cnt+1;//080 ?◊Ω?∆Æ ????

		}
		else{
			delete lxp_ingw_msg;
			Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
		}

	}
	else if(ln_arsgw_type == CMD_ARSGW){

		Event_Display(MSG_RECV_EVENT,ARSGW_REQ_RECV_MSG);

		ln_result = m_ingw_msg_mgr.getArsgwReqBodyMsg(az_ingw_body,&lx_comm_body,&lx_req_ingw_arsgw);
		if(ln_result < 0){
			Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
			return;
		}

		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ===========CMD_ARSGW BODY PARSING============\n");
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Svc: %lld, Tid: %lld, Seq: %lld, Result: %lld\n",lx_comm_body.svc,lx_comm_body.tid,lx_comm_body.seq,lx_comm_body.result);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Cmd        = %d\n",lx_req_ingw_arsgw.Cmd);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Calling    = %s\n",lx_req_ingw_arsgw.Calling);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Called     = %s\n",lx_req_ingw_arsgw.Called);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Subscriber = %s\n",lx_req_ingw_arsgw.Subscriber);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: PayCalling = %s\n",lx_req_ingw_arsgw.PayCalling);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: PayCalled  = %s\n",lx_req_ingw_arsgw.PayCalled);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: PayId      = %s\n",lx_req_ingw_arsgw.PayId);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: AsTid      = %d\n",lx_req_ingw_arsgw.AsTid);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: PaySvcKey  = %d\n",lx_req_ingw_arsgw.PaySvcKey);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================================================\n");

		ln_as_tid = lx_req_ingw_arsgw.AsTid;
/*		
				ln_result = checkClient(lz_res_client);
				if(ln_result < 0){
#ifdef DEBUG_INGW       
logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Incorrect Client[%s] Request\n",lz_res_client);
#else
printf("INGW_JSON_MANAGER:: Incorrect Client[%s] Request\n",lz_res_client);
#endif
putResMsgArsgwReq(ARSGW_SYS_ERR_CODE,ln_as_tid,lx_req_ingw_arsgw.PayId,lx_comm_body.tid);
return;
}
*/

		lxp_ingw_arsgw_msg = findArsgwMsgMap(ln_as_tid,lx_comm_body.tid);
		if(!lxp_ingw_arsgw_msg){
			Event_Display(MSG_RECV_EVENT, ARSGW_ASTID_FIND_ERR);
			putResMsgArsgwReq(ARSGW_NOT_FIND_CODE,ln_as_tid,lx_req_ingw_arsgw.PayId,lx_comm_body.tid);
			return;	
		}

		ln_board = lxp_ingw_arsgw_msg->board;
		ln_channel = lxp_ingw_arsgw_msg->channel;
		ln_callid = lxp_ingw_arsgw_msg->callid;

		if(ln_board >=0 && ln_channel >=0){
		lx_sam_msg_head.id = EVENT_EXT_CALL;
		lx_sam_msg_head.board = ln_board;
		lx_sam_msg_head.channel = ln_channel;
		lx_sam_msg_head.callid = ln_callid;

		ln_head_len = sizeof(SAM_HEAD);
		memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

		lx_comm_body.result=200;//????

		ln_head_len += sprintf(lz_send_buf+ln_head_len,EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Connect_Request", PARAM_ETX);
		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "event_code", PARAM_STX, 13058, PARAM_ETX);	
		// ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);
		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_comm_body.result, PARAM_ETX);
		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "astid", PARAM_STX, lx_req_ingw_arsgw.AsTid, PARAM_ETX);
		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "paycalling", PARAM_STX, lx_req_ingw_arsgw.PayCalling, PARAM_ETX);
		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "paycalled", PARAM_STX, lx_req_ingw_arsgw.PayCalled, PARAM_ETX);
		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "payid", PARAM_STX, lx_req_ingw_arsgw.PayId, PARAM_ETX);
		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "paysvckey", PARAM_STX, lx_req_ingw_arsgw.PaySvcKey, PARAM_ETX);

		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: CMD_ARSGW Send!!! board = %d, channel = %d, callid = %d\n",ln_board,ln_channel,ln_callid);
		msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
		//		delete lxp_ingw_arsgw_msg;	
		Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);

		//	putResMsgArsgwReq(ARSGW_SUCC_CODE,ln_as_tid,lx_req_ingw_arsgw.PayId,lx_comm_body.tid);//direct response msg send [200]
		delete lxp_ingw_arsgw_msg;	

		}
		else{
			delete lxp_ingw_arsgw_msg;
			Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
		}


	}
	else if(ln_arsgw_type == CMD_PB_REQ){
	//test
	// ReqChannelALLOC();
	return;	
	}
	else{
		printf("ERROR: exist arsgw message type!!!!\n");
	}


}

void INGW_MS_MANAGER::putResMsgArsgwReq(int an_result,int an_as_tid,char *az_pay_id,LLONG_INT an_tid)
{

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::Send Response Arsgw Message...\n");

	INGW_MSG *lxp_new_msg;

	lxp_new_msg = new INGW_MSG;
	memset(lxp_new_msg,0x00,sizeof(INGW_MSG));
	lxp_new_msg->nType = ARSGW_RES_SEND_MSG;

	sprintf(lxp_new_msg->data,"%d,%d,%s,%lld",an_result,an_as_tid,az_pay_id,an_tid);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Result=%lld, As Tid = %lld, Tid = %lld\n",an_result,an_as_tid,an_tid);

	m_QueueLock.lock();
	m_MsgQueue.push((long)lxp_new_msg);
	m_QueueLock.unlock();

	//        m_IngwSendMutex.lock();//minwoo
	//      m_IngwSendEvent.signal();//minwoo
	//    m_IngwSendMutex.unlock();//minwoo


	return;

}


void INGW_MS_MANAGER::sendRespLBSMsg(char *az_ingw_body)
{
	LLONG_INT ln_tid;
	int ln_head_len;
	int ln_ret;
	short ln_board,ln_channel;
	unsigned int ln_callid;

	char lz_send_buf[256];
	char lz_body_buf[MAX_RECV_BUF_SIZE];

	SAM_HEAD lx_sam_msg_head;
	INGW_MSG      *lxp_ingw_msg;
	INGW_COMM_BODY lx_ingw_comm_body;
	INGW_LBS_BODY  lx_ingw_lbs_body;

	memset(lz_send_buf,0x00,sizeof(lz_send_buf));
	memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
	memset(&lx_ingw_lbs_body,0x00,sizeof(INGW_LBS_BODY));
	memset(lz_body_buf,0x00,sizeof(lz_body_buf));

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Body Msg\n%s\n",az_ingw_body);

	ln_ret = m_ingw_msg_mgr.getRespLBSBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_ingw_lbs_body);
	if(ln_ret < 0){
		Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
		return;
	}
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================LBS RESPONSE MSG PARSING========================\n");
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: KtAreaCodeL1 = %s\n",lx_ingw_lbs_body.KtAreaCodeL1);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: KtAreaCodeL2 = %s\n",lx_ingw_lbs_body.KtAreaCodeL2);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: KtAreaCodeL3 = %s\n",lx_ingw_lbs_body.KtAreaCodeL3);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: KtAreaCodeL4 = %s\n",lx_ingw_lbs_body.KtAreaCodeL4);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: AreaCode = %s\n",lx_ingw_lbs_body.AreaCode);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Provider = %s\n",lx_ingw_lbs_body.Provider);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================LBS RESPONSE MSG PARSING END=====================\n");

	ln_tid = lx_ingw_comm_body.tid;
	lxp_ingw_msg = getFindIngwMsg(ln_tid);
	if(!lxp_ingw_msg){
		Event_Display(MSG_RECV_EVENT,LBS_MSG_FIND_ERR);		
		return;
	}	

	//////////////////////////////////////////
	ln_board = lxp_ingw_msg->board;
	ln_channel = lxp_ingw_msg->channel;
	ln_callid = lxp_ingw_msg->callid;

	if(ln_board >=0 && ln_channel >=0){
		lx_sam_msg_head.id = EVENT_EXT_CALL;
		lx_sam_msg_head.board = ln_board;
		lx_sam_msg_head.channel = ln_channel;
		lx_sam_msg_head.callid = ln_callid;

		ln_head_len = sizeof(SAM_HEAD);
		memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

		if(lx_ingw_comm_body.result != 0){
			//	ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
			Event_Display(MSG_RECV_EVENT,XBUS_SEND_ERR);
		}
		else{
			//	ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "ktareacodel1", PARAM_STX, lx_ingw_lbs_body.KtAreaCodeL1, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "ktareacodel2", PARAM_STX, lx_ingw_lbs_body.KtAreaCodeL2, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "ktareacodel3", PARAM_STX, lx_ingw_lbs_body.KtAreaCodeL3, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "ktareacodel4", PARAM_STX, lx_ingw_lbs_body.KtAreaCodeL4, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "areacode", PARAM_STX, lx_ingw_lbs_body.AreaCode, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "provider", PARAM_STX, lx_ingw_lbs_body.Provider, PARAM_ETX);
			msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
			Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);

		}	


	}
	else{
		Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
	}
#ifdef MNB_MODE    
	LBSLock();
	// 2011.08.24. CHIWOO  ???≈∑? ??¡§¿ª ¿ß?? ????
	m_nLBSInCnt++;

	//  m_nLBSMsgGap--;
	// if (m_nLBSMsgGap < 0)// 20150703  MIN ???…∏? ?????? ??√ª¿∏?? ????
	m_nLBSMsgGap = 0; 

	//    if (m_bLBSAlarmFlag)
	//        m_nLBSMsgGap = 0;   // ?¿¥? ?Ãº??? ???? ?? LBS ?¿¥? ?? ???? ??¡¶...

	LBSUnlock();
#endif

	delete lxp_ingw_msg;//min 1021
	return;	
	//2013.11.27 Ïó¨Í∏∞ ÍπåÏßÄ ÏßÑÌñâ
	//
	//	


}
// 20220110 VACCINEPASS add
void INGW_MS_MANAGER::sendRespVACCINEMsg(char *az_ingw_body)
{
    LLONG_INT ln_tid;
    int ln_head_len;
    int ln_ret;
    short ln_board,ln_channel;
    unsigned int ln_callid;
    
    char lz_send_buf[256];
    char lz_body_buf[MAX_RECV_BUF_SIZE];
    
    SAM_HEAD lx_sam_msg_head;
    INGW_MSG      *lxp_ingw_msg;
    INGW_COMM_BODY lx_ingw_comm_body;
    INGW_VACCINE_BODY  lx_ingw_VACCINE_body;

    memset(lz_send_buf,0x00,sizeof(lz_send_buf));
    memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
    memset(&lx_ingw_VACCINE_body,0x00,sizeof(INGW_VACCINE_BODY));
    memset(lz_body_buf,0x00,sizeof(lz_body_buf));
            
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Body Msg\n%s\n",az_ingw_body);
            
    ln_ret = m_ingw_msg_mgr.getRespVACCINEBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_ingw_VACCINE_body);
    if(ln_ret < 0){
        Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
        return;
    }
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================VACCINE RESPONSE MSG PARSING========================\n");
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Cmd          = %d\n",lx_ingw_VACCINE_body.Cmd);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Result       = %s\n",lx_ingw_VACCINE_body.Result);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ResultCode   = %s\n",lx_ingw_VACCINE_body.ResultCode);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================VACCINE RESPONSE MSG PARSING END=====================\n");

    ln_tid = lx_ingw_comm_body.tid;
    lxp_ingw_msg = getFindIngwMsg(ln_tid);
    if(!lxp_ingw_msg){
        Event_Display(MSG_RECV_EVENT,VACCINE_MSG_FIND_ERR);
        return;
    }

    //////////////////////////////////////////
    ln_board = lxp_ingw_msg->board;
    ln_channel = lxp_ingw_msg->channel;
    ln_callid = lxp_ingw_msg->callid;

    if(ln_board >=0 && ln_channel >=0){
        lx_sam_msg_head.id = EVENT_EXT_CALL;
        lx_sam_msg_head.board = ln_board;
        lx_sam_msg_head.channel = ln_channel;
        lx_sam_msg_head.callid = ln_callid;

        ln_head_len = sizeof(SAM_HEAD);
        memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

        if(lx_ingw_comm_body.result != 0){
            /*
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
            msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
            */
            Event_Display(MSG_RECV_EVENT,XBUS_SEND_ERR);
        }
        else{
            /*
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT,"resultcode",  PARAM_STX,  lx_ingw_comm_body.result, PARAM_ETX);
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "cmd",         PARAM_STX, lx_ingw_VACCINE_body.Cmd, PARAM_ETX);
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "result",      PARAM_STX, lx_ingw_VACCINE_body.Result, PARAM_ETX);
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "resultCode",  PARAM_STX, lx_ingw_VACCINE_body.ResultCode, PARAM_ETX);
            msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
            */
            Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);

        }
    }
    else{
        Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
    }
    delete lxp_ingw_msg;//min 1021
    return;
}
// 20220126 SMALLORDER add
void INGW_MS_MANAGER::sendRespSMALLORDERMsg(char *az_ingw_body)
{
    LLONG_INT ln_tid;
    int ln_head_len;
    int ln_ret;
    short ln_board,ln_channel;
    unsigned int ln_callid;

    char lz_send_buf[256];
    char lz_body_buf[MAX_RECV_BUF_SIZE];

    SAM_HEAD lx_sam_msg_head;
    INGW_MSG      *lxp_ingw_msg;
    INGW_COMM_BODY lx_ingw_comm_body;
    INGW_SMALLORDER_BODY  lx_ingw_SMALLORDER_body;

    memset(lz_send_buf,0x00,sizeof(lz_send_buf));
    memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
    memset(&lx_ingw_SMALLORDER_body,0x00,sizeof(INGW_SMALLORDER_BODY));
    memset(lz_body_buf,0x00,sizeof(lz_body_buf));

    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Body Msg\n%s\n",az_ingw_body);

    ln_ret = m_ingw_msg_mgr.getRespSMALLORDERBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_ingw_SMALLORDER_body);
    if(ln_ret < 0){
        Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
        return;
    }
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================SMALLORDER RESPONSE MSG PARSING========================\n");
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Cmd          = %d\n",lx_ingw_SMALLORDER_body.Cmd);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Result       = %s\n",lx_ingw_SMALLORDER_body.Result);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ResultCode   = %s\n",lx_ingw_SMALLORDER_body.ResultCode);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================SMALLORDER RESPONSE MSG PARSING END=====================\n");

    ln_tid = lx_ingw_comm_body.tid;
    lxp_ingw_msg = getFindIngwMsg(ln_tid);
    if(!lxp_ingw_msg){
        Event_Display(MSG_RECV_EVENT,SMALLORDER_MSG_FIND_ERR);
        return;
    }

    //////////////////////////////////////////
    ln_board = lxp_ingw_msg->board;
    ln_channel = lxp_ingw_msg->channel;
    ln_callid = lxp_ingw_msg->callid;

    if(ln_board >=0 && ln_channel >=0){
        lx_sam_msg_head.id = EVENT_EXT_CALL;
        lx_sam_msg_head.board = ln_board;
        lx_sam_msg_head.channel = ln_channel;
        lx_sam_msg_head.callid = ln_callid;

        ln_head_len = sizeof(SAM_HEAD);
        memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

        if(lx_ingw_comm_body.result != 0){
            /*
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
            msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
            */
            Event_Display(MSG_RECV_EVENT,XBUS_SEND_ERR);
        }
        else{
            /*
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT,"resultcode",  PARAM_STX,  lx_ingw_comm_body.result, PARAM_ETX);
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "cmd",         PARAM_STX, lx_ingw_SMALLORDER_body.Cmd, PARAM_ETX);
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "result",      PARAM_STX, lx_ingw_SMALLORDER_body.Result, PARAM_ETX);
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "resultCode",  PARAM_STX, lx_ingw_SMALLORDER_body.ResultCode, PARAM_ETX);
            msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
            */
            Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);

        }
    }
    else{
        Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
    }
    delete lxp_ingw_msg;//min 1021
    return;
}
// 20220930 CALLPAY add
void INGW_MS_MANAGER::sendRespCALLPAYMsg(char *az_ingw_body)
{
    LLONG_INT ln_tid;
    int ln_head_len;
    int ln_ret;
    short ln_board,ln_channel;
    unsigned int ln_callid;

    char lz_send_buf[256];
    char lz_body_buf[MAX_RECV_BUF_SIZE];

    SAM_HEAD lx_sam_msg_head;
    INGW_MSG      *lxp_ingw_msg;
    INGW_COMM_BODY lx_ingw_comm_body;
    INGW_CALLPAY_BODY  lx_ingw_CALLPAY_body;

    memset(lz_send_buf,0x00,sizeof(lz_send_buf));
    memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
    memset(&lx_ingw_CALLPAY_body,0x00,sizeof(INGW_CALLPAY_BODY));
    memset(lz_body_buf,0x00,sizeof(lz_body_buf));

    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Body Msg\n%s\n",az_ingw_body);

    ln_ret = m_ingw_msg_mgr.getRespCALLPAYBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_ingw_CALLPAY_body);
    if(ln_ret < 0){
        Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
        return;
    }
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================CALLPAY RESPONSE MSG PARSING========================\n");
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Cmd          = %d\n",lx_ingw_CALLPAY_body.Cmd);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Result       = %s\n",lx_ingw_CALLPAY_body.Result);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================CALLPAY RESPONSE MSG PARSING END=====================\n");

    ln_tid = lx_ingw_comm_body.tid;
    lxp_ingw_msg = getFindIngwMsg(ln_tid);
    if(!lxp_ingw_msg){
        Event_Display(MSG_RECV_EVENT,CALLPAY_MSG_FIND_ERR);
        return;
    }

    //////////////////////////////////////////
    ln_board = lxp_ingw_msg->board;
    ln_channel = lxp_ingw_msg->channel;
    ln_callid = lxp_ingw_msg->callid;

    if(ln_board >=0 && ln_channel >=0){
        lx_sam_msg_head.id = EVENT_EXT_CALL;
        lx_sam_msg_head.board = ln_board;
        lx_sam_msg_head.channel = ln_channel;
        lx_sam_msg_head.callid = ln_callid;

        ln_head_len = sizeof(SAM_HEAD);
        memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

        if(lx_ingw_comm_body.result != 0){
            /*
               ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
               msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
             */
            Event_Display(MSG_RECV_EVENT,XBUS_SEND_ERR);
        }
        else{
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "Cmd",         PARAM_STX, lx_ingw_CALLPAY_body.Cmd, PARAM_ETX);
            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "Result",      PARAM_STX, lx_ingw_CALLPAY_body.Result, PARAM_ETX);
            msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
            Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);
        }
    }
    else{
        Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
    }
    delete lxp_ingw_msg;//min 1021
    return;
}

//minwoo15.01.28 add
int INGW_MS_MANAGER::analysisReqReroutingMsg(INGW_FP_HEADER *axp_ingw_header,char *az_ingw_body)
{
	LLONG_INT ln_tid;
	int ln_head_len;
	int ln_ret;
	int ln_cmd_type;
	short ln_board,ln_channel;
	unsigned int ln_callid;

	char lz_comm_seq[24];
	char lz_send_buf[256];
	char lz_body_buf[MAX_RECV_BUF_SIZE];

	SAM_HEAD lx_sam_msg_head;
	INGW_MSG      *lxp_ingw_msg;
	INGW_COMM_BODY lx_ingw_comm_body;
	REQ_INGW_REROUTING lx_ingw_rerouting;
	REQ_INGW_REROUTING_RESULT lx_ingw_rerouting_ret;


	memset(lz_send_buf,0x00,sizeof(lz_send_buf));
	memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
	memset(&lx_ingw_rerouting,0x00,sizeof(REQ_INGW_REROUTING));
	memset(&lx_ingw_rerouting_ret,0x00,sizeof(REQ_INGW_REROUTING_RESULT));
	memset(lz_body_buf,0x00,sizeof(lz_body_buf));
	memset(lz_comm_seq,0x00,sizeof(lz_comm_seq));	

	ln_cmd_type = m_ingw_msg_mgr.getCmdARSGWBodyMsg(az_ingw_body);

	if(ln_cmd_type == CMD_PB_REQ){
		ln_ret = m_ingw_msg_mgr.getReroutingBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_ingw_rerouting);
		if(ln_ret < 0){
			//  Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[analysisReqReroutingMsg] Parsing failed!!!\n");
			sprintf(lz_comm_seq,"%d",lx_ingw_comm_body.seq);

			sendErrResMsgPBReq(lx_ingw_rerouting.Calling,lx_ingw_rerouting.Seq,lz_comm_seq);
			return -1;
		}


		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================PB REROUTING MSG PARSING========================\n");
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Cmd = %d\n",ln_cmd_type);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Calling = %s\n",lx_ingw_rerouting.Calling);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: PB Seq = %s\n",lx_ingw_rerouting.Seq);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Passwd = %s\n",lx_ingw_rerouting.Passwd);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Payment = %d\n",lx_ingw_rerouting.Payment);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ========================MSG PARSING END===========================\n");

		lx_ingw_rerouting.seq = lx_ingw_comm_body.seq;

		ReqChannelALLOC(&lx_ingw_rerouting);

	}
	else if(ln_cmd_type == CMD_PB_RES_RET){
		ln_ret = m_ingw_msg_mgr.getReroutingResultBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_ingw_rerouting_ret);
		if(ln_ret < 0){
			//  Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[analysisReqReroutingMsg] Parsing failed!!!\n");
			return -1;
		}	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================PB RESPONSE RESULT MSG PARSING========================\n");
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Cmd = %d\n",lx_ingw_rerouting_ret.Cmd);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Calling = %s\n",lx_ingw_rerouting_ret.Calling);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: PB Seq = %s\n",lx_ingw_rerouting_ret.Seq);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ========================MSG PARSING END===========================\n");	

		ln_tid = lx_ingw_comm_body.tid;
		lxp_ingw_msg = getFindIngwMsg(ln_tid);
		if(!lxp_ingw_msg){
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER: MSG TID FIND ERROR ENVENT!!! \n");
			return -1;
		}

		//////////////////////////////////////////
		ln_board = lxp_ingw_msg->board;
		ln_channel = lxp_ingw_msg->channel;
		ln_callid = lxp_ingw_msg->callid;

		if(ln_board >=0 && ln_channel >=0){
			lx_sam_msg_head.id = EVENT_EXT_CALL;
			lx_sam_msg_head.board = ln_board;
			lx_sam_msg_head.channel = ln_channel;
			lx_sam_msg_head.callid = ln_callid;

			ln_head_len = sizeof(SAM_HEAD);
			memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

			//  ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);

		}

		delete lxp_ingw_msg;
	}

	return 0;
}
#ifdef  JSON_INGW_MODE
void INGW_MS_MANAGER::sendRespPPDBMsg(char *az_ingw_body)
{
	LLONG_INT ln_tid;
	int ln_head_len;
	int ln_ret;
	short ln_board,ln_channel;
	unsigned int ln_callid;

	char lz_send_buf[256];
	char lz_body_buf[MAX_RECV_BUF_SIZE];

	SAM_HEAD lx_sam_msg_head;
	INGW_MSG      *lxp_ingw_msg;
	INGW_COMM_BODY lx_ingw_comm_body;
	INGW_PPDB_BODY  lx_ingw_ppdb_body;

	memset(lz_send_buf,0x00,sizeof(lz_send_buf));
	memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
	memset(&lx_ingw_ppdb_body,0x00,sizeof(INGW_PPDB_BODY));
	memset(lz_body_buf,0x00,sizeof(lz_body_buf));

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Body Msg\n%s\n",az_ingw_body);

	ln_ret = m_ingw_msg_mgr.getRespPPDBBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_ingw_ppdb_body);
	if(ln_ret < 0){
		Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
		return;
	}
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================PPDB RESPONSE MSG PARSING========================\n");
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Mdn = %s\n",lx_ingw_ppdb_body.Mdn);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Operator = %s\n",lx_ingw_ppdb_body.Operator);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Type = %d\n",lx_ingw_ppdb_body.Type);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Addr = %d\n",lx_ingw_ppdb_body.Addr);    
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================PPDB RESPONSE MSG PARSING END=====================\n");

	ln_tid = lx_ingw_comm_body.tid;
	lxp_ingw_msg = getFindIngwMsg(ln_tid);
	if(!lxp_ingw_msg){
		Event_Display(MSG_RECV_EVENT,PPDB_MSG_FIND_ERR);		
		return;
	}	

	INGWLock();
    m_nINGWInCnt++;
    INGWUnlock();

	//////////////////////////////////////////
	ln_board = lxp_ingw_msg->board;
	ln_channel = lxp_ingw_msg->channel;
	ln_callid = lxp_ingw_msg->callid;

	if(ln_board >=0 && ln_channel >=0){
		lx_sam_msg_head.id = EVENT_EXT_CALL;
		lx_sam_msg_head.board = ln_board;
		lx_sam_msg_head.channel = ln_channel;
		lx_sam_msg_head.callid = ln_callid;

		ln_head_len = sizeof(SAM_HEAD);
		memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

		if(lx_ingw_comm_body.result != 0){
			ln_ret = 90;
			if(lx_ingw_comm_body.result == 11 && lx_ingw_ppdb_body.Addr == 102){
				ln_ret = 0;
				INGWLock();
                m_nSuccCnt++;
                INGWUnlock();
			}
			else{ 
				INGWLock();
                m_nErrorCnt++;
                INGWUnlock();
			}
			//	ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, ln_ret, PARAM_ETX);
	
		}
		else{
			INGWLock();
            m_nSuccCnt++;
            INGWUnlock();
			if(lx_ingw_ppdb_body.Type > 0 && lx_ingw_ppdb_body.Type < 9) ln_ret = lx_ingw_ppdb_body.Type;
			else{ ln_ret = 99; }
			//	ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX,ln_ret, PARAM_ETX);

		}
		msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);	
		Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);


	}
	else{
		Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
	}

	delete lxp_ingw_msg;//min 1021
	return;	
	//2013.11.27 Ïó¨Í∏∞ ÍπåÏßÄ ÏßÑÌñâ	//
	//	

}
#endif


int INGW_MS_MANAGER::StrTok(char *aCmd,char (*str)[MAX_TOKEN_LEN],char *aDelim) //char str[][12]
{
	char *p;
	char *ln_last[2];
	int ln_len = 0;
	int i = 0,j;
	p=strtok_r(aCmd,aDelim,&ln_last[0]);
	while(p)
	{
		if(strlen(p) >= MAX_TOKEN_LEN) ln_len = MAX_TOKEN_LEN - 1;
		else ln_len = strlen(p);
		strncpy(str[i],p,ln_len);
		p=strtok_r(str[i],aDelim,&ln_last[1]);
		while(p)
		{

			strncpy(str[i],p,ln_len);
			p=strtok_r(NULL,aDelim,&ln_last[1]);
		}
		p=strtok_r(NULL,aDelim,&ln_last[0]);
		i++;
	}
	return i;
}

/*2015.10.19 MIN - INGW NEW MSG ADD
 *MSG: CCGENESYSGW
 */
int INGW_MS_MANAGER::StrTok2(char *aCmd,char (*str)[CTN_MAX_LEN],char *aDelim) 
{
	char *p;
	char *ln_last[2];
	int ln_len = 0;
	int i = 0,j;
	p=strtok_r(aCmd,aDelim,&ln_last[0]);
	while(p)
	{
		if(strlen(p) >= CTN_MAX_LEN) ln_len = CTN_MAX_LEN - 1;
		else ln_len = strlen(p);
		strncpy(str[i],p,ln_len);
		p=strtok_r(str[i],aDelim,&ln_last[1]);
		while(p)
		{

			strncpy(str[i],p,ln_len);
			p=strtok_r(NULL,aDelim,&ln_last[1]);
		}
		p=strtok_r(NULL,aDelim,&ln_last[0]);
		i++;
	}
	return i;
}
// 20220126 null parsing exception 
int INGW_MS_MANAGER::StrTokParse (char *aCmd,char (*str)[MAX_TOKEN_LEN],char *aDelim) {
    char *pPos = NULL;
    int i = 0;
    int n = 0;

    pPos = aCmd;
    printf("pPos[%s] \n", pPos);
    while(*pPos)
    {
        if(*pPos ==*aDelim) { i++; n = 0; pPos++; continue; } // , ∏∏≥Ø∂ß∏∂¥Ÿ i πËø≠ ¡ı∞°,  n πËø≠ø° string insert
        if(*pPos == ' ' ) { pPos++; continue; }
        str[i][n++] = *pPos++;

    }
    return i;
}

int INGW_MS_MANAGER::Timer_Thread()
{
	int ln_map_size;
	int ln_ret;

	sleep(2);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::Timer_Thread started...\n");

	while(1){
		ln_map_size = m_Ingw_map.size();
		if(ln_map_size>0){
			ln_ret = getFindTimeOutIngwMsg();
			usleep(5000); //2Ï¥à
		}
		else{
			usleep(5000);//  0.5Ï¥à
		}
	}
}



void INGW_MS_MANAGER::makeSendTime(char* az_time)
{
	time_t clock;
	struct tm* lxp_local_time;

	time(&clock);
	lxp_local_time = localtime(&clock);

	sprintf(az_time, "%4d%02d%02d%02d%02d%02d", lxp_local_time->tm_year+1900, lxp_local_time->tm_mon+1, lxp_local_time->tm_mday,
			lxp_local_time->tm_hour, lxp_local_time->tm_min, lxp_local_time->tm_sec);
}

time_t INGW_MS_MANAGER::convStringToTime(char *aDateTime)
{
	struct tm   DateTime;
	time_t      DateTime_t;
	char        *pRet = NULL;

	memset(&DateTime, 0x00, sizeof(DateTime));
	if (strlen(aDateTime) > 8) {
		pRet = strptime(aDateTime, "%Y%m%d%H%M%S", &DateTime);
	} else {
		pRet = strptime(aDateTime, "%Y%m%d", &DateTime);
	}
	if (pRet == NULL) {
		return((time_t)0);
	}

	DateTime_t = mktime(&DateTime);
	return (DateTime_t);
}

time_t INGW_MS_MANAGER::getDiffTime(char *aDateStart, char *aDateEnd)
{
	time_t      TimeStart;
	time_t      TimeEnd;

	if (aDateStart[0] < '0' || aDateEnd[0] < '0') {
		return(0);
	}

	TimeStart = convStringToTime(aDateStart);
	TimeEnd   = convStringToTime(aDateEnd);

	return (TimeStart - TimeEnd);

}

INGW_MSG* INGW_MS_MANAGER::getFindIngwMsg(LLONG_INT an_tid)
{
	INGW_MSG *lxp_ingw_msg;

	std::map<LLONG_INT,INGW_MSG*>::iterator it;

	m_MapMutex.lock();
	it = m_Ingw_map.find(an_tid);
	if(it == m_Ingw_map.end()){
		m_MapMutex.unlock();
		return NULL;
	}

	lxp_ingw_msg = it->second;
	m_Ingw_map.erase(it);
	m_MapMutex.unlock();

	return lxp_ingw_msg;

	/*
	   for(it = m_Ingw_map.begin() ;it != m_Ingw_map.end(); ++it){
	   if(it->first == an_tid){
	   lxp_ingw_msg = it->second;
	   m_Ingw_map.erase(it);
	   return lxp_ingw_msg;
	   }
	   }

	   return NULL;
	   */
}
INGW_MSG* INGW_MS_MANAGER::getFindIngwMsg2(LLONG_INT an_tid)
{
	INGW_MSG *lxp_ingw_msg;

	std::map<LLONG_INT,INGW_MSG*>::iterator it;

	m_MapMutex.lock();
	it = m_Ingw_map.find(an_tid);
	if(it == m_Ingw_map.end()){
		m_MapMutex.unlock();
		return NULL;
	}

	lxp_ingw_msg = it->second;
	m_MapMutex.unlock();

	return lxp_ingw_msg;

}


void INGW_MS_MANAGER::delIngwMsg(LLONG_INT an_tid)
{
	INGW_MSG *lxp_ingw_msg;

	std::map<LLONG_INT,INGW_MSG*>::iterator it;

	m_MapMutex.lock();
	it = m_Ingw_map.find(an_tid);
	if(it == m_Ingw_map.end()){
		m_MapMutex.unlock();
		return;
	}

	lxp_ingw_msg = it->second;
	m_Ingw_map.erase(it);
	delete lxp_ingw_msg;
	m_MapMutex.unlock();

	return;
}

int INGW_MS_MANAGER::getFindTimeOutIngwMsg()
{
#define SR_ROUTING_TIMER	7200
#define PPDB_TIMER	5
#define INGW_DEFAULT_TIMER	86400

	LLONG_INT ln_tid;
	int  ln_fd;
	time_t ln_diff_time;
	char lz_current_time[15];
	char *lz_cmp_time;

	INGW_MSG *lxp_ingw_msg;

	std::map<LLONG_INT,INGW_MSG*>::iterator it;

	memset(lz_current_time,0x00,sizeof(lz_current_time));
	makeSendTime(lz_current_time);

	//	void INGW_MS_MANAGER::sendTimeoutMsg(INGW_MSG *axp_ingw_msg);

	m_MapMutex.lock();
	for(it = m_Ingw_map.begin() ;it != m_Ingw_map.end(); ++it){
		ln_tid = it->first;
		lxp_ingw_msg = it->second;
		lz_cmp_time = lxp_ingw_msg->sendtime;
		ln_diff_time = getDiffTime(lz_current_time,lz_cmp_time);
		if(ln_tid >=REG_MSG_TID && ln_tid < (REG_MSG_TID+MAX_INGW_SESSION_CNT)){
			if(ln_diff_time >= m_nConnectTimer){
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: REG Tid[%d] Timeout\n",ln_tid);
				Event_Display(TIMER_EVENT,ln_tid);
				ln_fd = getSessionFd(lxp_ingw_msg->session_index);
				m_Ingw_map.erase(it);
				delete lxp_ingw_msg;
				m_MapMutex.unlock();
				socketClose(ln_fd);
				return -1;
			}

		}
		else if(lxp_ingw_msg->nType == LBS_SEND_MSG){
			if(ln_diff_time >= m_nLbsTimer){
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: LBS Tid[%d] Timeout\n",ln_tid);
				//				Event_Display(TIMER_EVENT,ln_tid);
				sendTimeoutMsg(lxp_ingw_msg);		 
				m_Ingw_map.erase(it);
				delete lxp_ingw_msg;
				break;//Ïö∞Î©¥Îèô ÌÖåÏä§Ìä∏ÏóêÏÑú Î©àÏ∂îÎäî ÌòÑÏÉÅÎïåÎ¨∏Ïóê Î≥¥ÏôÑ...
			}
		}
		else if(lxp_ingw_msg->nType == ARSGW_KEEP_SEND_MSG || lxp_ingw_msg->nType == ARSGW_EXIT_SEND_MSG || lxp_ingw_msg->nType == PB_RR_RES_SEND_MSG){
			if(ln_diff_time >= m_nTimer_chk){
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: ARSGW Tid[%d] Timeout\n",ln_tid);
				//              Event_Display(TIMER_EVENT,ln_tid);
				sendTimeoutMsg(lxp_ingw_msg);
				m_Ingw_map.erase(it);
				delete lxp_ingw_msg;
				break;
			}
		}
/*    	else if(lxp_ingw_msg->nType == CC_START_CMD_MSG ){
			if(ln_diff_time >= m_nTimer_chk){
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: INFE Tid[%d] Timeout\n",ln_tid);
				m_Ingw_map.erase(it);
				delete lxp_ingw_msg;
                delInfeMsgMap(lxp_ingw_msg->tid);
				break;
			}
		}
        */
		else if(lxp_ingw_msg->nType == SR_ROUTING_CMD1_MSG || lxp_ingw_msg->nType == SR_ROUTING_CMD11_MSG){
			if(ln_diff_time >= SR_ROUTING_TIMER){
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: SR_ROUTING Tid[%lld] Timeout\n",ln_tid);
				m_Ingw_map.erase(it);
				delete lxp_ingw_msg;
				break;
			}		

		}
#ifdef  JSON_INGW_MODE
		else if(lxp_ingw_msg->nType == PPDB_SEND_MSG){
			if(ln_diff_time >= PPDB_TIMER){
				INGWLock();
                m_nTimeoutCnt++;
                INGWUnlock();
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: PPDBSVC Tid[%lld] Timeout\n",ln_tid);
                sendTimeoutPPDBMsg(lxp_ingw_msg);
				m_Ingw_map.erase(it);
				delete lxp_ingw_msg;
				break;
			}		

		}
#endif
		else{
			if(ln_diff_time >= INGW_DEFAULT_TIMER){
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: INGW_DEFAULT_TIMER Tid[%lld] Time out\n",ln_tid);
				m_Ingw_map.erase(it);
				delete lxp_ingw_msg;
                delInfeMsgMap(lxp_ingw_msg->tid);
				break;
			}
		}
	}
	m_MapMutex.unlock();

	return 0;
}

void INGW_MS_MANAGER::printIngwMsg()
{
	int ln_map_size;
	INGW_MSG *lxp_ingw_msg;
	std::map<LLONG_INT,INGW_MSG*>::iterator it;

	ln_map_size = m_Ingw_map.size();
	if(ln_map_size <= 0){
		return;
	}
	m_MapMutex.lock();
	for(it = m_Ingw_map.begin() ;it != m_Ingw_map.end(); ++it){
		//                printf("key id = %d\n",it->first);
		lxp_ingw_msg = it->second;
		//		printf("ingw->tid = %d\n",lxp_ingw_msg->tid);

	}
	m_MapMutex.unlock();
}

int INGW_MS_MANAGER::addIngwMsg(LLONG_INT an_tid,INGW_MSG *axp_ingw_msg)
{

	std::pair<std::map<LLONG_INT,INGW_MSG*>::iterator,bool> ln_ret;
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::[TID:%lld] ADD INGW \n",an_tid);
	m_MapMutex.lock();
	ln_ret = m_Ingw_map.insert(std::pair<LLONG_INT,INGW_MSG*>(an_tid,axp_ingw_msg) );
	if(ln_ret.second == false){
		m_MapMutex.unlock();
		return -1;
	}

	m_MapMutex.unlock();
	return 0;
}

void INGW_MS_MANAGER::removeIngwMsg(int an_idx) //NEW FUNCION
{
	if(an_idx >= MAX_INGW_SESSION_CNT) return; //NEW FUNCION

	int ln_map_size;
	INGW_MSG *lxp_ingw_msg;

	std::map<LLONG_INT,INGW_MSG*>::iterator it;

	ln_map_size = m_Ingw_map.size();
	if(ln_map_size <= 0){
		return;
	}

	m_MapMutex.lock(); 

int count =0;
	for(it = m_Ingw_map.begin() ;it != m_Ingw_map.end(); ++it){
 
        if(it->second == nullptr) break;
		lxp_ingw_msg = it->second;
		if(lxp_ingw_msg->session_index == an_idx){ //NEW FUNCION
            if(lxp_ingw_msg->nType == LBS_SEND_MSG){
			    logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] Delete INGW(LBS)  MSG[TID:%d]\n",an_idx,lxp_ingw_msg->tid);
                sendTimeoutMsg(lxp_ingw_msg);
            }
            else if(lxp_ingw_msg->nType == ARSGW_KEEP_SEND_MSG || lxp_ingw_msg->nType == ARSGW_EXIT_SEND_MSG || lxp_ingw_msg->nType == PB_RR_RES_SEND_MSG){
			    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::Session[%d] Delete INGW(ARSGW)  MSG[TID:%d]\n",an_idx,lxp_ingw_msg->tid);
                sendTimeoutMsg(lxp_ingw_msg);
            }
#ifdef  JSON_INGW_MODE
            else if(lxp_ingw_msg->nType == PPDB_SEND_MSG){
			    logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] Delete INGW(PPDBSVC)  MSG[TID:%d]\n",an_idx,lxp_ingw_msg->tid);
                INGWLock();
                m_nTimeoutCnt++;
                INGWUnlock();
                sendTimeoutPPDBMsg(lxp_ingw_msg);
            }
#endif
            else{ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] Delete INGW  MSG[TID:%d]\n",an_idx,lxp_ingw_msg->tid);}

			delete lxp_ingw_msg;
			m_Ingw_map.erase(it);
			break;
        }
	}
	m_MapMutex.unlock();

	logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] Delete All INGW  MSG\n",an_idx);

	return;
}

int INGW_MS_MANAGER::addArsgwMsgMap(int an_as_tid,INGW_ARSGW_MGR *axp_ingw_arsgw_msg)
{

	std::pair<std::map<int,INGW_ARSGW_MGR*>::iterator,bool> ln_ret;

	m_MapArsgwMutex.lock();
	ln_ret = m_Ingw_arsgw_map.insert(std::pair<int,INGW_ARSGW_MGR*>(an_as_tid,axp_ingw_arsgw_msg) );
	if(ln_ret.second == false){
		m_MapArsgwMutex.unlock();
		return -1;
	}

	m_MapArsgwMutex.unlock();
	return 0;
}

INGW_ARSGW_MGR* INGW_MS_MANAGER::findArsgwMsgMap(int an_as_tid,LLONG_INT an_tid)
{
	INGW_ARSGW_MGR *lxp_ingw_arsgw_msg;
	INGW_ARSGW_MGR *lxp_ingw_arsgw_temp_msg;

	lxp_ingw_arsgw_temp_msg = new INGW_ARSGW_MGR;

	std::map<int,INGW_ARSGW_MGR*>::iterator it;

	m_MapArsgwMutex.lock();
	it = m_Ingw_arsgw_map.find(an_as_tid);
	if(it == m_Ingw_arsgw_map.end()){
		delete lxp_ingw_arsgw_temp_msg;
		m_MapArsgwMutex.unlock();
		return NULL;
	}

	lxp_ingw_arsgw_msg = it->second;
	memcpy(lxp_ingw_arsgw_temp_msg,lxp_ingw_arsgw_msg,sizeof(INGW_ARSGW_MGR));
	if(an_tid > 0){
		lxp_ingw_arsgw_msg->tid = an_tid;
	}
	m_MapArsgwMutex.unlock();

	return lxp_ingw_arsgw_temp_msg;

}

int INGW_MS_MANAGER::delArsgwMsgMap(int an_as_tid)
{
	INGW_ARSGW_MGR *lxp_ingw_arsgw_msg;

	std::map<int,INGW_ARSGW_MGR*>::iterator it;

	m_MapArsgwMutex.lock();
	it = m_Ingw_arsgw_map.find(an_as_tid);
	if(it == m_Ingw_arsgw_map.end()){
		m_MapArsgwMutex.unlock();
		return -1;
	}

	lxp_ingw_arsgw_msg = it->second;
	m_Ingw_arsgw_map.erase(it);
	delete lxp_ingw_arsgw_msg;
	m_MapArsgwMutex.unlock();


	return 0;
}


int INGW_MS_MANAGER::findArsgwkeepStatus(char *az_calling)
{
	int ln_map_size;

	INGW_ARSGW_MGR *lxp_ingw_arsgw_msg;

	std::map<int,INGW_ARSGW_MGR*>::iterator it;

	ln_map_size = m_Ingw_arsgw_map.size();
	if(ln_map_size <= 0){
		return 0;
	}

	m_MapArsgwMutex.lock();
	for(it = m_Ingw_arsgw_map.begin() ;it != m_Ingw_arsgw_map.end(); ++it){
		lxp_ingw_arsgw_msg = it->second;
		if(!strcmp(lxp_ingw_arsgw_msg->calling,az_calling)){
			m_MapArsgwMutex.unlock();
			return -1;
		}

	}
	m_MapArsgwMutex.unlock();

	return 0;
}

int INGW_MS_MANAGER::removeArsgwMsgMap(int an_idx)
{
	if(an_idx >= MAX_INGW_SESSION_CNT) return -1; //NEW FUNCION

	int ln_map_size;

	INGW_ARSGW_MGR *lxp_ingw_arsgw_msg;

	std::map<int,INGW_ARSGW_MGR*>::iterator it;

	ln_map_size = m_Ingw_arsgw_map.size();
	if(ln_map_size <= 0){
		return 0;
	}

	m_MapArsgwMutex.lock();
	for(it = m_Ingw_arsgw_map.begin() ;it != m_Ingw_arsgw_map.end(); ++it){
		lxp_ingw_arsgw_msg = it->second;
		if(lxp_ingw_arsgw_msg->session_index == an_idx){
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::Session[%d] Delete ARSGW MSG[AS TID:%d]\n",an_idx,lxp_ingw_arsgw_msg->as_tid);
			delete lxp_ingw_arsgw_msg;
			m_Ingw_arsgw_map.erase(it);
		}

	}
	m_MapArsgwMutex.unlock();
	logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] Delete All ARSGW MSG\n",an_idx);
	return 0;
}

int INGW_MS_MANAGER::addInfeMsgMap(char* az_as_tid,INGW_INFE_MSG *axp_ingw_infe_msg)
{

    std::pair<std::map<char*,INGW_INFE_MSG*>::iterator,bool> ln_ret;

    m_MapInfeMutex.lock();
    ln_ret = m_Ingw_infe_map.insert(std::pair<char*,INGW_INFE_MSG*>(az_as_tid,axp_ingw_infe_msg) );
    if(ln_ret.second == false){
        m_MapInfeMutex.unlock();
        return -1;
    }
    m_MapInfeMutex.unlock();
    return 0;
}
INGW_INFE_MSG* INGW_MS_MANAGER::findInfeMsgMap(char* az_as_tid)
{
    int ln_map_size;

    INGW_INFE_MSG *lxp_infe_msg;

    std::map<char*,INGW_INFE_MSG*>::iterator it;

    ln_map_size = m_Ingw_infe_map.size();
    if(ln_map_size <= 0){
        return NULL;
    }

    m_MapInfeMutex.lock();
    for(it = m_Ingw_infe_map.begin() ;it != m_Ingw_infe_map.end(); ++it){
        if(!strcmp(it->first,az_as_tid)){
            lxp_infe_msg = it->second;
            m_MapInfeMutex.unlock();
            return lxp_infe_msg;
        }

    }
    m_MapInfeMutex.unlock();
    return NULL;
}


int INGW_MS_MANAGER::delInfeMsgMap(char* az_as_tid)
{
    int ln_map_size;
    char *lz_as_tid;
    INGW_INFE_MSG *lxp_infe_msg;

    std::map<char*,INGW_INFE_MSG*>::iterator it;

    ln_map_size = m_Ingw_infe_map.size();
    if(ln_map_size <= 0){
        return -1;
    }

    m_MapInfeMutex.lock();
    for(it = m_Ingw_infe_map.begin() ;it != m_Ingw_infe_map.end(); ++it){
        lz_as_tid = it->first;
        if(!strcmp(lz_as_tid,az_as_tid)){
            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::Delete INFE MSG[TID:%s]\n",az_as_tid);
            lxp_infe_msg = it->second;
            delete lxp_infe_msg;
            delete lz_as_tid;            
            m_Ingw_infe_map.erase(it);
            m_MapInfeMutex.unlock();
            return 0;
        }
    }
    m_MapInfeMutex.unlock();
    return 0;
}

int INGW_MS_MANAGER::delInfeMsgMap(int an_tid)
{
    int ln_map_size;
    char *lz_as_tid;

    INGW_INFE_MSG *lxp_infe_msg;

    std::map<char*,INGW_INFE_MSG*>::iterator it;

    ln_map_size = m_Ingw_infe_map.size();
    if(ln_map_size <= 0){
        return 0;
    }

    m_MapInfeMutex.lock();
    for(it = m_Ingw_infe_map.begin() ;it != m_Ingw_infe_map.end(); ++it){
        lz_as_tid = it->first;
        lxp_infe_msg = it->second;
        if(lxp_infe_msg->tid == an_tid){
            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::Delete INFE MSG[TID:%d]\n",an_tid);
            delete lxp_infe_msg;
            delete lz_as_tid;
            m_Ingw_infe_map.erase(it);
            m_MapInfeMutex.unlock();
            return 0;
        }

    }
    m_MapInfeMutex.unlock();
    return 0;
}


int INGW_MS_MANAGER::removeInfeMsgMap(int an_idx)
{
    if(an_idx >= MAX_INGW_SESSION_CNT) return -1; //NEW FUNCION

    int ln_map_size;
    char *lz_as_tid;
    INGW_INFE_MSG *lxp_infe_msg;

    std::map<char*,INGW_INFE_MSG*>::iterator it;

    ln_map_size = m_Ingw_infe_map.size();
    if(ln_map_size <= 0){
        return 0;
    }

    m_MapInfeMutex.lock();
    for(it = m_Ingw_infe_map.begin() ;it != m_Ingw_infe_map.end(); ++it){
        lz_as_tid = it->first;
        lxp_infe_msg = it->second;
        if(lxp_infe_msg->session_index == an_idx){
            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::Session[%d] Delete INFE MSG[AS TID:%d]\n",an_idx,lxp_infe_msg->as_tid);
            delete lxp_infe_msg;
            delete lz_as_tid;
            m_Ingw_infe_map.erase(it);
        }

    }
    m_MapInfeMutex.unlock();
    logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] Delete All INFE MSG\n",an_idx);
    return 0;
}
/* NEW FUNCION*/
void INGW_MS_MANAGER::setSessionStatus(int an_index,int an_status)
{
	m_IngwSessionMutex.lock();
	m_session_info[an_index].status = an_status;
	m_IngwSessionMutex.unlock();
}; 
void INGW_MS_MANAGER::setSessionHbStatus(int an_index,char ac_type)
{
	struct timespec tspec;
	clock_gettime(CLOCK_MONOTONIC, &tspec);

	m_IngwSessionMutex.lock();
	m_session_info[an_index].type = ac_type;
	m_session_info[an_index].hb_etime = tspec.tv_sec;
	m_session_info[an_index].hb_retry_cnt = 0;
	m_IngwSessionMutex.unlock();
};

int INGW_MS_MANAGER::getDefaultRoutingSessionIdx(char *az_svc_name)
{
	static int rt_session = 0;
	int idx,temp_idx;
	int ln_sel = -1;
	INGW_SESSION_INFO *lxp_session_info = NULL;

	m_IngwSessionMutex.lock();
	if(rt_session >= MAX_INGW_SESSION_CNT) rt_session=0;
	idx = temp_idx = rt_session++;
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::idx %d, temp_idx %d, rt_session %d\n",idx,temp_idx,rt_session);
//	temp_idx = rt_session;
//	for(idx = rt_session; idx < MAX_INGW_SESSION_CNT; idx++){
	for(; idx < MAX_INGW_SESSION_CNT; idx++){
		lxp_session_info = &m_session_info[idx];
        if(lxp_session_info->use != SESSION_USE) continue;
		if(lxp_session_info->status != SESSION_CONNECT) continue;
		if(lxp_session_info->type != MASTER_SESSION) continue;	
		if(getIngwSvcStatus(idx,az_svc_name) != MASTER_SESSION) continue;
		ln_sel = idx; 
        break;
	}
	if(ln_sel != -1){m_IngwSessionMutex.unlock(); return ln_sel;}	

	for(idx = 0; idx < temp_idx; idx++){
        lxp_session_info = &m_session_info[idx];
        if(lxp_session_info->use != SESSION_USE) continue;
        if(lxp_session_info->status != SESSION_CONNECT) continue;
        if(lxp_session_info->type != MASTER_SESSION) continue;
		if(getIngwSvcStatus(idx,az_svc_name) != MASTER_SESSION) continue;
        ln_sel = idx;
        break;
    }
    if(ln_sel != -1){m_IngwSessionMutex.unlock(); return ln_sel;}

	m_IngwSessionMutex.unlock();

	return (-1); 
}

int INGW_MS_MANAGER::getRoutingSessionIdx(char *az_svc_name)
{
	static int rt_session = 0;
    char ln_svc_type;
	int idx,temp_idx;
    int ln_aa, ln_ad, ln_da, ln_dd;
	int ln_sel;
	INGW_SESSION_INFO *lxp_session_info = NULL;
    ln_sel = ln_aa = ln_ad = ln_da = ln_dd = -1;

	m_IngwSessionMutex.lock();
	if(rt_session >= MAX_INGW_SESSION_CNT) rt_session=0;
	idx = temp_idx = rt_session++;
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::idx %d, temp_idx %d, rt_session %d\n",idx,temp_idx,rt_session);
//	temp_idx = rt_session;
//	for(idx = rt_session; idx < MAX_INGW_SESSION_CNT; idx++){
	for(; idx < MAX_INGW_SESSION_CNT; idx++){
		lxp_session_info = &m_session_info[idx];
        if(lxp_session_info->use != SESSION_USE) continue;
		if(lxp_session_info->status != SESSION_CONNECT) continue;
		if(lxp_session_info->type != MASTER_SESSION){
            if(lxp_session_info->type == SLAVE_SESSION){
                ln_svc_type = getIngwSvcStatus(idx,az_svc_name);
                if(ln_svc_type == MASTER_SESSION){if(ln_da == -1) ln_da = idx;}
                else if(ln_svc_type == SLAVE_SESSION){ if(ln_dd == -1) ln_dd = idx;}   
            }
            continue;
        }
		ln_svc_type = getIngwSvcStatus(idx,az_svc_name);
        if(ln_svc_type == MASTER_SESSION){ ln_sel = ln_aa = idx; break;}
        else if(ln_svc_type == SLAVE_SESSION){if(ln_ad == -1) ln_ad = idx;}
	}
	if(ln_sel != -1){m_IngwSessionMutex.unlock(); return ln_sel;}	

   // logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: 1-1 ln_aa(%d), ln_ad(%d), ln_da(%d), ln_dd(%d)\n",ln_aa,ln_ad, ln_da, ln_dd);

    for(idx = 0; idx < temp_idx; idx++){
        lxp_session_info = &m_session_info[idx];
        if(lxp_session_info->use != SESSION_USE) continue;
        if(lxp_session_info->status != SESSION_CONNECT) continue;
        if(lxp_session_info->type != MASTER_SESSION){
            if(lxp_session_info->type == SLAVE_SESSION){
                ln_svc_type = getIngwSvcStatus(idx,az_svc_name);
                if(ln_svc_type == MASTER_SESSION){ if(ln_da == -1) ln_da = idx; }
                else if(ln_svc_type == SLAVE_SESSION){ if(ln_dd == -1) ln_dd = idx; }
            }
            continue;
        }
        ln_svc_type = getIngwSvcStatus(idx,az_svc_name);
        if(ln_svc_type == MASTER_SESSION){ ln_sel = ln_aa = idx; break;}
        else if(ln_svc_type == SLAVE_SESSION){ if(ln_ad == -1) ln_ad = idx; }
    }
   // logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: 1-2 ln_aa(%d), ln_ad(%d), ln_da(%d), ln_dd(%d)\n",ln_aa,ln_ad, ln_da, ln_dd);

    if(ln_sel != -1){m_IngwSessionMutex.unlock(); return ln_sel;}
    if(ln_ad != -1){m_IngwSessionMutex.unlock(); return ln_ad;}
    if(ln_da != -1){m_IngwSessionMutex.unlock(); return ln_da;}
    if(ln_dd != -1){m_IngwSessionMutex.unlock(); return ln_dd;}

	m_IngwSessionMutex.unlock();

	return (-1); 
}
void INGW_MS_MANAGER::setIngwSvcStatus(int an_idx, char *az_body_msg)
{
	int i;
	INGW_SVC_STATUS *lxp_svc_status_info;
	m_IngwSessionMutex.lock();
	for(i = 0; i < MAX_INGW_SVC_CNT; i++){
		lxp_svc_status_info = &m_session_info[an_idx].ingw_svc_status[i];
		m_ingw_msg_mgr.getRespHBBodyMsg(az_body_msg,lxp_svc_status_info->svc_name,&lxp_svc_status_info->status);
		logprintf(DEBUG_INFO,"INGW_JSON_MANAGER: Heartbeat Response(Svc Name: %s, Type: '%c' )\n",lxp_svc_status_info->svc_name,lxp_svc_status_info->status);
	}
	m_IngwSessionMutex.unlock();
}
char INGW_MS_MANAGER::getIngwSvcStatus(int an_idx,char *az_svc_name)
{
	int i;
    INGW_SVC_STATUS *lxp_svc_status_info;
    for(i = 0; i < MAX_INGW_SVC_CNT; i++){
        lxp_svc_status_info = &m_session_info[an_idx].ingw_svc_status[i];
		if(!strcmp(lxp_svc_status_info->svc_name,az_svc_name)){
			return (char)lxp_svc_status_info->status;
		}
    }
	return (char)BLOCK_SESSION;
}
void INGW_MS_MANAGER::setIngwSvcList()
{
    int i,j;
    INGW_SVC_STATUS *lxp_svc_status_info;

	for(i = 0; i < MAX_INGW_SESSION_CNT; i++){
    	for(j = 0; j < MAX_INGW_SVC_CNT; j++){
        	lxp_svc_status_info = &m_session_info[i].ingw_svc_status[j];
			memset(lxp_svc_status_info,0x00,sizeof(INGW_SVC_STATUS));
        	m_ingw_msg_mgr.setIngwSvcList(j,lxp_svc_status_info->svc_name);
            lxp_svc_status_info->status = BLOCK_SESSION; 
    	}
	}
}
void INGW_MS_MANAGER::setIngwAllSvcDefaultStatus(int an_session_idx)
{
    if(an_session_idx >= MAX_INGW_SESSION_CNT) return;

    int i,j;
    struct timespec tspec;
    INGW_SVC_STATUS *lxp_svc_status_info;

    clock_gettime(CLOCK_MONOTONIC, &tspec);
    m_IngwSessionMutex.lock();
    m_session_info[an_session_idx].type = MASTER_SESSION;
    m_session_info[an_session_idx].hb_etime = tspec.tv_sec;
    m_session_info[an_session_idx].hb_retry_cnt = 0;
    logprintf(DEBUG_INFO,"INGW_JSON_MANAGER: [Body length zero] Session[%d] Heartbeat Response(Type: '%c' )\n",an_session_idx,m_session_info[an_session_idx].type);
    logprintf(DEBUG_INFO,"INGW_JSON_MANAGER: [Body length zero] All Service Status '%c'\n",MASTER_SESSION);
    for(i = 0; i < MAX_INGW_SVC_CNT; i++){
        lxp_svc_status_info = &m_session_info[an_session_idx].ingw_svc_status[i];
        lxp_svc_status_info->status = MASTER_SESSION;
    }
    m_IngwSessionMutex.unlock();
}

void INGW_MS_MANAGER::setIngwCmdType()
{
	m_cCmdType[1] = LBS_SEND_MSG;
	m_cCmdType[2] = ARSGW_KEEP_SEND_MSG; //service stop
	m_cCmdType[3] = ARSGW_EXIT_SEND_MSG; //service stop
	m_cCmdType[4] = ARSGW_RES_SEND_MSG; //service stop
	m_cCmdType[5] = PB_RR_RES_SEND_MSG; 
	m_cCmdType[6] = PV_CREAT_SMS_SNED_MSG;
	m_cCmdType[7] = PV_STAT_SMS_SNED_MSG;
	m_cCmdType[8] = SR_ROUTING_CMD1_MSG; //service stop
	m_cCmdType[9] = SR_ROUTING_CMD3_MSG; //service stop
	m_cCmdType[10] = SR_ROUTING_CMD3_MSG;//service stop
	m_cCmdType[11] = SR_ROUTING_CMD3_MSG;//service stop
	m_cCmdType[12] = SR_ROUTING_CMD10_MSG;//service stop
	m_cCmdType[13] = SR_ROUTING_CMD11_MSG;//service stop
	m_cCmdType[14] = SR_ROUTING_CMD12_MSG;//service stop
	m_cCmdType[15] = VDS_ROUTING_CMD1_MSG; //MIN 20161031: 1641 IVR ?‹∫Œø??? ????.
	m_cCmdType[16] = VDS_ROUTING_CMD7_MSG; //MIN 20161031: 1641 IVR ?‹∫Œø??? ????.
	m_cCmdType[17] = CC_START_CMD_MSG; //service stop
	m_cCmdType[18] = CC_STATUS_UPDATE_CMD_MSG; //service stop
	m_cCmdType[19] = CC_EMD_CMD_MSG; //service stop
	m_cCmdType[20] = CC_RESULT_CMD_MSG; //service stop
	m_cCmdType[21] = PPDB_SEND_MSG; 
	m_cCmdType[22] = VACCINE_SEND_MSG; // 20220110 VACCINEPASS add 
	m_cCmdType[23] = SMALLORDER_SEND_MSG; // 20220126 SMALLORDER add 
	m_cCmdType[24] = CALLPAY_SEND_MSG; // 20220930 CALLPAY add 
}
char INGW_MS_MANAGER::getIngwCmdType(int ac_type)
{
	if(ac_type > MAX_INGW_CMD_CNT) return -1;
	return m_cCmdType[ac_type];
}

void INGW_MS_MANAGER::setIngwCmdFuncList()
{
    m_CmdFuncList[LBS_SEND_MSG] = &INGW_MS_MANAGER::SendLBSMsg;
    m_CmdFuncList[PB_RR_RES_SEND_MSG] = &INGW_MS_MANAGER::sendResMsgPBReq;
    m_CmdFuncList[PV_CREAT_SMS_SNED_MSG] = &INGW_MS_MANAGER::sendSmsMessage;
    m_CmdFuncList[PV_STAT_SMS_SNED_MSG] = &INGW_MS_MANAGER::sendSmsMessage;
    m_CmdFuncList[VDS_ROUTING_CMD1_MSG] = &INGW_MS_MANAGER::sendVDSCmd1Message;
    m_CmdFuncList[VDS_ROUTING_CMD7_MSG] = &INGW_MS_MANAGER::sendVDSCmd7Message;
    m_CmdFuncList[CC_START_CMD_MSG] = &INGW_MS_MANAGER::sendINFECCStartMessage;
    m_CmdFuncList[CC_STATUS_UPDATE_CMD_MSG] = &INGW_MS_MANAGER::sendINFECCStatusUpdateMessage;
    m_CmdFuncList[CC_EMD_CMD_MSG] = &INGW_MS_MANAGER::sendINFECCEndMessage;
    m_CmdFuncList[CC_RESULT_CMD_MSG] = &INGW_MS_MANAGER::sendINFECCResultMessage;
#ifdef  JSON_INGW_MODE
    m_CmdFuncList[PPDB_SEND_MSG]        = &INGW_MS_MANAGER::sendPPDBMsg;
#endif
    m_CmdFuncList[VACCINE_SEND_MSG] = &INGW_MS_MANAGER::SendVACCINEMsg; // 20220110 VACCINEPASS add
    m_CmdFuncList[SMALLORDER_SEND_MSG] = &INGW_MS_MANAGER::SendSMALLORDERMsg; // 20220126 SMALLORDER add
    m_CmdFuncList[CALLPAY_SEND_MSG] = &INGW_MS_MANAGER::SendCALLPAYMsg; // 20220930 CALLPAY add

/* MIN 20180320: æ∆∑° ±‘∞› ªÛøÎ º≠∫ÒΩ∫ ¡ﬂ¥‹µ .*/
    m_CmdFuncList[ARSGW_KEEP_SEND_MSG] = &INGW_MS_MANAGER::sendARSGWKeepMsg;
    m_CmdFuncList[ARSGW_EXIT_SEND_MSG] = &INGW_MS_MANAGER::sendARSGWExitMsg;
    m_CmdFuncList[ARSGW_RES_SEND_MSG]  = &INGW_MS_MANAGER::sendResMsgArsgwReq;
    m_CmdFuncList[SR_ROUTING_CMD1_MSG] = &INGW_MS_MANAGER::sendSRCmd1Message;
    m_CmdFuncList[SR_ROUTING_CMD3_MSG] = &INGW_MS_MANAGER::sendSRCmd3Message;
    m_CmdFuncList[SR_ROUTING_CMD10_MSG] = &INGW_MS_MANAGER::sendSRCmd10Message;
    m_CmdFuncList[SR_ROUTING_CMD11_MSG] = &INGW_MS_MANAGER::sendSRCmd11Message;
    m_CmdFuncList[SR_ROUTING_CMD12_MSG] = &INGW_MS_MANAGER::sendSRCmd12Message;

}
int INGW_MS_MANAGER::callBackCmdFunc(char ac_cmd, INGW_MSG* axp_ingw_msg)
{
    if(ac_cmd < LBS_SEND_MSG || ac_cmd >= MAX_INGW_CMD_MSG_CNT) return -10;

    int ln_ret;

    ln_ret  = (this->*m_CmdFuncList[ac_cmd])(axp_ingw_msg);
    
    return ln_ret;
}

int INGW_MS_MANAGER::SendMsg(INGW_MSG* axp_ingw_msg)
{
	char lc_msg_type;
	char lz_send_buf[STR_MAX_LEN];
	int ln_ret,ln_ret_err;
	int ln_index,ln_fd;

	memset(lz_send_buf,0x00,sizeof(lz_send_buf));

	lc_msg_type = axp_ingw_msg->nType;

	switch(lc_msg_type){
		case GW2_REG_MSG: m_ingw_msg_mgr.createSvcRegMsg(lz_send_buf);
			ln_index = axp_ingw_msg->session_index;
			ln_fd = getSessionFd(ln_index);
			ln_ret = writeSocketFd(ln_fd,lz_send_buf,strlen(lz_send_buf));
			if(ln_ret < 0){
				// logprintf(DEBUG_INFO,"INGW_JSON_MANAGER::Session[%d] Sending failed \n%s\n",ln_index);
            	logprintf(DEBUG_INFO,"INGW_JSON_MANAGER::Session[%d] TYPE=GW2_REG_MSG Sending failed \n%s\n",ln_index, lz_send_buf); // 20231026 KDH 
				socketClose(ln_fd);
				delete axp_ingw_msg;
				ln_ret_err = -1;
				break;
			}		
			axp_ingw_msg->tid = REG_MSG_TID+ln_index;
			makeSendTime(axp_ingw_msg->sendtime);

			ln_ret = addIngwMsg(REG_MSG_TID+ln_index,axp_ingw_msg);
			if(ln_ret < 0){
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::  ingw Map insert failed ---> delete ingw REG msg...\n");
				Event_Display(MSG_SEND_EVENT, MAP_INSERT_ERR);
				delete axp_ingw_msg;
				return -1;
			}
			break;
		case GW2_HEARTBEAT_MSG: m_ingw_msg_mgr.createSvcHBMsg(lz_send_buf);
			ln_index = axp_ingw_msg->session_index;
			ln_fd = getSessionFd(ln_index); 
			ln_ret = writeSocketFd(ln_fd,lz_send_buf,strlen(lz_send_buf));
			if(ln_ret < 0){
				// logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] Sending failed \n%s\n",ln_index);
            	logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Session[%d] TYPE=GW2_HEARTBEAT_MSG Sending failed \n%s\n",ln_index, lz_send_buf); // 20231026 KDH
				socketClose(ln_fd);
				ln_ret_err = -2;
				delete axp_ingw_msg;
				break;
			}
            logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::Session[%d] Heartbeat Send \n%s\n",ln_index,lz_send_buf);
			axp_ingw_msg->tid = HB_MSG_TID+ln_index;
			makeSendTime(axp_ingw_msg->sendtime);
			ln_ret = addIngwMsg(HB_MSG_TID+ln_index,axp_ingw_msg);
			if(ln_ret < 0){
				logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::  ingw Map insert failed ---> delete ingw hb msg...\n");
				Event_Display(MSG_SEND_EVENT, MAP_INSERT_ERR);
				delete axp_ingw_msg;
				return -1;
			}	
			break;
		case GW2_UNREG_MSG:
			delete axp_ingw_msg;
			break;
		default: ln_ret = callBackCmdFunc(lc_msg_type, axp_ingw_msg); 
        	if(ln_ret == -10){
            	logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Unkown Cmd Type\n");   
                delete axp_ingw_msg;
            }
	//	default: delete axp_ingw_msg; ln_ret_err = -13; break;
	}
	return 0;
}

void INGW_MS_MANAGER::socketClose(int an_fd)
{
	if(an_fd <= 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Out of range FD[%d]\n",an_fd); return;}
	Event_Display(MSG_RECV_EVENT,SOCKET_CLOSE);
	m_IngwSessionMutex.lock();
	sessionClose(an_fd);
	m_IngwSessionMutex.unlock();
	return;	
}
void INGW_MS_MANAGER::sessionClose(int an_fd)//NEW FUNCION
{
	int idx;

	INGW_SESSION_INFO *lxp_session_info = NULL;

	for(idx = 0; idx < MAX_INGW_SESSION_CNT; idx++){
		if(m_session_info[idx].socket == an_fd){
			lxp_session_info = &m_session_info[idx];
			break;
		}
	}
	if(lxp_session_info == NULL){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Session Not Find, Socket[%d] Close!!!\n",an_fd);
		close(an_fd);
		return;
	}

	lxp_session_info->socket = 0;
	lxp_session_info->status = SESSION_CLOSE;
	lxp_session_info->hb_stime = 0;
	lxp_session_info->hb_etime = 0;
	lxp_session_info->hb_retry_cnt = 0;
	logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Session[%d] Disconnect, Socket[%d] Close!!!\n",lxp_session_info->index,an_fd);
	close(an_fd);

	removeIngwMsg(lxp_session_info->index);
	removeArsgwMsgMap(lxp_session_info->index);
    removeInfeMsgMap(lxp_session_info->index);

	for(idx = 0; idx < MAX_INGW_SESSION_CNT; idx++){
		if(m_session_info[idx].status != SESSION_CLOSE){
			return;
		}
	}
	m_bReady = false;
	//alarm send
	//if (!m_bAlarmFlag)
	if (!m_bAlarmFlag && g_nHA_State == HA_Active) // 20250717 sangchul add
        RegisterConnectAlarm();

#ifdef MNB_MODE
	//min.20141107
	LBSLock();
	m_nLBSInCnt = m_nLBSOutCnt = 0;

	m_nLBSMsgGap = 0;   // ??b?? ?? LBS ?€º??? ? ±?»≠
	LBSUnlock();
#endif
#ifdef  JSON_INGW_MODE
	INGWLock();
    m_nINGWInCnt = m_nINGWOutCnt = 0;
    m_nSuccCnt = m_nTimeoutCnt = m_nErrorCnt = 0;
    INGWUnlock();
#endif
	return;
}

int INGW_MS_MANAGER::getSessionIndex(int an_fd) //NEW FUNCION
{
	int idx;

	INGW_SESSION_INFO *lxp_session_info = NULL;

	for(idx = 0; idx < MAX_INGW_SESSION_CNT; idx++){
		if(m_session_info[idx].socket == an_fd){
			return idx;
		}
	}
	return -1;
}

int INGW_MS_MANAGER::sendARSGWExitMsg(INGW_MSG *axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_arsgw_res_data[256];
	char lz_arsgw_res_field[4][MAX_TOKEN_LEN];
	int  ln_arsgw_res_cnt,ln_ret,ln_send_size;
	int  ln_as_tid,ln_result;
	int  ln_session_idx; //NEW FUNCION
	int  ln_fd;//NEW FUNCION
	LLONG_INT ln_tid;

	INGW_ARSGW_MGR *lxp_ingw_arsgw_msg;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_arsgw_res_data,0x00,sizeof(lz_arsgw_res_data));
	memset(lz_arsgw_res_field,0x00,sizeof(lz_arsgw_res_field));

	memcpy(lz_arsgw_res_data,axp_ingw_msg->data,sizeof(lz_arsgw_res_data));

	ln_as_tid = atoi(lz_arsgw_res_data);

	lxp_ingw_arsgw_msg = findArsgwMsgMap(ln_as_tid,0);
	if(!lxp_ingw_arsgw_msg){
		Event_Display(MSG_RECV_EVENT, ARSGW_ASTID_FIND_ERR);
		delete axp_ingw_msg;
		return -3;
	}
	ln_session_idx = lxp_ingw_arsgw_msg->session_index;
	delete lxp_ingw_arsgw_msg;
	ln_ret = delArsgwMsgMap(ln_as_tid);//Ï¢ÖÎ£åÎ©îÏãúÏßÄÍ∞Ä Ïò§Î©¥ Î¨¥Ï°∞Í±¥ ÏÇ≠Ï†ú
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER: Delete As Tid => Unkown AS TID[%d]!!!!\n",ln_as_tid);
		delete axp_ingw_msg;
		return -3;
	}

	ln_tid = m_ingw_msg_mgr.createArsTransBodyMsg(lz_body_v,0,0,CMD_ARSGW_EXIT,ln_as_tid);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));
	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_ARSGW,lz_body_size);
	//        printf("header :\n [%s]\n",lz_header_v);
	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============ARSGW EXIT Request msg===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  =======================================================\n");

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = ln_session_idx; //NEW FUNCION
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] ARSGW EXIT Request Send Failed(bd:%d,ch:%d)\n",ln_session_idx,axp_ingw_msg->board,axp_ingw_msg->channel);
		socketClose(ln_fd);
		delete axp_ingw_msg;
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] ARSGW EXIT Request(bd:%d,ch:%d)\n",ln_session_idx,axp_ingw_msg->board,axp_ingw_msg->channel);

	axp_ingw_msg->tid = ln_tid;
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_tid,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] ARSGW EXIT Request Failed to add message map(bd:%d,ch:%d)\n",ln_session_idx,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}

	Event_Display(MSG_SEND_EVENT,ARSGW_EXIT_SEND_MSG);

	g_send_ingw_cnt=g_send_ingw_cnt+1;//080 ?◊Ω?∆Æ ????

	return 0;

}

int INGW_MS_MANAGER::sendResMsgArsgwReq(INGW_MSG *axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_arsgw_res_data[256];
	char lz_arsgw_res_field[4][MAX_TOKEN_LEN];
	char lz_pay_id[24];
	int  ln_arsgw_res_cnt,ln_ret,ln_send_size;
	int  ln_as_tid,ln_result;
	int  ln_fd;
	LLONG_INT ln_tid;

	int ln_head_len;
	char lz_send_buf[256];
	SAM_HEAD lx_sam_msg_head;

	INGW_ARSGW_MGR *lxp_ingw_arsgw_msg;



	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_arsgw_res_data,0x00,sizeof(lz_arsgw_res_data));
	memset(lz_arsgw_res_field,0x00,sizeof(lz_arsgw_res_field));
	memset(lz_pay_id,0x00,sizeof(lz_pay_id));

	memset(lz_send_buf,0x00,sizeof(lz_send_buf));

	lx_sam_msg_head.id = EVENT_EXT_CALL;
	lx_sam_msg_head.board = axp_ingw_msg->board;
	lx_sam_msg_head.channel = axp_ingw_msg->channel;
	lx_sam_msg_head.callid = axp_ingw_msg->callid;

	ln_head_len = sizeof(SAM_HEAD);
	memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);


	memcpy(lz_arsgw_res_data,axp_ingw_msg->data,sizeof(lz_arsgw_res_data));	

	ln_arsgw_res_cnt = StrTok(lz_arsgw_res_data, lz_arsgw_res_field,",");
	if(ln_arsgw_res_cnt == 3){
		ln_result = atoi(lz_arsgw_res_field[0]);
		ln_as_tid = atoi(lz_arsgw_res_field[1]);
		strcpy(lz_pay_id,(char *)lz_arsgw_res_field[2]);//ingw v1.19

		lxp_ingw_arsgw_msg = findArsgwMsgMap(ln_as_tid,0);
		if(!lxp_ingw_arsgw_msg){
			Event_Display(MSG_RECV_EVENT, ARSGW_ASTID_FIND_ERR);
			delete axp_ingw_msg;
			return -2;
		}
		ln_tid = lxp_ingw_arsgw_msg->tid;

	}
	else{
		ln_result = atoi(lz_arsgw_res_field[0]);
		ln_as_tid = atoi(lz_arsgw_res_field[1]);
		strcpy(lz_pay_id,(char *)lz_arsgw_res_field[2]);//ingw v1.19
		ln_tid = (LLONG_INT)atof(lz_arsgw_res_field[3]);
		lxp_ingw_arsgw_msg = findArsgwMsgMap(ln_as_tid,0);
        if(!lxp_ingw_arsgw_msg){
            Event_Display(MSG_RECV_EVENT, ARSGW_ASTID_FIND_ERR);
			delete axp_ingw_msg;
            return -2;
        }
	}

	logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: sendResMsgArsgwReq Print\n");
	logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: Result  = %d\n",ln_result);
	logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: As Tid  = %d\n",ln_as_tid);
	logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: Pay Id  = %s\n",lz_pay_id);
	logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: Tid  = %lld\n",ln_tid);
	/*
	   lxp_ingw_arsgw_msg = findArsgwMsgMap(ln_as_tid,0);
	   if(!lxp_ingw_arsgw_msg){
	   Event_Display(MSG_RECV_EVENT, ARSGW_ASTID_FIND_ERR);
	   return 0;
	   }
	   */
	//	ln_tid = lxp_ingw_arsgw_msg->tid;
	m_ingw_msg_mgr.createRspArsgwBodyMsg(lz_body_v,ln_tid ,ln_result,CMD_ARSGW,ln_as_tid,lz_pay_id);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));
	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_ARSGW,m_ingw_msg_mgr.getASClientName(),lz_body_size);
	//	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_ARSGW,lz_body_size);
	//        printf("header :\n [%s]\n",lz_header_v);
	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============ARSGW  Response msg======================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  =======================================================\n");
	

	ln_send_size = strlen(lz_header_v);
	ln_fd = getSessionFd(lxp_ingw_arsgw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
		msendsig(ln_head_len, SRM_00+axp_ingw_msg->board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] ARSGW Response Send Failed(bd:%d,ch:%d)\n",lxp_ingw_arsgw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete lxp_ingw_arsgw_msg;
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] ARSGW Response(bd:%d,ch:%d)\n",lxp_ingw_arsgw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

	ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
	msendsig(ln_head_len, SRM_00+axp_ingw_msg->board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
	delete lxp_ingw_arsgw_msg;
	delete axp_ingw_msg;

	return 0;

}



int INGW_MS_MANAGER::sendARSGWKeepMsg(INGW_MSG* axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_arsgw_keep_data[256];
	char lz_arsgw_keep_field[4][MAX_TOKEN_LEN];
	int  ln_arsgw_keep_cnt,ln_ret,ln_send_size;
	LLONG_INT  ln_tid;
	int  ln_fd;
	int  ln_as_tid;

	INGW_ARSGW_MGR *lxp_ingw_arsgw_msg;
	lxp_ingw_arsgw_msg = new INGW_ARSGW_MGR;


	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_arsgw_keep_data,0x00,sizeof(lz_arsgw_keep_data));
	memset(lz_arsgw_keep_field,0x00,sizeof(lz_arsgw_keep_field));
	memset(lxp_ingw_arsgw_msg,0x00,INGW_ARSGW_MGR_SIZE);

	memcpy(lz_arsgw_keep_data,axp_ingw_msg->data,sizeof(lz_arsgw_keep_data));

	ln_arsgw_keep_cnt = StrTok(lz_arsgw_keep_data, lz_arsgw_keep_field,",");

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: sendARSGWKeepMsg Print\n");
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Calling = %s\n",(char *)&lz_arsgw_keep_field[0]);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Called  = %s\n",(char *)&lz_arsgw_keep_field[1]);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Subscriber = %s\n",(char *)&lz_arsgw_keep_field[2]);
	/*	
		ln_ret = findArsgwkeepStatus((char *)&lz_arsgw_keep_field[0]); //ingwÏóêÏÑú asTidÏÉÅÌÉúÏ≤òÎ¶¨
		if(ln_ret < 0){
		delete lxp_ingw_arsgw_msg;
		return -4;
		}
		*/
	ln_as_tid = getArsgwAsTid();
	lxp_ingw_arsgw_msg->as_tid = ln_as_tid;
	lxp_ingw_arsgw_msg->board = axp_ingw_msg->board;
	lxp_ingw_arsgw_msg->channel = axp_ingw_msg->channel;
	lxp_ingw_arsgw_msg->callid  = axp_ingw_msg->callid;
	strcpy(lxp_ingw_arsgw_msg->calling,(char *)&lz_arsgw_keep_field[0]);
	makeSendTime(lxp_ingw_arsgw_msg->sendtime);

	ln_tid = m_ingw_msg_mgr.createReqArsTransKeepBodyMsg(lz_body_v,(char *)&lz_arsgw_keep_field[0],(char *)&lz_arsgw_keep_field[1],(char *)&lz_arsgw_keep_field[2],ln_as_tid);

	setBodySizeDf(lz_body_size,strlen(lz_body_v));
	//        printf("body :\n [%s]\n",lz_body_v);
	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_ARSGW,lz_body_size);
	//       printf("header :\n [%s]\n",lz_header_v);

	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============ARSGW KEEP Request msg===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  =======================================================\n");

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_ARSGW); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] ARSGW KEEP Request Send Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);	
		delete lxp_ingw_arsgw_msg;
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] ARSGW KEEP Request(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

	lxp_ingw_arsgw_msg->session_index = axp_ingw_msg->session_index; //NEW FUNCION
	lxp_ingw_arsgw_msg->tid = ln_tid;//ingw msgÍ∞Ä timeoutÏù∏ Í≤ΩÏö∞ Í∞ôÏù¥ ÏÇ≠Ï†úÌïúÎã§.
	axp_ingw_msg->tid = ln_tid;
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_tid,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] ARSGW KEEP Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);	
		delete lxp_ingw_arsgw_msg;
		delete axp_ingw_msg;
		return -2;
	}

	test_astid = ln_as_tid;//test

	ln_ret = addArsgwMsgMap(ln_as_tid,lxp_ingw_arsgw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] ARSGW KEEP Request Failed to add message arsgw map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);	
		delIngwMsg(ln_tid);
		delete lxp_ingw_arsgw_msg;
		return -3;
	}

	Event_Display(MSG_SEND_EVENT,ARSGW_KEEP_SEND_MSG);	

	g_send_ingw_cnt=g_send_ingw_cnt+1;//080 ?◊Ω?∆Æ ????	
	return 0;

}

int INGW_MS_MANAGER::SendLBSMsg(INGW_MSG* axp_ingw_msg)
{

	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_lbs_data[256];
	char lz_lbs_field[4][MAX_TOKEN_LEN];
	int  ln_lbs_cnt,ln_ret,ln_send_size;
	int  ln_Tid;
	int  ln_fd; //NEW FUNCION

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));	
	memset(lz_lbs_data,0x00,sizeof(lz_lbs_data));
	memset(lz_lbs_field,0x00,sizeof(lz_lbs_field));

	memcpy(lz_lbs_data,axp_ingw_msg->data,sizeof(lz_lbs_data));

	ln_lbs_cnt = StrTok(lz_lbs_data,lz_lbs_field,",");
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: Request Service(%s)\n",INGW_SVC_LBS);
	logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: INPUT Parameter(Mdn = [%s], Calling = [%s], Subscriber =  [%s])\n",(char *)&lz_lbs_field[0],(char *)&lz_lbs_field[1],(char *)lz_lbs_field[2]);

	ln_Tid = m_ingw_msg_mgr.createReqLBSBodyMsg(lz_body_v,(char *)&lz_lbs_field[0],(char *)&lz_lbs_field[1],(char *)&lz_lbs_field[2]);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_LBS,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============== LBS Request Message ===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ======================================================\n");

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_LBS); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
	ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
	ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION	
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] LBS Request Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		socketClose(ln_fd);
		delete axp_ingw_msg;
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] LBS Request Successful(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

#ifdef MNB_MODE
	//min.20141107
	LBSLock();
	// 2011.08.24. CHIWOO  ???€∑? ??¡§¿ª ¿ß?? ????
	m_nLBSOutCnt++;

	m_nLBSMsgGap++;
	if (m_nLBSMsgGap <= 0)
		m_nLBSMsgGap = 1;

	LBSUnlock();
#endif
	axp_ingw_msg->tid = ln_Tid;
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_Tid,axp_ingw_msg);	
	if(ln_ret < 0){
#ifdef MNB_MODE
		//min.20141107
		LBSLock();
		// 2011.08.24. CHIWOO  ???€∑? ??¡§¿ª ¿ß?? ????
		m_nLBSOutCnt--;
		m_nLBSMsgGap--;

		LBSUnlock();
#endif
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] LBS Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index, axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}

	Event_Display(MSG_SEND_EVENT,LBS_SEND_MSG);	
	//	printf("INGW_JSON_MANAGER:: LBS Request Msg send complete... \n");

	return 0;
}



int INGW_MS_MANAGER::sendResMsgPBReq(INGW_MSG* axp_ingw_msg)
{

	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_lbs_data[256];
	char lz_lbs_field[5][MAX_TOKEN_LEN];// 20150526 MIN. MAX_TOKEN_LEN ≈©?? ???? -> MAX_TOKEN_LEN 64
	int  ln_lbs_cnt,ln_ret,ln_send_size;
	int  ln_Tid;
	int  ln_result;
	int  ln_fd; //NEW FUNCION


	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_lbs_data,0x00,sizeof(lz_lbs_data));
	memset(lz_lbs_field,0x00,sizeof(lz_lbs_field));

	memcpy(lz_lbs_data,axp_ingw_msg->data,sizeof(lz_lbs_data));

	ln_lbs_cnt = StrTok(lz_lbs_data,lz_lbs_field,",");

    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: Request Service(%s)\n",INGW_SVC_PB);
	logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: INPUT Parameter(Result = [%s], Calling = [%s], Seq = [%s], Common Seq = [%s])\n",(char *)&lz_lbs_field[0],(char *)&lz_lbs_field[1],(char *)lz_lbs_field[2],(char *)lz_lbs_field[3]);

	ln_result = atoi(lz_lbs_field[0]);
	ln_Tid = m_ingw_msg_mgr.createResReroutingBodyMsg(lz_body_v,ln_result,(char *)&lz_lbs_field[1],(char *)&lz_lbs_field[2],(char *)&lz_lbs_field[3]);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	//	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_PB,m_ingw_msg_mgr.getASClientName(),lz_body_size);
	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_PB,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============== PB Request Message ===============\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  =================================================\n");

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_PB); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] PB Request Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		socketClose(ln_fd);
		delete axp_ingw_msg;
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] PB Request Successful(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
	axp_ingw_msg->tid = ln_Tid;
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_Tid,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] PB Reroutin Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}
	//		Event_Display(MSG_SEND_EVENT,LBS_SEND_MSG);

	return 0;
}

int INGW_MS_MANAGER::sendErrResMsgPBReq(char *az_calling,char *az_seq, char *az_comm_seq)
{

	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	int  ln_ret,ln_send_size;
	int  ln_Tid;


	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Result = [%d], Calling = [%s], Seq = [%s], Common Seq = [%s]\n",400,az_calling,az_seq,az_comm_seq);

	ln_Tid = m_ingw_msg_mgr.createResReroutingBodyMsg(lz_body_v,400,az_calling,az_seq,az_comm_seq);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	//  m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_PB,m_ingw_msg_mgr.getASClientName(),lz_body_size);
	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_PB,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============PB Reroutin Response msg===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	ln_send_size = strlen(lz_header_v);
	ln_ret = write(m_sockfd,lz_header_v,ln_send_size);
	if(ln_ret < 0){
		return -1;
	}

	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: PB Reroutin Response Msg send complete... \n");

	return 0;
}


int INGW_MS_MANAGER::sendSmsMessage(INGW_MSG* axp_ingw_msg)
{

	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_pv_data[256];
	char lz_pv_field[24][MAX_TOKEN_LEN];
	char lz_sms_text[256];
	char lz_sms_temp[256];
	char lz_sms_len[48];
	int  ln_text_len;
	int  ln_temp_len;
	int  ln_pv_cnt,ln_ret,ln_send_size;
	int  i,j,ln_total_menu_cnt;
	int  ln_send_flag = 0;
	int  ln_fd;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_pv_data,0x00,sizeof(lz_pv_data));
	memset(lz_pv_field,0x00,sizeof(lz_pv_field));
	memset(lz_sms_text,0x00,sizeof(lz_sms_text));
	memset(lz_sms_temp,0x00,sizeof(lz_sms_temp));
	memset(lz_sms_len,0x00,sizeof(lz_sms_len));

	memcpy(lz_pv_data,axp_ingw_msg->data,sizeof(lz_pv_data));

	ln_pv_cnt = StrTok(lz_pv_data,lz_pv_field,",");
	if(ln_pv_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}	

	if(axp_ingw_msg->nType == PV_CREAT_SMS_SNED_MSG){
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: StrTok Parsing Data Print\n");
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Calling  = [%s]\n",&lz_pv_field[0]);	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Called   = [%s]\n",&lz_pv_field[1]);	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Callback = [%s]\n",&lz_pv_field[2]);	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: WantCharging = [%s]\n",&lz_pv_field[3]);	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: ChargingCode = [%s]\n",&lz_pv_field[4]);	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: ChargingName = [%s]\n",&lz_pv_field[5]);	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: PV Create Number = [%s]\n",&lz_pv_field[6]);	
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: PV Period = [%s]\n",&lz_pv_field[7]);	

		//sms 1

		ln_text_len = sprintf(lz_sms_text,"[1580 ??»≠??«•]\n??«•??»£ %s\n??«•?‚∞£ %s??\n????¡∂»∏?? ??«•¡æ?? ?? 3?œ±??? ????",&lz_pv_field[6],&lz_pv_field[7]);
		/*	
		*/

		m_ingw_msg_mgr.createSMSBodyMsg(lz_body_v,(char *)&lz_pv_field[0], (char *)&lz_pv_field[1], (char *)&lz_pv_field[2],ln_text_len, lz_sms_text, atoi(lz_pv_field[3]), atoi(lz_pv_field[4]),(char *)&lz_pv_field[5]);
		setBodySizeDf(lz_body_size,strlen(lz_body_v));

		m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SMS,lz_body_size);

		setTotalMsgDf(lz_header_v,lz_body_v);

		ln_send_size = strlen(lz_header_v);
		axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_SMS); //NEW FUNCION
        if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    	ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    	ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
		if(ln_ret < 0){
			delete axp_ingw_msg;
			socketClose(ln_fd);
			return -1;
		}
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============SMS Message===================\n");
		logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============================================\n");

	}
	else if(axp_ingw_msg->nType == PV_STAT_SMS_SNED_MSG){
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: StrTok Parsing Data Print\n");
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Calling  = [%s]\n",&lz_pv_field[0]);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Called   = [%s]\n",&lz_pv_field[1]);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Callback = [%s]\n",&lz_pv_field[2]);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: WantCharging = [%s]\n",&lz_pv_field[3]);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: ChargingCode = [%s]\n",&lz_pv_field[4]);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: ChargingName = [%s]\n",&lz_pv_field[5]);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Total Vote Cnt = [%d]\n",atoi(lz_pv_field[6]));
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Total Menu Cnt = [%d]\n",atoi(lz_pv_field[7]));
		ln_total_menu_cnt = atoi(lz_pv_field[7]);
		for(i = 0 ; i < ln_total_menu_cnt ; i++){
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: No.%d = [%d]\n",i+1,atoi(lz_pv_field[i+8]));

		}

		i=1;

		ln_text_len = sprintf(lz_sms_text,"[1580 ??»≠??«•]\n?? ??«•?? %s«•\n",&lz_pv_field[6]);
		while(1){

			memcpy(lz_sms_temp,lz_sms_text,strlen(lz_sms_text));
			ln_temp_len = ln_text_len;

			ln_text_len += sprintf(lz_sms_text+ln_text_len,"%d?? %s«•\n",i,&lz_pv_field[i+7]);

			if(ln_text_len > 80){
				memcpy(lz_sms_text,lz_sms_temp,sizeof(lz_sms_temp));
				i--;
				ln_text_len = 0;	

				m_ingw_msg_mgr.createSMSBodyMsg(lz_body_v,(char *)&lz_pv_field[0], (char *)&lz_pv_field[1], (char *)&lz_pv_field[2],ln_temp_len, lz_sms_text, atoi(lz_pv_field[3]), atoi(lz_pv_field[4]),(char *)&lz_pv_field[5]);
				setBodySizeDf(lz_body_size,strlen(lz_body_v));

				m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SMS,lz_body_size);

				setTotalMsgDf(lz_header_v,lz_body_v);

				ln_send_size = strlen(lz_header_v);
				axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_SMS); //NEW FUNCION
                if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    			ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    			ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
				if(ln_ret < 0){
					delete axp_ingw_msg;
					socketClose(ln_fd);
					return -1;
				}
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============SMS Message===================\n");
				logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============================================\n");

				memset(lz_sms_text,0x00,sizeof(lz_sms_text));
				memset(lz_sms_temp,0x00,sizeof(lz_sms_temp));
				memset(lz_sms_len,0x00,sizeof(lz_sms_len));
				memset(lz_body_v,0x00,sizeof(lz_body_v));
				memset(lz_body_size,0x00,sizeof(lz_body_size));
				memset(lz_header_v,0x00,sizeof(lz_header_v));
			}
			if(i==ln_total_menu_cnt) break;
			i++;

		}

		m_ingw_msg_mgr.createSMSBodyMsg(lz_body_v,(char *)&lz_pv_field[0], (char *)&lz_pv_field[1], (char *)&lz_pv_field[2],ln_text_len, lz_sms_text, atoi(lz_pv_field[3]), atoi(lz_pv_field[4]),(char *)&lz_pv_field[5]);
		setBodySizeDf(lz_body_size,strlen(lz_body_v));

		m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SMS,lz_body_size);

		setTotalMsgDf(lz_header_v,lz_body_v);

		ln_send_size = strlen(lz_header_v);
		axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_SMS); //NEW FUNCION
        if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    	ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    	ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
		if(ln_ret < 0){
			delete axp_ingw_msg;
			return -1;
		}
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============SMS Message===================\n");
		logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
		logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============================================\n");


	}
	else{
		delete axp_ingw_msg;
		return -2;
	}
	delete axp_ingw_msg;
	return 0;

}

//CCGENESYSGW MIN 2015.10.20
int INGW_MS_MANAGER::sendSRCmd1Message(INGW_MSG* axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_seq_key[24];
	char lz_temp_seq[24];
	char lz_data[512];
	char lz_field[12][CTN_MAX_LEN];
	int  ln_send_size,ln_seq_len;
	int  ln_ret;
	int	 ln_Tid;
	int	 ln_fd;
	int  i,j,ln_cnt;
	LLONG_INT ln_key; 

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_field,0x00,sizeof(lz_field));
	memset(lz_seq_key,0x00,sizeof(lz_seq_key));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}	

	m_ingw_msg_mgr.makeAsSeqKey(lz_seq_key);
	ln_seq_len = strlen(m_ingw_msg_mgr.getASClientName());
	sprintf(lz_temp_seq,"%s",lz_seq_key+ln_seq_len);
	ln_key =(LLONG_INT)atof(lz_temp_seq);
	/*req rerouting*/
	m_ingw_msg_mgr.createReqSRReroutingBodyMsg(lz_body_v,ln_key,1,lz_seq_key,(char *)&lz_field[0],(char *)&lz_field[1],(char *)&lz_field[2]);	
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SR,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_SR); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
    if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] SR Cmd1 Request Send Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
        return -1;
    }
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] SR Cmd1 Request(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
	axp_ingw_msg->tid = ln_key;
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_key,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] SR Cmd1 Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}

	//Event_Display(MSG_SEND_EVENT,LBS_SEND_MSG);
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: SRCmd1 Request Msg send complete... \n");
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============SR Cmd1 Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	return 0;

}
//CCGENESYSGW MIN 2015.10.20
int INGW_MS_MANAGER::sendSRCmd3Message(INGW_MSG* axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_seq_key[24];
	char lz_temp_seq[24];
	char lz_data[512];
	char lz_field_list[12][CTN_MAX_LEN];
	char lz_field_list2[12][CTN_MAX_LEN];
	char lz_field[12][CTN_MAX_LEN];
	char *lp_field;
	char *lp_seq;
	int  ln_send_size,ln_seq_len;
	int  ln_ret;
	int  ln_cmd;
	int  ln_fd;
	int  i,j,ln_cnt;
	int  ln_ret_chk=0;
	LLONG_INT ln_key;
	INGW_MSG *lxp_ingw_msg;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_field,0x00,sizeof(lz_field));
	memset(lz_field_list,0x00,sizeof(lz_field_list));
	memset(lz_field_list2,0x00,sizeof(lz_field_list));
	memset(lz_seq_key,0x00,sizeof(lz_seq_key));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}

	lp_field = (char *)&lz_field[5][0];  //routing list
	ln_cnt = StrTok2(lp_field,lz_field_list," ");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}

	lp_field = (char *)&lz_field[6][0];  //result list
	ln_cnt = StrTok2(lp_field,lz_field_list2," ");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}

	ln_cmd = atoi((char *)&lz_field[0]);

	lp_seq = (char *)&lz_field[1];
	ln_seq_len = strlen(m_ingw_msg_mgr.getASClientName());
	sprintf(lz_temp_seq,"%s",lp_seq+ln_seq_len);
	ln_key =(LLONG_INT)atof(lz_temp_seq);

	for(i = 0;i < ln_cnt; i++){
		if(!strcmp((char *)lz_field_list2[i],"200")){
			ln_ret_chk++;
		}
	}

	lxp_ingw_msg = getFindIngwMsg2(ln_key); //NEW FUNCION
	ln_fd = getSessionFd(lxp_ingw_msg->session_index);//NEW FUNCION
	if(ln_cmd==3 && ln_ret_chk==0){ // 2015.11.23 min ?????? ???? ?????? ???? key ??¡¶
		logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: Delete SR Seq key = %lld\n",ln_key);
		delIngwMsg(ln_key); 
	}
	/*req rerouting*/

	m_ingw_msg_mgr.createReqSRRTResBodyMsg(lz_body_v,ln_key,ln_cmd,(char *)&lz_field[1],(char *)&lz_field[2],(char *)&lz_field[3],(char *)&lz_field[4],lz_field_list,lz_field_list2,ln_cnt,(char *)&lz_field[7],(char *)&lz_field[8]);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SR,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] SR Cmd%d Request Send Failed(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,ln_cmd,lxp_ingw_msg->board,lxp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}

	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] SR Cmd%d Request(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,ln_cmd,lxp_ingw_msg->board,lxp_ingw_msg->channel);
	//Event_Display(MSG_SEND_EVENT,LBS_SEND_MSG);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============SR Cmd%d Message===================\n",ln_cmd);
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	delete axp_ingw_msg;

	return 0;

}

int INGW_MS_MANAGER::sendSRCmd10Message(INGW_MSG* axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_temp_seq[24];
	char lz_data[512];
	char lz_field_list[12][CTN_MAX_LEN];
	char lz_field_list2[12][CTN_MAX_LEN];
	char lz_field[12][CTN_MAX_LEN];
	char *lp_field,*lp_seq;
	int  ln_send_size,ln_seq_len;
	int  ln_ret;
	int  ln_Tid;
	int  ln_fd;
	int  i,j,ln_cnt;
	LLONG_INT ln_key;
	INGW_MSG *lxp_ingw_msg;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_field,0x00,sizeof(lz_field));
	memset(lz_field_list,0x00,sizeof(lz_field_list));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}

	lp_seq = (char *)&lz_field[0];
	ln_seq_len = strlen(m_ingw_msg_mgr.getASClientName());
	sprintf(lz_temp_seq,"%s",lp_seq+ln_seq_len);
	ln_key =(LLONG_INT)atof(lz_temp_seq);

	lxp_ingw_msg = getFindIngwMsg2(ln_key); //NEW FUNCION
    ln_fd = getSessionFd(lxp_ingw_msg->session_index);//NEW FUNCION
	if(!strcmp((char *)lz_field[7],"200")){ 
		logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: Delete SR Seq key = %lld\n",ln_key);
		delIngwMsg(ln_key);
	}
	/*req rerouting*/
	m_ingw_msg_mgr.createSRCallExitBodyMsg(lz_body_v,ln_key,(char *)&lz_field[0],(char *)&lz_field[1],(char *)&lz_field[2],(char *)&lz_field[3],(char *)&lz_field[4],(char *)&lz_field[5],(char *)&lz_field[6]);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SR,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION	
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] ARSGW EXIT Request Send Failed(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,lxp_ingw_msg->board,lxp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] SR Cmd10 Request(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,lxp_ingw_msg->board,lxp_ingw_msg->channel);
	//Event_Display(MSG_SEND_EVENT,LBS_SEND_MSG);
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: SR Cmd10 Request Msg send complete... \n");
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============SR Cmd10 Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	delete axp_ingw_msg;

	return 0;

}

int INGW_MS_MANAGER::sendSRCmd11Message(INGW_MSG* axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_seq_key[24];
	char lz_temp_seq[24];
	char lz_data[512];
	char lz_send_buf[1024];
	char lz_field[12][CTN_MAX_LEN];
	int  ln_send_size,ln_seq_len,ln_head_len;
	int  ln_ret;
	int	 ln_Tid;
	int  ln_fd;
	int  i,j,ln_cnt;
	LLONG_INT ln_key; 
	LLONG_INT ln_result; 
	SAM_HEAD lx_sam_msg_head;


	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_field,0x00,sizeof(lz_field));
	memset(lz_seq_key,0x00,sizeof(lz_seq_key));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));
	memset(&lx_sam_msg_head,0x00,sizeof(SAM_HEAD));
	memset(lz_send_buf,0x00,sizeof(lz_send_buf));


	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}	

	m_ingw_msg_mgr.makeAsSeqKey(lz_seq_key);
	ln_seq_len = strlen(m_ingw_msg_mgr.getASClientName());
	sprintf(lz_temp_seq,"%s",lz_seq_key+ln_seq_len);
	ln_key =(LLONG_INT)atof(lz_temp_seq);
	/*req rerouting*/
	m_ingw_msg_mgr.createReqSRReroutingBodyMsg(lz_body_v,ln_key,11,lz_seq_key,(char *)&lz_field[0],(char *)&lz_field[1],(char *)&lz_field[2]);	
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SR,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_SR); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] SR Cmd11 Request Send Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] SR Cmd11 Request(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
	axp_ingw_msg->tid = ln_key;
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_key,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] SR Cmd11 Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}


	lx_sam_msg_head.id = EVENT_EXT_CALL;
	lx_sam_msg_head.board = axp_ingw_msg->board;
	lx_sam_msg_head.channel = axp_ingw_msg->channel;
	lx_sam_msg_head.callid = axp_ingw_msg->callid;

	ln_result = 200;
	ln_head_len = sizeof(SAM_HEAD);
	memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

	ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, ln_result, PARAM_ETX);
	ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "seq_key", PARAM_STX,lz_seq_key, PARAM_ETX);

	msendsig(ln_head_len, SRM_00+lx_sam_msg_head.board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBUS SEND SR CMD11 Res: %s, len = %d\n",lz_send_buf+sizeof(SAM_HEAD),ln_head_len);

	//Event_Display(MSG_SEND_EVENT,LBS_SEND_MSG);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============SR Cmd11 Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	return 0;

}

int INGW_MS_MANAGER::sendSRCmd12Message(INGW_MSG* axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_seq_key[24];
	char lz_temp_seq[24];
	char lz_data[512];
	char lz_field[12][CTN_MAX_LEN];
	char *lp_seq;
	int  ln_send_size,ln_seq_len;
	int  ln_ret;
	int	 ln_Tid;
	int  ln_fd;
	int  i,j,ln_cnt;
	LLONG_INT ln_key;
	INGW_MSG *lxp_ingw_msg; 

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_field,0x00,sizeof(lz_field));
	memset(lz_seq_key,0x00,sizeof(lz_seq_key));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}	


	lp_seq = (char *)&lz_field[0];
	ln_seq_len = strlen(m_ingw_msg_mgr.getASClientName());
	sprintf(lz_temp_seq,"%s",lp_seq+ln_seq_len);
	ln_key =(LLONG_INT)atof(lz_temp_seq);

	lxp_ingw_msg = getFindIngwMsg2(ln_key); //NEW FUNCION
    ln_fd = getSessionFd(lxp_ingw_msg->session_index);//NEW FUNCION
	delIngwMsg(ln_key);
	logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: Delete SR Seq key = %lld\n",ln_key);

	/*req rerouting*/
	m_ingw_msg_mgr.createReqSRReroutingBodyMsg(lz_body_v,ln_key,12,(char *)&lz_field[0],(char *)&lz_field[1],(char *)&lz_field[2],(char *)&lz_field[3]);	
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SR,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] SR Cmd12 Request Send Failed(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,lxp_ingw_msg->board,lxp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] SR Cmd12 Request(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,lxp_ingw_msg->board,lxp_ingw_msg->channel);

	//Event_Display(MSG_SEND_EVENT,LBS_SEND_MSG);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============SR Cmd12 Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	return 0;

}
void INGW_MS_MANAGER::analysisSrMsg(char *az_ingw_body)
{
	LLONG_INT ln_tid,ln_key;
	int ln_head_len=0;
	int ln_ret,i;
	int ln_seq_len;
	short ln_board,ln_channel;
	unsigned int ln_callid;

	char lz_temp_seq[24];
	char lz_routing[128];
	char lz_send_buf[1024];
	char lz_body_buf[MAX_RECV_BUF_SIZE];

	SAM_HEAD lx_sam_msg_head;
	INGW_MSG      *lxp_ingw_msg;
	INGW_COMM_BODY lx_ingw_comm_body;
	RES_SR_MSG_CMD2 lx_sr_body;

	memset(lz_routing,0x00,sizeof(lz_routing));
	memset(&lx_sam_msg_head,0x00,sizeof(SAM_HEAD));
	memset(lz_send_buf,0x00,sizeof(lz_send_buf));
	memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
	memset(&lx_sr_body,0x00,sizeof(RES_SR_MSG_CMD2));
	memset(lz_body_buf,0x00,sizeof(lz_body_buf));


	ln_ret = m_ingw_msg_mgr.getResSRRoutingBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_sr_body);
	if(ln_ret < 0){
		Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: body\n %s\n",az_ingw_body);
		return;
	}

	for(i=0;i<ARR_MAX_CNT;i++){
		if(lx_sr_body.Rerouting[i][0]==0x00){
			//						lz_routing[strlen(lz_routing)-1]=0x00;
			break;
		}
	//	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Rerouting[%d] = %s\n",i,lx_sr_body.Rerouting[i]);
		//				ln_head_len += sprintf(lz_routing+ln_head_len,"%s,",lx_sr_body.Rerouting[i]);
	}

	if(lx_sr_body.Cmd==2){
		ln_tid = lx_ingw_comm_body.tid;
		lxp_ingw_msg = getFindIngwMsg2(ln_tid);
		if(!lxp_ingw_msg){
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find Tid[%lld]\n",ln_tid);
			return;
		}

		ln_board = lxp_ingw_msg->board;
		ln_channel = lxp_ingw_msg->channel;
		ln_callid = lxp_ingw_msg->callid;

		if(ln_board >=0 && ln_channel >=0){
			lx_sam_msg_head.id = EVENT_EXT_CALL;
			lx_sam_msg_head.board = ln_board;
			lx_sam_msg_head.channel = ln_channel;
			lx_sam_msg_head.callid = ln_callid;

			ln_head_len = sizeof(SAM_HEAD);
			memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

			if(lx_ingw_comm_body.result != 200){
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
				msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
				Event_Display(MSG_RECV_EVENT,XBUS_SEND_ERR);
			}
			else{
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "sr_cmd", PARAM_STX, lx_sr_body.Cmd, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "seq_key", PARAM_STX, lx_sr_body.Seq, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_1", PARAM_STX,lx_sr_body.Rerouting[0], PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_2", PARAM_STX, lx_sr_body.Rerouting[1], PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_3", PARAM_STX, lx_sr_body.Rerouting[2], PARAM_ETX);

				msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
				logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] SR Cmd2 Response(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,lxp_ingw_msg->board,lxp_ingw_msg->channel);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================SR CMD2 RESPONSE MSG PARSING========================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Seq = %s, Routing Nb1 = %s, Routing Nb2 = %s, Routing Nb3 = %s\n",lx_sr_body.Seq,lx_sr_body.Rerouting[0],lx_sr_body.Rerouting[1],lx_sr_body.Rerouting[2]);

				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBUS SEND SR CMD2: %s, len = %d\n",lz_send_buf+sizeof(SAM_HEAD),ln_head_len);
				Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);
			}	
		}
		else{
			Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
		}
	}
	else if(lx_sr_body.Cmd==4 || lx_sr_body.Cmd==6 ){
		ln_tid = lx_ingw_comm_body.tid;
		lxp_ingw_msg = getFindIngwMsg2(ln_tid);
		if(!lxp_ingw_msg){
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find Tid[%lld]\n",ln_tid);
			return;
		}
		ln_board = lxp_ingw_msg->board;
		ln_channel = lxp_ingw_msg->channel;
		ln_callid = lxp_ingw_msg->callid;

		if(ln_board >=0 && ln_channel >=0){
			lx_sam_msg_head.id = EVENT_EXT_CALL;
			lx_sam_msg_head.board = ln_board;
			lx_sam_msg_head.channel = ln_channel;
			lx_sam_msg_head.callid = ln_callid;

			ln_head_len = sizeof(SAM_HEAD);
			memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

			//                     if(lx_ingw_comm_body.result != 0){
			//                           ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			//                         msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
			//                       Event_Display(MSG_RECV_EVENT,XBUS_SEND_ERR);
			//             }
			//           else{
			ln_head_len += sprintf(lz_send_buf+ln_head_len,EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Connect_Request", PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "event_code", PARAM_STX, 13058, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "sr_cmd", PARAM_STX, lx_sr_body.Cmd, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "seq_key", PARAM_STX, lx_sr_body.Seq, PARAM_ETX);
			//ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing", PARAM_STX, lz_routing, PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_1", PARAM_STX,lx_sr_body.Rerouting[0], PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_2", PARAM_STX, lx_sr_body.Rerouting[1], PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_3", PARAM_STX, lx_sr_body.Rerouting[2], PARAM_ETX);

			msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
			logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] SR Cmd%d Response(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,lx_sr_body.Cmd,lxp_ingw_msg->board,lxp_ingw_msg->channel);
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================SR CMD%d RESPONSE MSG PARSING========================\n",lx_sr_body.Cmd);
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Seq = %s, Routing Nb1 = %s, Routing Nb2 = %s, Routing Nb3 = %s\n",lx_sr_body.Seq,lx_sr_body.Rerouting[0],lx_sr_body.Rerouting[1],lx_sr_body.Rerouting[2]);
			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBUS SEND SR Res: %s, len = %d\n",lz_send_buf+sizeof(SAM_HEAD),ln_head_len);
			Event_Display(MSG_RECV_EVENT,XBUS_SEND_SUCC);
			//         }
		}
		else{
			Event_Display(MSG_RECV_EVENT,UNKNOWN_MSG);
		}
	}
	return ;
}



void INGW_MS_MANAGER::analysisVDSMsg(char *az_ingw_body)
{
	LLONG_INT ln_tid,ln_key;
	int ln_head_len=0;
	int ln_ret,ln_cmd;
	int ln_seq_len;
	short ln_board,ln_channel;
	unsigned int ln_callid;

	char lz_temp_seq[24];
	char lz_routing[128];
	char lz_send_buf[1024];
	char lz_body_buf[MAX_RECV_BUF_SIZE];

	SAM_HEAD lx_sam_msg_head;
	INGW_MSG      *lxp_ingw_msg;
	INGW_COMM_BODY lx_ingw_comm_body;
	VD_MSG_CMD4  lx_vd_cmd4;
	VD_MSG_CMD6  lx_vd_cmd6;

	memset(lz_routing,0x00,sizeof(lz_routing));
	memset(&lx_sam_msg_head,0x00,sizeof(SAM_HEAD));
	memset(lz_send_buf,0x00,sizeof(lz_send_buf));
	memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
	memset(lz_body_buf,0x00,sizeof(lz_body_buf));
	memset(&lx_vd_cmd4,0x00,VD_MSG_CMD4_SIZE);
	memset(&lx_vd_cmd6,0x00,VD_MSG_CMD6_SIZE);

//	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Recv body\n%s\n",az_ingw_body);

	ln_cmd = m_ingw_msg_mgr.getCmdARSGWBodyMsg(az_ingw_body);
	if(ln_cmd<0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: VDS Not Find Field[Cmd]\n");
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: body\n %s\n",az_ingw_body);
		return ;
	}

	if(ln_cmd == 4){
		ln_ret = m_ingw_msg_mgr.getResVDReroutingBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_vd_cmd4);
		if(ln_ret < 0){
			Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: body\n %s\n",az_ingw_body);
			return;
		}

		ln_tid = lx_ingw_comm_body.tid;
		lxp_ingw_msg = getFindIngwMsg2(ln_tid);
		if(!lxp_ingw_msg){
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find Tid[%lld]\n",ln_tid);
			return;
		}

		ln_board = lxp_ingw_msg->board;
		ln_channel = lxp_ingw_msg->channel;
		ln_callid = lxp_ingw_msg->callid;
		if(ln_board >=0 && ln_channel >=0){
			lx_sam_msg_head.id = EVENT_EXT_CALL;
			lx_sam_msg_head.board = ln_board;
			lx_sam_msg_head.channel = ln_channel;
			lx_sam_msg_head.callid = ln_callid;

			ln_head_len = sizeof(SAM_HEAD);
			memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);
			logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] VDS CMD4 Response(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,lxp_ingw_msg->board,lxp_ingw_msg->channel);
			if(lx_vd_cmd4.Result == 0){//success
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "seq_key", PARAM_STX, lx_vd_cmd4.Seq, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "calling_id", PARAM_STX, lx_vd_cmd4.Calling, PARAM_ETX);
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,200, PARAM_ETX);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================VDS CMD4 RESPONSE MSG PARSING========================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Result = %d, Seq = %s, Calling = %s\n",lx_vd_cmd4.Result,lx_vd_cmd4.Seq,lx_vd_cmd4.Calling);
			}
			else{
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,100, PARAM_ETX);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================VDS CMD4 RESPONSE MSG PARSING========================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Result = %d, Seq = %s\n",lx_vd_cmd4.Result,lx_vd_cmd4.Seq);
			}
			msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);

			logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBUS SEND VDS CMD4: len = %d\n",ln_head_len);
		}


	}
	else{
		ln_ret = m_ingw_msg_mgr.getResVDReroutingBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_vd_cmd6);
		if(ln_ret < 0){
			Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: body\n %s\n",az_ingw_body);
			return;
		}

		ln_tid = lx_ingw_comm_body.tid;
		//  lxp_ingw_msg = getFindIngwMsg2(ln_tid);
		lxp_ingw_msg = getFindIngwMsg(ln_tid);
		if(!lxp_ingw_msg){
			logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find Tid[%lld]\n",ln_tid);
			return;
		}

		ln_board = lxp_ingw_msg->board;
		ln_channel = lxp_ingw_msg->channel;
		ln_callid = lxp_ingw_msg->callid;
		if(ln_board >=0 && ln_channel >=0){
			lx_sam_msg_head.id = EVENT_EXT_CALL;
			lx_sam_msg_head.board = ln_board;
			lx_sam_msg_head.channel = ln_channel;
			lx_sam_msg_head.callid = ln_callid;

			ln_head_len = sizeof(SAM_HEAD);
			memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);
			
			logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] VDS CMD6 Response(bd:%d,ch:%d)\n",lxp_ingw_msg->session_index,lxp_ingw_msg->board,lxp_ingw_msg->channel);
			ln_head_len += sprintf(lz_send_buf+ln_head_len,EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Connect_Request", PARAM_ETX);
			ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "event_code", PARAM_STX, 13058, PARAM_ETX);
			if(lx_vd_cmd6.Result == 0){//success
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================VDS CMD6 RESPONSE MSG PARSING========================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Seq = %s, Result = %d\n",lx_vd_cmd6.Seq,lx_vd_cmd6.Result);
				if(strlen(lx_vd_cmd6.Keyword)){
					ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,200, PARAM_ETX);
					ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "flag", PARAM_STX,1, PARAM_ETX);
					ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "keyword", PARAM_STX, lx_vd_cmd6.Keyword, PARAM_ETX);
					logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Flag(1)  Keyword = %d\n",lx_vd_cmd6.Keyword);
				}
				else{
					ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,200, PARAM_ETX);
					ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "flag", PARAM_STX,2, PARAM_ETX);
					ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "keyword", PARAM_STX, lx_vd_cmd6.SubNumber, PARAM_ETX);
					logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Flag(1)  Keyword = %d\n",lx_vd_cmd6.SubNumber);
				}
			}
			else{
				ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,lx_vd_cmd6.Result, PARAM_ETX);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================VDS CMD6 RESPONSE MSG PARSING========================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Seq = %s, Result = %d\n",lx_vd_cmd6.Seq,lx_vd_cmd6.Result);
				/*
				   if(lx_vd_cmd6.Result == -1)
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,101, PARAM_ETX);
				   else if(lx_vd_cmd6.Result == -2)
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,102, PARAM_ETX);
				   else if(lx_vd_cmd6.Result == -3)
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,103, PARAM_ETX);
				   else if(lx_vd_cmd6.Result == -4)
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,104, PARAM_ETX);
				   else if(lx_vd_cmd6.Result == -5)
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,105, PARAM_ETX);
				   else if(lx_vd_cmd6.Result == -6)
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,106, PARAM_ETX);
				   else if(lx_vd_cmd6.Result == -7)
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,107, PARAM_ETX);
				   else if(lx_vd_cmd6.Result == -8)
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,108, PARAM_ETX);
				   else
				   ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "result_code", PARAM_STX,100, PARAM_ETX);
				   */
			}

			if(lx_vd_cmd6.Result != -6){
				msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
				logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER: XBUS SEND VDS CMD6: len = %d\n",ln_head_len);
			}
		}    

		delete lxp_ingw_msg;
	}

	return ;

}

void INGW_MS_MANAGER::analysisINFEMsg(int an_fd,char *az_ingw_body)
{
    LLONG_INT ln_tid,ln_key;
    int ln_head_len=0;
    int ln_result = INFE_SUCCESS;
    int ln_ret,ln_cmd,ln_rt_cnt=0;
    int ln_seq_len,ln_send_size;
    int ln_fd;
    short ln_board,ln_channel;
    unsigned int ln_callid;
    
    char lz_astid[24+1];
    char lz_send_buf[MAX_RECV_BUF_SIZE];
    char lz_body_buf[MAX_RECV_BUF_SIZE];
    char lz_body_size[17];

    SAM_HEAD lx_sam_msg_head;
    INGW_COMM_BODY lx_ingw_comm_body;
    INGW_MSG      *lxp_ingw_msg;
    INGW_INFE_MSG *lxp_infe_msg;
    INFE_CC_REQ lx_infe_cc_req;
    INFE_CC_START_RES lx_infe_cc_start_res;
    INFE_CC_STATUS_REQ lx_infe_cc_status_req;

    memset(lz_astid,0x00,sizeof(lz_astid));
    memset(lz_send_buf,0x00,sizeof(lz_send_buf));
    memset(lz_body_buf,0x00,sizeof(lz_body_buf));
    memset(&lx_sam_msg_head,0x00,sizeof(lx_sam_msg_head));
    memset(&lx_ingw_comm_body,0x00,sizeof(lx_ingw_comm_body));
    memset(&lx_infe_cc_start_res,0x00,sizeof(lx_infe_cc_start_res));
    memset(&lx_infe_cc_status_req,0x00,sizeof(lx_infe_cc_status_req));
    memset(&lx_infe_cc_req,0x00,sizeof(lx_infe_cc_req));

    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Body Msg\n%s\n",az_ingw_body);
    
    ln_cmd = m_ingw_msg_mgr.getCmdINFEBodyMsg(az_ingw_body);

    if(ln_cmd == CMD_INFE_CC_START){
        ln_ret = m_ingw_msg_mgr.getINFECCStartResBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_infe_cc_start_res);
        if(ln_ret < 0){
            Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
            return;
        }
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================INFE CC START  RESPONSE MSG PARSING========================\n");
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: API = %s, AsTid = %s\n",lx_infe_cc_start_res.API,lx_infe_cc_start_res.AsTid);

        ln_tid = lx_ingw_comm_body.tid;
        lxp_ingw_msg = getFindIngwMsg(ln_tid);
        if(!lxp_ingw_msg){
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find Tid[%lld]\n",ln_tid);
            return;
        }
        lxp_infe_msg = findInfeMsgMap(lx_infe_cc_start_res.AsTid);
        if(!lxp_infe_msg){
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find AsTid[%s]\n",lx_infe_cc_start_res.AsTid);
            return;
        }

        ln_board = lxp_ingw_msg->board;
        ln_channel = lxp_ingw_msg->channel;
        ln_callid = lxp_ingw_msg->callid;

        if(ln_board >=0 && ln_channel >=0){
            lx_sam_msg_head.id = EVENT_EXT_CALL;
            lx_sam_msg_head.board = ln_board;
            lx_sam_msg_head.channel = ln_channel;
            lx_sam_msg_head.callid = ln_callid;

            ln_head_len = sizeof(SAM_HEAD);
            memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

            if(lx_ingw_comm_body.result != 0){
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "as_tid", PARAM_STX, lx_infe_cc_start_res.AsTid, PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
                msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
              //  Event_Display(MSG_RECV_EVENT,XBUS_SEND_ERR);
            }
            else{
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "as_tid", PARAM_STX, lx_infe_cc_start_res.AsTid, PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
                msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);

            }
        }
        delete lxp_ingw_msg;
    }
    else if(ln_cmd == CMD_INFE_CC_STATUS){
         ln_ret = m_ingw_msg_mgr.getINFEStatusSelectReqBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_infe_cc_status_req);
        if(ln_ret < 0){
            Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
            return;
        }
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================INFE CC STATUS  REQUEST MSG PARSING========================\n");
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: API = %s, AsTid = %s\n",lx_infe_cc_status_req.API,lx_infe_cc_status_req.AsTid);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Calling = %s, Called = %s, Subscriber = %s\n",lx_infe_cc_status_req.Calling , lx_infe_cc_status_req.Called ,lx_infe_cc_status_req.Subscriber);

        lxp_infe_msg = findInfeMsgMap(lx_infe_cc_status_req.AsTid);
        if(!lxp_infe_msg){
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find AsTid[%s]\n",lx_infe_cc_status_req.AsTid);
            ln_result = INFE_NOT_EXIST_ASTID;
            m_ingw_msg_mgr.createINFEStatusSelectResBodyMsg(lz_body_buf,lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_infe_cc_status_req.AsTid,lx_infe_cc_status_req.Calling , lx_infe_cc_status_req.Called ,lx_infe_cc_status_req.Subscriber,ln_result);
            setBodySizeDf(lz_body_size,strlen(lz_body_buf));
            m_ingw_msg_mgr.createHeaderMsg(lz_send_buf,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_INFE,lz_body_size);
            setTotalMsgDf(lz_send_buf,lz_body_buf);

            ln_send_size = strlen(lz_send_buf);
            ln_ret = writeSocketFd(an_fd,lz_send_buf,ln_send_size);//NEW FUNCION
            if(ln_ret < 0){
                logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::INFE CC Status Request Send Failed\n");
                socketClose(an_fd);
                return;
            }
            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============INFE CC Status Response Message===================\n");
            logprintf(DEBUG_LEVEL1,"%s\n",lz_send_buf);
            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================================\n");
            return;
        }

        m_ingw_msg_mgr.createINFEStatusSelectResBodyMsg(lz_body_buf,lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_infe_cc_status_req.AsTid,lx_infe_cc_status_req.Calling , lx_infe_cc_status_req.Called ,lx_infe_cc_status_req.Subscriber,ln_result);
        setBodySizeDf(lz_body_size,strlen(lz_body_buf));
        m_ingw_msg_mgr.createHeaderMsg(lz_send_buf,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_INFE,lz_body_size);    
        setTotalMsgDf(lz_send_buf,lz_body_buf);

        ln_send_size = strlen(lz_send_buf);
        ln_fd = getSessionFd(lxp_infe_msg->session_index);//NEW FUNCION
        ln_ret = writeSocketFd(ln_fd,lz_send_buf,ln_send_size);//NEW FUNCION
        if(ln_ret < 0){
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d]  INFE CC Status Request Send Failed(bd:%d,ch:%d)\n",lxp_infe_msg->session_index,lxp_infe_msg->board,lxp_infe_msg->channel);
            socketClose(ln_fd);
            return;
        }
        logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] INFE CC Status Update Request(bd:%d,ch:%d)\n",lxp_infe_msg->session_index,lxp_infe_msg->board,lxp_infe_msg->channel);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============INFE CC Status Request Message===================\n");
        logprintf(DEBUG_LEVEL1,"%s\n",lz_send_buf);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");
    }
    else if(ln_cmd == CMD_INFE_CC){
         ln_ret = m_ingw_msg_mgr.getINFECCReqBodyMsg(az_ingw_body,&lx_ingw_comm_body,&lx_infe_cc_req);
        if(ln_ret < 0){
            Event_Display(MSG_RECV_EVENT,MSG_PARSING_ERR);
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Body Msg\n %s\n",az_ingw_body);
            return;
        }
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ==================INFE CC   RESPONSE MSG PARSING========================\n");
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Tid = %lld, Seq = %lld, Svc = %lld, Result = %lld\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: API = %s, AsTid = %s\n",lx_infe_cc_req.API,lx_infe_cc_req.AsTid);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Calling = %s, Called = %s, Subscriber = %s\n",lx_infe_cc_req.Calling,lx_infe_cc_req.Called,lx_infe_cc_req.Subscriber);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Method = %s, MethodSeq = %d\n",lx_infe_cc_req.Method,lx_infe_cc_req.MethodSeq);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: RoutingNumbers1~5 = %s,%s,%s,%s,%s\n",&lx_infe_cc_req.RoutingNumbers[0],&lx_infe_cc_req.RoutingNumbers[1],&lx_infe_cc_req.RoutingNumbers[2],&lx_infe_cc_req.RoutingNumbers[3],&lx_infe_cc_req.RoutingNumbers[4]);

        lxp_infe_msg = findInfeMsgMap(lx_infe_cc_req.AsTid);
        if(!lxp_infe_msg){
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find AsTid[%s]\n",lx_infe_cc_req.AsTid);
            m_ingw_msg_mgr.createINFECCAckBodyMsg(lz_body_buf,lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,ln_cmd,lx_infe_cc_req.AsTid,INFE_NOT_EXIST_ASTID);
            setBodySizeDf(lz_body_size,strlen(lz_body_buf));
            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: Body Size = %s\n",lz_body_size);
            m_ingw_msg_mgr.createHeaderMsg(lz_send_buf,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_INFE,lz_body_size);    
            setTotalMsgDf(lz_send_buf,lz_body_buf);
            ln_send_size = strlen(lz_send_buf);
            ln_ret = writeSocketFd(an_fd,lz_send_buf,ln_send_size);//NEW FUNCION
            if(ln_ret < 0){
                logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::INFE CC ACK Send Failed(FD:%d)\n",an_fd);
                socketClose(an_fd);
            }
            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============INFE CC ACK Message===================\n");
            logprintf(DEBUG_LEVEL1,"%s\n",lz_send_buf);
            logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");
            return;
        }

        m_ingw_msg_mgr.createINFECCAckBodyMsg(lz_body_buf,lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,ln_cmd,lx_infe_cc_req.AsTid,ln_result);
        setBodySizeDf(lz_body_size,strlen(lz_body_buf));
        m_ingw_msg_mgr.createHeaderMsg(lz_send_buf,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_INFE,lz_body_size);
        setTotalMsgDf(lz_send_buf,lz_body_buf);
        ln_send_size = strlen(lz_send_buf);
        ln_ret = writeSocketFd(an_fd,lz_send_buf,ln_send_size);//NEW FUNCION
        if(ln_ret < 0){
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::INFE CC ACK Send Failed(FD:%d)\n",an_fd);
            socketClose(an_fd);
            return;
        }
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============INFE CC ACK Message===================\n");
        logprintf(DEBUG_LEVEL1,"%s\n",lz_send_buf);
        logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

        ln_board = lxp_infe_msg->board;
        ln_channel = lxp_infe_msg->channel;
        ln_callid = lxp_infe_msg->callid;
        
        if(ln_board >=0 && ln_channel >=0){
            lx_sam_msg_head.id = EVENT_EXT_CALL;
            lx_sam_msg_head.board = ln_board;
            lx_sam_msg_head.channel = ln_channel;
            lx_sam_msg_head.callid = ln_callid;

            ln_head_len = sizeof(SAM_HEAD);
            memset(lz_send_buf,0x00,sizeof(lz_send_buf));
            memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);
            memcpy(lxp_infe_msg->data,az_ingw_body,sizeof(lxp_infe_msg->data));
             
    //        if(lx_ingw_comm_body.result != 0){
      //          ln_head_len += sprintf(lz_send_buf+ln_head_len,EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Evt_Req_CallControl", PARAM_ETX);
        //        ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "event_code", PARAM_STX, 13058, PARAM_ETX);  
            //    ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, lx_ingw_comm_body.result, PARAM_ETX);
          //      msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
              //  Event_Display(MSG_RECV_EVENT,XBUS_SEND_ERR);
          //  }
        //    else{
                ln_head_len += sprintf(lz_send_buf+ln_head_len,EVENT_STRPARAM_FORMAT, "cmd", PARAM_STX, "Evt_Req_CallControl", PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "event_code", PARAM_STX, 13058, PARAM_ETX);  
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "as_tid", PARAM_STX, lx_infe_cc_req.AsTid, PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "calling_nb", PARAM_STX, lx_infe_cc_req.Calling, PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "called_nb", PARAM_STX, lx_infe_cc_req.Called, PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "subscriber_nb", PARAM_STX,lx_infe_cc_req.Subscriber , PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "method", PARAM_STX,lx_infe_cc_req.Method , PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "method_seq", PARAM_STX,lx_infe_cc_req.MethodSeq , PARAM_ETX);
                if(lx_infe_cc_req.RoutingNumbers[0][0] != 0x00){ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_nb1", PARAM_STX,&lx_infe_cc_req.RoutingNumbers[0], PARAM_ETX); ln_rt_cnt++;}
                if(lx_infe_cc_req.RoutingNumbers[1][0] != 0x00){ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_nb2", PARAM_STX,&lx_infe_cc_req.RoutingNumbers[1], PARAM_ETX); ln_rt_cnt++;}
                if(lx_infe_cc_req.RoutingNumbers[2][0] != 0x00){ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_nb3", PARAM_STX,&lx_infe_cc_req.RoutingNumbers[2], PARAM_ETX); ln_rt_cnt++;}
                if(lx_infe_cc_req.RoutingNumbers[3][0] != 0x00){ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_nb4", PARAM_STX,&lx_infe_cc_req.RoutingNumbers[3], PARAM_ETX); ln_rt_cnt++;}
                if(lx_infe_cc_req.RoutingNumbers[4][0] != 0x00){ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "routing_nb5", PARAM_STX,&lx_infe_cc_req.RoutingNumbers[4], PARAM_ETX); ln_rt_cnt++;}
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "routing_cnt", PARAM_STX, ln_rt_cnt, PARAM_ETX);
                if(lx_infe_cc_req.MethodParam[0][0] != 0x00)ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "MethodParam1", PARAM_STX,&lx_infe_cc_req.MethodParam[0] , PARAM_ETX);
                if(lx_infe_cc_req.MethodParam[1][0] != 0x00)ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_STRPARAM_FORMAT, "MethodParam2", PARAM_STX,&lx_infe_cc_req.MethodParam[1] , PARAM_ETX);
                ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_LONGPARAM_FORMAT, "resultcode", PARAM_STX, 200, PARAM_ETX);
                msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);

          //  }
        }
    }
    else{
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Unkown INFE Cmd[%d]\n",ln_cmd); 
    }  

    return;
}

int INGW_MS_MANAGER::sendVDSCmd1Message(INGW_MSG *axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_seq_key[27];
	char lz_temp_seq[27];
	char lz_data[512];
	char lz_field[4][CTN_MAX_LEN];
	int ln_seq_len,ln_cnt,ln_ret,ln_send_size;
	int ln_fd;
	LLONG_INT ln_key;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_seq_key,0x00,sizeof(lz_seq_key));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));
	memset(lz_field,0x00,sizeof(lz_field));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Data Parsing Error(%s)\n",lz_data);
		return -2;
	}

	m_ingw_msg_mgr.makeAsSeqKey(lz_seq_key);
	ln_seq_len = strlen(m_ingw_msg_mgr.getASClientName());
	sprintf(lz_temp_seq,"%s",lz_seq_key+ln_seq_len);
	ln_key =(LLONG_INT)atof(lz_temp_seq);

    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: Request Service(%s) Cmd1\n",INGW_SVC_VD);
    logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: INPUT Parameter(Seq Key = [%s], Calling = [%s], RoutingNumber =  [%s])\n", lz_seq_key,(char *)&lz_field[0],(char *)&lz_field[1]);

	m_ingw_msg_mgr.createReqVDReroutingBodyMsg(lz_body_v,ln_key,lz_seq_key,(char *)&lz_field[0],(char *)&lz_field[1]);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_VD,lz_body_size);
	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============== VDS Cmd1 Request Message ================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ========================================================\n");

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_VD); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] VDS Cmd1 Request Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] VDS Cmd1 Request Successful(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

	axp_ingw_msg->tid = ln_key;    
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_key,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] VDS Cmd1 Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}

	return 0;
}
int INGW_MS_MANAGER::sendVDSCmd7Message(INGW_MSG *axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_data[512];
	char lz_field[4][CTN_MAX_LEN];
	int ln_seq_len,ln_cnt,ln_ret,ln_send_size;
	int ln_fd;
	LLONG_INT ln_key;
	INGW_MSG *lxp_ingw_msg;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_field,0x00,sizeof(lz_field));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		return -2;
	}

    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: Request Service(%s) Cmd7\n",INGW_SVC_VD);
    logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: INPUT Parameter(Seq Key = [%s], Calling = [%s], Result =  [%s])\n",(char *)&lz_field[0],(char *)&lz_field[1],(char *)&lz_field[2]);

	ln_key = (LLONG_INT)atof((char *)&lz_field[0][strlen(m_ingw_msg_mgr.getASClientName())]);	
	//    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: Cmd7 seq =  %lld\n",ln_key);
	lxp_ingw_msg = getFindIngwMsg2(ln_key); //NEW FUNCION
	if(!lxp_ingw_msg){
            logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Not Find Tid[%lld]\n",ln_key);
            return -2;
    }
	axp_ingw_msg->session_index = lxp_ingw_msg->session_index;
    ln_fd = getSessionFd(lxp_ingw_msg->session_index);//NEW FUNCION

	delIngwMsg(ln_key);

	m_ingw_msg_mgr.createResVDReroutingBodyMsg(lz_body_v,0,(char *)&lz_field[1],atoi((char *)&lz_field[2]));
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_VD,lz_body_size);
	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============VDS Cmd7 Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	ln_send_size = strlen(lz_header_v);
	ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] VDS Cmd7 Request Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] VDS Cmd7 Request Successful(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

	delete axp_ingw_msg;

	return 0;
}

int INGW_MS_MANAGER::sendINFECCStartMessage(INGW_MSG *axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char *lz_astid;
	char lz_temp_seq[27];
	char lz_data[512];
	char lz_field[4][CTN_MAX_LEN];
	int ln_seq_len,ln_cnt,ln_ret,ln_send_size;
	int ln_fd;
	LLONG_INT ln_tid;
    INGW_INFE_MSG *lxp_infe_msg;

	lz_astid = new char[25];

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_astid,0x00,sizeof(lz_astid));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));
	memset(lz_field,0x00,sizeof(lz_field));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Data Parsing Error(%s)\n",lz_data);
		return -2;
	}

    getINFEAsTid(lz_astid);

    ln_tid = m_ingw_msg_mgr.createINFECCStartBodyMsg(lz_body_v,lz_astid,(char *)&lz_field[0],(char *)&lz_field[1],(char *)&lz_field[2]);

	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_INFE,lz_body_size);
	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_INFE); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] INFE CC Start Request Send Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] INFE CC Start Request(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

	axp_ingw_msg->tid = ln_tid;    
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_tid,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] INFE CC Start Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}
    lxp_infe_msg = new INGW_INFE_MSG;
    lxp_infe_msg->session_index = axp_ingw_msg->session_index;
    lxp_infe_msg->board = axp_ingw_msg->board;
    lxp_infe_msg->channel = axp_ingw_msg->channel;
    lxp_infe_msg->tid = axp_ingw_msg->tid;
    strcpy(lxp_infe_msg->as_tid,lz_astid);
	makeSendTime(lxp_infe_msg->sendtime);

    ln_ret = addInfeMsgMap(lz_astid,lxp_infe_msg);
    if(ln_ret < 0){
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] INFE CC Start Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
        delete lxp_infe_msg;
        return -2;
    }
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============INFE CC Start Request Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	return 0;
}

int INGW_MS_MANAGER::sendINFECCStatusUpdateMessage(INGW_MSG *axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_astid[24+1];
	char lz_temp_seq[27];
	char lz_data[512];
	char lz_field[4][CTN_MAX_LEN];
	int ln_seq_len,ln_cnt,ln_ret,ln_send_size;
	int ln_fd;
	LLONG_INT ln_tid;
    INGW_INFE_MSG *lxp_infe_msg;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_astid,0x00,sizeof(lz_astid));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));
	memset(lz_field,0x00,sizeof(lz_field));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Data Parsing Error(%s)\n",lz_data);
		return -2;
	}

    strcpy(lz_astid,(char *)&lz_field[0]);

    lxp_infe_msg = findInfeMsgMap(lz_astid);
    if(!lxp_infe_msg){
        
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::AsTid Not Find(%s)\n",lz_astid);
		delete axp_ingw_msg;
        return -2;
    }

    ln_tid = m_ingw_msg_mgr.createINFEStatusUpdateBodyMsg(lz_body_v,lz_astid,(char *)&lz_field[1],(char *)&lz_field[2],(char *)&lz_field[3]);

	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_INFE,lz_body_size);
	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = lxp_infe_msg->session_index;
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d]  INFE CC Status Update Request Send Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] INFE CC Status Update Request(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
/*
	axp_ingw_msg->tid = ln_tid;    
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_tid,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] INFE CC Status Update Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}
    lxp_infe_msg->tid = axp_ingw_msg->tid;
*/
	makeSendTime(lxp_infe_msg->sendtime);
    delete axp_ingw_msg;

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============INFE CC Status Update Request Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	return 0;
}

int INGW_MS_MANAGER::sendINFECCEndMessage(INGW_MSG *axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_astid[24+1];
	char lz_temp_seq[27];
	char lz_data[512];
	char lz_field[5][CTN_MAX_LEN];
	int ln_seq_len,ln_cnt,ln_ret,ln_send_size;
	int ln_fd;
	LLONG_INT ln_tid;
    INGW_INFE_MSG *lxp_infe_msg;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_astid,0x00,sizeof(lz_astid));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));
	memset(lz_field,0x00,sizeof(lz_field));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Data Parsing Error(%s)\n",lz_data);
		return -2;
	}

    strcpy(lz_astid,(char *)&lz_field[0]);

    lxp_infe_msg = findInfeMsgMap(lz_astid);
    if(!lxp_infe_msg){
        
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::AsTid Not Find(%s)\n",lz_astid);
		delete axp_ingw_msg;
        return -2;
    }

    ln_tid = m_ingw_msg_mgr.createINFECCEndBodyMsg(lz_body_v,lz_astid,(char *)&lz_field[1],(char *)&lz_field[2],(char *)&lz_field[3],atoi((char *)&lz_field[4]));

	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_INFE,lz_body_size);
	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = lxp_infe_msg->session_index;
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d]  INFE CC End Request Send Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] INFE CC End Request(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);


    delete axp_ingw_msg;
    delInfeMsgMap(lz_astid);
/*
	axp_ingw_msg->tid = ln_tid;    
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_tid,axp_ingw_msg);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] INFE CC End Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}
    lxp_infe_msg->tid = axp_ingw_msg->tid;
    strcpy(lxp_infe_msg->as_tid,lz_astid);
	makeSendTime(lxp_infe_msg->sendtime);
*/
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============INFE CC End Request Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	return 0;
}

int INGW_MS_MANAGER::sendINFECCResultMessage(INGW_MSG *axp_ingw_msg)
{
	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_astid[24+1];
	char lz_temp_seq[27];
	char lz_data[512];
	char lz_field[9][CTN_MAX_LEN];
	int ln_seq_len,ln_cnt,ln_ret,ln_send_size;
	int ln_fd;
	LLONG_INT ln_tid;
    INGW_COMM_BODY lx_comm_body;
    INGW_INFE_MSG *lxp_infe_msg;

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_data,0x00,sizeof(lz_data));
	memset(lz_astid,0x00,sizeof(lz_astid));
	memset(lz_temp_seq,0x00,sizeof(lz_temp_seq));
	memset(lz_field,0x00,sizeof(lz_field));

	memcpy(lz_data,axp_ingw_msg->data,sizeof(lz_data));

	ln_cnt = StrTok2(lz_data,lz_field,",");
	if(ln_cnt < 0){
		delete axp_ingw_msg;
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::Data Parsing Error(%s)\n",lz_data);
		return -2;
	}

    strcpy(lz_astid,(char *)&lz_field[0]);

    lxp_infe_msg = findInfeMsgMap(lz_astid);
    if(!lxp_infe_msg){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::AsTid Not Find(%s)\n",lz_astid);
		delete axp_ingw_msg;
        return -2;
    }
   
    m_ingw_msg_mgr.getCommonBodyMsg(lxp_infe_msg->data,&lx_comm_body);
    m_ingw_msg_mgr.createINFECCResBodyMsg(lz_body_v,lxp_infe_msg->tid,lx_comm_body.seq,lz_astid,(char *)&lz_field[1],(char *)&lz_field[2],(char *)&lz_field[3],atoi((char *)&lz_field[4]),atoi((char *)&lz_field[5]),(char *)&lz_field[6],atoi((char *)&lz_field[7]),(char *)&lz_field[8],NULL);

	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_INFE,lz_body_size);
	setTotalMsgDf(lz_header_v,lz_body_v);

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = lxp_infe_msg->session_index;
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d]  INFE CC Response Send Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		socketClose(ln_fd);
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] INFE CC Response(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

    delete axp_ingw_msg;
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============INFE CC Response Message===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");
    
	return 0;
}
// 20220110 VACCINEPASS add
int INGW_MS_MANAGER::SendVACCINEMsg(INGW_MSG* axp_ingw_msg)
{       
        
    char lz_header_v[STR_MAX_LEN];
    char lz_body_v[STR_MAX_LEN];
    char lz_body_size[17];
    char lz_VACCINE_data[512];
    char lz_VACCINE_field[9][MAX_TOKEN_LEN]; // 20220126 CustName, CustNo add
    int  ln_VACCINE_cnt,ln_ret,ln_send_size;
    int  ln_Tid;
    int  ln_fd; //NEW FUNCION
    
    memset(lz_body_v,0x00,sizeof(lz_body_v));
    memset(lz_body_size,0x00,sizeof(lz_body_size));
    memset(lz_header_v,0x00,sizeof(lz_header_v));
    memset(lz_VACCINE_data,0x00,sizeof(lz_VACCINE_data));
    memset(lz_VACCINE_field,0x00,sizeof(lz_VACCINE_field));
    
    memcpy(lz_VACCINE_data,axp_ingw_msg->data,sizeof(lz_VACCINE_data));
    
    //ln_VACCINE_cnt = StrTok(lz_VACCINE_data,lz_VACCINE_field,",");
    // 20220126 null parsing exception 
    ln_VACCINE_cnt = StrTokParse(lz_VACCINE_data,lz_VACCINE_field,",");

    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: Request Service(%s)\n",INGW_SVC_VACCINE);
    // 20220126 CustName, CustNo add
    logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: INPUT Parameter(Cmd = [%s], Calling = [%s], CallBack =  [%s], Called = [%s], RcsCallback = [%s], CallId = [%s], SmsPlatform = [%s], CustName = [%s], CustNo[%s])\n",
    (char *)&lz_VACCINE_field[0],(char *)&lz_VACCINE_field[1],(char *)lz_VACCINE_field[2],(char *)lz_VACCINE_field[3],(char *)lz_VACCINE_field[4],(char *)lz_VACCINE_field[5],(char *)lz_VACCINE_field[6], (char *)&lz_VACCINE_field[7],(char *)&lz_VACCINE_field[8]);
    
    ln_Tid = m_ingw_msg_mgr.createReqVACCINEBodyMsg(lz_body_v,atoi((char *)&lz_VACCINE_field[0]),(char *)&lz_VACCINE_field[1],(char *)&lz_VACCINE_field[2],(char *)&lz_VACCINE_field[3], (char *)&lz_VACCINE_field[4],(char *)&lz_VACCINE_field[5],atoi((char *)&lz_VACCINE_field[6]),(char *)&lz_VACCINE_field[7],(char *)&lz_VACCINE_field[8]);

    setBodySizeDf(lz_body_size,strlen(lz_body_v));
        
    m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_VACCINE,lz_body_size);
        
    setTotalMsgDf(lz_header_v,lz_body_v);

    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============== VACCINE Request Message ===================\n");
    logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ======================================================\n");
        
    ln_send_size = strlen(lz_header_v);
    axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_VACCINE); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION    
    if(ln_ret < 0){
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] VACCINE Request Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
        socketClose(ln_fd);
        delete axp_ingw_msg;
        return -1;
    }
    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] VACCINE Request Successful(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

    axp_ingw_msg->tid = ln_Tid;
    makeSendTime(axp_ingw_msg->sendtime);

    ln_ret = addIngwMsg(ln_Tid,axp_ingw_msg);
    if(ln_ret < 0){
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] VACCINE Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index, axp_ingw_msg->board,axp_ingw_msg->channel);
        delete axp_ingw_msg;
        return -2;
    }

    Event_Display(MSG_SEND_EVENT,VACCINE_SEND_MSG);
    //  printf("INGW_JSON_MANAGER:: VACCINE Request Msg send complete... \n");

    return 0;
}
// 20220126 SMALLORDER add
int INGW_MS_MANAGER::SendSMALLORDERMsg(INGW_MSG* axp_ingw_msg)
{

    char lz_header_v[STR_MAX_LEN];
    char lz_body_v[STR_MAX_LEN];
    char lz_body_size[17];
    char lz_SMALLORDER_data[512];
    char lz_SMALLORDER_field[9][MAX_TOKEN_LEN];
    int  ln_SMALLORDER_cnt,ln_ret,ln_send_size;
    int  ln_Tid;
    int  ln_fd; //NEW FUNCION

    memset(lz_body_v,0x00,sizeof(lz_body_v));
    memset(lz_body_size,0x00,sizeof(lz_body_size));
    memset(lz_header_v,0x00,sizeof(lz_header_v));
    memset(lz_SMALLORDER_data,0x00,sizeof(lz_SMALLORDER_data));
    memset(lz_SMALLORDER_field,0x00,sizeof(lz_SMALLORDER_field));

    memcpy(lz_SMALLORDER_data,axp_ingw_msg->data,sizeof(lz_SMALLORDER_data));

    ln_SMALLORDER_cnt = StrTokParse(lz_SMALLORDER_data,lz_SMALLORDER_field,",");

    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: Request Service(%s)\n",INGW_SVC_SMALLORDER);
    logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: INPUT Parameter(Cmd = [%s], Calling = [%s], CallBack =  [%s], Called = [%s], RcsCallback = [%s], CallId = [%s], SmsPlatform = [%s], CustName = [%s], CustNo[%s])\n",
    (char *)&lz_SMALLORDER_field[0],(char *)&lz_SMALLORDER_field[1],(char *)lz_SMALLORDER_field[2],(char *)lz_SMALLORDER_field[3],(char *)lz_SMALLORDER_field[4],(char *)lz_SMALLORDER_field[5],(char *)lz_SMALLORDER_field[6], (char *)&lz_SMALLORDER_field[7],(char *)&lz_SMALLORDER_field[8]);

    ln_Tid = m_ingw_msg_mgr.createReqSMALLORDERBodyMsg(lz_body_v,atoi((char *)&lz_SMALLORDER_field[0]),(char *)&lz_SMALLORDER_field[1],(char *)&lz_SMALLORDER_field[2],(char *)&lz_SMALLORDER_field[3], (char *)&lz_SMALLORDER_field[4],(char *)&lz_SMALLORDER_field[5],atoi((char *)&lz_SMALLORDER_field[6]),(char *)&lz_SMALLORDER_field[7],(char *)&lz_SMALLORDER_field[8]);

    setBodySizeDf(lz_body_size,strlen(lz_body_v));

    m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_SMALLORDER,lz_body_size);

    setTotalMsgDf(lz_header_v,lz_body_v);

    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============== SMALLORDER Request Message ===================\n");
    logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ======================================================\n");

    ln_send_size = strlen(lz_header_v);
    axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_SMALLORDER); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION    
    if(ln_ret < 0){
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] SMALLORDER Request Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
        socketClose(ln_fd);
        delete axp_ingw_msg;
        return -1;
    }
    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] SMALLORDER Request Successful(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

    axp_ingw_msg->tid = ln_Tid;
    makeSendTime(axp_ingw_msg->sendtime);

    ln_ret = addIngwMsg(ln_Tid,axp_ingw_msg);
    if(ln_ret < 0){
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] SMALLORDER Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index, axp_ingw_msg->board,axp_ingw_msg->channel);
        delete axp_ingw_msg;
        return -2;
    }

    Event_Display(MSG_SEND_EVENT,SMALLORDER_SEND_MSG);
    //  printf("INGW_JSON_MANAGER:: SMALLORDER Request Msg send complete... \n");

    return 0;
}

// 20220930 CALLPAY add
int INGW_MS_MANAGER::SendCALLPAYMsg(INGW_MSG* axp_ingw_msg)
{       

    char lz_header_v[STR_MAX_LEN];
    char lz_body_v[STR_MAX_LEN];
    char lz_body_size[17];
    char lz_CALLPAY_data[512];
    char lz_CALLPAY_field[12][MAX_TOKEN_LEN]; 
    int  ln_CALLPAY_cnt,ln_ret,ln_send_size;
    int  ln_Tid;
    int  ln_fd; //NEW FUNCION

    memset(lz_body_v,0x00,sizeof(lz_body_v));
    memset(lz_body_size,0x00,sizeof(lz_body_size));
    memset(lz_header_v,0x00,sizeof(lz_header_v));
    memset(lz_CALLPAY_data,0x00,sizeof(lz_CALLPAY_data));
    memset(lz_CALLPAY_field,0x00,sizeof(lz_CALLPAY_field));

    memcpy(lz_CALLPAY_data,axp_ingw_msg->data,sizeof(lz_CALLPAY_data));

    ln_CALLPAY_cnt = StrTokParse(lz_CALLPAY_data,lz_CALLPAY_field,",");
    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER:: Request Service(%s)\n",INGW_SVC_CALLPAY);
    logprintf(DEBUG_LEVEL2,"INGW_JSON_MANAGER:: INPUT Parameter(Cmd = [%s], CallingNb = [%s], CalledNb = [%s], CustNo = [%s], CallBackNb =  [%s], ServOpt = [%s], UserClass = [%s], FreeSsCnt = [%s], UseAmt = [%s], TerminalNb = [%s], BusNb = [%s],  OfficeName = [%s])\n",
            (char *)&lz_CALLPAY_field[0],(char *)&lz_CALLPAY_field[1],(char *)lz_CALLPAY_field[2],(char *)lz_CALLPAY_field[3],(char *)lz_CALLPAY_field[4],(char *)lz_CALLPAY_field[5],(char *)lz_CALLPAY_field[6], (char *)&lz_CALLPAY_field[7],(char *)&lz_CALLPAY_field[8],(char *)&lz_CALLPAY_field[9],(char *)&lz_CALLPAY_field[10],(char *)&lz_CALLPAY_field[11]);

    ln_Tid = m_ingw_msg_mgr.createReqCALLPAYBodyMsg(lz_body_v,atoi((char *)&lz_CALLPAY_field[0]),(char *)&lz_CALLPAY_field[1],(char *)&lz_CALLPAY_field[2],(char *)&lz_CALLPAY_field[3], (char *)&lz_CALLPAY_field[4],(char *)&lz_CALLPAY_field[5],(char *)&lz_CALLPAY_field[6],atoi((char *)&lz_CALLPAY_field[7]),atoi((char *)&lz_CALLPAY_field[8]),(char *)&lz_CALLPAY_field[9],(char *)&lz_CALLPAY_field[10],(char *)&lz_CALLPAY_field[11]);
    setBodySizeDf(lz_body_size,strlen(lz_body_v));

    m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_CALLPAY,lz_body_size);

    setTotalMsgDf(lz_header_v,lz_body_v);

    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ============== CALLPAY Request Message ===================\n");
    logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
    logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ======================================================\n");

    ln_send_size = strlen(lz_header_v);
    axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_CALLPAY); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
    ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
    ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION    
    if(ln_ret < 0){
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] CALLPAY Request Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
        socketClose(ln_fd);
        delete axp_ingw_msg;
        return -1;
    }
    logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] CALLPAY Request Successful(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

    axp_ingw_msg->tid = ln_Tid;
    makeSendTime(axp_ingw_msg->sendtime);

    ln_ret = addIngwMsg(ln_Tid,axp_ingw_msg);
    if(ln_ret < 0){
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] CALLPAY Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index, axp_ingw_msg->board,axp_ingw_msg->channel);
        delete axp_ingw_msg;
        return -2;
    }

    Event_Display(MSG_SEND_EVENT,CALLPAY_SEND_MSG);
    //  printf("INGW_JSON_MANAGER:: CALLPAY Request Msg send complete... \n");

    return 0;
}
#ifdef  JSON_INGW_MODE
int INGW_MS_MANAGER::sendPPDBMsg(INGW_MSG* axp_ingw_msg)
{

	char lz_header_v[STR_MAX_LEN];
	char lz_body_v[STR_MAX_LEN];
	char lz_body_size[17];
	char lz_lbs_data[256];
	char lz_lbs_field[4][MAX_TOKEN_LEN];
	int  ln_lbs_cnt,ln_ret,ln_send_size;
	int  ln_Tid;
	int  ln_fd; //NEW FUNCION

	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));	
	memset(lz_lbs_data,0x00,sizeof(lz_lbs_data));
	memset(lz_lbs_field,0x00,sizeof(lz_lbs_field));

	memcpy(lz_lbs_data,axp_ingw_msg->data,sizeof(lz_lbs_data));

	ln_lbs_cnt = StrTok(lz_lbs_data,lz_lbs_field,",");
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: sendPPDBMsg  Print\n");
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER:: Calling = [%s]\n",(char *)&lz_lbs_field[0]);

	ln_Tid = m_ingw_msg_mgr.createReqPPDBBodyMsg(lz_body_v,(char *)&lz_lbs_field[0]);
	setBodySizeDf(lz_body_size,strlen(lz_body_v));

	m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INGW_SVC_PPDB,lz_body_size);

	setTotalMsgDf(lz_header_v,lz_body_v);

	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ==============PPDB Request msg===================\n");
	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
	logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER::  ================================================\n");

	ln_send_size = strlen(lz_header_v);
	axp_ingw_msg->session_index = getRoutingSessionIdx((char*)INGW_SVC_PPDB); //NEW FUNCION
    if(axp_ingw_msg->session_index < 0){ logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: [ERR] Session not found\n"); return -1; }
	ln_fd = getSessionFd(axp_ingw_msg->session_index);//NEW FUNCION
	ln_ret = writeSocketFd(ln_fd,lz_header_v,ln_send_size);//NEW FUNCION	
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] PPDB Request Send Failed(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);
		socketClose(ln_fd);
		delete axp_ingw_msg;
		return -1;
	}
	logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER::[%d] PPDB Request(bd:%d,ch:%d)\n",axp_ingw_msg->session_index,axp_ingw_msg->board,axp_ingw_msg->channel);

	axp_ingw_msg->tid = ln_Tid;
	makeSendTime(axp_ingw_msg->sendtime);

	ln_ret = addIngwMsg(ln_Tid,axp_ingw_msg);	
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER::[%d] PPDB Request Failed to add message map(bd:%d,ch:%d)\n",axp_ingw_msg->session_index, axp_ingw_msg->board,axp_ingw_msg->channel);
		delete axp_ingw_msg;
		return -2;
	}

//	Event_Display(MSG_SEND_EVENT,PPDB_SEND_MSG);	
	//	printf("INGW_JSON_MANAGER:: LBS Request Msg send complete... \n");

	INGWLock();
    m_nINGWOutCnt++;
    INGWUnlock();

	return 0;
}
#endif

//20141231_minwoo SCM CHANNEL ?“¥?
void INGW_MS_MANAGER::ReqChannelALLOC(REQ_INGW_REROUTING *axp_res_ingw_rerouting)
{               
	int ret;    
	OTHERALLOCREQ sendBuffer;

	memset(&sendBuffer, 0x00, sizeof(sendBuffer));
	sendBuffer.hdr.id = OTHER_ALLOC_REQ;
	//    sprintf((char*)sendBuffer.serviceKey,"PBTEST");   
	sprintf((char*)sendBuffer.serviceKey,"INPB");   
	strcpy((char*)sendBuffer.userId, axp_res_ingw_rerouting->Calling);
	memcpy(sendBuffer.userdata,axp_res_ingw_rerouting,sizeof(REQ_INGW_REROUTING));

	if (g_nHA_State == HA_Active)
	{
		ret = msendsig(sizeof(sendBuffer), SCM, SCM_MSG, (unsigned char*)&sendBuffer);
		logprintf(DEBUG_LEVEL3, "INGW_JSON_MANAGER:: PB SERVICE Channel Allocation Message\n");
	}

}
//20150210_minwoo
int INGW_MS_MANAGER::SetSmsTextLen(char *az_sms_text_len,int an_len)
{
	int ln_len;

	ln_len = sprintf(az_sms_text_len,"\"SMS?‹π?\" = '%d'",an_len);

	return ln_len;
}

void INGW_MS_MANAGER::Event_Display(char ac_event,int ac_type)
{
	char lc_event;
	int  lc_type;

	lc_event = ac_event;
	lc_type = ac_type;

	if(lc_event == MSG_SEND_EVENT){
		switch(lc_type){

			case GW2_REG_MSG:	
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: GW2_REG_MSG [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n"); 
				printf("INGW_JSON_MANAGER: GW2_REG_MSG [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n"); 
#endif
				break;
			case GW2_HEARTBEAT_MSG: 
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: GW2_HEARTBEAT_MSG [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: GW2_HEARTBEAT_MSG [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n"); 
#endif
				break;
			case LBS_SEND_MSG: 	
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: LBS_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: LBS_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
			case ARSGW_KEEP_SEND_MSG: 	
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_KEEP_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_KEEP_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
			case ARSGW_EXIT_SEND_MSG: 	
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_EXIT_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_EXIT_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
			case REG_MSG_SEND_ERR: 	
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: REG_MSG_SEND_ERR [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: REG_MSG_SEND_ERR [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
			case HEARTBEAT_MSG_SEND_ERR: 	
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER: HEARTBEAT_MSG_SEND_ERR [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: HEARTBEAT_MSG_SEND_ERR [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
			case LBS_SEND_MSG_ERR: 	
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: LBS_SEND_MSG_ERR [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: LBS_SEND_MSG_ERR [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
			case ARSGW_KEEP_SEND_MSG_ERR: 
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_KEEP_SEND_MSG_ERR [DGM ===> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_KEEP_SEND_MSG_ERR [DGM ===> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
			case MAP_INSERT_ERR: 
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: MAP_INSERT_ERR [DGM ===> MAP] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: MAP_INSERT_ERR [DGM ===> MAP] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
            case VACCINE_SEND_MSG: // 20220110 VACCINEPASS add
#ifdef DEBUG_INGW
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: VACCINE_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
                printf("==============================================================\n");
                printf("INGW_JSON_MANAGER: VACCINE_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
                printf("==============================================================\n");
#endif
                break;
            case SMALLORDER_SEND_MSG: // 20220126 SMALLORDER add
#ifdef DEBUG_INGW
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: SMALLORDER_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
                printf("==============================================================\n");
                printf("INGW_JSON_MANAGER: SMALLORDER_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
                printf("==============================================================\n");
#endif
                break;
            case CALLPAY_SEND_MSG: // 20220930 CALLPAY add
#ifdef DEBUG_INGW
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: CALLPAY_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
                printf("==============================================================\n");
                printf("INGW_JSON_MANAGER: CALLPAY_SEND_MSG [DGM ===> INGW] ENVENT!!! \n");
                printf("==============================================================\n");
#endif
                break;

			default:break;
		}

	}
	else if(lc_event == MSG_RECV_EVENT){
		switch(lc_type){

			case REG_MSG_RES_OK:    
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: REG_MSG_RES_OK [DGM <====> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: REG_MSG_RES_OK [DGM <====> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
			case REG_MSG_RES_ERR:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: REG_MSG_RES_ERR [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: REG_MSG_RES_ERR [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case HEARTBEAT_MSG_RES:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: HEARTBEAT_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else	
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: HEARTBEAT_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case LBS_SEND_MSG_RES: 
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: LBS_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: LBS_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case ARSGW_KEEP_SEND_MSG_RES:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_KEEP_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_KEEP_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case ARSGW_EXIT_SEND_MSG_RES:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_EXIT_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_EXIT_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case ARSGW_REQ_RECV_MSG:       
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_REQ_RECV_MSG [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_REQ_RECV_MSG [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case SRM_LBS_SEND_MSG_ERR:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: SRM_LBS_SEND_MSG_ERR [SRM <=== DGM] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: SRM_LBS_SEND_MSG_ERR [SRM <=== DGM] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case LBS_MSG_FIND_ERR:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: LBS_MSG_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: LBS_MSG_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case ARSGW_KEEP_MSG_FIND_ERR:   
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==================================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_KEEP_MSG_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==================================================================\n");
#else
				printf("==================================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_KEEP_MSG_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
				printf("==================================================================\n");
#endif
				break;

			case PPDB_MSG_FIND_ERR:
#ifdef DEBUG_INGW
                logprintf(DEBUG_LEVEL1,"==================================================================\n");
                logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: PPDB_MSG_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
                logprintf(DEBUG_LEVEL1,"==================================================================\n");
#else
                printf("==================================================================\n");
                printf("INGW_JSON_MANAGER: PPDB_MSG_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
                printf("==================================================================\n");
#endif
			case ARSGW_ASTID_FIND_ERR:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_ASTID_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_ASTID_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case ARSGW_EXIT_MSG_FIND_ERR:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: ARSGW_EXIT_MSG_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: ARSGW_EXIT_MSG_FIND_ERR [DGM <=== INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case MSG_PARSING_ERR:   
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"========================================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: MSG_PARSING_ERR [Incorrect message <=== INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"========================================================================\n");
#else
				printf("========================================================================\n");
				printf("INGW_JSON_MANAGER: MSG_PARSING_ERR [Incorrect message <=== INGW] ENVENT!!! \n");
				printf("========================================================================\n");
#endif
				break;

			case XBUS_SEND_SUCC:  
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBUS_SEND_SUCC [DGM ===> XBUS] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: XBUS_SEND_SUCC [DGM ===> XBUS] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case XBUS_SEND_ERR:     
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: XBUS_SEND_ERR [DGM ===> XBUS] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: XBUS_SEND_ERR [DGM ===> XBUS] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			case SOCKET_CLOSE:      
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL3,"==============================================================\n");
				logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER: SOCKET_CLOSE [DGM <==X==> INGW] ENVENT!!! \n");
				logprintf(DEBUG_LEVEL3,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: SOCKET_CLOSE [DGM <==X==> INGW] ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;
// 20220110 VACCINEPASS add
            case VACCINE_SEND_MSG_RES:
#ifdef DEBUG_INGW
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: VACCINE_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
                printf("==============================================================\n");
                printf("INGW_JSON_MANAGER: VACCINE_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
                printf("==============================================================\n");
#endif
                break;

// 20220126 SMALLORDER add
            case SMALLORDER_SEND_MSG_RES:
#ifdef DEBUG_INGW
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: SMALLORDER_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
                printf("==============================================================\n");
                printf("INGW_JSON_MANAGER: SMALLORDER_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
                printf("==============================================================\n");
#endif
                break;
// 20220930 CALLPAY add
            case CALLPAY_SEND_MSG_RES:
#ifdef DEBUG_INGW
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: CALLPAY_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
                logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
                printf("==============================================================\n");
                printf("INGW_JSON_MANAGER: CALLPAY_SEND_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
                printf("==============================================================\n");
#endif
                break;

			case UNKNOWN_MSG:       
#ifdef DEBUG_INGW
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
				logprintf(DEBUG_LEVEL1,"INGW_JSON_MANAGER: UNKNOWN_MSG  ENVENT!!! \n");
				logprintf(DEBUG_LEVEL1,"==============================================================\n");
#else
				printf("==============================================================\n");
				printf("INGW_JSON_MANAGER: UNKNOWN_MSG  ENVENT!!! \n");
				printf("==============================================================\n");
#endif
				break;

			default: break;
		}


	}
	else if(lc_event == TIMER_EVENT){
		if(lc_type == REG_MSG_TID){ 
#ifdef DEBUG_INGW
			logprintf(DEBUG_LEVEL3,"==============================================================\n");
			logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER: TIME OUT - REGISTER MSG [TID: %d] ENVENT!!! \n",lc_type);
			logprintf(DEBUG_LEVEL3,"==============================================================\n");
#else
			printf("==============================================================\n");
			printf("INGW_JSON_MANAGER: TIME OUT - REGISTER MSG [TID: %d] ENVENT!!! \n",lc_type);
			printf("==============================================================\n");
#endif
		}
		else{
#ifdef DEBUG_INGW
			logprintf(DEBUG_LEVEL3,"==============================================================\n");
			logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER: TIME OUT - REQUEST MSG [TID: %d] ENVENT!!! \n",lc_type);
			logprintf(DEBUG_LEVEL3,"==============================================================\n");
#else
			printf("==============================================================\n");
			printf("INGW_JSON_MANAGER: TIME OUT - REQUEST MSG [TID: %d] ENVENT!!! \n",lc_type);
			printf("==============================================================\n");
#endif
		}

	}

}

int INGW_MS_MANAGER::HACheak()
{

	while(true){

			if (g_nHA_State != HA_Active){
				logprintf(DEBUG_LEVEL3,"INGW_JSON_MANAGER: HA_Standby!!!\n");
#ifdef MNB_MODE 
				// Active->Standby ??»Ø ?? ??¡∏ ???? ??¡¶...
				if (m_bLBSAlarmFlag)
				{
					usleep(400000); // 20130923 OAMS???? ???? ??¡¶?? ?»µ«æ? delay ?ﬂ∞?
					ReleaseLBSAlarm();// ???? ??¡¶
				}
                if (m_bAlarmFlag){//min.20141107
					usleep(400000); // 20130923 OAMS???? ???? ??¡¶?? ?»µ«æ? delay ?ﬂ∞?
                    ReleaseConnectAlarm();
                }
				// 20231101 bible : DGM ¿˝√º Ω√ external table ªÛ≈¬ ¡§∫∏ √ ±‚»≠
				int side = 0;
    			if(g_nSelfId == 0 ) side = 106;
    			else  				side = 206;

			    for( int i = 0 ; i < MAX_INGW_SESSION_CNT ; i++ )
				{
        			if(m_session_info[i].use == 1) 
					{
						char	szName[16];
            			sprintf(szName, "INGW %d", i+1);
            			external_if_send_sql(2, side, szName, m_session_info[i].ip, m_session_info[i].port , 1, "INGW");
        			}
    			}
				//
			}
			else{
				if (m_nIngw_LBS_Gap > 0) // LBS ??√ª ?? ?¿¥? ?? ?Ãº??? √º≈© ????         
				{
					LBSLock();
					if ( m_nLBSMsgGap > 0 && m_nLBSMsgGap >= m_nIngw_LBS_Gap)
					{
						if (!m_bLBSAlarmFlag)
							RegisterLBSAlarm();// ???? ?ﬂª?
					}
					else
					{
						if (m_bLBSAlarmFlag)
						{
							usleep(400000); // 20130923 OAMS???? ???? ??¡¶?? ?»µ«æ? delay ?ﬂ∞?
							ReleaseLBSAlarm();// ???? ??¡¶
						}
					}
					LBSUnlock();
				}
#endif
			}

		usleep(600000);
	}


	return 0;
}
int INGW_MS_MANAGER::ResetConnection()
{
	return 0;
}

int INGW_MS_MANAGER::RecvFail(INGW_MSG* aVNMsg,int aType)
{	
	return 0;
}

void INGW_MS_MANAGER::setAsTid(int an_as_type)
{
	m_nInitAsTid = (an_as_type * START_ASTID) + 1;
	m_nMaxAsTid  = (an_as_type+1) * START_ASTID;

	m_nAsTid = m_nInitAsTid;

	return;
}

UINT INGW_MS_MANAGER::getInitAsTid()
{
	return m_nInitAsTid;
}
UINT INGW_MS_MANAGER::getMaxAsTid()
{
	return m_nMaxAsTid;
}
UINT INGW_MS_MANAGER::getAsTid()
{
	return m_nAsTid;
}
int INGW_MS_MANAGER::getArsgwAsTid()
{
	int ln_as_tid;
	UINT ln_max_as_tid;

	ln_as_tid = getAsTid();
	ln_max_as_tid = getMaxAsTid();

	if(ln_as_tid > ln_max_as_tid ){
		m_nAsTid = getInitAsTid();
		ln_as_tid = m_nAsTid;
	}

	m_nAsTid++;

	return ln_as_tid;

}
void INGW_MS_MANAGER::getINFEAsTid(char *az_astid)
{
	static int ln_infe_astid = 0;
	time_t ln_cur_time;
	
	time(&ln_cur_time);
	ln_infe_astid++;
	if(ln_infe_astid >= MAX_INFE_ASTID) ln_infe_astid = 1;
	sprintf(az_astid,"AS%d%d%ld%04d",g_nASId,g_nSelfId,ln_cur_time,ln_infe_astid);               
        return; 
}




#ifdef MNB_MODE
int INGW_MS_MANAGER::RegisterConnectAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD disconnect
#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     cmdCnt = 0, side = 0 ;
    int     alarmId = (g_nSelfId) ? INGW_DISCONNECT_ALARM_B : INGW_DISCONNECT_ALARM_A;

    if(g_nSelfId == 0 ) side = 106;
    else  side = 206;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));
    side = DGM_A+g_nSelfId*16;

    sprintf(szCommentV5[0], "%s", g_strINGW_IP);
    sprintf(szCommentV5[1], "%s", "Fail");
    cmdCnt = 2;

    SEND_AlarmV2(MSG_ID_ALM, alarmId, side, alarmId, side, ALARM_ON, cmdCnt, szCommentV5);
#else
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0) // DGM-A Side
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_A;	// PLUGIND alarm code -> INGW alarm code∑Œ ªÁøÎ
	else            // DGM-B Side
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM_A;
	else
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM_B;
	rgAlarm.type = ALARM_ON;
	rgAlarm.alarmFlag = ALARM_ON;
	rgAlarm.extend[0] = 2;
	sprintf(rgAlarm.comment, "INGW(LBS) connection : DOWN");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif
	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER: --------------- ALARM ON : DISCONNECTED \n");

	m_bAlarmFlag = true;

// 20230627 bible : Delete ingw_lbs.err, ingw_lbs_recv.err ∞¸∑√ ∑Œ¡˜ -> æÀ∂˜¿∫ external_if_send_sql()∑Œ ∞¸∏Æ
/*
	FILE    *fp;
	char    szErrFile[128];
	sprintf(szErrFile, "/home/mcpas/cfg/ingw_lbs.err");
	fp = fopen(szErrFile, "w");
	if (fp!=NULL)
	{
		fprintf(fp, "ingw_lbs-disconnect");
		fclose(fp);
	}
*/

    //20230602 sangchul : ingw status check
/*
    int side = 0, i;
    char szName[10 + 1];
    memset(szName, 0x00, sizeof(szName));
    if(g_nSelfId == 0 ) side = 106;
    else  side = 206;

    for(i = 0; i < MAX_INGW_SESSION_CNT; i++){
        if(m_session_info[i].use == 1 && m_session_info[i].status == SESSION_CLOSE ) {
            sprintf(szName, "INGW %d", i+1);
            external_if_send_sql(2, side, szName, m_session_info[i].ip, m_session_info[i].port , 0, "INGW");
        }
    }
*/
	return(0);
}
int INGW_MS_MANAGER::ReleaseConnectAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD connected
#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     cmdCnt = 0, side = 0;
    int     alarmId = (g_nSelfId) ? INGW_DISCONNECT_ALARM_B : INGW_DISCONNECT_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));

    side = DGM_A+g_nSelfId*16;

    sprintf(szCommentV5[0], "%s", g_strINGW_IP);
    sprintf(szCommentV5[1], "%s", "Succ");
    cmdCnt = 2;

    SEND_AlarmV2(MSG_ID_ALM, alarmId, side, alarmId, side, ALARM_OFF, cmdCnt, szCommentV5);
#else
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_A;
	else
		rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM_A;
	else
		rgAlarm.alarmId = PLUGIND_DISCONNECT_ALARM_B;
	rgAlarm.type = ALARM_OFF;
	rgAlarm.alarmFlag = ALARM_OFF;
	rgAlarm.extend[0] = 0;
	sprintf(rgAlarm.comment, "INGW(LBS) connection : UP");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif

	m_bAlarmFlag = false;

	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER: --------------- ALARM OFF : CONNECTED \n");

// 20230627 bible : Delete ingw_lbs.err, ingw_lbs_recv.err ∞¸∑√ ∑Œ¡˜ -> æÀ∂˜¿∫ external_if_send_sql()∑Œ ∞¸∏Æ
/*
	logprintf(DEBUG_INFO, "0000000000000000000000  \n");
	FILE    *fp;
	char    szErrFile[128], szCommand[128];
	sprintf(szErrFile, "/home/mcpas/cfg/ingw_lbs.err");
	fp = fopen(szErrFile, "r");
	if (fp!=NULL)
	{
		fclose(fp);
		sprintf(szCommand, "/bin/rm /home/mcpas/cfg/ingw_lbs.err");
		system(szCommand);
	}
*/

    //20230602 sangchul : ingw status check
/*
    int side = 0, i;
    char szName[10 + 1];
    memset(szName, 0x00, sizeof(szName));
    if(g_nSelfId == 0 ) side = 106;
    else  side = 206;

    for(i = 0; i < MAX_INGW_SESSION_CNT; i++){
        if(m_session_info[i].use == 1 && m_session_info[i].status != SESSION_CLOSE ) {
            sprintf(szName, "INGW %d", i+1);
            external_if_send_sql(2, side, szName, m_session_info[i].ip, m_session_info[i].port , 1, "INGW");
        }
    }
*/

	return(0);
}

int INGW_MS_MANAGER::RegisterLBSAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD disconnect
#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     cmdCnt = 0, side = 0;
    int     alarmId = (g_nSelfId) ? INGW_NOT_RECEV_ALARM_B : INGW_NOT_RECEV_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));

    side = DGM_A+g_nSelfId*16;

    sprintf(szCommentV5[0], "%s", g_strINGW_IP);
    sprintf(szCommentV5[1], "%s", "Not Recv");
    cmdCnt = 2;

    SEND_AlarmV2(MSG_ID_ALM, alarmId, side, alarmId, side, ALARM_ON, cmdCnt, szCommentV5);
#else
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.hdr.CmdNo = PLUGIND_LBS_NOT_RECEV_A;
	else
		rgAlarm.hdr.CmdNo = PLUGIND_LBS_NOT_RECEV_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.alarmId = PLUGIND_LBS_NOT_RECEV_A;
	else
		rgAlarm.alarmId = PLUGIND_LBS_NOT_RECEV_B;
	rgAlarm.type = ALARM_ON;
	rgAlarm.alarmFlag = ALARM_ON;
	rgAlarm.extend[0] = 2;
	sprintf(rgAlarm.comment, "INGW(LBS) LBS-Response Not Received");
#endif
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER:--------------- ALARM ON : LBS Response Not Received \n");

	m_bLBSAlarmFlag = true;

// 20230627 bible : Delete ingw_lbs.err, ingw_lbs_recv.err ∞¸∑√ ∑Œ¡˜ -> æÀ∂˜¿∫ external_if_send_sql()∑Œ ∞¸∏Æ
/*
	FILE    *fp;
	char    szErrFile[128];
	sprintf(szErrFile, "/home/mcpas/cfg/ingw_lbs_recv.err");
	fp = fopen(szErrFile, "w");
	if (fp!=NULL)
	{
		fprintf(fp, "ingw_lbs_recv-received error");
		fclose(fp);
	}
*/
	return(0);
}

int INGW_MS_MANAGER::ReleaseLBSAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD connected
#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     cmdCnt = 0, side = 0;
    int     alarmId = (g_nSelfId) ? INGW_NOT_RECEV_ALARM_B : INGW_NOT_RECEV_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));
    side = DGM_A+g_nSelfId*16;

    sprintf(szCommentV5[0], "%s", g_strINGW_IP);
    sprintf(szCommentV5[1], "%s", "Recv");
    cmdCnt = 2;

    SEND_AlarmV2(MSG_ID_ALM, alarmId, side, alarmId, side, ALARM_OFF, cmdCnt, szCommentV5);
#else
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.hdr.CmdNo = PLUGIND_LBS_NOT_RECEV_A;
	else
		rgAlarm.hdr.CmdNo = PLUGIND_LBS_NOT_RECEV_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)     // DGM-A Side
		rgAlarm.alarmId = PLUGIND_LBS_NOT_RECEV_A;
	else
		rgAlarm.alarmId = PLUGIND_LBS_NOT_RECEV_B;
	rgAlarm.type = ALARM_OFF;
	rgAlarm.alarmFlag = ALARM_OFF;
	rgAlarm.extend[0] = 0;
	sprintf(rgAlarm.comment, "INGW(LBS) LBS-Response Received");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif

	m_bLBSAlarmFlag = false;

	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER:--------------- ALARM OFF : LBS Response Received \n");

// 20230627 bible : Delete ingw_lbs.err, ingw_lbs_recv.err ∞¸∑√ ∑Œ¡˜ -> æÀ∂˜¿∫ external_if_send_sql()∑Œ ∞¸∏Æ
/*
	FILE    *fp;
	char    szErrFile[128], szCommand[128];
	sprintf(szErrFile, "/home/mcpas/cfg/ingw_lbs_recv.err");
	fp = fopen(szErrFile, "r");
	if (fp!=NULL)
	{
		fclose(fp);
		sprintf(szCommand, "/bin/rm /home/mcpas/cfg/ingw_lbs_recv.err");
		system(szCommand);
	}
*/
	return(0);
}
#else
int INGW_MS_MANAGER::RegisterConnectAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD disconnect
#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     cmdCnt = 0, side = 0;
    int     alarmId = (g_nSelfId) ? INGW_DISCONNECT_ALARM_B : INGW_DISCONNECT_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));
    side = DGM_A+g_nSelfId*16;

    sprintf(szCommentV5[0], "%s", g_strINGW_IP);
    sprintf(szCommentV5[1], "%s", "Fail");
    cmdCnt = 2;

    SEND_AlarmV2(MSG_ID_ALM, alarmId, side, alarmId, side, ALARM_ON, cmdCnt, szCommentV5);
#else
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0) // DGM-A Side
		rgAlarm.hdr.CmdNo = INGW_DISCONNECT_ALARM_A;
	else                // DGM-B Side
		rgAlarm.hdr.CmdNo = INGW_DISCONNECT_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)
		rgAlarm.alarmId = INGW_DISCONNECT_ALARM_A;
	else
		rgAlarm.alarmId = INGW_DISCONNECT_ALARM_B;
	rgAlarm.type = ALARM_ON;
	rgAlarm.alarmFlag = ALARM_ON;
	rgAlarm.extend[0] = 2;
	sprintf(rgAlarm.comment, "INGW connection : DOWN");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif
	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER::--------------- ALARM ON : DISCONNECTED \n");

	m_bAlarmFlag = true;

	return(0);
}

int INGW_MS_MANAGER::ReleaseConnectAlarm(void)
{
	ALARM_MSG rgAlarm;

	//Send alarm - PlugInD connected
#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     cmdCnt = 0, side = 0;
    int     alarmId = (g_nSelfId) ? INGW_DISCONNECT_ALARM_B : INGW_DISCONNECT_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));
    side = DGM_A+g_nSelfId*16;

    sprintf(szCommentV5[0], "%s", g_strINGW_IP);
    sprintf(szCommentV5[1], "%s", "Succ");
    cmdCnt = 2;

    SEND_AlarmV2(MSG_ID_ALM, alarmId, side, alarmId, side, ALARM_OFF, cmdCnt, szCommentV5);
#else
	memset(&rgAlarm, 0x00, sizeof(rgAlarm));
	rgAlarm.hdr.Len = sizeof(rgAlarm);
	rgAlarm.hdr.MsgID = MSG_ID_ALM;
	if (g_nSelfId == 0) // DGM-A Side
		rgAlarm.hdr.CmdNo = INGW_DISCONNECT_ALARM_A;
	else                // DGM-B Side
		rgAlarm.hdr.CmdNo = INGW_DISCONNECT_ALARM_B;
	rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
	rgAlarm.hdr.Time = time(NULL);
	rgAlarm.hdr.To = MGM;
	rgAlarm.hdr.Type = MMC_TYPE_END;
	rgAlarm.location = DGM_A+g_nSelfId*16;
	if (g_nSelfId == 0)
		rgAlarm.alarmId = INGW_DISCONNECT_ALARM_A;
	else
		rgAlarm.alarmId = INGW_DISCONNECT_ALARM_B;
	rgAlarm.type = ALARM_OFF;
	rgAlarm.alarmFlag = ALARM_OFF;
	rgAlarm.extend[0] = 0;
	sprintf(rgAlarm.comment, "INGW connection : UP");
	msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif

	m_bAlarmFlag = false;

	logprintf(DEBUG_INFO, "INGW_JSON_MANAGER::--------------- ALARM OFF : CONNECTED \n");

	return(0);
}
#endif
#ifdef  JSON_INGW_MODE
int INGW_MS_MANAGER::RegisterINGWRecvAlarm(int nRate)
{
    ALARM_MSG rgAlarm;

#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     cmdCnt = 0, side = 0;
    int     alarmId = (g_nSelfId) ? INGW_NOT_RECEV_ALARM_B : INGW_NOT_RECEV_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));
    side = DGM_A+g_nSelfId*16;

    sprintf(szCommentV5[0], "%s", g_strINGW_IP);
    sprintf(szCommentV5[1], "%s", "Not Recv");
    cmdCnt = 2;

    SEND_AlarmV2(MSG_ID_ALM, alarmId, side, alarmId, side, ALARM_ON, cmdCnt, szCommentV5);
#else
    memset(&rgAlarm, 0x00, sizeof(rgAlarm));
    rgAlarm.hdr.Len = sizeof(rgAlarm);
    rgAlarm.hdr.MsgID = MSG_ID_ALM;
    if (g_nSelfId == 0) // DGM-A Side
        rgAlarm.hdr.CmdNo = INGW_NOT_RECEV_ALARM_A;
    else                // DGM-B Side
        rgAlarm.hdr.CmdNo = INGW_NOT_RECEV_ALARM_B;
    rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
    rgAlarm.hdr.Time = time(NULL);
    rgAlarm.hdr.To = MGM;
    rgAlarm.hdr.Type = MMC_TYPE_END;
    rgAlarm.location = DGM_A+g_nSelfId*16;
    if (g_nSelfId == 0)
        rgAlarm.alarmId = INGW_NOT_RECEV_ALARM_A;
    else
        rgAlarm.alarmId = INGW_NOT_RECEV_ALARM_B;
    rgAlarm.type = ALARM_ON;
    rgAlarm.alarmFlag = ALARM_ON;
    rgAlarm.extend[0] = 2;
    sprintf(rgAlarm.comment, "INGW Interface: Response failure rate exceeded threshold(%d)", m_nAlarmThreshold);
    msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif
    logprintf(DEBUG_LEVEL2, "--------------- ALARM ON : Response failure rate %d, above threshold(%d) \n", nRate, m_nAlarmThreshold);

    m_bRateAlarmFlag = true;

    return(0);
}

int INGW_MS_MANAGER::ReleaseINGWRecvAlarm(void)
{
    ALARM_MSG rgAlarm;

#ifdef OAMSV5_MODE
    char    szCommentV5[8][64];
    char    szIp[64] = {0};
    int     cmdCnt = 0, side = 0;
    int     alarmId = (g_nSelfId) ? INGW_NOT_RECEV_ALARM_B : INGW_NOT_RECEV_ALARM_A;

    memset(szCommentV5, 0x00, sizeof(szCommentV5));

    side = DGM_A+g_nSelfId*16;

    sprintf(szCommentV5[0], "%s", g_strINGW_IP);
    sprintf(szCommentV5[1], "%s", "Recv");
    cmdCnt = 2;

    SEND_AlarmV2(MSG_ID_ALM, alarmId, side, alarmId, side, ALARM_OFF, cmdCnt, szCommentV5);
#else
    memset(&rgAlarm, 0x00, sizeof(rgAlarm));
    rgAlarm.hdr.Len = sizeof(rgAlarm);
    rgAlarm.hdr.MsgID = MSG_ID_ALM;
    if (g_nSelfId == 0) // DGM-A Side
        rgAlarm.hdr.CmdNo = INGW_NOT_RECEV_ALARM_A;
    else                // DGM-B Side
        rgAlarm.hdr.CmdNo = INGW_NOT_RECEV_ALARM_B;
    rgAlarm.hdr.From = DGM_A+g_nSelfId*16;
    rgAlarm.hdr.Time = time(NULL);
    rgAlarm.hdr.To = MGM;
    rgAlarm.hdr.Type = MMC_TYPE_END;
    rgAlarm.location = DGM_A+g_nSelfId*16;
    if (g_nSelfId == 0)
        rgAlarm.alarmId = INGW_NOT_RECEV_ALARM_A;
    else
        rgAlarm.alarmId = INGW_NOT_RECEV_ALARM_B;
    rgAlarm.type = ALARM_OFF;
    rgAlarm.alarmFlag = ALARM_OFF;
    rgAlarm.extend[0] = 0;
    sprintf(rgAlarm.comment, "INGW Interface : Response successful");
    msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);
#endif

    m_bRateAlarmFlag = false;

    logprintf(DEBUG_LEVEL2, "--------------- ALARM OFF : Response successful \n");

    return(0);
}

int INGW_MS_MANAGER::UpdateTraffic(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus)
{
    char sSql[1024];
    int nLen;

    memset(sSql, 0x00, sizeof(sSql));
    sSql[0] = 1;
    nLen = 16;
    nLen += sprintf(sSql+nLen, "begin sp_dgm_traffic(%d, '%s', %d, %d, %d); end;", nASID, sSVCCD, nOUTCnt, nINCnt, !(nLinkStatus) );
    msendsig(nLen, SGM, SGM_ORCL_MSG_ID, (unsigned char*)sSql);

    return 0;
}


int INGW_MS_MANAGER::UpdateTraffic5min(int nASID, char *sSVCCD, int nOUTCnt, int nINCnt, int nLinkStatus, int nSuccCnt, int nTimeout, int nError)
{
    char sSql[1024];
    int nLen;

    memset(sSql, 0x00, sizeof(sSql));
    sSql[0] = 1;
    nLen = 16;

    nLen += sprintf(sSql+nLen, "begin sp_dgm_traffic5min(%d, '%s', %d, %d, %d, %d, %d, %d); end;", nASID, sSVCCD, nOUTCnt, nINCnt, !(nLinkStatus), nSuccCnt, nTimeout, nError);
    msendsig(nLen, SGM, SGM_ORCL_MSG_ID, (unsigned char*)sSql);
    logprintf(DEBUG_LEVEL1, "Stat: %s\n",sSql+16);
    return 0;
}
#endif


#if 0
int main()
{
	int callid = 21111111;
	int ln_temp_as_tid;

	char lz_cmd[64];
	char CurrentTime[14];
	char BeforeTime[14];
	char lz_buf1[64];
	char lz_buf2[64];
	char lz_buf3[64];
	SAM_HEAD aHdr;
	aHdr.board =2;
	aHdr.channel =3;
	aHdr.callid=callid;

	memset(lz_buf1,0x00,sizeof(lz_buf1));
	memset(lz_buf2,0x00,sizeof(lz_buf2));
	memset(lz_buf3,0x00,sizeof(lz_buf3));

	strcpy(lz_buf1,"01012345678,01087654321,08055558888");
	strcpy(lz_buf2,"01012345678,01087654321,08011114444");
	INGW_MS_MANAGER lx_ingw_mgr;
	//	lx_ingw_mgr.Init("192.168.0.109",5004,0x01,1,10,5,6,10);
	lx_ingw_mgr.Init("192.168.0.2",17000,0x01,2,10,5,6,10);
	//	lx_ingw_mgr.Init("127.0.0.1",17000,0x01,2,10,5,6,10);

	while(1){
		memset(lz_cmd,0x00,sizeof(lz_cmd));

		fgets(lz_cmd, sizeof(lz_cmd), stdin);
		lz_cmd[strlen(lz_cmd)-1]=0;

		if(!strcmp(lz_cmd,"1")){
			ln_temp_as_tid = lx_ingw_mgr.test_astid;        
			printf("Keep: as tid = %d\n",ln_temp_as_tid);
			lx_ingw_mgr.SendMessage((char *)&aHdr,lz_buf2,1);			

		}
		else if(!strcmp(lz_cmd,"2")){
			lx_ingw_mgr.SendMessage((char *)&aHdr,lz_buf1,2);
		}
		else if(!strcmp(lz_cmd,"3")){

			sprintf(lz_buf3,"%d",lx_ingw_mgr.test_astid);
			printf("Exit: as tid = %s\n",lz_buf3);
			lx_ingw_mgr.SendMessage((char *)&aHdr,lz_buf3,3);
			memset(lz_buf3,0x00,sizeof(lz_buf3));
		}
	}

	return 0;
}
#endif


