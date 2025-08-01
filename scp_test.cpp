#include <stdio.h>
#include "libnet.h"

int main()
{
	char *strFormat = "POST %s HTTP/1.0\r\n\
Content-Type: text/xml; charset=utf-8\r\n\
Accept: application/soap+xml, application/dime, multipart/related, text/*\r\n\
User-Agent: Axis/1.2\r\n\
Host: %s:%d\r\n\
Cache-Control: no-cache\r\n\
Pragma: no-cache\r\n\
SOAPAction: \"RingIDReq\"\r\n\
Content-Length: %d\r\n\r\n%s";

	char *strBody = "<?xml version=\"1.0\" encoding=\"UTF-8\"?><soapenv:Envelope xmlns:soapenv=\"http://schemas.xmlsoap.org/soap/envelope/\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"><soapenv:Body><ns1:RingIDRequest soapenv:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\" xmlns:ns1=\"http://ringoweb.voip.kt.com\"><HostID xsi:type=\"xsd:string\">%s</HostID><SvcID xsi:type=\"xsd:string\">%s</SvcID><subnb xsi:type=\"xsd:string\">%s</subnb><RingType xsi:type=\"xsd:string\">%s</RingType></ns1:RingIDRequest></soapenv:Body></soapenv:Envelope>";

	char strBuffer[2048], strPage[1024];
	int nSize1, nSize2;

	nSize1 = sprintf(strPage, strBody, "as.kt.co.kr", "MRB", "0101234", "GRB");
	nSize2 = sprintf(strBuffer, strFormat, "/axis/services/RingIDPort", "147.6.26.175", 8103, nSize1, strPage);

	printf("%s\n", strBuffer);
	
return 0;
}
