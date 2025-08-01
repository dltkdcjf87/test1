/*****************************************************************
* [ DGM ] version [ V1.0.0 ]                                     * 
*                                                                *
* Copyright �� [2014] kt corp. All rights reserved.              *
*                                                                *
* This is a proprietary software of kt corp, and you             *
* may not use this file except in compliance with license        *
* agreement with kt corp. Any redistribution or use of           *
* this software, with or without modification shall be           *
* strictly prohibited without prior written approval of kt corp, *
* and the copyright notice above does not evidence any actual    *
* or intended publication of such software.                      *
*****************************************************************/

#include"sp_json.h"

//#define JSON_DEBUG

//CJsonUtil g_cjson;
static char g_chk_end_p[3][2];

CJsonUtil::CJsonUtil()
{
}
CJsonUtil::~CJsonUtil()
{
}
void CJsonUtil::setHeaderMsg(char *az_msg_buf,char *az_cmd,int az_type)
{   
   int ln_cmd_len;
   int i;
   char lz_cmd[17];

   MZERO(lz_cmd,sizeof(lz_cmd));
  
   if(az_type == 1){
   	ln_cmd_len = strlen(az_cmd);
         memcpy(lz_cmd,az_cmd,ln_cmd_len);
   }
   else{ 
        ln_cmd_len = sprintf(lz_cmd,"{%s}",az_cmd);
   }

   for(i = ln_cmd_len; i < CMD_SIZE;i++)
   {
        lz_cmd[i] = SPACE;

   }
//   lz_cmd[CMD_SIZE+1] = 0x00; // 20250716 kdh - del
   lz_cmd[CMD_SIZE] = 0x00; // 20250716 kdh - add

   strcat(az_msg_buf,lz_cmd);

//   printf("az_cmd_buf = [%s]\n",az_msg_buf);

   return;

}
void CJsonUtil::setBodySize(char *az_body_size,int an_body_size)
{
	sprintf(az_body_size,"%d",an_body_size);
}
void CJsonUtil::setBodyMsg(char *az_obj_buf,char *az_obj_name,int an_type)
{
	int ln_str_len;
        char lz_obj_name[CTN_MAX_LEN/2];
        char lz_str_v[STR_MAX_LEN];

        MZERO(lz_obj_name,sizeof(lz_obj_name));
        MZERO(lz_str_v,sizeof(lz_str_v));

        if(an_type==1){ //start
                ln_str_len = sprintf(lz_obj_name,"{\n");
		strncpy(az_obj_buf,lz_obj_name,ln_str_len);
        }
        else if(an_type==2){//insert
                ln_str_len = sprintf(lz_obj_name,"%s,\n",az_obj_name);
                strncat(az_obj_buf,lz_obj_name,ln_str_len);
        }
        else if(an_type==3){//end
                ln_str_len = strlen(az_obj_name);
                strncat(az_obj_buf,az_obj_name,ln_str_len);
                ln_str_len = strlen(az_obj_buf);
                az_obj_buf[ln_str_len] = RIGHT_BRACE;
        }

}
void CJsonUtil::setTotalMsg(char *az_msg_buf,char *az_body_msg)
{
	strcat(az_msg_buf,az_body_msg);
}

void CJsonUtil::setValueObjectJson(char *az_obj_buf,char *az_obj_name,int an_type)
{
        int ln_str_len;
	char lz_obj_name[CTN_MAX_LEN*2];
	char lz_str_v[STR_MAX_LEN];

        MZERO(lz_obj_name,sizeof(lz_obj_name));
        MZERO(lz_str_v,sizeof(lz_str_v));
	
	if(an_type==1){ //start
		ln_str_len = sprintf(lz_obj_name,"\"%s\": {\n",az_obj_name);
                memcpy(az_obj_buf,lz_obj_name,ln_str_len);
        }
	else if(an_type==2){//insert
		ln_str_len = sprintf(lz_obj_name,"%s,\n",az_obj_name);
                strncat(az_obj_buf,lz_obj_name,ln_str_len);
	}
	else if(an_type==3){//end
                ln_str_len = strlen(az_obj_name);
                strncat(az_obj_buf,az_obj_name,ln_str_len);
		ln_str_len = strlen(az_obj_buf);
		az_obj_buf[ln_str_len] = RIGHT_BRACE;
	}
		
}

