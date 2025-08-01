// Radius.cpp: implementation of the Radius class.
//
//////////////////////////////////////////////////////////////////////

//#include "Environment.h"
#include "Radius.h"
#include "md5.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

//
//   Sync모드로 동작하는 경우 하나의 명령요청후 응답받고 다음 명령을 요청한다.
// 또한 수신받은 버퍼는 직접 제거해야한다.
//   ASync 모드로 동작하는 경우 Callback 함수로 결과를 받으며, 수신버퍼는 자동으로 제거된다.

unsigned char Radius::m_syncMode = 0;
unsigned char Radius::m_status[256];	// 해당 항목의 id에 대한 대기 시간 sec를 기록한다.
unsigned char Radius::m_use[256];	// 해당 항목의 id에 대한 사용유무를 기록한다.

int Radius::m_commHandle = 0;
unsigned char Radius::m_id = 0;
char Radius::m_secret[256];
int Radius::m_nRadiusRxPort = 1813;
char Radius::m_szRadiusTxIP[64] = {0,};
char Radius::m_szRadiusTxIP1[64] = {0,};
char Radius::m_szRadiusTxIP2[64] = {0,};
int Radius::m_nRadiusTxPort = 1813;
bool Radius::m_bRcvSuccess = true;
Radius::responseCallBack Radius::m_respCallBack = 0x00;

Radius::Radius()
{
	srand(time(0));
}

Radius::~Radius()
{

}
void Radius::trim(char* buff, int len /*= 0*/)
{
	char *p;
	
	if(len == 0) {
		len = strlen(buff);
	}

	if(len == 0) return;
	len--;

	p = buff + len;

	while(*p == ' ' && p != buff) *p-- = 0x00;
}

void Radius::initialize(int nPort, bool syncMode = false)
{
	memset(m_status, 0x00, sizeof(m_status));
	memset(m_use, 0x00, sizeof(m_status));

	m_syncMode = syncMode;

#if defined(WIN32)
	HANDLE handle;
	DWORD id;

	handle = CreateThread(0x00, 0, Radius::checkTimeout, (void*)0x00, 0x00, &id);
#else
	pthread_t handle;

	int _id_ = pthread_create(&handle, 0, Radius::checkTimeout, (void*)0x00); 
#endif

	if(!m_syncMode) {
#if defined(WIN32)
		HANDLE handle;
		DWORD id;

		handle = CreateThread(0x00, 0, Radius::responseRcvThread, (void*)0x00, 0x00, &id);
#else
		pthread_t handle;

		int _id_ = pthread_create(&handle, 0, Radius::responseRcvThread, (void*)0x00); 
		if (_id_) handle = 0;
#endif
	}

	commInit(nPort);
}


//## 빈 Radius ID 하나를 할당한다.
unsigned char Radius::allocId(void) 
{ 
	unsigned char *value;
	int i;

	for(i = 0, value = m_use; i < 255; i++, value++) 
	{
		if(*value == stateUnuse) {
			*value = stateUse;
			return i;
		}
	}

	return 0xff;
}

//## 지정된 Radius ID 에 대해 해제한다.
void Radius::freeId(unsigned char id) 
{
	if(id == 0xff) return;
	
	if(m_status[id] > 0) {
		if(m_respCallBack) m_respCallBack(id, 0x00, rcvTTimeout);
	}

	m_use[id] = stateUnuse;
	m_status[id] = 0;

	return;
}

//## 응답 대기시간이 초과된 것에 대하여 Timeout 처리한다.
//unsigned long WINAPI Radius::checkTimeout(void* pParam)
void* WINAPI Radius::checkTimeout(void* pParam)
{
	unsigned char *value;
	int i;

	while(true)
	{
		for(i = 0, value = m_status; i < 255; i++, value++) 
		{
			if(*value > 0) {
				(*value)--;
				// timeout check
				if(*value == 0) timeoutRadius(i);
			}
		}

#if defined(WIN32)
		Sleep(1000);
#else
		usleep(1000 * 1000);
#endif
	}

	return NULL;
}


