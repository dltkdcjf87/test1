
/* Result Sets Interface */
#ifndef SQL_CRSR
#  define SQL_CRSR
  struct sql_cursor
  {
    unsigned int curocn;
    void *ptr1;
    void *ptr2;
    unsigned int magic;
  };
  typedef struct sql_cursor sql_cursor;
  typedef struct sql_cursor SQL_CURSOR;
#endif /* SQL_CRSR */

/* Thread Safety */
typedef void * sql_context;
typedef void * SQL_CONTEXT;

/* Object support */
struct sqltvn
{
  unsigned char *tvnvsn; 
  unsigned short tvnvsnl; 
  unsigned char *tvnnm;
  unsigned short tvnnml; 
  unsigned char *tvnsnm;
  unsigned short tvnsnml;
};
typedef struct sqltvn sqltvn;

struct sqladts
{
  unsigned int adtvsn; 
  unsigned short adtmode; 
  unsigned short adtnum;  
  sqltvn adttvn[1];       
};
typedef struct sqladts sqladts;

static struct sqladts sqladt = {
  1,1,0,
};

/* Binding to PL/SQL Records */
struct sqltdss
{
  unsigned int tdsvsn; 
  unsigned short tdsnum; 
  unsigned char *tdsval[1]; 
};
typedef struct sqltdss sqltdss;
static struct sqltdss sqltds =
{
  1,
  0,
};

/* File name & Package Name */
struct sqlcxp
{
  unsigned short fillen;
           char  filnam[13];
};
static const struct sqlcxp sqlfpn =
{
    12,
    "DGM_OA_db.pc"
};


static unsigned int sqlctx = 295051;


static struct sqlexd {
   unsigned int   sqlvsn;
   unsigned int   arrsiz;
   unsigned int   iters;
   unsigned int   offset;
   unsigned short selerr;
   unsigned short sqlety;
   unsigned int   occurs;
      const short *cud;
   unsigned char  *sqlest;
      const char  *stmt;
   sqladts *sqladtp;
   sqltdss *sqltdsp;
            void  **sqphsv;
   unsigned int   *sqphsl;
            int   *sqphss;
            void  **sqpind;
            int   *sqpins;
   unsigned int   *sqparm;
   unsigned int   **sqparc;
   unsigned short  *sqpadto;
   unsigned short  *sqptdso;
   unsigned int   sqlcmax;
   unsigned int   sqlcmin;
   unsigned int   sqlcincr;
   unsigned int   sqlctimeout;
   unsigned int   sqlcnowait;
              int   sqfoff;
   unsigned int   sqcmod;
   unsigned int   sqfmod;
            void  *sqhstv[8];
   unsigned int   sqhstl[8];
            int   sqhsts[8];
            void  *sqindv[8];
            int   sqinds[8];
   unsigned int   sqharm[8];
   unsigned int   *sqharc[8];
   unsigned short  sqadto[8];
   unsigned short  sqtdso[8];
} sqlstm = {12,8};

// Prototypes
extern "C" {
  void sqlcxt (void **, unsigned int *,
               struct sqlexd *, const struct sqlcxp *);
  void sqlcx2t(void **, unsigned int *,
               struct sqlexd *, const struct sqlcxp *);
  void sqlbuft(void **, char *);
  void sqlgs2t(void **, char *);
  void sqlorat(void **, unsigned int *, void *);
}

// Forms Interface
static const int IAPSUCC = 0;
static const int IAPFAIL = 1403;
static const int IAPFTL  = 535;
extern "C" { void sqliem(char *, int *); }

typedef struct { unsigned short len; unsigned char arr[1]; } VARCHAR;
typedef struct { unsigned short len; unsigned char arr[1]; } varchar;

/* cud (compilation unit data) array */
static const short sqlcud0[] =
{12,4130,840,0,0,
5,0,0,1,0,0,32,59,0,0,0,0,0,1,0,
20,0,0,2,0,0,1051,67,0,0,4,4,0,0,128,1,9,0,0,1,10,0,0,1,10,0,0,1,10,0,0,1,9,0,
0,
55,0,0,3,0,0,30,85,0,0,0,0,0,1,0,
70,0,0,4,150,0,3,119,0,0,8,8,0,1,0,1,9,0,0,1,9,0,0,1,9,0,0,1,3,0,0,1,9,0,0,1,9,
0,0,1,3,0,0,1,3,0,0,
117,0,0,5,0,0,29,135,0,0,0,0,0,1,0,
132,0,0,6,91,0,5,165,0,0,4,4,0,1,0,1,9,0,0,1,3,0,0,1,3,0,0,1,9,0,0,
163,0,0,7,0,0,29,178,0,0,0,0,0,1,0,
178,0,0,8,150,0,3,216,0,0,8,8,0,1,0,1,9,0,0,1,9,0,0,1,9,0,0,1,3,0,0,1,9,0,0,1,
9,0,0,1,3,0,0,1,3,0,0,
225,0,0,9,0,0,29,232,0,0,0,0,0,1,0,
240,0,0,10,157,0,4,262,0,0,8,1,0,1,0,2,9,0,0,2,9,0,0,2,3,0,0,2,9,0,0,2,9,0,0,2,
3,0,0,2,3,0,0,1,9,0,0,
287,0,0,11,0,0,29,276,0,0,0,0,0,1,0,
};


