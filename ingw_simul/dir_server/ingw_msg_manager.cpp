/*****************************************************************
* [ DGM ] version [ V1.0.0 ]                                     * 
*                                                                *
* Copyright ¨Ï [2014] kt corp. All rights reserved.              *
*                                                                *
* This is a proprietary software of kt corp, and you             *
* may not use this file except in compliance with license        *
* agreement with kt corp. Any redistribution or use of           *
* this software, with or without modification shall be           *
* strictly prohibited without prior written approval of kt corp, *
* and the copyright notice above does not evidence any actual    *
* or intended publication of such software.                      *
*****************************************************************/

#include "ingw_msg_manager.h"

INGW_MSG_MANAGER::INGW_MSG_MANAGER()
{
	m_seq_cnt = 0;
}
INGW_MSG_MANAGER::~INGW_MSG_MANAGER()
{
}
/*
void INGW_MSG_MANAGER::setASClientName(int an_as)
{
	memset(m_as_clint,0x00,sizeof(m_as_clint));

	if(an_as == 1){
		strcpy(m_as_clint,AS_CLI_NAME1);
	}
	else{
		strcpy(m_as_clint,AS_CLI_NAME2);
	}
	
	return;
}
*/

void INGW_MSG_MANAGER::setASClientName(char *az_as_name)
{   
    memset(m_as_clint,0x00,sizeof(m_as_clint));
    
    strcpy(m_as_clint,az_as_name);
    
    return;
}   

char* INGW_MSG_MANAGER::getASClientName()
{
	return (char*)m_as_clint;
}

void INGW_MSG_MANAGER::createHeaderMsg(char *az_header_b,char *az_cmd,char *az_client,char *az_service,char *az_body_size)
{
	setHeadCmdMsg(az_header_b,az_cmd);
	setHeadCliMsg(az_header_b,az_client);
	setHeadSvcMsg(az_header_b,az_service);
	setHeadSizeMsg(az_header_b,az_body_size); 
	
	return;
}

void INGW_MSG_MANAGER::createSvcRegMsg(char *az_header_b)
{
	createHeaderMsg(az_header_b,(char *)INGW_SERVICE_REG,(char *)m_as_clint,(char *)INGW_SVC_REQ,(char *)"0");
        return;
}

void INGW_MSG_MANAGER::createSvcRegRespMsg(char *az_header_b,char *az_cmd,char *az_client)
{
        createHeaderMsg(az_header_b,az_cmd,(char *)INGW_SVC_REQ,az_client,(char *)"0");
        return;
}

void INGW_MSG_MANAGER::createSvcHBMsg(char *az_header_b)
{
        createHeaderMsg(az_header_b,(char *)INGW_HEARTBEAT_REQ_RES,(char *)m_as_clint,(char *)INGW_SVC_REQ,"0");
        return;
}

void INGW_MSG_MANAGER::createSvcHBRespMsg(char *az_header_b,char *az_cmd,char *az_client)
{
        createHeaderMsg(az_header_b,az_cmd,(char *)INGW_HEARTBEAT_REQ_RES,az_client,"0");
        return;
}

void INGW_MSG_MANAGER::createSvcUnreg(char *az_header_b)
{
	createHeaderMsg(az_header_b,(char *)INGW_SERVICE_UNREG,m_as_clint,(char *)INGW_SVC_REQ,"0");
}

int INGW_MSG_MANAGER::createReqLBSBodyMsg(char *az_body_buf,char *az_mdn, char *az_calling, char *az_subscriber)
{
	int  ln_Tid;
	char lz_str_v[512];
	char lz_obj_v[1024];
//	char lz_subs[]="08011112222";

	memset(lz_obj_v,0x00,sizeof(lz_obj_v));
	memset(lz_str_v,0x00,sizeof(lz_str_v));

	setBodyMsgDf(az_body_buf,"",1);
	ln_Tid = getValueTidJsonDf();
	setValueIntJsonDf(lz_str_v,"Tid",ln_Tid);
	setBodyMsgDf(az_body_buf,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"Seq",0);
	setBodyMsgDf(az_body_buf,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"Result",0);     
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));	

	setValueIntJsonDf(lz_str_v,"Svc",AS_080_SVC_CODE); // 080ì„œë¹„ìŠ¤ì½”ë“œ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
	
	setValueObjectJsonDf(lz_obj_v,"Msg",1);
	setValueIntJsonDf(lz_str_v,"Cmd",1);
	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"Mdn",az_mdn);
	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));


	setValueStrJsonDf(lz_str_v,"Calling",az_calling);
	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"Subscriber",az_subscriber);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setBodyMsgDf(az_body_buf,lz_obj_v,3);

	return ln_Tid;
		
}


int INGW_MSG_MANAGER::createReqArsTransKeepBodyMsg(char *az_body_buf,char *az_caling,char *az_called,char *az_subscriber,int az_as_tid)
{
        int  ln_Tid;
        char lz_str_v[512];
        char lz_obj_v[1024];

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setBodyMsgDf(az_body_buf,"",1);
        ln_Tid = getValueTidJsonDf();
        setValueIntJsonDf(lz_str_v,"Tid",ln_Tid);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Seq",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Result",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Svc",AS_080_SVC_CODE); // 080ì„œë¹„ìŠ¤ì½”ë“œ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueObjectJsonDf(lz_obj_v,"Msg",1);

        setValueIntJsonDf(lz_str_v,"Cmd",CMD_ARSGW_KEEP);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"Calling",az_caling);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));


        setValueStrJsonDf(lz_str_v,"Called",az_called);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
       
	setValueStrJsonDf(lz_str_v,"Subscriber",az_subscriber);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"AsTid",az_as_tid);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setBodyMsgDf(az_body_buf,lz_obj_v,3);

        return ln_Tid;

}

int INGW_MSG_MANAGER::createArsTransBodyMsg(char *az_body_buf,int an_tid, int an_result,int an_cmd,int an_as_tid)
{
        int  ln_Tid;
        char lz_str_v[512];
        char lz_obj_v[1024];

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	if(an_tid == 0){
		ln_Tid = getValueTidJsonDf();
	}
	else{
		ln_Tid = an_tid;
	}

        setBodyMsgDf(az_body_buf,"",1);
        setValueIntJsonDf(lz_str_v,"Tid",ln_Tid);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Seq",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Result",an_result);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Svc",AS_080_SVC_CODE); // 080ì„œë¹„ìŠ¤ì½”ë“œ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueObjectJsonDf(lz_obj_v,"Msg",1);

        setValueIntJsonDf(lz_str_v,"Cmd",an_cmd);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"AsTid",an_as_tid);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setBodyMsgDf(az_body_buf,lz_obj_v,3);

        return ln_Tid;

}