void CJsonUtil::setValueArrayJson(char *az_arr_buf,char *az_arr_name,int an_type)
{
        int ln_str_len;
        char lz_arr_name[CTN_MAX_LEN/2];
        char lz_str_v[STR_MAX_LEN];

        MZERO(lz_arr_name,sizeof(lz_arr_name));
        MZERO(lz_str_v,sizeof(lz_str_v));

        if(an_type==1){ //start
                ln_str_len = sprintf(lz_arr_name,"\"%s\": [",az_arr_name);
                memcpy(az_arr_buf,lz_arr_name,ln_str_len);
        }
        else if(an_type==2){//insert
                ln_str_len = sprintf(lz_arr_name,"%s,",az_arr_name);
                strncat(az_arr_buf,lz_arr_name,ln_str_len);
        }
        else if(an_type==3){//end
                ln_str_len = strlen(az_arr_name);
                strncat(az_arr_buf,az_arr_name,ln_str_len);
                ln_str_len = strlen(az_arr_buf);
                az_arr_buf[ln_str_len] = RIGHT_BRACKET;
        }
		else if(an_type==4){//insert
                ln_str_len = sprintf(lz_arr_name,"\"%s\",",az_arr_name);
                strncat(az_arr_buf,lz_arr_name,ln_str_len);
        }
		else if(an_type==5){//END
                ln_str_len = sprintf(lz_arr_name,"\"%s\"",az_arr_name);
                strncat(az_arr_buf,lz_arr_name,ln_str_len);
				ln_str_len = strlen(az_arr_buf);
                az_arr_buf[ln_str_len] = RIGHT_BRACKET;
        }

}

void CJsonUtil::setValueArrayListJson(char *az_arr_buf,char *az_arr_name,char (*az_arr_list)[CTN_MAX_LEN],int an_list_cnt)
{
	int i;
	int ln_loop_cnt;

	ln_loop_cnt = an_list_cnt - 1;
	setValueArrayJson(az_arr_buf,az_arr_name,1);
	
	for(i = 0; i < ln_loop_cnt; i++){
		setValueArrayJson(az_arr_buf,az_arr_list[i],4);	
	}

	setValueArrayJson(az_arr_buf,az_arr_list[i],5);

	return;
}

void CJsonUtil::setValueArrayListNbJson(char *az_arr_buf,char *az_arr_name,char (*az_arr_list)[CTN_MAX_LEN],int an_list_cnt)
{
    int i;
    int ln_loop_cnt;

    ln_loop_cnt = an_list_cnt - 1;
    setValueArrayJson(az_arr_buf,az_arr_name,1);
    
    for(i = 0; i < ln_loop_cnt; i++){
        setValueArrayJson(az_arr_buf,az_arr_list[i],2); 
    }

    setValueArrayJson(az_arr_buf,az_arr_list[i],3);

    return;
}
/*2015.09.18 MIN - set array sub function add*/
char* CJsonUtil::convertValueToStrJson(char *az_value)
{
	int ln_str_len;
        char lz_str_v[STR_MAX_LEN];

        MZERO(lz_str_v,sizeof(lz_str_v));

	memcpy(lz_str_v,az_value,strlen(az_value));

        sprintf(az_value,"\"%s\"",lz_str_v);
	
	return (char *)az_value;
}


void CJsonUtil::setValueIntJson(char *az_str_buf,char *az_field_v,int an_value)
{
	int ln_val_len;

	char lz_value[CTN_MAX_LEN];

	MZERO(lz_value,sizeof(lz_value));
    if(an_value < 0) an_value = 0;

	ln_val_len = sprintf(lz_value,"\"%s\": %d",az_field_v,an_value);

	memcpy(az_str_buf,lz_value,ln_val_len);

}

void CJsonUtil::setValueLLongJson(char *az_str_buf,char *az_field_v,LLONG_INT an_value)
{       
        int ln_val_len;

        char lz_value[CTN_MAX_LEN];

        MZERO(lz_value,sizeof(lz_value));
        if(an_value < 0) an_value = 0;
        
        ln_val_len = sprintf(lz_value,"\"%s\": %lld",az_field_v,an_value);
        
        memcpy(az_str_buf,lz_value,ln_val_len);

}

