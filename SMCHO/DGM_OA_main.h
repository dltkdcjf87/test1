

// #include "DGM_main.h"
#include "DGM_OA_lib.h"


// APPLE(MAC)의 경우 Log를 파일이 아닌 화면으로 출력하기 위한  Define
#ifdef __APPLE__
#   define  logout      printf

#   define LOG_LV1
#   define LOG_LV2
#   define LOG_LV3
#   define LOG_ERR
#   define LOG_INFO
#else
#   define logout       logprintf

#   define LOG_LV1      DEBUG_LEVEL1,
#   define LOG_LV2      DEBUG_LEVEL2,
#   define LOG_LV3      DEBUG_LEVEL3,
#   define LOG_ERR      DEBUG_ERROR,
#   define LOG_INFO     DEBUG_INFO,
#endif      // __APPLE__




#define AS_ID   "AS11"          // must 4 digit ( FAXME: move to config file)


#define OAPI_PORT           	8080
#define MAX_OAPI_SESSION    	64
#define	MAX_OAPI_PACKET_LEN		2048

#define	CLIENT_TYPE_OAPI    	1

typedef struct
{
	int         fd;
	time_t      time;
	BYTE        type;
	pthread_t	tid;			// thread ID
    int         result_code;    // HTTP result code
} OAPI_SESSION;


#define MAX_FIELD_COUNT 20
#define MAX_FIELD_LEN   255
#define MAX_RURI_LEN    240
#define MAX_BODY_LEN    511
#define MAX_CLEN_LEN    32          // content-length

#define METHOD_OPTIONS  0
#define METHOD_GET      1
#define METHOD_HEAD     2
#define METHOD_POST     3
#define METHOD_PUT      4
#define METHOD_DELETE   5
#define METHOD_TRACE    6

typedef struct
{
    char    cnt;
    char    str[MAX_FIELD_COUNT][MAX_FIELD_LEN+1];
    char    *body;
    
    int     content_length;
    char    method;
    char    request_uri[MAX_FIELD_LEN+1];
    char    ruri;
    char    host[MAX_FIELD_LEN+1];
//    int     error_code;         // error code for respomse 3XX 4XX 5XX...
	OAPI_SESSION	*session;
} sFIELD;


// SRM channel allocation request from DGM to SCM

/*
 typedef struct _SCM_HEADER {
 unsigned short id;
 unsigned char response;
 unsigned char reason;
 } SCM_HEADER;


typedef struct 
{
	SCM_HEADER	hdr;
    unsigned char   serviceKey[MAX_KEY_LEN];    // ??
    unsigned char   userId[MAX_USERID_LEN];     // Subscriber DN
    unsigned char   dp[4];                      // ??
    int             type;                       // add by SMCHO
    unsigned char   userdata[360];              // 364->360 user data will be returned
} CHALLOCRQ_DS;
 */

typedef struct
{
    unsigned short  id;
    unsigned char   response;
    unsigned char   reason;
    
    unsigned char   serviceKey[MAX_KEY_LEN];    // ??
    unsigned char   userId[MAX_USERID_LEN];     // Subscriber DN
    unsigned char   dp[4];                      // ??
    int             api_type;
} HDR_TO_SCM;

typedef struct
{
    HDR_TO_SCM      header;
    char            userdata[360];
} sMSGtoSCM;

typedef struct
{
    unsigned short  id;
    unsigned char   response;
    unsigned char   reason;
    
    unsigned char   board;
    unsigned short  ch;
    unsigned char   callType;
    unsigned short  reserved;
    
    unsigned char   serviceKey[MAX_KEY_LEN];    // ??
    unsigned char   userId[MAX_USERID_LEN];     // Subscriber DN
    unsigned char   dp[4];                      // ??
    int             api_type;               // add by SMCHO : userfata
} HDR_FROM_SCM;

typedef struct
{
    HDR_FROM_SCM    header;
    char            userdata[360];              // 364 -> 360
} sMSGfromSCM;

#define TRANSACTIONID_LEN   32
#define TELNO_LEN       20
#define CALLTYPE_LEN    1
#define CPCODE_LEN      5
#define CALLID_LEN      32
#define NOTITYPE_LEN    1
#define CAUSE_LEN       1

#define DEVINFO_LEN     64
#define DEVTYPE_LEN     12

#define CFATYPE_LEN     1
#define OUTTYPE_LEN     1
#define CTRLMODE_LEN    1
#define FORWARDTYPE_LEN 1
#define OUTTYPETYPE_LEN 1
#define MULTIDN_LEN     255             // DN * 16 (use in muti SMS send request)
#define SERIALNUM_LEN   10
#define SMSTEXT_LEN     200
#define DATETIME_LEN    15          // YYYYMMDDhhmmss


#define RESULT_LEN      3

