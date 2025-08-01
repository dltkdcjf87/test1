/*****************************************************************
* [ DGM ] version [ V1.0.0 ]                                     * 
*                                                                *
* Copyright �� [2014] kt corp. All rights reserved.              *
*                                                                *
* This is a proprietary software of kt corp, and you             *
* may not use this file except in compliance with license        *
* agreement with kt corp. Any redistribution or use of           *
* this software, with or without modification shall be           *
* strictly prohibited without prior written approval of kt corp, *
* and the copyright notice above does not evidence any actual    *
* or intended publication of such software.                      *
*****************************************************************/


#ifndef __DEFINE_INGW_MSG_H__
#define __DEFINE_INGW_MSG_H__

#include"sp_json.h"

/*INGW 연동 MSG COMMAND*/
#define	INGW_SERVICE_REG	"GW2_REG"
#define INGW_SERVICE_REG_OK	"GW2_OK"
#define INGW_SERVICE_REG_ERR	"GW2_ERR"
#define INGW_SVC_INFO_REQ_RES	"GW2_SND"
#define INGW_HEARTBEAT_REQ_RES	"GW2_HEARTBEAT"
#define INGW_SERVICE_UNREG	"GW2_UNREG"

/*INGW 서비스 명세**/
#define INGW_SVC_PPDB		"PPDBSVC"
#define INGW_SVC_LBS		"LBSCGW"
#define INGW_SVC_REQ		"NEWMD"
#define INGW_SVC_ARSGW		"ARSGW" //금융결제
#define INGW_SVC_PB			"PBGW"
#define INGW_SVC_SMS		"ISMCSMSGW"
#define INGW_SVC_SR			"CCGENESYSGW"
#define INGW_SVC_VD         "VDSGW" //MIN 20161201 INVDSGW -> VDSGW
#define INGW_SVC_VACCINE    "VACCINEGW" // 20220110 VACCINEPASS add


/*ARSGW CMD VALUES*/
#define CMD_ARSGW_KEEP	0x01
#define CMD_ARSGW_EXIT	0x02
#define CMD_ARSGW	0x03

#define CMD_PB_REQ		0x01  //2015.01.07 minwoo
#define CMD_PB_RES		0x01  //2015.01.07 minwoo
#define CMD_PB_RES_RET	0x02  //2015.01.07 minwoo


#define AS_CLI_NAME1		"ASFP19"
#define AS_CLI_NAME2		"ASFP29"


#define AS_1541_SVC_CODE	2
#define AS_15XX_SVC_CODE	3
#define AS_080_SVC_CODE		6
#define AS_FB_SVC_CODE		10 //2015.01.21 minwoo
#define AS_SR_SVC_CODE		11 //2015.09.18 minwoo

#define CHECKFIELD(field) {\
                if(field < 0)\
                {\
                        return -1;\
                }\
        }

#if 1
extern CJsonUtil g_cjson;

#define setHeadCmdMsg(m,v)              g_cjson.setHeaderMsg(m,v,1)
#define setHeadSvcMsg(m,v)              g_cjson.setHeaderMsg(m,v,1)
#define setHeadCliMsg(m,v)              g_cjson.setHeaderMsg(m,v,1)
#define setHeadSizeMsg(m,v)             g_cjson.setHeaderMsg(m,v,2)
    
#define delWSValueJsonDf(v)             g_cjson.delWSValueJson(v) 
#define getTokenJsonDf(m,s,d)           g_cjson.getTokenJson(m,s,d)
#define strLTrimDf(s,d)         g_cjson.strLTrim(s,d)
#define strRTrimDf(s,d)         g_cjson.strRTrim(s,d)
#define strTrimDf(s,d)          g_cjson.strTrim(s,d)
#define getValueNumberJsonDf(m,v)   g_cjson.getValueNumberJson(m,v)
#define getValueStrJsonDf(m,n,v)    g_cjson.getValueStrJson(m,n,v)
#define getValueArrayJsonDf(m,n,v)  g_cjson.getValueArrayJson(m,n,v)
#define getArrayStrJsonDf(m,a)      g_cjson.getArrayStrJson(m,a)
#define getArrayNbJsonDf(m,a)       g_cjson.getArrayNbJson(m,a)
#define getValueStr2JsonDf(m,n,v,t) g_cjson.getValueStr2Json(m,n,v,t)
#define getValueObjectJsonDf(m,n,v) g_cjson.getValueObjectJson(m,n,v)
#define getValueEndPointJsonDf(s,t) g_cjson.getValueEndPointJson(s,t)
#define setBodyMsgDf(b,n,t)     g_cjson.setBodyMsg(b,n,t)
#define setTotalMsgDf(b,m)      g_cjson.setTotalMsg(b,m)
#define setBodySizeDf(s1,s2)        g_cjson.setBodySize(s1,s2)
#define getCheckTypeDf(d)       g_cjson.getCheckType(d)
#define setValueObjectJsonDf(b,n,t) g_cjson.setValueObjectJson(b,n,t)
#define setValueArrayJsonDf(b,n,t)  g_cjson.setValueArrayJson(b,n,t)
#define setValueArrayListJsonDf(b,n,a,c)    g_cjson.setValueArrayListJson(b,n,a,c)
#define convertValueToStrJsonDf(v)  g_cjson.convertValueToStrJson(v)
#define setValueIntJsonDf(b,f,v)    g_cjson.setValueIntJson(b,f,v)
#define setValueStrJsonDf(b,f,v)    g_cjson.setValueStrJson(b,f,v)
#define setDelimJsonDf()        g_cjson.setDelimJson()
#define readMsgDf(m,n)          g_cjson.readMsg(m,n)
#define getValueTidJsonDf()     g_cjson.getValueTidJson()
#define setValueLLongJsonDf(b,f,v)      g_cjson.setValueLLongJson(b,f,v)