/*****************************************************************
******************************************************************
**
**  FILE : DGM_OA_db.pc
**
******************************************************************
******************************************************************
BLOCK          : DGM
SUBSYSTEM      : 
SOR-NAME       : 
VERSION        : V?.0
DATE           : 2011/11/01
AUTHOR         : SEUNG-MO, CHO
HISTORY        : 
PROCESS(TASK)  :
PROCEDURES     : 
DESCRIPTION    : 오라클 데이타 베이스 관련 Procedure
REMARKS        : 
*end*************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <stdarg.h>
#include <time.h>

#include <sqlca.h>
#include <sqlda.h>
#include <sqlcpr.h>

#include "DGM_OA_db.h"

int	is_db_connect;

pthread_mutex_t mu_db = PTHREAD_MUTEX_INITIALIZER;

/* EXEC SQL BEGIN DECLARE SECTION; */ 
 
	/* VARCHAR RemoteSessionName[32]; */ 
struct { unsigned short len; unsigned char arr[32]; } RemoteSessionName;

	/* VARCHAR ora_dsn[32]; */ 
struct { unsigned short len; unsigned char arr[32]; } ora_dsn;

/* EXEC SQL END DECLARE SECTION; */ 
 

void OA_DB_init(void)
{
    strcpy((char *)RemoteSessionName.arr, "OraRemoteForOpenAPI");
	RemoteSessionName.len = strlen((char *)RemoteSessionName.arr);

    strcpy((char *)ora_dsn.arr, "emsuser/emsuser@ORCLEMS");
	ora_dsn.len = strlen((char *)ora_dsn.arr);
}

