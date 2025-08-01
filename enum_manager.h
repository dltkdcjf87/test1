//=============================================================================
//                              XenumSample.h
//=============================================================================
// AUTHORITY	: XENER.COM
//=============================================================================
#ifndef _XenumSample_h_
#define _XenumSample_h_

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/time.h>
#include "Xenum.h"
#include "vn_manager.h"

typedef struct _ENUM_MSG
{
	short board;
	short channel;
	unsigned int callid;
} ENUM_MSG;

#if 0
typedef struct _SAM_HDR {
	short int board;
        short int channel;
	short int id;
	short int reserved;
	unsigned int callid;
} SAM_HEAD;
#endif

#endif