int INGW_MSG_MANAGER::createRspArsgwBodyMsg(char *az_body_buf,LLONG_INT an_tid, int an_result,int an_cmd,int an_as_tid,char *az_pay_id)
{               
        LLONG_INT  ln_Tid;
        char lz_str_v[512];
        char lz_obj_v[1024];

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_v,0x00,sizeof(lz_str_v));
        
        if(an_tid == 0){
                ln_Tid = getValueTidJsonDf();
        }
        else{
                ln_Tid = an_tid;
        }
        
        setBodyMsgDf(az_body_buf,"",1);
        setValueLLongJsonDf(lz_str_v,"Tid",ln_Tid);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Seq",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Result",an_result);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
        
        setValueIntJsonDf(lz_str_v,"Svc",AS_080_SVC_CODE); // 080ì„œë¹„ìŠ¤ì½”ë“œ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueObjectJsonDf(lz_obj_v,"Msg",1);

        setValueIntJsonDf(lz_str_v,"Cmd",an_cmd);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"AsTid",an_as_tid);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"PayId",az_pay_id);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setBodyMsgDf(az_body_buf,lz_obj_v,3);

        return ln_Tid;

}


void INGW_MSG_MANAGER::createRespLBSBodyMsg(char *az_body_buf,int an_tid,int an_seq, int an_svc, int an_result,char (*az_kt_area_code)[CMD_SIZE], char *az_area_code)
{
        int  ln_Tid;
        char lz_str_v[512];
        char lz_obj_v[1024];

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setBodyMsgDf(az_body_buf,"",1);
        setValueIntJsonDf(lz_str_v,"Tid",an_tid);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Seq",an_seq);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Result",an_result);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Svc",an_svc); // 080ì„œë¹„ìŠ¤ì½”ë“œ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueObjectJsonDf(lz_obj_v,"Msg",1);
        setValueStrJsonDf(lz_str_v,"KtAreaCodeL1",(char *)&az_kt_area_code[0]);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"KtAreaCodeL2",(char *)&az_kt_area_code[1]);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"KtAreaCodeL3",(char *)&az_kt_area_code[2]);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"KtAreaCodeL4",(char *)&az_kt_area_code[3]);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"AreaCode",az_area_code);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"Provider","abcd");
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setBodyMsgDf(az_body_buf,lz_obj_v,3);

        return;

}
//2013.12.10...
int INGW_MSG_MANAGER::createArsgwReqBodyMsg(char *az_body_buf,char *az_calling,char *az_called, char *az_subscriber, char *az_paycalling,
                                         char *az_paycalled, char *az_payid,int an_astid, int an_paysvckey,int an_tid)
{
	int  ln_Tid=0;
        char lz_str_v[512];
        char lz_obj_v[1024];

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setBodyMsgDf(az_body_buf,"",1);
//	ln_Tid = getValueTidJsonDf();
        setValueIntJsonDf(lz_str_v,"Tid",an_tid);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Seq",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Result",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"Svc",AS_080_SVC_CODE); // 080ì„œë¹„ìŠ¤ì½”ë“œ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueObjectJsonDf(lz_obj_v,"Msg",1);

	setValueIntJsonDf(lz_str_v,"Cmd",CMD_ARSGW);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"Calling",az_calling);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"Called",az_calling);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"Subscriber",az_subscriber);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"PayCalling",az_paycalling);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"PayCalled",az_paycalled);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"PayId",az_payid);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"AsTid",an_astid);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"PaySvcKey",an_paysvckey);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setBodyMsgDf(az_body_buf,lz_obj_v,3);

	return ln_Tid;
}

int INGW_MSG_MANAGER::createReqReroutingBodyMsg(char *az_body_buf,char *az_calling, char *az_seq,char *az_passwd, int an_payment)
{
    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];
//  char lz_subs[]="08011112222";
    
    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
    ln_Tid = getValueTidJsonDf();
    setValueIntJsonDf(lz_str_v,"Tid",ln_Tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
        
    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
        
    setValueIntJsonDf(lz_str_v,"Result",0);    
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_FB_SVC_CODE); // 080?~\ë¹~D?¤ì½”?~\ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueIntJsonDf(lz_str_v,"Cmd",1);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"Seq",az_seq);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"Passwd",az_passwd);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"Payment",an_payment);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return ln_Tid;

}

//minwoo 15.1.21 add
int INGW_MSG_MANAGER::createResReroutingBodyMsg(char *az_body_buf,int an_result,char *az_calling, char *az_seq,char *az_comm_seq)
{
	int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
	ln_Tid = getValueTidJsonDf();
    setValueIntJsonDf(lz_str_v,"Tid",ln_Tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueLLongJsonDf(lz_str_v,"Seq",atol(az_comm_seq));
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",an_result);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"Svc",AS_FB_SVC_CODE); // 080?~\ë¹~D?¤ì½”?~\ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueIntJsonDf(lz_str_v,"Cmd",1);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Seq",az_seq);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return ln_Tid;

}