void SQL_Error(int L, char *msg)
{
    pthread_mutex_unlock(&mu_db);

    logout(LOG_ERR "OA::DB[%d] [%s, %s] Msg = %s\n", L, sqlca.sqlcode, sqlca.sqlerrm.sqlerrmc, msg);

    /* EXEC SQL ROLLBACK WORK RELEASE; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 0;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )5;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
}


    is_db_connect = 0;

    // FIXME: check error type...
}

int OpenDatabase(void)
{	
    /* EXEC SQL AT :RemoteSessionName CONNECT :ora_dsn; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 5;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.iters = (unsigned int  )10;
    sqlstm.offset = (unsigned int  )20;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlstm.sqhstv[0] = (         void  *)&ora_dsn;
    sqlstm.sqhstl[0] = (unsigned int  )34;
    sqlstm.sqhsts[0] = (         int  )34;
    sqlstm.sqindv[0] = (         void  *)0;
    sqlstm.sqinds[0] = (         int  )0;
    sqlstm.sqharm[0] = (unsigned int  )0;
    sqlstm.sqadto[0] = (unsigned short )0;
    sqlstm.sqtdso[0] = (unsigned short )0;
    sqlstm.sqhstv[4] = (         void  *)&RemoteSessionName;
    sqlstm.sqhstl[4] = (unsigned int  )34;
    sqlstm.sqhsts[4] = (         int  )34;
    sqlstm.sqindv[4] = (         void  *)0;
    sqlstm.sqinds[4] = (         int  )0;
    sqlstm.sqharm[4] = (unsigned int  )0;
    sqlstm.sqadto[4] = (unsigned short )0;
    sqlstm.sqtdso[4] = (unsigned short )0;
    sqlstm.sqphsv = sqlstm.sqhstv;
    sqlstm.sqphsl = sqlstm.sqhstl;
    sqlstm.sqphss = sqlstm.sqhsts;
    sqlstm.sqpind = sqlstm.sqindv;
    sqlstm.sqpins = sqlstm.sqinds;
    sqlstm.sqparm = sqlstm.sqharm;
    sqlstm.sqparc = sqlstm.sqharc;
    sqlstm.sqpadto = sqlstm.sqadto;
    sqlstm.sqptdso = sqlstm.sqtdso;
    sqlstm.sqlcmax = (unsigned int )100;
    sqlstm.sqlcmin = (unsigned int )2;
    sqlstm.sqlcincr = (unsigned int )1;
    sqlstm.sqlctimeout = (unsigned int )0;
    sqlstm.sqlcnowait = (unsigned int )0;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
}


    
    if(sqlca.sqlcode < 0)
    {
        Log_DB_Error();
        is_db_connect = FALSE;
        return(FALSE);
    }

    is_db_connect = TRUE;
    return(TRUE);
}

void CloseDatabase(void)
{
    is_db_connect = FALSE;

    /* EXEC SQL WHENEVER SQLERROR DO SQL_Error(__LINE__, "CloseDatabase() error"); */ 

    /* EXEC SQL COMMIT WORK RELEASE; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 5;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )55;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"CloseDatabase() error");
}


}

int OA_InsertC2CStartLog(sENDC2C *data, char *call_id)
{
    logout(LOG_LV1 "OA::DB OA_InsertC2CStartLog()\n");

    if(!is_db_connect) { logout(LOG_LV1 "OA::DB Not Connected!!\n"); return(FALSE); }

    pthread_mutex_lock(&mu_db);

    /* EXEC SQL WHENEVER SQLERROR DO SQL_Error(__LINE__, "OA_InsertC2CStartLog() Error"); */ 
 

    /* EXEC SQL BEGIN DECLARE SECTION; */ 
 
        /* VARCHAR CallId[32]; */ 
struct { unsigned short len; unsigned char arr[32]; } CallId;

        /* VARCHAR Subscriber[24]; */ 
struct { unsigned short len; unsigned char arr[24]; } Subscriber;

        /* VARCHAR Callee[24]; */ 
struct { unsigned short len; unsigned char arr[24]; } Callee;

        /* VARCHAR StartTime[14]; */ 
struct { unsigned short len; unsigned char arr[14]; } StartTime;

        /* VARCHAR EndTime[14]; */ 
struct { unsigned short len; unsigned char arr[14]; } EndTime;

        int     CallType;
        int     Duration;
        int     ResultCode;
    /* EXEC SQL END DECLARE SECTION; */ 
 

    strcpy((char *)CallId.arr,      call_id);           CallId.len      = strlen((char *)CallId.arr);
    strcpy((char *)Subscriber.arr,  data->subscriber);  Subscriber.len  = strlen((char *)Subscriber.arr);
    strcpy((char *)Callee.arr,      data->callee);      Callee.len      = strlen((char *)Callee.arr);
    strcpy((char *)StartTime.arr,   data->start_time);  StartTime.len   = strlen((char *)StartTime.arr);
    strcpy((char *)EndTime.arr,     "0");               EndTime.len     = strlen((char *)EndTime.arr);

    CallType   = data->call_type;
    Duration   = 0;
    ResultCode = CODE_815_CONVERSATION;

    /* EXEC SQL INSERT INTO TBL_CLICKTOCALL_LOG
    (
        CALL_ID, SUBCRIBER, CALLEE, CALL_TYPE, START_TIME, END_TIME, DURATION, RESULT_CODE
    )
    VALUES 
    ( 
        :CallId, :Subscriber, :Callee, :CallType, :StartTime, :EndTime, :Duration, :ResultCode 
    ); */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 8;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.stmt = "insert into TBL_CLICKTOCALL_LOG (CALL_ID,SUBCRIBER,CALLE\
E,CALL_TYPE,START_TIME,END_TIME,DURATION,RESULT_CODE) values (:b0,:b1,:b2,:b3\
,:b4,:b5,:b6,:b7)";
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )70;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlstm.sqhstv[0] = (         void  *)&CallId;
    sqlstm.sqhstl[0] = (unsigned int  )34;
    sqlstm.sqhsts[0] = (         int  )0;
    sqlstm.sqindv[0] = (         void  *)0;
    sqlstm.sqinds[0] = (         int  )0;
    sqlstm.sqharm[0] = (unsigned int  )0;
    sqlstm.sqadto[0] = (unsigned short )0;
    sqlstm.sqtdso[0] = (unsigned short )0;
    sqlstm.sqhstv[1] = (         void  *)&Subscriber;
    sqlstm.sqhstl[1] = (unsigned int  )26;
    sqlstm.sqhsts[1] = (         int  )0;
    sqlstm.sqindv[1] = (         void  *)0;
    sqlstm.sqinds[1] = (         int  )0;
    sqlstm.sqharm[1] = (unsigned int  )0;
    sqlstm.sqadto[1] = (unsigned short )0;
    sqlstm.sqtdso[1] = (unsigned short )0;
    sqlstm.sqhstv[2] = (         void  *)&Callee;
    sqlstm.sqhstl[2] = (unsigned int  )26;
    sqlstm.sqhsts[2] = (         int  )0;
    sqlstm.sqindv[2] = (         void  *)0;
    sqlstm.sqinds[2] = (         int  )0;
    sqlstm.sqharm[2] = (unsigned int  )0;
    sqlstm.sqadto[2] = (unsigned short )0;
    sqlstm.sqtdso[2] = (unsigned short )0;
    sqlstm.sqhstv[3] = (         void  *)&CallType;
    sqlstm.sqhstl[3] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[3] = (         int  )0;
    sqlstm.sqindv[3] = (         void  *)0;
    sqlstm.sqinds[3] = (         int  )0;
    sqlstm.sqharm[3] = (unsigned int  )0;
    sqlstm.sqadto[3] = (unsigned short )0;
    sqlstm.sqtdso[3] = (unsigned short )0;
    sqlstm.sqhstv[4] = (         void  *)&StartTime;
    sqlstm.sqhstl[4] = (unsigned int  )16;
    sqlstm.sqhsts[4] = (         int  )0;
    sqlstm.sqindv[4] = (         void  *)0;
    sqlstm.sqinds[4] = (         int  )0;
    sqlstm.sqharm[4] = (unsigned int  )0;
    sqlstm.sqadto[4] = (unsigned short )0;
    sqlstm.sqtdso[4] = (unsigned short )0;
    sqlstm.sqhstv[5] = (         void  *)&EndTime;
    sqlstm.sqhstl[5] = (unsigned int  )16;
    sqlstm.sqhsts[5] = (         int  )0;
    sqlstm.sqindv[5] = (         void  *)0;
    sqlstm.sqinds[5] = (         int  )0;
    sqlstm.sqharm[5] = (unsigned int  )0;
    sqlstm.sqadto[5] = (unsigned short )0;
    sqlstm.sqtdso[5] = (unsigned short )0;
    sqlstm.sqhstv[6] = (         void  *)&Duration;
    sqlstm.sqhstl[6] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[6] = (         int  )0;
    sqlstm.sqindv[6] = (         void  *)0;
    sqlstm.sqinds[6] = (         int  )0;
    sqlstm.sqharm[6] = (unsigned int  )0;
    sqlstm.sqadto[6] = (unsigned short )0;
    sqlstm.sqtdso[6] = (unsigned short )0;
    sqlstm.sqhstv[7] = (         void  *)&ResultCode;
    sqlstm.sqhstl[7] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[7] = (         int  )0;
    sqlstm.sqindv[7] = (         void  *)0;
    sqlstm.sqinds[7] = (         int  )0;
    sqlstm.sqharm[7] = (unsigned int  )0;
    sqlstm.sqadto[7] = (unsigned short )0;
    sqlstm.sqtdso[7] = (unsigned short )0;
    sqlstm.sqphsv = sqlstm.sqhstv;
    sqlstm.sqphsl = sqlstm.sqhstl;
    sqlstm.sqphss = sqlstm.sqhsts;
    sqlstm.sqpind = sqlstm.sqindv;
    sqlstm.sqpins = sqlstm.sqinds;
    sqlstm.sqparm = sqlstm.sqharm;
    sqlstm.sqparc = sqlstm.sqharc;
    sqlstm.sqpadto = sqlstm.sqadto;
    sqlstm.sqptdso = sqlstm.sqtdso;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"OA_InsertC2CStartLog() Error");
}



    if(sqlca.sqlcode != 0)
    {
        Log_DB_Error();
        pthread_mutex_unlock(&mu_db);
        return(FALSE);
    }

    /* EXEC SQL COMMIT WORK; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 8;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )117;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"OA_InsertC2CStartLog() Error");
}

 
    pthread_mutex_unlock(&mu_db);

    return(TRUE);
}


int OA_InsertC2CEndLog(sENDC2C *data, char *call_id)
{
    logout(LOG_LV1 "OA::DB OA_InsertC2CEndLog()\n");

    if(!is_db_connect) { logout(LOG_LV1 "OA::DB Not Connected!!\n"); return(FALSE); }

    pthread_mutex_lock(&mu_db);

    /* EXEC SQL WHENEVER SQLERROR DO SQL_Error(__LINE__, "OA_InsertC2CEndLog() Error"); */ 
 

    /* EXEC SQL BEGIN DECLARE SECTION; */ 
 
        /* VARCHAR CallId[32]; */ 
