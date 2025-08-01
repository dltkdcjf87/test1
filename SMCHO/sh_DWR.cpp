#include <stdio.h>

#include "sh_message.h"
#include "sh_DWR.h"

SH_DWR::SH_DWR()
{
}

SH_DWR::~SH_DWR()
{
}

int SH_DWR::GetOriginHost(char* strValue)
{
	SH_AVP	*pAVP;
	pAVP = FindAVP(AVP_ORIGIN_HOST);
	if (pAVP)
	{
		memcpy(strValue, pAVP->GetBuffer(), pAVP->GetLength());
		return 0;
	}
	return -1;
}

int SH_DWR::GetOriginRealm(char* strValue)
{
	SH_AVP	*pAVP;
	pAVP = FindAVP(AVP_ORIGIN_REALM);
	if (pAVP)
	{
		memcpy(strValue, pAVP->GetBuffer(), pAVP->GetLength());
		return 0;
	}
	return -1;
}
