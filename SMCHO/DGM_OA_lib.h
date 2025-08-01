
#include "libnet.h"
#include "xref.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <strings.h>
#include <string.h>
#include <time.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <errno.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>


#define ASCII_CR		0x0D
#define ASCII_LF		0x0A
#define ASCII_SP        0x20            // SPACE

#define PARAM_STX       0x01
#define PARAM_ETX       0x02
 
    
#define MAX_STRs_CNT        16
#define MAX_STRs_LEN        256
typedef struct
{
    char    cnt;
    char    str[MAX_STRs_CNT][MAX_STRs_LEN+1];
} STRs;
