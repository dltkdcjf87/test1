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


#ifndef __DEFINE_INGW_MSG_H__
#define __DEFINE_INGW_MSG_H__

#include"sp_json.h"

/*INGW ì—°ë™ MSG COMMAND*/
#define	INGW_SERVICE_REG	"GW2_REG"
#define INGW_SERVICE_REG_OK	"GW2_OK"
#define INGW_SERVICE_REG_ERR	"GW2_ERR"
#define INGW_SVC_INFO_REQ_RES	"GW2_SND"
#define INGW_HEARTBEAT_REQ_RES	"GW2_HEARTBEAT"
#define INGW_SERVICE_UNREG	"GW2_UNREG"

//INMG MSG COMMAND
#define INGW_SVC_INFO_REQ_RES_OK    "GW2_SND_OK"
#define INGW_SVC_INFO_REQ_RES_ERR   "GW2_SND_ERR"
#define INMG_HEARTBEAT_REQ_RES "GW2_HEARTBEAT_OK" //INMG HEART BEAT MSG

/*INGW ì„œë¹„ìŠ¤ ëª…ì„¸**/
#define INGW_SVC_REQ		"NEWMD"
#define INGW_SVC_LBS		"LBSCGW"
#define INGW_SVC_ARSGW		"ARSGW" //service stop
#define INGW_SVC_PB			"PBGW"
#define INGW_SVC_SMS		"ISMCSMSGW"
#define INGW_SVC_SR			"CCGENESYSGW"//service stop
#define INGW_SVC_VD			"VDSGW" //MIN 20161201 INVDSGW -> VDSGW
#define INGW_SVC_PPDB		"PPDBSVC"
#define INGW_SVC_INFE		"INFEGW" //servcie stop, MIN 20180212 INFE ADD 
#define INMG_SVC_PVSMS      "PVSMS"
#define INGW_SVC_VACCINE    "VACCINEGW" // 20220110 VACCINEPASS add
#define INGW_SVC_SMALLORDER "SMALLORDERGW" // 20220126 SMALLORDER add
#define INGW_SVC_CALLPAY    "CALLPAYGW" // 20220930 CALLPAY add

//#define MAX_INGW_SVC_CNT 6 // 20220110 VACCINEPASS add 6->7
// 20220126 SMALLORDER add 7->8
// 20220930 CALLPAY add 8->9
#define MAX_INGW_SVC_CNT 9  
//#define MAX_INGW_SVC_CNT 9
/*ARSGW CMD VALUES*/
#define CMD_ARSGW_KEEP	0x01
#define CMD_ARSGW_EXIT	0x02
#define CMD_ARSGW	0x03

#define CMD_PB_REQ		0x01  //2015.01.07 minwoo
#define CMD_PB_RES		0x01  //2015.01.07 minwoo
#define CMD_PB_RES_RET	0x02  //2015.01.07 minwoo

/*INFE CMD VALUES - MIN 20180212*/ 
#define CMD_INFE_CC_START 	0x01
#define CMD_INFE_CC_UPDATE 	0x02
#define CMD_INFE_CC_STATUS 	0x03
#define CMD_INFE_CC_END 	0x04
#define CMD_INFE_CC 		0x0A

#define AS_CLI_NAME1		"ASFP19"
#define AS_CLI_NAME2		"ASFP29"

#define AS_PB_SVC_CODE      1//2017.11.01 hwang
#define AS_1541_SVC_CODE	2
#define AS_15XX_SVC_CODE	3
#define AS_080_SVC_CODE		6
#define AS_FB_SVC_CODE		10 //2015.01.21 minwoo
#define AS_SR_SVC_CODE		11 //2015.09.18 minwoo
#define AS_VD_SVC_CODE		12 //2016.10.26 minwoo
#define AS_FE_SVC_CODE		14 //MIN 20180212 ADD

#define CHECKFIELD(field) {\
                if(field < 0)\
                {\
                        return -1;\
                }\
        }

