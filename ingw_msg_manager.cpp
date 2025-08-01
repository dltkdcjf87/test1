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
	strcpy(m_ingw_svc_list[0],INGW_SVC_LBS);
	strcpy(m_ingw_svc_list[1],INGW_SVC_PB);
	strcpy(m_ingw_svc_list[2],INGW_SVC_SMS);
	strcpy(m_ingw_svc_list[3],INGW_SVC_VD);
	strcpy(m_ingw_svc_list[4],INGW_SVC_PPDB);
	strcpy(m_ingw_svc_list[5],INMG_SVC_PVSMS); //MIN 20180212 ADD
	strcpy(m_ingw_svc_list[6],INGW_SVC_VACCINE); //20220110 VACCINEPASS add
	strcpy(m_ingw_svc_list[7],INGW_SVC_SMALLORDER); //20220126 SMALLORDER add
	strcpy(m_ingw_svc_list[8],INGW_SVC_CALLPAY); //20220930 CALLPAY add
    /* Service Stop
	strcpy(m_ingw_svc_list[6],INGW_SVC_ARSGW);
	strcpy(m_ingw_svc_list[7],INGW_SVC_SR);
	strcpy(m_ingw_svc_list[8],INGW_SVC_INFE); //MIN 20180212 ADD
    */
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
// 20220110 VACCINEPASS add
// 20220126 CustName, CustNo add
int INGW_MSG_MANAGER::createReqVACCINEBodyMsg(char *az_body_buf, int az_cmd, char *az_calling, char *az_callback, char *az_called, char *az_rcscallback, char *az_callid, int az_smsplatform, char *az_custname, char *az_custno)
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

    setValueIntJsonDf(lz_str_v,"Svc",AS_080_SVC_CODE); 
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setValueObjectJsonDf(lz_obj_v,"Msg",1);
    
    setValueIntJsonDf(lz_str_v,"Cmd",az_cmd);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Callback",az_callback);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Called",az_called);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setValueStrJsonDf(lz_str_v,"RcsCallback",az_rcscallback);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"CallId",az_callid);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"SmsPlatform",az_smsplatform);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    // 20220126 CustName, CustNo add
    setValueStrJsonDf(lz_str_v,"CustName",az_custname);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"CustNo",az_custno);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return ln_Tid;

}
// 20220126 SMALLORDER add
int INGW_MSG_MANAGER::createReqSMALLORDERBodyMsg(char *az_body_buf, int az_cmd, char *az_calling, char *az_callback, char *az_called, char *az_rcscallback, char *az_callid, int az_smsplatform, char *az_custname, char *az_custno)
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

    setValueIntJsonDf(lz_str_v,"Svc",AS_080_SVC_CODE);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueIntJsonDf(lz_str_v,"Cmd",az_cmd);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Callback",az_callback);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Called",az_called);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"RcsCallback",az_rcscallback);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"CallId",az_callid);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"SmsPlatform",az_smsplatform);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"CustName",az_custname);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"CustNo",az_custno);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return ln_Tid;
}
// 20220930 CALLPAY add
int INGW_MSG_MANAGER::createReqCALLPAYBodyMsg(char *az_body_buf, int az_cmd, char *az_callingnb, char *az_callednb, char *az_custno, char *az_callbacknb, char *az_servopt, char *az_userclass, int az_freesscnt, int az_useamt, char *az_terminalnb, char *az_busnb, char *az_officename)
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

    setValueIntJsonDf(lz_str_v,"Svc",AS_080_SVC_CODE); 
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    if(az_cmd == 3) {
        setValueIntJsonDf(lz_str_v,"Cmd",az_cmd);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
    } else {  
        setValueIntJsonDf(lz_str_v,"Cmd",az_cmd);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"CallingNb",az_callingnb);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"CalledNb",az_callednb);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"CustNo",az_custno);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v)); 

        setValueStrJsonDf(lz_str_v,"CallbackNb",az_callbacknb);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"ServOpt",az_servopt);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"UserClass",az_userclass);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"FreeSsCnt",az_freesscnt);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueIntJsonDf(lz_str_v,"UseAmt",az_useamt);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"TerminalNb",az_terminalnb);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"BusNb",az_busnb);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"OfficeName",az_officename);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
    } 

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return ln_Tid;

}

//add hwang
int INGW_MSG_MANAGER::getHBMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body, char* hb_status)
{
    char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;
    char m_hbstatus[10];


    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));
    memset(m_hbstatus, 0x00, sizeof(m_hbstatus));

    ln_ret = getValueStrJsonDf(az_lbs_body_msg, "Status", m_hbstatus);
    CHECKFIELD(ln_ret);

    strcpy(hb_status, m_hbstatus);
    return 0;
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
int INGW_MSG_MANAGER::createReqSRReroutingBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_cmd,char *az_seq, char *az_calling, char *az_called, char *az_subscriber)
{   
    
    char lz_str_v[512];
    char lz_obj_v[1024];
    
    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));
    
    setBodyMsgDf(az_body_buf,"",1);
//	ln_Tid = getValueTidJsonDf();
//    setValueIntJsonDf(lz_str_v,"Tid",ln_Tid);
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
    
    setValueIntJsonDf(lz_str_v,"Cmd",an_cmd); //1,11,12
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

    return 0;
}
/*2015.10.19 MIN - INGW NEW MSG ADD
 *MSG: CCGENESYSGW
*/
/*È£ºÐ¹è °á°ú,ÅëÈ­Áß´ÙÀÚÅëÈ­Ã³¸®°á°ú*/
int INGW_MSG_MANAGER::createReqSRRTResBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_cmd ,char *az_seq, char *az_calling, char *az_called, char *az_subscriber,char (*az_rt_num_list)[CTN_MAX_LEN],char (*az_ret_num_list)[CTN_MAX_LEN],int an_list_cnt,char *az_start_time,char *az_end_time)
{
//    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
   // setValueIntJsonDf(lz_str_v,"Tid",an_tid);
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
int INGW_MSG_MANAGER::createSRCallExitBodyMsg(char *az_body_buf,LLONG_INT an_tid,char *az_seq, char *az_calling, char *az_called, char *az_subscriber,char *az_rt_num,char *az_start_time,char *az_end_time)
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

    setValueIntJsonDf(lz_str_v,"Cmd",10);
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

    setValueStrJsonDf(lz_str_v,"RoutingNumbers",az_rt_num);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));


    setValueStrJsonDf(lz_str_v,"StartTime",az_start_time);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"EndTime",az_end_time);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    memset(lz_str_v,0x00,sizeof(lz_str_v));


    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return 0;
}

