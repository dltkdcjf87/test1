#ifndef __SH_MESSAGE_HEADER__
#define __SH_MESSAGE_HEADER__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#include "sh_avp.h"

#define MAX_MSG_SIZE	10240

#define MSG_R_FLAG	0x80
#define MSG_P_FLAG	0x40
#define MSG_E_FLAG	0x20
#define MSG_T_FLAG	0x10

//3GPP Based Id
#define APPLICATION_ID	16777217
#define CER_CODE	257
#define UDR_CODE	306
#define DWR_CODE	280
#define PUR_CODE	307
#define TGPP_VENDOR	10415

//Diamter Based Type
#define AVP_HOST_IP_ADDRESS	257	//Address
#define AVP_SESSION_ID		263	//UTF8String
#define AVP_ORIGIN_HOST		264	//DiamIdent
#define AVP_VENDOR_ID		266	//Unsigned32
#define AVP_PRODUCT_NAME	269	//UTF8String
#define AVP_ORIGIN_REALM	296	//DiamIdent
#define AVP_DEST_REALM		283	//DiamIdent
#define AVP_DEST_HOST		293	//DiamIdent
#define AVP_VENDOR_APP_ID	260	//Grouped
#define AVP_VENDOR_ID		266	//Unsigned32
#define AVP_RESULT_CODE		268	//Unsigned32
#define AVP_AUTH_SESSION_STATE	277	//Unsigned32
#define AVP_EXP_RESULT		297	//Grouped
#define AVP_EXP_RESULT_CODE	298	//Unsigned32

//TS 29.229 Cx/Dx Based Type
#define AVP_PUBLIC_ID		601	//UTF8String
#define AVP_SERVER_NAME		602	//UTF8String

//TS 29.329 Sh Based Type
#define AVP_USER_IDENTITY	700	//Grouped
#define AVP_MSISDN		701	//OctetString
#define AVP_USER_DATA		702	//OctetString
#define AVP_DATA_REFERENCE	703	//Enumerated
#define AVP_DSAI_TAG		711	//OctetString

enum { Repository_Data=0, 
	IMSPublicIdentity=10, IMSUserState, S_CSCFName, InitialFilterCriteria,
	LocationInformation, UserState, ChargingInformation, MSISDN, PSIActivation, DSAI };

enum { STATE_MAINTAINED=0, NO_STATE_MAINTAINED };

using namespace std;

class SH_MESSAGE
{
protected:
	unsigned char 	m_cFlags;
private:
	unsigned char 	m_cVersion;
	unsigned int 	m_nCode;
	unsigned int 	m_nLength;
	unsigned int 	m_nAppId;
	unsigned int 	m_nHopId;
	unsigned int 	m_nEndId;

	unsigned int	m_nIndex;

	unsigned char	m_pBuffer[MAX_MSG_SIZE];
	SH_AVP		m_avpItem;

	void	GenerateHopId();
	void	GenerateEndId();

	int	SH_printf(char* fmt, ...);
	void	SH_showhex(char *buf, int cnt, char *info);
	SH_AVP*	GetNextAVP();

public:
	SH_MESSAGE();
	~SH_MESSAGE();

	void	Init(unsigned int nCode, unsigned char cFlags, unsigned int nAppId);
	int	AddAVP(SH_AVP* pData);
	int	MakeMessage();
	int	CopyFromPacket(unsigned char* pData, unsigned int nLength);
	int	GetDataToSend(unsigned char* pData, unsigned int* pLength);
	SH_AVP*	FindAVP(int nCode);

	void	ShowHex();
};

#endif
