// Radius.h: interface for the Radius class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_RADIUS_H__76F005FB_C4E1_4F46_8649_870184FE8015__INCLUDED_)
#define AFX_RADIUS_H__76F005FB_C4E1_4F46_8649_870184FE8015__INCLUDED_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <netdb.h>
#include <errno.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#ifndef	WIN32
	#define WINAPI
#endif

class Radius  
{
public:
	typedef enum {
		rcvTTimeout = 0,
		rcvTOk = 1,
	} RcvType;

	typedef enum {
		stateUnuse = 0,
		stateUse = 1,
	} StateType;

public:
#pragma pack(push, 1)
	typedef struct {
		unsigned char	code;
		unsigned char	id;
		unsigned short	len;
		unsigned char	auth[16];
		unsigned char	attri[1004];
	} RADIUS;
	
	typedef struct {
		unsigned char type;
		unsigned char len;
		unsigned char value[];
	} ATTRIBUTE;


	typedef struct {
		unsigned char type;
		unsigned char len;
		unsigned int  vender_id;
		ATTRIBUTE	attrib;
	} VENDER_ATTRIBUTE;
#pragma pack(pop)

	static char m_secret[256];

	static int m_nRadiusRxPort;
	static int m_nRadiusTxPort;
	static char m_szRadiusTxIP[64];
	static char m_szRadiusTxIP1[64];
	static char m_szRadiusTxIP2[64];
	static bool m_bRcvSuccess;

	typedef int (*responseCallBack)(unsigned char id, RADIUS * rad, RcvType result);

private:

	static unsigned char m_id;
	static unsigned char m_status[256];	// 해당 항목의 id에 대한 대기 시간 sec를 기록한다.
	static unsigned char m_use[256];	// 해당 항목의 id에 대한 사용유무를 기록한다.

	static unsigned char m_syncMode;	

	static responseCallBack m_respCallBack;

public:
	Radius();
	virtual ~Radius();

	static unsigned char initRadiusPacket(RADIUS * rad, char type);
	static void finishRadiusPacket(RADIUS * rad);
	static void addAttribute(RADIUS * rad, int type, int len, unsigned char * value);
	static void addVendorAttribute(RADIUS * rad, int type, int len, unsigned char * value);
	static bool getAttribute(RADIUS * rad, int type, int &len, unsigned char * value);

//	static int callBackTimeout(TIMER_HANDLER id, bool bRepeat, long starttime, long lParam, const char* szParam);

private:
	static int m_commHandle;

	static unsigned char allocId(void);
	static void freeId(unsigned char id);
	static bool commInit(int nPort);

	static void* checkTimeout(void* pParam);
	static void* responseRcvThread(void* pParam);
	static int timeoutRadius(unsigned char id);

public:
	static void initialize(int nPort, bool syncMode /*= false*/);
	static void registCallBack(responseCallBack callBackFunc) { m_respCallBack = callBackFunc; }
	static void trim(char* buff, int len = 0);

	static bool sendData(unsigned char id, RADIUS * rad, int nLen, const char* ip, unsigned short port /* 1813 */, int nTimeout);
	static bool recvData(RADIUS*& rad);
	static bool receiveResp(Radius::RADIUS*& pRad);
};

#endif // !defined(AFX_RADIUS_H__76F005FB_C4E1_4F46_8649_870184FE8015__INCLUDED_)
