/************************************************************************************

	File : DGM_version.h
	Desc : DB Gateway Module Version History

	Date : 2004/10/14 
	Last : 2004/10/15

	Author : Kim Jung / godrm@bridgetec.co.kr

.....................................................................................

 *** HISTORY ***

      [SPY]
1	10-14	DGM 기본 기능 구현
	11-10	EDBM SOAP 연동 기능 구현 (B-GAME)
	11-23	SCM Portal 연동 기능 구현
     05-04-07	Support Version Information with SGM I/F
        	Support the RELAY_MSG_ID for WAPM
2.1    06-01-09	Support Voip 3PCC
     	09-08	Support NotiService (SMS_SIP)
	09-18	Support External Call from SRM
	09-19	Support DWR/DWA for HSS
2.5	09-22	Fixed thread management for SCTP connection
	09-28	Support GetRingId for SCP
	10-11	Add to timeout for SCP
	10-19	Support thread for Ext.Command
	11-06	Support BcN ClickCall
10	11-07	Support PutPresence for U-Comm
	11-08	Add to Asserted-Identity for PS
	11-15	Support UserAuth, ChargeAccount for RADIUS
	12-21	Support GetPresence for Wibro
15	10-04	Support CheckConference, ReserverConference for VoIP-MCU
	10-09	Support SendMM7 - MM7 I/F for MMS
	10-22	Support ENUM Query - KT NRS
   2008-01-25	Support SMS - TCP I/F for ISMC
   	03-08	Fixed connecting async. to SCP for timeout
20	03-11	Add a Fault for SCP/PINT disconnect
	05-13	Support ISMC Active-Active Mode
	05-15	Support SMS CDR to A-Server
	06-26	Support SMS History to oralce DB
	08-28	Support VirtualNo Query (SMP)
25	09-18	Support Hangul.Hangul search (keyword/Pnum)
	09-19	Support ClickToService SOAP I/F method
	10-01	Add terminal_type for ClickToService (CLICKSVC_MSG)
	10-30	Fixed buffer size for Hangul Keyword-Search3
	06-09   Fixed repeat to recv for Hangul Keyword-Search
30	06-25	Remove SocketMutex in SM_Manager
	08-31	Fixed Ping-pong Check NPDB(RNSP) connection
	09-21	Fixed Hangul Keyword search buffer-overflow
	10-12	Fixed Hangul Keyword search max-buffer
	11-30	Add TELNUM in result for Hangul Keyword 
35	12-03	Support W-LGW Query for mVoIP ECS
	12-18	Support MMRISearch Ext.Command for MMRI
	12-30	Add msg code for MMRISearch
2.6
      10-04-07  ADD connect FINT(use TCP)
	04-26	ADD catchcall sms cdr off, send sql
1	04-26	ADD service triger in extcall
2.7	07-30   ADD LS connect
1	08-02   ADD iphone handling
	11-29	Add DB Update for changing log-level

===============MIN==================================	
* 2014-11 ADD connect INGW(use JSON)
	11-05 ADD LBS메시지
	12-31 SCM CHANNEL 할당 요청 기능
* 2015
 02-10 ADD SMS 기능 
 05-26 MAX_TOKEN_LEN 크기 변경 -> MAX_TOKEN_LEN 64
 07-03 LBS 장애 알람 로직 변경
 08-20 대표번호 호폭주 로그 이력 저장 기능
 10-13 AS19장비 상용적용   
* 2018-10-29 [ADD] CDGW Sampling history data Relay service
* 2019 [ADD] Multi-session management function 
* 2020-10-22 [ADD] Supported PPDBSVC service && INMG link
             [FIX] Data read API modify && New API ADD: readSocketFd(), readDataSize()
	 
*********************************************************************************************/
//

unsigned char nVersion_Major = 1;
unsigned char nVersion_Minor = 5;
unsigned char nVersion_Micro = 1;
char strUpdate_Date[16] = "20201113";
char strUpdate_Owner[16] = "MIN";
char strUpdate_Desc[128] = "[ADD] Supported PPDBSVC service && INMG link";
