#include "srm_msg.h"

SRM_Msg::SRM_Msg()
{
	memset(&m_Head, 0x00, sizeof(SRM_Head));
	m_Head.nCode = CODE_SIP_AGENT;
	m_Head.nVersion = VERSION_SRM_MSG;
	m_nLength = 0;
}

SRM_Msg::~SRM_Msg()
{
}

//------------------------------------------------------------------------------------------------//
// Message Header Part
//------------------------------------------------------------------------------------------------//

unsigned short SRM_Msg::GetBoardNo()
{
	return m_Head.nBoardNo;
}

void SRM_Msg::SetBoardNo(unsigned short nValue)
{
	m_Head.nBoardNo = nValue;
}

unsigned short SRM_Msg::GetChannelNo()
{
	return m_Head.nChannelNo;
}

void SRM_Msg::SetChannelNo(unsigned short nValue)
{
	m_Head.nChannelNo = nValue;
}

unsigned short SRM_Msg::GetMsgId()
{
	return m_Head.nMessageId;
}

void SRM_Msg::SetMsgId(unsigned short nValue)
{
	m_Head.nMessageId = nValue;
}

int SRM_Msg::GetLowCallId()
{
	return m_Head.nLowCallId;
}

void SRM_Msg::SetLowCallId(unsigned int nValue)
{
	m_Head.nLowCallId = nValue;
}

int SRM_Msg::GetHighCallId()
{
	return m_Head.nHighCallId;
}

void SRM_Msg::SetHighCallId(unsigned int nValue)
{
	m_Head.nHighCallId = nValue;
}

void SRM_Msg::MakeHeadData()
{
	memcpy(m_Msg, &m_Head, sizeof(SRM_Head));
	m_nLength = sizeof(SRM_Head);
	m_Msg[sizeof(SRM_Head)] = '\0';
}

void SRM_Msg::ParseHeadData()
{
	memcpy(&m_Head, m_Msg, sizeof(SRM_Head));
}

//------------------------------------------------------------------------------------------------//
// Message Data Part
//------------------------------------------------------------------------------------------------//

char* SRM_Msg::GetRequestURI()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "ruri=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+6, ptrETX-m_ptrIndex-6);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetRequestURI(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "ruri", PARAM_STX, pData, PARAM_ETX);
}

int SRM_Msg::GetResponseCode()
{
	int nResult = 500;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "code=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+6, ptrETX-m_ptrIndex-6);
		nResult = atoi(m_strTemp);
	}
	return nResult;
}

void SRM_Msg::SetResponseCode(int nData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_INTPARAM_FORMAT, "code", PARAM_STX, nData, PARAM_ETX);
}

char* SRM_Msg::GetServiceKey()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "svckey=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+8, ptrETX-m_ptrIndex-8);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetServiceKey(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "svckey", PARAM_STX, pData, PARAM_ETX);
}

char* SRM_Msg::GetDP()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "dp=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+4, ptrETX-m_ptrIndex-4);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetDP(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "dp", PARAM_STX, pData, PARAM_ETX);
}

void SRM_Msg::SetOtherParam(char* strName, char* strValue)
{
	char strText[64];
	int nLength;
	memset(strText, 0x00, sizeof(strText));
	nLength = sprintf(strText, "%s", strName);
	TranslateName(strText, nLength);
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, strText, PARAM_STX, strValue, PARAM_ETX);
}

void SRM_Msg::SetOtherParam(char* strName, unsigned int nValue)
{
	char strText[64];
	int nLength;
	memset(strText, 0x00, sizeof(strText));
	nLength = sprintf(strText, "%s", strName);
	TranslateName(strText, nLength);
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_UINTPARAM_FORMAT, strText, PARAM_STX, nValue, PARAM_ETX);
}

char* SRM_Msg::GetOtherParam(char* strName)
{
	char strTemp[128];
	int nLength;
	memset(strTemp, 0x00, sizeof(strTemp));
	nLength = sprintf(strTemp, "%s=", strName);
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), strTemp);
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+nLength+1, ptrETX-m_ptrIndex-nLength-1);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}
//------------------------------------------------------------------------------------------------//
// Message Common Data Part
//------------------------------------------------------------------------------------------------//

char* SRM_Msg::GetFrom()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.from=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+11, ptrETX-m_ptrIndex-11);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetFrom(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "head.from", PARAM_STX, pData, PARAM_ETX);
}

