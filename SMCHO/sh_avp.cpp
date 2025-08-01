#include "sh_avp.h"

SH_AVP::SH_AVP()
{
}

SH_AVP::~SH_AVP()
{
}

void	SH_AVP::Init(unsigned int nCode, unsigned char cFlags, unsigned int nVendorId)
{
	m_nCode = nCode;// & 0x00FFFFFF;
	m_cFlags = cFlags;
	m_nVendorId = nVendorId;
	if ((m_cFlags & AVP_V_FLAG) == AVP_V_FLAG)
	{
		m_nIndex = 12;
	}
	else
	{
		m_nIndex = 8;
	}
	m_nDiff = 0;
}

int	SH_AVP::AddData(SH_AVP* pData)
{
	unsigned char pTemp[1024];
	unsigned int nLength = sizeof(pTemp);
	pData->GetDataToSend(pTemp, &nLength);
	memcpy(m_pBuffer+m_nIndex, pTemp, nLength);
	m_nLength = nLength;
	m_nAVPLength = m_nLength+m_nIndex;
}

int	SH_AVP::AddBinary(unsigned char* pData, unsigned int nLength)
{
	unsigned int nDiff, nLoop;
	memcpy(m_pBuffer+m_nIndex, pData, nLength);
	m_nLength = nLength;
#if 0
	nDiff = 4-(m_nLength%4);
	if (nDiff!=4)
	{
		for(nLoop=0;nLoop<nDiff;nLoop++)
		{
			m_pBuffer[m_nIndex+m_nLength] = '\0';
			m_nLength++;
		}
	}
#endif
	m_nAVPLength = m_nLength+m_nIndex;
}

int	SH_AVP::AddString(unsigned char* pData, unsigned int nLength)
{
	unsigned int nDiff, nLoop;
	memcpy(m_pBuffer+m_nIndex, pData, nLength);
	m_nLength = nLength;
	m_nDiff = 4-(m_nLength%4);
	if (m_nDiff!=4)
	{
		for(nLoop=0;nLoop<m_nDiff;nLoop++)
		{
			m_pBuffer[m_nIndex+m_nLength+nLoop] = '\0';
//			m_nLength++;
		}
	}
	else
		m_nDiff = 0;
	m_nAVPLength = m_nLength+m_nIndex;
//	printf("AVPLength=%d, Length=%d, nIndex=%d, nDiff=%d\n", m_nAVPLength, m_nLength, m_nIndex, nDiff);
}

int	SH_AVP::AddFloat(float nData)
{
	unsigned int nTemp;
	nTemp = htonl((unsigned int)nData);
	memcpy(m_pBuffer+m_nIndex, &nTemp, 4);
	m_nLength = 4;
	m_nAVPLength = m_nLength+m_nIndex;
}

int	SH_AVP::AddFloat64(float nData1, float nData2)
{
	unsigned int nTemp1, nTemp2;
	nTemp1 = htonl((unsigned int)nData1);
	nTemp2 = htonl((unsigned int)nData2);
	memcpy(m_pBuffer+m_nIndex, &nTemp1, 4);
	memcpy(m_pBuffer+m_nIndex+4, &nTemp1, 4);
	m_nLength = 8;
	m_nAVPLength = m_nLength+m_nIndex;
}

int	SH_AVP::AddInt(int nData)
{
	unsigned int nTemp;
	nTemp = htonl((unsigned int)nData);
	memcpy(m_pBuffer+m_nIndex, &nTemp, 4);
	m_nLength = 4;
	m_nAVPLength = m_nLength+m_nIndex;
}

int	SH_AVP::AddInt64(int nData1, int nData2)
{
	unsigned int nTemp1, nTemp2;
	nTemp1 = htonl((unsigned int)nData1);
	nTemp2 = htonl((unsigned int)nData2);
	memcpy(m_pBuffer+m_nIndex, &nTemp1, 4);
	memcpy(m_pBuffer+m_nIndex+4, &nTemp2, 4);
	m_nLength += 8;
	m_nAVPLength = m_nLength+m_nIndex;
}

int	SH_AVP::AddUInt(unsigned int nData)
{
	unsigned int nTemp;
	nTemp = htonl((unsigned int)nData);
	memcpy(m_pBuffer+m_nIndex, &nTemp, 4);
	m_nLength += 4;
	m_nAVPLength = m_nLength+m_nIndex;
}

int	SH_AVP::AddUInt64(unsigned int nData1, unsigned int nData2)
{
	unsigned int nTemp1, nTemp2;
	nTemp1 = htonl((unsigned int)nData1);
	nTemp2 = htonl((unsigned int)nData2);
	memcpy(m_pBuffer+m_nIndex, &nTemp1, 4);
	memcpy(m_pBuffer+m_nIndex+4, &nTemp2, 4);
	m_nLength += 8;
	m_nAVPLength = m_nLength+m_nIndex;
}

int	SH_AVP::CopyFromPacket(unsigned char* pData, unsigned int nLength)
{
	memcpy(m_pBuffer, pData, nLength);
	Decode();
}

int	SH_AVP::GetDataToSend(unsigned char* pData, unsigned int* pLength)
{
	unsigned int nTemp;
	nTemp = htonl(m_nCode);
	memcpy(m_pBuffer, &nTemp, 4);
	nTemp = htonl(m_nAVPLength);
	memcpy(m_pBuffer+4, &nTemp, 4);
	memcpy(m_pBuffer+4, &m_cFlags, 1);
	nTemp = htonl(m_nVendorId);
	if ((m_cFlags & AVP_V_FLAG) == AVP_V_FLAG)
	{
		memcpy(m_pBuffer+8, &nTemp, 4);
	}
	memcpy(pData, m_pBuffer, m_nAVPLength+m_nDiff);
	*pLength = m_nAVPLength+m_nDiff;
//	printf("AVPLength=%d, Flags=%x, code=%d\n", m_nAVPLength, m_cFlags, m_nCode);
}

