/*****************************************************************
* [ DGM ] version [ V1.0.0 ]                                     * 
*                                                                *
* Copyright ®œ [2014] kt corp. All rights reserved.              *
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
//#include "libcfg.h"
#include "libthread.h"
//#include "xref.h"
/*
enum {
	SRM_MSG_ID = 0x6001,
	DGM_MSG_ID = 0xD003,
	SOAP_MSG_ID = 0xD0F0,
	MMCM_MSG_ID = 0xD0F1,
	CLICKCALL_MSG_ID = 0xD0F2,
	CLICKSVC_MSG_ID = 0xD0F3,
	IPHONE_AUTH_ID = 0xD0F4,
	IPHONE_NOTI_ID = 0xD0F5,
	RELAY_MSG_ID = 0xD0FE,
	PINGPONG_MSG_ID = 0xD0FF
};
*/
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
#define MAX_TOKEN_LEN	64
#define START_ASTID	1000000
#define INIT_ASTID	100000001
#define INIT_ASTID2	200000001
#define MAX_ASTID       199999999
#define MAX_ASTID2      299999999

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

//arsgw error code



enum {
//    NONE_MSG = 0x00,
    GW2_REG_MSG = 0x01, GW2_HEARTBEAT_MSG, GW2_SND_MSG,
        GW2_UNREG_MSG, REG_MSG_SEND_ERR, HEARTBEAT_MSG_SEND_ERR,MAP_INSERT_ERR,PB_RR_RES_SEND_MSG,PV_CREAT_SMS_SNED_MSG,PV_STAT_SMS_SNED_MSG,DEFAULT_SMS_SEND_MSG
};

enum {
        REG_MSG_RES_OK = 0x01, REG_MSG_RES_ERR = 0x02, HEARTBEAT_MSG_RES
    , LBS_MSG_FIND_ERR, MSG_PARSING_ERR,XBUS_SEND_SUCC, XBUS_SEND_ERR,SOCKET_CLOSE,UNKNOWN_MSG
};

#include "DGM_main.h"
#include "inmg_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5


//#ifdef SRP_MODE
extern char g_nHA_State;
//#endif
//080 ≈◊Ω∫∆Æ ≈Î∞Ë
//int g_xbus_recv_cnt=0;
int g_xbus_inmg_send_cnt=0;
int g_squeue_inmg_push_cnt=0;
int g_rqueue_inmg_push_cnt=0;
int g_send_inmg_cnt=0;
int g_recv_inmg_cnt=0;

#ifndef _TEST_ONLY
extern "C"
{
extern unsigned char     g_nSelfId;
extern void logprintf(char nDebugLevel, char *fmt, ...);
}
#else
unsigned char           g_nSelfId=0;
#endif

void*    inmg_dispatch_thread(void* arg)
{
	INMG_MANAGER* ptrManager = (INMG_MANAGER*)arg;
	ptrManager->Dispatch_Thread();
	return 0;  
}

void*    inmg_mg_select_thread(void* arg)
{
	INMG_MANAGER* ptrManager = (INMG_MANAGER*)arg;
	ptrManager->Select_Thread();
	return 0;  
}

void*    inmg_timer_thread(void* arg)
{
	INMG_MANAGER* ptrManager = (INMG_MANAGER*)arg;
	ptrManager->Timer_Thread();
	return 0;  
}
void*    inmg_alive_check_thread(void* arg)
{
	INMG_MANAGER* ptrManager = (INMG_MANAGER*)arg;
        ptrManager->SendAlive();
	return 0;
}
void*    mg_msg_send_thread(void* arg)
{   
    INMG_MANAGER* ptrManager = (INMG_MANAGER*)arg;
    ptrManager->SendMsg_Thread();
    return 0;  
}           
void*    inmg_recv_ack_thread(void* arg)
{   
    INMG_MANAGER* ptrManager = (INMG_MANAGER*)arg;
    ptrManager->RecvAck();
    return 0;  
}
void* inmg_ha_check_thread(void* arg)
{
	INMG_MANAGER* ptrManager = (INMG_MANAGER*)arg;
     ptrManager->HACheak();
}   
 

INMG_MANAGER::INMG_MANAGER()
{
	
	m_sockfd = 0;
	m_lastAliveTime = 0;
	m_nAliveCount = 0;
	m_nMsgId = 0;
	m_nCallId = 0;
	m_Timer = 0;
    m_bAlarmFlag = false;
   
	INMG_HB_STATUS = 0;
	m_nCurrentReq = NONE_MSG;
	setDelimJsonDf();
}

INMG_MANAGER::~INMG_MANAGER()
{

    //min.20141107
	if (m_bAlarmFlag)
        ReleaseConnectAlarm();
            
}


int INMG_MANAGER::readSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec)
{
	int             ln_ret;
        fd_set          lx_read_set;
        struct timeval  lx_time;

        FD_ZERO(&lx_read_set);
        FD_SET(an_sock, &lx_read_set);

        lx_time.tv_sec  = an_timeout_sec;
        lx_time.tv_usec = an_timeout_usec;

        ln_ret = select(an_sock+1, &lx_read_set, NULL, NULL, &lx_time);

        return(ln_ret);

}


/*read api bug modify*/
int INMG_MANAGER::readDataSize(int an_fd, char *az_read_buf,int an_read_size)
{
    int ret;
    int ln_read_len=0;
    int ln_sum_read=0;
    int ln_payload_len=0;

    ln_payload_len = an_read_size;

    logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER: Read Data Info(fd:%d, read size = %d)\n",an_fd,an_read_size);
    if(ln_payload_len <= 0){
        logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER: [SKIP] Read Step(fd:%d, read size = %d)\n",an_fd,an_read_size);
        return 0;
    }

    while(ln_payload_len>0){
        ret = readSockFdWaitForEvent(an_fd, 2,0);
        if (ret <= 0) {
            logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER: Read wait Timeout!!!(error: %d)\n",ret);
            return(-1);
        }
        ln_read_len = read(an_fd,az_read_buf,ln_payload_len);
        if(ln_read_len<=0){
            logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER: Read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
            return (-2);
        }
        ln_sum_read += ln_read_len;
        ln_payload_len -= ln_read_len;
        az_read_buf += ln_read_len;
        logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER: Data read (fd:%d, read len = %d)\n",an_fd,ln_read_len);

    }
    logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER: Data read success(fd:%d, read len = %d)\n",an_fd,ln_sum_read);
    return ln_sum_read;
}