#if 1
//extern CJsonUtil g_cjson;

#define setHeadCmdMsg(m,v)              CJsonUtil::instance().setHeaderMsg(m,v,1)
#define setHeadSvcMsg(m,v)              CJsonUtil::instance().setHeaderMsg(m,v,1)
#define setHeadCliMsg(m,v)              CJsonUtil::instance().setHeaderMsg(m,v,1)
#define setHeadSizeMsg(m,v)             CJsonUtil::instance().setHeaderMsg(m,v,1)
    
#define delWSValueJsonDf(v)             CJsonUtil::instance().delWSValueJson(v) 
#define getTokenJsonDf(m,s,d)           CJsonUtil::instance().getTokenJson(m,s,d)
#define strLTrimDf(s,d)                 CJsonUtil::instance().strLTrim(s,d)
#define strRTrimDf(s,d)                 CJsonUtil::instance().strRTrim(s,d)
#define strTrimDf(s,d)                  CJsonUtil::instance().strTrim(s,d)
#define getValueNumberJsonDf(m,v)       CJsonUtil::instance().getValueNumberJson(m,v)
#define getValueStrJsonDf(m,n,v)        CJsonUtil::instance().getValueStrJson(m,n,v)
#define getValueArrayJsonDf(m,n,v)      CJsonUtil::instance().getValueArrayJson(m,n,v)
#define getArrayStrJsonDf(m,a)          CJsonUtil::instance().getArrayStrJson(m,a)
#define getArrayNbJsonDf(m,a)           CJsonUtil::instance().getArrayNbJson(m,a)
#define getValueStr2JsonDf(m,n,v,t)     CJsonUtil::instance().getValueStr2Json(m,n,v,t)
#define getValueObjectJsonDf(m,n,v)     CJsonUtil::instance().getValueObjectJson(m,n,v)
#define getValueEndPointJsonDf(s,t)     CJsonUtil::instance().getValueEndPointJson(s,t)
#define setBodyMsgDf(b,n,t)             CJsonUtil::instance().setBodyMsg(b,n,t)
#define setTotalMsgDf(b,m)              CJsonUtil::instance().setTotalMsg(b,m)
#define setBodySizeDf(s1,s2)            CJsonUtil::instance().setBodySize(s1,s2)
#define getCheckTypeDf(d)               CJsonUtil::instance().getCheckType(d)
#define setValueObjectJsonDf(b,n,t)     CJsonUtil::instance().setValueObjectJson(b,n,t)
#define setValueArrayJsonDf(b,n,t)      CJsonUtil::instance().setValueArrayJson(b,n,t)
#define setValueArrayListJsonDf(b,n,a,c)    CJsonUtil::instance().setValueArrayListJson(b,n,a,c)
#define convertValueToStrJsonDf(v)          CJsonUtil::instance().convertValueToStrJson(v)
#define setValueIntJsonDf(b,f,v)        CJsonUtil::instance().setValueIntJson(b,f,v)
#define setValueStrJsonDf(b,f,v)        CJsonUtil::instance().setValueStrJson(b,f,v)
#define setDelimJsonDf()                CJsonUtil::instance().setDelimJson()
#define readMsgDf(m,n)                  CJsonUtil::instance().readMsg(m,n)
#define getValueTidJsonDf()             CJsonUtil::instance().getValueTidJson()
#define setValueLLongJsonDf(b,f,v)      CJsonUtil::instance().setValueLLongJson(b,f,v)

#endif


typedef struct _ingw_header_{
        char cmd[16+1];
        char client[16+1];
        char svc_name[16+1];
        char body_size[16+1];
}INGW_FP_HEADER;
#define INGW_FP_HEADER_SIZE        sizeof(INGW_FP_HEADER)
#define INGW_FP_HEADER_FIELD_SIZE        (sizeof(INGW_FP_HEADER)/4)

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


