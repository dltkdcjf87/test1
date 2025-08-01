
#ifndef TRUE
#   define  TRUE    1
#endif

#ifndef FALSE
#   define  FALSE   0
#endif

#if 1			// proc compile = 0.... gcc compule = 1
#include "DGM_main.h"
#include "DGM_OA_main.h"

#else
#define logout       logprintf

#define LOG_LV1      DEBUG_LEVEL1,
#define LOG_LV2      DEBUG_LEVEL2,
#define LOG_LV3      DEBUG_LEVEL3,
#define LOG_ERR      DEBUG_ERROR,
#define LOG_INFO     DEBUG_INFO,


typedef struct
{
    int     index;                      // Session[index], must return
    char    subscriber[TELNO_LEN+1];
    char    callee[TELNO_LEN+1];
    char    call_type[CALLTYPE_LEN+1];
    char    result[RESULT_LEN+1];       // 0/1/2/3/4/5
    char    start_time[DATETIME_LEN+1];
    char    end_time[DATETIME_LEN+1];

} sENDC2C;
#endif

#define	Log_DB_Error()      logout(LOG_ERR "OA::DB[%d] Code = %s, Str = %s\n", __LINE__, sqlca.sqlcode, sqlca.sqlerrm.sqlerrmc)
