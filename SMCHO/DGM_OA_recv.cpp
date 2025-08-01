/* File Header
 *fsh**************************************************************
 ******************************************************************
 **
 **  FILE : DGM_OA_recv.cpp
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
 DESCRIPTION    : receive message from AS(SCM, SRM, ...)
 REMARKS        : Home Centrex Open API
 *end*************************************************************/

#include "DGM_main.h"
#include "DGM_OA_main.h"
#include "DGM_OA_recv.h"

#ifdef __APPLE__
extern  int gIndex;
#endif

#pragma mark -
#pragma mark Response Messages From SRM (XBUS)

#define MakeTransactionID_C2C(tr_id, subscriber, bd, ch) sprintf(tr_id, "%sC2C%s%02d%05d", AS_ID, subscriber, bd, ch);
#define MakeTransactionID_CID(tr_id, subscriber)         sprintf(tr_id, "%sC2C%s", AS_ID, subscriber);
#define MakeTransactionID_SMS(tr_id, subscriber, index)  sprintf(tr_id, "%sC2C%s%05d", AS_ID, subscriber, index);

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetC2CRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvSetC2CRP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;
    char    subscriber[TELNO_LEN+1];
    char    tr_id[TRANSACTIONID_LEN+1];

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvSetC2CRP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=",      &index)     == FALSE) { return(FALSE); }
#endif
    if(GetStrInStxEtxMsg(rcv->body, "subscriber=", subscriber) == FALSE) { return(FALSE); }
               
    MakeTransactionID_C2C(tr_id, subscriber, rcv->head.board, rcv->head.channel);
    
    OA_SendSetC2CRP_OP(index, rcv, tr_id);       // send response to Open Platform
    
#ifdef __APPLE__
    sMSGfromSRM imsi1;
    sENDC2C     imsi2;
    
    sleep(1);
    OA_SendC2CResultRP_OP(&imsi1, &imsi2, tr_id);
#endif
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvFailC2CRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive Click to Call Fail Report from SRM
 * REMARKS        : send ACK(SRM request message)
 **end*******************************************************/
int OA_RecvFailC2CRP_fromSRM(sMSGfromSRM *rcv)
{
    sENDC2C data;
    char    tr_id[TRANSACTIONID_LEN+1];
    char    CallType[CALLTYPE_LEN+1];
    char    Result[RESULT_LEN+1];
    
    if(GetIntInStxEtxMsg(rcv->body, "index=",       &data.index)     == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "subscriber=",  data.subscriber) == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "callee=",      data.callee)     == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "call_type=",   CallType)        == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "result=",      Result)          == FALSE) { return(FALSE); }
    
    data.call_type = atoi(CallType);
    data.result    = atoi(Result);
    MakeTransactionID_C2C(tr_id, data.subscriber, rcv->head.board, rcv->head.channel);
    
    OA_SendC2CResultRP_OP(rcv, &data, tr_id);       // send to Open Platform HTTP Response
    
    //  FIXME:  OA_InsertC2CFailLog(data, call_id);    // Insert Error Log
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvStartC2CRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive Click to Call Start Report from SRM
 * REMARKS        : send ACK(SRM request message)
 **end*******************************************************/
int OA_RecvStartC2CRP_fromSRM(sMSGfromSRM *rcv)
{
    sENDC2C data;
    char    tr_id[TRANSACTIONID_LEN+1];
    char    CallType[CALLTYPE_LEN+1];
    
    if(GetIntInStxEtxMsg(rcv->body, "index=",       &data.index)     == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "subscriber=",  data.subscriber) == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "callee=",      data.callee)     == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "call_type=",   CallType)        == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "start_time=",  data.start_time) == FALSE) { return(FALSE); }
    
    data.call_type = atoi(CallType);
    data.result = CODE_815_CONVERSATION; 
    
    MakeTransactionID_C2C(tr_id, data.subscriber, rcv->head.board, rcv->head.channel);
    
    OA_SendC2CResultRP_OP(rcv, &data, tr_id);       // send to Open Platform
    
    //  FIXME: OA_InsertC2CStartLog(data, call_id);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvEndC2CRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive Click to Call End Report from SRM
 * REMARKS        : send ACK(SRM request message)
 **end*******************************************************/