void CJsonUtil::setValueStrJson(char *az_str_buf,char *az_field_v,char *az_value)
{
	int ln_val_len;

	char lz_value[CTN_MAX_LEN];

	MZERO(lz_value,sizeof(lz_value));

	ln_val_len = sprintf(lz_value,"\"%s\": \"%s\"",az_field_v,az_value);

	memcpy(az_str_buf,lz_value,ln_val_len);

}


void CJsonUtil::setDelimJson()
{
	MZERO(g_chk_end_p,sizeof(g_chk_end_p));
	
	strcpy((char *)&g_chk_end_p[0],",");	
	strcpy((char *)&g_chk_end_p[1],"]");	
	strcpy((char *)&g_chk_end_p[2],"}");	

//	CJsonUtil::g_Tid_cnt = 0;
}

int CJsonUtil::getCheckType(char ac_delim)
{
	if((ac_delim == CR ) || (ac_delim == HORI_TAB ) ||(ac_delim == LF_NL )||(ac_delim == SPACE ))
			return 1;

	return 0;
}

int CJsonUtil::strLTrim(char *az_string,char ac_delim)
{
		int ln_str_len = strlen(az_string); 
		int ln_i;
		int ln_start = 0;                  

		
		if(CJsonUtil::getCheckType(ac_delim)){
			while( (ln_start < ln_str_len) && ((az_string[ln_start] <= CR ) || (az_string[ln_start] <= HORI_TAB ) ||(az_string[ln_start] <= LF_NL )||(az_string[ln_start] <= SPACE )) )
			{
				ln_start++;
			}
		}
		else{
			while( (ln_start < ln_str_len) && (az_string[ln_start] == ac_delim ) )
			{
				ln_start++;
			}
		}

		for(ln_i = 0; ln_i < (ln_str_len - ln_start) ; ln_i++)
		{
				az_string[ln_i] = az_string[ln_i + ln_start];
		}


		for( ; ln_i < ln_str_len ; ln_i++)
		{
				az_string[ln_i] = 0x00;
		}

		return 1;
}

int CJsonUtil::strRTrim(char *az_string,char ac_delim)
{
		int ln_str_len = strlen(az_string)-1;

		for(;ln_str_len>=0;ln_str_len--)
		{
				if(CJsonUtil::getCheckType(ac_delim)){
					if((az_string[ln_str_len] <= CR ) || (az_string[ln_str_len] <= HORI_TAB ) ||(az_string[ln_str_len] <= LF_NL )||(az_string[ln_str_len] <= SPACE ))
					{
						az_string[ln_str_len] = 0x00;
					}else{
						break;
					}
				}
				else{
					if(az_string[ln_str_len] == ac_delim)
					{
						az_string[ln_str_len] = 0x00;
					}else{
						break;
					}
				}
		}
		return 1;
}

int CJsonUtil::strTrim(char *az_string,char ac_delim)
{
	CJsonUtil::strLTrim(az_string, ac_delim);
	CJsonUtil::strRTrim(az_string, ac_delim);

	return 1;
}


int CJsonUtil::delWSValueJson(char* az_value)
{
	char lz_value[1024];
	char *lp_start;

	MZERO(lz_value,sizeof(lz_value));

	memcpy(lz_value,az_value,strlen(az_value));

//	printf("lz_value = %s\n",lz_value);

	lp_start = strchr(lz_value,COLON);
	if(!lp_start) return -1;
	lp_start++;

	strTrim(lp_start,SPACE);

	memcpy(az_value,lp_start,strlen(lp_start)+1);

	return 0;

}