int INMG_MANAGER::readSocketFd(int an_fd, char *az_read_buf,int an_header_size)
{
    int ret;
    int ln_read_len=0;
    int ln_sum_read=0;
    int ln_packet_h_len=an_header_size;
    int ln_payload_len=0;

    char lz_temp_v[17];
    char lz_size_v[17];
    INGW_FP_HEADER lx_ingw_header;
    char *lcp_read_buf = az_read_buf;

    memset(&lx_ingw_header,0x00,INGW_FP_HEADER_SIZE);
    memset(lz_temp_v,0x00,sizeof(lz_temp_v));
    memset(lz_size_v,0x00,sizeof(lz_size_v));


    ret = readSockFdWaitForEvent(an_fd, 10,0);
    if (ret == 0) {
        return 0;
    }


    ln_read_len = readDataSize(an_fd,lcp_read_buf,ln_packet_h_len);
    if(ln_read_len < 0) {
        logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER: Header Data read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
        return -1;//error...read
    }

    logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER: ==========>\n");
    logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER: Recv Header Length = %d\n",ln_read_len);
    logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER: %s\n",lcp_read_buf);
    logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER: <==========\n");

    m_ingw_msg_mgr.getRespHeaderMsg(lcp_read_buf,&lx_ingw_header);
    ln_payload_len = atoi(lx_ingw_header.body_size);

    ln_sum_read +=ln_read_len;
    lcp_read_buf = az_read_buf+ln_read_len;
    ln_read_len = 0;

    ln_read_len = readDataSize(an_fd,lcp_read_buf,ln_payload_len);
    if(ln_read_len < 0){
        logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER: Body Data read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
        return (-1);
    }
    ln_sum_read += ln_read_len;

    logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER: Data read success(fd:%d, len = %d)\n",an_fd,ln_sum_read);
    return ln_sum_read;

}
/*
int INMG_MANAGER::readSocketFd(int an_fd, char *az_read_buf,int an_header_size)
{
	int ret;
        int ln_read_len=0;
        int ln_sum_read=0;
        int ln_packet_h_len=an_header_size;
        int ln_payload_len=0;

	char lz_temp_v[17];
	char lz_size_v[17];
        INGW_FP_HEADER lx_ingw_header;
        char *lcp_read_buf = az_read_buf;

	memset(&lx_ingw_header,0x00,INGW_FP_HEADER_SIZE);
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));
	memset(lz_size_v,0x00,sizeof(lz_size_v));


        ret = readSockFdWaitForEvent(an_fd, 10,0);
    	if (ret == 0) {
        	return 0;
    	}

        ln_read_len = read(an_fd,lcp_read_buf,ln_packet_h_len);
        if(ln_read_len<=0) {
        	logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER: Result = %d ,  Header read failed!!!\n",ln_read_len);
		return -1;//error...read
	}
	logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER: ==========>\n");
	logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER: Recv Header Length = %d\n",ln_read_len);
	logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER: %s\n",lcp_read_buf);
	logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER: <==========\n");

        m_ingw_msg_mgr.getRespHeaderMsg(lcp_read_buf,&lx_ingw_header);


        ln_sum_read +=ln_read_len;
        ln_payload_len = atoi(lx_ingw_header.body_size);
        lcp_read_buf += ln_read_len;
        while(ln_payload_len>0){

                ret = readSockFdWaitForEvent(an_fd, 2,0);
        	if (ret <= 0) {
        		logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER: Body read Timeout!!!\n");
                	return(-1);
        	}
		

                ln_read_len = read(an_fd,lcp_read_buf,ln_payload_len);
                if(ln_read_len<=0){
        		logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER: Result = %d ,  Body read failed!!!\n",ln_read_len);
			return (-1);
		}


                ln_sum_read += ln_read_len;
                ln_payload_len -= ln_read_len;
                lcp_read_buf += ln_read_len;

	}
	logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER: Total read length = %d\n",ln_sum_read);
        return ln_sum_read;

}
*/
int INMG_MANAGER::InitSocket()
{
	int ln_socket = 0;

	INMG_MSG *ln_new_msg;	

	INMG_HB_STATUS=0;
	ln_socket = TCP_MakeClientEx(m_strServer, m_nPort, 5);

	if(ln_socket < 0){
        	logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER:: INMG Connection failed!!!\n");
		if (!m_bAlarmFlag)
            RegisterConnectAlarm();

		return ln_socket;
	}

	m_sockfd = ln_socket;

        logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER: [fd:%d] TCP Session connection success!!!\n",m_sockfd);

	if (m_bAlarmFlag) //min.20141107
    	ReleaseConnectAlarm();

	ln_new_msg = new INMG_MSG;
	ln_new_msg->nType = GW2_REG_MSG;

	m_QueueLock.lock();
        m_MsgQueue.push((long)ln_new_msg);
        m_QueueLock.unlock();

   //     m_IngwSendMutex.lock(); //minwoo
     //   m_IngwSendEvent.signal();//minwoo
      //  m_IngwSendMutex.unlock();		//minwoo
	
	return 0;
}



void INMG_MANAGER::regSvcRequest()
{
        logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER::Send Register Message...\n");

        INMG_MSG *ln_new_msg;

        ln_new_msg = new INMG_MSG;
        ln_new_msg->nType = GW2_REG_MSG;

        m_QueueLock.lock();
        m_MsgQueue.push((long)ln_new_msg);
        m_QueueLock.unlock();

	

	return;

}
int INMG_MANAGER::checkClient(char *az_client)
{
	char *lz_client;

	lz_client = m_ingw_msg_mgr.getASClientName();

//	printf("req: %s, res: %s\n",az_client,lz_client);

	if(!strcmp(az_client,lz_client)){
		return 0;
	}	

	return -1;
}

void INMG_MANAGER::Init(char* serverAddr, int nPort, int asId, char *nAsName,int nAliveTimer, int nAliveLimit, unsigned char nConnectTimer,int nTimeOutTimer,int nTimeoutLbs,int nGap)
{
	//Initialization
        logprintf(DEBUG_LEVEL3, "INMG_JSON_MANAGER:: Init() begin...\n");
//

	// ¡◊±‚¿¸ø° ¿Âæ÷∞° ¿÷æ˙¿ª¡ˆ ∏∏£¥œ... ¿œ¥‹ «ÿ¡¶...
     ReleaseConnectAlarm();

	m_IngwRecvEvent.setMutex(&m_IngwRecvMutex);//min
	m_IngwSendEvent.setMutex(&m_IngwSendMutex);//min

	strcpy(m_strServer, serverAddr);
//	m_nASId = asId;
	m_nPort = nPort;
	m_nAliveTimer = nAliveTimer;
	m_nAliveLimit = nAliveLimit;
	m_nConnectTimer = nConnectTimer;
	m_nTimer_chk    =  nTimeOutTimer;
//	m_nLbsTimer     =  nTimeoutLbs;

	m_bReady = false;
	m_reg_flag = 0;
	m_hb_flag = 0;
	m_hb_chk_cnt = 0;
	m_sockfd = 0;

	m_ingw_msg_mgr.setASClientName(nAsName);
	logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER:: Set Client Name = %s\n",m_ingw_msg_mgr.getASClientName());
	setAsTid(asId);

	logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER:: InitAsTid = %d, MaxAsTid = %d\n",getInitAsTid(),getMaxAsTid());

	pthread_create(&m_TimerThread, NULL, &inmg_timer_thread, (void*)this);
	pthread_detach(m_TimerThread);
	pthread_create(&m_DispatchThread, NULL, &inmg_dispatch_thread, (void*)this);
	pthread_detach(m_DispatchThread);
	pthread_create(&m_SelectThread, NULL, &inmg_mg_select_thread, (void*)this);
	pthread_detach(m_SelectThread);
	pthread_create(&m_RecvAckThread, NULL, &inmg_recv_ack_thread, (void*)this);
	pthread_detach(m_RecvAckThread);
	pthread_create(&m_HAChkThread, NULL, &inmg_ha_check_thread, (void*)this);
	pthread_detach(m_HAChkThread);

	if (g_nHA_State == HA_Active)
		InitSocket();

	pthread_create(&m_AliveChkThread, NULL, &inmg_alive_check_thread, (void*)this);
	pthread_detach(m_AliveChkThread);
	
	logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER:: INGW IP = [%s], Port = [%d], AliveTimer = [%d]\n",m_strServer,m_nPort,m_nAliveTimer);
	logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER:: INGW AliveLimit = [%d], ConnectTimer = [%d], TimeOutTimer = [%d]\n",m_nAliveLimit,m_nConnectTimer,m_nTimer_chk);
        logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER:: Init() end...\n");
}

