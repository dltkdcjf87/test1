#include <vector>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <iconv.h> 
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#include "xref.h"
#include "srm_msg.h"
#include "vn_manager.h"
#include "rn_manager.h"
#include "sm_manager.h"
#include "rg_manager.h"
#include "libthread.h"
#include "libnet.h"
#include "sh_manager.h"
#include "sh_CER.h"
#include "sh_UDR.h"
#include "sh_UDA.h"

#ifndef __DGM_MAIN_HEADER__
#define __DGM_MAIN_HEADER__

using namespace std;

#ifdef __cplusplus
extern "C" {
extern int send_iphone_msg(int type, char* temp_cid, int channelid, int boardid, int asid, char* temp_token, int cause);
#endif

/*****************************************************
* 
* Definition for DGM
*
*****************************************************/
#define MAX_BUFFER_SIZE 4096

#define SELECT_COUNT    99

#define RETURN_HOLD     9999
#define RETURN_SUCCESS  0
#define RETURN_ERROR    -1

#define ROLE_CONFIG_FILE "/home/mcpas/cfg/role.def"
#define DGM_CONFIG_FILE "/home/mcpas/cfg/OMS%d/dgm.cfg"
#define DGM_LOGFILE_FORMAT "/home/mcpas/log/dgm/dgm_%04d%02d%02d.txt"

#ifdef KTCARD_MODE
#define KTCARD_CDRFILE_KJ_FORMAT "/home/mcpas/mqueue/ktcard_queue/SLKAJA1700200%04d%02d%02d%03d"
#define KTCARD_CDRFILE_KY_FORMAT "/home/mcpas/mqueue/ktcard_queue/SLKAYA1700200%04d%02d%02d%03d"
#endif

enum { thread_Wait, thread_Recv1, thread_Recv2, thread_Req, thread_Quit };

const char STATE_STRING[5][8] =
        { "WAIT", "RECV1", "RECV2", "REQUEST", "QUIT" };

void logprintHex(char logLevel, char *buf, int cnt, char *info);
void logprintf(char nDebugLevel, char *fmt, ...);
void closeDGM(int option);
void external_if_send_sql(unsigned int cmd, int ext_type, char *name, char *ip, int port, unsigned int nStatus, char *desc); //20230518 sangchul
void send_sql(char* strSQL);

#ifdef OAMSV5_MODE
extern char            g_strINGW_IP[32];
int SEND_AlarmV2(int type, int cmd_no, int xbusId, int alarmId, int indexId, int alarmFlag, int commentCnt, const char comments[][64]);
#endif

//#define DGM_PORT    5100	//VoIP
#define DGM_PORT    5101	//BcN

#define MAX_ADDR_LEN		16
#define MAX_USERID_LEN		64
#define HOSTADDR_LEN		64

#define DGM_HDR_LEN         sizeof(DGM_HDR)

#define DGM_MAX_LEN         2032
#define DGM_DATA_LEN        (DGM_MAX_LEN - DGM_HDR_LEN)

/*****************************************************
 *
 * Structure for SRM
 *
 *****************************************************/

typedef struct _SRM_USER_AUTH_REQ {
	unsigned short board;
	unsigned short channel;
	unsigned short id;
	unsigned char svckey;
	unsigned char userid[30];
} SRM_USER_AUTH_REQ;

typedef struct _SRM_USER_AUTH_RESP {
	unsigned short board;
	unsigned short channel;
	unsigned short id;
	unsigned char svckey;
	unsigned char userid[30];
	unsigned char result;
} SRM_USER_AUTH_RESP;

#define SCM_POST_URL "/ScmPolicy/ScmPolicy"
#define SCM_HOST "147.6.75.143"
#define SCM_PORT "9000"
#define SCM_PORT_INT 9000
#define SCM_URN "urn:ScmPolicy/wsdl"

const char SOAP_USER_AUTH_HEADER[256] = 
"POST %s HTTP/1.0\r\n\
Host: %s:%s\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
Content-Length: %d\r\n\
SOAPAction: \"\"\r\n\r\n";

const char SOAP_USER_AUTH_CONTENT[1024] = 
"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\
<SOAP-ENV:Envelope\
 xmlns:SOAP-ENV=\"http://schemas.xmlsoap.org/soap/envelope/\"\
 xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"\
 xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\">\
<SOAP-ENV:Body>\
<ns1:requestSCM xmlns:ns1=\"%s\" SOAP-ENV:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\">\
<String_1 xsi:type=\"xsd:string\">\
&lt;?xml version=&apos;1.0&apos; encoding=&apos;euc-kr&apos;?&gt;\
&lt;scmcode&gt;&lt;name&gt;ReqFindServiceDN&lt;/name&gt;&lt;type&gt;Request&lt;/type&gt;&lt;date&gt;%s&lt;/date&gt;\
&lt;scmelement&gt;&lt;eid&gt;dn&lt;/eid&gt;&lt;name&gt;dn&lt;/name&gt;&lt;value&gt;%s&lt;/value&gt;&lt;/scmelement&gt;\
&lt;scmelement&gt;&lt;eid&gt;serviceid&lt;/eid&gt;&lt;name&gt;serviceid&lt;/name&gt;&lt;value&gt;%d&lt;/value&gt;&lt;/scmelement&gt;\
&lt;/scmcode&gt;\
</String_1>\
</ns1:requestSCM>\
</SOAP-ENV:Body>\
</SOAP-ENV:Envelope>";

const char SOAP_USER_AUTH_RESPONSE[64] = "&lt;type&gt;Response&lt;/type&gt;";
const char SOAP_USER_AUTH_EXCEPTION[64] = "&lt;type&gt;Exception&lt;/type&gt;";

const char SOAP_SCP_RINGID[64] = "<RingID xsi:type=\"xsd:string\">";
const char SOAP_SCP_RESULT[64] = "<resultCode xsi:type=\"xsd:string\">";
const char SOAP_SCP_RINGID_END[64] = "</RingID>";
const char SOAP_SCP_RESULT_END[64] = "</resultCode>";

const char SOAP_CONF_ERROR[64] = "&lt;errorCode&gt;";
const char SOAP_CONF_ERROR_END[64] = "&lt;/errorCode&gt;";

const char SOAP_MM7_ERROR[24] = "<StatusCode>";
const char SOAP_MM7_ERROR_END[24] = "</StatusCode>";

const char SOAP_HDH_PNUM[64] = "<PNUM xsi:type=\"xsd:string\">";
const char SOAP_HDH_PNUM_END[24] = "</PNUM>";
const char SOAP_HDH_KORURL[64] = "<KORURL xsi:type=\"xsd:string\">";
const char SOAP_HDH_KORURL_END[24] = "</KORURL>";
const char SOAP_HDH_ITEM[64] = "<item xsi:type=\"tns:SITEM3\">";
const char SOAP_HDH_ITEM_END[24] = "</item>";
const char SOAP_HDH_ITEM5[64] = "<item xsi:type=\"tns:SITEM5\">";
const char SOAP_HDH_ITEM5_END[24] = "</item>";
const char SOAP_HDH_COUNT[64] = "<TOTAL_CNT xsi:type=\"xsd:string\">";
const char SOAP_HDH_COUNT_END[24] = "</TOTAL_CNT>";
const char SOAP_HDH_RESULT_COUNT[64] = "<RESULT_CNT xsi:type=\"xsd:string\">";
const char SOAP_HDH_RESULT_COUNT_END[24] = "</RESULT_CNT>";
const char SOAP_HDH_PAGE[64] = "<PAGE xsi:type=\"xsd:string\">";
const char SOAP_HDH_PAGE_END[24] = "</PAGE>";
const char SOAP_HDH_RESULT[64] = "<MSG_CODE xsi:type=\"xsd:string\">";
const char SOAP_HDH_RESULT_END[24] = "</MSG_CODE>";
const char SOAP_HDH_DONG[64] = "<DONG_NM xsi:type=\"xsd:string\">";
const char SOAP_HDH_DONG_END[24] = "</DONG_NM>";
//add by sungho, *1002 search -> response add pnum
const char SOAP_HDH_TELNUM[64] = "<PNUM xsi:type=\"xsd:string\">";
const char SOAP_HDH_TELNUM_END[24] = "</PNUM>";

const char PS_SVC_FLAG[16] = "r:svc_flag";
const char PS_CF_NO[16] = "r:CF_no";
const char PS_MENT_ID[16] = "r:ment_id";

//add by godrm. @2009-12-18
//MMRI Location Service
const char SOAP_MMRI_RESULT[64] = "<msg code=";
const char SOAP_MMRI_COLLECT[64] = "<C>";
const char SOAP_MMRI_COLLECT_END[24] = "</C>";
//MMRI Weather service
const char SOAP_MMRI_WEATHER[64] = "ns1=\"http://homehub.service\">";
const char SOAP_MMRI_WEATHER_END[64] = "</ns1:LIFE_WEATHERReturn>";
//MTRG service
const char STR_LOCDONG_BEGIN[64] = { "<locDong>" };
const char STR_LOCDONG_END[24] = { "</locDong>" };
const char STR_RC_BEGIN[64] = { "<rc>" };
const char STR_RC_END[24] = { "</rc>" };
const char STR_RCMSG_BEGIN[64] = { "<rcmsg>" };
const char STR_RCMSG_END[24] = { "</rcmsg>" };
//IPHONE service
const char STR_IPHONE_RC_BEGIN[64] = { "<resultCode xsi:type=\"xsd:string\">" };
const char STR_IPHONE_RC_END[64] = { "</resultCode>" };
const char STR_IPHONE_MSG_BEGIN[64] = { "<resultMsg xsi:type=\"xsd:string\">" };
const char STR_IPHONE_MSG_END[64] = { "</resultMsg>" };
//Encoding table
static const char MimeBase64[] = {
	'A','B','C','D','E','F','G','H',
	'I','J','K','L','M','N','O','P',
	'Q','R','S','T','U','V','W','X',
	'Y','Z','a','b','c','d','e','f',
	'g','h','i','j','k','l','m','n',
	'o','p','q','r','s','t','u','v',
	'w','x','y','z','0','1','2','3',
	'4','5','6','7','8','9','+','/'
};



//Decoding table
static int DecodeMimeBase64[256] = {
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //00-0F
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //10-1F
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63, //20-2F
	52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-1,-1,-1, //30-3F
	-1,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,           //40-4F
	15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1, //50-5F
	-1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40, //60-6F
	41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1, //70-7F
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //80-8F
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //90-9F
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //A0-AF
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //B0-BF
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //C0-CF
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //D0-DF
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //E0-EF
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, //F0-FF
};



/*****************************************************
 *
 * Structure for DGM
 *
 *****************************************************/
typedef struct _DGM_HDR {
    short   len;
    unsigned short   msgId;
    int     sockFd;
    int     threadId;
    unsigned short  relay_ToId;
    unsigned short  relay_MsgId;
} DGM_HDR;

typedef struct _DGM_MSG {
    DGM_HDR         hdr;
    char   param[DGM_DATA_LEN];
} DGM_MSG;

typedef struct _V3PCC_MSG {
	DGM_HDR		hdr;
	char		caller_no[30];
	char		callee_no[30];
	char		caller_cid[30];
	char		callee_cid[30];
	char		charge_type[16];
	char		max_length[16];
	char		cp_id[30];
	char		cp_regid[30];
} V3PCC_MSG;

typedef struct _CLICKSVC_MSG {
	DGM_HDR		hdr;
	char		req_id[10];
	char		req_addr[128];
	char		media_type;
	char		charge_type;
	char		terminal_type;
	char		caller_no[32];
	char		callee_no1[32];
	char		callee_no2[32];
	char		callee_no3[32];
	char		callee_no4[32];
	char		callee_no5[32];
	char		callee_no6[32];
	char		callee_no7[32];
	char		callee_no8[32];
} CLICKSVC_MSG;

typedef struct _IPHONE_AUTH_SMS {
        DGM_HDR         hdr;
        char            soip_no[11];
	char		iphone_no[11];
        char            auth_key[6];
} IPHONE_AUTH_SMS;

typedef struct _NOTY_MSG {
	DGM_HDR		hdr;
	char		caller_no[30];
	char		callee_no[30];
	char		transfer_no[30];
	char		message[128];
} NOTY_MSG;

typedef struct _BGAME_MSG {
	DGM_HDR		hdr;
	char		service;
	char		phone_no1[24];
	char		phone_no2[24];
	char		bill_no[24];
} BGAME_MSG;

#define SCM_MSG 0x0101
#define OTHER_ALLOC_REQ 0x1006
#define OTHER_ALLOC_RESP 0x1007

typedef struct _SCM_HEADER {
	unsigned short id;
	unsigned char response;
	unsigned char reason;
} SCM_HEADER;

typedef struct _OTHER_ALLOC_REQ {
	SCM_HEADER	hdr;
    unsigned char   serviceKey[MAX_KEY_LEN];
    unsigned char   userId[MAX_USERID_LEN];
    unsigned char   dp[4];
    unsigned char   userdata[364];
} OTHERALLOCREQ;

#define SPYALLOCREQ_HDR_LEN     sizeof(SPYALLOCREQ) - MAX_USERID_LEN
    
typedef struct _OTHER_ALLOC_RESP {
	SCM_HEADER	hdr;
    unsigned char   board;
    unsigned short  ch;
    unsigned char   callType;
    unsigned short  reserved;
    unsigned char   serviceKey[MAX_KEY_LEN];
    unsigned char   userId[MAX_USERID_LEN];
    unsigned char   dp[4];
    unsigned char   userdata[364];                                                                        
} OTHERALLOCRESP;

typedef struct _cmim_packet
{
	unsigned long type;
	unsigned char data[1024];
} CMIM_PACKET;

// 
//*********** Define for the request version information from SGM ************/
//
#define SGM_STAT_MSG_ID 0xD004
#define SGM_MSG_ID  0xD005
#define SGM_ORCL_MSG_ID 0xD006

#define SGM_VER_INFO_REQ_ID  0x0001
#define SGM_VER_INFO_RESP_ID 0x0002
 
typedef struct {
	unsigned int nID;
	unsigned int reserved1;
	unsigned int reserved2;
} SGM_HEAD;
 
typedef struct {
	unsigned int module_code;
	unsigned char cMajor;
	unsigned char cMinor;
	unsigned char cMicro;
	unsigned char reserved1;
	char szUpdateDate[16]; //YYYYMMDD
	char szUpdateOwner[16]; //chiwoo
	char szDescription[32];
} SGM_MODULE_VERSION_INFO;

typedef struct {
	SGM_HEAD head;
	SGM_MODULE_VERSION_INFO version_info;
} DGM_VERSION;

/* rstflag */
#define STS_SEND_NOT_RST    0x00	/* 통계 자료만 전송, 초기화 안함 */
#define STS_SEND_RST        0x01	/* 통계 자료 전송후 초기화 */
#define STS_RST             0x02	/* 통계 자료 초기화 */
#define STS_RESULT          0x03	/* 통계 자료임을 OGM에게 알려줌 */

typedef struct _STS_HDR {
	unsigned short  len;
	unsigned char   rstFlag;
	unsigned char   reserv;
} STS_HDR;

#define STS_MSG_LEN     2048
#define STS_HDR_LEN     sizeof(STS_HDR)
#define STS_DATA_LEN    (STS_MSG_LEN - STS_HDR_LEN)

typedef struct _STS_MSG 
{
	STS_HDR     hdr;
	unsigned char   param[STS_DATA_LEN];
} STS_MSG;

typedef struct _DGM_STS 
{
	STS_HDR	hdr;
	int Bind_Req;
	int Bind_Success;
	int Bind_Fail;
	int Deliver_Req;
	int Deliver_Success;
	int Deliver_Fail;
	int Report_Success;
	int Report_Invalid;
	int Report_Poweroff;
	int Report_Hidden;
	int Report_TermFull;
	int Report_Etc;
	int RingId_Req;
	int RingId_Success;
	int RingId_Fail;
} DGM_STS;

#define DGM_STS_LEN sizeof(DGM_STS)
#define DGM_VERSION_LEN sizeof(DGM_VERSION)

#ifdef __cplusplus
}
#endif

#endif  //__EDBM_HEADER__
