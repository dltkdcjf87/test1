#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#include <sys/socket.h>
#include <sys/types.h>

#include <netinet/in.h>
#include <arpa/inet.h>

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "ingw_msg_manager.h"

#define MAXLINE 1024
#define PORTNUM 5004
#define SOCK_SETSIZE 1021

#define VDSCMD4BODY "{ \"Tid\" : %lld, \"Seq\" : %d, \"Result\" : %d, \"Svc\" : %d, \"Msg\" : { \"Cmd\" : 4, \"Seq\" : \"1111111\",\"Calling\" : \"%s\", \"Result\" : \"%s\"} }"
#define VDSCMD5BODY "{ \"Tid\" : %lld, \"Seq\" : %d, \"Result\" : %d, \"Svc\" : %d, \"Msg\" : { \"Cmd\" : 5,\"Seq\" : \"1111111\", \"Calling\" : \"%s\", \"RoutingNumber\" : \"%s\", \"Result\" : \"%s\",\"SubNumber\" : \"%s\" } }"

int aaa=9000001;
int read_count=0;

int sts_count=0;
int g_keep_count=0;
int g_end_count=0;

void makeSendTime()
{
        time_t clock;
        struct tm* lxp_local_time;

        time(&clock);
        lxp_local_time = localtime(&clock);

        printf("%4d-%02d-%02d %02d:%02d:%02d", lxp_local_time->tm_year+1900, lxp_local_time->tm_mon+1, lxp_local_time->tm_mday,
                        lxp_local_time->tm_hour, lxp_local_time->tm_min, lxp_local_time->tm_sec);
}

