#include <stdio.h>

#include "sh_message.h"

class	SH_CER : public SH_MESSAGE
{
private:

public:
	SH_CER();
	~SH_CER();

	void Init();

	void SetOriginHost(char* strValue);
	void SetOriginRealm(char* strValue);
	void SetHostIPAddress(char* strValue);
	void SetVendorId(int nValue);
	void SetProductName(char* strValue);
};
