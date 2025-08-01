//=============================================================================
//                              XenumSample.c
//=============================================================================
// AUTHORITY	: XENER.COM
// MAKE : icc XenumSample.cpp -L. -lXenum.Linux -lpthread -lrt -lresolv
//=============================================================================
#define _XenumSample_c_

#include "XenumSample.h"

static void exampleHandleRecv(void* entity, void* conn, void* trs, 
		XenumResponse* response, char* msg, xuint len, 
		char* qname, char* aus, char* userData);
static void exampleTrsHandleEvent(void* entity, void* conn, void* trs, 
		XenumTrsEvent event, char* qname, char* aus, char *userData);

main(int argc, char* argv[])
{
//	int argc = 1;
//	char* argv[1] = { "0" };
	printf("\n");
	if(argc!=1 && argc!=2) {
		printf("[Usage] %s [number]\n", argv[0]);
		return 0;
	}
	void*	entity;
	void*	conn;
	void*	trs;
//	char*	localhost = "210.183.241.168";
//	char*	localhost = "125.152.0.100";
	char*	localhost = "147.6.26.173";
	xushort	localport = 50001;
	char*	remhost = "125.152.0.68";
	xushort	remport = 53;
	char	*userdata = "1234567890";
	xuint	maxconn = 5;
	xuint	maxtrs = 100;
	xuint	datasize = 10;
	xuint	conngrow = 5;
	xuint	trsgrow = 100;
	xuint	rtrnsint = 1;
	xuint	rtrnscnt = 2;
	void*	userptr = NULL;
	char 	testNum[64];
	if (argc==2)
	{
		strcpy(testNum, argv[1]);
	}
	else
		sprintf(testNum, "+82-70-7000-1000");
	
	xenumInitSelect(argc,argv);
	
	entity = xenumInitEnt(localhost, localport, "./XN_LOG_LEVEL.ini",
				exampleHandleRecv, exampleTrsHandleEvent,
				maxconn, maxtrs, datasize, conngrow, trsgrow,
				rtrnsint, rtrnscnt, userptr);
	if (!entity) {
		printf("xenumInitEnt() Fail\n");
		exit(1);
	} else {
		printf("xenumInitEnt() Success\n");
	}
	conn = xenumEstabConn(entity, remhost, remport, NULL);
	//conn2 = xenumEstabConn(entity, remhost2, remport2);
	//conn3 = xenumEstabConn(entity, remhost3, remport3);
	if (!conn) {
		printf("xenumEstabConn() Fail\n");
	} else {
		printf("xenumEstabConn() Success\n");
	}
	trs = xenumEstabTrs(entity, conn, userdata, NULL);
	if (!trs) {
		printf("xenumEstabTrs() Fail\n");
	} else {
		printf("xenumEstabTrs() Seccess\n");
	}
//	if(!xenumRequest(entity, trs, xenumMakeAUS("+070-1000-1000"))) {
	if(!xenumRequest(entity, trs, xenumMakeAUS(testNum))) {
		printf( "xenumRequest() Fail\n");
		exit(-1);
	}
	printf( "xenumRequest() done...\n");
//============ FD Processing ===============================================	
	fd_set		rdSet, wrSet, exSet;
    struct timeval		seltout;
    struct timeval*	seltoutPtr;
    int			rcvNum = 0;
	int			saveError;
	int			maxFd;
	xBool		running;

	running = True;
	while(running == True) {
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
			printf("select rcvNum -1 (%d,%s)\n", 
					saveError, strerror(saveError));
			if(errno != EINTR) {
			}
			continue;
		}
		//insert your processing procedure
		xenumDispatchSelect(&rdSet, &wrSet, &exSet, seltoutPtr);
	}
	xenumTermSelect();
}

static void exampleHandleRecv(void* entity, void* conn, void* trs, 
		XenumResponse* response, char* msg, xuint len, 
		char* qname, char* aus, char* userData)
{
	XenumResult *rslt;
	int i;
	
	 printf("Recv Handler begin...(%d)\n", response->mRcode);
	if(!entity || !conn || !trs || !response || !msg || !qname || !aus) {
		printf("Invalid NULL for exampleHandleRecv()\n");
		return;
	}
	switch (response->mRcode) {
	case XENUM_RCODE_NO_ERROR :
		if((rslt=xenumGetResult(entity, trs, NULL)) == NULL) {
			printf("pdnsGetResult() Fail\n");
			return;
		} else {
			printf("===============================================\n");
			printf("REQUEST:[%s]\n", aus);
			printf("QNAME:[%s] --> RCODE:[%d]\n", qname, response->mRcode);
			printf("RESULT: NNUM[%d]\n", rslt->mCnt);
			printf("===============================================\n");
			for (i=0; i<rslt->mCnt; i++) {
				printf("SRV[%s] URI[%s]\n",
					rslt->mUris[i].mService, rslt->mUris[i].mUri);
			}
		}
		break;
	case XENUM_RCODE_FORMAT_ERROR :
	case XENUM_RCODE_SERVER_FAILURE :
	case XENUM_RCODE_NAME_ERROR :
	case XENUM_RCODE_NOT_IMPLEMENTED :
	case XENUM_RCODE_REFUSED :
		 //insert procedure
	 	printf("Recv Handler error...\n");
		break;
	default:
	 	printf("Recv Handler other case...\n");
	}
	if(!xenumTermTrs(entity, trs)) {
		printf("xenumTermTrs() Fail\n");
		return;
	}
	 printf("Recv Handler end...\n");
	return;
}

static void exampleTrsHandleEvent(void* entity, void* conn, void* trs, 
		XenumTrsEvent event, char* qname, char* aus, char *userData)
{
	if (!entity || !conn || !trs || !qname || !aus) {
		printf("Invalid NULL for exampleTrsHandleEvent()\n");
		return;
	}
	if (event == xenumTrsEvent_RtrnsNumOver) {
		printf("time out: no response for [%s]\n", aus);
		if(!xenumTermTrs(entity, trs)) {
			printf("xenumTermTrs() Fail\n");
			return;
		}
	} else if (event == xenumTrsEvent_RtrnsOccured) {
		printf("retransmission occured for [%s]\n", aus);
	} else {
		printf("invalid event type for xenumTrsHandleEvent\n");
		return;
	}
	return;	
}
