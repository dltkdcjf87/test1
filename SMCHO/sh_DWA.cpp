#include <stdio.h>

#include "sh_message.h"
#include "sh_DWA.h"

SH_DWA::SH_DWA()
{
}

SH_DWA::~SH_DWA()
{
}

void SH_DWA::Init()
{
	m_cFlags = 0;
}

void SH_DWA::SetOriginHost(char* strValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[128];
	unsigned int nLength;

	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	sAVP1.Init(AVP_ORIGIN_HOST, AVP_M_FLAG);
	sAVP1.AddString(pTemp, nLength);
	AddAVP(&sAVP1);
}

void SH_DWA::SetOriginRealm(char* strValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[128];
	unsigned int nLength;

	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	sAVP1.Init(AVP_ORIGIN_REALM, AVP_M_FLAG);
	sAVP1.AddString(pTemp, nLength);
	AddAVP(&sAVP1);
}

void SH_DWA::SetResultCode(int nValue)
{
	SH_AVP	sAVP2;
	sAVP2.Init(AVP_RESULT_CODE, AVP_M_FLAG);
	sAVP2.AddInt(nValue);
	AddAVP(&sAVP2);
}