int CJsonUtil::getValueStrJson(char* az_in_msg,char* az_name,char* az_value)
{
	int i,ln_ret;
	int ln_str_len,ln_val_len;
	char lz_in_msg[MSG_MAX_LEN];
	char lz_field[124];
	char *lp_start_p,*lp_temp_p;
	char *lp_val_end_p;
	
	MZERO(lz_in_msg,sizeof(lz_in_msg));
	MZERO(lz_field,sizeof(lz_field));

	memcpy(lz_in_msg,az_in_msg,strlen(az_in_msg));

//	printf("az_in_msg = %s\n",az_in_msg);
//	printf("lz_in_msg = %s\n",lz_in_msg);

	ln_str_len = sprintf(lz_field,"\"%s\"",az_name);
//	printf("lz_field = %s\n",lz_field);

	lp_start_p = strstr(lz_in_msg,lz_field);
	if(!lp_start_p) return -2;
//	printf("lp_start_p = %p\n",lp_start_p);

	lp_temp_p = lp_start_p+ln_str_len;

	for(i=0 ;i<3;i++){
		lp_val_end_p = strstr(lp_temp_p,(char *)&g_chk_end_p[i]);
		if(lp_val_end_p){
//			printf("end point: %p\n",lp_val_end_p);
			break;
		}

	}

//	printf("lp_val_end_p = %p\n",lp_val_end_p);
	if(!lp_val_end_p) return -1;

	ln_val_len = lp_val_end_p - lp_temp_p;

	strncpy(az_value,lp_temp_p,ln_val_len);
	
	ln_ret = delWSValueJson(az_value);
//	printf("ln_ret=%d\n",ln_ret);
	if(ln_ret<0) return -3;

        strTrim(az_value,DOUBLE_QUOTE);
//	printf("az_value = %s\n",az_value);

	return 0;

}
	
int CJsonUtil::getValueStr2Json(char* az_in_msg,char* az_name,char* az_value,int an_type)
{
	int ln_str_len,ln_val_len;
	char lz_start_p[2],lz_end_p[2],lz_end2_p[2];

	char lz_in_msg[MSG_MAX_LEN];
	char lz_field[124];
	char *lp_start_p,*lp_temp_p;
	char *lp_val_end_p;

	MZERO(lz_start_p,sizeof(lz_start_p));
	MZERO(lz_end_p,sizeof(lz_end_p));
	MZERO(lz_end2_p,sizeof(lz_end2_p));
	if(an_type == 1)
	{
		strcpy(lz_start_p,"[");
		strcpy(lz_end_p,"]");
		strcpy(lz_end2_p,",");
	}
	else{
		strcpy(lz_start_p,"{");
		strcpy(lz_end_p,"}");
		strcpy(lz_end2_p,",");
	}

	MZERO(lz_in_msg,sizeof(lz_in_msg));
	MZERO(lz_field,sizeof(lz_field));

	memcpy(lz_in_msg,az_in_msg,strlen(az_in_msg));

//	printf("az_in_msg = %s\n",az_in_msg);
//	printf("lz_in_msg = %s\n",lz_in_msg);

	ln_str_len = sprintf(lz_field,"\"%s\"",az_name);
//	printf("lz_field = %s\n",lz_field);

	lp_start_p = strstr(lz_in_msg,lz_field);
	if(!lp_start_p) return -2;
//	printf("lp_start_p = %p\n",lp_start_p);

	lp_temp_p = lp_start_p+ln_str_len;

	lp_val_end_p = getValueEndPointJson(lp_temp_p,an_type);

//	printf("lp_val_end_p = %p\n",lp_val_end_p);
	if(!lp_val_end_p) return -1;

	ln_val_len = lp_val_end_p - lp_temp_p;

	strncpy(az_value,lp_temp_p,ln_val_len+1);
	strTrim(az_value,SPACE);

//	printf("az_value = %s\n",az_value);

	return 0;
	
}

char* CJsonUtil::getValueEndPointJson(char* az_start_p, int an_type)
{
    int ln_end_flag = 0;
    int ln_arr_num = 0;
    char *lz_temp_p = NULL;
    char lc_left,lc_right;

    if(an_type == 2){
       lc_left = LEFT_BRACE;
       lc_right = RIGHT_BRACE;
    }
    else{
       lc_left = LEFT_BRACKET;
       lc_right = RIGHT_BRACKET;
    }

    while(*(az_start_p+ln_arr_num)){
        if(*(az_start_p+ln_arr_num) == lc_left){
             ln_end_flag++;
        }
        else if(*(az_start_p+ln_arr_num) == lc_right){
             ln_end_flag--;
             if(ln_end_flag <= 0){
                 lz_temp_p = az_start_p+ln_arr_num;
                 return lz_temp_p;
             }
        }
        ln_arr_num++;
    }

    return NULL;
}

