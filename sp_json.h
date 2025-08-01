/*****************************************************************
* [ DGM ] version [ V1.0.0 ]                                     * 
*                                                                *
* Copyright ¨Ï [2014] kt corp. All rights reserved.              *
*                                                                *
* This is a proprietary software of kt corp, and you             *
* may not use this file except in compliance with license        *
* agreement with kt corp. Any redistribution or use of           *
* this software, with or without modification shall be           *
* strictly prohibited without prior written approval of kt corp, *
* and the copyright notice above does not evidence any actual    *
* or intended publication of such software.                      *
*****************************************************************/


#ifndef __SP_JSON_H__
#define __SP_JSON_H__

#include <iostream>
using namespace std;

#include<stdio.h>
#include<string.h>
#include <stdlib.h>

#define DELIM " "
#define DELIM1 "-"
#define DELIM2 ":"
#define DELIM3 ","
#define TRY_COUNT 2
#define ARR_MAX_CNT 12
#define CTN_MAX_LEN 128
#define STR_MAX_LEN 1024
#define MSG_MAX_LEN (1024*3)
#define TID_MAX_CNT 999999999
#define MZERO(p,l)	memset(p,0x00,l)

#define CMD_SIZE                16

#define HORI_TAB		0x09 //' 'Horizontal tab
#define LF_NL			0x0A //' 'Line feed or New line
#define CR			0x0D //' ' Carriage return
#define SPACE			0x20 //' '
#define DOUBLE_QUOTE	        0x22 //"
#define LEFT_BRACE 		0x7B //{
#define RIGHT_BRACE		0x7D //}
#define LEFT_BRACKET	        0x5B //[
#define RIGHT_BRACKET	        0x5D //]
#define COLON			0x3A



typedef long long int LLONG_INT;


class CJsonUtil {

	public:
//	static char g_chk_end_p[3][2];
//	static int  g_Tid_cnt;	

	public:
	CJsonUtil();
        ~CJsonUtil();
    
    static CJsonUtil& instance(void) { static CJsonUtil inst; return inst; };
	static int getValueTidJson();
	static int delWSValueJson(char* az_value);
	static int getTokenJson(char *message,char (*str)[CTN_MAX_LEN],char* delim); //char str[][12]    
	static int strLTrim(char *az_string,char ac_delim);
	static int strRTrim(char *az_string,char ac_delim);
	static int strTrim(char *az_string,char ac_delim);
	static LLONG_INT getValueNumberJson(char* az_in_msg,char* az_name);
	static int getValueStrJson(char* az_in_msg,char* az_name,char* az_value);
	//int getValueArrayJson(char* az_in_msg,char* az_name,char (*az_value)[CTN_MAX_LEN]);
	static int getValueArrayJson(char* az_in_msg,char* az_name,char *az_arr_val);
	static int getArrayStrJson(char* az_arr_msg,char (*az_arr_buf)[CTN_MAX_LEN]); //min 20150910
    static int getArrayNbJson(char* az_arr_msg,char (*az_arr_buf)[CTN_MAX_LEN]); //min 20150910
	static int getValueStr2Json(char* az_in_msg,char* az_name,char* az_value,int an_type);
	static int getValueObjectJson(char* az_in_msg,char* az_name,char* az_st_val);
	static char* getValueEndPointJson(char* az_start_p, int an_type);
	static void setHeaderMsg(char *az_msg_buf,char *az_cmd,int az_type);
	static void setBodyMsg(char *az_obj_buf,char *az_obj_name,int an_type);
	static void setTotalMsg(char *az_msg_buf,char *az_body_msg);
	static void setBodySize(char *az_body_size,int an_body_size);
	static int  getCheckType(char ac_delim);
	static void setValueObjectJson(char *az_obj_buf,char *az_obj_name,int an_type);
	static void setValueArrayJson(char *az_arr_buf,char *az_arr_name,int an_type); //min 20151015
	static void setValueArrayListNbJson(char *az_arr_buf,char *az_arr_name,char (*az_arr_list)[CTN_MAX_LEN],int an_list_cnt);//min 20151015
	static void setValueArrayListJson(char *az_arr_buf,char *az_arr_name,char (*az_arr_list)[CTN_MAX_LEN],int an_list_cnt);//min 20151015
	static char* convertValueToStrJson(char *az_value);
	static void setValueIntJson(char *az_str_buf,char *az_field_v,int an_value);
	static void setValueLLongJson(char *az_str_buf,char *az_field_v,LLONG_INT an_value);
	static void setValueStrJson(char *az_str_buf,char *az_field_v,char *az_value);
	static void setDelimJson();
	static int readMsg(char *az_read_msg,char *az_name);

};

#if 0

//CJsonUtil g_cjson;

#define setHeadCmdMsg(m,v)              g_cjson.setHeaderMsg(m,v,1)
#define setHeadSvcMsg(m,v)              g_cjson.setHeaderMsg(m,v,1)
#define setHeadCliMsg(m,v)              g_cjson.setHeaderMsg(m,v,1)
#define setHeadSizeMsg(m,v)             g_cjson.setHeaderMsg(m,v,1)

#define delWSValueJsonDf(v)             g_cjson.delWSValueJson(v)
#define getTokenJsonDf(m,s,d)           g_cjson.getTokenJson(m,s,d)
#define strLTrimDf(s,d)			g_cjson.strLTrim(s,d)
#define strRTrimDf(s,d)			g_cjson.strRTrim(s,d)
#define strTrimDf(s,d)			g_cjson.strTrim(s,d)
#define getValueNumberJsonDf(m,v)	g_cjson.getValueNumberJson(m,v)
#define getValueStrJsonDf(m,n,v)	g_cjson.getValueStrJson(m,n,v)
#define getValueArrayJsonDf(m,n,v)	g_cjson.getValueArrayJson(m,n,v)
#define getArrayStrJsonDf(m,a)		g_cjson.getArrayStrJson(m,a)
#define getArrayNbJsonDf(m,a)		g_cjson.getArrayNbJson(m,a)
#define getValueStr2JsonDf(m,n,v,t)	g_cjson.getValueStr2Json(m,n,v,t)
#define getValueObjectJsonDf(m,n,v)	g_cjson.getValueObjectJson(m,n,v)
#define getValueEndPointJsonDf(s,t)	g_cjson.getValueEndPointJson(s,t)
#define setBodyMsgDf(b,n,t)		g_cjson.setBodyMsg(b,n,t)
#define setTotalMsgDf(b,m)		g_cjson.setTotalMsg(b,m)
#define setBodySizeDf(s1,s2)		g_cjson.setBodySize(s1,s2)
#define getCheckTypeDf(d)		g_cjson.getCheckType(d)
#define setValueObjectJsonDf(b,n,t)	g_cjson.setValueObjectJson(b,n,t)
#define setValueArrayJsonDf(b,n,t)	g_cjson.setValueArrayJson(b,n,t)
#define setValueArrayListJsonDf(b,n,a,c)	g_cjson.setValueArrayListJson(b,n,a,c)
#define convertValueToStrJsonDf(v)	g_cjson.convertValueToStrJson(v)
#define setValueIntJsonDf(b,f,v)	g_cjson.setValueIntJson(b,f,v)
#define setValueStrJsonDf(b,f,v)	g_cjson.setValueStrJson(b,f,v)
#define setDelimJsonDf()		g_cjson.setDelimJson()
#define readMsgDf(m,n)			g_cjson.readMsg(m,n)
#define getValueTidJsonDf()		g_cjson.getValueTidJson()

#endif


#endif

