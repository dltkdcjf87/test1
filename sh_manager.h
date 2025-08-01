#ifndef __SH_MANAGER_HEADER__
#define __SH_MANAGER_HEADER__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>

#include "sh_message.h"
#include "libnet.h"

extern "C"
{
extern void logprintf(char nDebugLevel, char *fmt, ...);
}

using namespace std;

class SH_MANAGER
{
	 friend void*    SH_Thread(void* arg);
private:
	bool		m_bUseTCP;
	char	m_strServerIP[32];
	unsigned int	m_nPort;
	int		m_sockfd;

	pthread_t	m_pthread;
	int		thread();

#ifdef	_TEST_ONLY
#endif

public:
	SH_MANAGER();
	~SH_MANAGER();

	void	Init(char* strServerAddress, int nPort, bool bUseTCP);
	int	SendMessage(SH_MESSAGE* pData, char* pRecvData);
	int	Connect();
	void	Disconnect();

#ifdef	_TEST_ONLY
#endif
};

#endif