int main(int argc, char **argv)
{

	INGW_MSG_MANAGER lx_ingw_mgr;
	INGW_HEADER lx_ingw_header;

	int listen_fd, client_fd;
	socklen_t addrlen;
	int fd_num;
	int maxfd = 0;
	int sockfd;
	int readn;
	int i= 0;
	int ln_arsgw_type;
	int ln_option;

	int ln_lbs_block = 0; //0:정상, 1:블럭
	int ln_lbs_cnt = 0;
	int ln_res_lbs_cnt = 0;
	char buf[MAXLINE];
	char send_buf[MAXLINE];

	//	int sts_count=0;

	int ln_res_lbs_body_s;
	char lz_res_lbs[4][CMD_SIZE];
	char lz_area_code[CMD_SIZE];
	char lz_lbs_header_v[1024],lz_lbs_body_v[1024];
	char lz_lbs_body_size[17];
	char lz_res_lbs_body_buf[1024];	
	char lz_ingw_svc[17];
	int pb_flag = 0;

	fd_set readfds, allfds;

	struct sockaddr_in server_addr, client_addr;

	if((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
	{
		perror("socket error");
		return 1;
	}   
	memset((void *)&server_addr, 0x00, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	server_addr.sin_port = htons(PORTNUM);

	ln_option = 1;
	setsockopt(listen_fd,SOL_SOCKET,SO_REUSEADDR,&ln_option,sizeof(ln_option));

	if(bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
	{
		perror("bind error");
		return 1;
	}   
	if(listen(listen_fd, 5) == -1)
	{
		perror("listen error");
		return 1;
	}   

	FD_ZERO(&readfds);
	FD_SET(listen_fd, &readfds);

	maxfd = listen_fd;


	setDelimJsonDf();

	while(1)
	{
		struct timeval  lx_time;


		lx_time.tv_sec  = 5;
		lx_time.tv_usec = 0;
		allfds = readfds;
		//	printf("Select Wait %d\n", maxfd);
		fd_num = select(maxfd + 1 , &allfds, (fd_set *)0,
				(fd_set *)0, &lx_time);
		if(fd_num==0){
			continue;	

		}

		if (FD_ISSET(listen_fd, &allfds))
		{
			addrlen = sizeof(client_addr);
			client_fd = accept(listen_fd,
					(struct sockaddr *)&client_addr, &addrlen);

			FD_SET(client_fd,&readfds);

			if (client_fd > maxfd)
				maxfd = client_fd;
			printf("Accept OK\n");
			continue;
		}

		for (i = 0; i <= maxfd; i++)
		{
			sockfd = i;
			if (FD_ISSET(sockfd, &allfds))
			{
				if( (readn = read(sockfd, buf, MAXLINE-1)) == 0)
				{
					printf("close\n");
					close(sockfd);
					FD_CLR(sockfd, &readfds);
				}
				else
				{
					buf[readn] = '\0';
					read_count = read_count+1;
					//		printf("len = %d\n",readn);
					printf("%s\n",buf);
					memset(&lx_ingw_header,0x00,sizeof(lx_ingw_header));
					lx_ingw_mgr.getReqHeaderMsg(buf,(INGW_FP_HEADER *)&lx_ingw_header);
					memset(lz_ingw_svc,0x00,sizeof(lz_ingw_svc));
					strcpy(lz_ingw_svc,lx_ingw_header.svc_name);



					if(!strcmp(lx_ingw_header.cmd,INGW_SERVICE_REG)){
						memset(send_buf,0x00,sizeof(send_buf));
						lx_ingw_mgr.createSvcRegRespMsg(send_buf,INGW_SERVICE_REG_OK,lx_ingw_header.client);
						send(sockfd,send_buf, strlen(send_buf), 0);
						printf("%s\n",send_buf);
						printf("send INGW_SERVICE_REG\n");
						makeSendTime();
					}
					else if(!strcmp(lx_ingw_header.cmd,INGW_HEARTBEAT_REQ_RES)){
                        char body[128]="{\"Status\":\"A\",\"ARSGW\":\"A\",\"VDSGW\":\"A\",\"ISMCSMSGW\":\"B\",\"LBSCGW\":\"A\",\"PPDBSVC\":\"A\"}";
                        sprintf(buf,"%16s%16s%16s{%14d}%s","GW2_HEARTBEAT","NEWMD","ASSN14LBS",strlen(body),body);
                  //      strcpy(buf,"GW2_HEARTBEAT   NEWMD           ASSN14LBS       {10}            ");
                    //    strcpy(buf+64,"{\"Status\":\"A\",\"ARSGW\":\"A\",\"INFEGW\":\"B\",\"ISMCSMSGW\":\"B\",\"LBSCGW\":\"A\",\"PPDBSVC\":\"A\"}");
                       // printf("Send: %s\n",buf);
						send(sockfd,buf, 30, 0);
                        sleep(1);
						send(sockfd,buf+30, 34, 0);
                        sleep(1);
						send(sockfd,buf+64, 4, 0);
                        sleep(1);
						send(sockfd,buf+68, 6, 0);
                        sleep(1);
						send(sockfd,buf+74, strlen(buf)-74, 0);
                        printf("Send: %s\n",buf);
						//send(sockfd,buf, readn, 0);

						/*
						   if(pb_flag==0){
						   sleep(2);
						   lx_ingw_mgr.createArsgwReqBodyMsg(lz_lbs_body_v,"01011112222","024221234","08012345678" , "01011112222","0251148089","9990116546677",49998,303,(aaa++));
						   setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));
						   lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,AS_CLI_NAME1,INGW_SVC_ARSGW,lz_lbs_body_size);
						   setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);
						   send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);
						   printf("Send ARSGW ---> DGM\n");
						   pb_flag=1;
						   }
						   printf("%s\n",lz_lbs_header_v);
						 */
					}
					else if(!strcmp(lx_ingw_header.cmd,INGW_SVC_INFO_REQ_RES)){
						memset(lz_res_lbs,0x00,sizeof(lz_res_lbs));
						memset(lz_area_code,0x00,sizeof(lz_area_code));
						memset(lz_lbs_header_v,0x00,sizeof(lz_lbs_header_v));
						memset(lz_lbs_body_v,0x00,sizeof(lz_lbs_body_v));
						memset(lz_lbs_body_size,0x00,sizeof(lz_lbs_body_size)); 
						memset(lz_res_lbs_body_buf,0x00,sizeof(lz_res_lbs_body_buf));

						ln_res_lbs_body_s = atoi((char *)lx_ingw_header.body_size);
						memcpy(lz_res_lbs_body_buf,buf+INGW_HEADER_SIZE,ln_res_lbs_body_s);

						if(!strcmp(lz_ingw_svc, INGW_SVC_LBS)){

							int ln_lbs_block = 0; //0:정상, 1:블럭
							if(ln_lbs_cnt <7) {ln_lbs_cnt++;continue;}

							if((ln_lbs_cnt%2)== 0){}
							else{
								strcpy((char *)&lz_res_lbs[0],"GF3000");
								strcpy((char *)&lz_res_lbs[1],"333333");
								strcpy((char *)&lz_res_lbs[2],"306237");
								strcpy((char *)&lz_res_lbs[3],"306239");	

								int ln_tid = getValueNumberJsonDf(lz_res_lbs_body_buf,"Tid");
								lx_ingw_mgr.createRespLBSBodyMsg(lz_lbs_body_v,ln_tid ,0, 6, 0,lz_res_lbs, "2233442255");

								printf("LBS body :\n [%s]\n",lz_lbs_body_v);    

								setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));

								printf("lz_lbs_body_size = %s\n",lz_lbs_body_size);
								lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_LBS,AS_CLI_NAME1,lz_lbs_body_size);
								//	lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_REQ,AS_CLI_NAME1,lz_lbs_body_size);
								setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);
								send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);
								printf("Send LBS ---> DGM\n");
								printf("%s\n",lz_lbs_header_v);
								ln_res_lbs_cnt=ln_res_lbs_cnt+1;
								printf("LBS Res COUNT: %d\n",ln_res_lbs_cnt);

							}
							ln_lbs_cnt=ln_lbs_cnt+1;
							printf("LBS Req COUNT: %d\n",ln_lbs_cnt);
						}
						else if(!strcmp(lz_ingw_svc,INGW_SVC_SR)){
							INGW_COMM_BODY lxp_comm_body;
							REQ_SR_MSG_CMD1 lxp_sr_msg;
							char lz_rt_num_list[12][CTN_MAX_LEN];

							memset(&lxp_comm_body,0x00,sizeof(lxp_comm_body));
							memset(&lxp_sr_msg,0x00,sizeof(lxp_sr_msg));
							memset(lz_rt_num_list,0x00,sizeof(lz_rt_num_list));

							strcpy(lz_rt_num_list[0],"\"07077535315\"");
							strcpy(lz_rt_num_list[1],"\"0251148087\"");
							strcpy(lz_rt_num_list[2],"\"0251148089\"");
							int ln_cmd=lx_ingw_mgr.getCmdSRBodyMsg(lz_res_lbs_body_buf);
							if(ln_cmd==1){
								lx_ingw_mgr.getReqCmd1SRBodyMsg(lz_res_lbs_body_buf,&lxp_comm_body,&lxp_sr_msg);

								lx_ingw_mgr.createCmd2SRReroutingBodyMsg(lxp_comm_body.tid,lz_lbs_body_v,lxp_sr_msg.Seq,lz_rt_num_list,3);
								printf("CMD2 body :\n [%s]\n",lz_lbs_body_v);

								setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));
								lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_SR,"ASSR1",lz_lbs_body_size);

								setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);

								send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);
							}
						}
						else if(!strcmp(lz_ingw_svc,INGW_SVC_ARSGW)){
							ln_arsgw_type = lx_ingw_mgr.getCmdARSGWBodyMsg(lz_res_lbs_body_buf);
							if(ln_arsgw_type == 1){
								int ln_tid = getValueNumberJsonDf(lz_res_lbs_body_buf,"Tid");
								int ln_as_tid = lx_ingw_mgr.getAsTidARSGWBodyMsg(lz_res_lbs_body_buf);
								lx_ingw_mgr.createArsTransBodyMsg(lz_lbs_body_v,ln_tid,0,ln_arsgw_type,ln_as_tid);
								setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));
								lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_ARSGW, AS_CLI_NAME1,lz_lbs_body_size);
								//	lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,"NEWMD", AS_CLI_NAME1,lz_lbs_body_size);
								setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);
								send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);
								//     	printf("Send KEEP ---> DGM\n");
								//   	printf("%s\n",lz_lbs_header_v);
								memset(lz_lbs_header_v,0x00,sizeof(lz_lbs_header_v));
								memset(lz_lbs_body_v,0x00,sizeof(lz_lbs_body_v));
								memset(lz_lbs_body_size,0x00,sizeof(lz_lbs_body_size));
								g_keep_count= g_keep_count+1;
								if(g_keep_count%100==0){
									printf("Total Read Count: %d, Keep Count: %d\n",read_count,g_keep_count);
									makeSendTime();
								}
								printf("KEEP TID = %d\n",ln_tid);

								/*				sleep(10);
								//				lx_ingw_mgr.createArsgwReqBodyMsg(lz_lbs_body_v,"01011112222","024221234","08012345678" , "01011112222","024221234","9990116546677",ln_as_tid-20,303,ln_tid);
								lx_ingw_mgr.createArsgwReqBodyMsg(lz_lbs_body_v,"01011112222","024221234","08012345678" , "01011112222","0251148089","9990116546677",ln_as_tid,303,(aaa++));
								setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));
								lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,AS_CLI_NAME1,INGW_SVC_ARSGW,lz_lbs_body_size);
								setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);
								send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);
								printf("Send ARSGW ---> DGM\n");
								printf("%s\n",lz_lbs_header_v);
								 */
							}
							else if(ln_arsgw_type == 2){
								int ln_tid = getValueNumberJsonDf(lz_res_lbs_body_buf,"Tid");
								int ln_as_tid = lx_ingw_mgr.getAsTidARSGWBodyMsg(lz_res_lbs_body_buf);
								lx_ingw_mgr.createArsTransBodyMsg(lz_lbs_body_v,ln_tid,200,ln_arsgw_type,ln_as_tid);
								setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));
								lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_ARSGW, AS_CLI_NAME1,lz_lbs_body_size);
								setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);
								send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);
								//  printf("Send EXIT ---> DGM\n");
								//  printf("%s\n",lz_lbs_header_v);
								//															sts_count++;
								//								if(sts_count>10){
								//									sts_count=0;
								//									printf("tps: 1000 finish");
								//                                  makeSendTime();
								//								}

								g_end_count= g_end_count+1;
								if(g_end_count%100==0){
									printf("Total Read Count: %d, Keep Count: %d\n",read_count,g_end_count);
									makeSendTime();
								}

								printf("KEEP END TID = %d\n",ln_tid);
							}

						}
						else if(!strcmp(lz_ingw_svc,INGW_SVC_ARSGW)){
							printf("Send ARSGW RESPONSE!!!\n");	
						}
                        else if(!strcmp(lz_ingw_svc,INGW_SVC_VD)){

                            long long ln_tid = getValueNumberJsonDf(lz_res_lbs_body_buf,"Tid");
                            sprintf(lz_lbs_body_v,VDSCMD4BODY,ln_tid,0,200,AS_15XX_SVC_CODE,"025671035","0");

                            printf(" body :\n [%s]\n",lz_lbs_body_v);

                            setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));

                            printf("lz_lbs_body_size = %s\n",lz_lbs_body_size);
                            lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_VD,AS_CLI_NAME1,lz_lbs_body_size);                     
                            //  lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_REQ,AS_CLI_NAME1,lz_lbs_body_size);                 
                            setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);
                            send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);

                            sleep(5);
                            memset(lz_lbs_header_v,0x00,sizeof(lz_lbs_header_v));

                            sprintf(lz_lbs_body_v,VDSCMD5BODY,ln_tid,0,200,AS_15XX_SVC_CODE,"025671035","025671035","0","0315671038");
                            printf(" body :\n [%s]\n",lz_lbs_body_v);

                            setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));

                            printf("lz_lbs_body_size = %s\n",lz_lbs_body_size);      
                            lx_ingw_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SVC_INFO_REQ_RES,INGW_SVC_VD,AS_CLI_NAME1,lz_lbs_body_size);
                            setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);

                            send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);
                                                         
                        }
                        else if(!strcmp(lz_ingw_svc,"PPDBSVC")){

                            sprintf(lz_lbs_header_v,"GW2_SND         PPDBSVC         ASSN14LBS       82              {\"Msg\":{\"Mdn\":\"01085247563\",\"Operator\":\"KTF\",\"Type\":1},\"Tid\":1,\"Svc\":6,\"Result\":0}");
                            send(sockfd,lz_lbs_header_v, strlen(lz_lbs_header_v), 0);
                        }
					}

				}
				if (--fd_num <= 0)
					break;
			}
		}
	}
}