// Timeout용 임시 응답 Packet을 생성한다.
int Radius::timeoutRadius(unsigned char id)
{
	if(!m_syncMode) {
		if(m_respCallBack) m_respCallBack(id, 0x00, rcvTTimeout);
		freeId(id);
		return 0;
	} else {
		char buff[1];

		sendData(id, (Radius::RADIUS*)buff, 1, "127.0.0.1", m_nRadiusRxPort, -1);
		freeId(id);
	}

	return 0;
}


// Async 모드인경우 백그라운드 수신 쓰래드에서 응답수신을 받는다
//unsigned long WINAPI Radius::responseRcvThread(void* pParam)
void* WINAPI Radius::responseRcvThread(void* pParam)
{
	RADIUS* rad;
	bool bRcv;
	unsigned char id;

	if(m_syncMode) return 0;

	while(true)
	{
		rad = 0x00;
		bRcv = Radius::recvData(rad);
		if(bRcv) {
			id = (*rad).id;
			if(id >= 0 && id <= 0xfe) {
				m_status[id] = 0;
				if(m_respCallBack) m_respCallBack(id, rad, rcvTOk);
				if(rad) free(rad);
			}
		} else {
#if defined(WIN32)
			Sleep(300);
#else
			usleep(300 * 1000);
#endif
		}
	}

	return 0;
}

//$$
//$$
//$$
//$$

// 할당받은 Radius ID를 반환한다.
unsigned char Radius::initRadiusPacket(RADIUS * rad, char type)
{
	unsigned char id = Radius::allocId();

	if(id == 0xff) return id;

	rad->code = type;
	rad->id = id;
	rad->len = 20;

	for(int i=0;i<16;i++) rad->auth[i]=rand()%256;

	return id;
}

void Radius::finishRadiusPacket(RADIUS * rad)
{
	int len, radlen;
	unsigned char	hashed[16], * cipher;
	MD5_CTX		context;

//	return;

	len=strlen(m_secret);

	radlen=rad->len;
	rad->len=htons((short)radlen);

	cipher=(unsigned char*) calloc(radlen+len, 1);
	memcpy(cipher, rad, radlen);
	memcpy(cipher+radlen, m_secret, len);

	MD5Init(&context);
	MD5Update(&context, cipher, radlen+len);
	MD5Final(hashed, &context);

	for(int i=0;i<16;i++) rad->auth[i]=hashed[i];
	free(cipher);

	return;
}

void Radius::addAttribute(RADIUS * rad, int type, int len, unsigned char * value)
{
	ATTRIBUTE* pAttrib;

	pAttrib = (ATTRIBUTE*) &(rad->attri[rad->len-20]);

	(*pAttrib).type = type;
	(*pAttrib).len = len+2;
	memcpy((*pAttrib).value, value, len);

//	memcpy(&(rad->attri[rad->len+2-20]), value, len);

	rad->len += (len + 2);

//	LOGGER(TRACE_LEVEL1, "Radius : type(%d) len(%d) -> total(%d).", type, len, rad->len);
//	LOGGER_HEX(value, len);
	
	return;
}


void Radius::addVendorAttribute(RADIUS * rad, int type, int len, unsigned char * value)
{
	VENDER_ATTRIBUTE* pAttrib;

	pAttrib = (VENDER_ATTRIBUTE*) &(rad->attri[rad->len-20]);

	(*pAttrib).type = 26;
	(*pAttrib).len = len+2+4+2;
	(*pAttrib).vender_id = htonl(0);
	(*pAttrib).attrib.type = type;
	(*pAttrib).attrib.len = len + 2;

	memcpy((*pAttrib).attrib.value, value, len);

//	memcpy(&(rad->attri[rad->len+2+4+2-20]), value, len);

	rad->len += (len + 2 + 4 + 2);
	
	return;
}