LLONG_INT CJsonUtil::getValueNumberJson(char* az_in_msg,char* az_name)
{
	int i,ln_ret;
	int ln_str_len,ln_val_len;
	char lz_in_msg[MSG_MAX_LEN];
	char lz_field[124], lz_val_field[124];
	char *lp_start_p,*lp_temp_p;
	char *lp_val_end_p;
	
	MZERO(lz_in_msg,sizeof(lz_in_msg));
	MZERO(lz_field,sizeof(lz_field));
	MZERO(lz_val_field,sizeof(lz_val_field));
//	printf("az_in_msg = %s\n",az_in_msg);

	memcpy(lz_in_msg,az_in_msg,strlen(az_in_msg));

//	printf("lz_in_msg = %s\n",lz_in_msg);

	ln_str_len = sprintf(lz_field,"\"%s\"",az_name);
//	printf("lz_field = %s\n",lz_field);

	lp_start_p = strstr(lz_in_msg,lz_field);
	if(!lp_start_p) return -2;
//	printf("lp_start_p = %p\n",lp_start_p);

	lp_temp_p = lp_start_p+ln_str_len;

	for(i=0 ;i<3;i++){
		lp_val_end_p = strstr(lp_temp_p,(char *)&g_chk_end_p[i]);
		if(lp_val_end_p){
//			printf("end point: %p\n",lp_val_end_p);
			break;
		}

	}

//	printf("lp_val_end_p = %p\n",lp_val_end_p);
	if(!lp_val_end_p) return -1;

	ln_val_len = lp_val_end_p - lp_temp_p;

	strncpy(lz_val_field,lp_temp_p,ln_val_len);

	ln_ret = delWSValueJson(lz_val_field);
//	printf("ln_ret=%d\n",ln_ret);

//	printf("lz_val_field = %s\n",lz_val_field);

//	printf("lz_val_field = %s\n",lz_val_field);
//    	printf("value = %lld\n",(LLONG_INT)atof(lz_val_field));

    	return (LLONG_INT)atof(lz_val_field);
	

}
/*
int CJsonUtil::getEtcValueJson(char* az_in_msg,char* az_value,int an_num)
{
        char lz_in_msg[MSG_MAX_LEN];
	char *lz_start_p,*lz_temp_p;

        MZERO(lz_in_msg,sizeof(lz_in_msg));

	memcpy(lz_in_msg,az_in_msg,sizeof(MSG_MAX_LEN));

	lz_temp_p = strstr(lz_start_p,",");
	

	

	
 	return 0;
}
int CJsonUtil::getSubValueArrayJson(char* az_r_arr_msg,char* az_name,int an_arr_num,char* az_sub_value)
{

	return 0;
}
*/
int CJsonUtil::getValueArrayJson(char* az_in_msg,char* az_name,char *az_arr_val)
{
	int ln_ret;
	char lz_str_v[1024];

	MZERO(lz_str_v,sizeof(lz_str_v));

	ln_ret = getValueStr2Json(az_in_msg,az_name,lz_str_v,1);
	if(ln_ret < 0) return -1;

		delWSValueJson(lz_str_v);
        strLTrim(lz_str_v,LEFT_BRACKET);
        strRTrim(lz_str_v,RIGHT_BRACKET);
		strTrim(lz_str_v,SPACE);

        memcpy(az_arr_val,lz_str_v,strlen(lz_str_v));
//	printf("az_name = [%s]\n",lz_str_v);
/*
	ln_arr_cnt = getTokenJson(lz_str_v,az_value,DELIM3);
	if(ln_arr_cnt<=0) return -2;

	for(i = 0; i < ln_arr_cnt; i++){		
		strTrim(&az_value[i],DOUBLE_QUOTE);
		printf("az_value+%d = [%s]\n",i,az_value[i]);
	}
*/	
	return 0;
}