// Click To Call Request
typedef struct
{
    int     index;                      // Session[index], must return
    char    subscriber[TELNO_LEN+1];
    char    callee[TELNO_LEN+1];
    char    call_type[CALLTYPE_LEN+1];   // 0: Voice, 1: Video
    char    cp_code[CPCODE_LEN+1];       // CP_CODE 5자리 + NULL
} sSETC2C;

typedef struct
{
    int     index;                      // Session[index], must return
    char    subscriber[TELNO_LEN+1];
    char    callee[TELNO_LEN+1];
    char    start_time[DATETIME_LEN+1];
    char    end_time[DATETIME_LEN+1];
    
    int     call_type;                  // 0/1
    int     duration;
    int     result;                     // 800/404/....

} sENDC2C;

// Set CID Noti. Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
    char    noti_type[NOTITYPE_LEN+1];       // 0/1/2
} sSETCID;

// Get CID Noti. Info Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
} sGETCID;

// Unset CID Noti. Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
} sUNSETCID;

// Noti CID Request
typedef struct
{
    char    subscriber[TELNO_LEN+1];
    char    caller[TELNO_LEN+1];
    char    call_type[CALLTYPE_LEN+1];
    char    cause[CAUSE_LEN+1];
} sNOTICID;

// Set CFA  Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
    char    forwarding_num[TELNO_LEN+1];
    char    forwarding_type[FORWARDTYPE_LEN+1];     // 0/1/2
} sSETCFA;

// Get CFA Noti. Info Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
} sGETCFA;

// Unset CFA Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
} sUNSETCFA;

// Set DND Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
    char    outgoing_type[OUTTYPETYPE_LEN+1];       // 0/1/2/3
} sSETDND;

// Get DND Noti. Info Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
} sGETDND;

// Unset DND Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
} sUNSETDND;

// CTX(Call Transfer) Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
    char    forwarding_num[TELNO_LEN+1];
    char    call_id[CALLID_LEN];
    char    control_mode[CTRLMODE_LEN+1];       // 0/1
} sSETCTX;

// Get DND Noti. Info Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
} sSETRPU;

// Send SMS Request
typedef struct
{
    int     index;                          // Session[index], must return
    char    subscriber[TELNO_LEN+1];
    char    receiver[MULTIDN_LEN+1];
    char    display_addr[TELNO_LEN+1];
    char    serial_num[SERIALNUM_LEN+1];
    char    text[SMSTEXT_LEN+1];
    char    cp_code[CPCODE_LEN+1];
} sSNDSMS;

// structure between DGM<->SRM (exclude XBUS HEADER..)
#define SRM_MSG_BODY_LEN    348
typedef struct
{
    SAM_HEAD    head;       // SRM use SAM header format
    char        body[SRM_MSG_BODY_LEN];
} sMSGtoSRM;

#define sMSGfromSRM sMSGtoSRM

/*
#define MAX_STRs_CNT        16
#define MAX_STRs_LEN        256
typedef struct
{
    char    cnt;
    char    str[MAX_STRs_CNT][MAX_STRs_LEN+1];
} STRs;

#define ASCII_CR		0x0D
#define ASCII_LF		0x0A
#define ASCII_SP        0x20            // SPACE
*/


/*
 * C2C = Click To Call
 * CID = Caller ID
 * CFA = Call Forwarding
 * DND = Do Not Disturb (play announcement)
 * XTA = Call Transfer
 * RPU = Ring Pick Up
 * SMS = Short Message Service
*/
#define RURI_SET_C2C        0
#define RURI_GET_C2C        1
#define RURI_SET_CID        2
#define RURI_RST_CID        3
#define RURI_GET_CID        4
#define RURI_SET_CFA        5
#define RURI_RST_CFA        6
#define RURI_GET_CFA        7
#define RURI_SET_DND        8
#define RURI_RST_DND        9
#define RURI_GET_DND        10
#define RURI_SET_CTX        11
#define RURI_SET_RPU        12
#define RURI_SEND_SMS       13

#define CODE_200_OK             200
#define CODE_400_BAD_REQUEST    400
#define CODE_404_NOT_FOUND      404

#define CODE_800_SUCCESS        800
#define CODE_802_DB_ERROR       802
#define CODE_815_CONVERSATION   815

#define CODE_HTTP_BODY_ERROR    820

#define OA_SERVICE_KEY     "MMCentrex"      // service key for SCM


// XBUS Message from DGM to SCM
extern  int OA_SendSetC2CRQ_toSCM(int index, sFIELD *field);
extern  int OA_SendSetCIDRQ_toSCM(int index, sFIELD *field);
extern  int OA_SendGetCIDRQ_toSCM(int index, sFIELD *field);
extern  int OA_SendUnsetCIDRQ_toSCM(int index, sFIELD *field);
extern  int OA_SendSetCFARQ_toSCM(int index, sFIELD *field);
extern  int OA_SendGetCFARQ_toSCM(int index, sFIELD *field);
extern  int OA_SendUnsetCFARQ_toSCM(int index, sFIELD *field);
extern  int OA_SendSetDNDRQ_toSCM(int index, sFIELD *field);
extern  int OA_SendGetDNDRQ_toSCM(int index, sFIELD *field);
extern  int OA_SendUnsetDNDRQ_toSCM(int index, sFIELD *field);
//extern  int OA_SendSetCTXRQ_toSCM(int index, sFIELD *field);
extern  int OA_SendSetRPURQ_toSCM(int index, sFIELD *field);