int INMG_MANAGER::SendMessage(char* az_hdr, char* az_data, int an_msg_type, char* az_key)
{
	int ln_ret;
	char* lz_index;
	char* lz_etx;
	char lz_str_cmd[64];
	INMG_MSG *ln_new_msg;
	SAM_HEAD *lxp_hdr = (SAM_HEAD*)az_hdr;

 
        logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER::SendMessage() SRM ===> DGM\n");

	if (!m_bReady)
	{
        	logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER::SendMessage() Skip  because INMG_MANAGER not ready... [flag:%d]\n",m_bReady);
		return -1;
	}

	ln_new_msg = new INMG_MSG;
	memset(ln_new_msg, 0x00, sizeof(INMG_MSG));

	ln_new_msg->board = lxp_hdr->board;
	ln_new_msg->channel = lxp_hdr->channel;
	ln_new_msg->callid = lxp_hdr->callid;
	strncpy(ln_new_msg->data, az_data, strlen(az_data));
	strncpy(ln_new_msg->key , az_key , strlen(az_key));

	if(an_msg_type == 6){
		ln_new_msg->nType = PV_CREAT_SMS_SNED_MSG;
	}
	else if(an_msg_type == 7){
		ln_new_msg->nType = PV_STAT_SMS_SNED_MSG;
	}
	else{
		ln_new_msg->nType = DEFAULT_SMS_SEND_MSG;
	}


	logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER:: Msg Type = %d,key=%s(board=%d, channel=%d, callid=%u, az_data=%s)\n",
                                  an_msg_type, ln_new_msg->key, ln_new_msg->board, ln_new_msg->channel,ln_new_msg->callid,az_data);

		
	m_QueueLock.lock();
	m_MsgQueue.push((long)ln_new_msg);
	m_QueueLock.unlock();


	return 0;
}

int INMG_MANAGER::Dispatch_Thread()
{
	int m_pMsg_id;
	bool bEmpty;
	time_t aTime;
	INMG_MSG *lxp_temp;
    	INMG_MSG *lxp_ingw_msg;

	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::Dispatch_Thread started...\n");

	while(true)
	{

	//	m_IngwSendEvent.wait();//minwoo

		m_QueueLock.lock();
		bEmpty = m_MsgQueue.empty();
		m_QueueLock.unlock();
		if (!bEmpty)
		{
                	logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER::+ Queue dispatching  size = %d\n",m_MsgQueue.size());
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::Dispatch_Thread Evnet...\n");

			m_QueueLock.lock();
			lxp_temp = (INMG_MSG*)m_MsgQueue.front();			
			m_MsgQueue.pop();
			m_QueueLock.unlock();
			
			lxp_ingw_msg = new INMG_MSG;//ÏùëÎãµÏùÑ Î∞õÍ±∞ÎÇò ÌÉÄÏûÑÏïÑÏõÉÏùºÍ≤ΩÏö∞ Ìï¥Ï†ú
			memcpy(lxp_ingw_msg,lxp_temp,sizeof(INMG_MSG));
			
			delete lxp_temp;					
			logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER::Queue Pop INGW Msg : type= %d ,  call id= %d, board = %d , channel = %d\n",
                                                        lxp_ingw_msg->nType, lxp_ingw_msg->callid,lxp_ingw_msg->board,lxp_ingw_msg->channel);

			SendMsg(lxp_ingw_msg);
		}
		usleep(100);//minwoo
	}
	return 0;
}

int INMG_MANAGER::Select_Thread()
{
	sleep(2);
	int ln_sock_ret;
	char lz_sock_read_buf[1024];	
	char *lz_temp_buf;	

	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Select_Thread started...\n");

	while(true)
	{
		if (m_sockfd==0){
                        logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER::Connection Try...\n");

			if (g_nHA_State == HA_Active){
				InitSocket();				
			}
			else{
				logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER:: Standby!!! \n");
				if (m_bAlarmFlag)   // INGW ¿Âæ÷∞° ¿÷¥Ÿ∏È ¿œ¥‹ «ÿ¡¶...
            	{
                	ReleaseConnectAlarm();
            	}
			}
		
			sleep(2);
			continue;
		}
	
		memset(lz_sock_read_buf,0x00,sizeof(lz_sock_read_buf));

		ln_sock_ret = readSocketFd(m_sockfd, lz_sock_read_buf,INGW_FP_HEADER_SIZE-4);
		if(ln_sock_ret == 0){
			continue;
		}
		else if(ln_sock_ret < 0){
                        logprintf(DEBUG_ERROR, "INMG_JSON_MANAGER::Read Message failed ==> Connection Close\n");
			socketClose();
		}
		else{
			lz_temp_buf = new char[1024];

			memcpy(lz_temp_buf,lz_sock_read_buf,sizeof(lz_sock_read_buf));

			logprintf(DEBUG_LEVEL2, "INMG_JSON_MANAGER:: Select read !!! -> RcveQueue Push\n");
			
			m_RecvQueueLock.lock();
			m_RecvQueue.push((long)lz_temp_buf);
			m_RecvQueueLock.unlock();

			g_rqueue_inmg_push_cnt=g_rqueue_inmg_push_cnt+1;//080 ≈◊Ω∫∆Æ ≈Î∞Ë

		}
	}
	return 0;
}