int OA_RecvEndC2CRP_fromSRM(sMSGfromSRM *rcv)
{
    sENDC2C data;
    char    CallType[CALLTYPE_LEN+1];

    if(GetIntInStxEtxMsg(rcv->body, "index=",       &data.index)     == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "subscriber=",  data.subscriber) == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "callee=",      data.callee)     == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "call_type=",   CallType)        == FALSE) { return(FALSE); }   
    if(GetStrInStxEtxMsg(rcv->body, "start_time=",  data.start_time) == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "end_time=",    data.end_time)   == FALSE) { return(FALSE); }
    
    data.call_type = atoi(CallType);
    data.result = CODE_800_SUCCESS;           // set SUCCESS, 
    
    // FIXME: OA_UpdateC2CEndLog(data, call_id);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetCIDRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvSetCIDRP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;
    char    subscriber[TELNO_LEN+1];
    char    tr_id[TRANSACTIONID_LEN+1];
    
#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvSetCIDRP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=",      &index) == FALSE)     { return(FALSE); }
#endif
    if(GetStrInStxEtxMsg(rcv->body, "subscriber=", subscriber) == FALSE) { return(FALSE); }
    
    MakeTransactionID_CID(tr_id, subscriber);
    
    OA_SendSetCIDRP_OP(index, rcv, tr_id);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvGetCIDRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvGetCIDRP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;
    char    subscriber[TELNO_LEN+1];
    char    tr_id[TRANSACTIONID_LEN+1];
    
#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvGetCIDRP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=",      &index) == FALSE)     { return(FALSE); }
#endif
    if(GetStrInStxEtxMsg(rcv->body, "subscriber=", subscriber) == FALSE) { return(FALSE); }
    
    MakeTransactionID_CID(tr_id, subscriber);

    OA_SendGetCIDRP_OP(index, rcv, tr_id);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvUnsetCIDRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvUnsetCIDRP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;
    char    subscriber[TELNO_LEN+1];
    char    tr_id[TRANSACTIONID_LEN+1];
    
#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvUnsetCIDRP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=",      &index) == FALSE)     { return(FALSE); }
#endif
    if(GetStrInStxEtxMsg(rcv->body, "subscriber=", subscriber) == FALSE) { return(FALSE); }
    
    MakeTransactionID_CID(tr_id, subscriber);

    OA_SendUnsetCIDRP_OP(index, rcv, tr_id);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvNotiCIDRQ_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response & Ack to SRM
 **end*******************************************************/
int OA_RecvNotiCIDRQ_fromSRM(sMSGfromSRM *rcv)
{
    sNOTICID    data;
    char        tr_id[TRANSACTIONID_LEN+1];
    
    logout(LOG_LV1 "OAPI::[RCV] OA_RecvUnsetCIDRP_fromSRM\n");

    if(GetStrInStxEtxMsg(rcv->body, "subscriber=",  data.subscriber) == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "caller=",      data.caller)     == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "call_type=",   data.call_type)  == FALSE) { return(FALSE); }
    if(GetStrInStxEtxMsg(rcv->body, "cause=",       data.cause)      == FALSE) { return(FALSE); }

    MakeTransactionID_CID(tr_id, data.subscriber);

    OA_SendCIDNoti_OP(rcv, &data, tr_id);       // send response to Open Platform HTTP Client Mode

    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetCFARP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvSetCFARP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvSetCFARP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=", &index) == FALSE) { return(FALSE); }
#endif
    
    OA_SendSetCFARP_OP(index, rcv);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvGetCFARP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvGetCFARP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvGetCFARP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=", &index) == FALSE) { return(FALSE); }