struct { unsigned short len; unsigned char arr[32]; } CallId;

        /* VARCHAR EndTime[14]; */ 
struct { unsigned short len; unsigned char arr[14]; } EndTime;

        int     Duration;
        int     ResultCode;
    /* EXEC SQL END DECLARE SECTION; */ 
 

    strcpy((char *)CallId.arr,      call_id);           CallId.len      = strlen((char *)CallId.arr);
    strcpy((char *)EndTime.arr,     data->end_time);    EndTime.len     = strlen((char *)EndTime.arr);

    Duration   = data->duration;
    ResultCode = CODE_800_SUCCESS;

    /* EXEC SQL UPDATE TBL_CLICKTOCALL_LOG
    SET 
        END_TIME = :EndTime, DURATION = :Duration, RESULT_CODE = :ResultCode
    WHERE 
        CALL_ID = :CallId; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 8;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.stmt = "update TBL_CLICKTOCALL_LOG  set END_TIME=:b0,DURATION=:b\
1,RESULT_CODE=:b2 where CALL_ID=:b3";
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )132;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlstm.sqhstv[0] = (         void  *)&EndTime;
    sqlstm.sqhstl[0] = (unsigned int  )16;
    sqlstm.sqhsts[0] = (         int  )0;
    sqlstm.sqindv[0] = (         void  *)0;
    sqlstm.sqinds[0] = (         int  )0;
    sqlstm.sqharm[0] = (unsigned int  )0;
    sqlstm.sqadto[0] = (unsigned short )0;
    sqlstm.sqtdso[0] = (unsigned short )0;
    sqlstm.sqhstv[1] = (         void  *)&Duration;
    sqlstm.sqhstl[1] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[1] = (         int  )0;
    sqlstm.sqindv[1] = (         void  *)0;
    sqlstm.sqinds[1] = (         int  )0;
    sqlstm.sqharm[1] = (unsigned int  )0;
    sqlstm.sqadto[1] = (unsigned short )0;
    sqlstm.sqtdso[1] = (unsigned short )0;
    sqlstm.sqhstv[2] = (         void  *)&ResultCode;
    sqlstm.sqhstl[2] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[2] = (         int  )0;
    sqlstm.sqindv[2] = (         void  *)0;
    sqlstm.sqinds[2] = (         int  )0;
    sqlstm.sqharm[2] = (unsigned int  )0;
    sqlstm.sqadto[2] = (unsigned short )0;
    sqlstm.sqtdso[2] = (unsigned short )0;
    sqlstm.sqhstv[3] = (         void  *)&CallId;
    sqlstm.sqhstl[3] = (unsigned int  )34;
    sqlstm.sqhsts[3] = (         int  )0;
    sqlstm.sqindv[3] = (         void  *)0;
    sqlstm.sqinds[3] = (         int  )0;
    sqlstm.sqharm[3] = (unsigned int  )0;
    sqlstm.sqadto[3] = (unsigned short )0;
    sqlstm.sqtdso[3] = (unsigned short )0;
    sqlstm.sqphsv = sqlstm.sqhstv;
    sqlstm.sqphsl = sqlstm.sqhstl;
    sqlstm.sqphss = sqlstm.sqhsts;
    sqlstm.sqpind = sqlstm.sqindv;
    sqlstm.sqpins = sqlstm.sqinds;
    sqlstm.sqparm = sqlstm.sqharm;
    sqlstm.sqparc = sqlstm.sqharc;
    sqlstm.sqpadto = sqlstm.sqadto;
    sqlstm.sqptdso = sqlstm.sqtdso;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"OA_InsertC2CEndLog() Error");
}

 

    if(sqlca.sqlcode != 0)
    {
        Log_DB_Error();
        pthread_mutex_unlock(&mu_db);
        return(FALSE);
    }

    /* EXEC SQL COMMIT WORK; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 8;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )163;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"OA_InsertC2CEndLog() Error");
}

 
    pthread_mutex_unlock(&mu_db);

    return(TRUE);
}

int OA_InsertC2CFailLog(sENDC2C *data, char *call_id)
{
    logout(LOG_LV1 "OA::DB OA_InsertC2CFailLog()\n");

    if(!is_db_connect) { logout(LOG_LV1 "OA::DB Not Connected!!\n"); return(FALSE); }

    pthread_mutex_lock(&mu_db);

    /* EXEC SQL WHENEVER SQLERROR DO SQL_Error(__LINE__, "OA_InsertC2CFailLog() Error"); */ 
 

    /* EXEC SQL BEGIN DECLARE SECTION; */ 
 
        /* VARCHAR CallId[32]; */ 
