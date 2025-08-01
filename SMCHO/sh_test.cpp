#include <stdio.h>
#include "sh_manager.h"
#include "sh_CER.h"
#include "sh_UDR.h"
#include "sh_UDA.h"
#include "sh_PUR.h"
#include "sh_PUA.h"

int	main(int arvc, char* argv[])
{
	char pBuffer[1024], strTemp[256];
	int nResult, nValue;
	SH_MANAGER aManager;
	SH_CER aCER;
	SH_UDR aUDR;
	SH_UDA aUDA;
	SH_PUR aPUR;
	SH_PUA aPUA;

	aCER.Init();
	aCER.SetOriginHost("as1oms.octave.com");
	aCER.SetOriginRealm("octave.com");
	aCER.SetHostIPAddress("222.106.149.32");
	aCER.SetVendorId(TGPP_VENDOR);
	aCER.SetProductName("MCPAS");
#if 0
	aUDR.Init();
	aUDR.SetSessionId("as1oms.octave.com");
	aUDR.SetOriginHost("as1oms.octave.com");
	aUDR.SetOriginRealm("octave.com");
	aUDR.SetDestHost("hss3.imstest.com");
	aUDR.SetDestRealm("imstest.com");
//	aUDR.SetUserId("sip:900_5011@octave.com");
//	aUDR.SetUserId("tel:025263035");
	aUDR.SetUserId("tel:0709002011");
	aUDR.SetDataReference(S_CSCFName);
#endif

	aPUR.Init();
	aPUR.SetSessionId("as1oms.octave.com");
	aPUR.SetOriginHost("as1oms.octave.com");
	aPUR.SetOriginRealm("octave.com");
	aPUR.SetDestHost("wm-hssnew1.kt.com");
	aPUR.SetDestRealm("kt.com");
	aPUR.SetUserId("sip:0251148089@octave.com");
	aPUR.SetDataReference(DSAI);
//	aPUR.SetServerName("sip:as1.octave.com");
//	aPUR.SetDSAITag("V_MMCM@as1.octave.com;term");
	aPUR.SetUserData("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\r\n\
<Sh-Data>\r\n<Sh-IMS-Data>\r\n<Extension>\r\n<Extension>\r\n\
<DSAI>\r\n\
<DSAI-Tag>D_MMCM</DSAI-Tag>\r\n\
<DSAI-Value>0</DSAI-Value>\r\n\
</DSAI>\r\n\
</Extension>\r\n</Extension>\r\n</Sh-IMS-Data>\r\n</Sh-Data>");

	aManager.Init("125.152.135.100", 3868, FALSE);
//	aManager.Init("147.6.8.192", 3868, TRUE);
	nResult=aManager.Connect();
	if (nResult < 0)
	{
		printf("HSS Connection Error (%d)\n", nResult);
		exit(-1);
	}

	nResult = aManager.SendMessage(&aCER, pBuffer);
	if (nResult < 0)
	{
		aManager.Disconnect();
		printf("Sh CER Test Error (%d)\n", nResult);
		exit(-2);
	}
	aUDA.CopyFromPacket((unsigned char*)pBuffer, nResult);
	nValue = 0;
	aUDA.GetResultCode(&nValue);
	printf("ResultCode=%d\n",nValue);

#if 0
	nResult = aManager.SendMessage(&aUDR, pBuffer);
	if (nResult < 0)
	{
		printf("Sh UDR Test Error (%d)\n", nResult);
	}
	else
	{
		aUDA.CopyFromPacket((unsigned char*)pBuffer, nResult);
		nValue = 0;
		aUDA.GetResultCode(&nValue);
		printf("ResultCode=%d\n",nValue);
		memset(strTemp, 0x00, sizeof(strTemp));
		aUDA.GetSessionId(strTemp);
		printf("SessionId=%s\n",strTemp);
		memset(strTemp, 0x00, sizeof(strTemp));
		aUDA.GetOriginHost(strTemp);
		printf("OriginHost=%s\n",strTemp);
		memset(strTemp, 0x00, sizeof(strTemp));
		aUDA.GetUserId(strTemp);
		printf("PublicId=%s\n",strTemp);
		nValue = 0;
		aUDA.GetDataReference(&nValue);
		printf("DataRef=%d\n",nValue);
		memset(strTemp, 0x00, sizeof(strTemp));
		aUDA.GetUserData(strTemp);
		printf("UserData=%s\n",strTemp);
		nValue = 0;
		aUDA.GetExperimentalResult(&nValue);
		printf("ExperimentalResult=%d\n",nValue);
	}
#endif
	aPUR.ShowHex();
	nResult = aManager.SendMessage(&aPUR, pBuffer);
	if (nResult < 0)
	{
		printf("Sh PUR Test Error (%d)\n", nResult);
	}
	else
	{
		aPUA.CopyFromPacket((unsigned char*)pBuffer, nResult);
		nValue = 0;
		aPUA.GetResultCode(&nValue);
		printf("ResultCode=%d\n",nValue);
		memset(strTemp, 0x00, sizeof(strTemp));
		aPUA.GetSessionId(strTemp);
		printf("SessionId=%s\n",strTemp);
		memset(strTemp, 0x00, sizeof(strTemp));
		aPUA.GetOriginHost(strTemp);
		printf("OriginHost=%s\n",strTemp);
//		memset(strTemp, 0x00, sizeof(strTemp));
//		aPUA.GetUserId(strTemp);
//		printf("PublicId=%s\n",strTemp);
		nValue = 0;
		aPUA.GetExperimentalResult(&nValue);
		printf("ExperimentalResult=%d\n",nValue);
	}
	aManager.Disconnect();

	return 0;
}
