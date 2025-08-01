#include <stdio.h>

#include "sh_message.h"
#include "sh_UDA.h"

SH_UDA::SH_UDA()
{
}

SH_UDA::~SH_UDA()
{
}

int SH_UDA::GetSessionId(char* strValue)
{
	SH_AVP	*pAVP;
	pAVP = FindAVP(AVP_SESSION_ID);
	if (pAVP)
	{
		memcpy(strValue, pAVP->GetBuffer(), pAVP->GetLength());
		return 0;
	}
	return -1;
}

int SH_UDA::GetOriginHost(char* strValue)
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

int SH_UDA::GetUserId(char* strValue)
{
	SH_AVP	*pAVP, newAVP;
	pAVP = FindAVP(AVP_USER_IDENTITY);
	if (pAVP)
	{
		newAVP.CopyFromPacket(pAVP->GetBuffer(), pAVP->GetLength());
		memcpy(strValue, newAVP.GetBuffer(), newAVP.GetLength());
		return 0;
	}
	return -1;
}

int SH_UDA::GetUserData(char* strValue)
{
	SH_AVP	*pAVP;
	pAVP = FindAVP(AVP_USER_DATA);
	if (pAVP)
	{
		memcpy(strValue, pAVP->GetBuffer(), pAVP->GetLength());
		return 0;
	}
	return -1;
}

int SH_UDA::GetDataReference(int* nValue)
{
	SH_AVP	*pAVP;
	pAVP = FindAVP(AVP_DATA_REFERENCE);
	if (pAVP)
	{
		memcpy(nValue, pAVP->GetBuffer(), pAVP->GetLength());
		*nValue = ntohl(*nValue);
		return 0;
	}
	return -1;
}

int SH_UDA::GetResultCode(int* nValue)
{
	SH_AVP	*pAVP;
	pAVP = FindAVP(AVP_RESULT_CODE);
	if (pAVP)
	{
		memcpy(nValue, pAVP->GetBuffer(), pAVP->GetLength());
		*nValue = ntohl(*nValue);
		return 0;
	}
	return -1;
}

int SH_UDA::GetExperimentalResult(int* nValue)
{
	SH_AVP	*pAVP, newAVP, nextAVP;
	unsigned char *ptrIndex;
	pAVP = FindAVP(AVP_EXP_RESULT);
	if (pAVP)
	{
		newAVP.CopyFromPacket(pAVP->GetBuffer(), pAVP->GetLength());
		ptrIndex = newAVP.GetBuffer();
		nextAVP.CopyFromPacket(ptrIndex+newAVP.GetLength(), pAVP->GetLength()-newAVP.GetLength()+12);
		memcpy(nValue, nextAVP.GetBuffer(), 4);
		*nValue = ntohl(*nValue);
		return 0;
	}
	return -1;
}