struct { unsigned short len; unsigned char arr[32]; } CallId;

        /* VARCHAR Subscriber[24]; */ 
struct { unsigned short len; unsigned char arr[24]; } Subscriber;

        /* VARCHAR Callee[24]; */ 
struct { unsigned short len; unsigned char arr[24]; } Callee;

        /* VARCHAR StartTime[14]; */ 
struct { unsigned short len; unsigned char arr[14]; } StartTime;

        /* VARCHAR EndTime[14]; */ 
struct { unsigned short len; unsigned char arr[14]; } EndTime;

        int     CallType;
        int     Duration;
        int     ResultCode;
    /* EXEC SQL END DECLARE SECTION; */ 
 


    strcpy((char *)CallId.arr,      call_id);           CallId.len      = strlen((char *)CallId.arr);
    strcpy((char *)Subscriber.arr,  data->subscriber);  Subscriber.len  = strlen((char *)Subscriber.arr);
    strcpy((char *)Callee.arr,      data->callee);      Callee.len      = strlen((char *)Callee.arr);
    strcpy((char *)StartTime.arr,   "0");               StartTime.len   = strlen((char *)StartTime.arr);
    strcpy((char *)EndTime.arr,     "0");               EndTime.len     = strlen((char *)EndTime.arr);

    CallType   = data->call_type;
    Duration   = 0;
    ResultCode = data->result;

    /* EXEC SQL INSERT INTO TBL_CLICKTOCALL_LOG
    (
        CALL_ID, SUBCRIBER, CALLEE, CALL_TYPE, START_TIME, END_TIME, DURATION, RESULT_CODE
    )
    VALUES 
    ( 
        :CallId, :Subscriber, :Callee, :CallType, :StartTime, :EndTime, :Duration, :ResultCode 
    ); */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 8;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.stmt = "insert into TBL_CLICKTOCALL_LOG (CALL_ID,SUBCRIBER,CALLE\
E,CALL_TYPE,START_TIME,END_TIME,DURATION,RESULT_CODE) values (:b0,:b1,:b2,:b3\
,:b4,:b5,:b6,:b7)";
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )178;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlstm.sqhstv[0] = (         void  *)&CallId;
    sqlstm.sqhstl[0] = (unsigned int  )34;
    sqlstm.sqhsts[0] = (         int  )0;
    sqlstm.sqindv[0] = (         void  *)0;
    sqlstm.sqinds[0] = (         int  )0;
    sqlstm.sqharm[0] = (unsigned int  )0;
    sqlstm.sqadto[0] = (unsigned short )0;
    sqlstm.sqtdso[0] = (unsigned short )0;
    sqlstm.sqhstv[1] = (         void  *)&Subscriber;
    sqlstm.sqhstl[1] = (unsigned int  )26;
    sqlstm.sqhsts[1] = (         int  )0;
    sqlstm.sqindv[1] = (         void  *)0;
    sqlstm.sqinds[1] = (         int  )0;
    sqlstm.sqharm[1] = (unsigned int  )0;
    sqlstm.sqadto[1] = (unsigned short )0;
    sqlstm.sqtdso[1] = (unsigned short )0;
    sqlstm.sqhstv[2] = (         void  *)&Callee;
    sqlstm.sqhstl[2] = (unsigned int  )26;
    sqlstm.sqhsts[2] = (         int  )0;
    sqlstm.sqindv[2] = (         void  *)0;
    sqlstm.sqinds[2] = (         int  )0;
    sqlstm.sqharm[2] = (unsigned int  )0;
    sqlstm.sqadto[2] = (unsigned short )0;
    sqlstm.sqtdso[2] = (unsigned short )0;
    sqlstm.sqhstv[3] = (         void  *)&CallType;
    sqlstm.sqhstl[3] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[3] = (         int  )0;
    sqlstm.sqindv[3] = (         void  *)0;
    sqlstm.sqinds[3] = (         int  )0;
    sqlstm.sqharm[3] = (unsigned int  )0;
    sqlstm.sqadto[3] = (unsigned short )0;
    sqlstm.sqtdso[3] = (unsigned short )0;
    sqlstm.sqhstv[4] = (         void  *)&StartTime;
    sqlstm.sqhstl[4] = (unsigned int  )16;
    sqlstm.sqhsts[4] = (         int  )0;
    sqlstm.sqindv[4] = (         void  *)0;
    sqlstm.sqinds[4] = (         int  )0;
    sqlstm.sqharm[4] = (unsigned int  )0;
    sqlstm.sqadto[4] = (unsigned short )0;
    sqlstm.sqtdso[4] = (unsigned short )0;
    sqlstm.sqhstv[5] = (         void  *)&EndTime;
    sqlstm.sqhstl[5] = (unsigned int  )16;
    sqlstm.sqhsts[5] = (         int  )0;
    sqlstm.sqindv[5] = (         void  *)0;
    sqlstm.sqinds[5] = (         int  )0;
    sqlstm.sqharm[5] = (unsigned int  )0;
    sqlstm.sqadto[5] = (unsigned short )0;
    sqlstm.sqtdso[5] = (unsigned short )0;
    sqlstm.sqhstv[6] = (         void  *)&Duration;
    sqlstm.sqhstl[6] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[6] = (         int  )0;
    sqlstm.sqindv[6] = (         void  *)0;
    sqlstm.sqinds[6] = (         int  )0;
    sqlstm.sqharm[6] = (unsigned int  )0;
    sqlstm.sqadto[6] = (unsigned short )0;
    sqlstm.sqtdso[6] = (unsigned short )0;
    sqlstm.sqhstv[7] = (         void  *)&ResultCode;
    sqlstm.sqhstl[7] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[7] = (         int  )0;
    sqlstm.sqindv[7] = (         void  *)0;
    sqlstm.sqinds[7] = (         int  )0;
    sqlstm.sqharm[7] = (unsigned int  )0;
    sqlstm.sqadto[7] = (unsigned short )0;
    sqlstm.sqtdso[7] = (unsigned short )0;
    sqlstm.sqphsv = sqlstm.sqhstv;
    sqlstm.sqphsl = sqlstm.sqhstl;
    sqlstm.sqphss = sqlstm.sqhsts;
    sqlstm.sqpind = sqlstm.sqindv;
    sqlstm.sqpins = sqlstm.sqinds;
    sqlstm.sqparm = sqlstm.sqharm;
    sqlstm.sqparc = sqlstm.sqharc;
    sqlstm.sqpadto = sqlstm.sqadto;
    sqlstm.sqptdso = sqlstm.sqtdso;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"OA_InsertC2CFailLog() Error");
}



    if(sqlca.sqlcode != 0)
    {
        Log_DB_Error();
        pthread_mutex_unlock(&mu_db);
        return(FALSE);
    }

    /* EXEC SQL COMMIT WORK; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 8;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )225;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"OA_InsertC2CFailLog() Error");
}

 
    pthread_mutex_unlock(&mu_db);

    return(TRUE);
}

int OA_SelectC2CLog(sENDC2C *data, char *call_id)
{
    logout(LOG_LV1 "OA::DB OA_SelectC2CLog()\n");

    if(!is_db_connect) { logout(LOG_LV1 "OA::DB Not Connected!!\n"); return(FALSE); }

    pthread_mutex_lock(&mu_db);

    /* EXEC SQL WHENEVER SQLERROR DO SQL_Error(__LINE__, "OA_SelectC2CLog() Error"); */ 
 

    /* EXEC SQL BEGIN DECLARE SECTION; */ 
 
        /* VARCHAR CallId[32]; */ 
