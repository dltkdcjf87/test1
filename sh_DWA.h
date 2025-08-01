#include <stdio.h>

#include "sh_message.h"

class	SH_DWA : public SH_MESSAGE
{
private:

public:
	SH_DWA();
	~SH_DWA();

	void Init();

	void SetOriginHost(char* strValue);
	void SetOriginRealm(char* strValue);
	void SetResultCode(int nValue);
};