typedef struct _req_ingw_arsgw_{//ê¸ˆìœµê²°ìž¬ ì¤‘ê³„ ìš”ì²­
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

typedef struct _svc_vd_cmd4_{
    int  Cmd;
    char Seq[26+1];
    char Calling[24+1+5];//calling + id(5)
    int  Result;
}VD_MSG_CMD4;
#define VD_MSG_CMD4_SIZE sizeof(VD_MSG_CMD4)

typedef struct _svc_vd_cmd6_{
    int  Cmd;
    char Seq[26+1];
    char Calling[24+1+5];//calling + id(5)
    char RoutingNumber[24+1];
    int  Result;
    char Keyword[128+1]; // Áö´É¸Á°¡ÀÔÀÚ
    char SubNumber[24+1];//Á¦ÈÞ °¡ÀÔÀÚ
}VD_MSG_CMD6;
#define VD_MSG_CMD6_SIZE sizeof(VD_MSG_CMD6)

typedef struct _svc_infe_cmd1_res_{
    int  Cmd;
    char API[48+1];
    char AsTid[24+1];//AsTid: asid(2)omsid(1)mmddhhmmss
}INFE_CC_START_RES;
#define INFE_CC_START_RES_SIZE sizeof(INFE_CC_START_RES)

typedef struct _svc_infe_cmd10_req_{
    int  Cmd;
    char API[48+1];
    char AsTid[24+1];//AsTid: asid(2)omsid(1)mmddhhmmss
    char Calling[24+1];
    char Called[24+1];
    char Subscriber[24+1];
    char RoutingNumbers[ARR_MAX_CNT][CTN_MAX_LEN];
    char Method[12+1];
    int  MethodSeq;
    char MethodParam[ARR_MAX_CNT][CTN_MAX_LEN];
}INFE_CC_REQ;
#define INFE_CC_REQ_SIZE sizeof(INFE_CC_REQ)

typedef struct _svc_infe_cmd3_req_{
    int  Cmd;
    char API[48+1];
    char AsTid[24+1];//AsTid: asid(2)omsid(1)mmddhhmmss
    char Calling[24+1];
    char Called[24+1];
    char Subscriber[24+1];
}INFE_CC_STATUS_REQ;
#define INFE_CC_STATUS_REQ_SIZE sizeof(INFE_CC_STATUS_REQ)

typedef struct _ingw_ppdb_body_{
        char Mdn[12];
        char Operator[5];
        int  Type;
        int  Addr;
}INGW_PPDB_BODY;
#define INGW_PPDB_BODY_SIZE      sizeof(INGW_PPDB_BODY)

// 20220110 VACCINE PASS add
typedef struct _ingw_vaccine_body_{
        int  Cmd;
        char Result[2+1];
        char ResultCode[6+1];
}INGW_VACCINE_BODY;
#define INGW_VACCINE_BODY_SIZE      sizeof(INGW_VACCINE_BODY)

// 20220126 SMALLORDER add
typedef struct _ingw_smallorder_body_{
        int  Cmd;
        char Result[2+1];
        char ResultCode[6+1];
}INGW_SMALLORDER_BODY;
#define INGW_SMALLORDER_BODY_SIZE      sizeof(INGW_SMALLORDER_BODY)

// 20220930 CALLPAY add
typedef struct _ingw_callpay_body_{
    int  Cmd;
    char Result[2+1];
}INGW_CALLPAY_BODY;
#define INGW_CALLPAY_BODY_SIZE      sizeof(INGW_CALLPAY_BODY)


typedef struct _res_ingw_rerouting_ REQ_INGW_REROUTING_RESULT;
typedef struct _res_ingw_arsgw_ RES_INGW_ARSGW_KEEP;
typedef struct _res_ingw_arsgw_ REQ_INGW_ARSGW_EXIT;
typedef struct _res_ingw_arsgw_ RES_INGW_ARSGW_EXIT;


class INGW_MSG_MANAGER
{
private:
	char m_as_clint[12];
	int  m_seq_cnt; //MIN 2015.10.19 Æ¯¹ø
	char m_ingw_svc_list[MAX_INGW_SVC_CNT][24];
	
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
	
    int  getCmdBodyMsg(char *az_body_msg);
	void getReqHeaderMsg(char *az_resp_msg,INGW_FP_HEADER *axp_ingw_header);
	void getRespHeaderMsg(char *az_resp_msg,INGW_FP_HEADER *axp_ingw_header);
	int  getRespLBSBodyMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_LBS_BODY *axp_lbs_body);
	int  getArsgwReqBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_ARSGW *axp_req_ingw_arsgw);
	int  getCmdARSGWBodyMsg(char *az_ars_body_msg);
	int  getAsTidARSGWBodyMsg(char *az_ars_body_msg);
	int  getArsgwTransBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,RES_INGW_ARSGW *axp_res_ingw_arsgw);
	int  getCommonBodyMsg(char *az_comm_body_msg,INGW_COMM_BODY *axp_comm_body);

	//minwoo 15.1.21 add
     int getHBMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body, char* hb_status);
    int getReroutingBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_REROUTING *axp_res_ingw_rerouting);
	int getReroutingResultBodyMsg(char *az_arsgw_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_INGW_REROUTING_RESULT *axp_res_ingw_rerouting_result);



	int createResReroutingBodyMsg(char *az_body_buf,int an_result,char *az_calling, char *az_seq,char *az_comm_seq);
	int createResReroutingResBodyMsg(char *az_body_buf,int an_tid,int an_result,char *az_calling, char *az_seq);
	int createReqReroutingBodyMsg(char *az_body_buf,char *az_calling, char *az_seq,char *az_passwd, int an_payment);
