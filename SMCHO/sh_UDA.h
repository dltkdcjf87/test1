#include <stdio.h>

#include "sh_message.h"

class	SH_UDA : public SH_MESSAGE
{
private:

public:
	SH_UDA();
	~SH_UDA();

	int GetSessionId(char* strValue);
	int GetOriginHost(char* strValue);
	int GetUserId(char* strValue);
	int GetUserData(char* strValue);
	int GetDataReference(int* nValue);
	int GetResultCode(int* nValue);
	int GetExperimentalResult(int* nValue);
};
