#include <stdio.h>

#include "sh_message.h"

class	SH_UDR : public SH_MESSAGE
{
private:

public:
	SH_UDR();
	~SH_UDR();

	void Init();

	void SetSessionId(char* strValue);
	void SetOriginHost(char* strValue);
	void SetOriginRealm(char* strValue);
	void SetDestHost(char* strValue);
	void SetDestRealm(char* strValue);
	void SetUserId(char* strValue);
//	void SetUserData(char* strValue);
	void SetDataReference(int nValue);
};