int INGW_MSG_MANAGER::createResReroutingResBodyMsg(char *az_body_buf,int an_tid,int an_result,char *az_calling, char *az_seq)
{   
    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setBodyMsgDf(az_body_buf,"",1);
    setValueIntJsonDf(lz_str_v,"Tid",an_tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",an_result);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_FB_SVC_CODE); // 080?~\ë¹~D?¤ì½”?~\ 6
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueIntJsonDf(lz_str_v,"Cmd",2);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Seq",az_seq);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return 0;
}

//int INGW_MSG_MANAGER::createSMSBodyMsg(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, char *az_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name)
int INGW_MSG_MANAGER::createSMSBodyMsg(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, int an_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name)
{
    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setBodyMsgDf(az_body_buf,"",1);
    setValueIntJsonDf(lz_str_v,"Tid",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_FB_SVC_CODE);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueIntJsonDf(lz_str_v,"Cmd",1);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
	setValueStrJsonDf(lz_str_v,"Called",az_called);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"Callback",az_callback);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
  
//	setValueStrJsonDf(lz_str_v,"TextLen",az_text_len);
//    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
//    memset(lz_str_v,0x00,sizeof(lz_str_v));
	
	setValueIntJsonDf(lz_str_v,"TextLen",an_text_len);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
  
	setValueStrJsonDf(lz_str_v,"Text",az_text);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
  
	setValueIntJsonDf(lz_str_v,"WantCharging",an_chg_flag);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
  
	setValueIntJsonDf(lz_str_v,"ChargingCode",an_chg_code);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
  
    setValueStrJsonDf(lz_str_v,"ChargingName",az_chg_name);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return 0;
}
/*2015.09.18 MIN - INGW NEW MSG ADD
 *MSG: CCGENESYSGW
*/
#if 1
int INGW_MSG_MANAGER::createReqSRReroutingBodyMsg(char *az_body_buf,char *az_seq, char *az_calling, char *az_called, char *az_subscriber)
{   
    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];
    
    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setBodyMsgDf(az_body_buf,"",1);
	ln_Tid = getValueTidJsonDf();
    setValueIntJsonDf(lz_str_v,"Tid",ln_Tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setValueIntJsonDf(lz_str_v,"Result",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
        
    setValueIntJsonDf(lz_str_v,"Svc",AS_SR_SVC_CODE);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
        
    setValueObjectJsonDf(lz_obj_v,"Msg",1);
    
    setValueIntJsonDf(lz_str_v,"Cmd",1);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Seq",az_seq);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
  
    setValueStrJsonDf(lz_str_v,"Called",az_called);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
   
	 setValueStrJsonDf(lz_str_v,"Subscriber",az_subscriber);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return ln_Tid;
}
/*2015.10.19 MIN - INGW NEW MSG ADD
 *MSG: CCGENESYSGW
*/
/*È£ºÐ¹è °á°ú,ÅëÈ­Áß´ÙÀÚÅëÈ­Ã³¸®°á°ú*/
int INGW_MSG_MANAGER::createReqSRRTResBodyMsg(char *az_body_buf,int an_tid,int an_cmd ,char *az_seq, char *az_calling, char *az_called, char *az_subscriber,char (*az_rt_num_list)[CTN_MAX_LEN],char (*az_ret_num_list)[CTN_MAX_LEN],int an_list_cnt,char *az_start_time,char *az_end_time)
{
    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
    setValueIntJsonDf(lz_str_v,"Tid",an_tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_SR_SVC_CODE);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueIntJsonDf(lz_str_v,"Cmd",an_cmd);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Seq",az_seq);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Called",az_called);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

         setValueStrJsonDf(lz_str_v,"Subscriber",az_subscriber);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	if(an_cmd!=10){
		setValueArrayListJsonDf(lz_str_v,"RoutingNumbers",az_rt_num_list,an_list_cnt);
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
	}

	if(an_cmd == 3|| an_cmd ==10){
		setValueArrayListJsonDf(lz_str_v,"Result",az_ret_num_list,an_list_cnt);
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

		setValueStrJsonDf(lz_str_v,"StartTime",az_start_time);
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
	
		setValueStrJsonDf(lz_str_v,"EndTime",az_end_time);
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	}
	else{
		setValueArrayListJsonDf(lz_str_v,"Result",az_ret_num_list,an_list_cnt);
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
	}

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return 0;
}

