// RadiusUtil.cpp : Defines the entry point for the console application.
//

#include <stdio.h>

#include "Radius.h"

int initRadius(void);
int radiusCallBack(unsigned char id, Radius::RADIUS * rad, Radius::RcvType result);
int userAuthRadius(const char *username, const char *passwd, const char *ip, short int port, const char *caller, const char *callee );
int accountRadius(const char *caller, int serviceType, const char *session_id, const char *state, const char *sclass, const char *callStartTime, const char *callEndTime );

#define ASYNC_MODE 1

int main(int argc, char* argv[])
{
#if defined(WIN32)
    WSADATA wsaData;

    if (WSAStartup(0x202,&wsaData) == SOCKET_ERROR) {
        return 0;
    }
#endif

	initRadius();

#if defined(SYNC_MODE)
	char caller[] = "0221141011";
	char callee[] = "0221141012";
	unsigned char buff[128] = {0,};
	int nLen;
	userAuthRadius("0709001011", "1234", "123.123.111.1", 2011, caller, callee);
	Radius::RADIUS *pRad;
	if(Radius::receiveResp(pRad)) {
		printf("Sync Mode : OK\n");
		if((*pRad).code == 2) {	// 통화인증결과성공 Access-Accept(2)
			Radius::getAttribute(pRad, 27, nLen, buff); // Session-Timeout(27), 선불:양수,후불:-1
		} else if((*pRad).code == 3) { // 통화인증결과실패 Access-Reject(3)
			
		} else if((*pRad).code == 5) { // 통화과금결과 Account-Response(5)
			Radius::getAttribute(pRad, 2, nLen, buff);
		}
		free(pRad);
	} else {
		printf("Sync Mode : Fail\n");
	}
#else
	char caller[] = "0221141011";
	char callee[] = "0221141012";
	userAuthRadius("0709001011", "1234", "123.123.111.1", 2011, caller, callee);
#endif
	getchar();
	return 0;
}

int initRadius(void)
{
    Radius::m_nRadiusRxPort = GetPrivateProfileInt("CSIM", "RADIUS_RX_PORT", 1813, "./temp.cfg");
    Radius::m_nRadiusTxPort = GetPrivateProfileInt("CSIM", "RADIUS_TX_PORT", 1813, "./temp.cfg");
    GetPrivateProfileString("CSIM", "RADIUS_IP", "", Radius::m_szRadiusTxIP, sizeof(Radius::m_szRadiusTxIP), "./temp.cfg");
    GetPrivateProfileString("CSIM", "RADIUS_IP", "", Radius::m_szRadiusTxIP1, sizeof(Radius::m_szRadiusTxIP1), "./temp.cfg");
    GetPrivateProfileString("CSIM", "RADIUS_IP2", "", Radius::m_szRadiusTxIP2, sizeof(Radius::m_szRadiusTxIP2), "./temp.cfg");

    GetPrivateProfileString("CSIM", "RADIUS_SHARED_SECURITY", "", Radius::m_secret, sizeof(Radius::m_secret), "./temp.cfg");

#if defined(SYNC_MODE)
	Radius::initialize(Radius::m_nRadiusRxPort, true);
#else
	Radius::initialize(Radius::m_nRadiusRxPort, false);
	Radius::registCallBack(radiusCallBack);
#endif
	return 0;
}