//MIN 2O15.09.04 ARRAYSTRING,ARRAYNUMBER ADD
int CJsonUtil::getArrayStrJson(char* az_arr_msg,char (*az_arr_buf)[CTN_MAX_LEN])
{
	int ln_cnt,i;
	char lz_arr_temp[ARR_MAX_CNT][CTN_MAX_LEN];

	MZERO(lz_arr_temp,sizeof(lz_arr_temp));
#ifdef JSON_DEBUG
	printf("getArrayStrJson: input: %s\n",az_arr_msg);
#endif

	ln_cnt = getTokenJson(az_arr_msg,lz_arr_temp,DELIM3);
	if(ln_cnt <= 0) return -1;
	
	for(i = 0; i < ln_cnt; i++){        
		strTrim(lz_arr_temp[i],SPACE);
		strTrim(lz_arr_temp[i],DOUBLE_QUOTE);
#ifdef JSON_DEBUG
        printf("getArrayStrJson: arr[%d]: %s\n",i,lz_arr_temp[i]);   
#endif
	}
	memcpy(az_arr_buf,lz_arr_temp,sizeof(lz_arr_temp));
	return 0;	
}
//MIN 2O15.09.04 ARRAYNUMBER ADD
int CJsonUtil::getArrayNbJson(char* az_arr_msg,char (*az_arr_buf)[CTN_MAX_LEN])
{
    int ln_cnt,i;
    char lz_arr_temp[ARR_MAX_CNT][CTN_MAX_LEN];

    MZERO(lz_arr_temp,sizeof(lz_arr_temp));
#ifdef JSON_DEBUG
    printf("getArrayNbJson: input: %s\n",az_arr_msg);
#endif

    ln_cnt = getTokenJson(az_arr_msg,lz_arr_temp,DELIM3);
    if(ln_cnt <= 0) return -1;

    for(i = 0; i < ln_cnt; i++){    
        strTrim(lz_arr_temp[i],SPACE);
#ifdef JSON_DEBUG
        printf("getArrayNbJson: arr[%d]: %s\n",i,lz_arr_temp[i]);
#endif
    }
	memcpy(az_arr_buf,lz_arr_temp,sizeof(lz_arr_temp));

    return 0;
}

int CJsonUtil::getValueObjectJson(char* az_in_msg,char* az_name,char* az_st_val)
{
	
	int ln_ret;
	char lz_str_v[1024];

	MZERO(lz_str_v,sizeof(lz_str_v));

	ln_ret = getValueStr2Json(az_in_msg,az_name,lz_str_v,2);
	if(ln_ret < 0) return -1;

//	printf("az_name = [%s]\n",lz_str_v);

    strLTrim(lz_str_v,LEFT_BRACKET);
//    strRTrim(lz_str_v,RIGHT_BRACKET);

	memcpy(az_st_val,lz_str_v,strlen(lz_str_v));
	
	return 0;
}

int CJsonUtil::getValueTidJson()
{
    static int g_Tid_cnt = 0;

        if(g_Tid_cnt >= TID_MAX_CNT){
                g_Tid_cnt = 1;
        }
        else{
                g_Tid_cnt++;
        }

        return g_Tid_cnt;
}

int CJsonUtil::getTokenJson(char *message,char (*str)[CTN_MAX_LEN],char* delim) //char str[][12]        
{
		char *p;
		char *ln_last[2];
		int ln_len = 0;
		int i = 0,j;
		for(j=0;;j++){
				if( !(strlen(str[j])>0) ){
						i = j;
						break;
				}
		}

		p=strtok_r(message,delim,&ln_last[0]);
		while(p)
		{
				if(strlen(p) >= CTN_MAX_LEN) ln_len = CTN_MAX_LEN - 1;
				else ln_len = strlen(p);
				strncpy(str[i],p,ln_len);
				p=strtok_r(str[i],delim,&ln_last[1]);
				while(p)
				{

						strncpy(str[i],p,ln_len);
						p=strtok_r(NULL,delim,&ln_last[1]);
				}
				p=strtok_r(NULL,delim,&ln_last[0]);
				i++;
		}
		return i;
}

