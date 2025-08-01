#include <stdio.h>

#include "sh_message.h"
#include "sh_CER.h"

SH_CER::SH_CER()
{
}

SH_CER::~SH_CER()
{
}

void SH_CER::Init()
{
	SH_MESSAGE::Init(CER_CODE, MSG_R_FLAG, APPLICATION_ID);
}
/*
void SH_CER::SetSessionId(char* strValue)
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
*/

void SH_CER::SetOriginHost(char* strValue)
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

void SH_CER::SetOriginRealm(char* strValue)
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

void SH_CER::SetHostIPAddress(char* strValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[128], pAddr[4];
	unsigned int nLength, nAddr;

	nAddr = inet_addr(strValue);
	memcpy(pAddr, &nAddr, 4);
	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%c%c%c%c%c%c", 0x00, 0x01, pAddr[0], pAddr[1], pAddr[2], pAddr[3]);
	sAVP1.Init(AVP_HOST_IP_ADDRESS, AVP_M_FLAG);
	sAVP1.AddString(pTemp, nLength);
//	sAVP1.AddBinary(pTemp, nLength);
	AddAVP(&sAVP1);
}

void SH_CER::SetVendorId(int nValue)
{
	SH_AVP	sAVP1;
	unsigned char pTemp[128];
	unsigned int nLength;

	sAVP1.Init(AVP_VENDOR_ID, AVP_M_FLAG);
	sAVP1.AddInt(nValue);
	AddAVP(&sAVP1);
}

void SH_CER::SetProductName(char* strValue)
{
	SH_AVP	gAVP, bAVP1;
	unsigned char pTemp[128];
	unsigned int nLength;

	memset(pTemp, 0x00, sizeof(pTemp));
	nLength = sprintf((char*)pTemp, "%s", strValue);
	bAVP1.Init(AVP_PRODUCT_NAME, AVP_M_FLAG);
	bAVP1.AddString(pTemp, nLength);
	AddAVP(&bAVP1);
}
