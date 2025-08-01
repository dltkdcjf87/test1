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
#include <dirent.h>
#include <netinet/in.h>

#include "ISMC_data.h"
#include "libnet.h"

int main()
{
	char	buffer[512];
	int	ClientSock, ServerSock = 1;
        int nLoop, ret, nMaxFd, nLen, xLoop, nSide = 0;
	fd_set readfds; 
	struct timeval timeout;
	struct timespec waittime;
	ISMC_HDR* pHdr;
	ISMC_BIND* pBIND = (ISMC_BIND*)buffer;
	ISMC_DELIVER* pDELIVER = (ISMC_DELIVER*)buffer;
	ISMC_BIND_ACK sBIND_ACK;
	ISMC_HDR sALIVE_ACK;
	ISMC_DELIVER sDELIVER_ACK;
	ISMC_REPORT sREPORT;
        socklen_t peerlen;
        struct sockaddr_in peer;
	bool bConnected = 0;

        signal(SIGHUP,  SIG_IGN);
        signal(SIGPIPE, SIG_IGN);
        signal(SIGALRM, SIG_IGN);

        ServerSock = TCP_MakeServer(9409, 10);
        if (ServerSock<0)
        {
        }
//        setsockopt(ServerSock, SOL_SOCKET, SO_RCVBUF, &nRcv, sizeof(nRcv));
//        setsockopt(ServerSock, SOL_SOCKET, SO_SNDBUF, &nRcv, sizeof(nRcv));

        peerlen = sizeof(peer);
        while(true)
        {
                ClientSock = accept(ServerSock, (struct sockaddr *)&peer, &peerlen);
                if (ClientSock<0)
                {
			usleep(100000);
                        continue;
                }
		printf("accept socket...\n");
		bConnected = 1;
		//
        	while(bConnected)
	        {
			FD_ZERO(&readfds);
			FD_SET(ClientSock, &readfds);
			timeout.tv_sec = 3;
			timeout.tv_usec= 0;
			ret = select(ClientSock+1, &readfds, NULL, NULL, &timeout);
			switch(ret)
			{
				case -1:
					//select error
					//logprintf(DEBUG_LEVEL1, "SM_Manager select error(%d)...\n", errno);
					printf("select error(%d)\n", errno);
					bConnected = 0;
					break;
				case 0:
					//time-out
					printf("select timeout\n");
					//logprintf(DEBUG_LEVEL1, "SM_Manager select timeout...\n");
					break;
				default:
					printf("arrived data to socket...\n");
					if (FD_ISSET(ClientSock, &readfds))
					{
//						printf("recv before...");
						ret = recv(ClientSock, buffer, 8, 0);
						if (ret<=0)
						{
							//disconnect
							close(ClientSock);
							bConnected = 0;
							break;
						}
						nLen = atoi(pBIND->HDR.MSGLEN);
						printf("recv step#1 data len=%d...\n", nLen);
						ret = recv(ClientSock, &buffer[8], nLen, 0); 
						{
							if (pBIND->HDR.MSGTYPE[0]=='0')	//BIND
							{
								printf("req BIND...\n");
								sprintf(sBIND_ACK.HDR.MSGTYPE, "%d", SM_BIND_ACK);
								sprintf(sBIND_ACK.HDR.MSGLEN, "%d", 20);
								send(ClientSock, &sBIND_ACK, sizeof(sBIND_ACK), 0);
								printf("send BIND_ACK...\n\n");
							}
							else if (pBIND->HDR.MSGTYPE[0]=='0'+SM_ALIVE) //ALIVE
							{
								printf("req ALIVE...\n");
								sprintf(sALIVE_ACK.MSGTYPE, "%d", SM_ALIVE_ACK);
								sprintf(sALIVE_ACK.MSGLEN, "%d", 0);
								send(ClientSock, &sALIVE_ACK, sizeof(sALIVE_ACK), 0);
								printf("send ALIVE_ACK...\n\n");
							}
							else if (pBIND->HDR.MSGTYPE[0]=='0'+SM_DELIVER) //DELIVER
							{
								printf("req DELIVER...TID=%s, ORG=%s, DST=%s, TEXT=%s\n",
										pDELIVER->TID, pDELIVER->ORGADDR, pDELIVER->DSTADDR, pDELIVER->TEXT);
								sprintf(sDELIVER_ACK.HDR.MSGTYPE, "%d", SM_DELIVER_ACK);
								sprintf(sDELIVER_ACK.HDR.MSGLEN, "%d", 78);
								memcpy(sDELIVER_ACK.SN, pDELIVER->SN, sizeof(sDELIVER_ACK.SN));
								send(ClientSock, &sDELIVER_ACK, sizeof(sDELIVER_ACK), 0);
								printf("send DELIVER_ACK...\n\n");
								sleep(1);
								printf("send REPORT...\n\n");
								sprintf(sREPORT.HDR.MSGTYPE, "%d", SM_REPORT);
								sprintf(sREPORT.HDR.MSGLEN, "%d", 92);
								sprintf(sREPORT.RESULT, "%d", 6);
								memcpy(sREPORT.ORGADDR, pDELIVER->ORGADDR, sizeof(sREPORT.ORGADDR));
								memcpy(sREPORT.DSTADDR, pDELIVER->DSTADDR, sizeof(sREPORT.DSTADDR));
								memcpy(sREPORT.SN, pDELIVER->SN, sizeof(sREPORT.SN));
								sprintf(sREPORT.DELIVERTIME, "20090427123456");
								send(ClientSock, &sREPORT, sizeof(sREPORT), 0);
							}
						}
					}
					break;
	
			}
		}
		printf("socket closed...\n");
	}
        close(ServerSock);
}

