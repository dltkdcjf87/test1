#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>
#include <netinet/in.h>
#include <unistd.h>
#include "xref.h"

#ifdef __cplusplus
extern "C"{
#endif
#include "cc_msgs.h"

extern void logprint(char nDebugLevel, char *fmt, ...);

int	g_sockfd = -1;


int	InitializeSocket(char *ip, unsigned int port)
{
	int	nSocket = 100;

	logprintf(DEBUG_LEVEL3, "Connecting to VDISPD with <%s:%d>...\n", ip, port);
	nSocket = TCP_MakeClientEx(ip, port, 3);

	if(nSocket<0)
	{
		logprintf(DEBUG_ERROR, "VDISPD - connect fail...\n");
		return -1;
	}
	else
	{
		logprintf(DEBUG_LEVEL3, "Connected to VDISPD successfully...<FD[%d]>\n", nSocket);
		g_sockfd = nSocket;
		return 0;
	}
}


int	AuthCheckCard(char *card_no, char *exp_date, char *jumin_no, char *card_type)
{
	msg_ccard		msg;
	int				result = 0;
	
	memset(&msg, 0x00, sizeof(msg_ccard));

	msg.header.mtype = htonl((long)MTYPE_REQUEST_CCARD);
	msg.header.messageid = htonl((int)CHECKCARD_AUTH_MSG_ID);
	msg.header.body_length = htonl((long)CCARD_REQ_BODY_LEN);

	msg.un.ccard_req.pkt_id = htonl((int)PKT_AUTH_REQ);
	strncpy(msg.un.ccard_req.card_no, card_no, strlen(card_no));
	strncpy(msg.un.ccard_req.expiry_date, exp_date, strlen(exp_date));
	strncpy(msg.un.ccard_req.jumin_no, jumin_no, strlen(jumin_no));

	if(atoi(card_type) == 1)
	{
		msg.un.ccard_req.svc_flag = SF_SVC_CHECK+0x30;
	}
	else if(atoi(card_type) == 2)
	{
		msg.un.ccard_req.svc_flag = SF_SVC_CREDIT+0x30;
	}
	else
		msg.un.ccard_req.svc_flag = SF_SVC_CREDIT+0x30;
	
	logprintf(DEBUG_LEVEL3, "---> socket fd[%d]\n", g_sockfd);
	logprintf(DEBUG_LEVEL3, "---> mtype [%ld]\n", msg.header.mtype);
	logprintf(DEBUG_LEVEL3, "---> messageid [%d]\n", msg.header.messageid);
	logprintf(DEBUG_LEVEL3, "---> length [%d]\n", msg.header.body_length);
	logprintf(DEBUG_LEVEL3, "---> pkt_id [%d]\n", msg.un.ccard_req.pkt_id);
	logprintf(DEBUG_LEVEL3, "---> card number [%s]\n", msg.un.ccard_req.card_no);
	logprintf(DEBUG_LEVEL3, "---> expiry date [%s]\n", msg.un.ccard_req.expiry_date);
	logprintf(DEBUG_LEVEL3, "---> jumin number [%s]\n", msg.un.ccard_req.jumin_no);
	logprintf(DEBUG_LEVEL3, "---> svc_flag [%c]\n", msg.un.ccard_req.svc_flag);

	result = write(g_sockfd, &msg, CCARD_REQ_BODY_LEN);

	if(result > 0)
	{
		logprintf(DEBUG_LEVEL3, "send CCARD_REQ_MSG size[%d], ret[%d]\n", CCARD_REQ_BODY_LEN, result);
		return 0;
	}
	else
		return result;

}


#ifdef __cplusplus
}
#endif
