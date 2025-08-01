#include "cc_manager.h"
#include "xref.h"


typedef struct _SAM_HDR {
        short int board;
        short int channel;
        short int id;
        short int reserved;
        unsigned int callid;    
} SAM_HEAD;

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


#ifdef __cplusplus
extern "C"
{
/*	
	extern int	g_sockfd;
	extern char                g_strVGW_IP[32];
	extern unsigned int        g_nVGW_Port;
*/	
	extern void logprintf(char nDebugLevel, char *fmt, ...);
	void _mrs_sys_datestring_sec(char *date);
	void _prt_response_msg(msg_ccard *rmsg);
}
#endif


char                g_strVGW_IP[32];
unsigned int        g_nVGW_Port = 40010;
int                 g_sockfd = -1;


//int	g_sockfd = -1;
//

void*    ccConnChkThread(void* arg);
void*    ccConnRcvThread(void* arg);
int     respSendToSRM( msg_ccard *rmsg );

//  Socket Connect Check Thread Execute;
int InitCCMgr(void)
{
	pthread_t thrConnChk;
	pthread_t thrConnRcv;

	pthread_create(&thrConnChk, NULL, &ccConnChkThread, (void*)NULL);
	pthread_create(&thrConnRcv, NULL, &ccConnRcvThread, (void*)NULL);
}

//  Socket Connect Check Loop Thread;
void*    ccConnChkThread(void* arg)
{
	while(1)
	{
		if( g_sockfd == -1 )
		{
			if( InitializeSocket(g_strVGW_IP, (unsigned int)g_nVGW_Port) < 0 )
			{
				sleep(10);
				continue;
			}
		}
		sleep(1);
	}

	return 0;  
}

//  Socket Connect Check Loop Thread;
void*    ccConnRcvThread(void* arg)
{
	struct timeval	tval;
	fd_set			rset, wset, eset;
	msg_ccard		rmsg;
	char			rbuf[256];
	int nRead, nLen;
	char *pBuf;
	int result;
	int bd, ch;
	int				vgwfd = g_sockfd;
	int ret;

	memset(&rmsg, 0x00, sizeof(msg_ccard));

	while(1)
	{
		if( g_sockfd == -1 )
		{
			usleep(10000);
			continue;
		}

		vgwfd = g_sockfd;

		FD_ZERO(&rset);
		FD_SET(vgwfd, &rset);
		FD_SET(vgwfd, &eset);
		wset = rset;
	
		tval.tv_sec = 5;
		tval.tv_usec = 0;

		logprintf(DEBUG_LEVEL3, "APPR> Waiting for the response from VGW ...\n");

		ret = select(vgwfd+1, &rset, NULL, &eset, &tval);
		switch( ret )
		{
		case -1 :
		case 0 :
			//logprintf(DEBUG_LEVEL3, "APPR> select has been timed out while waiting the response ...\n");
			continue;
		default :
			if( FD_ISSET(vgwfd, &rset) )
			{
				memset(&rbuf, 0x00, 256);
				pBuf = (char*)&rbuf;

#if 0
				nRead = sizeof(msg_ccard);

				while(nRead > 0)
				{
					nLen = read(vgwfd, pBuf, nRead);
					if( nLen < 0 ) break;
					nRead -= nLen;
					pBuf += nLen;
				}
#else
				nRead = sizeof(msg_header);

				while(nRead > 0)
				{
					nLen = read(vgwfd, pBuf, nRead);
					if( nLen < 0 ) break;
					nRead -= nLen;
					pBuf += nLen;
				}

				// read error
				if( nLen < 0 ) {
					logprintf(DEBUG_LEVEL3, "APPR> Socket Data Read Error(%d) fd[%d]\n", errno, vgwfd);
					continue;
				}

				memcpy(&rmsg, rbuf, sizeof(msg_header));
				nRead = ntohl( rmsg.header.body_length );
				while(nRead > 0)
				{
					nLen = read(vgwfd, pBuf, nRead);
					if( nLen < 0 ) break;
					nRead -= nLen;
					pBuf += nLen;
				}
#endif

				memcpy(&rmsg, rbuf, sizeof(msg_ccard));

				_prt_response_msg(&rmsg);

				respSendToSRM( &rmsg );


			} else if( FD_ISSET(vgwfd, &eset) ) {
				logprintf(DEBUG_LEVEL3, "APPR> Data arrived on socket fd[%d] err\n", vgwfd);
				close( vgwfd );
				vgwfd = -1;
			}
		}
	}

	return 0;  
}