/*****************************************
 * 2016.10.26 MIN - INGW NEW MSG ADD
 * MSG: INVDSGW
 *****************************************/
int INGW_MSG_MANAGER::createReqVDReroutingBodyMsg(char *az_body_buf,LLONG_INT an_tid,char *az_seq,char *az_calling,char *az_rt_num)
{
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
    // setValueIntJsonDf(lz_str_v,"Tid",an_tid);
    setValueLLongJsonDf(lz_str_v,"Tid",an_tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_VD_SVC_CODE);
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

    setValueStrJsonDf(lz_str_v,"RoutingNumber",az_rt_num);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return 0;
}

int INGW_MSG_MANAGER::createResVDReroutingBodyMsg(char *az_body_buf,LLONG_INT an_tid,char *az_calling,int an_result)
{
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
    // setValueIntJsonDf(lz_str_v,"Tid",an_tid);
    setValueLLongJsonDf(lz_str_v,"Tid",an_tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_VD_SVC_CODE);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueIntJsonDf(lz_str_v,"Cmd",7);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",an_result);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,lz_obj_v,3);

    return 0;
}
/*MIN 20180212: INFE MSG ADD*/

//Âø½ÅÈ£ Á¦¾î ½ÃÀÛ ¿äÃ»(INAS -> INGW)
int INGW_MSG_MANAGER::createINFECCStartBodyMsg(char *az_body_buf,char *az_astid,char *az_calling,char *az_called,char *az_subscriber)
{
	return createINFEBodyMsg(az_body_buf,0,0,CMD_INFE_CC_START,az_astid,az_calling,az_called,az_subscriber);
}
//Âø½ÅÈ£ Á¦¾î »óÅÂ ¾÷µ¥ÀÌÆ®¿äÃ»(INAS -> INGW)
int INGW_MSG_MANAGER::createINFEStatusUpdateBodyMsg(char *az_body_buf,char *az_astid,char *az_calling,char *az_called,char *az_subscriber)
{
    return createINFEBodyMsg(az_body_buf,0,0,CMD_INFE_CC_UPDATE,az_astid,az_calling,az_called,az_subscriber);
}
//Âø½ÅÈ£ Á¦¾î»óÅÂ Á¶È¸ ÀÀ´ä (INAS -> INGW)
int INGW_MSG_MANAGER::createINFEStatusSelectResBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_seq,char *az_astid,char *az_calling,char *az_called,char *az_subscriber,int an_status)
{    
	return createINFEBodyMsg(az_body_buf,an_tid,an_seq,CMD_INFE_CC_STATUS,az_astid,az_calling,az_called,az_subscriber,an_status);
}
//Âø½ÅÈ£ Á¦¾î Á¾·á ¿äÃ»(INAS -> INGW)
int INGW_MSG_MANAGER::createINFECCEndBodyMsg(char *az_body_buf,char *az_astid,char *az_calling,char *az_called,char *az_subscriber,int an_result)
{    
    return createINFEBodyMsg(az_body_buf,0,0,CMD_INFE_CC_END,az_astid,az_calling,az_called,az_subscriber,0,an_result);
}
//Âø½ÅÈ£ Á¦¾î °á°ú ÅëÁö(INAS -> INGW)
int INGW_MSG_MANAGER::createINFECCResBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_seq, char *az_astid,char *az_calling,char *az_called,char *az_subscriber,int an_result,int an_method_return,char *az_method,int an_method_seq,char *az_routed_number,char *az_routed_callid)
{
    return createINFEBodyMsg(az_body_buf,an_tid,an_seq,CMD_INFE_CC,az_astid,az_calling,az_called,az_subscriber,0,an_result,an_method_return,az_method,an_method_seq,az_routed_number,az_routed_callid);
}
//Âø½ÅÈ£ Á¦¾îACK (INAS -> INGW)
int INGW_MSG_MANAGER::createINFECCAckBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_seq,int an_cmd,char *az_astid,int an_result)
{
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);

    setValueLLongJsonDf(lz_str_v,"Tid",an_tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Seq",an_seq);
	setBodyMsgDf(az_body_buf,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"Result",0);
	setBodyMsgDf(az_body_buf,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

//	setValueIntJsonDf(lz_str_v,"Svc",AS_FE_SVC_CODE); // 080ì<84><9c>ë¹<84>ì<8a>¤ì½<94>ë<93><9c> 6
	setValueIntJsonDf(lz_str_v,"Svc",AS_15XX_SVC_CODE); // 080ì<84><9c>ë¹<84>ì<8a>¤ì½<94>ë<93><9c> 6
	setBodyMsgDf(az_body_buf,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueStrJsonDf(lz_str_v,"API","termCallControl");
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Cmd",an_cmd);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"AsTid",az_astid);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",an_result);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

	setBodyMsgDf(az_body_buf,lz_obj_v,3);

	return 0;
}



int INGW_MSG_MANAGER::createINFEBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_seq,int an_cmd,char *az_astid,char *az_calling,char *az_called,char *az_subscriber,int an_status,int an_result,int an_method_return,char *az_method,int an_method_seq,char *az_routed_number,char *az_routed_callid)
{
	LLONG_INT ln_tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);

	if(an_tid != 0) ln_tid = an_tid;
	else ln_tid = getValueTidJsonDf();
    setValueLLongJsonDf(lz_str_v,"Tid",ln_tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Seq",an_seq);
	setBodyMsgDf(az_body_buf,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueIntJsonDf(lz_str_v,"Result",0);
	setBodyMsgDf(az_body_buf,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

//	setValueIntJsonDf(lz_str_v,"Svc",AS_FE_SVC_CODE); // 080ì<84><9c>ë¹<84>ì<8a>¤ì½<94>ë<93><9c> 6
	setValueIntJsonDf(lz_str_v,"Svc",AS_15XX_SVC_CODE); // 080ì<84><9c>ë¹<84>ì<8a>¤ì½<94>ë<93><9c> 6
	setBodyMsgDf(az_body_buf,lz_str_v,2);
	memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueObjectJsonDf(lz_obj_v,"Msg",1);

    setValueStrJsonDf(lz_str_v,"API","termCallControl");
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Cmd",an_cmd);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"AsTid",az_astid);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Calling",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Called",az_called);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueStrJsonDf(lz_str_v,"Subscriber",az_subscriber);
//    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
//    memset(lz_str_v,0x00,sizeof(lz_str_v));

    if(an_cmd==CMD_INFE_CC_STATUS){
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    	memset(lz_str_v,0x00,sizeof(lz_str_v));

		setValueIntJsonDf(lz_str_v,"Status",an_status);
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    	memset(lz_str_v,0x00,sizeof(lz_str_v));
	}
    else if(an_cmd==CMD_INFE_CC_END){
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    	memset(lz_str_v,0x00,sizeof(lz_str_v));

		setValueIntJsonDf(lz_str_v,"Result",an_result);
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    	memset(lz_str_v,0x00,sizeof(lz_str_v));
	}
	else if(an_cmd==CMD_INFE_CC){
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    	memset(lz_str_v,0x00,sizeof(lz_str_v));

		setValueIntJsonDf(lz_str_v,"Result",an_result);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

        setValueStrJsonDf(lz_str_v,"Method",az_method);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

		setValueIntJsonDf(lz_str_v,"MethodSeq",an_method_seq);
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    	memset(lz_str_v,0x00,sizeof(lz_str_v));
		
		if( az_routed_number != NULL){
			setValueStrJsonDf(lz_str_v,"RoutedNumber",az_routed_number);
        	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        	memset(lz_str_v,0x00,sizeof(lz_str_v));
		}
		if( az_routed_callid != NULL){
			setValueStrJsonDf(lz_str_v,"RoutedCallID",az_routed_callid);
        	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        	memset(lz_str_v,0x00,sizeof(lz_str_v));	
		}

		setValueIntJsonDf(lz_str_v,"MethodReturn",an_method_return);
        setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
        memset(lz_str_v,0x00,sizeof(lz_str_v));
    }
	else{
    	setValueObjectJsonDf(lz_obj_v,lz_str_v,3);
    	memset(lz_str_v,0x00,sizeof(lz_str_v));
	}

	setBodyMsgDf(az_body_buf,lz_obj_v,3);

	return ln_tid;
}



int INGW_MSG_MANAGER::createSMSBodyMsg_INMG(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, int an_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name)
{
    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
    /*
       setValueIntJsonDf(lz_str_v,"Tid",0);
       setBodyMsgDf(az_body_buf,lz_str_v,2);
     */
    setValueStrJsonDf(lz_str_v,"Tid",az_calling);
    setValueObjectJsonDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_PB_SVC_CODE);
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

    setValueStrJsonDf(lz_str_v,"Text",az_text);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"TextLen",an_text_len);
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


int INGW_MSG_MANAGER::createSMSBodyMsg_INMGV2(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, int an_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name, LLONG_INT tid)
{
    int  ln_Tid;
    char lz_str_v[512];
    char lz_obj_v[1024];

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setBodyMsgDf(az_body_buf,"",1);
    setValueIntJsonDf(lz_str_v,"Tid",tid);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Seq",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Result",0);
    setBodyMsgDf(az_body_buf,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"Svc",AS_PB_SVC_CODE);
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

    setValueStrJsonDf(lz_str_v,"Text",az_text);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
    memset(lz_str_v,0x00,sizeof(lz_str_v));

    setValueIntJsonDf(lz_str_v,"TextLen",an_text_len);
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

int INGW_MSG_MANAGER::createReqPPDBBodyMsg(char *az_body_buf, char *az_calling)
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

	setValueStrJsonDf(lz_str_v,"Calling",az_calling);
	setValueObjectJsonDf(lz_obj_v,lz_str_v,2);
        memset(lz_str_v,0x00,sizeof(lz_str_v));

	setValueStrJsonDf(lz_str_v,"Mdn",az_calling);
    setValueObjectJsonDf(lz_obj_v,lz_str_v,3);

	setBodyMsgDf(az_body_buf,lz_obj_v,3);

	return ln_Tid;
		
}


