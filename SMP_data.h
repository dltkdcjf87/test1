
typedef struct _smp_packet
{
	int length;
	unsigned char dst_pcr;
	unsigned char dst_prs;
	unsigned char src_pcr;
	unsigned char src_prs;
	unsigned char type;
	unsigned char msgid;
	char sendtime[14];
} SMP_PACKET;

enum {
	SMPA = 0x10, SMP1, SMP2, 
	SCP1A = 0x20, SCP11, SCP12,
	SCP2A = 0x30, SCP21, SCP22,
	ICIS = 0x41,
	CBS = 0x51,
	CPS = 0x61,
	WBS = 0x71,
	ISN = 0x81,
	REMOTE_SVR = 0x55,
	ASA = 0xB0,
	AS1 = 0xB1,
	AS2 = 0xB2
};

enum {
	SMP_socket_svr = 0x11,
	SMP_prs = 0x21,
	SCP_prs = 0x31,
	ISIC_prs = 0x41,
	CBS_prs = 0x51,
	CPS_prs = 0x61,
	WBS_prs = 0x71,
	ISN_prs = 0x81,
	C_ICIS_prs = 0x91,
	ICSDBS_prs = 0xA1,
	CCSYNC_prs = 0xA2,
	PPSYNC_prs = 0xA3,
	BALSYNC_prs = 0xA4,
	SUBSYNC_prs = 0xA5,
	S2DB_prs = 0xA7,
	CAMAQMGR_prs = 0xA8,
	RAUIFD_prs = 0x22,
	REMOTE_SVR_prs = 0x23,
	ALARM_prs = 0x24,
	CHALTE_prs = 0x25,
	VNAuthen_prs = 0x26,
	AS_prs = 0xB1
};

enum {
	Log_on = 0x11, Log_on_ack, alive, alive_ack,
	Sub_balance_req = 0x21, Sub_balance_ack, 
	ICIS_comp_req, ICIS_com_ack, ICIS_intl_req, ICIS_intl_ack, ICIS_cardreader_req, ICIS_cardreader_ack,
	ICIS_ppa_req, ICIS_ppa_ack, ICIS_bal_req, ICIS_bal_ack, ICIS_vnauthen_req, ICIS_vnauthen_ack,
	smp_cbs_refill_req = 0x31, smp_cbs_refill_ack, smp_cbs_certify_req, smp_cbs_certify_ack,
	smp_cbs_recharge_req, smp_cbs_recharge_ack, smp_cbs_blocked_req, smp_cbs_blocked_ack,
	smp_cbs_mngAnnc_req, smp_cbs_mngAnnc_ack, smp_cbs_mngVocDir_req, smp_cbs_mngVocDir_ack,
	smp_cbs_ppachange_req = 0x81, smp_cbs_ppachange_ack, smp_cbs_ppasearch_req, smp_cbs_ppasearch_ack,
	CPS_chbalance_req = 0x41, CPS_chbalance_ack,
	smp_wbs_insert_req = 0x51, smp_wbs_insert_ack, smp_wbs_delete_req, smp_wbs_delete_ack,
	smp_wbs_recharge_req, smp_wbs_recharge_ack, smp_wbs_blocked_req, smp_wbs_blocked_ack,
	smp_wbs_select_req, smp_wbs_select_ack, smp_wbs_refill_req, smp_wbs_refill_ack,
	smp_wbs_pwupdate_req, smp_wbs_pwupdate_ack, 
	smp_wbs_ppacharge_req = 0x71, smp_wbs_ppacharge_ack, smp_wbs_ppasearch_req, smp_wbs_ppasearch_ack,
	smp_wbs_certify_req, smp_wbs_certify_ack, 
	smp_wbs_ppsclose_req = 0x85, smp_wbs_ppsclose_ack,
	ISN_authen_req = 0x61, ISN_authen_ack, ISN_PP_balance_req, ISN_PP_balance_ack,
	ICIS_ppsopen_req, ICIS_ppsopen_ack, ICIS_ppsclose_req, ICIS_ppsclose_ack, 
	ICIS_ppscanelclose_req, ICIS_ppscancelclose_ack, 
	dest_pcr_undefined = 0x98, dest_pcs_undefined, CCE_sub_update = 0x9a,
	CCHKLOGON = 0xa1, SMP_alarm_event = 0xa3, dest_sock_error = 0xa5,
	alti_conn_change = 0xa7, C_ICIS_snd_req = 0xb0, CCE_Blask_List = 0xC0
};

typedef struct _pkt_logon_req
{
	SMP_PACKET hdr;
	char user_id[8];
	char passwd[8];
} PKT_LOGON_REQ;

typedef struct _pkt_logon_ack
{
	SMP_PACKET hdr;
	char result; // 0:Success, 1:Fail
	char reason; // 1:Unknown User, 2:Invalid Passwd, 3:Connection Denied
} PKT_LOGON_ACK;

typedef struct _pkt_vnauthen_req
{
	SMP_PACKET hdr;
	char virtual_no[20];
} PKT_VNAUTHEN_REQ;

typedef struct _pkt_vnauthen_ack
{
	SMP_PACKET hdr;
	char result; // 0:Success, 1:Fail
	char jumin_no[20];
	char reason; // 1:Timeout, 2:Send Fail
} PKT_VNAUTHEN_ACK;