//	int createSMSBodyMsg(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, char *az_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name);
	int createSMSBodyMsg(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, int an_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name);

//add hwang
    int createSMSBodyMsg_INMG(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, int an_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name);
    int createSMSBodyMsg_INMGV2(char *az_body_buf,char *az_calling, char *az_called, char *az_callback, int an_text_len, char *az_text, int an_chg_flag, int an_chg_code,char *az_chg_name, LLONG_INT tid);

	/*2015.09.18 MIN - INGW NEW MSG ADD
     *MSG: CCGENESYSGW                 */
	int createReqSRReroutingBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_cmd,char *az_seq, char *az_calling, char *az_called, char *az_subscriber);
	int createReqSRRTResBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_cmd ,char *az_seq, char *az_calling, char *az_called, char *az_subscriber,char (*az_rt_num_list)[CTN_MAX_LEN],char (*az_ret_num_list)[CTN_MAX_LEN],int an_list_cnt,char *az_start_time,char *az_end_time);
	int createSRCallExitBodyMsg(char *az_body_buf,LLONG_INT an_tid,char *az_seq, char *az_calling, char *az_called, char *az_subscriber,char *az_rt_num,char *az_start_time,char *az_end_time);
	void makeAsSeqKey(char *az_seq_kye);
	int getResSRRoutingBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,RES_SR_MSG_CMD2 *axp_sr_msg);
	int getReqSRRoutingBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,REQ_SR_MSG_CMD4 *axp_sr_msg);

	/*****************************************
	 * 2016.10.26 MIN - INGW NEW MSG ADD
	 * MSG: INVDSGW
	 *****************************************/
	int createResVDReroutingBodyMsg(char *az_body_buf,LLONG_INT an_tid,char *az_calling,int an_result);
	int createReqVDReroutingBodyMsg(char *az_body_buf,LLONG_INT an_tid,char *az_seq,char *az_calling,char *az_rt_num);
	int getResVDReroutingBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,void *axp_vd_msg);


	/*MIN 20180212: INFE MSG ADD*/
	/*****************************************
 	 * 2018.02.12 MIN - INGW NEW MSG ADD
     * MSG: INFEGW
     *****************************************/
	int createINFECCStartBodyMsg(char *az_body_buf,char *az_astid,char *az_calling,char *az_called,char *az_subscriber);
	int createINFEStatusUpdateBodyMsg(char *az_body_buf,char *az_astid,char *az_calling,char *az_called,char *az_subscriber);
	int createINFEStatusSelectResBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_seq,char *az_astid,char *az_calling,char *az_called,char *az_subscriber,int an_status);
	int createINFECCEndBodyMsg(char *az_body_buf,char *az_astid,char *az_calling,char *az_called,char *az_subscriber,int an_result);
	int createINFECCAckBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_seq,int an_cmd,char *az_astid,int an_result);
    int createINFECCResBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_seq, char *az_astid,char *az_calling,char *az_called,char *az_subscriber,int an_result,int an_method_return,char *az_method,int an_method_seq,char *az_routed_number,char *az_routed_callid);
	int createINFEBodyMsg(char *az_body_buf,LLONG_INT an_tid,int an_seq,int an_cmd,char *az_astid,char *az_calling,char *az_called,char *az_subscriber,int an_status=0,int an_result=0,int an_method_return=0,char *az_method=NULL,int an_method_seq=0,char *az_routed_number=NULL,char *az_routed_callid=NULL);
	int getINFEStatusSelectReqBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,INFE_CC_STATUS_REQ *axp_req_infe);
	int getINFECCReqBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,INFE_CC_REQ *axp_req_infe);
	int getINFECCStartResBodyMsg(char *az_body_msg,INGW_COMM_BODY *axp_comm_body,INFE_CC_START_RES *axp_res_infe);
    int getCmdINFEBodyMsg(char *az_body_msg);

	/*****************************************
	 * 2020.10.20 MIN - INGW NEW MSG ADD
	 * MSG: PPDB
	 *****************************************/
	int getRespPPDBBodyMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_PPDB_BODY *axp_ppdb_body);
	int createReqPPDBBodyMsg(char *az_body_buf, char *az_calling);
	//
	void getRespHBBodyMsg(char *az_body_msg, char* az_svc_name,char *ac_status);
	void setIngwSvcList(int an_seq,char *az_svc_name);

	/*****************************************
	 * 2022.01.10 chul - INGW NEW MSG ADD
	 * MSG: VACCINE PASS
	 *****************************************/
    // 20220126 CustName, CustNo add
	int  createReqVACCINEBodyMsg(char *az_body_buf,int az_cmd, char *az_calling, char *az_callback, char *az_called, char *az_rcscallback, char *callid, int azsmsplatform, char *custname, char *custno);
    int  getRespVACCINEBodyMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_VACCINE_BODY *axp_lbs_body);

    /*****************************************
     * 2022.01.10 chul - INGW NEW MSG ADD
     * MSG: SMALLORDER PASS
     *****************************************/
    // 20220126 CustName, CustNo add
    int  createReqSMALLORDERBodyMsg(char *az_body_buf,int az_cmd, char *az_calling, char *az_callback, char *az_called, char *az_rcscallback, char *callid, int azsmsplatform, char *custname, char *custno);
    int  getRespSMALLORDERBodyMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_SMALLORDER_BODY *axp_lbs_body);

    /*****************************************
     * 2022930 chul - INGW NEW MSG ADD
     * MSG: CALLPAY
     *****************************************/
    int  createReqCALLPAYBodyMsg(char *az_body_buf,int az_cmd, char *az_callingnb, char *az_callednb, char *az_custno,  char *az_callbacknb, char *az_servopt, char *az_userclass, int az_freesscnt, int az_useamt, char *terminalnb, char *busnb, char *officename);
    int  getRespCALLPAYBodyMsg(char *az_lbs_body_msg,INGW_COMM_BODY *axp_comm_body,INGW_CALLPAY_BODY *axp_lbs_body);

};


#endif