int     respSendToSRM( msg_ccard *rmsg )
{
	char dbInfo[128];
	char sSndBuf[1024];
	SAM_HEAD *pHd = (SAM_HEAD*)sSndBuf;
	int  nSize;
	int  nPktType;
	int  bd, ch, code;

	nSize = sizeof(SAM_HEAD);
			
	// 2011.09.13. CHIWOO  Sync Mode to Async Mode
	bd = ntohl(rmsg->un.ccard_rep.srcSubSysId);
	ch = ntohl(rmsg->un.ccard_rep.srcProcId);
	code = ntohl(rmsg->un.ccard_rep.ret);

	pHd->id = EVENT_EXT_CALL;
	pHd->board = bd;
	pHd->channel = ch;
	pHd->callid = 0;

	nPktType = ntohl(rmsg->un.ccard_rep.pkt_id);

	if( nPktType == (int)PKT_AUTH_RES )
	{
		strncpy(dbInfo, rmsg->un.ccard_rep.dbinfo0, sizeof(rmsg->un.ccard_rep.dbinfo0));

		logprintf(DEBUG_LEVEL3, "AUTH> RESP AuthCheckCard(%d) bd=%d ch=%d Expiry=%s, JuminNo=%s, CardType=%d, dbinfo0=%s\n", code, bd, ch, rmsg->un.ccard_rep.expiry_date, rmsg->un.ccard_rep.jumin_no, rmsg->un.ccard_rep.svc_flag, dbInfo);

		nSize += sprintf(sSndBuf+nSize, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, code, PARAM_ETX);
		nSize += sprintf(sSndBuf+nSize, EVENT_STRPARAM_FORMAT, "result.dbinfo0", PARAM_STX, dbInfo, PARAM_ETX);
	} else if( nPktType == (int)PKT_APPROVAL_RES ) {
        	logprintf(DEBUG_LEVEL2, "APPR> RESP ApprCheckCard(%d) bd=%d ch=%d Expiry=%s, JuminNo=%s, CardType=%d, Amount=%ld, PIN=%s, ANI=%s\n", code, bd, ch, rmsg->un.ccard_rep.expiry_date, rmsg->un.ccard_rep.jumin_no,rmsg->un.ccard_rep.svc_flag, ntohl(rmsg->un.ccard_rep.amount), rmsg->un.ccard_rep.pin_no, rmsg->un.ccard_rep.ani);
		
		nSize += sprintf(sSndBuf+nSize, EVENT_INTPARAM_FORMAT, "result.code", PARAM_STX, code, PARAM_ETX);
	}

        msendsig(nSize, SRM_00+bd, SRM_MSG_ID, (unsigned char*)sSndBuf);

	return 0;
}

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