int  INMG_MANAGER::RecvAck()
{
	bool lb_empty;
	int  ln_ingw_body_size;
	char *lz_recv_buf;
	char lz_ingw_cmd[17],lz_ingw_svc[17],lz_ingw_client[17],lz_ingw_size[17];
	char lz_ingw_msg_buf[1024],lz_ingw_body_buf[1024];

	LLONG_INT ln_tid;
    int ln_ret,ln_head_len;
    short ln_board,ln_channel;
    unsigned int ln_callid;
    SAM_HEAD lx_sam_msg_head;
    INMG_MSG *lxp_uningw_msg;

    char lz_send_buf[256];	

	INGW_FP_HEADER lx_ingw_header;
	INMG_MSG      *lxp_ingw_msg;
	INGW_COMM_BODY lxp_comm_body;
	
	while(true)
    { 

        //		m_IngwRecvEvent.wait();/minwoo

        m_RecvQueueLock.lock();
        lb_empty = m_RecvQueue.empty();
        m_RecvQueueLock.unlock();

        if (!lb_empty){
            m_RecvQueueLock.lock();
            lz_recv_buf = (char *)m_RecvQueue.front();
            m_RecvQueue.pop();
            m_RecvQueueLock.unlock();
            logprintf(DEBUG_LEVEL1, "INMG_JSON_MANAGER:: RcveQueue Event!!!  ----> RecvAck()\n");

            g_recv_inmg_cnt=g_recv_inmg_cnt+1;

            memset(lz_ingw_cmd,0x00,sizeof(lz_ingw_cmd));
            memset(lz_ingw_svc,0x00,sizeof(lz_ingw_svc));
            memset(&lx_ingw_header,0x00,sizeof(lx_ingw_header));
            memset(lz_ingw_client,0x00,sizeof(lz_ingw_client));
            memset(lz_ingw_msg_buf,0x00,sizeof(lz_ingw_msg_buf));
            memcpy(lz_ingw_msg_buf,lz_recv_buf,sizeof(lz_ingw_msg_buf));
           // memcpy(lz_ingw_msg_buf,lz_recv_buf,strlen(lz_recv_buf));
            logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER:%s\n", lz_ingw_msg_buf);

            delete lz_recv_buf;

            m_ingw_msg_mgr.getRespHeaderMsg(lz_ingw_msg_buf,&lx_ingw_header);
            strcpy(lz_ingw_cmd,lx_ingw_header.cmd);
           // strncpy(lz_ingw_cmd, lx_ingw_header.cmd, sizeof(lx_ingw_header.cmd));
            strcpy(lz_ingw_svc,lx_ingw_header.svc_name);
            strcpy(lz_ingw_client,lx_ingw_header.client);
            logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER: ===========Read Message Header Parsing============\n");
            logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER: Cmd             = %s\n", lx_ingw_header.cmd);
            logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER: Cmd  Msg           = %s\n", lz_ingw_cmd);
            logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER: Svc(REQ:Client) = %s\n", lx_ingw_header.svc_name);
            logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER: Client(REQ:Svc) = %s\n", lx_ingw_header.client);
            logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER: ==================================================\n");
            logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: Total Recv Msg \n %s\n",lz_ingw_msg_buf);
            if(!strcmp(lz_ingw_cmd, INGW_SERVICE_REG_OK)){
                lxp_ingw_msg = getFindIngwMsg(REG_MSG_TID);
                if(!lxp_ingw_msg){
                    //	Event_Display(MSG_RECV_EVENT,LBS_MSG_FIND_ERR);
                }
                else{

                    m_bReady = true; //service start...
                    m_reg_flag = 2;
                    logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: Ready flag = %d\n",m_bReady);
                    if (m_bAlarmFlag)
                        ReleaseConnectAlarm();

                    Event_Display(MSG_RECV_EVENT,REG_MSG_RES_OK);
                    delete lxp_ingw_msg;//MIN 20161208 ADD
                }

            }
            else if(!strcmp(lz_ingw_cmd, INGW_SERVICE_REG_ERR)){
                Event_Display(MSG_RECV_EVENT,REG_MSG_RES_ERR);
                socketClose();
            }			
            else if(!strcmp(lz_ingw_cmd, INMG_HEARTBEAT_REQ_RES)){
                Event_Display(MSG_RECV_EVENT,HEARTBEAT_MSG_RES);
                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: Heart Beat check \n");
                m_hb_flag = 2; //heartbeat check ok....


                memset(lz_ingw_size,0x00,sizeof(lz_ingw_size));
                memset(lz_ingw_body_buf,0x00,sizeof(lz_ingw_body_buf));
                strcpy(lz_ingw_size,lx_ingw_header.body_size);
                ln_ingw_body_size = atoi((char *)lz_ingw_size);

                memcpy(lz_ingw_body_buf,lz_ingw_msg_buf+(INGW_FP_HEADER_SIZE-4),ln_ingw_body_size);

                RespHBMsg(lz_ingw_body_buf);//BODY MSG √≥∏Æ	

                //		g_recv_ingw_cnt=g_recv_ingw_cnt-1; //080 ≈◊Ω∫∆Æ ≈Î∞Ë
                //		g_rqueue_push_cnt=g_rqueue_push_cnt+1;//080 ≈◊Ω∫∆Æ ≈Î∞Ë
            }			
            else if(!strcmp(lz_ingw_cmd, INGW_SVC_INFO_REQ_RES) ||
                    !strcmp(lz_ingw_cmd, INGW_SVC_INFO_REQ_RES_OK) ||
                    !strcmp(lz_ingw_cmd, INGW_SVC_INFO_REQ_RES_ERR)){

                memset(lz_ingw_size,0x00,sizeof(lz_ingw_size));
                memset(lz_ingw_body_buf,0x00,sizeof(lz_ingw_body_buf));

                strcpy(lz_ingw_size,lx_ingw_header.body_size);
                ln_ingw_body_size = atoi((char *)lz_ingw_size);

                memcpy(lz_ingw_body_buf,lz_ingw_msg_buf+(INGW_FP_HEADER_SIZE-4),ln_ingw_body_size);

                if(!strcmp(lz_ingw_client,INGW_SVC_PB) || !strcmp(lz_ingw_svc,INGW_SVC_PB)){
                    //			analysisReqReroutingMsg(&lx_ingw_header, lz_ingw_body_buf);	
                }
                else{
                    logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: Command:[%s] - Unkown Service Name[%s]!!!\n",INGW_SVC_INFO_REQ_RES,lz_ingw_svc);
                    ///////////////3.14 ºˆ¡§«‘
                    memset(&lx_sam_msg_head,0x00,sizeof(SAM_HEAD));
                    memset(lz_send_buf,0x00,sizeof(lz_send_buf));
                    memset(&lxp_comm_body,0x00,sizeof(lxp_comm_body));

                    ln_ret = m_ingw_msg_mgr.getCommonBodyMsg(lz_ingw_body_buf,&lxp_comm_body);
                    if(ln_ret < 0){
                        logprintf(DEBUG_ERROR,"INMG_JSON_MANAGER: Common Body Parsing Error!!!\n");
                    }

                    ln_tid = lxp_comm_body.tid;
                    lxp_uningw_msg = getFindIngwMsg(ln_tid);
                    if(!lxp_uningw_msg){
                        //		Event_Display(MSG_RECV_EVENT,ARSGW_KEEP_MSG_FIND_ERR);
                        logprintf(DEBUG_ERROR,"INMG_JSON_MANAGER:: Not Find Tid[%lld]\n",ln_tid);
                        continue;
                    }

                    ln_board = lxp_uningw_msg->board;
                    ln_channel = lxp_uningw_msg->channel;
                    ln_callid = lxp_uningw_msg->callid;

                    logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: board:%d(%d), channel:%d(%d), callid:%d(%d), tid:%lld(%lld), key:%s, data:%s\n"
                            ,ln_board,lxp_uningw_msg->board , ln_channel,lxp_uningw_msg->channel, ln_callid,lxp_uningw_msg->callid, ln_tid,lxp_uningw_msg->tid, lxp_uningw_msg->key, lxp_uningw_msg->data);

                    if(ln_board >=0 && ln_channel >=0){
                        lx_sam_msg_head.id = EVENT_EXT_CALL;
                        lx_sam_msg_head.board = ln_board;
                        lx_sam_msg_head.channel = ln_channel;
                        lx_sam_msg_head.callid = ln_callid;
                        ln_head_len = sizeof(SAM_HEAD);
                        memcpy(lz_send_buf,&lx_sam_msg_head, ln_head_len);

                        if (lxp_comm_body.result == 0)
                        {
                            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, 100, PARAM_ETX);
                        }
                        else
                        {
                            ln_head_len += sprintf(lz_send_buf+ln_head_len, EVENT_INTPARAM_FORMAT, "resultcode", PARAM_STX, lxp_comm_body.result, PARAM_ETX);
                        }

                        logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: Unknown Service Error type[%d][%d]\n",lxp_uningw_msg->nType, lxp_comm_body.result);
                        msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);

                        delete lxp_uningw_msg;
                        //////////////////////////////////////////////////////////////
                    }	
                }

            }
            else{

            }

        }//if(!lb_empty)

        usleep(100);//minwoo
    }//while()
    return 0;
}