struct { unsigned short len; unsigned char arr[32]; } CallId;

        /* VARCHAR Subscriber[24]; */ 
struct { unsigned short len; unsigned char arr[24]; } Subscriber;

        /* VARCHAR Callee[24]; */ 
struct { unsigned short len; unsigned char arr[24]; } Callee;

        /* VARCHAR StartTime[14]; */ 
struct { unsigned short len; unsigned char arr[14]; } StartTime;

        /* VARCHAR EndTime[14]; */ 
struct { unsigned short len; unsigned char arr[14]; } EndTime;

        int     CallType;
        int     Duration;
        int     ResultCode;
    /* EXEC SQL END DECLARE SECTION; */ 
 

    strcpy((char *)CallId.arr,  call_id);
    CallId.len = strlen((char *)CallId.arr);

    /* EXEC SQL SELECT 
        SUBCRIBER, CALLEE, CALL_TYPE, START_TIME, END_TIME, DURATION, RESULT_CODE
    INTO
        :Subscriber, :Callee, :CallType, :StartTime, :EndTime, :Duration, :ResultCode
    FROM TBL_CLICKTOCALL_LOG
    WHERE CALL_ID = :CallId; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 8;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.stmt = "select SUBCRIBER ,CALLEE ,CALL_TYPE ,START_TIME ,END_TIM\
E ,DURATION ,RESULT_CODE into :b0,:b1,:b2,:b3,:b4,:b5,:b6  from TBL_CLICKTOCA\
LL_LOG where CALL_ID=:b7";
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )240;
    sqlstm.selerr = (unsigned short)1;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlstm.sqhstv[0] = (         void  *)&Subscriber;
    sqlstm.sqhstl[0] = (unsigned int  )26;
    sqlstm.sqhsts[0] = (         int  )0;
    sqlstm.sqindv[0] = (         void  *)0;
    sqlstm.sqinds[0] = (         int  )0;
    sqlstm.sqharm[0] = (unsigned int  )0;
    sqlstm.sqadto[0] = (unsigned short )0;
    sqlstm.sqtdso[0] = (unsigned short )0;
    sqlstm.sqhstv[1] = (         void  *)&Callee;
    sqlstm.sqhstl[1] = (unsigned int  )26;
    sqlstm.sqhsts[1] = (         int  )0;
    sqlstm.sqindv[1] = (         void  *)0;
    sqlstm.sqinds[1] = (         int  )0;
    sqlstm.sqharm[1] = (unsigned int  )0;
    sqlstm.sqadto[1] = (unsigned short )0;
    sqlstm.sqtdso[1] = (unsigned short )0;
    sqlstm.sqhstv[2] = (         void  *)&CallType;
    sqlstm.sqhstl[2] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[2] = (         int  )0;
    sqlstm.sqindv[2] = (         void  *)0;
    sqlstm.sqinds[2] = (         int  )0;
    sqlstm.sqharm[2] = (unsigned int  )0;
    sqlstm.sqadto[2] = (unsigned short )0;
    sqlstm.sqtdso[2] = (unsigned short )0;
    sqlstm.sqhstv[3] = (         void  *)&StartTime;
    sqlstm.sqhstl[3] = (unsigned int  )16;
    sqlstm.sqhsts[3] = (         int  )0;
    sqlstm.sqindv[3] = (         void  *)0;
    sqlstm.sqinds[3] = (         int  )0;
    sqlstm.sqharm[3] = (unsigned int  )0;
    sqlstm.sqadto[3] = (unsigned short )0;
    sqlstm.sqtdso[3] = (unsigned short )0;
    sqlstm.sqhstv[4] = (         void  *)&EndTime;
    sqlstm.sqhstl[4] = (unsigned int  )16;
    sqlstm.sqhsts[4] = (         int  )0;
    sqlstm.sqindv[4] = (         void  *)0;
    sqlstm.sqinds[4] = (         int  )0;
    sqlstm.sqharm[4] = (unsigned int  )0;
    sqlstm.sqadto[4] = (unsigned short )0;
    sqlstm.sqtdso[4] = (unsigned short )0;
    sqlstm.sqhstv[5] = (         void  *)&Duration;
    sqlstm.sqhstl[5] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[5] = (         int  )0;
    sqlstm.sqindv[5] = (         void  *)0;
    sqlstm.sqinds[5] = (         int  )0;
    sqlstm.sqharm[5] = (unsigned int  )0;
    sqlstm.sqadto[5] = (unsigned short )0;
    sqlstm.sqtdso[5] = (unsigned short )0;
    sqlstm.sqhstv[6] = (         void  *)&ResultCode;
    sqlstm.sqhstl[6] = (unsigned int  )sizeof(int);
    sqlstm.sqhsts[6] = (         int  )0;
    sqlstm.sqindv[6] = (         void  *)0;
    sqlstm.sqinds[6] = (         int  )0;
    sqlstm.sqharm[6] = (unsigned int  )0;
    sqlstm.sqadto[6] = (unsigned short )0;
    sqlstm.sqtdso[6] = (unsigned short )0;
    sqlstm.sqhstv[7] = (         void  *)&CallId;
    sqlstm.sqhstl[7] = (unsigned int  )34;
    sqlstm.sqhsts[7] = (         int  )0;
    sqlstm.sqindv[7] = (         void  *)0;
    sqlstm.sqinds[7] = (         int  )0;
    sqlstm.sqharm[7] = (unsigned int  )0;
    sqlstm.sqadto[7] = (unsigned short )0;
    sqlstm.sqtdso[7] = (unsigned short )0;
    sqlstm.sqphsv = sqlstm.sqhstv;
    sqlstm.sqphsl = sqlstm.sqhstl;
    sqlstm.sqphss = sqlstm.sqhsts;
    sqlstm.sqpind = sqlstm.sqindv;
    sqlstm.sqpins = sqlstm.sqinds;
    sqlstm.sqparm = sqlstm.sqharm;
    sqlstm.sqparc = sqlstm.sqharc;
    sqlstm.sqpadto = sqlstm.sqadto;
    sqlstm.sqptdso = sqlstm.sqtdso;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"OA_SelectC2CLog() Error");
}



    if(sqlca.sqlcode != 0)
    {
        Log_DB_Error();
        pthread_mutex_unlock(&mu_db);
        return(FALSE);
    }

    /* EXEC SQL COMMIT WORK; */ 