int	ApprCheckCard(int bd, int ch, char *card_no, char *exp_date, char *jumin_no, char *card_type, char *amount, char *cdr_key, char *pin_no, char *pin_exp, char* pin_recharge, char *ani)
{
	msg_ccard		msg;
	msg_ccard		rmsg;

	char			rbuf[256];
	
	int				result = 0;
	int				vgwfd = g_sockfd;
	int				i;
	fd_set			rset, wset;
	int				ret;
	char			date[TRANS_TIME_LEN+1];
	long			amt;
	long			recharge;

	struct timeval	tval;

	memset(&msg, 0x00, sizeof(msg_ccard));
	memset(&rmsg, 0x00, sizeof(msg_ccard));

	amt = atoi(amount);
	recharge = atol(pin_recharge);

	msg.header.mtype = htonl((long)MTYPE_REQUEST_CCARD);
//	msg.header.mtype = MTYPE_REQUEST_CCARD;
	msg.header.messageid = htonl((int)CHECKCARD_AUTH_MSG_ID);
	msg.header.body_length = htonl(sizeof(msg_ccard)-sizeof(msg_header));

	// 2011.09.13. CHIWOO  Sync Mode to Async Mode
	msg.un.ccard_req.srcSubSysId = htonl(bd);
	msg.un.ccard_req.srcProcId = htonl(ch);
	//msg.un.ccard_req.cmdId;

	msg.un.ccard_req.pkt_id = htonl((int)PKT_APPROVAL_REQ);
	strncpy(msg.un.ccard_req.card_no, card_no, strlen(card_no));
	strncpy(msg.un.ccard_req.expiry_date, exp_date, strlen(exp_date));
	strncpy(msg.un.ccard_req.jumin_no, jumin_no, strlen(jumin_no));
	strncpy(msg.un.ccard_req.cdr_key, cdr_key, strlen(cdr_key));
	strncpy(msg.un.ccard_req.ani, ani, strlen(ani));

	msg.un.ccard_req.amount = htonl((long)amt);

	// 2011.09.08. CHIWOO KTCard 충전용 추가
	strncpy(msg.un.ccard_req.pin_no, pin_no, strlen(pin_no));
	strncpy(msg.un.ccard_req.pin_expiry_date, pin_exp, strlen(pin_exp));
	msg.un.ccard_req.pin_recharge_amount = htonl((long)recharge);

	if(atoi(card_type) == 1)
	{
		msg.un.ccard_req.svc_flag = SF_SVC_CHECK;
	}
	else if(atoi(card_type) == 2)
	{
		msg.un.ccard_req.svc_flag = SF_SVC_CREDIT;
	}
	else if(atoi(card_type) == 3)
	{
		msg.un.ccard_req.svc_flag = SF_SVC_PIN;
	}
	else
		msg.un.ccard_req.svc_flag = SF_SVC_CREDIT;

	_mrs_sys_datestring_sec(date);

	strncpy(msg.un.ccard_req.transaction_time, date, strlen(date));

	logprintf(DEBUG_LEVEL3, "---> socket fd[%d]\n", g_sockfd);
	logprintf(DEBUG_LEVEL3, "---> mtype [%ld]\n", ntohl(msg.header.mtype));
	logprintf(DEBUG_LEVEL3, "---> messageid [%d]\n", ntohl(msg.header.messageid));
	logprintf(DEBUG_LEVEL3, "---> length [%ld]\n", ntohl(msg.header.body_length));
	logprintf(DEBUG_LEVEL3, "---> pkt_id [%d]\n", ntohl(msg.un.ccard_req.pkt_id));
	logprintf(DEBUG_LEVEL3, "---> card number [%s]\n", msg.un.ccard_req.card_no);
	logprintf(DEBUG_LEVEL3, "---> expiry date [%s]\n", msg.un.ccard_req.expiry_date);
	logprintf(DEBUG_LEVEL3, "---> transaction time [%s]\n", msg.un.ccard_req.transaction_time);
	logprintf(DEBUG_LEVEL3, "---> jumin number [%s]\n", msg.un.ccard_req.jumin_no);
	logprintf(DEBUG_LEVEL3, "---> svc_flag [%d]\n", msg.un.ccard_req.svc_flag);
	logprintf(DEBUG_LEVEL3, "---> req amount [%s][%ld]\n", amount, msg.un.ccard_req.amount);

	logprintf(DEBUG_LEVEL3, "---> pin number [%s]\n", msg.un.ccard_req.pin_no);
	logprintf(DEBUG_LEVEL3, "---> pin_exp number [%s]\n", msg.un.ccard_req.pin_expiry_date);
	logprintf(DEBUG_LEVEL3, "---> pin_recharge [%s][%ld]\n", pin_recharge, msg.un.ccard_req.pin_recharge_amount);
	logprintf(DEBUG_LEVEL3, "---> ani [%s]\n", msg.un.ccard_req.ani);

	ret = write(g_sockfd, &msg, sizeof(msg_ccard));

	if(ret < 0)
		return ret;
	else
	{
		logprintf(DEBUG_LEVEL3, "APPR> send CCARD_REQ_MSG size[%d], ret[%d]\n", sizeof(msg_ccard), ret);
	}

    return 0;

	FD_ZERO(&rset);
	FD_SET(vgwfd, &rset);
	wset = rset;
	
	tval.tv_sec = 5;
	tval.tv_usec = 0;

	logprintf(DEBUG_LEVEL3, "APPR> Waiting for the response from VGW ...\n");

	ret = select(vgwfd+1, &rset, NULL, NULL, &tval);
	if(ret == 0)
	{
		logprintf(DEBUG_LEVEL3, "APPR> select has been timed out while waiting the response ...\n");
		return -1;
	}

	if(FD_ISSET(vgwfd, &rset))
	{
		logprintf(DEBUG_LEVEL3, "APPR> Data arrived on socket fd[%d]\n", vgwfd);
	}
	else
	{
		return -1;
	}

	usleep(20000);
	memset(rbuf, 0x00, 256);
	
//	ret = read(vgwfd, rbuf, sizeof(msg_ccard));
	ret = read(vgwfd, rbuf, 248);

	logprintf(DEBUG_LEVEL3, "Data read from VGW RET[%d]\n", ret);

	printf("\n");
	for(i=0;i<sizeof(msg_ccard);i++)
	{
		printf("<0x%x>", rbuf[i]);
	}
	printf("\n");

	if(ret > 0)
	{
		memcpy(&rmsg, rbuf, ret);

		_prt_response_msg(&rmsg);
		result = ntohl(rmsg.un.ccard_rep.ret);
		return result;
	}
	else
		return -1;
	

}


