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

#include "libnet.h"
#include "libthread.h"
#include "DGM_main.h"
#include "cdgw_manager.h"

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5

#define DEBUG_INGW 1

//#ifdef SRP_MODE
extern char g_nHA_State;
////#endif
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


CDGW_MANAGER::CDGW_MANAGER()
{
	memset(m_CdgwIP,0x00,sizeof(m_CdgwIP));
    m_cdgwPort = 0;
    m_hb_timeout = 0;
    m_hb_limit = 0;
    m_req_timeout = 0;
    m_socket = DISCONNECT_STATUS;
    m_seq_cnt = 0;
    m_hb_sendtime = 0;
    m_hb_count = 0;
	memset(m_retrans_time_list,0x00,sizeof(CDGW_RETRANS_TIME)*MAX_EVENTTIME_LIST);
}
CDGW_MANAGER::~CDGW_MANAGER()
{

}
void*    cdgw_session_thread(void* arg)
{
	CDGW_MANAGER* lxp_manager = (CDGW_MANAGER*)arg;
	lxp_manager->Session_Thread();
	return 0;
}

void*    cdgw_server_thread(void* arg)
{
	CDGW_MANAGER* lxp_manager = (CDGW_MANAGER*)arg;
    lxp_manager->Server_Thread();
	return 0;
}

void*    cdgw_client_thread(void* arg)
{
    CDGW_MANAGER* lxp_manager = (CDGW_MANAGER*)arg;
    lxp_manager->Client_Thread();
    return 0;

}
void* 	server_work_thread(void* arg)
{
	CDGW_MANAGER* lxp_manager = (CDGW_MANAGER*)arg;
    lxp_manager->ServerWork_Thread();
    return 0;
}

void*    cdgw_timer_thread(void* arg)
{
    CDGW_MANAGER* lxp_manager = (CDGW_MANAGER*)arg;
    lxp_manager->Timer_Thread();
    return 0;
}

void*    cdgw_retrans_thread(void* arg)
{
	CDGW_MANAGER* lxp_manager = (CDGW_MANAGER*)arg;
    lxp_manager->Retrans_Thread();
    return 0;
}

void CDGW_MANAGER::InitSession(char* az_server_addr, int an_port, int an_hb_timeout, int an_hb_limit, int an_req_timeout)
{

	strncpy(m_CdgwIP,az_server_addr,ADDR_LEN-1);
	m_cdgwPort = an_port;
	m_hb_timeout = an_hb_timeout;
    m_hb_limit = an_hb_limit;
    m_req_timeout = an_req_timeout;

//	createDir(); 
//20220930 chul add
    if(m_recovery_flag == 1) {
        createDirV2();
    }

	pthread_create(&m_SessionThread, NULL, &cdgw_session_thread, (void*)this);
    pthread_detach(m_SessionThread);

	pthread_create(&m_ServerThread, NULL, &cdgw_server_thread, (void*)this);
    pthread_detach(m_ServerThread);

	pthread_create(&m_ServerWorkThread, NULL, &server_work_thread, (void*)this);
    pthread_detach(m_ServerWorkThread);

	pthread_create(&m_ClientThread, NULL, &cdgw_client_thread, (void*)this);
    pthread_detach(m_ClientThread);

	pthread_create(&m_TimerThread, NULL, &cdgw_timer_thread, (void*)this);
    pthread_detach(m_TimerThread);

	pthread_create(&m_RetransThread, NULL, &cdgw_retrans_thread, (void*)this);
    pthread_detach(m_RetransThread);

}

int CDGW_MANAGER::InitSchedulingList(int an_scheduler_flag,char an_type,int an_hour, int an_min)
{
	int i;
	CDGW_RETRANS_TIME* lxp_event_time;

    m_scheduler_flag = an_scheduler_flag;

	for( i = 0; i < MAX_EVENTTIME_LIST; i++){
    	lxp_event_time = &m_retrans_time_list[i];
        if(lxp_event_time->use == 0){
        	lxp_event_time->tm_hour = an_hour;
        	lxp_event_time->tm_min  = an_min;
			lxp_event_time->type = an_type;
			lxp_event_time->use = 1;
			break;
		}
	}
	if(i==MAX_EVENTTIME_LIST) return -1;
	return 0;
}
//20220930 chul add
int CDGW_MANAGER::InitRecoveryFlag(int an_recovery_flag)
{
    m_recovery_flag = an_recovery_flag;
    return 0;
}


