#include <stdio.h>

#include "sh_message.h"

class	SH_PUR : public SH_MESSAGE
{
private:

public:
	SH_PUR();
	~SH_PUR();

	void Init();

	void SetSessionId(char* strValue);
	void SetOriginHost(char* strValue);
	void SetOriginRealm(char* strValue);
	void SetDestHost(char* strValue);
	void SetDestRealm(char* strValue);
	void SetUserId(char* strValue);
	void SetDataReference(int nValue);
	void SetUserData(char* strValue);
	void SetServerName(char* strValue);
	void SetDSAITag(char* strValue);
};
