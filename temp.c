#include <string.h>
#include <stdio.h>


#define PARAM_ETX 0x02

int getSRMParam( char *sSrc, char *sParamName, char *sData );
int main(int argc, char *argv[])
{
  char temp[128]="";

  getSRMParam("test=\1 123\2 test2=\1fff\2", "test", temp);

  printf("%s\n", temp);
  return 0;
}


int getSRMParam( char *sSrc, char *sParamName, char *sData )
{
  char *pPos, *pEPos;
  char sTmp[64];
  int  nNameLen, nDataLen;

  nDataLen = 0;
  nNameLen = sprintf( sTmp, "%s=", sParamName );

  pPos = strstr(sSrc, sTmp);
  sData[0] = 0x00;

  if( pPos )
  {
    pPos++;
    pEPos = strchr(pPos, PARAM_ETX);
    nDataLen = (pEPos-pPos)-nNameLen;
    memcpy(sData, pPos+nNameLen, nDataLen);
    sData[ nDataLen ] = 0x00;
  }

  return nDataLen;
}