{
    struct sqlexd sqlstm;
    sqlstm.sqlvsn = 12;
    sqlstm.arrsiz = 8;
    sqlstm.sqladtp = &sqladt;
    sqlstm.sqltdsp = &sqltds;
    sqlstm.iters = (unsigned int  )1;
    sqlstm.offset = (unsigned int  )287;
    sqlstm.cud = sqlcud0;
    sqlstm.sqlest = (unsigned char  *)&sqlca;
    sqlstm.sqlety = (unsigned short)256;
    sqlstm.occurs = (unsigned int  )0;
    sqlcxt((void **)0, &sqlctx, &sqlstm, &sqlfpn);
    if (sqlca.sqlcode < 0) SQL_Error(__LINE__,"OA_SelectC2CLog() Error");
}

 
    pthread_mutex_unlock(&mu_db);

    bzero(data, sizeof(sENDC2C));
    strncpy(data->subscriber,   (char *)Subscriber.arr, TELNO_LEN);
    strncpy(data->callee,       (char *)Callee.arr,     TELNO_LEN);
    strncpy(data->start_time,   (char *)StartTime.arr,  DATETIME_LEN);
    strncpy(data->end_time,     (char *)EndTime.arr,    DATETIME_LEN);

    data->call_type = CallType;
    data->duration  = Duration;
    data->result    = ResultCode;

    return(TRUE);
}