int INGW_MSG_MANAGER::createCmd2SRReroutingBodyMsg(long long int an_tid,char *az_body_buf,char *az_seq,char (*az_rt_num_list)[CTN_MAX_LEN],int an_list_cnt)
{
    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
   
    setValueLLongJsonDf(lz_str_v,"Tid",an_tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",0);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_SR_SVC_CODE);
        setBodyMsgDf(az_body_buf,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueIntJsonDf(lz_str_v,"Cmd",2);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Seq",az_seq);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));


	setValueArrayListJsonDf(lz_str_v,"RoutingNumbers",az_rt_num_list,an_list_cnt);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return ln_Tid;
}

/*2015.10.19 MIN - INGW NEW MSG ADD
 *MSG: CCGENESYSGW
*/
/*retrun: TID, output: Seq Key*/
void INGW_MSG_MANAGER::makeAsSeqKey(char *az_seq_kye)
{
	time_t clock;
        struct tm* lxp_local_time;
	
        time(&clock);
        lxp_local_time = localtime(&clock);

	m_seq_cnt = m_seq_cnt+1;
	if(m_seq_cnt > 9999) m_seq_cnt=1;

	//seq_key = client name+mmddhhmmss+seq_no
        sprintf(az_seq_kye, "%s%02d%02d%02d%02d%02d%d", m_as_clint,lxp_local_time->tm_mon+1, lxp_local_time->tm_mday,
                        lxp_local_time->tm_hour, lxp_local_time->tm_min, lxp_local_time->tm_sec,m_seq_cnt);
	
	return;
}
#endif




void INGW_MSG_MANAGER::getRespHeaderMsg(char *az_resp_msg,INGW_FP_HEADER *axp_ingw_header)
{
	char lz_temp_v[17];
	INGW_FP_HEADER lx_ingw_header;

	memset(&lx_ingw_header,0x00,INGW_FP_HEADER_SIZE);
	memset(lz_temp_v,0x00,sizeof(lz_temp_v));

	memcpy(&lx_ingw_header,az_resp_msg,INGW_FP_HEADER_SIZE);

	strncpy(lz_temp_v,lx_ingw_header.cmd,sizeof(lz_temp_v)-sizeof(char));
	strRTrimDf(lz_temp_v,SPACE);
	strcpy(axp_ingw_header->cmd,lz_temp_v);
	memset(lz_temp_v,0x00,sizeof(lz_temp_v));

	strncpy(lz_temp_v,lx_ingw_header.client,sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
        strcpy(axp_ingw_header->svc_name,lz_temp_v);
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

	strncpy(lz_temp_v,lx_ingw_header.svc_name,sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
        strcpy(axp_ingw_header->client,lz_temp_v);
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));
	
	strncpy(lz_temp_v,lx_ingw_header.body_size,sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
        strLTrimDf(lz_temp_v,LEFT_BRACE);
        strRTrimDf(lz_temp_v,RIGHT_BRACE);
	strcpy(axp_ingw_header->body_size,lz_temp_v);

	return;
}

void INGW_MSG_MANAGER::getReqHeaderMsg(char *az_resp_msg,INGW_FP_HEADER *axp_ingw_header)
{
        char lz_temp_v[17];
        INGW_FP_HEADER lx_ingw_header;

        memset(&lx_ingw_header,0x00,INGW_FP_HEADER_SIZE);
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

        memcpy(&lx_ingw_header,az_resp_msg,INGW_FP_HEADER_SIZE);

        strncpy(lz_temp_v,lx_ingw_header.cmd,sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
        strcpy(axp_ingw_header->cmd,lz_temp_v);
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

        strncpy(lz_temp_v,lx_ingw_header.client,sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
        strcpy(axp_ingw_header->client,lz_temp_v);
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

        strncpy(lz_temp_v,lx_ingw_header.svc_name,sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
        strcpy(axp_ingw_header->svc_name,lz_temp_v);
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

        strncpy(lz_temp_v,lx_ingw_header.body_size,sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
        strLTrimDf(lz_temp_v,LEFT_BRACE);
        strRTrimDf(lz_temp_v,RIGHT_BRACE);
        strcpy(axp_ingw_header->body_size,lz_temp_v);

        return;
}

int INGW_MSG_MANAGER::getRespLBSBodyMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_LBS_BODY *axp_lbs_body)
{
	char lz_obj_v[1024],lz_str_buf[512];
	int ln_ret;

	memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
	
	axp_comm_body->tid = getValueNumberJsonDf(az_lbs_body_msg,"Tid");
	CHECKFIELD(axp_comm_body->tid);	
	axp_comm_body->seq = getValueNumberJsonDf(az_lbs_body_msg,"Seq");
	axp_comm_body->svc = getValueNumberJsonDf(az_lbs_body_msg,"Svc");
	CHECKFIELD(axp_comm_body->svc);
	axp_comm_body->result = getValueNumberJsonDf(az_lbs_body_msg,"Result");
	CHECKFIELD(axp_comm_body->result);


	ln_ret = getValueObjectJsonDf(az_lbs_body_msg,"Msg",lz_obj_v);
	CHECKFIELD(ln_ret);

	ln_ret = getValueStrJsonDf(lz_obj_v,"KtAreaCodeL1",lz_str_buf);
	CHECKFIELD(ln_ret);	
	strcpy(axp_lbs_body->KtAreaCodeL1,lz_str_buf);
	memset(lz_str_buf,0x00,sizeof(lz_str_buf));
//	printf("%s\n",axp_lbs_body->KtAreaCodeL1);
	
	ln_ret = getValueStrJsonDf(lz_obj_v,"KtAreaCodeL2",lz_str_buf);	
	CHECKFIELD(ln_ret);
	strcpy(axp_lbs_body->KtAreaCodeL2,lz_str_buf);
	memset(lz_str_buf,0x00,sizeof(lz_str_buf));
//	printf("%s\n",axp_lbs_body->KtAreaCodeL2);

	ln_ret = getValueStrJsonDf(lz_obj_v,"KtAreaCodeL3",lz_str_buf);	
	CHECKFIELD(ln_ret);
	strcpy(axp_lbs_body->KtAreaCodeL3,lz_str_buf);
	memset(lz_str_buf,0x00,sizeof(lz_str_buf));
//	printf("%s\n",axp_lbs_body->KtAreaCodeL3);
	
	ln_ret = getValueStrJsonDf(lz_obj_v,"KtAreaCodeL4",lz_str_buf);	
	CHECKFIELD(ln_ret);
	strcpy(axp_lbs_body->KtAreaCodeL4,lz_str_buf);
	memset(lz_str_buf,0x00,sizeof(lz_str_buf));
	
	ln_ret = getValueStrJsonDf(lz_obj_v,"AreaCode",lz_str_buf);
	CHECKFIELD(ln_ret);	
	strcpy(axp_lbs_body->AreaCode,lz_str_buf);
	memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	ln_ret = getValueStrJsonDf(lz_obj_v,"Provider",lz_str_buf);
	CHECKFIELD(ln_ret);	
	strcpy(axp_lbs_body->Provider,lz_str_buf);

	return 0;
}

//13.12.08 ...
int INGW_MSG_MANAGER::getCmdARSGWBodyMsg(char *az_ars_body_msg)
{
	int ln_cmd,ln_ret;
        char lz_obj_v[1024],lz_str_buf[512];

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueObjectJsonDf(az_ars_body_msg,"Msg",lz_obj_v);
	CHECKFIELD(ln_ret);
        ln_cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");


        return ln_cmd;
}

int INGW_MSG_MANAGER::getAsTidARSGWBodyMsg(char *az_ars_body_msg)
{
        int ln_as_tid,ln_ret;
        char lz_obj_v[1024],lz_str_buf[512];

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueObjectJsonDf(az_ars_body_msg,"Msg",lz_obj_v);
	CHECKFIELD(ln_ret);
        ln_as_tid = getValueNumberJsonDf(lz_obj_v,"AsTid");

        return ln_as_tid;
}


int INGW_MSG_MANAGER::getArsgwReqBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_ARSGW *axp_req_ingw_arsgw)
{
        char lz_obj_v[1024],lz_str_buf[512];
	int ln_ret;

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        axp_comm_body->tid = getValueNumberJsonDf(az_arsgw_body_msg,"Tid");
	CHECKFIELD(axp_comm_body->tid);
        axp_comm_body->seq = getValueNumberJsonDf(az_arsgw_body_msg,"Seq");
        axp_comm_body->svc = getValueNumberJsonDf(az_arsgw_body_msg,"Svc");
	CHECKFIELD(axp_comm_body->svc);
        axp_comm_body->result = getValueNumberJsonDf(az_arsgw_body_msg,"Result");

        ln_ret = getValueObjectJsonDf(az_arsgw_body_msg,"Msg",lz_obj_v);
	CHECKFIELD(ln_ret);
	axp_req_ingw_arsgw->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
	CHECKFIELD(axp_req_ingw_arsgw->Cmd);

        ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
	CHECKFIELD(ln_ret);
        strcpy(axp_req_ingw_arsgw->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Called",lz_str_buf);
	CHECKFIELD(ln_ret);
        strcpy(axp_req_ingw_arsgw->Called,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Subscriber",lz_str_buf);
	CHECKFIELD(ln_ret);
        strcpy(axp_req_ingw_arsgw->Subscriber,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"PayCalling",lz_str_buf);
	CHECKFIELD(ln_ret);
        strcpy(axp_req_ingw_arsgw->PayCalling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"PayCalled",lz_str_buf);
	CHECKFIELD(ln_ret);
        strcpy(axp_req_ingw_arsgw->PayCalled,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
	
        ln_ret = getValueStrJsonDf(lz_obj_v,"PayId",lz_str_buf);
	CHECKFIELD(ln_ret);
        strcpy(axp_req_ingw_arsgw->PayId,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

//	axp_req_ingw_arsgw->PayId = getValueNumberJsonDf(lz_obj_v,"PayId");
	axp_req_ingw_arsgw->AsTid = getValueNumberJsonDf(lz_obj_v,"AsTid");	
	CHECKFIELD(axp_req_ingw_arsgw->AsTid);
        axp_req_ingw_arsgw->PaySvcKey = getValueNumberJsonDf(lz_obj_v,"PaySvcKey");
	CHECKFIELD(axp_req_ingw_arsgw->PaySvcKey);

        return 0;
}

int INGW_MSG_MANAGER::getArsgwTransBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,RES_INGW_ARSGW *axp_res_ingw_arsgw)
{
        char lz_obj_v[1024],lz_str_buf[512];
	int ln_ret;

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        axp_comm_body->tid = getValueNumberJsonDf(az_arsgw_body_msg,"Tid");
	CHECKFIELD(axp_comm_body->tid);
        axp_comm_body->seq = getValueNumberJsonDf(az_arsgw_body_msg,"Seq");
        axp_comm_body->svc = getValueNumberJsonDf(az_arsgw_body_msg,"Svc");
	CHECKFIELD(axp_comm_body->svc);
        axp_comm_body->result = getValueNumberJsonDf(az_arsgw_body_msg,"Result");
	CHECKFIELD(axp_comm_body->result);

        ln_ret = getValueObjectJsonDf(az_arsgw_body_msg,"Msg",lz_obj_v);
	CHECKFIELD(ln_ret);
        axp_res_ingw_arsgw->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
	CHECKFIELD(axp_res_ingw_arsgw->Cmd);
        axp_res_ingw_arsgw->AsTid = getValueNumberJsonDf(lz_obj_v,"AsTid");
	CHECKFIELD(axp_res_ingw_arsgw->AsTid);

        return 0;
}

int INGW_MSG_MANAGER::getCommonBodyMsg(char *az_comm_body_msg,INGW_COMM_BODY *axp_comm_body)
{
		char lz_obj_v[1024],lz_str_buf[512];
		int ln_ret;

		memset(lz_obj_v,0x00,sizeof(lz_obj_v));
		memset(lz_str_buf,0x00,sizeof(lz_str_buf));

		axp_comm_body->tid = getValueNumberJsonDf(az_comm_body_msg,"Tid");
		CHECKFIELD(axp_comm_body->tid);
		axp_comm_body->seq = getValueNumberJsonDf(az_comm_body_msg,"Seq");
		axp_comm_body->svc = getValueNumberJsonDf(az_comm_body_msg,"Svc");
		CHECKFIELD(axp_comm_body->svc);
		axp_comm_body->result = getValueNumberJsonDf(az_comm_body_msg,"Result");

		return 0;
}

//minwoo 15.1.21 add
int INGW_MSG_MANAGER::getReroutingBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_REROUTING *axp_res_ingw_rerouting)
{
        char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        axp_comm_body->tid = getValueNumberJsonDf(az_arsgw_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid);
        axp_comm_body->seq = getValueNumberJsonDf(az_arsgw_body_msg,"Seq");
        axp_comm_body->svc = getValueNumberJsonDf(az_arsgw_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
        axp_comm_body->result = getValueNumberJsonDf(az_arsgw_body_msg,"Result");
    CHECKFIELD(axp_comm_body->result);

        ln_ret = getValueObjectJsonDf(az_arsgw_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);
        axp_res_ingw_rerouting->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(axp_res_ingw_rerouting->Cmd);

		ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_res_ingw_rerouting->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

		ln_ret = getValueStrJsonDf(lz_obj_v,"Seq",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_res_ingw_rerouting->Seq,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

		ln_ret = getValueStrJsonDf(lz_obj_v,"Passwd",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_res_ingw_rerouting->Passwd,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

		axp_res_ingw_rerouting->Payment = getValueNumberJsonDf(lz_obj_v,"Payment");
    CHECKFIELD(axp_res_ingw_rerouting->Payment);

        return 0;
}

//minwoo 15.1.21 add
int INGW_MSG_MANAGER::getReroutingResultBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_REROUTING_RESULT *axp_res_ingw_rerouting_result)
{
        char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
        
        axp_comm_body->tid = getValueNumberJsonDf(az_arsgw_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid);
        axp_comm_body->seq = getValueNumberJsonDf(az_arsgw_body_msg,"Seq");
        axp_comm_body->svc = getValueNumberJsonDf(az_arsgw_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
        axp_comm_body->result = getValueNumberJsonDf(az_arsgw_body_msg,"Result");
    CHECKFIELD(axp_comm_body->result);
        
        ln_ret = getValueObjectJsonDf(az_arsgw_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);
        axp_res_ingw_rerouting_result->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(axp_res_ingw_rerouting_result->Cmd);
        
        ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_res_ingw_rerouting_result->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
        
        ln_ret = getValueStrJsonDf(lz_obj_v,"Seq",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_res_ingw_rerouting_result->Seq,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        return 0;
}

/*2015.10.19 MIN - INGW NEW MSG ADD
 *MSG: CCGENESYSGW
*/
#if 1
int INGW_MSG_MANAGER::getResSRRoutingBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,RES_SR_MSG_CMD2 *axp_sr_msg)
{
        char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        axp_comm_body->tid = getValueNumberJsonDf(az_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid);
        axp_comm_body->seq = getValueNumberJsonDf(az_body_msg,"Seq");
        axp_comm_body->svc = getValueNumberJsonDf(az_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
        axp_comm_body->result = getValueNumberJsonDf(az_body_msg,"Result");

        ln_ret = getValueObjectJsonDf(az_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);
        axp_sr_msg->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(axp_sr_msg->Cmd);

        ln_ret = getValueStrJsonDf(lz_obj_v,"Seq",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Seq,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

		ln_ret = getValueArrayJsonDf(lz_obj_v,"RoutingNumbers",lz_str_buf);
		CHECKFIELD(ln_ret);
		ln_ret = getArrayStrJsonDf(lz_str_buf,axp_sr_msg->Rerouting);
		CHECKFIELD(ln_ret);
		
        return 0;
}

int INGW_MSG_MANAGER::getReqSRRoutingBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_SR_MSG_CMD4 *axp_sr_msg)
{   
        char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;
    
        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
    
        axp_comm_body->tid = getValueNumberJsonDf(az_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid);
        axp_comm_body->seq = getValueNumberJsonDf(az_body_msg,"Seq");
        axp_comm_body->svc = getValueNumberJsonDf(az_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
        axp_comm_body->result = getValueNumberJsonDf(az_body_msg,"Result");

        ln_ret = getValueObjectJsonDf(az_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);        axp_sr_msg->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(axp_sr_msg->Cmd);

        ln_ret = getValueStrJsonDf(lz_obj_v,"Seq",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Seq,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));


        ln_ret = getValueStrJsonDf(lz_obj_v,"Called",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Called,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Subscriber",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Subscriber,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueArrayJsonDf(lz_obj_v,"RoutingNumbers",lz_str_buf);
        CHECKFIELD(ln_ret);
        ln_ret = getArrayStrJsonDf(lz_str_buf,axp_sr_msg->Rerouting);
//        CHECKFIELD(ln_ret);

        return 0;
}

int INGW_MSG_MANAGER::getReqCmd1SRBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_SR_MSG_CMD1 *axp_sr_msg)
{
        char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        axp_comm_body->tid = getValueNumberJsonDf(az_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid);
        axp_comm_body->seq = getValueNumberJsonDf(az_body_msg,"Seq");
        axp_comm_body->svc = getValueNumberJsonDf(az_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
        axp_comm_body->result = getValueNumberJsonDf(az_body_msg,"Result");

        ln_ret = getValueObjectJsonDf(az_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);        axp_sr_msg->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(axp_sr_msg->Cmd);

        ln_ret = getValueStrJsonDf(lz_obj_v,"Seq",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Seq,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));


        ln_ret = getValueStrJsonDf(lz_obj_v,"Called",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Called,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Subscriber",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_sr_msg->Subscriber,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));


        return 0;
}

int INGW_MSG_MANAGER::getCmdSRBodyMsg(char *az_body_msg)
{
        char lz_obj_v[1024],lz_str_buf[512];
        int ln_ret;
        int ln_cmd;

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueObjectJsonDf(az_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);        
	 ln_cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");


        return ln_cmd;
}

#endif


#if 0
int main()
{       
    INGW_MSG_MANAGER lx_ingw_msg_mgr;                                                                                                                       
    INGW_FP_HEADER lx_ingw_read_header;
    INGW_FP_HEADER lx_ingw_read_header2;
    INGW_COMM_BODY lx_comm_body;
    INGW_COMM_BODY lx_comm_body2;
	RES_SR_MSG_CMD2 lx_sr_res_sr_msg;
	REQ_SR_MSG_CMD4 lx_sr_req_sr_msg;
        
    int  ln_Tid, ln_arsgw_type;
    int  ln_body_size;
    char lz_header_v[1024];
        char lz_body_v[1024];
        char lz_body_size[17];
    char lz_header_v2[1024];
        char lz_body_v2[1024];
        char lz_body_size2[17];
    char lz_header_v3[1024];
        char lz_body_v3[1024];
        char lz_body_size3[17];
    char lz_read_body_buf[1024];
    char lz_read_body_buf2[1024];
	char lz_seq_key[21];
	char lz_temp[21]="01000,10001,12345,";
	char lz_arr_str_v[ARR_MAX_CNT][CTN_MAX_LEN];
    char lz_arr_str_v2[ARR_MAX_CNT][CTN_MAX_LEN];

	memset(lz_arr_str_v,0x00,sizeof(lz_arr_str_v));
    memset(lz_arr_str_v2,0x00,sizeof(lz_arr_str_v2));
	memset(lz_seq_key,0x00,sizeof(lz_seq_key));
   	memset(&lx_sr_res_sr_msg,0x00,sizeof(lx_sr_res_sr_msg)); 
   	memset(&lx_sr_req_sr_msg,0x00,sizeof(lx_sr_req_sr_msg)); 
    memset(lz_body_v,0x00,sizeof(lz_body_v));
        memset(lz_body_size,0x00,sizeof(lz_body_size));
        memset(lz_header_v,0x00,sizeof(lz_header_v));
    memset(lz_body_v2,0x00,sizeof(lz_body_v2));
        memset(lz_body_size2,0x00,sizeof(lz_body_size2));
        memset(lz_header_v2,0x00,sizeof(lz_header_v2));
    memset(lz_body_v3,0x00,sizeof(lz_body_v3));
        memset(lz_body_size3,0x00,sizeof(lz_body_size3));
        memset(lz_header_v3,0x00,sizeof(lz_header_v3));

	memset(&lx_ingw_read_header,0x00,sizeof(lx_ingw_read_header));
    memset(lz_read_body_buf,0x00,sizeof(lz_read_body_buf));
    memset(&lx_comm_body,0x00,sizeof(lx_comm_body));
    memset(&lx_ingw_read_header2,0x00,sizeof(lx_ingw_read_header2));
    memset(lz_read_body_buf2,0x00,sizeof(lz_read_body_buf2));
    memset(&lx_comm_body2,0x00,sizeof(lx_comm_body2));

	lz_temp[strlen(lz_temp)-1]=0x00;
	printf("%s\n",lz_temp);	
    setDelimJsonDf();

	lx_ingw_msg_mgr.setASClientName("ASSR1");
	lx_ingw_msg_mgr.makeAsSeqKey(lz_seq_key);

	/*req rerouting*/
//	ln_Tid = lx_ingw_msg_mgr.createReqSRReroutingBodyMsg(lz_body_v,lz_seq_key,"024124543","15991231","15991231");

	/*result msg*/
	strcpy(lz_arr_str_v[0],"\"024156721\"");
	strcpy(lz_arr_str_v[1],"\"0314780987\"");
	strcpy(lz_arr_str_v2[0],"\"200\"");
	strcpy(lz_arr_str_v2[1],"\"-1\"");
//	lx_ingw_msg_mgr.createReqSRRTResBodyMsg(lz_body_v,0,3,lz_seq_key, "024124543","15991231","15991231",lz_arr_str_v,lz_arr_str_v2,2,"201510201122","201510201122");
//	lx_ingw_msg_mgr.createReqSRRTResBodyMsg(lz_body_v,0,5,lz_seq_key, "024124543","15991231","15991231",lz_arr_str_v,lz_arr_str_v2,2,"","");
	lx_ingw_msg_mgr.createReqSRRTResBodyMsg(lz_body_v,0,7,lz_seq_key, "024124543","15991231","15991231",lz_arr_str_v,lz_arr_str_v2,2,"","");
//	lx_ingw_msg_mgr.createReqSRRTResBodyMsg(lz_body_v,0,10,lz_seq_key, "024124543","15991231","15991231",lz_arr_str_v,lz_arr_str_v2,2,"201510201122","201510201722");

    setBodySizeDf(lz_body_size,strlen(lz_body_v));
        printf("body :\n %s\n",lz_body_v);
    lx_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,"ASSR1",INGW_SVC_SR,lz_body_size);//req
//    lx_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,"ASSR1",INGW_SVC_SR,lz_body_size);//res
    printf("header :\n %s\n",lz_header_v);

    setTotalMsgDf(lz_header_v,lz_body_v);

     printf("%s\n",lz_header_v);



/*
	 readMsgDf(lz_header_v2,"./cmd2_msg.txt");
	 printf("read\n %s\n",lz_header_v2);

	int i;
	RES_SR_MSG_CMD2 lx_sr_msg;
	memset(&lx_sr_msg,0x00,sizeof(lx_sr_msg));
	lx_ingw_msg_mgr.getResSRRoutingBodyMsg(lz_header_v2,&lx_comm_body,&lx_sr_msg);
	printf("=======PARSING CMD2=========\n");
	printf("Cmd: %d\n",lx_sr_msg.Cmd);
	printf("Seq: %s\n",lx_sr_msg.Seq);
	for(i=0;i<ARR_MAX_CNT;i++){
		if(lx_sr_msg.Rerouting[i][0]==0x00)break;
		printf("Rerouting: %s\n",lx_sr_msg.Rerouting[i]);
	}
*/
	readMsgDf(lz_header_v2,"./cmd4_msg.txt");
     printf("read\n %s\n",lz_header_v2);

    int i;
    REQ_SR_MSG_CMD4 lx_sr_msg;
    memset(&lx_sr_msg,0x00,sizeof(lx_sr_msg));
    lx_ingw_msg_mgr.getReqSRRoutingBodyMsg(lz_header_v2,&lx_comm_body,&lx_sr_msg);
    printf("=======PARSING CMD2=========\n");
    printf("Cmd: %d\n",lx_sr_msg.Cmd);
    printf("Seq: %s\n",lx_sr_msg.Seq);
    printf("Calling: %s\n",lx_sr_msg.Calling);
    printf("Called: %s\n",lx_sr_msg.Called);
    printf("Subscriber: %s\n",lx_sr_msg.Subscriber);
    for(i=0;i<ARR_MAX_CNT;i++){
        if(lx_sr_msg.Rerouting[i][0]==0x00)break;
        printf("%d. Rerouting: %s\n",i,lx_sr_msg.Rerouting[i]);
    }	
	

	return 0;

}
#endif

#if 0

int main()
{
	INGW_MSG_MANAGER lx_ingw_msg_mgr;
	INGW_FP_HEADER lx_ingw_read_header;
	INGW_FP_HEADER lx_ingw_read_header2;
	INGW_COMM_BODY lx_comm_body;
	INGW_COMM_BODY lx_comm_body2;
	REQ_INGW_ARSGW lx_req_ingw_arsgw;

	int  ln_Tid, ln_arsgw_type;
	int  ln_body_size;
	char lz_header_v[1024];
        char lz_body_v[1024];
        char lz_body_size[17];
	char lz_header_v2[1024];
        char lz_body_v2[1024];
        char lz_body_size2[17];
	char lz_header_v3[1024];
        char lz_body_v3[1024];
        char lz_body_size3[17];
	char lz_read_body_buf[1024];
	char lz_read_body_buf2[1024];

	
	memset(lz_body_v,0x00,sizeof(lz_body_v));
        memset(lz_body_size,0x00,sizeof(lz_body_size));
        memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_body_v2,0x00,sizeof(lz_body_v2));
        memset(lz_body_size2,0x00,sizeof(lz_body_size2));
        memset(lz_header_v2,0x00,sizeof(lz_header_v2));
	memset(lz_body_v3,0x00,sizeof(lz_body_v3));
        memset(lz_body_size3,0x00,sizeof(lz_body_size3));
        memset(lz_header_v3,0x00,sizeof(lz_header_v3));

	memset(&lx_ingw_read_header,0x00,sizeof(lx_ingw_read_header));
	memset(lz_read_body_buf,0x00,sizeof(lz_read_body_buf));
	memset(&lx_comm_body,0x00,sizeof(lx_comm_body));
	memset(&lx_ingw_read_header2,0x00,sizeof(lx_ingw_read_header2));
	memset(lz_read_body_buf2,0x00,sizeof(lz_read_body_buf2));
	memset(&lx_comm_body2,0x00,sizeof(lx_comm_body2));
	memset(&lx_req_ingw_arsgw,0x00,sizeof(lx_req_ingw_arsgw));

	setDelimJsonDf();

	ln_Tid = lx_ingw_msg_mgr.createReqArsTransKeepBodyMsg(lz_body_v,"01088889999","0314897777","08012345678",2);

	setBodySizeDf(lz_body_size,strlen(lz_body_v));
        printf("body :\n [%s]\n",lz_body_v);
	lx_ingw_msg_mgr.createHeaderMsg(lz_header_v,INGW_SVC_INFO_REQ_RES,AS_CLI_NAME1,INGW_SVC_ARSGW,lz_body_size);
	printf("header :\n [%s]\n",lz_header_v);

	setTotalMsgDf(lz_header_v,lz_body_v);

	 printf("%s\n",lz_header_v);
	
	//ì‘ë‹µë©”ì‹œì§€keep
	ln_Tid = 2;
	lx_ingw_msg_mgr.createArsTransBodyMsg(lz_body_v2,ln_Tid,200,CMD_ARSGW_EXIT,3);
	setBodySizeDf(lz_body_size2,strlen(lz_body_v2));

	lx_ingw_msg_mgr.createHeaderMsg(lz_header_v2,INGW_SVC_INFO_REQ_RES,INGW_SVC_ARSGW,AS_CLI_NAME1,lz_body_size2);
	setTotalMsgDf(lz_header_v2,lz_body_v2);

	printf("Keep message\n%s\n",lz_header_v2);

	lx_ingw_msg_mgr.getRespHeaderMsg(lz_header_v2,&lx_ingw_read_header);

        printf("===========HEADER PARSING===========\n");
        printf("cmd       = %s\n",lx_ingw_read_header.cmd);
        printf("client    = %s\n",lx_ingw_read_header.client);
        printf("svc       = %s\n",lx_ingw_read_header.svc_name);
        printf("body_size = %s\n",lx_ingw_read_header.body_size);
        printf("====================================\n");

	ln_body_size = atoi(lx_ingw_read_header.body_size);
	printf("body_size = %d\n",ln_body_size);
	memcpy(lz_read_body_buf,lz_header_v2+sizeof(INGW_FP_HEADER),ln_body_size);

	ln_arsgw_type = lx_ingw_msg_mgr.getCmdARSGWBodyMsg(lz_read_body_buf);

	if(ln_arsgw_type == CMD_ARSGW_KEEP){
		printf("CMD_ARSGW_KEEP\n");
	}
	else if(ln_arsgw_type == CMD_ARSGW_EXIT){
		printf("CMD_ARSGW_EXIT\n");

	}
	else if(ln_arsgw_type == CMD_ARSGW){
		printf("CMD_ARSGW\n");

	}
	else{

	}

	//Create ARSGWREQ Message
	ln_Tid = lx_ingw_msg_mgr.createArsgwReqBodyMsg(lz_body_v3,"01011112222","024221234","08012345678" , "01011112222","024221234","9990116546677",2,303,12);	
	setBodySizeDf(lz_body_size3,strlen(lz_body_v3));
	lx_ingw_msg_mgr.createHeaderMsg(lz_header_v3,INGW_SVC_INFO_REQ_RES,INGW_SVC_ARSGW,AS_CLI_NAME1,lz_body_size3);
        setTotalMsgDf(lz_header_v3,lz_body_v3);

	printf("%s\n",lz_header_v3);
//RSGWREQ Message parsing
	lx_ingw_msg_mgr.getRespHeaderMsg(lz_header_v3,&lx_ingw_read_header2);
	printf("===========HEADER PARSING===========\n");
        printf("cmd       = %s\n",lx_ingw_read_header2.cmd);
        printf("client    = %s\n",lx_ingw_read_header2.client);
        printf("svc       = %s\n",lx_ingw_read_header2.svc_name);
        printf("body_size = %s\n",lx_ingw_read_header2.body_size);
        printf("====================================\n");
	ln_body_size = atoi(lx_ingw_read_header2.body_size);
	 printf("body_size = %d\n",ln_body_size);
        memcpy(lz_read_body_buf2,lz_header_v3+sizeof(INGW_FP_HEADER),ln_body_size);

	lx_ingw_msg_mgr.getArsgwReqBodyMsg(lz_read_body_buf2,&lx_comm_body2,&lx_req_ingw_arsgw);

	printf("===========Body PARSING===========\n");
	printf("svc = %d, tid = %d, seq = %d, result = %d\n",lx_comm_body2.svc,lx_comm_body2.tid,lx_comm_body2.seq,lx_comm_body2.result);

	printf("body cmd   = %d\n",lx_req_ingw_arsgw.Cmd);
	printf("Calling    = %s\n",lx_req_ingw_arsgw.Calling);
	printf("Called     = %s\n",lx_req_ingw_arsgw.Called);
	printf("Subscriber = %s\n",lx_req_ingw_arsgw.Subscriber);
	printf("PayCalling = %s\n",lx_req_ingw_arsgw.PayCalling);
	printf("PayCalled  = %s\n",lx_req_ingw_arsgw.PayCalled);
	printf("PayId      = %s\n",lx_req_ingw_arsgw.PayId);
	printf("AsTid      = %d\n",lx_req_ingw_arsgw.AsTid);
	printf("PaySvcKey  = %d\n",lx_req_ingw_arsgw.PaySvcKey);
	printf("====================================\n");
	
		


			
	
	return 0;

}

#endif

#if 0
int main()
{

	INGW_MSG_MANAGER lx_ingw_msg_mgr;

	char lz_header_v[1024];
	char lz_body_v[1024];
	char lz_body_size[17];
	
	////LBS RESPONSE MSG
	char lz_res_lbs[4][CMD_SIZE];
	char lz_area_code[CMD_SIZE];
	char lz_lbs_header_v[1024],lz_lbs_body_v[1024];
	char lz_lbs_body_size[17];

	memset(lz_res_lbs,0x00,sizeof(lz_res_lbs));
	memset(lz_area_code,0x00,sizeof(lz_area_code));
	memset(lz_lbs_header_v,0x00,sizeof(lz_lbs_header_v));
	memset(lz_lbs_body_v,0x00,sizeof(lz_lbs_body_v));
	memset(lz_lbs_body_size,0x00,sizeof(lz_lbs_body_size));	

	///
	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	setDelimJsonDf();

	/*create body*/
	lx_ingw_msg_mgr.createReqLBSBodyMsg(lz_body_v,"01077885566","07012345678");
	setBodySizeDf(lz_body_size,strlen(lz_body_v));
	printf("body :\n [%s]\n",lz_body_v);
	/*create header*/
	lx_ingw_msg_mgr.createHeaderMsg(lz_header_v,"GW2_SND","AS12","LBSCGW",lz_body_size);
	printf("header :\n [%s]\n",lz_header_v);

	setTotalMsgDf(lz_header_v,lz_body_v);

	printf("==============LBS Request msg===================\n");
	printf("%s\n",lz_header_v);
	printf("========================================\n");

	/*LBS RESPONSE MSG CREATE*/
	strcpy((char *)&lz_res_lbs[0],"GF1111");
	strcpy((char *)&lz_res_lbs[1],"GS2222");
	strcpy((char *)&lz_res_lbs[2],"234564");
	strcpy((char *)&lz_res_lbs[3],"998877");

	lx_ingw_msg_mgr.createRespLBSBodyMsg(lz_lbs_body_v,1,0, 6, 0,lz_res_lbs, "2233442255");

	printf("LBS body :\n [%s]\n",lz_lbs_body_v);	
	
	setBodySizeDf(lz_lbs_body_size,strlen(lz_lbs_body_v));

	printf("lz_lbs_body_size = %s\n",lz_lbs_body_size);
	lx_ingw_msg_mgr.createHeaderMsg(lz_lbs_header_v,INGW_SERVICE_REG_OK,INGW_SVC_LBS,AS_CLI_NAME1,lz_lbs_body_size);
	setTotalMsgDf(lz_lbs_header_v,lz_lbs_body_v);

	printf("MSG: %s\n",lz_lbs_header_v);

	/*LBS RESPONSE PARSING*/
	INGW_FP_HEADER lx_ingw_read_header;
	INGW_COMM_BODY lx_ingw_comm_body;
	INGW_LBS_BODY  lx_ingw_lbs_body;

	char lz_res_lbs_body_buf[1024];
	char lz_res_lbs_body_size[17];
	int ln_res_lbs_body_s;

	memset(lz_res_lbs_body_buf,0x00,sizeof(lz_res_lbs_body_buf));
	memset(lz_res_lbs_body_size,0x00,sizeof(lz_res_lbs_body_size));
	memset(&lx_ingw_comm_body,0x00,INGW_COMM_BODY_SIZE);
	memset(&lx_ingw_lbs_body,0x00,INGW_LBS_BODY_SIZE);

	lx_ingw_msg_mgr.getRespHeaderMsg(lz_lbs_header_v,&lx_ingw_read_header);

	printf("===========HEADER PARSING===========\n");
	printf("cmd       = %s\n",lx_ingw_read_header.cmd);
	printf("client    = %s\n",lx_ingw_read_header.client);
	printf("svc       = %s\n",lx_ingw_read_header.svc_name);
	printf("body_size = %s\n",lx_ingw_read_header.body_size);
	printf("====================================\n");
/*
*/
	ln_res_lbs_body_s = atoi((char *)&lx_ingw_read_header.body_size);
	memcpy(lz_res_lbs_body_buf,lz_lbs_header_v+INGW_FP_HEADER_SIZE,ln_res_lbs_body_s);

	printf("lz_res_lbs_body_buf = [%s]\n",lz_res_lbs_body_buf);
	lx_ingw_msg_mgr.getRespLBSBodyMsg(lz_res_lbs_body_buf,&lx_ingw_comm_body,&lx_ingw_lbs_body);

	printf("==================LBS RESPONSE MSG PARSING========================\n");
	printf("Tid = %d, Seq = %d, Svc = %d, Result = %d\n",lx_ingw_comm_body.tid,lx_ingw_comm_body.seq,lx_ingw_comm_body.svc,lx_ingw_comm_body.result);
	printf("KtAreaCodeL1 = %s\n",lx_ingw_lbs_body.KtAreaCodeL1);	
	printf("KtAreaCodeL2 = %s\n",lx_ingw_lbs_body.KtAreaCodeL2);	
	printf("KtAreaCodeL3 = %s\n",lx_ingw_lbs_body.KtAreaCodeL3);	
	printf("KtAreaCodeL4 = %s\n",lx_ingw_lbs_body.KtAreaCodeL4);	
	printf("AreaCode = %s\n",lx_ingw_lbs_body.AreaCode);	
	printf("==================LBS RESPONSE MSG PARSING END=====================\n");

	printf("MSG: %s\n",lz_lbs_header_v);

	return 0;
}

#endif

