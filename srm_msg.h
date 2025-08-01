#ifndef __SRM_MSG_HEADER__
#define __SRM_MSG_HEADER__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace std;

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#define PARAM_STX 0x01
#define PARAM_ETX 0x02
#define EVENT_HEADER "event=%cevent.%s%c "
#define EVENT_STRPARAM_FORMAT "%s=%c%s%c "
#define EVENT_UINTPARAM_FORMAT "%s=%c%u%c "
#define EVENT_INTPARAM_FORMAT "%s=%c%d%c "
#define EVENT_HEXPARAM_FORMAT "%s=%c0x%x%c "
#define EVENT_BINPARAM_FORMAT "%s=%c%02x%02x%02x%02x%c "

#define CODE_SIP_AGENT	1
#define VERSION_SRM_MSG	1

#define DIVERSION_URI	1
#define DIVERSION_LIMIT	2
#define DIVERSION_COUNT	3

#define MAX_SRMMSG_SIZE 8192
#define MAX_TEMP_SIZE 2048
#define MAX_BODY_SIZE 4096
#define MAX_TOKEN_SIZE 128
#define MAX_VALUE_SIZE 1024

typedef struct _SRM_Head
{
	char 		nCode;
	char 		nVersion;
	unsigned short	nBoardNo;
	unsigned short	nChannelNo;
	unsigned short	nMessageId;
	unsigned int 	nLowCallId;
	unsigned int 	nHighCallId;
} SRM_Head;

class SRM_Msg
{
private:
	SRM_Head m_Head;
	char	*m_ptrIndex, *m_ptrResult, *ptrETX;
	char	m_Msg[MAX_SRMMSG_SIZE];
	char	m_strTokenName[MAX_TOKEN_SIZE];
	char	m_strTokenValue[MAX_VALUE_SIZE];
	char	m_strTemp[MAX_TEMP_SIZE];
	char	m_strBody[MAX_BODY_SIZE];
	int	m_nLength;

	void	TranslateName(char *strName, int nLength);
	char*	GetNextParam(char* ptrIndex);
public:
	SRM_Msg();
	~SRM_Msg();

	unsigned short GetBoardNo();
	void	SetBoardNo(unsigned short nValue);
	unsigned short GetChannelNo();
	void	SetChannelNo(unsigned short nValue);
	unsigned short GetMsgId();
	void	SetMsgId(unsigned short nValue);
	int	GetLowCallId();
	void	SetLowCallId(unsigned int nValue);
	int	GetHighCallId();
	void	SetHighCallId(unsigned int nValue);
	void	MakeHeadData();
	void	ParseHeadData();

	char*	GetRequestURI();
	void	SetRequestURI(char* pData);
	int	GetResponseCode();
	void	SetResponseCode(int nData);
	char*	GetServiceKey();
	void	SetServiceKey(char* pData);
	char*	GetDP();
	void	SetDP(char* pData);
	void	SetOtherParam(char* strName, char* strValue);
	void	SetOtherParam(char* strName, unsigned int nValue);
	char*	GetOtherParam(char* strName);

	char*	GetFrom();
	void	SetFrom(char* pData);
	char*	GetTo();
	void	SetTo(char* pData);
	int	GetCSeq();
	void	SetCSeq(int nData);
	char*	GetBody(unsigned int *nLength=NULL);
	void	SetBody(char* pData, unsigned int nLength);
	void	SetBodyDTMF(char* pData);
	char*	GetContentType();
	void	SetContentType(char* pData);
	char*	GetDate();
	void	SetDate(char* pData);
	int	GetExpires();
	void	SetExpires(int nData);
	int	GetMinSE();
	void	SetMinSE(int nData);
	char*	GetRAck();
	void	SetRAck(char* pData);
	char*	GetRoute();
	void	SetRoute(char* pData);
	int	GetRSeq();
	void	SetRSeq(int nData);
	char*	GetRequire();
	void	SetRequire(char* pData);
	char*	GetDiversion(unsigned char nIndex, unsigned char nType);
	void	SetDiversion(char* pData, unsigned char nIndex, unsigned char nType);
	char	GetDiversionLength();
	void	SetDiversionLength(int nData);
	char*	GetCallInfo();
	void	SetCallInfo(char* pData);
	char*	GetRequestDisposition();
	void	SetRequestDisposition(char* pData);

	void	SetOtherHeader(char* strName, char* strValue);
	void	SetOtherHeader(char* strName, unsigned int nValue);
	char*	GetOtherHeader(char* strName);

	int	UseSessionTimer();
	char*	GetRelayHeader(char* strName);
	void	SetRelayHeader(char* strName, char* strValue);
	void	SetRelayHeader(char* strName, unsigned int nValue);

	void	SetReceivedMsg(char *pMsg, int nLength);
	char*	GetMsgToSend(unsigned int *nLength);
};

#endif