// 1.	통화인증요청 (선불번호, 선불카드)
int userAuthRadius(const char *username, const char *passwd, const char *ip, short int port, const char *caller, const char *callee )
{
	unsigned char id;
	Radius::RADIUS rad;
	int nLen;

	id = Radius::initRadiusPacket(&rad, 1);

	// User-Name(1)
    nLen = strlen(username); if(nLen > 20) nLen = 20;
 	Radius::addAttribute(&rad, 1, nLen, (unsigned char*)username);

	// User-Password(2)
    nLen = strlen(passwd); if(nLen > 18) nLen = 18;
 	Radius::addAttribute(&rad, 2, nLen, (unsigned char*)passwd);

	// NAS-IP-Address(4)
    unsigned long lServerIP = inet_addr(ip);
    Radius::addAttribute(&rad, 4, sizeof(lServerIP), (unsigned char*)&lServerIP); // 과금서버 IP

	// NAS-Port(5)
    unsigned int nServerPort = htonl((short)port);
    Radius::addAttribute(&rad, 5, sizeof(nServerPort), (unsigned char*)&nServerPort); // 과금서버 Port

	// Called-Station-Id(30)
    Radius::trim((char*)callee);
    nLen = strlen(callee); if(nLen > 20) nLen = 20;
    Radius::addAttribute(&rad, 30, nLen, (unsigned char*)callee); // 착신번호

	// Calling-Station-Id(31)
	Radius::trim((char*)caller);
    nLen = strlen(caller); if(nLen > 20) nLen = 20;
    Radius::addAttribute(&rad, 31, strlen(caller), (unsigned char*)caller); // 발신번호

    int nLength = rad.len;
 	Radius::finishRadiusPacket(&rad);

    Radius::sendData(id, &rad, nLength, Radius::m_szRadiusTxIP, Radius::m_nRadiusTxPort, 3);

	printf("request : %d\n", id);

	return 0;
}

// 3.	통화과금 (선불번호, 선불카드)
int accountRadius(const char *caller, int serviceType, const char *session_id, const char *state, const char *sclass, const char *callStartTime, const char *callEndTime )
{
	unsigned char id;
	Radius::RADIUS rad;
	int nLen;

	id = Radius::initRadiusPacket(&rad, 4);

	// Calling-Station-Id(31)
	Radius::trim((char*)caller);
    nLen = strlen(caller); if(nLen > 20) nLen = 20;
    Radius::addAttribute(&rad, 31, strlen(caller), (unsigned char*)caller); // 발신번호

	// Service-Type(6)
    unsigned int nServiceType = htonl((short)serviceType);
    Radius::addAttribute(&rad, 6, sizeof(nServiceType), (unsigned char*)&nServiceType); // 과금서버 Port

	// Acct-Session-Id (44) : 070-, 선불카드번호
	Radius::trim((char*)session_id);
    nLen = strlen(session_id); if(nLen > 20) nLen = 20;
    Radius::addAttribute(&rad, 44, strlen(session_id), (unsigned char*)session_id); // session ID

	// State(24) : 82
    nLen = strlen(state); if(nLen > 20) nLen = 20;
 	Radius::addAttribute(&rad, 24, nLen, (unsigned char*)state);

	// Class(25) : 착신번호
    nLen = strlen(sclass); if(nLen > 20) nLen = 20;
 	Radius::addAttribute(&rad, 24, nLen, (unsigned char*)sclass);

	// unassigned(17) : 통화시작시각
	nLen = strlen(callStartTime); if(nLen > 14) nLen = 14;
    Radius::addAttribute(&rad, 17, nLen ,(unsigned char*)callStartTime); // 통화시작시간

	// unassigned(21) : 통화종료시각
	nLen = strlen(callEndTime); if(nLen > 14) nLen = 14;
    Radius::addAttribute(&rad, 21, nLen ,(unsigned char*)callEndTime); // 통화종료시간



    int nLength = rad.len;
 	Radius::finishRadiusPacket(&rad);

    Radius::sendData(id, &rad, nLength, Radius::m_szRadiusTxIP, Radius::m_nRadiusTxPort, 3);

	printf("account request : %d\n", id);

	return 0;
}

int radiusCallBack(unsigned char id, Radius::RADIUS * rad, Radius::RcvType result)
{
	if(result == Radius::rcvTTimeout) {
		printf("callback : id=%d timeout\n", id);
		return 0;
	}

	if(result == Radius::rcvTOk) {
		unsigned char buff[128] = {0,};
		int nLen;

		printf("callback : %d\n", id);

		if((*rad).code == 2) {	// 통화인증결과성공 Access-Accept(2)
			Radius::getAttribute(rad, 27, nLen, buff); // Session-Timeout(27), 선불:양수,후불:-1
		} else if((*rad).code == 3) { // 통화인증결과실패 Access-Reject(3)
			
		} else if((*rad).code == 5) { // 통화과금결과 Account-Response(5)
			Radius::getAttribute(rad, 2, nLen, buff);
		}
	}

	return 0;
}