/*****************************************
 *****************************************/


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
        sprintf(az_seq_kye, "%s%02d%02d%02d%02d%02d%04d", m_as_clint,lxp_local_time->tm_mon+1, lxp_local_time->tm_mday,
                        lxp_local_time->tm_hour, lxp_local_time->tm_min, lxp_local_time->tm_sec,m_seq_cnt);
	
	return;
}


void INGW_MSG_MANAGER::getRespHeaderMsg(char *az_resp_msg,INGW_FP_HEADER *axp_ingw_header)
{
	char lz_temp_v[17];
//	INGW_FP_HEADER lx_ingw_header;

//	memset(&lx_ingw_header,0x00,INGW_FP_HEADER_SIZE);
	memset(lz_temp_v,0x00,sizeof(lz_temp_v));

//	memcpy(&lx_ingw_header,az_resp_msg,INGW_FP_HEADER_SIZE);


	strncpy(lz_temp_v,az_resp_msg,sizeof(lz_temp_v)-sizeof(char));
//	strncpy(lz_temp_v,lx_ingw_header.cmd,sizeof(lz_temp_v)-sizeof(char));
	strRTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,SPACE);
	strncpy(axp_ingw_header->cmd,lz_temp_v,strlen(lz_temp_v));
	axp_ingw_header->cmd[INGW_FP_HEADER_FIELD_SIZE-1]=0x00;
	memset(lz_temp_v,0x00,sizeof(lz_temp_v));

	strncpy(lz_temp_v,az_resp_msg+(INGW_FP_HEADER_FIELD_SIZE-1),sizeof(lz_temp_v)-sizeof(char));
