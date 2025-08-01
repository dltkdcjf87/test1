#include<stdio.h>
#include<string.h>

int test(char** buffer);
int main()
{
	int ln_s_cnt;
	int i=1;
	int ln_total_menu_cnt = 17;
	int ln_text_len = 0;
	char lz_sms_text[128];
	char lz_sms_temp[128];
	int ret=-1;
	char buf[10];
	char *tbuf;
	memset(buf,0x00,sizeof(buf));

	sprintf(buf,"%d",ret);

	printf("ret = %s\n",buf);

	test(&tbuf);

	printf("test: %s\n",tbuf);
/*	
	memset(lz_sms_text,0x00,sizeof(lz_sms_text));
	memset(lz_sms_temp,0x00,sizeof(lz_sms_temp));

    ln_text_len = sprintf(lz_sms_text,"[1580 전화투표]\n총 투표수 %d표\n",100000000);

	while(1){
		
		memcpy(lz_sms_temp,lz_sms_text,strlen(lz_sms_text));

		ln_text_len += sprintf(lz_sms_text+ln_text_len,"%d번 %d표\n",i,2000000);

		if(ln_text_len > 80){
			memcpy(lz_sms_text,lz_sms_temp,sizeof(lz_sms_temp));
			i--;
			ln_text_len = 0;
			printf("send msg\n%s\n",lz_sms_text);
			memset(lz_sms_text,0x00,sizeof(lz_sms_text));
    		memset(lz_sms_temp,0x00,sizeof(lz_sms_temp));
		}
		
		if(i==ln_total_menu_cnt) break;
		
		i++;
		
	}
*/
//	printf("send msg\n%s\n",lz_sms_text);
}

int test(char** buffer)
{
	(*buffer) = malloc(6);
	strcpy((*buffer),"12345");
	return 0;
}
