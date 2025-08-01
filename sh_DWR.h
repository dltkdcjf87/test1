#include <stdio.h>

#include "sh_message.h"

class	SH_DWR : public SH_MESSAGE
{
private:

public:
	SH_DWR();
	~SH_DWR();

	int GetOriginHost(char* strValue);
	int GetOriginRealm(char* strValue);
};
