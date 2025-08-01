/* File Header
 *fsh**************************************************************
 ******************************************************************
 **
 **  FILE : DGM_OA_send.cpp
 **
 ******************************************************************
 ******************************************************************
 BLOCK          : DGM
 SUBSYSTEM      : OMS
 SOR-NAME       : 
 VERSION        : V?.0
 DATE           : 2011/09/27
 AUTHOR         : SEUNG-MO, CHO
 HISTORY        : 
 PROCESS(TASK)  :
 PROCEDURES     : 
 DESCRIPTION    : Send Message to AS(SCM, SRM, ...)
 REMARKS        : Home Centrex Open API
 *end*************************************************************/

#include "DGM_OA_send.h"
#include "DGM_OA_main.h"


#ifdef __APPLE__
#   define OPENPLATFORM_IP         "127.0.0.1"
#else
#   define OPENPLATFORM_IP         "125.152.0.100"      // CMS... 우면 2층
#endif

#define OPENPLATFORM_PORT       8070

#define GLOBAL_ID       "BTAS-TEST-GID"     // imsi...




#define MakeTransactionID_SMS(tr_id, subscriber, index)  sprintf(tr_id, "%sC2C%s%05d", AS_ID, subscriber, index);

#define BODY_SEPARATE_CHAR  '&'
#define BODY_ASSIGN_CHAR    '='

int Parsing_SetCTX_body(sSETCTX *body, sFIELD *field);



void printMsg(char *data, int len)
{
    logout(LOG_LV3 "data[%d]=", len);
    
    for(int i = 0; i < len; i ++)
    {
        if      (data[i] == PARAM_STX)  { printf("<"); }
        else if (data[i] == PARAM_ETX)  { printf(">"); }
        else                            { printf("%c", data[i]); }
    }
    
    logout(LOG_LV3 "\n");
}


#pragma mark -
#pragma mark Send XBUS Message To SRM

#define MakeStringStxEtx(str, buf, a, b) { sprintf(buf, "%s=%c%s%c", a,PARAM_STX, b, PARAM_ETX); strcat(str, buf); }
#define MakeIntStxEtx(str, buf, a, b)    { sprintf(buf, "%s=%c%d%c", a,PARAM_STX, b, PARAM_ETX); strcat(str, buf); }