#endif

typedef struct _ingw_header2_{
        char cmd[16];
        char client[16];
        char svc_name[16];
        char body_size[16];
}INGW_HEADER;
#define INGW_HEADER_SIZE        sizeof(INGW_HEADER)

typedef struct _ingw_header_{
        char cmd[16];
        char client[16];
        char svc_name[16];
        char body_size[16];
}INGW_FP_HEADER;
#define INGW_FP_HEADER_SIZE        sizeof(INGW_FP_HEADER)

typedef struct _ingw_common_body_{
        LLONG_INT svc;
        LLONG_INT tid;
        LLONG_INT seq;
        LLONG_INT result;
}INGW_COMM_BODY;
#define INGW_COMM_BODY_SIZE     sizeof(INGW_COMM_BODY)

typedef struct _ingw_lbs_body_{
        char KtAreaCodeL1[7];
        char KtAreaCodeL2[7];
        char KtAreaCodeL3[7];
        char KtAreaCodeL4[7];
        char AreaCode[11];
		char Provider[7];
}INGW_LBS_BODY;
#define INGW_LBS_BODY_SIZE      sizeof(INGW_LBS_BODY)


typedef struct _req_ingw_arsgw_{//금융결재 중계 요청
	int  Cmd;
	char Calling[24+1];
	char Called[24+1];
	char Subscriber[24+1];
	char PayCalling[24+1];
	char PayCalled[24+1];
	char PayId[24+1];
//	int  PayId;
	int  AsTid;
	int  PaySvcKey;
}REQ_INGW_ARSGW;
#define REQ_INGW_ARSGW_SIZE 	sizeof(REQ_INGW_ARSGW)

typedef struct _res_ingw_arsgw_{
        int  Cmd;
        int  AsTid;
}RES_INGW_ARSGW;
#define RES_INGW_ARSGW_SIZE	sizeof(RES_INGW_ARSGW)

typedef struct _req_ingw_arsgw_keep_{
	int  Cmd;
        char Calling[24+1];
        char Called[24+1];
        char Subscriber[24+1];
	int  AsTid;
}REQ_INGW_ARSGW_KEEP;
#define REQ_INGW_ARSGW_KEEP_SIZE  sizeof(REQ_INGW_ARSGW_KEEP)


//15.1.21 minwoo add
typedef struct _req_ingw_rerouting_{
	int Cmd;
	char Calling[24+1];
	char Seq[63+1];
	char Passwd[44+1];
	int Payment;
	LLONG_INT seq;	
}REQ_INGW_REROUTING;
#define REQ_INGW_REROUTING_SIZE sizeof(REQ_INGW_REROUTING)

typedef struct _res_ingw_rerouting_{
    int Cmd;
    char Calling[24+1];
    char Seq[63+1];
}RES_INGW_REROUTING;
#define RES_INGW_REROUTING_SIZE sizeof(RES_INGW_REROUTING)

//MIN 2015.10.19 add
typedef struct _svc_sr_cmd2_{
    int  Cmd;
        char Seq[20+1];
		char Rerouting[ARR_MAX_CNT][CTN_MAX_LEN];
}RES_SR_MSG_CMD2;
#define RES_SR_MSG_CMD2_SIZE sizeof(RES_SR_MSG_CMD2)

typedef struct _svc_sr_cmd4_{
    int  Cmd;
	char Seq[20+1];
	char Calling[24+1];
	char Called[24+1];
    char Subscriber[24+1];
	char Rerouting[ARR_MAX_CNT][CTN_MAX_LEN];
}REQ_SR_MSG_CMD4;
#define REQ_SR_MSG_CMD4_SIZE sizeof(REQ_SR_MSG_CMD4)

typedef struct _svc_sr_cmd1_{
    int  Cmd;
        char Seq[20+1];
        char Calling[24+1];
    char Called[24+1];
    char Subscriber[24+1];
}REQ_SR_MSG_CMD1;

typedef struct _res_ingw_rerouting_ REQ_INGW_REROUTING_RESULT;

