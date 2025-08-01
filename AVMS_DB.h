#pragma once

#define IN
#define OUT


typedef struct {
    char d_sRegDate[16];
    char d_sVoiceDir[21];
    char d_sVoiceFile[61];
    int  d_State;
    char d_sCaller[21];
    char d_sPager[21];
    int  d_Notify;
} VoiceData;


#ifdef __cplusplus
extern "C" {
#endif

int initAVMSLink(void);
int setAVMSSubInfo( char *sSubId, char *sGrtingDir, char *sGrtingFile, char *sGrtingYN );
int getAVMSSubInfo( char *sSubId, char *sGrtingDir, char *sGrtingFile, char *sGrtingYN );
int getAVMSVoiceStateInfo( char *sSubId, int *nTotCnt, int *nNewCnt );
int getAVMSVoiceInfo( char *sSubId, int *nCnt, VoiceData *pData );
int setAVMSVoiceInfo( char *sSubId, char *sRegDate, char *sGrtingFile );
int delAVMSVoiceInfo( char *sSubId, char *sRegDate, char *sGrtingFile );
int updateAVMSVoiceStateInfo( IN char *sSubId, OUT int *nTotCnt, OUT int *nNewCnt  );

#ifdef __cplusplus
}
#endif


