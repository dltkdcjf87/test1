
#include "btxbus3.h"
#include "typedef.h"
#include "MMC_head.h"

#ifndef __DGM_XREF_HEADER__
#define __DGM_XREF_HEADER__

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************
* 
* Definition for DGM
*
*****************************************************/
#define TRUE            1
#define FALSE           0

#define DEBUG_LEVEL1    1
#define DEBUG_LEVEL2    2
#define DEBUG_LEVEL3    3
#define DEBUG_ERROR     4
#define DEBUG_INFO      5

const char DEBUG_LEVEL_STRING[6][6] =
	{ "", "LV1  ", "LV2  ", "LV3  ", "ERROR", "INFO " };

#ifdef OAMSV5_MODE

#ifdef VOIP_070
#define ENUM_DISCONNECT_ALARM 0x135
#define PINT_DISCONNECT_ALARM 0x136
#else
#define PINT_DISCONNECT_ALARM 0x191
#define ISMC_A_DISCONNECT_ALARM 0x131
#define ISMC_B_DISCONNECT_ALARM 0x132
#define NPDB_DISCONNECT_ALARM 0x19B
#define WLGW_DISCONNECT_ALARM 0x19C
#define CILOC_DISCONNECT_ALARM 0x1A0
#endif

// DGM-A side 厘局
#define PLUGIND_DISCONNECT_ALARM_A  0x01B1
#define PLUGIND_LBS_NOT_RECEV_A     0x028E

// DGM-B side 厘局
#define PLUGIND_DISCONNECT_ALARM_B  0x028D
#define PLUGIND_LBS_NOT_RECEV_B     0x028F


////////////////////////////////////////////////////
// 20130218 INGW 厘局
#define INGW_DISCONNECT_ALARM_A     0x0134
#define INGW_NOT_RECEV_ALARM_A      0x0135

#define INGW_DISCONNECT_ALARM_B     0x0134
#define INGW_NOT_RECEV_ALARM_B      0x0135
////////////////////////////////////////////////////
#define PINT_DISCONNECT_FAULT 0x100

#else

#ifdef VOIP_070
#define ENUM_DISCONNECT_ALARM 0x135
#define PINT_DISCONNECT_ALARM 0x136
#else
#define PINT_DISCONNECT_ALARM 0x191
#define ISMC_A_DISCONNECT_ALARM 0x195
#define ISMC_B_DISCONNECT_ALARM 0x196
#define NPDB_DISCONNECT_ALARM 0x19B
#define WLGW_DISCONNECT_ALARM 0x19C
#define CILOC_DISCONNECT_ALARM 0x1A0
#endif

// DGM-A side 厘局
#define PLUGIND_DISCONNECT_ALARM_A	0x01B1
#define PLUGIND_LBS_NOT_RECEV_A		0x028E

// DGM-B side 厘局
#define PLUGIND_DISCONNECT_ALARM_B  0x028D
#define PLUGIND_LBS_NOT_RECEV_B     0x028F


////////////////////////////////////////////////////
// 20130218 INGW 厘局
#define	INGW_DISCONNECT_ALARM_A		0x0300
#define	INGW_NOT_RECEV_ALARM_A		0x0302

#define	INGW_DISCONNECT_ALARM_B		0x0301
#define	INGW_NOT_RECEV_ALARM_B		0x0303
////////////////////////////////////////////////////
#define PINT_DISCONNECT_FAULT 0x100

#endif

#define MSG_ID_ALM	0x7779

typedef struct _ALARM_MSG
{
	MMCHD	hdr;
	unsigned char	type;
	unsigned char	location;	//process ID
	unsigned char	alarmFlag;	//flag = on(1)/off(0)
	unsigned char	reserved;
	int		alarmId;
	unsigned char	extend[8];
	char		comment[64];
} ALARM_MSG;

#define    CGM_MSG_ID       0x6101       /* CGM(cdr2) */

static const int CDR_EVENT_START = 0x0001;
static const int CDR_EVENT_INTERIM = 0x0002;
static const int CDR_EVENT_STOP = 0x0003;
static const int CDR_EVENT_EVENT = 0x0004;
static const int CDR_EVENT_REFRESHER = 0x0006;
static const int CDR_EVENT_SMS = 0x0007;

typedef struct _CGM_HDR {
	unsigned short  event_id;
	unsigned short  reason;
	unsigned char   reserv;
	unsigned char   bd;
	unsigned short  ch;
	unsigned short  session_id;     // 傈价 目款磐
} CGM_HDR;


#ifdef __cplusplus
}
#endif

#endif  //__XREF_HEADER__