int CJsonUtil::readMsg(char *az_read_msg,char *az_name)
{
		FILE *fp;
		long fsize;
		memset(az_read_msg,0x00,sizeof(az_read_msg));

		if((fp = fopen(az_name,"r"))==NULL){
				printf("파일이없습니다.\n");
				return -1;
		}
		fseek(fp, 0, SEEK_END);
		fsize=ftell(fp);
		fseek(fp,0,SEEK_SET);
		fread(az_read_msg, sizeof(char),fsize,fp);
//		printf("file_size = %d\n",(int)fsize);
		return 0;
}

#if 0

int main()
{
	int ln_ret;
	char lz_cmd[]="{\"firstName\":     \"John\"    ,\"postalCode\":        10021       ,\"address1\":      [ \t\t\t\t  \"a\"aaa\",   \"bbbb\",\"ccccc\"],\"address2\":      [ \t\t\t\t 0101133,0104433,0983425434],\"Msg\": {          \"Calling\": \"01099885544\", \t\t\t \"Cmd\": 5678}}";
	char lz_msg[MSG_MAX_LEN];
	char lz_str_v[128],lz_sub_str_v[128];
	char lz_st_str_v[1024];
	char lz_header_v[1024];
	char lz_body_v[1024];
	char lz_obj_v[1024],lz_str_buf[512];
	char lz_body_size[17];
	
	char lz_arr_str_v[ARR_MAX_CNT][CTN_MAX_LEN];
	char lz_arr_str_v2[ARR_MAX_CNT][CTN_MAX_LEN];
        int  ln_number;
	int  ln_Tid;


	memset(lz_body_size,0x00,sizeof(lz_body_size));
	memset(lz_header_v,0x00,sizeof(lz_header_v));
	memset(lz_body_v,0x00,sizeof(lz_body_v));
	memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

	memset(lz_msg,0x00,sizeof(lz_msg));
	memset(lz_str_v,0x00,sizeof(lz_str_v));
	memset(lz_sub_str_v,0x00,sizeof(lz_sub_str_v));
	memset(lz_st_str_v,0x00,sizeof(lz_st_str_v));
	memset(lz_arr_str_v,0x00,sizeof(lz_arr_str_v));
	memset(lz_arr_str_v2,0x00,sizeof(lz_arr_str_v2));

	g_cjson.setDelimJson();

	g_cjson.readMsg(lz_msg,"./response.msg");
/* exam : array */
	g_cjson.getValueArrayJson(lz_cmd,"address1",lz_st_str_v);
	printf("address1: %s\n",lz_st_str_v);
	g_cjson.getArrayStrJson(lz_st_str_v,lz_arr_str_v);
	memset(lz_st_str_v,0x00,sizeof(lz_st_str_v));
	memset(lz_arr_str_v,0x00,sizeof(lz_arr_str_v));

	g_cjson.getValueArrayJson(lz_cmd,"address2",lz_st_str_v);
	printf("address2: %s\n",lz_st_str_v);
	g_cjson.getArrayNbJson(lz_st_str_v,lz_arr_str_v);
	memset(lz_st_str_v,0x00,sizeof(lz_st_str_v));
	memset(lz_arr_str_v,0x00,sizeof(lz_arr_str_v));
/* exam : Object */
	g_cjson.getValueObjectJson(lz_cmd,"Msg",lz_st_str_v);
	printf("Msg = %s\n",lz_st_str_v);
/* exam : string */
	g_cjson.getValueStrJson(lz_st_str_v,"Calling",lz_sub_str_v);
	printf("Calling = [%s]\n", lz_sub_str_v);
//	memset(lz_sub_str_v,0x00,sizeof(lz_sub_str_v));

/* exam : number */
        ln_number = g_cjson.getValueNumberJson(lz_st_str_v, "Cmd");
        printf("Cmd = %d\n",ln_number);

/* exam : set command*/
        setHeadCmdMsg(lz_header_v,"GW2_SND");
        setHeadCliMsg(lz_header_v,"AS12");
        setHeadSvcMsg(lz_header_v,"INGW");

/*common body*/
	g_cjson.setBodyMsg(lz_body_v,"",1);
	g_cjson.getValueTidJson();
	g_cjson.getValueTidJson();
	ln_Tid = g_cjson.getValueTidJson();
        g_cjson.setValueIntJson(lz_str_buf,"Tid",ln_Tid);
        g_cjson.setBodyMsg(lz_body_v,lz_str_buf,2);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        g_cjson.setValueIntJson(lz_str_buf,"Seq",12);
        g_cjson.setBodyMsg(lz_body_v,lz_str_buf,2);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
         
        g_cjson.setValueIntJson(lz_str_buf,"Result",2);
        g_cjson.setBodyMsg(lz_body_v,lz_str_buf,2);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        g_cjson.setValueIntJson(lz_str_buf,"Svc",2);
        g_cjson.setBodyMsg(lz_body_v,lz_str_buf,2);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
/////////////////////////////////////////////////////////////


        g_cjson.setValueObjectJson(lz_obj_v,"Msg",1);

        g_cjson.setValueIntJson(lz_str_buf,"Cmd",2);
        g_cjson.setValueObjectJson(lz_obj_v,lz_str_buf,2);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        g_cjson.setValueStrJson(lz_str_buf,"Mdn","01078965523");
        g_cjson.setValueObjectJson(lz_obj_v,lz_str_buf,2);
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));

        g_cjson.setValueStrJson(lz_str_buf,"Calling","07033225566");
        g_cjson.setValueObjectJson(lz_obj_v,lz_str_buf,3);
	printf("object =\n %s\n",lz_obj_v);

	g_cjson.setBodyMsg(lz_body_v,lz_obj_v,3);

	printf("==============body msg===================\n");
	printf("%s\n",lz_body_v);
        g_cjson.setBodySize(lz_body_size,strlen(lz_body_v));
        g_cjson.setHeaderMsg(lz_header_v,lz_body_size,1);

	g_cjson.setTotalMsg(lz_header_v,lz_body_v);

        printf("==============LBS msg===================\n");
        printf("%s\n",lz_header_v);

	memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
