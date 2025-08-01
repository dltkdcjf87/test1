//=============================================================================
//                              XenumApp.h
//=============================================================================
// AUTHORITY	: XENER.COM
//=============================================================================
#ifndef _XenumApp_h_
#define _XenumApp_h_

#include <sys/time.h>

typedef	unsigned int		xuint;
typedef	unsigned short		xushort;
enum	xBool				{ False = 0, True=1 };

//=============================================================================
//                              C O N S T A N T
//=============================================================================
#define XENUM_MAX_RECORD				30
#define XENUM_DNS_MAX_STRING			255

// Return Code
#define XENUM_RCODE_NO_ERROR			0
#define XENUM_RCODE_FORMAT_ERROR		1
#define XENUM_RCODE_SERVER_FAILURE		2
#define	XENUM_RCODE_NAME_ERROR			3
#define XENUM_RCODE_NOT_IMPLEMENTED		4
#define XENUM_RCODE_REFUSED				5

enum XenumTrsEvent {
	xenumTrsEvent_UNDEF = -1,
	xenumTrsEvent_RtrnsNumOver = 0,
	xenumTrsEvent_RtrnsOccured = 1
};

//=============================================================================
//                           S T R U C T U R E
//=============================================================================
typedef struct XenumResponse_t {
	xBool 		mIsTruncated;		//message was truncated
	xBool		mIsRecursive;		//recursion desirable : RD
	xBool		mIsRecurAvail;		//recursion available : RA
	int			mRcode;				//returned code by server
	xushort		mQDCount;			//the number of received question RRs
	xushort		mANCount;			//the number of received answer RRs
	xushort		mANCnt;				//the number of parsed answer RRs
	void		**mANRecord;		//array of answer RRs
	xushort		mNSCount;
	xushort		mARCount;
} XenumResponse;

typedef struct XenumUri_t {
	//service : sip, tel, mail, sms, ..., etc.
	char		mService[XENUM_DNS_MAX_STRING]; 
	char		mUri[XENUM_DNS_MAX_STRING];
} XenumUri;

typedef struct XenumResult_t {
	int				mCnt;
	XenumUri		mUris[XENUM_MAX_RECORD];
} XenumResult;

//=============================================================================
//                       C A L L B A C K   F U C T I O N
//=============================================================================

#if 0//ndef _XenumIncl_h_
//struct timeval;
inline int
operator == (const struct timeval &a,const struct timeval &b)
{
    return a.tv_sec == b.tv_sec && a.tv_usec == b.tv_usec;
}
#endif

typedef void (*XenumHandleRecv)(void* entity, void* conn, void* trs,
		XenumResponse *response, char *msg, xuint len, 
		char* qname, char* aus, char *userData);

typedef void (*XenumTrsHandleEvent)(void* entity, void* conn, void* trs, 
		XenumTrsEvent event, char* qname, char* aus, char* userData);

//=============================================================================
//                       G L O B A L   F U C T I O N
//=============================================================================

//=============================================================================
//FD Multiflexing API
void	xenumInitSelect(int argc, char **argv);
int		xenumMakeSelectRequest(fd_set *rdSet, fd_set *wrSet, fd_set *exSet, 
			struct timeval *seltout);
void	xenumDispatchSelect(fd_set *rdSet, fd_set *wrSet, fd_set *exSet, 
			struct timeval *seltout);
void	xenumTermSelect();
//=============================================================================

//=============================================================================
//ENUM API
void*	xenumInitEnt(char* localHost, xushort localPort, char* logCfg,
			XenumHandleRecv handleRecv, XenumTrsHandleEvent handleTrsEvent, 
			xuint maxConn, xuint maxTrs, xuint dataSize, 
			xuint connGrowSize, xuint trsGrowSize, 
			xuint rtrnsInterval, xuint rtrnsCnt, void* userPtr);
//			xuint connGrowSize=10, xuint trsGrowSize=100, 
//			xuint rtrnsInterval=1, xuint rtrnsCnt=2, void* userPtr=NULL);

xBool	xenumTermEnt(void* entity);

void*	xenumEstabConn(void* entity, 
			char* remoteHost, xushort remotePort, void* userPtr);
//			char* remoteHost, xushort remotePort=53, void* userPtr=NULL);

xBool	xenumTermConn(void* entity, void* conn);

void*	xenumEstabTrs(void* entity, void* conn, 
			char* userData, void* userPtr);
//			char* userData=NULL, void* userPtr=NULL);

xBool	xenumTermTrs(void* entity, void* trs);

xBool	xenumRequest(void* entity, void* trs, char* qStr);

char*	xenumMakeAUS(char *str);

//"sip", "mail", "tel", etc.
XenumResult* xenumGetResult(void* entity, void* trs, char* filter);
//XenumResult* xenumGetResult(void* entity, void* trs, char* filter="sip");
//=============================================================================

#endif