void INMG_MANAGER::sendTimeoutMsg(INMG_MSG *axp_ingw_msg)
{
		int ln_head_len = 0;
		int ln_ret;
		short ln_board,ln_channel;
		unsigned int ln_callid;
		LLONG_INT ln_tid;

		INMG_MSG      *lxp_ingw_msg;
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
			logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: Timout Msg!!!\n");
			msendsig(ln_head_len, SRM_00+ln_board, SRM_MSG_ID, (unsigned char*)lz_send_buf);
		}
		
}

//add hwang 
void INMG_MANAGER::RespHBMsg(char *az_ingw_body)
{
	LLONG_INT ln_tid;
	int ln_head_len;
	int ln_ret;

	char lz_send_buf[256]; 
	char lz_body_buf[1024]; 
	
	INMG_MSG      *lxp_ingw_msg; 
	INGW_COMM_BODY lx_ingw_comm_body;
	char HB_BODY[10];

	
	memset(lz_send_buf,0x00,sizeof(lz_send_buf));
	memset(&lx_ingw_comm_body,0x00,sizeof(INGW_COMM_BODY));
	memset(HB_BODY,0x00, sizeof(HB_BODY));

	 
	logprintf(DEBUG_LEVEL2,"INMG_JSON_MANAGER:: Recv HB body\n%s\n",az_ingw_body);

	ln_ret = m_ingw_msg_mgr.getHBMsg(az_ingw_body, &lx_ingw_comm_body, HB_BODY);

	
	if(!strcmp(HB_BODY, "A"))
	{
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: Status = %s Active\n", HB_BODY);
		INMG_HB_STATUS = 1;
	}
	else
	{
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: Status = %s Block\n", HB_BODY);
		INMG_HB_STATUS = 0;
	}
}



int INMG_MANAGER::StrTok(char *aCmd,char (*str)[MAX_TOKEN_LEN],char *aDelim) //char str[][12]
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
int INMG_MANAGER::StrTok2(char *aCmd,char (*str)[CTN_MAX_LEN],char *aDelim) 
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


int INMG_MANAGER::Timer_Thread()
{
	sleep(2);
	int ln_map_size;
	int ln_ret;

        logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::Timer_Thread started...\n");
	
	while(1){
		ln_map_size = m_Ingw_map.size();
		if(ln_map_size>0){
			ln_ret = getFindTimeOutIngwMsg();
			if(ln_ret < 0){
				socketClose();	
			}
			usleep(5000); //2Ï¥à
		}
		else{
			usleep(5000);//  0.5Ï¥à
		}
	}
}



void INMG_MANAGER::makeSendTime(char* az_time)
{
        time_t clock;
        struct tm* lxp_local_time;

        time(&clock);
        lxp_local_time = localtime(&clock);

        sprintf(az_time, "%4d%02d%02d%02d%02d%02d", lxp_local_time->tm_year+1900, lxp_local_time->tm_mon+1, lxp_local_time->tm_mday,
                        lxp_local_time->tm_hour, lxp_local_time->tm_min, lxp_local_time->tm_sec);
}

time_t INMG_MANAGER::convStringToTime(char *aDateTime)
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

time_t INMG_MANAGER::getDiffTime(char *aDateStart, char *aDateEnd)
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

