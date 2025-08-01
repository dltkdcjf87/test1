#ifndef CCARD_MESSAGE_H
#define CCARD_MESSAGE_H

/*-----------------------------*/
/* Length Definitions          */
/*-----------------------------*/
#define	CCARD_LEN			16
#define	EXPIRY_DATE_LEN		4
#define	APPR_NO_LEN			20
#define DAY_LEN				8
#define CDR_KEY_LEN			15
#define TRANS_TIME_LEN		14
#define PASSWD_LEN			4
#define JUMIN_NO_LEN		13
#define DBINFO_0_LEN		40
#define	PIN_LEN				12
#define PIN_EXPIRY_DATE_LEN	8
#define ANI_LEN				20


/*----------------------------*/
/*  Result Code Definitions   */
/*----------------------------*/
#define CC_RET_SUCCESS					0
#define CC_RET_CARD_AUTH_ERROR			-1
#define CC_RET_IN_BLACKLIST_ERROR		-2
#define CC_RET_EXPIRY_DATE_ERROR		-3
#define CC_RET_ETC_ERROR				-4
#define CC_RET_SHORT_ERROR				-5
#define CC_RET_VAN_TIMEOUT_ERROR		-6

/*----------------------------*/
/*	Message Type Definitions  */ 
/*----------------------------*/
#define MTYPE_REQUEST_CCARD				63
#define MTYPE_RESPONSE_CCARD			64

/*----------------------------*/
/*	Message ID   Definitions  */ 
/*----------------------------*/
#define CHECKCARD_AUTH_MSG_ID			28

/*----------------------------*/
/*	System ID  Definitions    */ 
/*----------------------------*/
#define DEST_SYSID_LOCAL				0
#define DEST_SYSID_REMOTE				1
#define DEST_SYSID_MASTER				2
#define DEST_SYSID_SLAVE				3

/*-----------------------------------------------*/
/*      Define VAN ID                            */
/*-----------------------------------------------*/
#define VAN_KTFC                    0x01
#define VAN_KICC                    0x02

/*-----------------------------------------------*/
/*      Define Pre App Fail Flag                 */
/*-----------------------------------------------*/
#define AF_TRUE						0x01
#define AF_FALSE					0x00

/*-----------------------------------------------*/
/*      Define svc_flag         (2009.08.24)     */
/*-----------------------------------------------*/
#define SF_SVC_CHECK                    0x01    /* Credit Card Service */
#define SF_SVC_CREDIT                   0x02    /* Check Card Service */
#define SF_SVC_PIN                      0x03    /* Pin Prepaid card */

// June, 2010/08/25
#define SF_SVC_PIN_FOREIGNER            0x04    /* Pin Prepaid card */
#define SF_SVC_CITI                     0x05    /* Check Card Service */

/*----------------------------*/
/*  Packet ID Definitions     */
/*----------------------------*/
#define PKT_APPROVAL_REQ	0x01
#define PKT_APPROVAL_RES	0x02

#define PKT_APPR_CANCEL_REQ	0x03
#define PKT_APPR_CANCEL_RES	0x04

#define PKT_AUTH_REQ		0x05
#define PKT_AUTH_RES		0x06

#define PKT_NET_CANCEL_REQ	0x07
#define PKT_NET_CANCEL_RES	0x08

typedef struct _header
{
	long	dummy1;
	long 	mtype;
	int		systemid;
	int		source;
	int		destination;
	int		messageid;
	long	dummy2;
	long  	body_length;
} msg_header;


//#pragma pack(push, 1)
typedef struct _ccard_req_app_message_to_vangw
{
	long	pkt_id;
	long	dstSusSysId, dstProcId, srcSubSysId, srcProcId, cmdId;
	char	card_no[CCARD_LEN+1];
	char	expiry_date[EXPIRY_DATE_LEN+1];
	long	dummy3;
	long 	amount;
	long	dummy4;
	long 	tax;
	char	cdr_key[CDR_KEY_LEN+1];
	char	org_app_no[APPR_NO_LEN+1];
	char	org_day[DAY_LEN+1];
	char	org_van_id;
	char	pre_app_flag;
	char	transaction_time[TRANS_TIME_LEN+1];
	char	passwd[PASSWD_LEN+1];
	char	jumin_no[JUMIN_NO_LEN+1];
	char	svc_flag;
	char	pin_no[PIN_LEN+1];
	char	pin_expiry_date[PIN_EXPIRY_DATE_LEN+1];
	long	dummy5;
	long	dummy6;
	long 	pin_recharge_amount;
	char	ani[ANI_LEN+1];
} REQ_CCARD_APPROVAL_MSG;

//#pragma pack(pop)


typedef struct _ccard_rep_app_message_to_as
{
	int		pkt_id;
	int		dstSusSysId, dstProcId, srcSubSysId, srcProcId, cmdId;
	int		ret;
	char	card_no[CCARD_LEN+1];
	char	expiry_date[EXPIRY_DATE_LEN+1];
	char	jumin_no[JUMIN_NO_LEN+1];
	char	dbinfo0[DBINFO_0_LEN+1];
	char	app_no[APPR_NO_LEN+1];
	char	van_id;
	char	app_recv_date[TRANS_TIME_LEN+1];
	int		svc_flag;
	char	pin_no[PIN_LEN+1];
	long	dummy6;
	long 	amount;
	long	dummy7;
	long 	tax;
	char	ani[ANI_LEN+1];
} REP_CCARD_APPROVAL_MSG;

typedef struct _ccard_pkg
{
	msg_header	header;
	union {
	REQ_CCARD_APPROVAL_MSG		ccard_req;
	REP_CCARD_APPROVAL_MSG		ccard_rep;
	} un;
	int			scp_fd;
	int			re_app_flag;
} msg_ccard;

#define	CCARD_REQ_BODY_LEN	sizeof(REQ_CCARD_APPROVAL_MSG)
#define	CCARD_REP_BODY_LEN	sizeof(REP_CCARD_APPROVAL_MSG)

#endif
