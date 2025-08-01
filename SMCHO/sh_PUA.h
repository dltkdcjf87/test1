#include <stdio.h>

#include "sh_message.h"

class	SH_PUA : public SH_MESSAGE
{
private:

public:
	SH_PUA();
	~SH_PUA();

	int GetSessionId(char* strValue);
	int GetOriginHost(char* strValue);
	int GetUserId(char* strValue);
	int GetResultCode(int* nValue);
	int GetExperimentalResult(int* nValue);
};