int	AuthCheckCard(int bd, int ch, char *card_no, char *exp_date, char *jumin_no, char *card_type, char *cdrkey, char *dbinfo0)
{
	msg_ccard		msg;
	msg_ccard		rmsg;

	char			rbuf[256];
	char			sbuf[256];

	int				result = 0, i;
	int				vgwfd = g_sockfd;
	fd_set			rset, wset;
	int				ret;
	char			date[TRANS_TIME_LEN+1];

	struct timeval	tval;
	
	memset(&msg, 0x00, sizeof(msg_ccard));
	memset(&rmsg, 0x00, sizeof(msg_ccard));

	msg.header.systemid = htonl((int)2);
	msg.header.mtype = htonl((long)MTYPE_REQUEST_CCARD);
	msg.header.messageid = htonl((int)CHECKCARD_AUTH_MSG_ID);
//	msg.header.body_length = htonl((long)CCARD_REQ_BODY_LEN + 2*sizeof(int));
	msg.header.body_length = htonl(sizeof(msg_ccard)-sizeof(msg_header));


	// 2011.09.13. CHIWOO  Sync Mode to Async Mode
	msg.un.ccard_req.srcSubSysId = htonl(bd);
	msg.un.ccard_req.srcProcId = htonl(ch);
	//msg.un.ccard_req.cmdId;

	msg.un.ccard_req.pkt_id = htonl((int)PKT_AUTH_REQ);
	strncpy(msg.un.ccard_req.card_no, card_no, strlen(card_no));
	strncpy(msg.un.ccard_req.expiry_date, exp_date, strlen(exp_date));
	strncpy(msg.un.ccard_req.jumin_no, jumin_no, strlen(jumin_no));
	strncpy(msg.un.ccard_req.cdr_key, cdrkey, strlen(cdrkey));

	msg.un.ccard_req.amount = htonl((long)1000);
	msg.un.ccard_req.pre_app_flag = AF_FALSE;

	_mrs_sys_datestring_sec(date);

	strncpy(msg.un.ccard_req.transaction_time, date, strlen(date));

	if(atoi(card_type) == 1)
	{
		msg.un.ccard_req.svc_flag = SF_SVC_CHECK;
	}
	else if(atoi(card_type) == 2)
	{
		msg.un.ccard_req.svc_flag = SF_SVC_CREDIT;
	}
	else if(atoi(card_type) == 3)
	{
		msg.un.ccard_req.svc_flag = SF_SVC_PIN;
	}
	else
		msg.un.ccard_req.svc_flag = SF_SVC_CREDIT;
	
	logprintf(DEBUG_LEVEL3, "---> socket fd[%d]\n", g_sockfd);
	logprintf(DEBUG_LEVEL3, "---> mtype [%ld]\n", ntohl(msg.header.mtype));
	logprintf(DEBUG_LEVEL3, "---> messageid [%d]\n", ntohl(msg.header.messageid));
	logprintf(DEBUG_LEVEL3, "---> length [%ld]\n", ntohl(msg.header.body_length));
	logprintf(DEBUG_LEVEL3, "---> pkt_id [%d]\n", ntohl(msg.un.ccard_req.pkt_id));
	logprintf(DEBUG_LEVEL3, "---> card number [%s]\n", msg.un.ccard_req.card_no);
	logprintf(DEBUG_LEVEL3, "---> expiry date [%s]\n", msg.un.ccard_req.expiry_date);
	logprintf(DEBUG_LEVEL3, "---> transaction time [%s]\n", msg.un.ccard_req.transaction_time);
	logprintf(DEBUG_LEVEL3, "---> jumin number [%s]\n", msg.un.ccard_req.jumin_no);
	logprintf(DEBUG_LEVEL3, "---> svc_flag [%d]\n", msg.un.ccard_req.svc_flag);
	logprintf(DEBUG_LEVEL3, "---> req amount [%ld]\n", ntohl(msg.un.ccard_req.amount));

	ret = write(g_sockfd, &msg, sizeof(msg_ccard));

	if(ret < 0)
		return ret;
	else
	{
		logprintf(DEBUG_LEVEL3, "AUTH> send CCARD_REQ_MSG size[%d], ret[%d]\n", sizeof(msg_ccard), ret);
	}

    return 0;

	FD_ZERO(&rset);
	FD_SET(vgwfd, &rset);
	wset = rset;
	
	tval.tv_sec = 5;
	tval.tv_usec = 0;

	logprintf(DEBUG_LEVEL3, "AUTH> Waiting for the response from VGW ...\n");

	ret = select(vgwfd+1, &rset, NULL, NULL, &tval);
	if(ret == 0)
	{
		logprintf(DEBUG_LEVEL3, "AUTH> select has been timed out while waiting the response ...\n");
		return -4;
	}

	if(FD_ISSET(vgwfd, &rset))
	{
		logprintf(DEBUG_LEVEL3, "AUTH> Data arrived on socket fd[%d]\n", vgwfd);
	}
	else
	{
		return -4;
	}

	usleep(20000);
	memset(rbuf, 0x00, 256);
	
	ret = read(vgwfd, rbuf, 248);

	logprintf(DEBUG_LEVEL3, "AUTH> Data read from VGW RET[%d]\n", ret);

	printf("[RECEIVED DATA---------------------------------------]\n");
	for(i=0;i<sizeof(msg_ccard);i++)
	{
		printf("<0x%x>", rbuf[i]);
	}
	printf("\n");

	if(ret > 0)
	{
		memcpy(&rmsg, rbuf, ret);

		logprintf(DEBUG_LEVEL3, "AUTH> RESPONSE PKT ID [%d]\n", ntohl(rmsg.un.ccard_rep.pkt_id));

		if(rmsg.un.ccard_rep.pkt_id != ntohl(PKT_AUTH_RES))
		{
			logprintf(DEBUG_LEVEL3, "AUTH> RESPONSE PKT ID is not valid[%d]\n", ntohl(rmsg.un.ccard_rep.pkt_id));
			return -4;
		}

		result = rmsg.un.ccard_rep.ret;
		strncpy(dbinfo0, rmsg.un.ccard_rep.dbinfo0, sizeof(rmsg.un.ccard_rep.dbinfo0));
		_prt_response_msg(&rmsg);
		return result;
	}
	else
		return -4;
	

}