//	strncpy(lz_temp_v,lx_ingw_header.client,sizeof(lz_temp_v)-sizeof(char));
    strRTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,SPACE);
    strncpy(axp_ingw_header->svc_name,lz_temp_v,strlen(lz_temp_v));
	axp_ingw_header->svc_name[INGW_FP_HEADER_FIELD_SIZE-1]=0x00;
    memset(lz_temp_v,0x00,sizeof(lz_temp_v));

//	strncpy(lz_temp_v,lx_ingw_header.svc_name,sizeof(lz_temp_v)-sizeof(char));
	strncpy(lz_temp_v,az_resp_msg+((INGW_FP_HEADER_FIELD_SIZE-1)*2),sizeof(lz_temp_v)-sizeof(char));
    strRTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,SPACE);
    strncpy(axp_ingw_header->client,lz_temp_v,strlen(lz_temp_v));
	axp_ingw_header->client[INGW_FP_HEADER_FIELD_SIZE-1]=0x00;
    memset(lz_temp_v,0x00,sizeof(lz_temp_v));
	
	strncpy(lz_temp_v,az_resp_msg+((INGW_FP_HEADER_FIELD_SIZE-1)*3),sizeof(lz_temp_v)-sizeof(char));
//	strncpy(lz_temp_v,lx_ingw_header.body_size,sizeof(lz_temp_v)-sizeof(char));
    strRTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,LEFT_BRACE);
    strRTrimDf(lz_temp_v,RIGHT_BRACE);
	strncpy(axp_ingw_header->body_size,lz_temp_v,strlen(lz_temp_v));
	axp_ingw_header->body_size[INGW_FP_HEADER_FIELD_SIZE-1]=0x00;

	return;
}

void INGW_MSG_MANAGER::getReqHeaderMsg(char *az_resp_msg,INGW_FP_HEADER *axp_ingw_header)
{
        char lz_temp_v[17];
    //    INGW_FP_HEADER lx_ingw_header;

  //      memset(&lx_ingw_header,0x00,INGW_FP_HEADER_SIZE);
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

//        memcpy(&lx_ingw_header,az_resp_msg,INGW_FP_HEADER_SIZE);

        //strncpy(lz_temp_v,lx_ingw_header.cmd,sizeof(lz_temp_v)-sizeof(char));
	    strncpy(lz_temp_v,az_resp_msg,sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,SPACE);
        strncpy(axp_ingw_header->cmd,lz_temp_v,strlen(lz_temp_v));
        axp_ingw_header->cmd[INGW_FP_HEADER_FIELD_SIZE-1]=0x00;
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

   //     strncpy(lz_temp_v,lx_ingw_header.client,sizeof(lz_temp_v)-sizeof(char));
	    strncpy(lz_temp_v,az_resp_msg+(INGW_FP_HEADER_FIELD_SIZE-1),sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,SPACE);
        strncpy(axp_ingw_header->client,lz_temp_v,strlen(lz_temp_v));
        axp_ingw_header->client[INGW_FP_HEADER_FIELD_SIZE-1]=0x00;
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

   //     strncpy(lz_temp_v,lx_ingw_header.svc_name,sizeof(lz_temp_v)-sizeof(char));
	strncpy(lz_temp_v,az_resp_msg+((INGW_FP_HEADER_FIELD_SIZE-1)*2),sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,SPACE);
        strncpy(axp_ingw_header->svc_name,lz_temp_v,strlen(lz_temp_v));
        axp_ingw_header->svc_name[INGW_FP_HEADER_FIELD_SIZE-1]=0x00;
        memset(lz_temp_v,0x00,sizeof(lz_temp_v));

        //strncpy(lz_temp_v,lx_ingw_header.body_size,sizeof(lz_temp_v)-sizeof(char));
	    strncpy(lz_temp_v,az_resp_msg+((INGW_FP_HEADER_FIELD_SIZE-1)*3),sizeof(lz_temp_v)-sizeof(char));
        strRTrimDf(lz_temp_v,SPACE);
    strLTrimDf(lz_temp_v,SPACE);
        strLTrimDf(lz_temp_v,LEFT_BRACE);
        strRTrimDf(lz_temp_v,RIGHT_BRACE);
        strncpy(axp_ingw_header->body_size,lz_temp_v,strlen(lz_temp_v));
        axp_ingw_header->body_size[INGW_FP_HEADER_FIELD_SIZE-1]=0x00;

        return;
}
/*NEW FUNCION*/
void INGW_MSG_MANAGER::getRespHBBodyMsg(char *az_body_msg, char* az_svc_name,char *ac_status)
{
	char lz_str_buf[512];
    int ln_ret;

    memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	ln_ret = getValueStrJsonDf(az_body_msg,az_svc_name,lz_str_buf);
    if(ln_ret < 0) (*ac_status) = 'B';
	else (*ac_status) = lz_str_buf[0];

	return;
}

