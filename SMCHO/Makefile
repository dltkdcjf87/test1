# 2001.04.03 
# ver 1.1 made by godrm@bridgetec.co.kr
CC = gcc
#CC = icc

LIBTHREAD = /home/godrm/work/lib/libthread
LIBNET = /home/godrm/work/lib/libnet
LIBCFG = /home/godrm/work/lib/libcfg

INCSv2 = -I/home/godrm/work/include -I/home/mcpas/inc/BACK
INCSv3 = -I../../include -I/home/mcpas/inc/
INCS = ${INCSv3}
LIB = -lm -lstdc++ -L/home/godrm/work/lib/obj -lnet -lpthread -lthread -lcfg -L/home/mcpas/lib -lbtxbus2
LIBv3 = -lm -lnsl -lstdc++ -lpthread -lrt -lresolv\
	-L/home/godrm/work/lib/obj -lnet -lthread -lcfg \
	-L/home/mcpas/lib -lbtxbus3 -lssl -lcrypto
#	-L. -lXenum.Linux_GNU
#	-L. -lXenum.Linux_icc
#	-L/usr/local/lib -levent

#DEFS_FULL = -DSRP_MODE -DHSS_MODE -DDWR_MODE -DRN_MODE
#DEFS_MODEL = -DRG_MODE -DCONF_MODE -DMM7_MODE
DEFS_MODEL = -DMODEL -DRG_MODE -DSM_MODE -DVN_MODE -DHDH_MODE -DMCTS_MODE
DEFS_KJ = -DSRP_MODE -DRG_MODE -DRN_MODE -DVN_MODE
DEFS_HH = -DSRP_MODE -DRG_MODE -DHDH_MODE -DMCTS_MODE -DMMRI_MODE -DLS_MODE -DRN_MODE -DSM_MODE -DIPHONE_MODE -DCM_MODE
#DEFS_HH = -DSRP_MODE -DRG_MODE -DHDH_MODE -DMCTS_MODE -DMMRI_MODE -DLS_MODE -DRN_MODE -DSM_MODE -DIPHONE_MODE -DCM_MODE -DPINT_MODE
#DEFS_HH = -DSRP_MODE -DRG_MODE -DSM_MODE -DHDH_MODE -DMCTS_MODE -DMMRI_MODE -DIPHONE_MODE -DLS_MODE -DRN_MODE
DEFS_FULL = -DSRP_MODE -DRN_MODE -DVN_MODE -DSM_MODE -DHDH_MODE -DMCTS_MODE -DMMRI_MODE -DCDR_MODE -DRG_MODE -DMODEL -DIPHONE_MODE -DLS_MODE
#DEFS_FULL = -DSRP_MODE -DHSS_MODE -DDWR_MODE -DVN_MODE -DRN_MODE
DEFS_VOIP = -DVOIP_070 -DSRP_MODE -DRG_MODE -DRADIUS_MODE -DENUM_MODE
DEFS_TEST = -DDEBUG -DHSS_MODE -DDWR_MODE
DEFS_DEV = -DSRP_MODE -DHDH_MODE -DMCTS_MODE
DEFS_CENTREX = -DSRP_MODE -DSM_MODE -DIPHONE_MODE -DRG_MODE

#DEFS = ${DEFS_VOIP}
#DEFS = ${DEFS_MODEL}
#DEFS = ${DEFS_KJ}
#DEFS = ${DEFS_FULL}
DEFS = ${DEFS_HH}
#DEFS = ${DEFS_TEST}
#DEFS = ${DEFS_DEV}
#DEFS = ${DEFS_CENTREX}

#CFLAGS = -c -g -pedantic
#CFLAGS = -c

CFLAGS = -c -g -DLINUX -DMULTI_THREAD -DDEBUG
BIN_CFLAGS = -g -Wall -DLINUX -DMULTI_THREAD
#CFLAGS_DBG = -c -g -d 

ORACLE  =  $(ORACLE_HOME)/bin
PROC    = $(ORACLE)/proc
DBINC   = -I$(ORACLE_HOME)/precomp/public
DBLIB   = -L$(ORACLE_HOME)/lib
DBLFLAGS = -lcrypto -lclntsh