void	_prt_response_msg(msg_ccard *rmsg)
{

	logprintf(DEBUG_LEVEL3, "-->>pktID %d, dstSubSysID %d, dstProcId %d, srcSubSysID %d, srcProcId %d\n",
			ntohl(rmsg->un.ccard_rep.pkt_id),
			ntohl(rmsg->un.ccard_rep.dstSusSysId),
			ntohl(rmsg->un.ccard_rep.dstProcId),
			ntohl(rmsg->un.ccard_rep.srcSubSysId),
			ntohl(rmsg->un.ccard_rep.srcProcId));
	logprintf(DEBUG_LEVEL3, "-->>cmdId %d, return %d\n", 
			ntohl(rmsg->un.ccard_rep.cmdId), 
			ntohl(rmsg->un.ccard_rep.ret));
	logprintf(DEBUG_LEVEL3, "-->>Card No %s, expiry date %s, Jumin No %s\n",
			rmsg->un.ccard_rep.card_no,
			rmsg->un.ccard_rep.expiry_date,
			rmsg->un.ccard_rep.jumin_no);
	logprintf(DEBUG_LEVEL3, "-->>dbinfo0 %s\n",
			rmsg->un.ccard_rep.dbinfo0);

	logprintf(DEBUG_LEVEL3, "-->>app_no %s, van_id %d, app_recv_date %s\n",
			rmsg->un.ccard_rep.app_no,
			rmsg->un.ccard_rep.van_id,
			rmsg->un.ccard_rep.app_recv_date);
	logprintf(DEBUG_LEVEL3, "-->>svc_flag %d, pin %s, amount %ld, tax %ld, ani %s\n",
			ntohl(rmsg->un.ccard_rep.svc_flag),
			rmsg->un.ccard_rep.pin_no,
			ntohl(rmsg->un.ccard_rep.amount),
			ntohl(rmsg->un.ccard_rep.tax),
			rmsg->un.ccard_rep.ani);
}

void    _mrs_sys_datestring_sec (char *date)
{
    struct tm   *l_st;
    time_t      l_timer;

    l_timer = time(NULL);
    l_st = localtime(&l_timer);

    sprintf(date, "%04d%02d%02d%02d%02d%02d",
        l_st->tm_year+1900,
        l_st->tm_mon + 1,
        l_st->tm_mday,
        l_st->tm_hour,
        l_st->tm_min,
        l_st->tm_sec);
}

