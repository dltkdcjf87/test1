
enum {
	SM_BIND =0, SM_BIND_ACK,
	SM_DELIVER, SM_DELIVER_ACK,
	SM_REPORT, SM_REPORT_ACK,
	SM_ALIVE, SM_ALIVE_ACK,
};

enum {
	smE_OK = 0x00, smE_SYSFAIL, smE_AUTH_FAIL, smE_FORMAT_ERR, smE_NOT_BIND, //0~4
	smE_NO_DESTIN, smE_SENT, smE_INVALIDDST, smE_POWEROFF, smE_HIDDEN, //5~9
	smE_TERFULL, smE_ETC, smE_CNTOVER, smE_PORTEDOUT, smE_NPDB_SYNC,  //10~14
	smE_RETRYFAIL //15
};

typedef struct _ISMC_HDR
{
	char MSGTYPE[4];
	char MSGLEN[4];
} ISMC_HDR;

typedef struct _ISMC_BIND
{
	ISMC_HDR HDR;
	char ID[16];
	char PWD[16];
} ISMC_BIND;

typedef struct _ISMC_BIND_ACK
{
	ISMC_HDR HDR;
	char RESULT[4];
	char PREFIX[16];
} ISMC_BIND_ACK;

typedef struct _ISMC_DELIVER
{
	ISMC_HDR HDR;
	char TID[4];
	char ORGADDR[32];
	char DSTADDR[32];
	char CALLBACK[32];
	char TEXT[200];
	char SN[10];
} ISMC_DELIVER;

typedef struct _ISMC_DELIVER_ACK
{
	ISMC_HDR HDR;
	char RESULT[4];
	char ORGADDR[32];
	char DSTADDR[32];
	char SN[10];
} ISMC_DELIVER_ACK;

typedef struct _ISMC_REPORT
{
	ISMC_HDR HDR;
	char RESULT[4];
	char ORGADDR[32];
	char DSTADDR[32];
	char SN[10];
	char DELIVERTIME[14];
} ISMC_REPORT;

typedef struct _ISMC_REPORT_ACK
{
	ISMC_HDR HDR;
	char RESULT[4];
} ISMC_REPORT_ACK;