default: all

all: DGM.exe

test:	wl_test

shtest:	sh_test

rgtest:	rg_test

lstest: ls_test

itest: iphone_test

voip:	DGM_voip

#add by SMCHO start
SMFLAG = -DOAPI_MODE -DSELF_TEST

a.o: a.cpp
	${CC} $(SMFLAG) ${RVFLAG} ${CFLAGS} $<  ${INCS} ${DEFS}
	@echo '		s[32m $< [36m compile done! [1m[0mu	'	

DGM_OA_lib.o: DGM_OA_lib.cpp
	${CC} $(SMFLAG) ${RVFLAG} ${CFLAGS} $<  ${INCS} ${DEFS}
	@echo '		s[32m $< [36m compile done! [1m[0mu	'	

DGM_OA_send.o: DGM_OA_send.cpp
	${CC} $(SMFLAG) ${RVFLAG} ${CFLAGS} $<  ${INCS} ${DEFS}
	@echo '		s[32m $< [36m compile done! [1m[0mu	'	

DGM_OA_recv.o: DGM_OA_recv.cpp
	${CC} $(SMFLAG) ${RVFLAG} ${CFLAGS} $<  ${INCS} ${DEFS}
	@echo '		s[32m $< [36m compile done! [1m[0mu	'	

DGM_OA_main.o: DGM_OA_main.cpp
	${CC} $(SMFLAG) ${RVFLAG} ${CFLAGS} $<  ${INCS} ${DEFS}
	@echo '		s[32m $< [36m compile done! [1m[0mu	'	

DGM_OA_sms.o: DGM_OA_sms.cpp
	${CC} $(SMFLAG) ${CFLAGS} $<  ${INCSv3}
	@echo '		s[32m $< [36m compile done! [1m[0mu	'	

DGM_OA_db.o: DGM_OA_db.cpp
	${CC} $(SMFLAG) ${CFLAGS} $<  ${INCSv3} $(DBINC)
	@echo '		s[32m $< [36m compile done! [1m[0mu	'	

#add by SMCHO end