char* SRM_Msg::GetTo()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.to=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+9, ptrETX-m_ptrIndex-9);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetTo(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "head.to", PARAM_STX, pData, PARAM_ETX);
}

int SRM_Msg::GetCSeq()
{
	int nResult = 0;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.cseq=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+11, ptrETX-m_ptrIndex-11);
		nResult = atoi(m_strTemp);
	}
	return nResult;
}

void SRM_Msg::SetCSeq(int nData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_INTPARAM_FORMAT, "head.cseq", PARAM_STX, nData, PARAM_ETX);
}

char* SRM_Msg::GetContentType()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "body.type=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+11, ptrETX-m_ptrIndex-11);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetContentType(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "body.type", PARAM_STX, pData, PARAM_ETX);
}

char* SRM_Msg::GetBody(unsigned int *nLength)
{
	*nLength = 0;
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "body.length=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+13, ptrETX-m_ptrIndex-13);
		*nLength = atoi(m_strTemp);
	}
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "body.data=");
	if (m_ptrIndex)
	{
		memset(m_strBody, 0x00, sizeof(m_strBody));
		if (nLength > 0)
			memcpy(m_strBody, m_ptrIndex+11, *nLength);
		else
		{
			ptrETX = strchr(m_ptrIndex, PARAM_ETX);
			memcpy(m_strBody, m_ptrIndex+11, ptrETX-m_ptrIndex-11);
			*nLength = (int)(ptrETX-m_ptrIndex-11);
		}
		m_ptrResult = m_strBody;
	}
	return m_ptrResult;
}

void SRM_Msg::SetBody(char* pData, unsigned int nLength)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_INTPARAM_FORMAT, "body.length", PARAM_STX, nLength, PARAM_ETX);
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "body.data", PARAM_STX, "", PARAM_ETX);
	memcpy(&m_Msg[m_nLength-2], pData, nLength);
	m_Msg[m_nLength-2+nLength] = PARAM_ETX;
	m_Msg[m_nLength-1+nLength] = 0x20;
	m_Msg[m_nLength+nLength] = '\0';
	m_nLength += nLength;
}

void SRM_Msg::SetBodyDTMF(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_INTPARAM_FORMAT, "body.length", PARAM_STX, 4, PARAM_ETX);
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_BINPARAM_FORMAT, "body.data", PARAM_STX, *pData, *(pData+1), *(pData+2), *(pData+3), PARAM_ETX);
}

char* SRM_Msg::GetDate()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.date=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+11, ptrETX-m_ptrIndex-11);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetDate(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "head.date", PARAM_STX, pData, PARAM_ETX);
}

int SRM_Msg::GetExpires()
{
	int nResult = 0;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.expires=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+13, ptrETX-m_ptrIndex-13);
		nResult = atoi(m_strTemp);
	}
	return nResult;
}

void SRM_Msg::SetExpires(int nData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_INTPARAM_FORMAT, "head.expires", PARAM_STX, nData, PARAM_ETX);
}

int SRM_Msg::GetMinSE()
{
	int nResult = 0;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.minse=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+12, ptrETX-m_ptrIndex-12);
		nResult = atoi(m_strTemp);
	}
	return nResult;
}

void SRM_Msg::SetMinSE(int nData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_INTPARAM_FORMAT, "head.minse", PARAM_STX, nData, PARAM_ETX);
}

char* SRM_Msg::GetRAck()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.rack=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+11, ptrETX-m_ptrIndex-11);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetRAck(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "head.rack", PARAM_STX, pData, PARAM_ETX);
}

char* SRM_Msg::GetRoute()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.route=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+12, ptrETX-m_ptrIndex-12);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetRoute(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "head.route", PARAM_STX, pData, PARAM_ETX);
}

int SRM_Msg::GetRSeq()
{
	int nResult = 0;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.rseq=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+11, ptrETX-m_ptrIndex-11);
		nResult = atoi(m_strTemp);
	}
	return nResult;
}

void SRM_Msg::SetRSeq(int nData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_INTPARAM_FORMAT, "head.rseq", PARAM_STX, nData, PARAM_ETX);
}

char* SRM_Msg::GetRequire()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.require=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+14, ptrETX-m_ptrIndex-14);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetRequire(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "head.require", PARAM_STX, pData, PARAM_ETX);
}