INMG_MSG* INMG_MANAGER::getFindIngwMsg(LLONG_INT an_tid)
{
	INMG_MSG *lxp_ingw_msg;

	std::map<LLONG_INT,INMG_MSG*>::iterator it;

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
               
}
INMG_MSG* INMG_MANAGER::getFindIngwMsg2(LLONG_INT an_tid)
{
    INMG_MSG *lxp_ingw_msg;

    std::map<LLONG_INT,INMG_MSG*>::iterator it;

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


void INMG_MANAGER::delIngwMsg(LLONG_INT an_tid)
{
        INMG_MSG *lxp_ingw_msg;

        std::map<LLONG_INT,INMG_MSG*>::iterator it;

        m_MapMutex.lock();
        it = m_Ingw_map.find(an_tid);
	if(it == m_Ingw_map.end()){
                m_MapMutex.unlock();
                return;
        }

        lxp_ingw_msg = it->second;
        m_Ingw_map.erase(it);
        m_MapMutex.unlock();
	
	delete lxp_ingw_msg;

        return;
}

int INMG_MANAGER::getFindTimeOutIngwMsg()
{
#define SR_ROUTING_TIMER	7200
#define INMG_DEFAULT_TIMER	2

	LLONG_INT ln_tid;
	time_t ln_diff_time;
	char lz_current_time[15];
	char *lz_cmp_time;
    SAM_HEAD      lx_sam_msg_head;

	INMG_MSG *lxp_ingw_msg;

	std::map<LLONG_INT,INMG_MSG*>::iterator it;

	memset(lz_current_time,0x00,sizeof(lz_current_time));
	makeSendTime(lz_current_time);

	//	void INGW_FP_MANAGER::sendTimeoutMsg(INMG_MSG *axp_ingw_msg);

	m_MapMutex.lock();
	for(it = m_Ingw_map.begin() ;it != m_Ingw_map.end(); ++it){
		ln_tid = it->first;
		lxp_ingw_msg = it->second;
		lz_cmp_time = lxp_ingw_msg->sendtime;
		ln_diff_time = getDiffTime(lz_current_time,lz_cmp_time);
		if(ln_tid == REG_MSG_TID){
			if(ln_diff_time >= m_nConnectTimer){
				logprintf(DEBUG_ERROR,"INMG_JSON_MANAGER:: REG Tid[%d] Time out... message delete...\n",ln_tid);
				Event_Display(TIMER_EVENT,ln_tid);
				m_Ingw_map.erase(it);
				delete lxp_ingw_msg;
				m_MapMutex.unlock();
				//				socketClose();
				return -1;
			}

		}
        else{
            if(ln_diff_time >= INMG_DEFAULT_TIMER){
                logprintf(DEBUG_ERROR,"INMG_JSON_MANAGER:: INMG_DEFAULT_TIMER Tid[%lld] Time out\n",ln_tid);

                sendTimeoutMsg(lxp_ingw_msg);

                m_Ingw_map.erase(it);
                delete lxp_ingw_msg;
                break;
            }
        }
	}
	m_MapMutex.unlock();

	return 0;
}

void INMG_MANAGER::printIngwMsg()
{
	int ln_map_size;
	INMG_MSG *lxp_ingw_msg;
	std::map<LLONG_INT,INMG_MSG*>::iterator it;
	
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

int INMG_MANAGER::addIngwMsg(LLONG_INT an_tid,INMG_MSG *axp_ingw_msg)
{

	std::pair<std::map<LLONG_INT,INMG_MSG*>::iterator,bool> ln_ret;

	m_MapMutex.lock();
	ln_ret = m_Ingw_map.insert(std::pair<LLONG_INT,INMG_MSG*>(an_tid,axp_ingw_msg) );
	if(ln_ret.second == false){
		m_MapMutex.unlock();
		return -1;
	}

	m_MapMutex.unlock();
	return 0;
}

void INMG_MANAGER::removeIngwMsg()
{
	int ln_map_size;
	INMG_MSG *lxp_ingw_msg;

        std::map<LLONG_INT,INMG_MSG*>::iterator it;

	ln_map_size = m_Ingw_map.size();
        if(ln_map_size <= 0){
                return;
        }

	m_MapMutex.lock();
	for(it = m_Ingw_map.begin() ;it != m_Ingw_map.end(); ++it){
                lxp_ingw_msg = it->second;
//		printf("remove tid = %d\n",lxp_ingw_msg->tid);
                delete lxp_ingw_msg;
        }
	m_MapMutex.unlock();

        m_Ingw_map.clear();

	return;
}




int INMG_MANAGER::SendMsg(INMG_MSG* axp_ingw_msg)
{
	char lc_msg_type;
	char lz_send_buf[STR_MAX_LEN];
	int ln_ret,ln_ret_err;

	memset(lz_send_buf,0x00,sizeof(lz_send_buf));

	lc_msg_type = axp_ingw_msg->nType;

	switch(lc_msg_type){
		case GW2_REG_MSG: m_ingw_msg_mgr.createSvcRegMsg(lz_send_buf);
				  if(m_reg_flag == 0){
				  	ln_ret = write(m_sockfd,lz_send_buf,strlen(lz_send_buf));
				  	if(ln_ret < 0){
						socketClose();
						delete axp_ingw_msg;
						ln_ret_err = -1;
				  	}		
				  	else{
				  		m_reg_flag = 1; //registing

						axp_ingw_msg->tid = REG_MSG_TID;
						makeSendTime(axp_ingw_msg->sendtime);

						ln_ret = addIngwMsg(REG_MSG_TID,axp_ingw_msg);
						if(ln_ret < 0){
                        				logprintf(DEBUG_ERROR,"INMG_JSON_MANAGER::  ingw Map insert failed ---> delete ingw REG msg...\n");
							Event_Display(MSG_SEND_EVENT, MAP_INSERT_ERR);
							delete axp_ingw_msg;
							return -1;
						}
				  	}		 
				  }else{
					delete axp_ingw_msg; //MIN 20161208 ADD
				  }
				break;
		case GW2_HEARTBEAT_MSG: m_ingw_msg_mgr.createSvcHBMsg(lz_send_buf); 
					delete axp_ingw_msg;
				  	ln_ret = write(m_sockfd,lz_send_buf,strlen(lz_send_buf));
                                  	if(ln_ret < 0){
                                        	socketClose();
                                        	ln_ret_err = -2;
                                  	}
                                  	else{
                                        	m_hb_flag = 1; //registing
						m_hb_chk_cnt++;
                                  	}
				break;
		case GW2_UNREG_MSG: delete axp_ingw_msg; break;
		case DEFAULT_SMS_SEND_MSG:
		case PV_STAT_SMS_SNED_MSG:
		case PV_CREAT_SMS_SNED_MSG: 
                            char temp_buf[128];
                            memset(temp_buf, 0x00, sizeof(temp_buf));

                            sprintf (temp_buf,"%02d%06d", (axp_ingw_msg->board + 1), axp_ingw_msg->channel);
                            axp_ingw_msg->tid = atoi(temp_buf);
                            logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::DEFAULT_SMS_SEND_MSG tid:%s(%ld)\n",temp_buf, axp_ingw_msg->tid);
                            makeSendTime(axp_ingw_msg->sendtime);

                            ln_ret = addIngwMsg(axp_ingw_msg->tid, axp_ingw_msg);
                            if(ln_ret < 0){
                                logprintf(DEBUG_ERROR,"INMG_JSON_MANAGER::  ingw Map insert failed ---> delete ingw REG msg...\n");
                                Event_Display(MSG_SEND_EVENT, MAP_INSERT_ERR);
                                delete axp_ingw_msg;
                                return -1;
                            }
                            ln_ret = sendSmsMessage(axp_ingw_msg);
                            if(ln_ret < 0){
                                logprintf(DEBUG_ERROR,"INMG_JSON_MANAGER:: Send Fail[%d]\n", ln_ret);
                                if(ln_ret == -1){
                                    socketClose();
                                    delete axp_ingw_msg;
                                    ln_ret_err = -12;
                                }
                                else if(ln_ret == -2){
                                    delete axp_ingw_msg; //MIN 20161208 ADD
                                    ln_ret_err = -12;
                                }
                            }
                            break;
        default: delete axp_ingw_msg; ln_ret_err = -13; break;

        }
        return 0;
}
void INMG_MANAGER::socketClose()
{
        logprintf(DEBUG_ERROR,"INGW_JSON_MANAGER:: Socket[%d] Close\n",m_sockfd);
        Event_Display(MSG_RECV_EVENT,SOCKET_CLOSE);
        m_SocketMutex.lock();
        if(m_sockfd != 0 && m_sockfd > 0){
                close(m_sockfd);
                m_sockfd = 0;
                printf("INGW_JSON_MANAGER:: Socket[%d] Close2\n",m_sockfd);
        }
        else{
                m_sockfd = 0;
        }

        m_bReady = false;
        m_reg_flag = 0;
    	m_hb_flag = 0;
    	m_hb_chk_cnt = 0;

//HB ACTIVE/BLOCK ªÛ≈¬∏¶ BLOCK¿∏∑Œ √≥∏Æ
	INMG_HB_STATUS = 0;

        if (!m_bAlarmFlag)
        RegisterConnectAlarm();

        removeIngwMsg();
        //removeArsgwMsgMap();

        m_SocketMutex.unlock();

        return;
}


int INMG_MANAGER::sendSmsMessage(INMG_MSG* axp_ingw_msg)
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
	
		return -2;
	}	

	if(axp_ingw_msg->nType == PV_CREAT_SMS_SNED_MSG){
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: StrTok Parsing Data Print\n");
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Calling  = [%s]\n",&lz_pv_field[0]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Called   = [%s]\n",&lz_pv_field[1]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Callback = [%s]\n",&lz_pv_field[2]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: WantCharging = [%s]\n",&lz_pv_field[3]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: ChargingCode = [%s]\n",&lz_pv_field[4]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: ChargingName = [%s]\n",&lz_pv_field[5]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: PV Create Number = [%s]\n",&lz_pv_field[6]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: PV Period = [%s]\n",&lz_pv_field[7]);	
			
		//sms 1

		ln_text_len = sprintf(lz_sms_text,"[1580 ¿¸»≠≈ı«•]\n≈ı«•π¯»£ %s\n≈ı«•±‚∞£ %s¿œ\n∞·∞˙¡∂»∏¥¬ ≈ı«•¡æ∑· »ƒ 3¿œ±Ó¡ˆ ∞°¥…",&lz_pv_field[6],&lz_pv_field[7]);
		/*	
		*/

		m_ingw_msg_mgr.createSMSBodyMsg_INMG(lz_body_v,(char *)&lz_pv_field[0], (char *)&lz_pv_field[1], (char *)&lz_pv_field[2],ln_text_len, lz_sms_text, atoi(lz_pv_field[3]), atoi(lz_pv_field[4]),(char *)&lz_pv_field[5]);
		setBodySizeDf(lz_body_size,strlen(lz_body_v));
	
		m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INMG_SVC_PVSMS,lz_body_size);
	
		setTotalMsgDf(lz_header_v,lz_body_v);

		ln_send_size = strlen(lz_header_v);

			if(INMG_HB_STATUS)
				ln_ret = write(m_sockfd,lz_header_v,ln_send_size);
			else
			{
				logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Send Fail INMG BLOCK\n");
				return -2; 
			}
        		if(ln_ret < 0){
                	return -1;
        		}
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::  ==============SMS Message===================\n");
        	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::  ============================================\n");

	}
	else if(axp_ingw_msg->nType == DEFAULT_SMS_SEND_MSG){
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: StrTok Parsing Data Print\n");
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Calling  = [%s]\n",&lz_pv_field[0]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Called   = [%s]\n",&lz_pv_field[1]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Callback = [%s]\n",&lz_pv_field[2]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: WantCharging = [%s]\n",&lz_pv_field[3]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: ChargingCode = [%s]\n",&lz_pv_field[4]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: ChargingName = [%s]\n",&lz_pv_field[5]);	
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: DESC = [%s]\n",&lz_pv_field[6]);	
			
		//sms 1

		ln_text_len = sprintf(lz_sms_text,"%s",&lz_pv_field[6]);
		/*	
		*/
        if (strlen(axp_ingw_msg->key) > 0)
        {
            logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: tid  = [%ld]\n",axp_ingw_msg->tid);	
            m_ingw_msg_mgr.createSMSBodyMsg_INMGV2(lz_body_v,(char *)&lz_pv_field[0], (char *)&lz_pv_field[1], (char *)&lz_pv_field[2],ln_text_len, lz_sms_text, atoi(lz_pv_field[3]), atoi(lz_pv_field[4]),(char *)&lz_pv_field[5], axp_ingw_msg->tid);
            setBodySizeDf(lz_body_size,strlen(lz_body_v));

            m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),axp_ingw_msg->key,lz_body_size);
        }
        else
        {
            m_ingw_msg_mgr.createSMSBodyMsg_INMG(lz_body_v,(char *)&lz_pv_field[0], (char *)&lz_pv_field[1], (char *)&lz_pv_field[2],ln_text_len, lz_sms_text, atoi(lz_pv_field[3]), atoi(lz_pv_field[4]),(char *)&lz_pv_field[5]);
            setBodySizeDf(lz_body_size,strlen(lz_body_v));

            m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INMG_SVC_PVSMS,lz_body_size);
        }
	
		setTotalMsgDf(lz_header_v,lz_body_v);

        ln_send_size = strlen(lz_header_v);

        if(INMG_HB_STATUS)
            ln_ret = write(m_sockfd,lz_header_v,ln_send_size);
        else
        {
            logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Send Fail INMG BLOCK\n");
            return -2; 
        }
        if(ln_ret < 0){
            return -1;
        }
		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::  ==============SMS Message===================\n");
        logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
        logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::  ============================================\n");

	
	}
	else if(axp_ingw_msg->nType == PV_STAT_SMS_SNED_MSG){
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: StrTok Parsing Data Print\n");
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Calling  = [%s]\n",&lz_pv_field[0]);
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Called   = [%s]\n",&lz_pv_field[1]);
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Callback = [%s]\n",&lz_pv_field[2]);
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: WantCharging = [%s]\n",&lz_pv_field[3]);
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: ChargingCode = [%s]\n",&lz_pv_field[4]);
       		logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: ChargingName = [%s]\n",&lz_pv_field[5]);
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Total Vote Cnt = [%d]\n",atoi(lz_pv_field[6]));
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Total Menu Cnt = [%d]\n",atoi(lz_pv_field[7]));
		ln_total_menu_cnt = atoi(lz_pv_field[7]);
		for(i = 0 ; i < ln_total_menu_cnt ; i++){
			logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: No.%d = [%d]\n",i+1,atoi(lz_pv_field[i+8]));
		}
		i=1;
		ln_text_len = sprintf(lz_sms_text,"[1580 ¿¸»≠≈ı«•]\n√— ≈ı«•ºˆ %s«•\n",&lz_pv_field[6]);
		while(1){

			memcpy(lz_sms_temp,lz_sms_text,strlen(lz_sms_text));
			ln_temp_len = ln_text_len;

			ln_text_len += sprintf(lz_sms_text+ln_text_len,"%dπ¯ %s«•\n",i,&lz_pv_field[i+7]);

			if(ln_text_len > 80){
            			memcpy(lz_sms_text,lz_sms_temp,sizeof(lz_sms_temp));
            			i--;
            			ln_text_len = 0;	

            			m_ingw_msg_mgr.createSMSBodyMsg_INMG(lz_body_v,(char *)&lz_pv_field[0], (char *)&lz_pv_field[1], (char *)&lz_pv_field[2],ln_temp_len, lz_sms_text, atoi(lz_pv_field[3]), atoi(lz_pv_field[4]),(char *)&lz_pv_field[5]);
            			setBodySizeDf(lz_body_size,strlen(lz_body_v));

				m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INMG_SVC_PVSMS,lz_body_size);

            			setTotalMsgDf(lz_header_v,lz_body_v);

            			ln_send_size = strlen(lz_header_v);

				if(INMG_HB_STATUS)
            				ln_ret = write(m_sockfd,lz_header_v,ln_send_size);
				else
				{
					logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: Send Fail INMG BLOCK STATUS\n");
					return -2;
				}
            			if(ln_ret < 0){
                			return -1;
            			}
				logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::  ==============SMS Message===================\n");
            			logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
            			logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::  ============================================\n");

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
	
		m_ingw_msg_mgr.createSMSBodyMsg_INMG(lz_body_v,(char *)&lz_pv_field[0], (char *)&lz_pv_field[1], (char *)&lz_pv_field[2],ln_text_len, lz_sms_text, atoi(lz_pv_field[3]), atoi(lz_pv_field[4]),(char *)&lz_pv_field[5]);
       		 setBodySizeDf(lz_body_size,strlen(lz_body_v));
                
       		 m_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,m_ingw_msg_mgr.getASClientName(),INMG_SVC_PVSMS,lz_body_size);
                
        	setTotalMsgDf(lz_header_v,lz_body_v);
                
        	ln_send_size = strlen(lz_header_v);
	
		if(INMG_HB_STATUS)
		{
        		ln_ret = write(m_sockfd,lz_header_v,ln_send_size);
		}
		else	
		{
			logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER:: INMG BLOCK STATUS\n");
			return  -2; 
	
		}	
        	if(ln_ret < 0){
             	return -1;
        	}
       	 	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::  ==============SMS Message===================\n");
        	logprintf(DEBUG_LEVEL1,"%s\n",lz_header_v);
        	logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER::  ============================================\n");


	}
	else{
		return -2;
	}
	//delete axp_ingw_msg;
	return 0;

}