#endif

    OA_SendGetCFARP_OP(index, rcv);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvUnsetCFARP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvUnsetCFARP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvUnsetCFARP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=", &index) == FALSE) { return(FALSE); }
#endif

    OA_SendUnsetCFARP_OP(index, rcv);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetDNDRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvSetDNDRP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvSetDNDRP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=", &index) == FALSE) { return(FALSE); }
#endif

    OA_SendSetDNDRP_OP(index, rcv);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvGetDNDRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvGetDNDRP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvGetDNDRP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=", &index) == FALSE) { return(FALSE); }
#endif

    OA_SendGetDNDRP_OP(index, rcv);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvUnsetDNDRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvUnsetDNDRP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvUnsetCIDRP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=", &index) == FALSE) { return(FALSE); }
#endif

    OA_SendUnsetDNDRP_OP(index, rcv);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetCTXRP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvSetCTXRP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvSetCTXRP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=", &index) == FALSE) { return(FALSE); }
#endif

    OA_SendSetCTXRP_OP(index, rcv);       // send response to Open Platform
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetRPURP_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SRM (XBUS)
 * REMARKS        : Parsing SRM Message & Send HTTP Response
 **end*******************************************************/
int OA_RecvSetRPURP_fromSRM(sMSGfromSRM *rcv)
{
    int     index;

#ifdef __APPLE__
    index = gIndex;
    logout(LOG_LV3 "===> RCV: OA_RecvSetRPURP_fromSRM .. simul OK!![index=%d]\n", index);
#else
    if(GetIntInStxEtxMsg(rcv->body, "index=", &index) == FALSE) { return(FALSE); }
#endif

    OA_SendSetRPURP_OP(index, rcv);       // send response to Open Platform
    return(TRUE);
}



/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvXbusMsg_fromSRM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : -
 * DESCRIPTION    : Receive XBUS mssage from SRM
 * REMARKS        : 
 **end*******************************************************/
void OA_RecvXbusMsg_fromSRM(char *cmd, SAM_HEAD *rcv)
{
    int         ret;
    sMSGfromSRM *msg = (sMSGfromSRM *)rcv;
    
    logout(LOG_LV3 "OA_RecvXbusMsg_fromSRM cmd = %s[%s]\n", cmd, msg->body);
    
    OA_SendCommandAck_toSRM((sMSGfromSRM *)rcv);       // send ACK to SRM (SRM command need ACK)
    
    if     (strcmp(cmd, "MMCentrexSETC2CRP")   == 0) { ret = OA_RecvSetC2CRP_fromSRM((sMSGfromSRM *) rcv);   }
    else if(strcmp(cmd, "MMCentrexFAILC2CRP")  == 0) { ret = OA_RecvFailC2CRP_fromSRM((sMSGfromSRM *) rcv);  }
    else if(strcmp(cmd, "MMCentrexSTARTC2CRP") == 0) { ret = OA_RecvStartC2CRP_fromSRM((sMSGfromSRM *) rcv); }
    else if(strcmp(cmd, "MMCentrexENDC2CRP")   == 0) { ret = OA_RecvEndC2CRP_fromSRM((sMSGfromSRM *) rcv);   }
    
    else if(strcmp(cmd, "MMCentrexSETCIDRP")   == 0) { ret = OA_RecvSetCIDRP_fromSRM((sMSGfromSRM *) rcv);   }
    else if(strcmp(cmd, "MMCentrexGETCIDSTRP") == 0) { ret = OA_RecvGetCIDRP_fromSRM((sMSGfromSRM *) rcv);   }
    else if(strcmp(cmd, "MMCentrexUNSETCIDRP") == 0) { ret = OA_RecvUnsetCIDRP_fromSRM((sMSGfromSRM *) rcv); }
    else if(strcmp(cmd, "MMCentrexNOTICIDRQ")  == 0) { ret = OA_RecvNotiCIDRQ_fromSRM((sMSGfromSRM *) rcv);  }
    
    else if(strcmp(cmd, "MMCentrexSETCFARP")   == 0) { ret = OA_RecvSetCFARP_fromSRM((sMSGfromSRM *) rcv);   }
    else if(strcmp(cmd, "MMCentrexGETCFARP")   == 0) { ret = OA_RecvGetCFARP_fromSRM((sMSGfromSRM *) rcv);   }
    else if(strcmp(cmd, "MMCentrexUNSETCFARP") == 0) { ret = OA_RecvUnsetCFARP_fromSRM((sMSGfromSRM *) rcv); }
  
    else if(strcmp(cmd, "MMCentrexSETDNDRP")   == 0) { ret = OA_RecvSetDNDRP_fromSRM((sMSGfromSRM *) rcv);   }
    else if(strcmp(cmd, "MMCentrexGETDNDRP")   == 0) { ret = OA_RecvGetDNDRP_fromSRM((sMSGfromSRM *) rcv);   }
    else if(strcmp(cmd, "MMCentrexUNSETDNDRP") == 0) { ret = OA_RecvUnsetDNDRP_fromSRM((sMSGfromSRM *) rcv); }
    
    else if(strcmp(cmd, "MMCentrexCTXRP")      == 0) { ret = OA_RecvSetCTXRP_fromSRM((sMSGfromSRM *) rcv);   }
    else if(strcmp(cmd, "MMCentrexRPURP")      == 0) { ret = OA_RecvSetRPURP_fromSRM((sMSGfromSRM *) rcv);   }
    
// SMS Here
    else
    {
        logout(LOG_ERR "OAPI:: Undefined cmd=%s\n", cmd);
        return;
    }
    
    if(ret == FALSE) { logout(LOG_ERR "OAPI::OA_RecvXbusMsg_fromSRM() Fail !!\n"); }
}