void	SH_AVP::Encode()
{
	unsigned int nTemp;
	nTemp = htonl(m_nCode);
	memcpy(m_pBuffer, &nTemp, 4);
	nTemp = htonl(m_nAVPLength);
	memcpy(m_pBuffer+4, &nTemp, 4);
	memcpy(m_pBuffer+4, &m_cFlags, 1);
	nTemp = htonl(m_nVendorId);
	if ((m_cFlags & AVP_V_FLAG) == AVP_V_FLAG)
	{
		memcpy(m_pBuffer+8, &nTemp, 4);
	}
}

void	SH_AVP::Decode()
{
	unsigned int nTemp;
	memcpy(&nTemp, m_pBuffer, 4);
	m_nCode = ntohl(nTemp);
	memcpy(&nTemp, m_pBuffer+4, 4);
	memcpy(&m_cFlags, m_pBuffer+4, 1);
	m_nAVPLength = ntohl(nTemp) & 0x00FFFFFF;
	m_nLength = m_nAVPLength - 8;
	m_nIndex = 8;
	if ( (m_cFlags & AVP_V_FLAG) == AVP_V_FLAG )
	{
		memcpy(&nTemp, m_pBuffer+8, 4);
		m_nVendorId = ntohl(nTemp);
		m_nLength = m_nLength - 4;
		m_nIndex = 12;
	}
}

unsigned int SH_AVP::GetCode()
{
	return m_nCode;
}

unsigned char SH_AVP::GetFlag()
{
	return m_cFlags;
}

unsigned int SH_AVP::GetLength()
{
	return m_nLength;
}

unsigned int SH_AVP::GetAVPLength()
{
	return m_nAVPLength;
}

unsigned int SH_AVP::GetVendorId()
{
	return m_nVendorId;
}

unsigned char* SH_AVP::GetBuffer()
{
	return m_pBuffer+m_nIndex;
}

void	SH_AVP::Display()
{
	printf("Code=%d, Flag=%x, Vendor=%d, AVPLen=%d\n", m_nCode, m_cFlags, m_nVendorId, m_nAVPLength);
	SH_showhex((char*)m_pBuffer+m_nIndex, m_nLength, "AVP Data");
}

int	SH_AVP::SH_printf(char *fmt, ...)
{
        va_list arg;
        char strbuf[256];
        int done, nIndex=0;
        long clock;
        struct tm* mydate;

        time(&clock);
        mydate = localtime(&clock);

        memset( strbuf, 0x00, 256);
        nIndex = sprintf(strbuf, "[%04d/%02d/%02d %02d:%02d:%02d] ", mydate->tm_year+1900, mydate->tm_mon+1, mydate->tm_mday, mydate->tm_hour, mydate->tm_min, mydate->tm_sec );

        va_start( arg, fmt );
        done = vsprintf( strbuf+nIndex, fmt, arg );
        va_end( arg );

        printf("%s", strbuf);

        return(done);
}

void	SH_AVP::SH_showhex(char *buf, int cnt, char *info)
{
    char title[70];
    char tempTitle[] = {
        "##########################################################################\n"};

    int len;
    int noOfItem = 16;
    int Li, LMax, ToDo, Bi, Ai;
    char Ascii[80];
    unsigned char B;
    int tlen, t1len;
    char tStr[256];

    if(cnt <= 0){
        return;
    }

    len = strlen(info);
    if(len > 48){
        strcpy(title, " [");
        strncat(title, info, 48);
        strcat(title, "] ");
    } else sprintf(title, " [%s:%04d] ", info, cnt);

    bcopy(title, tempTitle + ((strlen(tempTitle)/2) - (strlen(title)/2)),
        strlen(title));
    SH_printf(tempTitle);

    /* Dump to std out in hex followed by ascii */
    for(ToDo = cnt, Bi = 0 ; ToDo > 0 ; ToDo -= LMax){
        bzero(tStr, sizeof(tStr));                  /* initilize tStr[] */

        LMax = (ToDo > noOfItem) ? noOfItem : ToDo; /* max bytes this line */
        tlen = sprintf(tStr, "%04X| ", Bi);
        Ai = 0;
        for(Li = 0; Li < LMax; Li++){           /* each byte this line */
            B = *buf++;                         /* next byte to show */
            t1len = sprintf(tStr + tlen, "%02X ", B);
            tlen += t1len;
            if(!isprint(B))     B = '.';        /* printable ascii? */
            Ascii[Ai++] = B;                    /* into ascii portiob */
        }                                       /* for Li */
        for(Li = LMax ; Li < noOfItem ; Li++){  /* pad short ln if necessary */
            t1len = sprintf(tStr + tlen, "   ");
            tlen += t1len;
        }
        Ascii[Ai] = 0;                          /* terminate the ascii */
        sprintf(tStr + tlen, "%s", Ascii);
        SH_printf( "%s\n", tStr);

        Bi += LMax;
    }

    /* # length = 70 */
    SH_printf("##########################################################################\n");
}

void	SH_AVP::ShowHex()
{
	SH_showhex((char*)m_pBuffer, m_nAVPLength, "SH_AVP");
}

