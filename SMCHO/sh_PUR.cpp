#include <stdio.h>

#include "sh_message.h"
#include "sh_PUR.h"

SH_PUR::SH_PUR()
{
}

SH_PUR::~SH_PUR()
{
}

void SH_PUR::Init()
{
	SH_MESSAGE::Init(PUR_CODE, MSG_R_FLAG, APPLICATION_ID);
}

void SH_PUR::SetSessionId(char* strValue)
{
	SH_AVP	gAVP2, oAVP, bAVP2, bAVP3;
	unsigned char pTemp[128];
	unsigned int nLength;
	struct timeval aTime;

	gettimeofday( &aTime, NULL );
	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s;%d;%d", strValue, time(NULL), aTime.tv_usec/1000 );
	oAVP.Init(AVP_SESSION_ID, AVP_M_FLAG);
	oAVP.AddString(pTemp, nLength);
	AddAVP(&oAVP);

	gAVP2.Init(AVP_VENDOR_APP_ID, AVP_M_FLAG);
	bAVP2.Init(AVP_VENDOR_ID, AVP_M_FLAG);
	bAVP2.AddInt(TGPP_VENDOR);
	gAVP2.AddData(&bAVP2);
	AddAVP(&gAVP2);

	bAVP3.Init(AVP_AUTH_SESSION_STATE, AVP_M_FLAG);
	bAVP3.AddInt(NO_STATE_MAINTAINED);
	AddAVP(&bAVP3);
}

void SH_PUR::SetOriginHost(char* strValue)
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

void SH_PUR::SetOriginRealm(char* strValue)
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

void SH_PUR::SetDestHost(char* strValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[128];
	unsigned int nLength;

	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	sAVP1.Init(AVP_DEST_HOST, AVP_M_FLAG);
	sAVP1.AddString(pTemp, nLength);
	AddAVP(&sAVP1);
}

void SH_PUR::SetDestRealm(char* strValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[128];
	unsigned int nLength;

	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	sAVP1.Init(AVP_DEST_REALM, AVP_M_FLAG);
	sAVP1.AddString(pTemp, nLength);
	AddAVP(&sAVP1);
}

void SH_PUR::SetUserId(char* strValue)
{
	SH_AVP	gAVP, bAVP1;
	unsigned char pTemp[128];
	unsigned int nLength;

	gAVP.Init(AVP_USER_IDENTITY, AVP_M_FLAG|AVP_V_FLAG, TGPP_VENDOR);
	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	bAVP1.Init(AVP_PUBLIC_ID, AVP_M_FLAG|AVP_V_FLAG, TGPP_VENDOR);
	bAVP1.AddString(pTemp, nLength);
	gAVP.AddData(&bAVP1);
	AddAVP(&gAVP);
}

void SH_PUR::SetDataReference(int nValue)
{
	SH_AVP	sAVP2;
	sAVP2.Init(AVP_DATA_REFERENCE, AVP_M_FLAG|AVP_V_FLAG, TGPP_VENDOR);
	sAVP2.AddInt(nValue);
	AddAVP(&sAVP2);
}

void SH_PUR::SetUserData(char* strValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[1024];
	unsigned int nLength;

	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	sAVP1.Init(AVP_USER_DATA, AVP_M_FLAG);
	sAVP1.AddString(pTemp, nLength);
	AddAVP(&sAVP1);
}

void SH_PUR::SetServerName(char* strValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[256];
	unsigned int nLength;

	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	sAVP1.Init(AVP_SERVER_NAME, AVP_M_FLAG|AVP_V_FLAG);
	sAVP1.AddString(pTemp, nLength);
	AddAVP(&sAVP1);
}

void SH_PUR::SetDSAITag(char* strValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[256];
	unsigned int nLength;

	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	sAVP1.Init(AVP_DSAI_TAG, AVP_M_FLAG|AVP_V_FLAG);
	sAVP1.AddString(pTemp, nLength);
	AddAVP(&sAVP1);
}