void INGW_MSG_MANAGER::setIngwSvcList(int an_seq,char *az_svc_name)
{
	strcpy(az_svc_name,(char *)&m_ingw_svc_list[an_seq]);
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

int INGW_MSG_MANAGER::getCmdBodyMsg(char *az_body_msg)
{
	int ln_cmd,ln_ret;
        char lz_obj_v[1024],lz_str_buf[512];

        memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueObjectJsonDf(az_body_msg,"Msg",lz_obj_v);
	CHECKFIELD(ln_ret);
        ln_cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");


        return ln_cmd;
}

int INGW_MSG_MANAGER::getCmdARSGWBodyMsg(char *az_ars_body_msg)
{
    return getCmdBodyMsg(az_ars_body_msg);
}

int INGW_MSG_MANAGER::getCmdINFEBodyMsg(char *az_body_msg)
{
        return getCmdBodyMsg(az_body_msg);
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
        CHECKFIELD(ln_ret);

        return 0;
}

/*****************************************
 * 2016.10.26 MIN - INGW NEW MSG ADD
 * MSG: INVDSGW
 *****************************************/
int INGW_MSG_MANAGER::getResVDReroutingBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,void *axp_vd_msg)
{
    char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;
    int ln_cmd;

    VD_MSG_CMD4 *lxp_vd_msg4;
    VD_MSG_CMD6 *lxp_vd_msg6;

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));

    lxp_vd_msg4 = (VD_MSG_CMD4 *)axp_vd_msg;
    lxp_vd_msg6 = (VD_MSG_CMD6 *)axp_vd_msg;

    axp_comm_body->tid = getValueNumberJsonDf(az_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid);
    axp_comm_body->seq = getValueNumberJsonDf(az_body_msg,"Seq");
    axp_comm_body->svc = getValueNumberJsonDf(az_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
    axp_comm_body->result = getValueNumberJsonDf(az_body_msg,"Result");

    ln_ret = getValueObjectJsonDf(az_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);
    ln_cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(ln_cmd);

    if(ln_cmd == 4){
        lxp_vd_msg4->Cmd = ln_cmd;
        ln_ret = getValueStrJsonDf(lz_obj_v,"Seq",lz_str_buf);
        CHECKFIELD(ln_ret);
        strcpy(lxp_vd_msg4->Seq,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
        CHECKFIELD(ln_ret);
        strcpy(lxp_vd_msg4->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	ln_ret = getValueStrJsonDf(lz_obj_v,"Result",lz_str_buf);
        CHECKFIELD(ln_ret);
        lxp_vd_msg4->Result = atoi(lz_str_buf);
/*
        lxp_vd_msg4->Result = getValueNumberJsonDf(lz_obj_v,"Result");
        CHECKFIELD(lxp_vd_msg4->Result);
*/	
    }
    else{
        lxp_vd_msg6->Cmd = ln_cmd;
	ln_ret = getValueStrJsonDf(lz_obj_v,"Seq",lz_str_buf);
        CHECKFIELD(ln_ret);
        strcpy(lxp_vd_msg6->Seq,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
        CHECKFIELD(ln_ret);
        strcpy(lxp_vd_msg6->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"RoutingNumber",lz_str_buf);
        CHECKFIELD(ln_ret);
        strcpy(lxp_vd_msg6->RoutingNumber,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	ln_ret = getValueStrJsonDf(lz_obj_v,"Result",lz_str_buf);
        CHECKFIELD(ln_ret);
        lxp_vd_msg6->Result = atoi(lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
/*
        lxp_vd_msg6->Result = getValueNumberJsonDf(lz_obj_v,"Result");
        CHECKFIELD(lxp_vd_msg6->Result);
*/
        ln_ret = getValueStrJsonDf(lz_obj_v,"Keyword",lz_str_buf);
        if(ln_ret < 0){
                ln_ret = getValueStrJsonDf(lz_obj_v,"SubNumber",lz_str_buf);
                CHECKFIELD(ln_ret);
		strcpy(lxp_vd_msg6->SubNumber,lz_str_buf);
        	return 0;
	}
        strcpy(lxp_vd_msg6->Keyword,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"SubNumber",lz_str_buf);
	if(ln_ret==0) return -1;//Keyword, SubNumber µÑ´Ù Æ÷ÇÔ µÉ ¼ö´Â ¾ø´Ù.	
    }

    return 0;
}

/*MIN 20180212: INFE MSG ADD*/
//int INGW_MSG_MANAGER::getCmdINFEBodyMsg(char *az_body_msg)
//{
//        return getCmdBodyMsg(az_body_msg);
//}

int INGW_MSG_MANAGER::getINFECCStartResBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,INFE_CC_START_RES *axp_res_infe)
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

        ln_ret = getValueStrJsonDf(lz_obj_v,"API",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_res_infe->API,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        axp_res_infe->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(axp_res_infe->Cmd);

        ln_ret = getValueStrJsonDf(lz_obj_v,"AsTid",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_res_infe->AsTid,lz_str_buf);

        return 0;
}

int INGW_MSG_MANAGER::getINFECCReqBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,INFE_CC_REQ *axp_req_infe)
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

        ln_ret = getValueStrJsonDf(lz_obj_v,"API",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->API,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        axp_req_infe->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(axp_req_infe->Cmd);

        ln_ret = getValueStrJsonDf(lz_obj_v,"AsTid",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->AsTid,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Called",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->Called,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Subscriber",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->Subscriber,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	ln_ret = getValueArrayJsonDf(lz_obj_v,"RoutingNumbers",lz_str_buf);
        if(ln_ret == 0) getArrayStrJsonDf(lz_str_buf,axp_req_infe->RoutingNumbers);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	ln_ret = getValueStrJsonDf(lz_obj_v,"Method",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->Method,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	axp_req_infe->MethodSeq = getValueNumberJsonDf(lz_obj_v,"MethodSeq");
    CHECKFIELD(axp_req_infe->Cmd);

	ln_ret = getValueArrayJsonDf(lz_obj_v,"MethodParam",lz_str_buf);
        if(ln_ret == 0) getArrayStrJsonDf(lz_str_buf,axp_req_infe->MethodParam);
  
      return 0;
}

int INGW_MSG_MANAGER::getINFEStatusSelectReqBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,INFE_CC_STATUS_REQ *axp_req_infe)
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

        ln_ret = getValueStrJsonDf(lz_obj_v,"API",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->API,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        axp_req_infe->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(axp_req_infe->Cmd);

        ln_ret = getValueStrJsonDf(lz_obj_v,"AsTid",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->AsTid,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Calling",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->Calling,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Called",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->Called,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        ln_ret = getValueStrJsonDf(lz_obj_v,"Subscriber",lz_str_buf);
    CHECKFIELD(ln_ret);
        strcpy(axp_req_infe->Subscriber,lz_str_buf);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
  
      return 0;
}

int INGW_MSG_MANAGER::getRespPPDBBodyMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_PPDB_BODY *axp_ppdb_body)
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


	ln_ret = getValueObjectJsonDf(az_lbs_body_msg,"Msg",lz_obj_v);
	CHECKFIELD(ln_ret);

	ln_ret = getValueStrJsonDf(lz_obj_v,"Mdn",lz_str_buf);
	CHECKFIELD(ln_ret);	
	strcpy(axp_ppdb_body->Mdn,lz_str_buf);
	memset(lz_str_buf,0x00,sizeof(lz_str_buf));
	
	ln_ret = getValueStrJsonDf(lz_obj_v,"Operator",lz_str_buf);	
	if(ln_ret == 0) strcpy(axp_ppdb_body->Operator,lz_str_buf);
	memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	axp_ppdb_body->Type = getValueNumberJsonDf(lz_obj_v,"Type");
	
	axp_ppdb_body->Addr = getValueNumberJsonDf(lz_obj_v,"Adr");

	return 0;
}
// 20220110 VACCINEPASS add
int INGW_MSG_MANAGER::getRespVACCINEBodyMsg(char *az_VACCINE_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_VACCINE_BODY *axp_VACCINE_body)
{
    char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));
    
    axp_comm_body->tid = getValueNumberJsonDf(az_VACCINE_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid); 
    axp_comm_body->seq = getValueNumberJsonDf(az_VACCINE_body_msg,"Seq");
    axp_comm_body->svc = getValueNumberJsonDf(az_VACCINE_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
    axp_comm_body->result = getValueNumberJsonDf(az_VACCINE_body_msg,"Result");
    CHECKFIELD(axp_comm_body->result);


    ln_ret = getValueObjectJsonDf(az_VACCINE_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);


    axp_VACCINE_body->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(ln_ret);
//  printf("%s\n",axp_VACCINE_body->Result);

    ln_ret = getValueStrJsonDf(lz_obj_v,"Result",lz_str_buf);
    CHECKFIELD(ln_ret);
    strcpy(axp_VACCINE_body->Result,lz_str_buf);
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));
//  printf("%s\n",axp_VACCINE_body->Result);
    
    ln_ret = getValueStrJsonDf(lz_obj_v,"ResultCode",lz_str_buf);
    CHECKFIELD(ln_ret);
    strcpy(axp_VACCINE_body->ResultCode,lz_str_buf);
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));
//  printf("%s\n",axp_VACCINE_body->ResultCode);
    
    return 0;
}
// 20220126 SMALLORDERPASS add
int INGW_MSG_MANAGER::getRespSMALLORDERBodyMsg(char *az_SMALLORDER_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_SMALLORDER_BODY *axp_SMALLORDER_body)
{
    char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));

    axp_comm_body->tid = getValueNumberJsonDf(az_SMALLORDER_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid);
    axp_comm_body->seq = getValueNumberJsonDf(az_SMALLORDER_body_msg,"Seq");
    axp_comm_body->svc = getValueNumberJsonDf(az_SMALLORDER_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
    axp_comm_body->result = getValueNumberJsonDf(az_SMALLORDER_body_msg,"Result");
    CHECKFIELD(axp_comm_body->result);


    ln_ret = getValueObjectJsonDf(az_SMALLORDER_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);


    axp_SMALLORDER_body->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(ln_ret);
//  printf("%s\n",axp_SMALLORDER_body->Result);

    ln_ret = getValueStrJsonDf(lz_obj_v,"Result",lz_str_buf);
    CHECKFIELD(ln_ret);
    strcpy(axp_SMALLORDER_body->Result,lz_str_buf);
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));
//  printf("%s\n",axp_SMALLORDER_body->Result);

    ln_ret = getValueStrJsonDf(lz_obj_v,"ResultCode",lz_str_buf);
    CHECKFIELD(ln_ret);
    strcpy(axp_SMALLORDER_body->ResultCode,lz_str_buf);
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));
//  printf("%s\n",axp_SMALLORDER_body->ResultCode);

    return 0;
}
// 20220930 CALLPAY add
int INGW_MSG_MANAGER::getRespCALLPAYBodyMsg(char *az_CALLPAY_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_CALLPAY_BODY *axp_CALLPAY_body)
{
    char lz_obj_v[1024],lz_str_buf[512];
    int ln_ret;

    memset(lz_obj_v,0x00,sizeof(lz_obj_v));
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));

    axp_comm_body->tid = getValueNumberJsonDf(az_CALLPAY_body_msg,"Tid");
    CHECKFIELD(axp_comm_body->tid); 
    axp_comm_body->seq = getValueNumberJsonDf(az_CALLPAY_body_msg,"Seq");
    axp_comm_body->svc = getValueNumberJsonDf(az_CALLPAY_body_msg,"Svc");
    CHECKFIELD(axp_comm_body->svc);
    axp_comm_body->result = getValueNumberJsonDf(az_CALLPAY_body_msg,"Result");
    CHECKFIELD(axp_comm_body->result);


    ln_ret = getValueObjectJsonDf(az_CALLPAY_body_msg,"Msg",lz_obj_v);
    CHECKFIELD(ln_ret);


    axp_CALLPAY_body->Cmd = getValueNumberJsonDf(lz_obj_v,"Cmd");
    CHECKFIELD(ln_ret);
    //  printf("%s\n",axp_CALLPAY_body->Result);

    ln_ret = getValueStrJsonDf(lz_obj_v,"Result",lz_str_buf);
    CHECKFIELD(ln_ret);
    strcpy(axp_CALLPAY_body->Result,lz_str_buf);
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));
    //  printf("%s\n",axp_CALLPAY_body->Result);