char* SRM_Msg::GetNextParam(char* ptrIndex)
{
	char *ptrETX2, *ptrNEXT;
//	ptrETX = strchr(ptrIndex, PARAM_ETX);
	ptrNEXT = strchr(ptrIndex, PARAM_STX);
	ptrETX2 = strchr(ptrIndex, PARAM_ETX);
//	printf("getNextParam ptrNEXT=[%s], ptrETX2=[%s]\n", (ptrNEXT) ? ptrNEXT : "NULL", (ptrETX2) ? ptrETX2 : "NULL" );
	if (ptrNEXT)
	{
		memset(m_strTokenName, 0x00, sizeof(m_strTokenName));
		memcpy(m_strTokenName, ptrIndex, ptrNEXT-ptrIndex-1);
		memset(m_strTokenValue, 0x00, sizeof(m_strTokenValue));
		memcpy(m_strTokenValue, ptrNEXT+1, ptrETX2-ptrNEXT-1);
//		printf("getNextParam token=%s, value=%s\n", m_strTokenName, m_strTokenValue);
		return ptrETX2+2;
	}
	else
	{
		m_strTokenName[0] = '\0';
		m_strTokenValue[0] = '\0';
		return NULL;
	}
}

char* SRM_Msg::GetDiversion(unsigned char nIndex, unsigned char nType)
{
	char strText[64], *ptrTemp;
	int nLength;
	bool bLoop = TRUE;
	m_ptrResult = NULL;
	memset(strText, 0x00, sizeof(strText));
	nLength = sprintf(strText, "head.diversion.data[%d].uri=", nIndex);
	switch(nType)
	{
		case DIVERSION_URI:
			m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), strText);
			if (m_ptrIndex)
			{
				ptrETX = strchr(m_ptrIndex, PARAM_ETX);
				memset(m_strTemp, 0x00, sizeof(m_strTemp));
				memcpy(m_strTemp, m_ptrIndex+nLength+1, ptrETX-m_ptrIndex-nLength-1);
				m_ptrResult = m_strTemp;
			}
			break;
		case DIVERSION_LIMIT:
			m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), strText);
			if (m_ptrIndex)
			{
				nLength = sprintf(strText, "head.diversion.data[%d].limit", nIndex);
				while(bLoop)
				{
					m_ptrIndex = GetNextParam(m_ptrIndex);
					if (m_ptrIndex && m_strTokenName && m_strTokenValue)
					{
						if (strcmp(m_strTokenName, "*.limit")==0||strcmp(m_strTokenName, strText)==0)
						{
							m_ptrResult = m_strTokenValue;
							bLoop = FALSE;
						}
						else if (m_strTokenName[0]!='*'&&strstr(m_strTokenName, "head.diversion")==NULL)
						{
							bLoop = FALSE;
						}
					}
					else 
						bLoop = FALSE;
				}
			}
			break;
		case DIVERSION_COUNT:
			m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), strText);
			if (m_ptrIndex)
			{
				nLength = sprintf(strText, "head.diversion.data[%d].count", nIndex);
				while(bLoop)
				{
					m_ptrIndex = GetNextParam(m_ptrIndex);
					if (m_ptrIndex && m_strTokenName && m_strTokenValue)
					{
						if (strcmp(m_strTokenName, "*.count")==0||strcmp(m_strTokenName, strText)==0)
						{
							m_ptrResult = m_strTokenValue;
							bLoop = FALSE;
						}
						else if (m_strTokenName[0]!='*'&&strstr(m_strTokenName,"head.diversion")==NULL)
						{
							bLoop = FALSE;
						}
					}
					else 
					{
						bLoop = FALSE;
					}
				}
			}
			break;
	};
	return m_ptrResult;
}

void SRM_Msg::SetDiversion(char* pData, unsigned char nIndex, unsigned char nType)
{
	char strText[64];
	memset(strText, 0x00, sizeof(strText));
	switch(nType)
	{
		case DIVERSION_URI:
			sprintf(strText, "head.diversion.data[%d].uri", nIndex);
			m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, strText, PARAM_STX, pData, PARAM_ETX);
			break;
		case DIVERSION_LIMIT:
			m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "*.limit", PARAM_STX, pData, PARAM_ETX);
			break;
		case DIVERSION_COUNT:
			m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "*.count", PARAM_STX, pData, PARAM_ETX);
			break;
	}
}

char SRM_Msg::GetDiversionLength()
{
	char nResult = 0;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.diversion.length=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+23, ptrETX-m_ptrIndex-23);
		nResult = atoi(m_strTemp);
	}
	return nResult;
}

void SRM_Msg::SetDiversionLength(int nData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_INTPARAM_FORMAT, "head.diversion.length", PARAM_STX, nData, PARAM_ETX);
}