/*Thread Function*/
int CDGW_MANAGER::Session_Thread()
{
	int ln_ret;
	int ln_fd;
    time_t ln_tdiff;
    struct timespec lx_tcurr;
	CDGW_HB_REQ lx_hb_msg;

	logprintf(DEBUG_INFO,"CDGW_MANAGER:: Session_Thread() start\n");
	while(true)
	{
		if(m_socket == DISCONNECT_STATUS){
			ln_ret = InitSocket();		
			if(ln_ret < 0){usleep(1000*1000); continue;}
		}
		else{
			clock_gettime(CLOCK_MONOTONIC, &lx_tcurr);
			if(m_hb_sendtime == 0){
				m_hb_sendtime = lx_tcurr.tv_sec;
				m_hb_count++;
				
				lx_hb_msg.type = REQ_HEARTBEAT;
    			lx_hb_msg.as_id = g_nASId;
    			lx_hb_msg.oms_id = g_nSelfId;
    			lx_hb_msg.body_len = 0;

				logprintf(DEBUG_INFO,"CDGW_MANAGER:: Heartbeat send(%d)\n",m_hb_count);	
				ln_ret = writeSocketFd(m_socket, (char*)&lx_hb_msg,sizeof(CDGW_HB_REQ));
				if(ln_ret < 0){
					logprintf(DEBUG_ERROR,"CDGW_MANAGER: Heartbeat send failed\n");
					SocketClose();
				}
			}
			else{
				ln_tdiff = lx_tcurr.tv_sec - m_hb_sendtime;
				if(ln_tdiff >= m_hb_timeout){
					m_hb_sendtime = lx_tcurr.tv_sec;
                	m_hb_count++;
					if(m_hb_count >= m_hb_limit){
						logprintf(DEBUG_ERROR,"CDGW_MANAGER: Heartbeat Max limit(%d)\n",m_hb_limit);
						SocketClose();
						continue;
					}
					lx_hb_msg.type = REQ_HEARTBEAT;
                	lx_hb_msg.as_id = g_nASId;
                	lx_hb_msg.oms_id = g_nSelfId;
                	lx_hb_msg.body_len = 0;

					logprintf(DEBUG_INFO,"CDGW_MANAGER:: Heartbeat send(%d)\n",m_hb_count);	
					ln_ret = writeSocketFd(m_socket, (char*)&lx_hb_msg,sizeof(CDGW_HB_REQ));
                	if(ln_ret < 0){
						logprintf(DEBUG_ERROR,"CDGW_MANAGER: Heartbeat send failed\n");
						SocketClose();
					}

				}

			}//else

		}//else
		usleep(1000*500);
	}//while	

	return 0;
}