/*
    ln_ret = getValueStrJsonDf(lz_obj_v,"ResultCode",lz_str_buf);
    CHECKFIELD(ln_ret);
    strcpy(axp_CALLPAY_body->ResultCode,lz_str_buf);
    memset(lz_str_buf,0x00,sizeof(lz_str_buf));
    //  printf("%s\n",axp_CALLPAY_body->ResultCode);
*/

    return 0;
}

#if 0
int main()
{

        char lz_cmd1[]="{\"Tid\": 0,\"Seq\": 0,\"Result\": 0,\"Svc\": 12,\"Msg\": {\"API\": \"termCallControl\",\"Cmd\": 1,\"AsTid\": \"AS110191738271\"}}";
        char lz_cmd3[]="{\"Tid\": 0,\"Seq\": 0,\"Result\": 0,\"Svc\": 12,\"Msg\": {\"API\": \"termCallControl\",\"Cmd\": 1,\"AsTid\": \"AS110191738271\",\"Calling\": \"024156721\",\"Called\": \"01044556677\",\"Subscriber\": \"18114099\"}}";
        char lz_cmd10[]="{\"Tid\": 0,\"Seq\": 0,\"Result\": 0,\"Svc\": 12,\"Msg\": {\"API\": \"termCallControl\",\"Cmd\": 1,\"AsTid\": \"AS110191738271\",\"Calling\": \"024156721\",\"Called\": \"01044556677\",\"Subscriber\": \"18114099\",\"RoutingNumbers\": [\"01044552299\",\"01044556688\"],\"Method\": \"Rerouting\",\"MethodSeq\": 1,\"MethodParam\": [\"P1\",\"P2\"]}}";

	int ln_ret;

        INGW_MSG_MANAGER lx_ingw_msg_mgr;
        INGW_COMM_BODY lx_comm_body;

	INFE_CC_START_RES lx_infe_cc_start_res;
	INFE_CC_REQ lx_infe_cc;
	INFE_CC_STATUS_REQ lx_infe_cc_status_req;

        char lz_header_v[1024];
        char lz_body_v[1024];
        char lz_body_size[17];
        
        memset(lz_body_v,0x00,sizeof(lz_body_v));
        memset(lz_body_size,0x00,sizeof(lz_body_size));
        memset(lz_header_v,0x00,sizeof(lz_header_v));
        memset(&lx_comm_body,0x00,sizeof(lx_comm_body));
        memset(&lx_infe_cc_start_res,0x00,sizeof(lx_infe_cc_start_res));
        memset(&lx_infe_cc,0x00,sizeof(lx_infe_cc));
        memset(&lx_infe_cc_status_req,0x00,sizeof(lx_infe_cc_status_req));
        
        setDelimJsonDf();

	ln_ret = lx_ingw_msg_mgr.getINFECCStartResBodyMsg(lz_cmd1,&lx_comm_body,&lx_infe_cc_start_res);
	if(ln_ret < 0){
		printf("PARSION ERROR!!!");
	}

	printf("===========Body PARSING===========\n");
        printf("svc = %d, tid = %d, seq = %d, result = %d\n",lx_comm_body.svc,lx_comm_body.tid,lx_comm_body.seq,lx_comm_body.result);

        printf("API    = %s\n",lx_infe_cc_start_res.API);
        printf("cmd   = %d\n",lx_infe_cc_start_res.Cmd);
        printf("AsTid    = %s\n",lx_infe_cc_start_res.AsTid);
        printf("====================================\n");
		
	ln_ret = lx_ingw_msg_mgr.getINFECCReqBodyMsg(lz_cmd10,&lx_comm_body,&lx_infe_cc);
	if(ln_ret < 0){
		printf("PARSION ERROR!!!");
	}
	printf("===========Body PARSING===========\n");
        printf("svc = %d, tid = %d, seq = %d, result = %d\n",lx_comm_body.svc,lx_comm_body.tid,lx_comm_body.seq,lx_comm_body.result);

        printf("API    = %s\n",lx_infe_cc.API);
        printf("cmd   = %d\n",lx_infe_cc.Cmd);
        printf("AsTid    = %s\n",lx_infe_cc.AsTid);
        printf("Calling    = %s\n",lx_infe_cc.Calling);
        printf("Called    = %s\n",lx_infe_cc.Called);
        printf("Subscriber    = %s\n",lx_infe_cc.Subscriber);
        printf("RoutingNumbers    = %s\n",lx_infe_cc.RoutingNumbers[0]);
        printf("RoutingNumbers2    = %s\n",lx_infe_cc.RoutingNumbers[1]);
        printf("Method    = %s\n",lx_infe_cc.Method);
        printf("MethodSeq    = %d\n",lx_infe_cc.MethodSeq);
        printf("MethodParam    = %s\n",lx_infe_cc.MethodParam);
        printf("====================================\n");


	ln_ret = lx_ingw_msg_mgr.getINFEStatusSelectReqBodyMsg(lz_cmd3,&lx_comm_body,&lx_infe_cc_status_req);
	if(ln_ret < 0){
		printf("PARSION ERROR!!!");
	}
	        printf("===========Body PARSING===========\n");
        printf("svc = %d, tid = %d, seq = %d, result = %d\n",lx_comm_body.svc,lx_comm_body.tid,lx_comm_body.seq,lx_comm_body.result);

        printf("API    = %s\n",lx_infe_cc_status_req.API);
        printf("cmd   = %d\n",lx_infe_cc_status_req.Cmd);
        printf("AsTid    = %s\n",lx_infe_cc_status_req.AsTid);
        printf("Calling    = %s\n",lx_infe_cc_status_req.Calling);
        printf("Called    = %s\n",lx_infe_cc_status_req.Called);
        printf("Subscriber    = %s\n",lx_infe_cc_status_req.Subscriber);
        printf("====================================\n");


	lx_ingw_msg_mgr.createINFECCStartBodyMsg(lz_body_v,"AS10223344552324","01011112222","01022223333","18114099");
	printf("createINFECCStartBodyMsg\n");
	printf("%s\n",lz_body_v);
	memset(lz_body_v,0x00,sizeof(lz_body_v));

	lx_ingw_msg_mgr.createINFEStatusSelectResBodyMsg(lz_body_v,146,"AS10223344552324","01011112222","01022223333","18114099",200);	
	printf("createINFEStatusSelectResBodyMsg\n");
	printf("%s\n",lz_body_v);
	memset(lz_body_v,0x00,sizeof(lz_body_v));

	lx_ingw_msg_mgr.createINFEStatusUpdateBodyMsg(lz_body_v,"AS10223344552324","01011112222","01022223333","18114099");
        printf("createINFEStatusUpdateBodyMsg\n");
        printf("%s\n",lz_body_v);
        memset(lz_body_v,0x00,sizeof(lz_body_v));

	lx_ingw_msg_mgr.createINFECCEndBodyMsg(lz_body_v,"AS10223344552324","01011112222","01022223333","18114099",200);
        printf("createINFECCEndBodyMsg\n");
        printf("%s\n",lz_body_v);
        memset(lz_body_v,0x00,sizeof(lz_body_v));

	lx_ingw_msg_mgr.createINFECCResBodyMsg(lz_body_v,148,"AS10223344552324","01011112222","01022223333","18114099",200,1,"rerouting",1);
        printf("createINFECCResBodyMsg\n");
        printf("%s\n",lz_body_v);
        memset(lz_body_v,0x00,sizeof(lz_body_v));
	return 0;
}

