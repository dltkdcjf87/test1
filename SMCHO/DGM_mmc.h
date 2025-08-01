#ifndef __MMC_DGM__
#define __MMC_DGM__

#include "MMC_head.h"

/*
 * Strunctures for MMC
 */

#define	MSG_DIS_STAT		18000
#define	MSG_DIS_CONFIG		18001
#define	MSG_SET_CONFIG		18002
#define	MSG_RELOAD_SM		18003

typedef struct dis_config_dgm
{
	MMCHD	mmc_head;
	BYTE	Side;
	BYTE	LogFile;
	BYTE	DebugLevel;
//	BYTE	bFlag;
//	char	strData[32];
} DIS_CONFIG_DGM;

typedef struct set_config_dgm
{
	MMCHD	mmc_head;
	BYTE	Side;
	BYTE	LogFile;
	BYTE	DebugLevel;
} SET_CONFIG_DGM;

typedef struct dis_stat_dgm
{
	MMCHD	mmc_head;
	BYTE	Side;
	int	nRelayReqIn_Counts;
	int	nRelayReqOut_Counts;
	int	nRelayResIn_Counts;
	int	nRelayResOut_Counts;
	int	nPortalAuthReq_Counts;
} DIS_STAT_DGM;

#endif