int CDGW_MANAGER::Client_Thread()
{

	int ln_ret;	
	int ln_len;
	char* lz_seq;
    char lz_cmd[256];
    char lz_recovery_path[128];//chul 20220930 add
	FILE* lp_file;

	CDGW_SP_REQ* lxp_sp_req;

	logprintf(DEBUG_INFO,"CDGW_MANAGER:: Client_Thread() start\n");

	while(true){
		
		lxp_sp_req = (CDGW_SP_REQ*)popSQueue();
		if(!lxp_sp_req){usleep(1000*5); continue;}

		if(lxp_sp_req->header.seq[0] == 0x00){ 
			lz_seq = getSequenceKey();
				
			strcpy(lxp_sp_req->header.seq,lz_seq);;
			ln_len = sizeof(CDGW_COMM_H)+lxp_sp_req->header.body_len;

			lp_file = createSPHistoryFile(lz_seq);
			if(lp_file){
				fwrite(lxp_sp_req,1,ln_len,lp_file);
				fflush(lp_file);
				fclose(lp_file);
				logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: SPHistory file create success(%s.sph)\n",lz_seq);
			}
		}
        else{
        //    lz_seq = getSequenceKey(&lxp_sp_req->header.seq[0]);
            lz_seq = getSequenceKey();
            ln_len = sizeof(CDGW_COMM_H)+lxp_sp_req->header.body_len;

            lp_file = createSPHistoryFile(lz_seq);
            if(!lp_file){
               logprintf(DEBUG_ERROR,"CDGW_MANAGER: seq update('%s'->'%s') failed!!!\n",(char*)&lxp_sp_req->header.seq[0],lz_seq);
               free(lz_seq);
               continue; 
            }
            setRecoveryPath(lz_recovery_path);//chul 20220930 add 
            sprintf(lz_cmd,"%s/%s.sph",lz_recovery_path,(char*)&lxp_sp_req->header.seq[0]);
            remove(lz_cmd);  

            logprintf(DEBUG_INFO,"CDGW_MANAGER: seq update('%s'->'%s') \n",(char*)&lxp_sp_req->header.seq[0],lz_seq);
            strcpy((char*)&lxp_sp_req->header.seq[0],lz_seq);
            fwrite(lxp_sp_req,1,ln_len,lp_file);
            fflush(lp_file);
            fclose(lp_file); 
            logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: SPHistory file create success(%s.sph)\n",lz_seq);
        }

        if(m_socket != DISCONNECT_STATUS){
		    logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: SPHistory request send(seq:%s, len:%d)\n",lz_seq,ln_len);
		    ln_ret = writeSocketFd(m_socket, (char*)lxp_sp_req,ln_len);
		    if(ln_ret < 0){
			    logprintf(DEBUG_ERROR,"CDGW_MANAGER: Request send failed\n");
			    SocketClose();
		    }
        }
        else{ logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: SPHistory request send failed!!!(disconnect status)\n");}
		addMsgMap(lz_seq,lxp_sp_req);
	}

	return 0;
}

int CDGW_MANAGER::Server_Thread()
{
	fd_set la_fds, la_rfds,la_wfds, la_efds;
    struct timeval timeout;
    struct timeval* pttimeout = &timeout;

    int ln_max_fd, ln_fd;
    int ln_fdset_cnt;
    int i,j;
    int ln_sock_ret, ln_sel_ret;
    int ln_timeout = 10 * 1000;

	char* lz_temp;	
	char lz_r_buffer[MAX_RECV_BUF_SIZE];

	logprintf(DEBUG_INFO,"CDGW_MANAGER:: Server_Thread() start\n");

	while(true){
		ln_max_fd = ln_fd = ln_fdset_cnt = 0;
        FD_ZERO( &la_fds );
	
		if(m_socket == DISCONNECT_STATUS){ usleep(100 * 1000); continue; }

		FD_SET(m_socket, &la_fds );
        ln_max_fd = m_socket;

		timeout.tv_sec = ln_timeout / 1000;
        timeout.tv_usec = (ln_timeout % 1000) * 1000;

        la_rfds = la_wfds = la_efds = la_fds;
        ln_sel_ret = select( ln_max_fd + 1, &la_rfds, NULL, &la_efds, pttimeout );
        if(ln_sel_ret < 0){ sleep(1); continue;}
        else if( ln_sel_ret == 0){ continue; }

		for( i = 1; i <= ln_max_fd; i++){
            if(FD_ISSET(i,&la_rfds)){
                memset(lz_r_buffer,0x00,MAX_RECV_BUF_SIZE);
			
				ln_sock_ret = readSocketFd(i, lz_r_buffer,sizeof(CDGW_COMM_H));
                if(ln_sock_ret <= 0){
                    logprintf(DEBUG_ERROR, "CDGW_MANAGER:: Fail to read data!!!\n");
                    SocketClose();
                }
				else{
					lz_temp = (char*)malloc(ln_sock_ret+1);
					if(!lz_temp){ logprintf(DEBUG_ERROR, "CDGW_MANAGER: memory malloc faiiled"); continue;}
                    
                    memcpy(lz_temp,lz_r_buffer,ln_sock_ret);
					pushRQueue((long)lz_temp);
				}
			}
			else if( FD_ISSET( i, &la_efds) ) {
                logprintf(DEBUG_ERROR, "CDGW_MANAGER:: Read Data Exception[fd:%d]\n",i);
                SocketClose();
            }		
		}
	
	}	

	return 0;
}

int CDGW_MANAGER::ServerWork_Thread()
{
	int ln_ret;
    int ln_len;
    char* lz_seq;
    CDGW_COMM_H*  lxp_header;
	CDGW_SP_REQ*  lxp_sp_req;
    CDGW_SP_RESP* lxp_sp_resp;

    logprintf(DEBUG_INFO,"CDGW_MANAGER:: ServerWork_Thread() start\n");

    while(true){

        lxp_sp_resp = (CDGW_SP_RESP*)popRQueue();
        lxp_header = (CDGW_COMM_H*)lxp_sp_resp;
        if(!lxp_sp_resp){usleep(1000*5); continue;}
        logprintf(DEBUG_LEVEL3,"CDGW_MANAGER:: Response message type(0x%x)\n",lxp_header->type);

		if(lxp_header->type == RESP_HEARTBEAT){
			m_hb_count = 0;	
            free(lxp_header);
			continue;
		}

		lxp_sp_req = findMsgMap(lxp_sp_resp->header.seq);
		if(!lxp_sp_req){
			logprintf(DEBUG_ERROR,"CDGW_MANAGER: not exist seq(%s) \n",lxp_sp_resp->header.seq);
			free(lxp_sp_resp); 
			continue;
		}
		deleteSPHistoryFile(lxp_sp_resp->header.seq);
		logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: CDGW_SP_REQ Msg delete(seq:%s) \n",lxp_sp_resp->header.seq);
		free(lxp_sp_resp);
		free(lxp_sp_req);
    }	

	return 0;
}

int CDGW_MANAGER::Timer_Thread()
{
	time_t ln_diff_time;

	bool  lb_timeout = false;
	char* lz_seq;
	char lz_curr_time[DATE_LEN];
	char lz_req_time[DATE_LEN];

	CDGW_SP_REQ* lxp_tmep;
    std::map<char*,CDGW_SP_REQ*>::iterator it;

	logprintf(DEBUG_INFO,"CDGW_MANAGER:: Timer_Thread() start\n");
	while(true){
		if(m_MsgMap.size() == 0){ usleep(1000*100); continue;}
		memset(lz_req_time,0x00,DATE_LEN);
		getCurrentTime(lz_curr_time);	
		m_MapMutex.lock();
		for(it = m_MsgMap.begin() ;it != m_MsgMap.end(); ++it){
			lz_seq = it->first;
			lxp_tmep = it->second;
			strncpy(lz_req_time,lz_seq,DATE_LEN-1);
			ln_diff_time = getDiffTime(lz_curr_time,lz_req_time);
			if(ln_diff_time >= m_req_timeout){
                lb_timeout = true; 
                m_MsgMap.erase(it);
                break;
            }
		}

		if(lb_timeout){
			logprintf(DEBUG_ERROR,"CDGW_MANAGER: Request SPHistory Timeout!!!(seq: %s) \n",lz_seq);			
            if(m_recovery_flag == 1) { //20220930 chul add 
                logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: Recovery State(ON)\n");
			    moveSPHistoryFile(lz_seq);	
            } else{
                deleteSPHistoryFile(lz_seq);
                logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: Recovery State(OFF)\n");
            }    
            free(lz_seq);
            free(lxp_tmep);
		}
		lb_timeout = false;

		m_MapMutex.unlock();
		usleep(1000*1000);
	}

	return 0;
}
/*
dgm.cfg SCHEDULER_FLAG=1 인 경우 재전송 기능 동작
1, /recovery/path/20221103(오늘날짜) 디렉토리에 파일을 재전송 후 삭제함
2, dgm.cfg에EVENT_TIME_0=10033값에 따라 00시 33분에 동작함 
   이 경우 오늘날짜 디렉토리를 재전송/삭제하기 때문에 00:00~00:33 데이터만 처리됨
3, 어제날짜로 처리하도록 날짜값 세팅수정 필요(setRecoveryPath 수정)
*/
int CDGW_MANAGER::Retrans_Thread()
{
	int i;
	int ln_total_len;
    time_t ln_diff_time;

    bool  lb_timeout = false;
    char* lz_seq;
    char lz_curr_time[DATE_LEN];
    char lz_req_time[DATE_LEN];
    char lz_recovery_path[128];
    char lz_cmd[256];
    char* lz_buffer;


	DIR* lxp_dp;
	struct dirent *lxp_dir_entry;


	CDGW_RETRANS_TIME* lxp_event_time;
    CDGW_COMM_H* lxp_header;
    CDGW_SP_REQ* lxp_tmep;
    std::map<char*,CDGW_SP_REQ*>::iterator it;


//	sprintf(lz_recovery_path,"%s/recovery",SP_FILE_PATH);  

	logprintf(DEBUG_INFO,"CDGW_MANAGER:: Retrans_Thread() start\n");

    while(true){

        if(m_scheduler_flag != SCHEDULER_ON){
            logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: Scheduler State(OFF)\n");
            usleep(60*1000*1000);
            continue; 
        }
        if(m_socket == DISCONNECT_STATUS){ usleep(1000*1000); continue;}
        	
		for( i = 0; i < MAX_EVENTTIME_LIST; i++){
			lxp_event_time = &m_retrans_time_list[i];
			if(lxp_event_time->use == 0) continue;
            if(!getRetransEvent(lxp_event_time->type,lxp_event_time->tm_hour, lxp_event_time->tm_min)) continue;
            setRecoveryPath(lz_recovery_path);//chul 20220930 add  

			logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: Retransmission scheduling time(%02d:%02d)\n",lxp_event_time->tm_hour, lxp_event_time->tm_min);		
			if((lxp_dp = opendir(lz_recovery_path)) == NULL) continue;
			
			while(true){
				if((lxp_dir_entry = readdir(lxp_dp)) == NULL){ closedir(lxp_dp); break;}
                if(lxp_dir_entry->d_name[0] == '.') continue;

				ln_total_len = readSPHistoryFile(&lz_buffer,lz_recovery_path, lxp_dir_entry->d_name);	
				if(ln_total_len < 0){
					logprintf(DEBUG_ERROR,"CDGW_MANAGER: file(%s) read fail!!!\n",lxp_dir_entry->d_name);
					continue;		
				}
                lxp_header = (CDGW_COMM_H*)lz_buffer;
                if(checkSeqkey(lxp_dir_entry->d_name,lxp_header->seq, (SEQ_LEN-1)) != 0){
				    logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: Invalid sequence key\n"); 
                    strncpy(lxp_header->seq,lxp_dir_entry->d_name,(SEQ_LEN-1));
                    lxp_header->seq[SEQ_LEN-1] = '\0';
                    deleteSPHistoryFile(lxp_header->seq,1); //chul 20220930 add
                }
				logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: Retransmission file = %s(seq:%s)\n",lxp_dir_entry->d_name,lxp_header->seq); 
				pushSQueue((long)lz_buffer);
			}
		}
        usleep(1000*1000);
    }

    return 0;
}


/*Session Function*/

int CDGW_MANAGER::InitSocket()
{
	int ln_fd = 0;
	int ln_ret = 0;

	ln_fd = TCP_MakeClientEx(m_CdgwIP,m_cdgwPort,5);
	if(ln_fd < 0){
		logprintf(DEBUG_ERROR,"CDGW_MANAGER: TCP connect failed(IP: %s, Port: %d)\n",m_CdgwIP,m_cdgwPort);  
		return ln_fd;
	}
	
	ln_ret = InitLoginAuth(ln_fd);
	if(ln_ret < 0){
		logprintf(DEBUG_ERROR,"CDGW_MANAGER: Login failed(IP: %s, Port: %d)\n",m_CdgwIP,m_cdgwPort); 	
        close(ln_fd);
		return -1;
	}
	
	logprintf(DEBUG_INFO, "CDGW_MANAGER: Login success(IP: %s, Port: %d)\n",m_CdgwIP,m_cdgwPort);
		
	return 1;
}
void CDGW_MANAGER::SocketClose()
{
	int ln_fd;

	ln_fd = m_socket;
	m_socket = 0;
    m_hb_sendtime = 0;
    m_hb_count = 0;
	close(ln_fd);
	logprintf(DEBUG_ERROR,"CDGW_MANAGER: Session disconnect(IP: %s, Port: %d)\n",m_CdgwIP,m_cdgwPort);

}

int CDGW_MANAGER::InitLoginAuth(int az_fd)
{
	int ln_ret;
	char lz_r_buffer[MAX_RECV_BUF_SIZE];

	CDGW_LOGIN_REQ lx_login;
	CDGW_LOGIN_RESP* lxp_resp_login;
    
	memset(lz_r_buffer,0x00,MAX_RECV_BUF_SIZE);
	memset(&lx_login,0x00,sizeof(CDGW_LOGIN_REQ));

	lx_login.type = REQ_LOGIN;
    lx_login.as_id = g_nASId;
    lx_login.oms_id = g_nSelfId;
    lx_login.body_len = 0;

	ln_ret = writeSocketFd(az_fd,(char*)&lx_login,sizeof(CDGW_LOGIN_REQ));
	if(ln_ret < 0) return -1;	
	
	ln_ret = readSocketFd(az_fd, lz_r_buffer,sizeof(CDGW_LOGIN_REQ));
	if(ln_ret <= 0) return -2;

	lxp_resp_login = (CDGW_LOGIN_RESP*)lz_r_buffer;

	if(lxp_resp_login->result != 200) return -1;
	m_socket = az_fd;
	return 1;

}

int CDGW_MANAGER::writeSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec)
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