void Msendsig(unsigned short length, unsigned char to_id, unsigned short msg_id, unsigned char *msg_ptr)
{
    int ret;
    
#ifdef SRP_MODE
    if (g_nHA_State == HA_Active)
    {
#endif
        ret = msendsig(length, to_id, msg_id, (unsigned char*)msg_ptr);
    
        logout(LOG_LV3 "\n----------------------\n");    
        logout(LOG_LV3 "msendsig(): Send Msg to XBUS , LEN = %d, ret = %d!!\n\n", length, ret);
#ifdef SRP_MODE
    }
#endif
    
    char *imsi;
    imsi = (char *)&send;
    for(int i = 0; i < length; i ++)
    {
        printf("%02X ", imsi[i]);
    }
    printf("\n----------------------\n");
    for(int i = 0; i < length; i ++)
    {
        if(isprint(imsi[i])) printf("%c", imsi[i]);
        else printf(".");
    }
    printf("\n----------------------\n");
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : MakeCallID
 * CLASS-NAME     : 
 * PARAMETER      : OUT IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Make Call ID 
 * REMARKS        : (i+AS번호(4자리)+HHMMSS+board(2자리)+channel(5자리)
 **end*******************************************************/
void MakeCallID(char *call_id, int bd, int ch)
{
    time_t  t;
    struct  tm   *tm;
    char    stime[10];
    
    bzero(stime, sizeof(stime));
    tm = localtime(&t);
    strftime(stime, 10, "%H%M%S", tm);
    
    sprintf(call_id, "i%4s%6s%02d%05d", AS_ID, stime, bd, ch);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : GetBoardAndChFromCallID
 * CLASS-NAME     : 
 * PARAMETER      : IN OUT OUT
 * RET. VALUE     : -
 * DESCRIPTION    : Get SRM Board, Ch number form Call_ID
 * REMARKS        : 
 **end*******************************************************/
void GetBoardAndChFromCallID(char *call_id, int *bd, int *ch)
{
    char    asid[10], stime[10], board[10], channel[10];
    
    bzero(board,   sizeof(board));
    bzero(channel, sizeof(channel));
    
    sscanf(call_id, "i%4c%6c%2c%5c", asid, stime, board, channel);
    
    *bd = atoi(board);
    *ch = atoi(channel);
    
    logout(LOG_LV1 "OAPI::GetBoardAndChFromCallID board = %d, ch = %d\n", *bd, *ch);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetCommonMsgField_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN OUT IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
void SetCommonMsgField_toSRM(sMSGfromSCM *rcv, sMSGtoSRM *send, const char *event, int index)
{
    char        buf[256];
    
    bzero(send, sizeof(sMSGtoSRM));
    
    send->head.board     = rcv->header.board;
    send->head.channel   = rcv->header.ch;
    send->head.id        = 0x0300;       // DGM->SRM = 0x0300 (MMCentrex Case)
    send->head.callid    = rand();       // ??
    
    bzero(buf, sizeof(buf));
    
    MakeStringStxEtx(send->body, buf, "svckey", "MMCentrex"); 
    MakeStringStxEtx(send->body, buf, "dp",     "3rd"); 
    MakeIntStxEtx   (send->body, buf, "index",  index); 
    MakeStringStxEtx(send->body, buf, "event",  event);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetC2CRQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send Click To Call Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendSetC2CRQ_toSRM(sMSGfromSCM *rcv)
{
    sSETC2C     *body;
    sMSGtoSRM   send;
    char        buf[256];

    body = (sSETC2C *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.SETC2CRQ", body->index);

    MakeStringStxEtx(send.body, buf, "subscriber",  body->subscriber);    
    MakeStringStxEtx(send.body, buf, "callee",      body->callee);    
    MakeStringStxEtx(send.body, buf, "call_type",   body->call_type);    
    MakeStringStxEtx(send.body, buf, "cp_code",     body->cp_code);    
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendSetC2CRQ_toSRM .. simul OK!!\n\n");
    OA_RecvSetC2CRP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendSetC2CRQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetCIDRQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CID Set Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendSetCIDRQ_toSRM(sMSGfromSCM *rcv)
{
    sSETCID     *body;
    sMSGtoSRM   send;
    char        buf[256];
    
    body = (sSETCID *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.SETCIDRQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",  body->subscriber);    
    MakeStringStxEtx(send.body, buf, "noti_type",   body->noti_type);    
  
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendSetCIDRQ_toSRM .. simul OK!!\n\n");
    OA_RecvSetCIDRP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "OAPI::[SND] SendSetCIDRQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetCIDRQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send Get CID Noti. Info Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendGetCIDRQ_toSRM(sMSGfromSCM *rcv)
{
    sGETCID     *body;
    sMSGtoSRM   send;
    char        buf[256];

    body = (sGETCID *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.GETCIDSTRQ", body->index);

    MakeStringStxEtx(send.body, buf, "subscriber",  body->subscriber);       
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendGetCIDRQ_toSRM .. simul OK!!\n\n");
    OA_RecvGetCIDRP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendGetCIDRQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetCIDRQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send Unset CID Noti. Info Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendUnsetCIDRQ_toSRM(sMSGfromSCM *rcv)
{
    sUNSETCID   *body;
    sMSGtoSRM   send;
    char        buf[256];

    body = (sUNSETCID *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.UNSETCIDRQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",  body->subscriber);       
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendUnsetCIDRQ_toSRM .. simul OK!!\n\n");
    OA_RecvUnsetCIDRP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendUnsetCIDRQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetCFARQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CFA Set Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendSetCFARQ_toSRM(sMSGfromSCM *rcv)
{
    sSETCFA     *body;
    sMSGtoSRM   send;
    char        buf[256];
    
    body = (sSETCFA *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.SETCFARQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",      body->subscriber);    
    MakeStringStxEtx(send.body, buf, "forwarding_num",  body->forwarding_num);    
    MakeStringStxEtx(send.body, buf, "forwarding_type", body->forwarding_type);    
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendSetCFARQ_toSRM .. simul OK!!\n\n");
    OA_RecvSetCFARP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendSetCFARQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetCFARQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send Get CFA Noti. Info Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendGetCFARQ_toSRM(sMSGfromSCM *rcv)
{
    sGETCFA     *body;
    sMSGtoSRM   send;
    char        buf[256];
    
    body = (sGETCFA *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.GETCFASTRQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",  body->subscriber);       
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendGetCFARQ_toSRM .. simul OK!!\n\n");
    OA_RecvGetCFARP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendGetCFARQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetCFARQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send Unset CFA Noti. Info Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendUnsetCFARQ_toSRM(sMSGfromSCM *rcv)
{
    sUNSETCFA   *body;
    sMSGtoSRM   send;
    char        buf[256];

    body = (sUNSETCFA *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.UNGETCFARQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",  body->subscriber);       
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendUnsetCFARQ_toSRM .. simul OK!!\n\n");
    OA_RecvUnsetCFARP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendUnsetCFARQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetDNDRQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send DND Set Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendSetDNDRQ_toSRM(sMSGfromSCM *rcv)
{
    sSETDND     *body;
    sMSGtoSRM   send;
    char        buf[256];

    body = (sSETDND *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.SETDNDRQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",      body->subscriber);    
    MakeStringStxEtx(send.body, buf, "outgoing_type",   body->outgoing_type);       
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendSetDNDRQ_toSRM .. simul OK!!\n\n");
    OA_RecvSetDNDRP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendSetDNDRQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetDNDRQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send Get CID Noti. Info Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendGetDNDRQ_toSRM(sMSGfromSCM *rcv)
{
    sGETDND     *body;
    sMSGtoSRM   send;
    char        buf[256];
    
    body = (sGETDND *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.GETDNDSTRQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",  body->subscriber);       
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendGetDNDRQ_toSRM .. simul OK!!\n\n");
    OA_RecvGetDNDRP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendGetDNDRQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetDNDRQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send Unset DND Info Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendUnsetDNDRQ_toSRM(sMSGfromSCM *rcv)
{
    sUNSETDND   *body;
    sMSGtoSRM   send;
    char        buf[256];
    
    body = (sUNSETDND *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.UNGETDNDRQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",  body->subscriber);       
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendUnsetDNDRQ_toSRM .. simul OK!!\n\n");
    OA_RecvUnsetDNDRP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendUnsetDNDRQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetCTXRQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CTX(Call Transfer) Request From DGM to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendSetCTXRQ_toSRM(int index, sFIELD *field)
{
    sSETCTX     body;
    
    sMSGtoSRM   send;
    sMSGfromSCM rcv;
    char        buf[256];
    
    bzero(&body, sizeof(sSETCTX));
    
    if(!Parsing_SetCTX_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    GetBoardAndChFromCallID(body.call_id, (int *)&rcv.header.board, (int *)&rcv.header.ch);
    
    SetCommonMsgField_toSRM(&rcv, &send, "cmd.SETCTXRQ", index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",      body.subscriber);    
    MakeStringStxEtx(send.body, buf, "forwarding_num",  body.forwarding_num);       
    MakeStringStxEtx(send.body, buf, "call_id",         body.call_id); 
    MakeStringStxEtx(send.body, buf, "control_mode",    body.control_mode); 
    
    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendSetCTXRQ_toSRM .. simul OK!!\n\n");
    OA_RecvSetCTXRP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendSetCTXRQ_toSRM[%d, %d][%s] .. XBUS !!\n\n", send.head.board, send.head.channel, send.body);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv.header.board, 0x6001, (unsigned char*)&send);
#endif
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetRPURQ_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send DND Set Request to SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendSetRPURQ_toSRM(sMSGfromSCM *rcv)
{
    sSETRPU     *body;
    sMSGtoSRM   send;
    char        buf[256];

    body = (sSETRPU *)rcv->userdata;
    SetCommonMsgField_toSRM(rcv, &send, "cmd.SETRPURQ", body->index);
    
    MakeStringStxEtx(send.body, buf, "subscriber",      body->subscriber);    

    printMsg(send.body, strlen(send.body));
    
#ifdef __APPLE__
    sMSGfromSRM imsi;
    logout(LOG_LV3 "===> SND: SendSetRPURQ_toSRM .. simul OK!!\n\n");
    OA_RecvSetRPURP_fromSRM(&imsi);
#else
    logout(LOG_LV3 "===> SND: SendSetRPURQ_toSRM[%d, %d] .. XBUS !!\n\n", send.head.board, send.head.channel);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+rcv->header.board, 0x6001, (unsigned char*)&send);
#endif
    return(TRUE);
}

#pragma mark -
#pragma mark Send XBUS to SRM (ACK Message)
/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendCommandAck_toSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send Ack To SRM
 * REMARKS        : 
 **end*******************************************************/
int OA_SendCommandAck_toSRM(sMSGfromSRM *rcv)
{
    sMSGtoSRM   send;
    char        buf[256];
   
    bzero(&send, sizeof(sMSGtoSRM));
    
    memcpy(&send.head, &rcv->head, sizeof(SAM_HEAD));
    send.head.id = EVENT_EXT_CALL;

    MakeStringStxEtx(send.body, buf, "result", "0");    
    
    printMsg(send.body, strlen(send.body));
    
    logout(LOG_LV3 "===> SND: OA_SendCommandAck_toSRM[%d, %d, 0x%x, %d][%s] .. XBUS !!\n\n", send.head.board, send.head.channel, send.head.id, send.head.callid, send.body);
    Msendsig(sizeof(SAM_HEAD)+strlen(send.body), SRM_00+send.head.board, 0x6001, (unsigned char*)&send);
    return(TRUE);
}


#pragma mark -
#pragma mark Parsing HTTP Body

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_SetC2C_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (SETC2C)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_SetC2C_body(sSETC2C *body, sFIELD *field)
{ 
    char    *str;
    STRs    param, ss2;
 
#ifdef __APPLE__
    char    sample[] = "Subscriber=0234304151&Callee=0316430358&call_type=0&cp_code=12345";
    str = (char *)sample;
#else
    if(field->body == NULL) { return(FALSE); }
    str = field->body;
#endif   // __APPLE__
    
    bzero(&param, sizeof(STRs));
    
//    delete_question_and_space(str);
    split_const_string(str, BODY_SEPARATE_CHAR, &param);

    if(param.cnt != 4) { return(FALSE); }    // SETC2C # of Parameter = 4
 
    for(int i = 0; i < param.cnt; i ++)  
    {
        bzero(&ss2, sizeof(STRs));
        split_string(param.str[i], BODY_ASSIGN_CHAR, &ss2);
        if(ss2.cnt != 2) { return(FALSE); }
        
        if     (!strcasecmp(ss2.str[0], "subscriber"))  { strncpy(body->subscriber, ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "callee"))      { strncpy(body->callee,     ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "call_type"))   { strncpy(body->call_type,  ss2.str[1], CALLTYPE_LEN); }
        else if(!strcasecmp(ss2.str[0], "cp_code"))     { strncpy(body->cp_code ,   ss2.str[1], CPCODE_LEN); }
    }
    
    logout(LOG_LV3 "SETC2C Body: subscriber=%s, callee=%s, call_type=%s, cp_code=%s\n", body->subscriber, body->callee, body->call_type, body->cp_code);
    return(TRUE);
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_SetCID_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (SETC2C)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_SetCID_body(sSETCID *body, sFIELD *field)
{
    char    *str;
    STRs    param, ss2;
    
#ifdef __APPLE__
    char    sample[] = "Subscriber=0234304151&noti_type=1";
    str = (char *)sample;
#else
    if(field->body == NULL) { return(FALSE); }
    str = field->body;
#endif   // __APPLE__
    
    bzero(&param, sizeof(STRs));
    delete_question_and_space(str);

    split_string(str, BODY_SEPARATE_CHAR, &param);
    
    if(param.cnt != 2) { return(FALSE); }    // SETCID # of Parameter = 2
    
    for(int i = 0; i < param.cnt; i ++) 
    {
        bzero(&ss2, sizeof(STRs));

        split_string(param.str[i], BODY_ASSIGN_CHAR, &ss2);
        if(ss2.cnt != 2) { return(FALSE); }
        
        if     (!strcasecmp(ss2.str[0], "subscriber"))  { strncpy(body->subscriber, ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "noti_type"))   { strncpy(body->noti_type,  ss2.str[1], NOTITYPE_LEN); }
    }
    
    logout(LOG_LV3 "SETCID Body: subscriber=%s, noti_type=%s\n", body->subscriber, body->noti_type);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_GetCID_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (GETCID)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_GetCID_body(sGETCID *body, sFIELD *field)
{
    char    *str;
    STRs    param, ss2;
    
#ifdef __APPLE__
    char    sample[] = "Subscriber=0234304151";
    str = (char *)sample;
#else
    if(field->body == NULL) { return(FALSE); }
    str = field->body;
#endif   // __APPLE__
    
    bzero(&param, sizeof(STRs));
    delete_question_and_space(str);

    split_string(str, BODY_SEPARATE_CHAR, &param);

    if(param.cnt != 1) { return(FALSE); }    // GETCID # of Parameter = 1 
    
    for(int i = 0; i < param.cnt; i ++) 
    {
        bzero(&ss2, sizeof(STRs));

        split_string(param.str[i], BODY_ASSIGN_CHAR, &ss2);
        if(ss2.cnt != 2) { return(FALSE); }
        
        if(!strcasecmp(ss2.str[0], "subscriber"))  { strncpy(body->subscriber, ss2.str[1], TELNO_LEN); }
    }
    
    logout(LOG_LV3 "GETCID Body: subscriber=%s\n", body->subscriber);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_UnsetCID_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sUNSETCID)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_UnsetCID_body(sUNSETCID *body, sFIELD *field)
{
    return(Parsing_GetCID_body((sGETCID *)body, field));
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_SetCFA_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (SETCFA)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_SetCFA_body(sSETCFA *body, sFIELD *field)
{
    char    *str;
    STRs    param, ss2;
    
#ifdef __APPLE__
    char    sample[] = "Subscriber=0234304151&forwarding_num=01012345678&forwarding_type=2";
    str = (char *)sample;
#else
    if(field->body == NULL) { return(FALSE); }
    str = field->body;
#endif   // __APPLE__
    
    bzero(&param, sizeof(STRs));
    delete_question_and_space(str);

    split_string(str, BODY_SEPARATE_CHAR, &param);
    
    if(param.cnt != 3) { return(FALSE); }       // SECFA # of Parameter = 3 
    
    for(int i = 0; i < param.cnt; i ++) 
    {
        bzero(&ss2, sizeof(STRs));

        split_string(param.str[i], BODY_ASSIGN_CHAR, &ss2);
        if(ss2.cnt != 2) { return(FALSE); }
        
        if     (!strcasecmp(ss2.str[0], "subscriber"))      { strncpy(body->subscriber,      ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "forwarding_num"))  { strncpy(body->forwarding_num,  ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "forwarding_type")) { strncpy(body->forwarding_type, ss2.str[1], FORWARDTYPE_LEN); }
    }
    
    logout(LOG_LV3 "SETCFA Body: subscriber=%s, forwarding_num=%s, forwarding_type=%s\n", body->subscriber, body->forwarding_num, body->forwarding_type);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_GetCFA_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sGETCFA)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_GetCFA_body(sGETCFA *body, sFIELD *field)
{
    return(Parsing_GetCID_body((sGETCID *)body, field));
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_UnsetCFA_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sUNSETCFA)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_UnsetCFA_body(sUNSETCFA *body, sFIELD *field)
{
    return(Parsing_GetCID_body((sGETCID *)body, field));
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_SetDND_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sSETDND)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_SetDND_body(sSETDND *body, sFIELD *field)
{
    char    *str;
    STRs    param, ss2;
    
#ifdef __APPLE__
    char    sample[] = "Subscriber=0234304151&outgoing_type=2";
    str = (char *)sample;
#else
    if(field->body == NULL) { return(FALSE); }
    str = field->body;
#endif   // __APPLE__
    
    bzero(&param, sizeof(STRs));
    delete_question_and_space(str);

    split_string(str, BODY_SEPARATE_CHAR, &param);
    
    if(param.cnt != 2) { return(FALSE); }       // SETDND # of Parameter = 2 
    
    for(int i = 0; i < param.cnt; i ++) 
    {
        bzero(&ss2, sizeof(STRs));
 
        split_string(param.str[i], BODY_ASSIGN_CHAR, &ss2);
        if(ss2.cnt != 2) { return(FALSE); }
        
        if     (!strcasecmp(ss2.str[0], "subscriber"))    { strncpy(body->subscriber,    ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "outgoing_type")) { strncpy(body->outgoing_type, ss2.str[1], OUTTYPE_LEN); }
    }
    
    logout(LOG_LV3 "SETDND Body: subscriber=%s, outgoing_type=%s\n", body->subscriber, body->outgoing_type);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_GetDND_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sGETDND)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_GetDND_body(sGETDND *body, sFIELD *field)
{
    return(Parsing_GetCID_body((sGETCID *)body, field));
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_UnsetDND_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sUNSETDND)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_UnsetDND_body(sUNSETDND *body, sFIELD *field)
{
    return(Parsing_GetCID_body((sGETCID *)body, field));
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_SetCTX_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sSETDND)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_SetCTX_body(sSETCTX *body, sFIELD *field)
{
    char    *str;
    STRs    param, ss2;
    
#ifdef __APPLE__
    char    sample[] = "Subscriber=0234304151&forwarding_num=01012345678&call_id=1234&control_mode=1";
    str = (char *)sample;
#else
    if(field->body == NULL) { return(FALSE); }
    str = field->body;
#endif   // __APPLE__
    
    bzero(&param, sizeof(STRs));
    delete_question_and_space(str);

    split_string(str, BODY_SEPARATE_CHAR, &param);
    
    if(param.cnt != 4) { return(FALSE); }       // SETCTX # of Parameter = 4 

    for(int i = 0; i < param.cnt; i ++) 
    {
        bzero(&ss2, sizeof(STRs));
        
        split_string(param.str[i], BODY_ASSIGN_CHAR, &ss2);
        if(ss2.cnt != 2) { return(FALSE); }
        
        if     (!strcasecmp(ss2.str[0], "subscriber"))      { strncpy(body->subscriber,     ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "forwarding_num"))  { strncpy(body->forwarding_num, ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "call_id"))         { strncpy(body->call_id,        ss2.str[1], CALLID_LEN); }
        else if(!strcasecmp(ss2.str[0], "control_mode"))    { strncpy(body->control_mode ,  ss2.str[1], CTRLMODE_LEN); }
    }
    
    logout(LOG_LV3 "SETCID Body: subscriber=%s, forwarding_num=%s, call_id=%s, control_mode=%s\n", body->subscriber, body->forwarding_num, body->call_id, body->control_mode);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_SetRPU_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sSETRPU)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_SetRPU_body(sSETRPU *body, sFIELD *field)
{
    return(Parsing_GetCID_body((sGETCID *)body, field));
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : Parsing_SendSMS_body
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Pasing HTTP Body (sSNDSMS)
 * REMARKS        : 
 **end*******************************************************/
int Parsing_SendSMS_body(sSNDSMS *body, sFIELD *field)
{
    char    *str;
    STRs    param, ss2;
    
#ifdef __APPLE__
    char    sample[] = "Subscriber=0234304151&receiver=0251148087&display_address=0212345678&serial_num=1234567890&text==test sms text by smcho!!!&cp_code=12345";
    str = (char *)sample;
#else
    if(field->body == NULL) { return(FALSE); }
    str = field->body;
#endif   // __APPLE__
    
    bzero(&param, sizeof(STRs));
//    delete_question_and_space(str);      // because text body include space...
//    delete_white_space(str);
    split_string(str, BODY_SEPARATE_CHAR, &param);
    
    if(param.cnt != 6) { logout(LOG_ERR "param cnt != 6 (%d)\n", param.cnt); return(FALSE); }       // SETCTX # of Parameter = 6 
    
    for(int i = 0; i < param.cnt; i ++) 
    {
        bzero(&ss2, sizeof(STRs));
        
        split_string(param.str[i], BODY_ASSIGN_CHAR, &ss2);
        if(ss2.cnt != 2) { return(FALSE); }
        
        if     (!strcasecmp(ss2.str[0], "subscriber"))      { strncpy(body->subscriber,     ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "receiver"))        { strncpy(body->receiver,       ss2.str[1], MULTIDN_LEN); }
        else if(!strcasecmp(ss2.str[0], "display_address")) { strncpy(body->display_addr,   ss2.str[1], TELNO_LEN); }
        else if(!strcasecmp(ss2.str[0], "serial_num"))      { strncpy(body->serial_num ,    ss2.str[1], SERIALNUM_LEN); }
        else if(!strcasecmp(ss2.str[0], "text"))            { strncpy(body->text ,          ss2.str[1], SMSTEXT_LEN); }
        else if(!strcasecmp(ss2.str[0], "cp_code"))         { strncpy(body->cp_code ,       ss2.str[1], CPCODE_LEN); }
    }
    
    logout(LOG_LV3 "SNDSMS Body: subscriber=%s, receiver=%s, display_address=%s, serial_num=%s, text=%s, cp_code=%s\n", body->subscriber, body->receiver, body->display_addr, body->serial_num, body->text, body->cp_code);
    
    return(TRUE);
}

#pragma mark -
#pragma mark Send XBUS Message To SCM

#ifdef __APPLE__
int     gIndex;
#endif

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetMsgCommonPart_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : OUT IN IN IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
void SetMsgCommonPart_toSCM(sMSGtoSCM *send_msg, char *subscriber, int ruri, char *body, int len)
{
    bzero(send_msg, sizeof(sMSGtoSCM));
    
    send_msg->header.id = OTHER_ALLOC_REQ;
    
    strncpy((char*)send_msg->header.serviceKey, OA_SERVICE_KEY, MAX_KEY_LEN-1);
    strncpy((char*)send_msg->header.userId, subscriber, TELNO_LEN);
    
    send_msg->header.api_type = ruri;           // messag_type
    memcpy(send_msg->userdata, body, len);      // user data will be returned
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetC2CRQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
int OA_SendSetC2CRQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM   send_msg;
    sSETC2C     body;
    
    bzero(&body, sizeof(sSETC2C));
    
    if(!Parsing_SetC2C_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }

    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_SET_C2C, (char*)&body, sizeof(sSETC2C));
   
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendSetC2CRQ_toSCM... simulation OK[index = %d]\n", gIndex);

    sMSGfromSCM imsi;
    
    OA_RecvSetC2CRQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OAPI::OA_SendSetC2CRQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sSETC2C), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetCIDRQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CID Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendSetCIDRQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sSETCID         body;
    
    bzero(&body, sizeof(sSETCID));
    
    if(!Parsing_SetCID_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_SET_CID, (char*)&body, sizeof(sSETCID));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendSetCIDRQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvSetCIDRQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendSetCIDRQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sSETCID), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetCIDRQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CID Info Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendGetCIDRQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sGETCID         body;
    
    bzero(&body, sizeof(sGETCID));
    
    if(!Parsing_GetCID_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE);  
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_GET_CID, (char*)&body, sizeof(sGETCID));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendGetCIDRQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvGetCIDRQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendGetCIDRQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sGETCID), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetCIDRQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CID Info Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendUnsetCIDRQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sUNSETCID         body;
    
    bzero(&body, sizeof(sUNSETCID));
    
    if(!Parsing_UnsetCID_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_RST_CID, (char*)&body, sizeof(sUNSETCID));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendUnsetCIDRQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvUnsetCIDRQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendUnsetCIDRQ_toSCM Send Message to SCM\n"); 
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sUNSETCID), SCM, SCM_MSG, (unsigned char*)&send_msg);

#endif // __APPLE__ 
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetCFARQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CFA Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendSetCFARQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sSETCFA         body;
    
    bzero(&body, sizeof(sSETCFA));
    
    if(!Parsing_SetCFA_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_SET_CFA, (char*)&body, sizeof(sSETCFA));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendSetCFARQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvSetCFARQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendSetCFARQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sSETCFA), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetCFARQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CFA Info Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendGetCFARQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sGETCFA         body;
    
    bzero(&body, sizeof(sGETCFA));
    
    if(!Parsing_GetCFA_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_GET_CFA, (char*)&body, sizeof(sGETCFA));

#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendGetCFARQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvGetCFARQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendGetCFARQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sGETCFA), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetCFARQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send CID Info Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendUnsetCFARQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sUNSETCFA         body;
    
    bzero(&body, sizeof(sUNSETCFA));
    
    if(!Parsing_UnsetCFA_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_RST_CFA, (char*)&body, sizeof(sUNSETCFA));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendUnsetCFARQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvUnsetCFARQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendUnsetCFARQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sUNSETCFA), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetDNDRQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send DND Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendSetDNDRQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sSETDND         body;
    
    bzero(&body, sizeof(sSETDND));
    
    if(!Parsing_SetDND_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_SET_DND, (char*)&body, sizeof(sSETDND));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendSetDNDRQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvSetDNDRQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendSetDNDRQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sSETDND), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetDNDRQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send DND Info Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendGetDNDRQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sGETDND         body;
    
    bzero(&body, sizeof(sGETDND));
    
    if(!Parsing_GetDND_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_GET_DND, (char*)&body, sizeof(sGETDND));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendGetDNDRQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvGetDNDRQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendGetDNDRQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sGETDND), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetDNDRQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send DND Info Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendUnsetDNDRQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sUNSETDND         body;
    
    bzero(&body, sizeof(sUNSETDND));
    
    if(!Parsing_UnsetDND_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_RST_DND, (char*)&body, sizeof(sUNSETDND));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendUnsetDNDRQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvUnsetDNDRQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendUnsetDNDRQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sUNSETDND), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}



/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetRPURQ_toSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send RPU Request From DGM to SRM
 * REMARKS        : Channel Allocation Request
 **end*******************************************************/
int OA_SendSetRPURQ_toSCM(int index, sFIELD *field)
{
	sMSGtoSCM       send_msg;
    sSETRPU         body;
    
    bzero(&body, sizeof(sSETRPU));
    
    if(!Parsing_SetRPU_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    body.index = index;
    SetMsgCommonPart_toSCM(&send_msg, body.subscriber, RURI_SET_RPU, (char*)&body, sizeof(sSETRPU));
    
#ifdef __APPLE__    
    gIndex = index;
    logout(LOG_LV3 "==> SEND: Send OA_SendSetRPURQ_toSCM... simulation OK[index = %d]\n", gIndex);
    
    sMSGfromSCM imsi;
    
    OA_RecvSetRPURQ_fromSCM(&imsi);
#else
    logout(LOG_LV3 "OA_SendSetRPURQ_toSCM Send Message to SCM\n");
    Msendsig(sizeof(HDR_TO_SCM)+sizeof(sSETRPU), SCM, SCM_MSG, (unsigned char*)&send_msg);
#endif // __APPLE__ 
    return(TRUE);
}

#pragma mark -
#pragma mark Send To ISMC (SMS G/W)
/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSMSRQ_toISMC
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send SMS to ISMC (SMS G/W)
 * REMARKS        : 
 **end*******************************************************/
int OA_SendSMSRQ_toISMC(int index, sFIELD *field)
{
    sSNDSMS     body;
    STRs        param;
    
    bzero(&body, sizeof(body));
    
    if(!Parsing_SendSMS_body(&body, field)) 
    { 
        field->session->result_code = CODE_HTTP_BODY_ERROR;
        return(FALSE); 
    }
    
    delete_white_space(body.receiver);
    split_string(body.receiver, ',', &param);   // multi DN seperator = ','
    
    if(param.cnt != 1)
    {
        logout(LOG_ERR "para.cnt = %d[%s]\n", param.cnt, param.str[0]);
        param.cnt = 1; 
        strcpy(param.str[0], "0251148087");
    }

    for(int i = 0; i < param.cnt; i ++)
    {
        if(g_SMManager.SendMessage_OAPI(body.subscriber, param.str[i], body.display_addr, body.text, body.serial_num) < 0)
        {
            logout(LOG_LV2 "OAPI::SendSMS() Error From=%s, To=%s, Callback=%s\n", body.subscriber, param.str[i], body.display_addr);
        }
    }

    return(TRUE);
}

#pragma mark -
#pragma mark Send HTTP Response To OP (Server Mode)

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpHeader_Common
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Set Common Header Part
 * REMARKS        : default == 400 Bad Request
 **end*******************************************************/
void SetHttpHeader_Common(char *msg, int result_code)
{
    char    sdate[36];
    
    switch(result_code)
    {
        case CODE_200_OK:           sprintf(msg, "HTTP/1.1 200 OK\r\n");            break;
        case CODE_404_NOT_FOUND:    sprintf(msg, "HTTP/1.1 404 Not Found\r\n");     break;
        default:         
        case CODE_400_BAD_REQUEST:  sprintf(msg, "HTTP/1.1 400 Bad Request\r\n");   break;  
    }
    
    get_gmt_time(sdate, 35);
    
    // common-part
    strcat(msg, "Server: Bridgetec-AS/1.0\r\n");
    strcat(msg, "Date: "); strcat(msg, sdate); strcat(msg,"\r\n");
    strcat(msg, "Cache-Control: no-cache, no-store, must-revalidate\r\n");
    strcat(msg, "Pragma: no-cache\r\n");
    strcat(msg, "Content-Type: text/html\r\n");
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_ResultCode
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Set Common Body Part (result,...)
 * REMARKS        : set result_code & result_msg & global_id
 **end*******************************************************/
void SetHttpBody_ResultCode(char *body, int result_code)
{
    switch(result_code)
    {
        case 200: sprintf(body, "result_code=200&result_msg=OK&global_id=%s", GLOBAL_ID); break; 
    }
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_SetC2CRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Set Click to Call Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_SetC2CRP(char *msg, int result_code, char *call_id, char *tr_id)
{
    char    content_len[32];
    char    body[512], body2[128];
    
    SetHttpBody_ResultCode(body, result_code);  // set result_code & result_msg & global_id

    sprintf(body2, "&transaction_id=%s&call_id=%s", tr_id, call_id);
    strcat(body, body2);
    
    sprintf(content_len, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, content_len);   // end of Header
    strcat(msg, "\r\n");        // CRLF
    strcat(msg, body);          // BODY
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_SetCIDRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Set Caller ID Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_SetCIDRP(char *msg, int result_code, char *tr_id)
{
    char    content_len[32];
    char    body[512], body2[128];
    
    SetHttpBody_ResultCode(body, result_code);  // set result_code & result_msg & global_id
    
    sprintf(body2, "&transaction_id=%s", tr_id);
    strcat(body, body2);
    
    sprintf(content_len, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, content_len);   // end of Header
    strcat(msg, "\r\n");        // CRLF
    strcat(msg, body);          // BODY
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_GetCIDRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Set Caller ID Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_GetCIDRP(char *msg, int result_code, char *tr_id, char *result)
{
    char    content_len[32];
    char    body[512], body2[128];
    
    SetHttpBody_ResultCode(body, result_code);  // set result_code & result_msg & global_id
    
    // FIXME: check transaction ID == call ID
    sprintf(body2, "&transaction_id=%s&result=%s", tr_id, result);
    strcat(body, body2);
    
    sprintf(content_len, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, content_len);   // end of Header
    strcat(msg, "\r\n");        // CRLF
    strcat(msg, body);          // BODY
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_UnsetCIDRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Unset Caller ID Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_UnsetCIDRP(char *msg, int result_code, char *tr_id)
{
    char    content_len[32];
    char    body[512], body2[128];
    
    SetHttpBody_ResultCode(body, result_code);  // set result_code & result_msg & global_id
    
    sprintf(body2, "&transaction_id=%s", tr_id);
    strcat(body, body2);
    
    sprintf(content_len, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, content_len);   // end of Header
    strcat(msg, "\r\n");        // CRLF
    strcat(msg, body);          // BODY
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_SetCFARP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Set Call Forward Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_SetCFARP(char *msg, int result_code)
{
    char    content_len[32];
    char    body[512];      // , body2[128];
    
    SetHttpBody_ResultCode(body, result_code);  // set result_code & result_msg & global_id
    
    /*
    sprintf(body2, ",\"transaction_id\":\"%s\"", call_id);
    strcat(body, body2);
    */
    sprintf(content_len, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, content_len);   // end of Header
    strcat(msg, "\r\n");        // CRLF
    strcat(msg, body);          // BODY
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_GetCFARP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Get Call Forward Info. Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_GetCFARP(char *msg, int result_code, char *status, char *forward_num, char *forward_type)
{
    char    content_len[32];
    char    body[512], body2[128];
    
    SetHttpBody_ResultCode(body, result_code);  // set result_code & result_msg & global_id
    
    // FIXME: check transaction ID == call ID
    sprintf(body2, "&status=%s&forward_num=%s&forward_type=%s", status, forward_num, forward_type);
    strcat(body, body2);
    
    sprintf(content_len, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, content_len);   // end of Header
    strcat(msg, "\r\n");        // CRLF
    strcat(msg, body);          // BODY
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_UnsetCIDRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Unset Call Forward Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_UnsetCFARP(char *msg, int result_code)
{
    SetHttpBody_SetCFARP(msg, result_code);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_SetDNDRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Set Do Not Disturb Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_SetDNDRP(char *msg, int result_code)
{
    SetHttpBody_SetCFARP(msg, result_code);         // BODY
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_GetDNDRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Get Do Not Disturb Info. Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_GetDNDRP(char *msg, int result_code, char *status, char *outgoing_type)
{
    char    content_len[32];
    char    body[512], body2[128];
    
    SetHttpBody_ResultCode(body, result_code);  // set result_code & result_msg & global_id
    
    // FIXME: check transaction ID == call ID
    sprintf(body2, "&status=%s&outgoing_type=%s", status, outgoing_type);
    strcat(body, body2);
    
    sprintf(content_len, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, content_len);   // end of Header
    strcat(msg, "\r\n");        // CRLF
    strcat(msg, body);          // BODY
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_UnsetDNDRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Unset Do Not Disturb Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_UnsetDNDRP(char *msg, int result_code)
{
    SetHttpBody_SetCFARP(msg, result_code);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_CTXRP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Call Transfer Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_SetCTXRP(char *msg, int result_code)
{
    SetHttpBody_SetCFARP(msg, result_code);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SetHttpBody_RPURP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Ring Pick Up Result Body Part
 * REMARKS        : 
 **end*******************************************************/
void SetHttpBody_SetRPURP(char *msg, int result_code)
{
    SetHttpBody_SetCFARP(msg, result_code);
}


#define SEND_LOG()  \
{                                                                                                           \
    logout(LOG_LV3 "=========================================\n");                                          \
    logout(LOG_LV3 "[%d] FD = %d, Send [%03d]\n", index, Session[index].fd, Session[index].result_code);    \
    logout(LOG_LV3 "\n%s\n\n", msg);                                                                        \
    logout(LOG_LV3 "=========================================\n");                                          \
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendHttpError_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : NONE
 * DESCRIPTION    : Send HTTP Error Message
 * REMARKS        : API종류와 무관한 경우에 사용 (순수 HTTP Error)
 **end*******************************************************/
void OA_SendHttpError_OP(int index)
{
    char    msg[1024];
    char    body[256];
    char    content_len[64];
    
    SetHttpHeader_Common(msg, Session[index].result_code);
    strcat(msg, "Connection: close\r\n");   // add to header
    
    switch(Session[index].result_code)
    {
        case CODE_404_NOT_FOUND:    sprintf(body, "404 Not Found !!");      break;
        case CODE_400_BAD_REQUEST:  sprintf(body, "400 Bad Request !!");    break;
        default:                    
            sprintf(body, "%03d Undefined Error !!", Session[index].result_code);      
            break;
    }
    
    sprintf(content_len, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, content_len);
    strcat(msg, "\r\n"); 
    strcat(msg, body);
    
    SEND_LOG();
    
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetC2CRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendSetC2CRP_OP(int index, sMSGfromSRM *rcv, char *tr_id)
{
    char    msg[2048];
    char    call_id[32];
    int     result_code;
    
    bzero(msg, sizeof(msg));
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
    
    MakeCallID(call_id, rcv->head.board, rcv->head.channel);

    SetHttpBody_SetC2CRP(msg, result_code, call_id, tr_id);
    
    SEND_LOG();
 
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetCIDRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendSetCIDRP_OP(int index, sMSGfromSRM *rcv, char *tr_id)
{
    char    msg[2048];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
    
    SetHttpBody_SetCIDRP(msg, result_code, tr_id);
    
    SEND_LOG();
   
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetCIDRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendGetCIDRP_OP(int index, sMSGfromSRM *rcv, char *tr_id)
{
    char    msg[2048];
    char    result[4];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
#ifdef __APPLE__
    sprintf(result, "%d", 1);     
#endif
    SetHttpBody_GetCIDRP(msg, result_code, tr_id, result);
    
    SEND_LOG();
 
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetCIDRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendUnsetCIDRP_OP(int index, sMSGfromSRM *rcv, char *tr_id)
{
    char    msg[2048];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
#ifdef __APPLE__
    sprintf(tr_id, "12345678");     
#endif
    SetHttpBody_UnsetCIDRP(msg, result_code, tr_id);
    
    SEND_LOG();

    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}
/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetCFARP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendSetCFARP_OP(int index, sMSGfromSRM *rcv)
{
    char    msg[2048];
    char    call_id[32];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
    SetHttpBody_SetCFARP(msg, result_code);
    
    SEND_LOG();

    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetCFARP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendGetCFARP_OP(int index, sMSGfromSRM *rcv)
{
    char    msg[2048];
//    char    result[4];
    char    status[2];
    char    forward_num[TELNO_LEN+1];
    char    forward_type[FORWARDTYPE_LEN+1];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
#ifdef __APPLE__
    sprintf(status, "%d", 1);  
    sprintf(forward_num, "01012345678");
    sprintf(forward_type, "2");
#endif
    SetHttpBody_GetCFARP(msg, result_code, status, forward_num, forward_type);
    
    SEND_LOG();

    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetCFARP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendUnsetCFARP_OP(int index, sMSGfromSRM *rcv)
{
    char    msg[2048];
    char    transaction_id[16];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
    SetHttpBody_UnsetCFARP(msg, result_code);
    
    SEND_LOG();
 
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetDNDRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendSetDNDRP_OP(int index, sMSGfromSRM *rcv)
{
    char    msg[2048];
    char    call_id[32];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
    SetHttpBody_SetDNDRP(msg, result_code);
    
    SEND_LOG();
 
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendGetDNDRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendGetDNDRP_OP(int index, sMSGfromSRM *rcv)
{
    char    msg[2048];
//    char    result[4];
    char    status[2];
    char    outgoing_type[OUTTYPE_LEN+1];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
#ifdef __APPLE__
    sprintf(status, "1");   
    sprintf(outgoing_type, "3"); 
#endif
    SetHttpBody_GetDNDRP(msg, result_code, status, outgoing_type);
    
    SEND_LOG();
  
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendUnsetDNDRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendUnsetDNDRP_OP(int index, sMSGfromSRM *rcv)
{
    char    msg[2048];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
    SetHttpBody_UnsetDNDRP(msg, result_code);
    
    SEND_LOG();
    
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetCTXRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendSetCTXRP_OP(int index, sMSGfromSRM *rcv)
{
    char    msg[2048];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
    SetHttpBody_SetCTXRP(msg, result_code);
    
    SEND_LOG();

    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSetRPURP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_SendSetRPURP_OP(int index, sMSGfromSRM *rcv)
{
    char    msg[2048];
    int     result_code;
    
    bzero(msg, 2048);
    result_code = CODE_200_OK;
    
    SetHttpHeader_Common(msg, result_code);
    SetHttpBody_SetRPURP(msg, result_code);
    
    SEND_LOG();
 
    TCP_WriteData(Session[index].fd, msg, strlen(msg));
    
    return(TRUE);
}


#pragma mark -
#pragma mark Send HTTP Request To OP (Client Mode)

#define MAX_SEND_BUF_SIZE       2048
#define HTTP_RESPONSE_TIMEOUT   5           // 5 SEC


#define THREAD_EXIT(a)  { close(a); pthread_exit((void*)-1); }

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : SendHttpMsgToOP_CM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Send HTTP Message To Open Platform (Client Mode)
 * REMARKS        : HTTP Client mode
 **end*******************************************************/
void *SendHttpMsgToOP_CM(void *arg)
{
    char    *msg;
    int     sockfd, len, ret;
    char    rdata[MAX_SEND_BUF_SIZE];
    struct  timeval timeout;
    fd_set  readmask;
    
    msg = (char *)arg;
    
    // Send HTTP Message
    
    if((sockfd = TCP_MakeClient((char *)OPENPLATFORM_IP, OPENPLATFORM_PORT)) <= 0)
    {
        logout(LOG_ERR "Error TCP_MakeClient [%d, %s]\n", errno, strerror(errno));
        pthread_exit((void*)-1);
    }
    
    len = strlen(msg);
    if(TCP_WriteData(sockfd, msg, len) != len)
    {
        logout(LOG_ERR "Error TCP_WriteData %d\n", __LINE__);
        
        close(sockfd);
        pthread_exit((void*)-1);
    }
    
    // Read Response
    FD_ZERO(&readmask);
    FD_SET(sockfd, &readmask);
    
    timeout.tv_sec  = HTTP_RESPONSE_TIMEOUT;        // 5 SEC
    timeout.tv_usec = 0;
    
    if((ret = select(sockfd+1, &readmask, (fd_set *) 0, (fd_set *) 0, &timeout)) <= 0)
    {
        if(ret == 0) { logout(LOG_LV1 "Selet Timeout\n");         }
        else         { logout(LOG_LV1 "Error select return = %d\n", ret); }
        
        THREAD_EXIT(sockfd);
    }
    
    if(FD_ISSET(sockfd, &readmask))
    {
        if((len = read(sockfd, rdata, MAX_SEND_BUF_SIZE-1)) <= 0)
        {
            logout(LOG_LV1 "read error len = %d\n", len);
            THREAD_EXIT(sockfd);
        }
#ifdef __APPLE__
        logout(LOG_LV3 "======================================\n");
        logout(LOG_LV3 "Receive Response From OP Len = %d\n", len);
        logout(LOG_LV3 "\n%s\n", rdata);
        logout(LOG_LV3 "======================================\n");
#endif
//        ReceiveResponseFromOP(len, rdata);
    }
    
    THREAD_EXIT(sockfd);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : MakeHttpGetHeaderRequestLine
 * CLASS-NAME     : 
 * PARAMETER      : INOUT IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Make Request Line
 * REMARKS        : HTTP Client mode (GET Mode)
 **end*******************************************************/
void MakeHttpGetHeaderRequestLine(char *header, const char *api_type, char *tr_id, char *ruri)
{
    // api_type: Deferred = "defres", Regist_Notify = "cbres"
    sprintf(header,"GET /%s/%s/%s?response=%s HTTP/1.1\r\n", api_type, GLOBAL_ID, tr_id, ruri);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : MakeHttpPostHeaderRequestLine
 * CLASS-NAME     : 
 * PARAMETER      : INOUT IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Make Request Line
 * REMARKS        : HTTP Client mode (POST Mode)
 **end*******************************************************/
void MakeHttpPostHeaderRequestLine(char *header, const char *api_type, char *tr_id)
{
    // api_type: Deferred = "defres", Regist_Notify = "cbres"
    sprintf(header,"POST /%s/%s/%s HTTP/1.1\r\n", api_type, GLOBAL_ID, tr_id);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : MakeHttpClientHeaderCommonPart
 * CLASS-NAME     : 
 * PARAMETER      : INOUT
 * RET. VALUE     : -
 * DESCRIPTION    : Add HTTP Client Common Header
 * REMARKS        : HTTP Client mode
 **end*******************************************************/
void MakeHttpClientHeaderCommonPart(char *header)
{
    strcat(header, "Host: 127.0.0.1\r\n");
    strcat(header, "Connection: keep-alive\r\n");
    strcat(header, "User-Agent: Bridgetec-AS/1.0\r\n");
    strcat(header, "Accept: text/*\r\n");
    strcat(header, "Accept-Language: ko-kr\r\n");
    strcat(header, "Accept-Encoding: gzip\r\n");
    strcat(header, "Connection: close\r\n");       // or keep-alive ??
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : MakeHttpPostBodyAndSend
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : Add Http Post Body and Send to OP
 * REMARKS        : HTTP Client mode
 **end*******************************************************/
void MakeHttpPostBodyAndSend(char *msg, char *body)
{
    pthread_t   tid;
    char        clen[MAX_CLEN_LEN+1];
    
    sprintf(clen, "Content-Length: %d\r\n", (int)strlen(body));
    
    strcat(msg, clen);      // content length.. end of header
    strcat(msg, "\r\n");    // CRLF
    strcat(msg, body);      // BODY
    
    pthread_create(&tid, NULL, SendHttpMsgToOP_CM, (void *)&msg);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendC2CResultRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Click To Call End Report (HTTP POST)
 * REMARKS        : Deferred type... 
 *                : callback url = /ip addr/defers/global_id/tr_id
 **end*******************************************************/
int OA_SendC2CResultRP_OP(sMSGfromSRM *rcv, sENDC2C *data, char *tr_id)
{
    char    msg[MAX_SEND_BUF_SIZE];
    char    body[MAX_BODY_LEN+1];
    char    call_id[CALLID_LEN+1];

    logout(LOG_LV1 "OA::OA_SendC2CResultRP_OP(%d, %d)!!!!\n", rcv->head.board, rcv->head.channel);
    
    MakeHttpPostHeaderRequestLine(msg, "defers", tr_id);
    MakeHttpClientHeaderCommonPart(msg);
    
    MakeCallID(call_id, rcv->head.board, rcv->head.channel);
    
#ifdef __APPLE__
    sprintf(body, "call_id=%s&subscriber=%s&callee=%s&result=%s&transaction_id=%s", 
            call_id, "0234304114", "01012345678", "1", "12345");
#else
    // call_id, subscriber, callee, result, transaction_id
    sprintf(body,"call_id=%s&subscriber=%s&callee=%s&result=%s&transaction_id=%s", 
            call_id, data->subscriber, data->callee, data->result, tr_id);
#endif
    
    MakeHttpPostBodyAndSend(msg, body);

    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendCIDNoti_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : CID Notification (HTTP POST)
 * REMARKS        : Regist-Notify type
 *                : callback url = /ip addr/cbres/global_id/tr_id
 **end*******************************************************/
int OA_SendCIDNoti_OP(sMSGfromSRM *rcv, sNOTICID *data, char *tr_id)
{
    char    msg[MAX_SEND_BUF_SIZE];
    char    body[MAX_BODY_LEN+1];
    char    call_id[CALLID_LEN+1];
    
    logout(LOG_LV1 "OA::OA_SendCIDNoti_OP(%d, %d)!!!!\n", rcv->head.board, rcv->head.channel);
    
    MakeHttpPostHeaderRequestLine(msg, "cbres", tr_id);
    MakeHttpClientHeaderCommonPart(msg);
    
    MakeCallID(call_id, rcv->head.board, rcv->head.channel);
    
    // call_id, subscriber, callee, result
    sprintf(body,"event_type=%s&call_id=%s&subscriber=%s&caller=%s&call_type=%s&cause=%s", 
            "normal", call_id, data->subscriber, data->caller, data->call_type, data->cause);

    MakeHttpPostBodyAndSend(msg, body);
    
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_SendSMSResultRP_OP
 * CLASS-NAME     : 
 * PARAMETER      : IN IN IN
 * RET. VALUE     : -
 * DESCRIPTION    : SMS Send Result Report (HTTP POST) 
 * REMARKS        : Regist-Notify type... (SMS DELEVER_ACK 수신시 전송)
 *                : callback url = /ip addr/cbres/global_id/tr_id
 **end*******************************************************/
int OA_SendSMSResultRP_OP(char *tr_id, char *oapiSN, char *to)
{
    char    msg[MAX_SEND_BUF_SIZE];
    char    body[MAX_BODY_LEN+1];

    logout(LOG_LV1 "OA::OA_SendSMSResultRP_OP(%s, %s, %s)!!!!\n", tr_id, oapiSN, to);
    
    MakeHttpPostHeaderRequestLine(msg, "cbres", tr_id);
    MakeHttpClientHeaderCommonPart(msg);
    
    sprintf(body, "transaction_id=%s&event_id=%s&serial_num=%s&receiver=%s&result=1", tr_id, "0000", oapiSN, to);
    
    MakeHttpPostBodyAndSend(msg, body);
    return(TRUE);
}