/*
	g_cjson.setValueArrayJson(lz_obj_v,"Array",1);
        g_cjson.setValueArrayJson(lz_obj_v,"12",2);
        g_cjson.setValueArrayJson(lz_obj_v,"13",2);
        g_cjson.setValueArrayJson(lz_obj_v,"14",3);
*/
	strcpy(lz_arr_str_v2[0],"12");
	strcpy(lz_arr_str_v2[1],"13");
	strcpy(lz_arr_str_v2[2],"14");
	g_cjson.setValueArrayListJson(lz_obj_v,"Array",lz_arr_str_v2,3);
        printf("Array test \n %s\n",lz_obj_v);

    	memset(lz_obj_v,0x00,sizeof(lz_obj_v));
        memset(lz_str_buf,0x00,sizeof(lz_str_buf));
        
        g_cjson.setValueArrayJson(lz_obj_v,"Array",1);
        g_cjson.setValueArrayJson(lz_obj_v,"\"12\"",2);
        g_cjson.setValueArrayJson(lz_obj_v,"\"13\"",2);
        g_cjson.setValueArrayJson(lz_obj_v,"\"14\"",3);
        
        printf("Array test2 \n %s\n",lz_obj_v); 
        

//	getValueStrJson(lz_st_str_v,"Mdn",lz_sub_str_v);
//	strTrim(lz_sub_str_v,DOUBLE_QUOTE);
//	printf("sub str value = [%s]\n", lz_sub_str_v);
//	memset(lz_sub_str_v,0x00,sizeof(lz_sub_str_v));

//	getValueStrJson(lz_st_str_v,"Calling",lz_sub_str_v);
//	strTrim(lz_sub_str_v,DOUBLE_QUOTE);
//	printf("sub str value = [%s]\n", lz_sub_str_v);
#if 0
//	ln_ret = getValueNumberJson(lz_cmd,"postalCode");

//	printf("ln_ret = [%d]\n",ln_ret);
  //  getValueStrJson(lz_cmd,"firstName",lz_str_v);

//	strTrim(lz_str_v,DOUBLE_QUOTE);
//	printf("str value = [%s]\n", lz_str_v);

	getValueArrayJson(lz_cmd,"address",lz_arr_str_v);

//	getValueStrJson(lz_cmd,"val1",lz_sub_str_v);
//	strTrim(lz_sub_str_v,DOUBLE_QUOTE);
//	printf("sub str value = [%s]\n", lz_sub_str_v);
#endif

	return 0;

}

#endif