int CDGW_MANAGER::writeSocketFd(int an_fd, char *az_write_buf,int an_len)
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

int CDGW_MANAGER::readSockFdWaitForEvent(int an_sock,int an_timeout_sec,int an_timeout_usec)
{
    int             ln_ret;
    fd_set          lx_read_set;
    fd_set          lx_except_set;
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

//2020.10.27 MIN 
int CDGW_MANAGER::readDataSize(int an_fd, char *az_read_buf,int an_read_size)
{
    int ret;
    int ln_read_len=0;
    int ln_sum_read=0;
    int ln_payload_len=0;

    ln_payload_len = an_read_size;

    logprintf(DEBUG_LEVEL1, "CDGW_MANAGER: Read Data Info(fd:%d, read size = %d)\n",an_fd,an_read_size);
    if(ln_payload_len <= 0){
        logprintf(DEBUG_LEVEL1, "CDGW_MANAGER: [SKIP] Read Step(fd:%d, read size = %d)\n",an_fd,an_read_size);
        return 0;
    }

    while(ln_payload_len>0){
        ret = readSockFdWaitForEvent(an_fd, 2,0);
        if (ret <= 0) {
            logprintf(DEBUG_ERROR, "CDGW_MANAGER: Read wait Timeout!!!(error: %d)\n",ret);
            return(-1);
        }
        ln_read_len = read(an_fd,az_read_buf,ln_payload_len);
        if(ln_read_len<=0){
            logprintf(DEBUG_ERROR, "CDGW_MANAGER: Read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
            return (-2);
        }
        ln_sum_read += ln_read_len;
        ln_payload_len -= ln_read_len;
        az_read_buf += ln_read_len;
        logprintf(DEBUG_LEVEL1, "CDGW_MANAGER: Data read (fd:%d, read len = %d)\n",an_fd,ln_read_len);

    }
    logprintf(DEBUG_LEVEL1, "CDGW_MANAGER: Data read success(fd:%d, read len = %d)\n",an_fd,ln_sum_read);
    return ln_sum_read;
}

int CDGW_MANAGER::readSocketFd(int an_fd, char *az_read_buf,int an_header_size)
{
    int ret;
    int ln_read_len=0;
    int ln_sum_read=0;
    int ln_packet_h_len;
    int ln_payload_len=0;

    CDGW_COMM_H* lxp_header;
    char *lcp_read_buf;


    ln_packet_h_len=an_header_size;
    lcp_read_buf = az_read_buf;
    lxp_header = (CDGW_COMM_H*)az_read_buf;

    ret = readSockFdWaitForEvent(an_fd, 2,0);
    if (ret <= 0) {
        logprintf(DEBUG_ERROR, "CDGW_MANAGER: Header Data read Timeout!!!(error: %d)\n",ret);
        return 0;
    }

    ln_read_len = readDataSize(an_fd,lcp_read_buf,ln_packet_h_len);
    if(ln_read_len<0) {
        logprintf(DEBUG_ERROR, "CDGW_MANAGER: Header Data read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
        return -1;//error...read
    }

    logprintf(DEBUG_LEVEL1, "CDGW_MANAGER: Header Data read success(fd:%d, body len = %d)\n",an_fd,lxp_header->body_len);
    ln_payload_len = lxp_header->body_len;
    if(ln_payload_len >= (MAX_RECV_BUF_SIZE - ln_packet_h_len)){ //NEW FUNCION
        logprintf(DEBUG_ERROR, "CDGW_MANAGER: MAX_RECV_BUF_SIZE(%d) Length Exceeded\n",MAX_RECV_BUF_SIZE);
        return -1;
    }

    ln_sum_read +=ln_read_len;
    lcp_read_buf = az_read_buf+ln_read_len;
    ln_read_len = 0;

    ln_read_len = readDataSize(an_fd,lcp_read_buf,ln_payload_len);
    if(ln_read_len<0){
        logprintf(DEBUG_ERROR, "CDGW_MANAGER: Body Data read failed!!!(fd:%d, ret=%d)\n",an_fd,ln_read_len);
        return (-1);
    }

    ln_sum_read += ln_read_len;

    logprintf(DEBUG_LEVEL1, "CDGW_MANAGER: Data read success(fd:%d, len = %d)\n",an_fd,ln_sum_read);
    return ln_sum_read;

}

char* CDGW_MANAGER::getSequenceKey()
{
	char* lz_seq;

	time_t ln_time;
    struct tm _tm;

	lz_seq = (char *)malloc(SEQ_LEN);
	if(!lz_seq) return NULL;

	time(&ln_time);
    localtime_r(&ln_time, &_tm);

	m_seq_cnt++;

	if(m_seq_cnt > MAX_SEQ_COUNT) m_seq_cnt = 0;
	
	sprintf(lz_seq, SEQ_KEY_FORMAT, _tm.tm_year+1900, _tm.tm_mon+1, _tm.tm_mday, _tm.tm_hour,_tm.tm_min, _tm.tm_sec,g_nASId,g_nSelfId,m_seq_cnt);
	logprintf(DEBUG_LEVEL1,"CDGW_MANAGER:: getSequenceKey =  (%s)\n",lz_seq);
	return lz_seq;	
	
}
char* CDGW_MANAGER::getSequenceKey(char* az_seq)
{
	char* lz_seq;

	time_t ln_time;
    struct tm _tm;

	lz_seq = (char *)malloc(SEQ_LEN);
	if(!lz_seq) return NULL;


	strcpy(lz_seq,az_seq);	

	logprintf(DEBUG_LEVEL1,"CDGW_MANAGER:: getSequenceKey =  (%s)\n",lz_seq);
	return lz_seq;	
	
}


void CDGW_MANAGER::getCurrentTime(char* az_time)
{
	time_t ln_time;
    struct tm _tm;

	time(&ln_time);
    localtime_r(&ln_time, &_tm);
	
	sprintf(az_time,TIME_FORMAT, _tm.tm_year+1900, _tm.tm_mon+1, _tm.tm_mday, _tm.tm_hour,_tm.tm_min, _tm.tm_sec);
	
}

time_t CDGW_MANAGER::convStringToTime(char *aDateTime)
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

time_t CDGW_MANAGER::getDiffTime(char *aDateStart, char *aDateEnd)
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

int CDGW_MANAGER::checkSeqkey(char* az_str1,char* az_str2, int an_len)
{
    int ln_ret = -1;

    if(strncmp(az_str1,az_str2,an_len)==0){
        ln_ret = 0;
    }

    return ln_ret;
}

bool CDGW_MANAGER::getRetransEvent(int an_type,int an_hour, int an_min)
{ 
	static int ln_tm_hour, ln_tm_min; 
	bool lb_event = false;
    time_t ln_time;
    struct tm _tm;

    time(&ln_time);
    localtime_r(&ln_time, &_tm);

	if(an_type == HHMM_TYPE){
		if(ln_tm_hour == an_hour && ln_tm_min == an_min) return lb_event;
	//	else{ln_tm_hour = -1; ln_tm_min = -1;}

		if(_tm.tm_hour == an_hour && _tm.tm_min == an_min){ 
			ln_tm_hour = an_hour;
			ln_tm_min  = an_min;
			lb_event = true;
		}
	}
	else{
		if(ln_tm_min == an_min) return lb_event;
//		else{ln_tm_min = -1;}

		if(_tm.tm_min == an_min){
			ln_tm_min  = an_min;
			lb_event = true;
		}
	}

    logprintf(DEBUG_LEVEL1,"CDGW_MANAGER:: hour(%d:%d), min(%d:%d) -> active(%s)\n",ln_tm_hour,an_hour,ln_tm_min,an_min,lb_event?"true":"false");	
	return lb_event;

}


int CDGW_MANAGER::SendMessage(char* az_hdr, char* az_svc,char* az_data)
{
    CDGW_COMM_H* lxp_header;
    CDGW_SP_REQ* lz_data;

    SAM_HEAD *lxp_hdr = (SAM_HEAD*)az_hdr;
    lz_data = (CDGW_SP_REQ *)malloc(sizeof(CDGW_COMM_H)+(sizeof(int)*2)+strlen(az_data)+1);
    if(!lz_data){ logprintf(DEBUG_ERROR, "CDGW_MANAGER: memory malloc faiiled"); return -1;}

    lxp_header = &lz_data->header;
    memset(lxp_header,0x00,sizeof(CDGW_COMM_H)); //min 19.03.21 add
    lxp_header->type=REQ_SAMPLING_HISTORY;
    lxp_header->as_id = g_nASId;
    lxp_header->oms_id = g_nSelfId;
    strcpy(lxp_header->svc,az_svc);
    lxp_header->body_len = strlen(az_data)+(sizeof(int)*2);
    lz_data->board = lxp_hdr->board;
    lz_data->channel = lxp_hdr->channel;
    strcpy(lz_data->sampling_history,az_data);

    pushSQueue((long)lz_data);

    return 0;

}

int CDGW_MANAGER::SendMessage(char* az_hdr, char* az_svc, char* az_data, int nRecNum, int nRecCol, char* az_recdata)
{
    CDGW_COMM_H* lxp_header;
    CDGW_SP_REQ4RD* lz_data;
    
    int i = 0;
    char *ret_ptr;
    char *next_ptr;
    
    SAM_HEAD *lxp_hdr = (SAM_HEAD*)az_hdr;
    lz_data = (CDGW_SP_REQ4RD *)malloc(sizeof(CDGW_COMM_H)+(sizeof(int)*2)+sizeof(REC_INFO)+strlen(az_data)+1);
    if(!lz_data){ logprintf(DEBUG_ERROR, "CDGW_MANAGER: memory malloc faiiled"); return -1;}

    lxp_header = &lz_data->header;
    memset(lxp_header,0x00,sizeof(CDGW_COMM_H));

    lxp_header->type=REQ_RECODING_HISTORY;
    lxp_header->as_id = g_nASId;
    lxp_header->oms_id = g_nSelfId;
    strcpy(lxp_header->svc,az_svc);
    lxp_header->body_len = strlen(az_data)+(sizeof(int)*2)+sizeof(REC_INFO);
    lz_data->board = lxp_hdr->board;
    lz_data->channel = lxp_hdr->channel;
    lz_data->Recinfo.nRecCol = nRecCol;
    lz_data->Recinfo.nRecNum = nRecNum;
    /* ====== Set Rec_Info ======== */ 
    if(nRecNum == 1)
    {
        /* ====== 전수 레코딩 ======== */
        strcpy(lz_data->Recinfo.REC_DATA[0], az_recdata);
    }
    else
    {
        /* ====== 부분 레코딩 ======== */
        ret_ptr = strtok_r(az_recdata, DELIM_REC, &next_ptr);

        while(ret_ptr)
        {
            strncpy(lz_data->Recinfo.REC_DATA[i], ret_ptr, MAX_REC_LEN-1);
            logprintf(DEBUG_LEVEL1, "GET RECODE DATA[%d] = %s\n",i, lz_data->Recinfo.REC_DATA[i]); 
            i++;
            ret_ptr = strtok_r(NULL, DELIM_REC, &next_ptr);
        }

    }
    /* ====== Set Sampling  ======== */
    strcpy(lz_data->sampling_history,az_data);
    
    pushSQueue((long)lz_data);

    return 0;
                                                                          
}


/*Queue Function*/
void CDGW_MANAGER::pushQueue(long an_msg,int an_type)
{
	if(an_type == SQ_TYPE){
		m_QueueLock.lock();
		m_MsgQueue.push(an_msg);
		m_QueueLock.unlock();
	}else{
		m_RQueueLock.lock();
        m_MsgRQueue.push(an_msg);
        m_RQueueLock.unlock();
	}
}

char* CDGW_MANAGER::popQueue(int an_type)
{
	bool lb_empty;
	char* lp_temp;
	
	if(an_type == SQ_TYPE){
		m_QueueLock.lock();
		lb_empty = m_MsgQueue.empty();
		m_QueueLock.unlock();

		if(lb_empty) return (char*)NULL;

		m_QueueLock.lock();
		lp_temp = (char*)m_MsgQueue.front();
		m_MsgQueue.pop();    
		m_QueueLock.unlock();
	}else{
		m_RQueueLock.lock();
        lb_empty = m_MsgRQueue.empty();
        m_RQueueLock.unlock();

        if(lb_empty) return (char*)NULL;

        m_RQueueLock.lock();
        lp_temp = (char*)m_MsgRQueue.front();
        m_MsgRQueue.pop(); 
        m_RQueueLock.unlock();
	}

	return lp_temp;

}

/*Map Function*/

int CDGW_MANAGER::addMsgMap(char* az_seq,CDGW_SP_REQ* axp_sp_req)
{

    std::pair<std::map<char*,CDGW_SP_REQ*>::iterator,bool> ln_ret;
    m_MapMutex.lock();
    ln_ret = m_MsgMap.insert(std::pair<char*,CDGW_SP_REQ*>(az_seq,axp_sp_req) );
    if(ln_ret.second == false){
        m_MapMutex.unlock();
        return -1;
    }
    m_MapMutex.unlock();
    return 0;
}

CDGW_SP_REQ* CDGW_MANAGER::findMsgMap(char* az_seq)
{
	char*		 lz_seq;
	CDGW_SP_REQ* lxp_tmep;
	std::map<char*,CDGW_SP_REQ*>::iterator it;

	 m_MapMutex.lock();

     for(it = m_MsgMap.begin() ;it != m_MsgMap.end(); ++it){
         lz_seq = it->first;
         if(!strcmp(lz_seq,az_seq)){
             lxp_tmep = it->second;
             m_MsgMap.erase(it);
             m_MapMutex.unlock();
             free(lz_seq);
             return lxp_tmep;
         }

     }
     m_MapMutex.unlock();
     return NULL;
}

/*File Function*/

FILE* CDGW_MANAGER::createSPHistoryFile(char* az_seq)
{
	FILE* lp_file;
	char lz_path[128];
	char lz_file[128];
	
	sprintf(lz_file,SP_FILE_FORMAT,az_seq);
	strcpy(lz_path,SP_FILE_PATH);
	strcat(lz_path,"/");
	strcat(lz_path,lz_file);

	lp_file = fopen(lz_path,"a+b");
	if(!lp_file){ return NULL;}

	return lp_file;		
}
// chul 20220930 an_mode add
void CDGW_MANAGER::deleteSPHistoryFile(char* az_seq, int an_mode)
{
    char lz_path[128];
    char lz_file[128];

    sprintf(lz_file,SP_FILE_FORMAT,az_seq);
    if(an_mode == 0){
        strcpy(lz_path,SP_FILE_PATH);
        strcat(lz_path,"/");
        strcat(lz_path,lz_file);
    }
    else{
        setRecoveryPath(lz_path);
        strcat(lz_path,"/");
        strcat(lz_path,lz_file);    
    }
    remove(lz_path);
    logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: file delete(%s) \n",lz_path);
}

void CDGW_MANAGER::moveSPHistoryFile(char* az_seq)
{
	char lz_recovery_path[128];
    char lz_file[128];
	char lz_cmd[256];
    char lz_date[12];//20220930 chul add
    
    strncpy(lz_date,az_seq,8);
    lz_date[8]='\0';

    sprintf(lz_file,SP_FILE_FORMAT,az_seq);	
    sprintf(lz_cmd,"mv %s/%s %s/recovery/%s/%s",SP_FILE_PATH,lz_file,SP_FILE_PATH,lz_date,lz_file);
    //sprintf(lz_cmd,"mv %s/%s %s/recovery/%s",SP_FILE_PATH,lz_file,SP_FILE_PATH,lz_file); 
    system(lz_cmd);

    logprintf(DEBUG_LEVEL1,"CDGW_MANAGER: file path change(%s) \n",lz_cmd);
}

int CDGW_MANAGER::readSPHistoryFile(char** az_buffer,char* az_dir, char* az_file)
{

	FILE* lp_file;
	int ln_ret;
	int ln_len;
	char lz_full_path[128];
	struct stat lx_stat;


    logprintf(DEBUG_LEVEL3, "CDGW_MANAGER: readSPHistoryFile dir(%s), file(%s)\n",az_dir,az_file);	
	sprintf(lz_full_path,"%s/%s",az_dir,az_file);

	lp_file = fopen(lz_full_path,"rb");
	if(lp_file == NULL){
		logprintf(DEBUG_ERROR, "CDGW_MANAGER: SPHistory file open fail!!!\n");
		return -1;
	}

	ln_ret = stat(lz_full_path,&lx_stat);
	if(ln_ret == -1){
		fclose(lp_file);
		logprintf(DEBUG_ERROR, "CDGW_MANAGER: SPHistory file stat fail!!!\n");
		return -2;
	}

	ln_len = lx_stat.st_size;
	(*az_buffer) = (char*)malloc(ln_len+1);
    memset((*az_buffer),0x00,ln_len+1); 
	fread((*az_buffer),1,ln_len,lp_file);

	fclose(lp_file);

	return ln_len;

}

void CDGW_MANAGER::createDir()
{
	int  ln_ret;
	char lz_path[128];

	strcpy(lz_path,SP_FILE_PATH);
	
	ln_ret =  access(lz_path,F_OK);
	if(ln_ret != 0){
		mkdir(lz_path, 0777);
	}
	
	strcat(lz_path,"/recovery");
	ln_ret =  access(lz_path,F_OK);
    if(ln_ret != 0){
        mkdir(lz_path, 0777);
    }
}
// 20220930 chull add
void CDGW_MANAGER::createDirV2(int day)
{
    int  ln_ret;
    char lz_path[128];
    char lz_date[12];

    long clock;
    struct tm* mydate;

    time(&clock);
    mydate = localtime(&clock);

    sprintf(lz_date, "/%4d%02d%02d", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday+day);

    strcpy(lz_path,SP_FILE_PATH);

    ln_ret =  access(lz_path,F_OK);
    if(ln_ret != 0){
        mkdir(lz_path, 0777);
    }

    strcat(lz_path,"/recovery");
    ln_ret =  access(lz_path,F_OK);
    if(ln_ret != 0){
        mkdir(lz_path, 0777);
    }

    strcat(lz_path,lz_date);
    ln_ret =  access(lz_path,F_OK);
    if(ln_ret != 0){
        mkdir(lz_path, 0777);
    }

}

void CDGW_MANAGER::setRecoveryPath(char *path)
{
    int  ln_ret;
    char lz_path[128];
    char lz_date[12];

    time_t clock;
    struct tm mydate;


    time(&clock);
    localtime(&clock);
    localtime_r(&clock, &mydate);

    sprintf(lz_date, "/%4d%02d%02d", mydate.tm_year+1900, mydate.tm_mon+1, mydate.tm_mday);

    sprintf(path,"%s/recovery/%s",SP_FILE_PATH,lz_date);

    return;
}