bool Radius::getAttribute(RADIUS * rad, int type, int &len, unsigned char * value)
{
	ATTRIBUTE* pAttrib;
	VENDER_ATTRIBUTE* pVenderAttrib;
	unsigned char* pPos;	
	int radlen, nOrigSize, nSize = 20;

	radlen=rad->len;
	
	nOrigSize = ntohs((short)radlen);
	
	pPos = rad->attri;

	while(nOrigSize > nSize) 
	{
		pAttrib = (ATTRIBUTE*) pPos;

		nSize += (*pAttrib).len; // VENDER-ATTRIB와 ATTRIB는 type, len 필드 위치가 동일하다.
		pPos += (*pAttrib).len;

		if((*pAttrib).type == 26) {
			pVenderAttrib = (VENDER_ATTRIBUTE*) pPos;

			pAttrib = &(*pVenderAttrib).attrib;

			// VENDER_ATTRIB 같은가?
			if((*pAttrib).type == type) {
				len = (*pAttrib).len - 2;
				memcpy(value, (*pAttrib).value, len);
				return true;
			}

			// ATTRIB 같은가?
		} else if((*pAttrib).type == type) {
			len = (*pAttrib).len - 2;
			memcpy(value, (*pAttrib).value, len);
			return true;
		}
	}

	return false;
}



//$$
//$$
//$$
//$$


bool Radius::commInit(int nPort)
{
    struct sockaddr_in  bindaddr;
    int		i;
    int		buf=0x10000;
//  int		len=sizeof(buf);

    memset((char *)&bindaddr, 0, sizeof(bindaddr));
    bindaddr.sin_family=AF_INET;
    bindaddr.sin_addr.s_addr=htonl(INADDR_ANY);
    bindaddr.sin_port=htons((short)nPort);

    m_commHandle=socket(AF_INET, SOCK_DGRAM, 0);
    i=bind(m_commHandle, (struct sockaddr *)&bindaddr, sizeof(bindaddr));
    if(i<0)
        printf("ERROR : UDPRxInit bind=%d, port=%d\n", i, nPort);

    setsockopt(m_commHandle, SOL_SOCKET, SO_RCVBUF, (char *)&buf,  sizeof(buf));
//  getsockopt(sock, SOL_SOCKET, SO_RCVBUF, (char *)&buf,  &len);

    return  true;
}

// nTimeout은 60 초 이하만 허용한다.
bool Radius::sendData(unsigned char id, RADIUS * rad, int nLen, const char* ip, unsigned short port /* 1813 */, int nTimeout = 0)
{
	struct sockaddr_in	destaccount;
	int len;

	if(id == 0xff) return false;
	if(nTimeout < -1 || nTimeout > 60) return false;

	len = nLen;

	memset(&destaccount, 0, sizeof(destaccount));
	destaccount.sin_family=AF_INET;
	destaccount.sin_addr.s_addr=inet_addr(ip);
	destaccount.sin_port=htons((unsigned short)(port));

	// timeout 용 임시 packet처리시 -1이 올수 있음.
	if(nTimeout >= 0) m_status[id] = nTimeout;

	int nSendLen = sendto(m_commHandle, (char *)rad, len, 0, (struct sockaddr *)&destaccount, sizeof(destaccount));

//	LOGGER(TRACE_LEVEL2, "Radius : radius send OK.");

	return true;
}

bool Radius::recvData(RADIUS*& rad)
{
	struct sockaddr_in	from;
	char buf[1024];
	int len;
	int flen;

	rad = 0x00;

	flen=sizeof(struct sockaddr_in);
	len=recvfrom(m_commHandle, buf, sizeof(buf), 0, (struct sockaddr *)&from, (socklen_t*)&flen);

//	LOGGER(TRACE_LEVEL2, "Radius : respose receive OK.");

	if(len <= 0) return false;
	if(len == 1) return false; // timeout

	rad = (RADIUS*) malloc(len);
	memcpy(rad, buf, len);

	return true;
}

// Sync 모드에서 수신하는 함수
bool Radius::receiveResp(Radius::RADIUS*& pRad)
{
	if(!m_syncMode) return false;

	pRad = 0x00;
	return recvData(pRad);
}