typedef struct _res_ingw_arsgw_ RES_INGW_ARSGW_KEEP;
typedef struct _res_ingw_arsgw_ REQ_INGW_ARSGW_EXIT;
typedef struct _res_ingw_arsgw_ RES_INGW_ARSGW_EXIT;


class INGW_MSG_MANAGER
{
private:
	char m_as_clint[12];
	int  m_seq_cnt; //MIN 2015.10.19 Ư��
	
public:
	INGW_MSG_MANAGER();
	~INGW_MSG_MANAGER();

//	void setASClientName(int an_as);
	void setASClientName(char *az_as_name);
	char* getASClientName();
	void createHeaderMsg(char *az_header_b,char *az_cmd,char *az_client,char *az_service,char *az_body_size);
	void createSvcRegMsg(char *az_header_b);
	void createSvcRegRespMsg(char *az_header_b,char *az_cmd,char *az_client);
	void createSvcHBMsg(char *az_header_b);
	void createSvcHBRespMsg(char *az_header_b,char *az_cmd,char *az_client);
	void createSvcUnreg(char *az_header_b);
	int  createReqLBSBodyMsg(char *az_body_buf,char *az_mdn, char *az_calling, char *az_subscriber);
	void createRespLBSBodyMsg(char *az_body_buf,int an_tid,int an_seq, int an_svc, int an_result,char (*az_kt_area_code)[CMD_SIZE], char *az_area_code);
	int  createReqArsTransKeepBodyMsg(char *az_body_buf,char *az_caling,char *az_called,char *az_subscriber,int az_as_tid);
	int  createArsTransBodyMsg(char *az_body_buf,int an_tid, int an_result,int an_cmd,int an_as_tid);
	int  createArsgwReqBodyMsg(char *az_body_buf,char *az_calling,char *az_called, char *az_subscriber, char *az_paycalling, char *az_paycalled, char *az_payid,int an_astid, int an_paysvckey,int an_tid);
	int  createRspArsgwBodyMsg(char *az_body_buf,LLONG_INT an_tid, int an_result,int an_cmd,int an_as_tid,char *az_pay_id);
	
	void getReqHeaderMsg(char *az_resp_msg,INGW_FP_HEADER *axp_ingw_header);
	void getRespHeaderMsg(char *az_resp_msg,INGW_FP_HEADER *axp_ingw_header);
	int  getRespLBSBodyMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_LBS_BODY *axp_lbs_body);
	int  getArsgwReqBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_ARSGW *axp_req_ingw_arsgw);
	int  getCmdARSGWBodyMsg(char *az_ars_body_msg);
	int  getAsTidARSGWBodyMsg(char *az_ars_body_msg);
	int  getArsgwTransBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,RES_INGW_ARSGW *axp_res_ingw_arsgw);
	int  getCommonBodyMsg(char *az_comm_body_msg,INGW_COMM_BODY *axp_comm_body);

	//minwoo 15.1.21 add
    int getReroutingBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_REROUTING *axp_res_ingw_rerouting);
	int getReroutingResultBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_REROUTING_RESULT *axp_res_ingw_rerouting_result);
	int createResReroutingBodyMsg(char *az_body_buf,int an_result,char *az_calling, char *az_seq,char *az_comm_seq);
	int createResReroutingResBodyMsg(char *az_body_buf,int an_tid,int an_result,char *az_calling, char *az_seq);
	int createReqReroutingBodyMsg(char *az_body_buf,char *az_calling, char *az_seq,char *az_passwd, int an_payment);
//	int createSMSBodyMsg(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, char *az_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name);
	int createSMSBodyMsg(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, int an_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name);

	/*2015.09.18 MIN - INGW NEW MSG ADD
     *MSG: CCGENESYSGW                 */
	int createReqSRReroutingBodyMsg(char *az_body_buf,char *az_seq, char *az_calling, char *az_called, char *az_subscriber);
	int createReqSRRTResBodyMsg(char *az_body_buf,int an_tid,int an_cmd ,char *az_seq, char *az_calling, char *az_called, char *az_subscriber,char (*az_rt_num_list)[CTN_MAX_LEN],char (*az_ret_num_list)[CTN_MAX_LEN],int an_list_cnt,char *az_start_time,char *az_end_time);
	void makeAsSeqKey(char *az_seq_kye);
	int getResSRRoutingBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,RES_SR_MSG_CMD2 *axp_sr_msg);
	int getReqSRRoutingBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_SR_MSG_CMD4 *axp_sr_msg);

	int getReqCmd1SRBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_SR_MSG_CMD1 *axp_sr_msg);
	int createCmd2SRReroutingBodyMsg(long long int an_tid,char *az_body_buf,char *az_seq,char (*az_rt_num_list)[CTN_MAX_LEN],int an_list_cnt);
	int getCmdSRBodyMsg(char *az_body_msg);
};


#endif
