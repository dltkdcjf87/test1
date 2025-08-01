//
//  DGM_smlib.cpp
//  xDGM
//
//  Created by smcho on 11. 9. 15..
//  Copyright 2011 __MyCompanyName__. All rights reserved.
//


#include "DGM_OA_lib.h"

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : delete_question_and_space
 * CLASS-NAME     : 
 * PARAMETER      : INOUT
 * RET. VALUE     : NONE
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
void delete_question_and_space(char *str)
{
    char    *s, *d;
    
    s = d = str;
    while (*s)
    {
        if(isspace(*s))     { s++; }
        else if(*s == '"')  { s++; }
        else                { *d++ = *s++; }
    }
    *d = '\0';
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : change_escape_to_ascii
 * CLASS-NAME     : 
 * PARAMETER      : INOUT
 * RET. VALUE     : -NONE-
 * DESCRIPTION    : chage escape chrater to ascii
 * REMARKS        : ex) %3A => ':'(0x3A)
 **end*******************************************************/
void change_escape_to_ascii(char *str)
{
    int     slen;
    int     i, ptr;
    int     ascii;
    char    buf[3];
    
    slen = strlen(str);     // escape = "%" HEX HEX ex) %3A = ":"
    
    for(i = 0, ptr = 0; i < slen; )
    {
        if((str[i] == '%')
        && (isxdigit(str[i+1] ) != 0)
        && (isxdigit(str[i+2] ) != 0))
        {
            buf[0] = str[i+1];
            buf[1] = str[i+2];
            buf[2] = '\0';
            ascii = strtol(buf, (char **)0, 16);
            str[ptr++] = (char)ascii;
            i += 3;
        }
        else
        {
            str[ptr++] = str[i++];
        }
    }
    str[ptr] = '\0';
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : get_gmt_time
 * CLASS-NAME     : 
 * PARAMETER      : IN(date string) IN(max. string length)
 * RET. VALUE     : -NONE-
 * DESCRIPTION    : get current time string(GMT)
 * REMARKS        : ex) Tue, 20 Sep 2011 08:05:51 GMT
 **end*******************************************************/
void get_gmt_time(char * sdate, int maxlen)
{
    time_t  t;
    struct  tm *tm;
    
    t = time(NULL);
    tm = gmtime(&t);
    
    strftime(sdate, maxlen, "%a, %d %b %Y %X GMT", tm);  
}
    
/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : delete_white_space
 * CLASS-NAME     : 
 * PARAMETER      : 
 * RET. VALUE     : 
 * DESCRIPTION    : 
 * REMARKS        : 
 **end*******************************************************/