//20141231_minwoo SCM CHANNEL «“¥Á
void INMG_MANAGER::ReqChannelALLOC(REQ_INGW_REROUTING *axp_res_ingw_rerouting)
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
        logprintf(DEBUG_LEVEL3, "INMG_JSON_MANAGER:: PB SERVICE Channel Allocation Message\n");
    }

}
//20150210_minwoo
int INMG_MANAGER::SetSmsTextLen(char *az_sms_text_len,int an_len)
{
	int ln_len;
	
	ln_len = sprintf(az_sms_text_len,"\"SMS¥‹πÆ\" = '%d'",an_len);

	return ln_len;
}

void INMG_MANAGER::Event_Display(char ac_event,int ac_type)
{
	char lc_event;
	int  lc_type;
	
	lc_event = ac_event;
	lc_type = ac_type;

	if(lc_event == MSG_SEND_EVENT){
		switch(lc_type){

                        case GW2_REG_MSG:	
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: GW2_REG_MSG [DGM ===> INGW] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
						break;
                        case GW2_HEARTBEAT_MSG: 
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: GW2_HEARTBEAT_MSG [DGM ===> INGW] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
						break;
			case REG_MSG_SEND_ERR: 	
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: REG_MSG_SEND_ERR [DGM ===> INGW] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
						break;
			case HEARTBEAT_MSG_SEND_ERR: 	
							logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                        logprintf(DEBUG_LEVEL3,"INMG_JSON_MANAGER: HEARTBEAT_MSG_SEND_ERR [DGM ===> INGW] ENVENT!!! \n");
                                                        logprintf(DEBUG_LEVEL1,"==============================================================\n");
							break;
			case MAP_INSERT_ERR: 
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: MAP_INSERT_ERR [DGM ===> MAP] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
						break;
			default:break;
                }

	}
	else if(lc_event == MSG_RECV_EVENT){
		switch(lc_type){

			case REG_MSG_RES_OK:    
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: REG_MSG_RES_OK [DGM <====> INGW] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                break;
			case REG_MSG_RES_ERR:  
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: REG_MSG_RES_ERR [DGM <=== INGW] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                break;

			case HEARTBEAT_MSG_RES:  
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: HEARTBEAT_MSG_RES [DGM <=== INGW] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                break;


			case MSG_PARSING_ERR:   
						logprintf(DEBUG_LEVEL1,"========================================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: MSG_PARSING_ERR [Incorrect message <=== INGW] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"========================================================================\n");
						break;

			case XBUS_SEND_SUCC:  
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: XBUS_SEND_SUCC [DGM ===> XBUS] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
						break;

			case XBUS_SEND_ERR:     
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: XBUS_SEND_ERR [DGM ===> XBUS] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
						break;

			case SOCKET_CLOSE:      
						logprintf(DEBUG_LEVEL3,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL3,"INMG_JSON_MANAGER: SOCKET_CLOSE [DGM <==X==> INMG] ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL3,"==============================================================\n");
						break;

			case UNKNOWN_MSG:       
						logprintf(DEBUG_LEVEL1,"==============================================================\n");
                                                logprintf(DEBUG_LEVEL1,"INMG_JSON_MANAGER: UNKNOWN_MSG  ENVENT!!! \n");
                                                logprintf(DEBUG_LEVEL1,"==============================================================\n");
						break;

			default: break;
		}


	}
	else if(lc_event == TIMER_EVENT){
		if(lc_type == REG_MSG_TID){ 
			logprintf(DEBUG_LEVEL3,"==============================================================\n");
                        logprintf(DEBUG_LEVEL3,"INMG_JSON_MANAGER: TIME OUT - REGISTER MSG [TID: %d] ENVENT!!! \n",lc_type);
                        logprintf(DEBUG_LEVEL3,"==============================================================\n");
		}
		else{
			logprintf(DEBUG_LEVEL3,"==============================================================\n");
                        logprintf(DEBUG_LEVEL3,"INMG_JSON_MANAGER: TIME OUT - REQUEST MSG [TID: %d] ENVENT!!! \n",lc_type);
                        logprintf(DEBUG_LEVEL3,"==============================================================\n");
		}

	}

}

int INMG_MANAGER::HACheak()
{
	
	while(true){
	
		if(m_sockfd > 0){
			if (g_nHA_State != HA_Active){
				logprintf(DEBUG_LEVEL3,"INMG_JSON_MANAGER: HA_Active ---> HA_Standby\n");
                socketClose();
			}
		}

		usleep(600000);
	}
	

	return 0;
}
int INMG_MANAGER::ResetConnection()
{
	return 0;
}

int INMG_MANAGER::RecvFail(INMG_MSG* aVNMsg,int aType)
{	
	return 0;
}

int INMG_MANAGER::SendAlive()
{
	sleep(3);
	INMG_MSG* ln_new_msg;
	int ln_status,ln_time_v;

	ln_status = m_hb_flag;
	

	while(true){
		
		if (!m_bReady){
			logprintf(DEBUG_ERROR,"INMG_JSON_MANAGER:: Not Register Status...\n");
			sleep(2);
			continue;
		}
	
		if(m_hb_flag == 0){

			ln_new_msg = new INMG_MSG;
			ln_new_msg->nType = GW2_HEARTBEAT_MSG;
	
			m_QueueLock.lock();
			m_MsgQueue.push((long)ln_new_msg);
			m_QueueLock.unlock();


			sleep(m_nAliveTimer);

			if(m_hb_flag == 2){
				ln_time_v = 40;
				m_hb_chk_cnt = 0;
				m_hb_flag = 0;
			}
			else{
				ln_time_v = 1;
			}
		}
		else{
			if(m_hb_chk_cnt >= m_nAliveLimit){
				socketClose();				
				continue;
			}
			sleep(ln_time_v);
			m_hb_flag = 0;
		}

	
	}

	return 0;
}
void INMG_MANAGER::setAsTid(int an_as_type)
{
    m_nInitAsTid = (an_as_type * START_ASTID) + 1;
    m_nMaxAsTid  = (an_as_type+1) * START_ASTID;
  
    m_nAsTid = m_nInitAsTid;

    return;
}

UINT INMG_MANAGER::getInitAsTid()
{
	return m_nInitAsTid;
}
UINT INMG_MANAGER::getMaxAsTid()
{
        return m_nMaxAsTid;
}
UINT INMG_MANAGER::getAsTid()
{
        return m_nAsTid;
}


int INMG_MANAGER::SendMsg_Thread()
{
	sleep(5);

	while(1){

		logprintf(DEBUG_LEVEL3,"SRM >>> Xbus Recv Count: %d, INGW Send Count: %d\n",g_squeue_inmg_push_cnt,g_send_inmg_cnt);//080 ≈◊Ω∫∆Æ ≈Î∞Ë
		logprintf(DEBUG_LEVEL3,"INMG >>> Recv Count : %d, Queue Push Count: %d , Send Xbus Count: %d\n", g_rqueue_inmg_push_cnt,g_recv_inmg_cnt,g_xbus_inmg_send_cnt);//080 ≈◊Ω∫∆Æ ≈Î∞Ë
	
		sleep(10);
	}
	return 0;
}

int INMG_MANAGER::RegisterConnectAlarm(void)
{
    ALARM_MSG rgAlarm;

    //Send alarm - PlugInD disconnect
    memset(&rgAlarm, 0x00, sizeof(rgAlarm));
    rgAlarm.hdr.Len = sizeof(rgAlarm);
    rgAlarm.hdr.MsgID = MSG_ID_ALM;
    if (g_nSelfId == 0) // DGM-A Side
        rgAlarm.hdr.CmdNo = PLUGIND_DISCONNECT_ALARM_A;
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
    sprintf(rgAlarm.comment, "INMG connection : DOWN");
    logprintf(DEBUG_LEVEL2, "--------------- ALARM ON : DISCONNECTED \n");
    msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

    m_bAlarmFlag = true;

    FILE    *fp;
    char    szErrFile[128];
    sprintf(szErrFile, "/home/mcpas/cfg/ingw_lbs.err");
    fp = fopen(szErrFile, "w");
    if (fp!=NULL)
    {
        fprintf(fp, "ingw_lbs-disconnect");
        fclose(fp);
    }

    return(0);
}
int INMG_MANAGER::ReleaseConnectAlarm(void)
{
    ALARM_MSG rgAlarm;

    //Send alarm - PlugInD connected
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
    sprintf(rgAlarm.comment, "INMG connection : UP");
    msendsig(sizeof(rgAlarm), MGM, MSG_ID_ALM, (BYTE*)&rgAlarm);

    m_bAlarmFlag = false;

    logprintf(DEBUG_LEVEL2, "--------------- ALARM OFF : CONNECTED \n");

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

    return(0);
}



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
	INGW_FP_MANAGER lx_ingw_mgr;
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