// External Interface (ISMC)
extern  int OA_SendSMSRQ_toISMC(int index, sFIELD *field);

// XBUS Message from SCM to DGM
extern int OA_RecvSetC2CRQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvSetCIDRQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvGetCIDRQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvUnsetCIDRQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvSetCFARQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvGetCFARQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvUnsetCFARQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvSetDNDRQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvGetDNDRQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvUnsetDNDRQ_fromSCM(sMSGfromSCM *rcv);
//extern int OA_RecvSetCTXRQ_fromSCM(sMSGfromSCM *rcv);
extern int OA_RecvSetRPURQ_fromSCM(sMSGfromSCM *rcv);

// XBUS Message from DGM to SRM
extern int OA_SendSetC2CRQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendSetCIDRQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendGetCIDRQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendUnsetCIDRQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendSetCFARQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendGetCFARQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendUnsetCFARQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendSetDNDRQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendGetDNDRQ_toSRM(sMSGfromSCM *rcv);
extern int OA_SendUnsetDNDRQ_toSRM(sMSGfromSCM *rcv);
//extern int OA_SendSetCTXRQ_toSRM(sMSGfromSCM *rcv);
extern  int OA_SendSetCTXRQ_toSRM(int index, sFIELD *field);
extern int OA_SendSetRPURQ_toSRM(sMSGfromSCM *rcv);

extern int OA_SendCommandAck_toSRM(sMSGfromSRM *rcv);

// XBUS Message from SRM to DGM
extern int OA_RecvSetC2CRP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvSetCIDRP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvGetCIDRP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvUnsetCIDRP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvSetCFARP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvGetCFARP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvUnsetCFARP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvSetDNDRP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvGetDNDRP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvUnsetDNDRP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvSetCTXRP_fromSRM(sMSGfromSRM *rcv);
extern int OA_RecvSetRPURP_fromSRM(sMSGfromSRM *rcv);

// HTTP Response Message from DGM to OP(Open Platform)
extern int  OA_SendSetC2CRP_OP(int index, sMSGfromSRM *rcv, char *tr_id);
extern int  OA_SendSetCIDRP_OP(int index, sMSGfromSRM *rcv, char *tr_id);
extern int  OA_SendGetCIDRP_OP(int index, sMSGfromSRM *rcv, char *tr_id);
extern int  OA_SendUnsetCIDRP_OP(int index, sMSGfromSRM *rcv, char *tr_id);
extern int  OA_SendSetCFARP_OP(int index, sMSGfromSRM *rcv);
extern int  OA_SendGetCFARP_OP(int index, sMSGfromSRM *rcv);
extern int  OA_SendUnsetCFARP_OP(int index, sMSGfromSRM *rcv);
extern int  OA_SendSetDNDRP_OP(int index, sMSGfromSRM *rcv);
extern int  OA_SendGetDNDRP_OP(int index, sMSGfromSRM *rcv);
extern int  OA_SendUnsetDNDRP_OP(int index, sMSGfromSRM *rcv);
extern int  OA_SendSetCTXRP_OP(int index, sMSGfromSRM *rcv);
extern int  OA_SendSetRPURP_OP(int index, sMSGfromSRM *rcv);

// HTTP Request Message from DGM to OP(Open Platform)
extern int OA_SendC2CResultRP_OP(sMSGfromSRM *rcv, sENDC2C *data, char *tr_id);
extern int OA_SendCIDNoti_OP(sMSGfromSRM *rcv, sNOTICID *data, char *tr_id);

// extern void logprintf(char nDebugLevel, const char *fmt, ...);
extern void split_string(char *str, int split, STRs *parms);
extern void get_gmt_time(char * sdate, int maxlen);
extern void delete_white_space(char *str);
extern void delete_question_and_space(char *str);
extern void split_const_string(const char *instr, int split, STRs *param);
extern void change_escape_to_ascii(char *str);
extern int  GetIntInStxEtxMsg(char *str, const char *key, int *value);
extern int  GetStrInStxEtxMsg(char *str, const char *key, char *value);

extern void OA_SendHttpError_OP(int index);

extern char g_nHA_State;
extern  OAPI_SESSION	Session[MAX_OAPI_SESSION];

#ifdef SM_MODE

extern  SM_MANAGER		g_SMManager;
#endif