#pragma mark -
#pragma mark Messages From SCM (XBUS)

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetC2CRQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : click to call channel allocation result
 **end*******************************************************/
int OA_RecvSetC2CRQ_fromSCM(sMSGfromSCM *rcv)
{
    sSETC2C     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvSetC2CRQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sSETC2C *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");
    strcpy(body->callee,        "01012345678");
    strcpy(body->call_type,     "0");
    strcpy(body->cp_code,       "12345");
#endif
 
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendSetC2CRQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetCIDRQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvSetCIDRQ_fromSCM(sMSGfromSCM *rcv)
{
    sSETCID     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvSetCIDRQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sSETCID *)rcv->userdata;
    strcpy(body->subscriber, "0234304151");
    strcpy(body->noti_type,  "1");
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendSetCIDRQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvGetCIDRQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvGetCIDRQ_fromSCM(sMSGfromSCM *rcv)
{
    sGETCID     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvGetCIDRQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sGETCID *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");

#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendGetCIDRQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvUnsetCIDRQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvUnsetCIDRQ_fromSCM(sMSGfromSCM *rcv)
{
    sUNSETCID     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvUnsetCIDRQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sUNSETCID *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");
    
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendUnsetCIDRQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetCFARQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvSetCFARQ_fromSCM(sMSGfromSCM *rcv)
{
    sSETCFA     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvSetCFARQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sSETCFA *)rcv->userdata;
    strcpy(body->subscriber,        "0234304151");
    strcpy(body->forwarding_num,    "01012345678");
    strcpy(body->forwarding_type,   "2");
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendSetCFARQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvGetCFARQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvGetCFARQ_fromSCM(sMSGfromSCM *rcv)
{
    sGETCFA     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvGetCFARQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sGETCFA *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");
    
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendGetCFARQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvUnsetCFARQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvUnsetCFARQ_fromSCM(sMSGfromSCM *rcv)
{
    sUNSETCFA     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvUnsetCFARQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sUNSETCFA *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");
    
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendUnsetCFARQ_toSRM(rcv);
    return(TRUE);
}


/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetDNDRQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvSetDNDRQ_fromSCM(sMSGfromSCM *rcv)
{
    sSETDND     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvSetCFARQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sSETDND *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");
    strcpy(body->outgoing_type, "2");
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendSetDNDRQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvGetDNDRQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvGetDNDRQ_fromSCM(sMSGfromSCM *rcv)
{
    sGETDND     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvGetDNDRQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sGETDND *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");
    
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendGetDNDRQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvUnsetDNDRQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvUnsetDNDRQ_fromSCM(sMSGfromSCM *rcv)
{
    sUNSETDND     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvUnsetDNDRQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sUNSETDND *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");
    
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendUnsetDNDRQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetCTXRQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
/*
int OA_RecvSetCTXRQ_fromSCM(sMSGfromSCM *rcv)
{
    sSETCTX     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvSetCTXRQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sSETCTX *)rcv->userdata;
    strcpy(body->subscriber,        "0234304151");
    strcpy(body->forwarding_num,    "01012345678");
    strcpy(body->call_id,           "12345");
    strcpy(body->control_mode,      "2");
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendSetCTXRQ_toSRM(rcv);
    return(TRUE);
}
*/

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvSetRPURQ_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : BOOL
 * DESCRIPTION    : Receive result mssage from SCM & send to SRM
 * REMARKS        : channel allocation result
 **end*******************************************************/
int OA_RecvSetRPURQ_fromSCM(sMSGfromSCM *rcv)
{
    sSETRPU     *body;
    
#ifdef __APPLE__
    logout(LOG_LV3 "===> RCV: OA_RecvSetRPURQ_fromSCM .. simul OK!!\n");
    
    rcv->header.board = 4;
    rcv->header.ch    = 44;
    
    body = (sSETRPU *)rcv->userdata;
    strcpy(body->subscriber,    "0234304151");
#endif
    
    if (rcv->header.board == 0xFF) 
    {
        logout(LOG_LV3 "SCM Channel Allocation Fail!\n");
        // FIXME: 
        return(FALSE);
    }
    
    OA_SendSetRPURQ_toSRM(rcv);
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : OA_RecvXbusMsg_fromSCM
 * CLASS-NAME     : 
 * PARAMETER      : IN
 * RET. VALUE     : NONE
 * DESCRIPTION    : Receive mssage from SCM
 * REMARKS        : MMCentrex channel allocation result
 **end*******************************************************/
void OA_RecvXbusMsg_fromSCM(OTHERALLOCRESP *msg)
{
    sMSGfromSCM *rcv = (sMSGfromSCM *)msg;
    
    switch(rcv->header.api_type)
    {
        case RURI_SET_C2C: OA_RecvSetC2CRQ_fromSCM(rcv); break;
        case RURI_GET_C2C: break;
            
        case RURI_SET_CID: OA_RecvSetCIDRQ_fromSCM(rcv); break;  
        case RURI_GET_CID: OA_RecvGetCIDRQ_fromSCM(rcv); break;
        case RURI_RST_CID: OA_RecvUnsetCIDRQ_fromSCM(rcv); break; 
            
        case RURI_SET_CFA: OA_RecvSetCFARQ_fromSCM(rcv); break;
        case RURI_GET_CFA: OA_RecvGetCFARQ_fromSCM(rcv); break;
        case RURI_RST_CFA: OA_RecvUnsetCFARQ_fromSCM(rcv); break;

        case RURI_SET_DND: OA_RecvSetDNDRQ_fromSCM(rcv); break;
        case RURI_GET_DND: OA_RecvGetDNDRQ_fromSCM(rcv); break;
        case RURI_RST_DND: OA_RecvUnsetDNDRQ_fromSCM(rcv); break;
            
//        case RURI_SET_CTX: OA_RecvSetCTXRQ_fromSCM(rcv); break;
        case RURI_SET_RPU: OA_RecvSetRPURQ_fromSCM(rcv); break;

        case RURI_SEND_SMS:
        default:
            break;
    }
}



