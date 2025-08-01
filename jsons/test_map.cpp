#include <iostream>
#include <map>

int main ()
{	char c[]="ASSR1";
	char a[]="ASSR110191738279999";
	char b[24];
	long long int val;
	memset(b,0x00,sizeof(b));

	sprintf(b,"%s",a+strlen(c));

	printf("a = %s\n",a);
	printf("b = %s\n",b);

	val = (long long int)atof(b);

	printf("val = %lld\n",val);

  return 0;
}