#endif

#if 0
int main()
{

	char lz_cmd4[]="{\"Tid\": 0,\"Seq\": 0,\"Result\": 0,\"Svc\": 12,\"Msg\": {\"Cmd\": 4,\"Seq\": \"ASSR110191738271\",\"Calling\": \"024156721\",\"Result\": \"-2\"}}";
//	char lz_cmd6[]="{\"Tid\": 0,\"Seq\": 0,\"Result\": 0,\"Svc\": 12,\"Msg\": {\"Cmd\": 6,\"Seq\": \"ASSR110191738271\",\"Calling\": \"024156721\",\"Result\": \"-2\",\"RoutingNumber\": \"070998877665\",\"Keyword\": \"024131864\"}}";
	char lz_cmd6[]="{\"Tid\": 0,\"Seq\": 0,\"Result\": 0,\"Svc\": 12,\"Msg\": {\"Cmd\": 6,\"Seq\": \"ASSR110191738271\",\"Calling\": \"024156721\",\"Result\": \"-2\",\"RoutingNumber\": \"070998877665\",\"SubNumber\": \"024131864\"}}";
	INGW_MSG_MANAGER lx_ingw_msg_mgr;
	INGW_COMM_BODY lx_comm_body;
	VD_MSG_CMD4 lx_cmd4_body;
	VD_MSG_CMD6 lx_cmd6_body;

	char lz_header_v[1024];
	char lz_body_v[1024];
	char lz_body_size[17];
	
	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(&lx_comm_body,0x00,sizeof(lx_comm_body));
	memset(&lx_cmd4_body,0x00,sizeof(lx_cmd4_body));
	memset(&lx_cmd6_body,0x00,sizeof(lx_cmd6_body));
	
	setDelimJsonDf();

	/*create body*/
	lx_ingw_msg_mgr.createReqVDReroutingBodyMsg(lz_body_v,11111111,"AS12121212","01077779999","07023451234");
	setBodySizeDf(lz_body_size,strlen(lz_body_v));
	printf("body :\n [%s]\n",lz_body_v);
	
	memset(lz_body_v,0x00,sizeof(lz_body_v));
	lx_ingw_msg_mgr.createResVDReroutingBodyMsg(lz_body_v,22222222,"01077779999",200);
	printf("body :\n [%s]\n",lz_body_v);

	
	lx_ingw_msg_mgr.getResVDReroutingBodyMsg(lz_cmd4,&lx_comm_body,&lx_cmd4_body);
	printf("Cmd4: cmd = %d, seq = %s, calling = %s, result = %d\n",lx_cmd4_body.Cmd,lx_cmd4_body.Seq,lx_cmd4_body.Calling,lx_cmd4_body.Result);

	lx_ingw_msg_mgr.getResVDReroutingBodyMsg(lz_cmd6,&lx_comm_body,&lx_cmd6_body);
	printf("Cmd6: cmd = %d, seq = %s, calling = %s, result = %d, RoutingNumber = %s, Keyword = %s, SubNumber = %s\n",lx_cmd6_body.Cmd,lx_cmd6_body.Seq,lx_cmd6_body.Calling,lx_cmd6_body.Result,lx_cmd6_body.RoutingNumber,lx_cmd6_body.Keyword,lx_cmd6_body.SubNumber);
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

