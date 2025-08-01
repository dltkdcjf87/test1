#ifndef __SH_AVP_HEADER__
#define __SH_AVP_HEADER__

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

using namespace std;

#define MAX_AVP_SIZE	1024

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#define AVP_V_FLAG	0x80
#define AVP_M_FLAG	0x40
#define AVP_P_FLAG	0x20

class SH_AVP
{
private:
	unsigned int 	m_nCode;
	unsigned char 	m_cFlags;
	unsigned int 	m_nLength;
	unsigned int 	m_nVendorId;
	unsigned int 	m_nIndex;
	unsigned int 	m_nAVPLength;
	unsigned int 	m_nDiff;

	unsigned char	m_pBuffer[MAX_AVP_SIZE];

	int	SH_printf(char* fmt, ...);
	void	SH_showhex(char *buf, int cnt, char *info);
public:
	SH_AVP();
	~SH_AVP();

	void	Init(unsigned int nCode, unsigned char cFlags, unsigned int nVendorId = 0);
	int	AddData(SH_AVP* pData);
	int	AddString(unsigned char* pData, unsigned int nLength);
	int	AddBinary(unsigned char* pData, unsigned int nLength);
	int	AddInt(int nData);
	int	AddInt64(int nData1, int nData2);
	int	AddUInt(unsigned int nData);
	int	AddUInt64(unsigned int nData1, unsigned int nData2);
	int	AddFloat(float nData);
	int	AddFloat64(float nData1, float nData2);
	int	CopyFromPacket(unsigned char* pData, unsigned int nLength);
	int	GetDataToSend(unsigned char* pData, unsigned int* pLength);
	void	Encode();
	void	Decode();
	void	Display();

	unsigned int GetCode();
	unsigned char GetFlag();
	unsigned int GetLength();
	unsigned int GetAVPLength();
	unsigned int GetVendorId();
	unsigned char* GetBuffer();

	void	ShowHex();
};

#endif