void delete_white_space(char *str)
{
    char    *s, *d;
    char    quotation = 0;
    
    s = d = str;
    while (*s)
    {
        if(*s == '"') { quotation ^= 1; s++; continue; }
        
        if(!quotation)
        {
            if(isspace(*s)) { s++; }
            else            { *d++ = *s++; }
        }
        else
        {
            *d++ = *s++;
        }
    }
    *d = '\0';
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : split_string
 * CLASS-NAME     : 
 * PARAMETER      : INOUT IN OUT
 * RET. VALUE     : 
 * DESCRIPTION    : 
 * REMARKS        : str change
 **end*******************************************************/
void split_string(char *str, int split, STRs *parms)
{
    char    *ptr;
    char    var[MAX_STRs_LEN];
    
    if(parms->cnt >= MAX_STRs_CNT) return;
    
    if((ptr = strchr(str, split)) == 0)
    {
        if(str[0] != 0)
        {
            strcpy(parms->str[parms->cnt], str);
            parms->cnt ++;
        }
        return;
    }
    
    *ptr++ = 0;
    strcpy(parms->str[parms->cnt], str);
    strcpy(var, ptr);
//    delete_white_space(var);
    
    parms->cnt ++;
    split_string(var, split, parms);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : split_const_string
 * CLASS-NAME     : 
 * PARAMETER      : IN IN OUT
 * RET. VALUE     : 
 * DESCRIPTION    : 
 * REMARKS        : instr not change
 **end*******************************************************/
void split_const_string(const char *instr, int split, STRs *param)
{
    char    *str;
    
    str = (char *)malloc(strlen(instr)+1);
    strcpy(str, instr);
    str[strlen(instr)] = '\0';
    
    bzero(param, sizeof(STRs));
	split_string(str, split, param);       // request-line
    free(str);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : GetIntInStxEtxMsg
 * CLASS-NAME     : 
 * PARAMETER      : IN IN OUT
 * RET. VALUE     : BOOL
 * DESCRIPTION    : get integer in "key=STXvalueETX"
 * REMARKS        : key-value
 **end*******************************************************/
int GetIntInStxEtxMsg(char *str, const char *key, int *value)
{
    int     slen;
    char    *ptr, *pSTX, *pETX;
    char    svalue[16];
    
    if((ptr  = strcasestr(str, key))   == NULL) { return(FALSE); }
    if((pSTX = strchr(ptr, PARAM_STX)) == NULL) { return(FALSE); }
    if((pETX = strchr(ptr, PARAM_ETX)) == NULL) { return(FALSE); }
    
    slen = pETX - pSTX;
    if((slen >= 11) || (slen <= 1)) { return(FALSE); }  // MAX 10 digit
    
    bzero(svalue, 16);
    strncpy(svalue, pSTX+1, slen-1);
    *value = atoi(svalue);
    return(TRUE);
}

#define MAX_STXETX_STR_LEN      64
/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : GetStrInStxEtxMsg
 * CLASS-NAME     : 
 * PARAMETER      : IN IN OUT
 * RET. VALUE     : BOOL
 * DESCRIPTION    : get string in "key=STXvalueETX"
 * REMARKS        : key-value
 **end*******************************************************/
int GetStrInStxEtxMsg(char *str, const char *key, char *value)
{
    int     slen;
    char    *ptr, *pSTX, *pETX;
    
    if((ptr  = strcasestr(str, key))   == NULL) { return(FALSE); }
    if((pSTX = strchr(ptr, PARAM_STX)) == NULL) { return(FALSE); }
    if((pETX = strchr(ptr, PARAM_ETX)) == NULL) { return(FALSE); }
    
    slen = pETX - pSTX;
    if((slen >= MAX_STXETX_STR_LEN) || (slen <= 1)) { return(FALSE); }
    
    strncpy(value, pSTX+1, slen-1);
    value[slen-1] = '\0';
    return(TRUE);
}

/* Procedure Header
 **pdh********************************************************
 * PROCEDURE-NAME : GetTimeDifference
 * CLASS-NAME     : 
 * PARAMETER      : IN IN
 * RET. VALUE     : int(time diff)
 * DESCRIPTION    : end_time - start_time
 * REMARKS        : YYYYMMDDhhmmss
 **end*******************************************************/
time_t GetTimeDifference(char *start_time, char *end_time)
{
    int     YY, MM, DD, hh, mm, ss;
    time_t  stime, etime;
    struct  tm  tm;
    
    sscanf(start_time, "%4d%2d%2d%2d%2d%2d", &YY, &MM, &DD, &hh, &mm, &ss);
    
    tm.tm_year  = YY - 1900;
    tm.tm_mon   = MM - 1;
    tm.tm_mday  = DD;
    tm.tm_hour  = hh;
    tm.tm_min   = mm;
    tm.tm_sec   = ss;
    tm.tm_isdst = 0;
    
    stime = mktime(&tm);
    
    sscanf(end_time, "%4d%2d%2d%2d%2d%2d", &YY, &MM, &DD, &hh, &mm, &ss);
    
    tm.tm_year  = YY - 1900;
    tm.tm_mon   = MM - 1;
    tm.tm_mday  = DD;
    tm.tm_hour  = hh;
    tm.tm_min   = mm;
    tm.tm_sec   = ss;
    tm.tm_isdst = 0;
    
    etime = mktime(&tm);
    
    return(etime - stime);
}

