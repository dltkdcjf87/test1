#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <queue>
#include <unistd.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <netinet/in.h>

#include "cc_msgs.h"
#include "libnet.h"
#include "srm_msg.h"

/*
#ifndef SRM_MSG_ID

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

#endif
*/

#ifndef EVENT_EXT_CALL
#define EVENT_EXT_CALL 0x2208
#endif


int InitCCMgr(void);
int InitializeSocket(char *ip, unsigned int port);
int send_iphone_msg(int type, char* temp_cid, int channelid, int boardid, int asid, char* temp_token, int cause);
int AuthCheckCard(int bd, int ch, char *card_no, char *exp_date, char *jumin_no, char *card_type, char *cdr_key, char *dbinfo0);
int	ApprCheckCard(int bd, int ch, char *card_no, char *exp_date, char *jumin_no, char *card_type, char *amount, char *cdr_key, char *pin_no, char *pin_exp, char* pin_recharge, char* ani);