srm_msg.o: srm_msg.cpp
	${CC} ${CFLAGS} srm_msg.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m srm_msg.cpp [36m compile done! [1m[0mu		'	

enum_manager.o: enum_manager.cpp
	${CC} ${CFLAGS} enum_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m enum_manager.cpp [36m compile done! [1m[0mu		'	

sm_manager.o: sm_manager.cpp
	${CC} $(SMFLAG) ${CFLAGS} sm_manager.cpp ${INCSv3}
#	${CC} ${CFLAGS} -D_TEST_ONLY sm_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m sm_manager.cpp [36m compile done! [1m[0mu		'	

#ls_manager.o : ls_manager.cpp
#	${CC} ${CFLAGS} ls_manager.cpp ${INCSv3}
#	@echo '		s [=14F>[=13F>[=12F>[32m ls_manager.cpp [36m compile done! [1m[0mu		'	

#ls_test: ls_manager.o
#	${CC} -g -o lstest ls_manager.cpp ${INCSv3} ../lib/libnet/libnet.a ../lib/libthread/cmutex.o ../lib/libcfg/cstring.o -lstdc++ -lpthread -lresolv -D_TEST_ONLY
#	@echo '		s [=14F>[=13F>[=12F>[32m lstest [5m[7;31;47m make done! [1m[0mu		'	
#	@echo 

sm_test: sm_manager.o
	${CC} -g -o sm_emul sm_emul.cpp ${INCSv3} ${LIBv3}
	${CC} -g -o smtest sm_manager.o -D_TEST_ONLY ${LIBv3}
	@echo '		s [=14F>[=13F>[=12F>[32m smtest [5m[7;31;47m make done! [1m[0mu		'	
	@echo 

rg_test: rg_manager.cpp
	${CC} -g -o rgtest rg_manager.cpp ${INCSv3} ../lib/libnet/libnet.a ../lib/libthread/cmutex.o ../lib/libcfg/cstring.o -lstdc++ -lpthread -lresolv -D_TEST_ONLY
	@echo '		s [=14F>[=13F>[=12F>[32m rgtest [5m[7;31;47m make done! [1m[0mu		'	
	@echo 

rg_manager.o: rg_manager.cpp
	${CC} ${CFLAGS} rg_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m rg_manager.cpp [36m compile done! [1m[0mu		'	

vn_manager.o: vn_manager.cpp
	${CC} ${CFLAGS} vn_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m vn_manager.cpp [36m compile done! [1m[0mu		'	

vn_test: vn_manager.cpp
	${CC} -g -o vntest vn_manager.cpp ${INCSv3} ../lib/libnet/NET_tcp.o ../lib/libthread/cmutex.o ../lib/libcfg/cstring.o -lstdc++ -D_TEST_ONLY 
	@echo '		s >>>[32m vntest [5m[7;31;47m make done! [1m[0mu		'	
	@echo 

rn_manager.o: rn_manager.cpp
	${CC} ${CFLAGS} rn_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m rn_manager.cpp [36m compile done! [1m[0mu		'	

rn_test: rn_manager.cpp
	${CC} -g -o rntest rn_manager.cpp ${INCSv3} ../lib/libnet/NET_tcp.o ../lib/libthread/cmutex.o ../lib/libcfg/cstring.o -lstdc++ -D_TEST_ONLY
	@echo '		s >>>[32m rntest [5m[7;31;47m make done! [1m[0mu		'	
	@echo 

wl_test: wl_manager.cpp
	${CC} -g -o wltest wl_manager.cpp ${INCSv3} ../lib/libnet/libnet.a ../lib/libthread/cmutex.o ../lib/libcfg/cstring.o -lstdc++ -lpthread -lresolv -D_TEST_ONLY
	@echo '		s >>>[32m wltest [5m[7;31;47m make done! [1m[0mu		'	
	@echo 

scp_test.o: scp_test.cpp
	${CC} ${CFLAGS} scp_test.cpp ${INCS}
	@echo '		s [=14F>[=13F>[=12F>[32m scp_test.cpp [36m compile done! [1m[0mu		'	

scp_test: scp_test.o
	${CC} -g -o scptest scp_test.o ${LIB}
	@echo '		s [=14F>[=13F>[=12F>[32m scptest [5m[7;31;47m make done! [1m[0mu		'	
	@echo 

sh_avp.o: sh_avp.cpp 
	${CC} ${RVFLAG} ${CFLAGS} sh_avp.cpp ${INCS} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m sh_avp.cpp [36m compile done! [1m[0mu		'	
	
sh_message.o: sh_message.cpp 
	${CC} ${RVFLAG} ${CFLAGS} sh_message.cpp ${INCS} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m sh_message.cpp [36m compile done! [1m[0mu		'	
	
sh_DWR.o: sh_DWR.cpp 
	${CC} ${RVFLAG} ${CFLAGS} sh_DWR.cpp ${INCS} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m sh_DWR.cpp [36m compile done! [1m[0mu		'	

sh_DWA.o: sh_DWA.cpp 
	${CC} ${RVFLAG} ${CFLAGS} sh_DWA.cpp ${INCS} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m sh_DWA.cpp [36m compile done! [1m[0mu		'	

sh_CER.o: sh_CER.cpp 
	${CC} ${RVFLAG} ${CFLAGS} sh_CER.cpp ${INCS} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m sh_CER.cpp [36m compile done! [1m[0mu		'	

sh_UDR.o: sh_UDR.cpp 
	${CC} ${RVFLAG} ${CFLAGS} sh_UDR.cpp ${INCS} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m sh_UDR.cpp [36m compile done! [1m[0mu		'	

sh_UDA.o: sh_UDA.cpp 
	${CC} ${RVFLAG} ${CFLAGS} sh_UDA.cpp ${INCS} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m sh_UDA.cpp [36m compile done! [1m[0mu		'	

sh_manager.o: sh_manager.cpp 
	${CC} ${RVFLAG} ${CFLAGS} sh_manager.cpp ${INCS} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m sh_manager.cpp [36m compile done! [1m[0mu		'	

plugind_parser.o: plugind_parser.cpp
	${CC} ${CFLAGS} plugind_parser.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m plugind_parser.cpp [36m compile done! [1m[0mu		'	

plugind_manager.o: plugind_manager.cpp
	${CC} ${CFLAGS} plugind_manager.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m plugind_manager.cpp [36m compile done! [1m[0mu		'	

DGM_main.o: DGM_main.cpp 
	${CC} $(SMFLAG) ${CFLAGS} DGM_main.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m DGM_main.cpp [36m compile done! [1m[0mu		'	


# DGM.exe: sh_avp.o sh_message.o sh_DWR.o sh_DWA.o sh_CER.o sh_UDR.o sh_UDA.o sh_manager.o vn_manager.o rn_manager.o sm_manager.o rg_manager.o plugind_manager.o plugind_parser.o srm_msg.o DGM_main.o
#	${CC} -g -o DGM.exe DGM_main.o vn_manager.o sh_avp.o sh_message.o sh_DWR.o sh_DWA.o sh_CER.o sh_UDR.o sh_UDA.o sh_manager.o rn_manager.o sm_manager.o rg_manager.o plugind_manager.o plugind_parser.o srm_msg.o provider.c ${LIBv3}
# DGM.exe: DGM_OA_lib.o DGM_OA_send.o DGM_OA_recv.o DGM_OA_main.o sh_avp.o sh_message.o sh_DWR.o sh_DWA.o sh_CER.o sh_UDR.o sh_UDA.o sh_manager.o vn_manager.o rn_manager.o sm_manager.o rg_manager.o plugind_manager.o plugind_parser.o srm_msg.o DGM_main.o

DGM_OBJS = DGM_OA_send.o DGM_OA_sms.o DGM_OA_lib.o DGM_OA_recv.o \
	DGM_OA_main.o DGM_OA_db.o sh_avp.o sh_message.o sh_DWR.o sh_DWA.o \
	sh_CER.o sh_UDR.o sh_UDA.o sh_manager.o vn_manager.o \
	rn_manager.o rg_manager.o plugind_manager.o \
	plugind_parser.o srm_msg.o DGM_main.o

DGM.exe: $(DGM_OBJS)
	$(CC) -g -o $@ $(DGM_OBJS) $(LIBv3) $(DBLIB) $(DBLFLAGS)
	@echo '		s[32m DGM.exe [5m[7;31;47m make done! [1m[0mu		'	
	@echo 

DGM_voip: DGM_main.cpp md5c.cpp Radius.cpp enum_manager.cpp
	${CC} -g -o DGM_voip DGM_main.cpp md5c.cpp Radius.cpp enum_manager.cpp ${DEFS_VOIP} ${INCSv3} ${LIBv3}
	@echo '		s [=14F>[=13F>[=12F>[32m DGM_voip [5m[7;31;47m make done! [1m[0mu		'	
	@echo 
#	cp -f DGM.exe /home/mcpas/bin/Dgm
#	scp DGM.exe mcpas@btoms_a:bin/Dgm
#	scp DGM.exe mcpas@btoms_b:bin/Dgm
#	scp DGM.exe mcpas@mcpdbs1:bin/Dgm
#	scp DGM.exe mcpas@mcpses1:bin/Dgm

obj:
	rm -rf  *.o

clean:
	rm -rf  *.o *.cgi core.* *.exe spy_srp *gmon* DGM_voip
	@ctags *cpp *h ../include/*h ~mcpas/inc/*h ${LIBNET}/*c ${LIBTHREAD}/*cpp ${LIBCFG}/*cpp ${LIBNET}/*c
	
ctags:
	ctags *cpp *h /usr/local/include/*h ../include/*h ~mcpas/inc/*h ${LIBNET}/*c ${LIBTHREAD}/*cpp ${LIBCFG}/*cpp ${LIBNET}/*c
copy:
	scp DGM.exe mcpoms_a:/home/mcpas/bin