char* SRM_Msg::GetCallInfo()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.callinfo=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+15, ptrETX-m_ptrIndex-15);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetCallInfo(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "head.callinfo", PARAM_STX, pData, PARAM_ETX);
}

char* SRM_Msg::GetRequestDisposition()
{
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.request_disposition=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+26, ptrETX-m_ptrIndex-26);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::SetRequestDisposition(char* pData)
{
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, "head.request_disposition", PARAM_STX, pData, PARAM_ETX);
}

//------------------------------------------------------------------------------------------------//
// Message Extend Functions 
//------------------------------------------------------------------------------------------------//

void SRM_Msg::SetOtherHeader(char* strName, char* strValue)
{
	char strText[64];
	int nLength;
	memset(strText, 0x00, sizeof(strText));
	nLength = sprintf(strText, "head.%s", strName);
	TranslateName(strText, nLength);
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, strText, PARAM_STX, strValue, PARAM_ETX);
}

void SRM_Msg::SetOtherHeader(char* strName, unsigned int nValue)
{
	char strText[64];
	int nLength;
	memset(strText, 0x00, sizeof(strText));
	nLength = sprintf(strText, "head.%s", strName);
	TranslateName(strText, nLength);
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_UINTPARAM_FORMAT, strText, PARAM_STX, nValue, PARAM_ETX);
}

char* SRM_Msg::GetOtherHeader(char* strName)
{
	char strTemp[64];
	int nLength;
	memset(strTemp, 0x00, sizeof(strTemp));
	nLength = sprintf(strTemp, "head.%s=", strName);
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), strTemp);
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+nLength+1, ptrETX-m_ptrIndex-nLength-1);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

int SRM_Msg::UseSessionTimer()
{
	int bResult = 0;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), "head.session_timer=");
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+20, ptrETX-m_ptrIndex-20);
		bResult = atoi(m_strTemp);
	}
	return bResult;
}

char* SRM_Msg::GetRelayHeader(char* strName)
{
	char strTemp[64];
	int nLength;
	memset(strTemp, 0x00, sizeof(strTemp));
	nLength = sprintf(strTemp, "rhead.%s=", strName);
	TranslateName(strTemp, nLength);
	m_ptrResult = NULL;
	m_ptrIndex = strstr(m_Msg+sizeof(SRM_Head), strTemp);
	if (m_ptrIndex)
	{
		ptrETX = strchr(m_ptrIndex, PARAM_ETX);
		memset(m_strTemp, 0x00, sizeof(m_strTemp));
		memcpy(m_strTemp, m_ptrIndex+nLength+1, ptrETX-m_ptrIndex-nLength-1);
		m_ptrResult = m_strTemp;
	}
	return m_ptrResult;
}

void SRM_Msg::TranslateName(char strName[], int nLength)
{
	for(int nLoop=0;nLoop<nLength;nLoop++)
	{
		if (strName[nLoop]>='A'&&strName[nLoop]<='Z')
		{
			strName[nLoop] = strName[nLoop]+32;
		}
		else if (strName[nLoop]=='-')
		{
			strName[nLoop] = '_';
		}
	}
}

void SRM_Msg::SetRelayHeader(char* strName, char* strValue)
{
	char strText[64];
	int nLength;
	memset(strText, 0x00, sizeof(strText));
	nLength = sprintf(strText, "rhead.%s", strName);
	TranslateName(strText, nLength);
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_STRPARAM_FORMAT, strText, PARAM_STX, strValue, PARAM_ETX);
}

void SRM_Msg::SetRelayHeader(char* strName, unsigned int nValue)
{
	char strText[64];
	int nLength;
	memset(strText, 0x00, sizeof(strText));
	nLength = sprintf(strText, "rhead.%s", strName);
	TranslateName(strText, nLength);
	m_nLength += sprintf(m_Msg+m_nLength, EVENT_UINTPARAM_FORMAT, strText, PARAM_STX, nValue, PARAM_ETX);
}

//------------------------------------------------------------------------------------------------//
// Message Buffer Functions 
//------------------------------------------------------------------------------------------------//

void SRM_Msg::SetReceivedMsg(char* pMsg, int nLength)
{
	memset(m_Msg, 0x00, sizeof(m_Msg));
	memcpy(m_Msg, pMsg, nLength);
	ParseHeadData();
}

char* SRM_Msg::GetMsgToSend(unsigned int *nLength)
{
	*nLength = m_nLength;
	return (m_Msg);
}
