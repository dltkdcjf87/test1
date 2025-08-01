#include "sh_message.h"

SH_MESSAGE::SH_MESSAGE()
{
	m_nLength = 0;
}

SH_MESSAGE::~SH_MESSAGE()
{
}

void	SH_MESSAGE::Init(unsigned int nCode, unsigned char cFlags, unsigned int nAppId)
{
	m_nLength = 20;
	m_cVersion = 1;
	m_nCode = nCode;
	m_cFlags = cFlags;
	m_nAppId = nAppId;
	GenerateHopId();
	GenerateEndId();
}

void	SH_MESSAGE::GenerateHopId()
{
	struct timeval aTime;

	gettimeofday( &aTime, NULL );
	srand(aTime.tv_usec);
	m_nHopId = (unsigned int)aTime.tv_usec;
}

void	SH_MESSAGE::GenerateEndId()
{
	unsigned int nTime, rValue;
        long clock;
        time(&clock);

	rValue = rand();
	nTime = (clock & 0x0FFF) << 20;
	m_nEndId = (rValue & 0x000FFFFF) | nTime;
}

int	SH_MESSAGE::AddAVP(SH_AVP *pData)
{
        unsigned char pTemp[MAX_AVP_SIZE];
	unsigned int nDiff, nLoop, nLength = sizeof(pTemp);
	pData->GetDataToSend(pTemp, &nLength);
	memcpy(m_pBuffer+m_nLength, pTemp, nLength);
	m_nLength += nLength;
}

int	SH_MESSAGE::CopyFromPacket(unsigned char* pData, unsigned int nLength)
{
	int nTemp;
	m_nLength = nLength;
	memcpy(m_pBuffer, pData, nLength);
	m_nIndex = 20;

	memcpy(&m_cVersion, m_pBuffer, 1);
	memcpy(&nTemp, m_pBuffer+4, 4);
	m_nCode = ntohl(nTemp);
	memcpy(&m_cFlags, m_pBuffer+4, 1);
	memcpy(&nTemp, m_pBuffer+8, 4);
	m_nAppId = ntohl(nTemp);
	memcpy(&nTemp, m_pBuffer+12, 4);
	m_nHopId = ntohl(nTemp);
	memcpy(&nTemp, m_pBuffer+16, 4);
	m_nEndId = ntohl(nTemp);

}

int	SH_MESSAGE::GetDataToSend(unsigned char* pData, unsigned int* pLength)
{
	if ((m_nLength ==0) || (*pLength < m_nLength))
		return -1;
	unsigned int nTemp = htonl(m_nLength);
	memcpy(m_pBuffer, &nTemp, 4);
	memcpy(m_pBuffer, &m_cVersion, 1);
	nTemp = htonl(m_nCode);
	memcpy(m_pBuffer+4, &nTemp, 4);
	memcpy(m_pBuffer+4, &m_cFlags, 1);
	nTemp = htonl(m_nAppId);
	memcpy(m_pBuffer+8, &nTemp, 4);
	nTemp = htonl(m_nHopId);
	memcpy(m_pBuffer+12, &nTemp, 4);
	nTemp = htonl(m_nEndId);
	memcpy(m_pBuffer+16, &nTemp, 4);
	memcpy(pData, m_pBuffer, m_nLength);
	*pLength = m_nLength;
	return 0;
}

SH_AVP*	SH_MESSAGE::GetNextAVP()
{
	unsigned int nTemp, nCode, nLength, nVendorId = 0;
	unsigned char nFlag;
	unsigned char pBuffer[1024];
	if (m_nLength-12 < m_nIndex)
		return NULL;
	memcpy(&nTemp, m_pBuffer+m_nIndex, 4);
	nCode = ntohl(nTemp);
	m_nIndex = m_nIndex + 4;
	memcpy(&nTemp, m_pBuffer+m_nIndex, 4);
	memcpy(&nFlag, m_pBuffer+m_nIndex, 1);
	nLength = ntohl(nTemp) & 0x00FFFFFF;
	m_nIndex = m_nIndex + 4;
	nLength = nLength - 8;
	if ( (nFlag & AVP_V_FLAG) == AVP_V_FLAG )
	{
		memcpy(&nTemp, m_pBuffer+m_nIndex, 4);
		nVendorId = ntohl(nTemp);
		m_nIndex = m_nIndex + 4;
		nLength = nLength - 4;
	}
	memcpy(pBuffer, m_pBuffer+m_nIndex, nLength);
	m_nIndex = m_nIndex + nLength;
	if (nLength%4>0) m_nIndex = m_nIndex+4-(nLength%4);

	m_avpItem.Init(nCode, nFlag, nVendorId);
	m_avpItem.AddString(pBuffer, nLength);
	m_avpItem.Encode();
	return &m_avpItem;
}

SH_AVP* SH_MESSAGE::FindAVP(int nCode)
{
	SH_AVP* pAVP = &m_avpItem;

	m_nIndex = 20;
	while(m_nIndex==20||pAVP!=NULL)
	{
		pAVP = GetNextAVP();
		if(pAVP&&(pAVP->GetCode()==nCode))
		{
			return pAVP;
		}
	}
	return NULL;
}

int	SH_MESSAGE::SH_printf(char *fmt, ...)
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

void	SH_MESSAGE::SH_showhex(char *buf, int cnt, char *info)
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

void	SH_MESSAGE::ShowHex()
{
	SH_showhex((char*)m_pBuffer, m_nLength, "SH_MESSAGE");
}

