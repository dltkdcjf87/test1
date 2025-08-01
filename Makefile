# 2001.04.03 
# ver 1.1 made by godrm@bridgetec.co.kr

LBITS := $(shell getconf LONG_BIT)

CC = gcc
#CC = icc

#LIBTHREAD = /home/mcpas/lib/libthread
#LIBNET = /home/mcpas/lib/libnet
#LIBCFG = /home/mcpas/lib/libcfg

INCSv2 = -I/home/mcpas/include -I/home/mcpas/inc/BACK
INCSv3 = -I/home/mcpas/include -I/home/mcpas/inc/
INCS = ${INCSv3}
#INCS = ${INCSv2}
#LIB = -lm -lstdc++ -L/home/mcpas/lib/ -lnet -lpthread -lthread -lcfg -L/home/mcpas/lib -lbtxbus2
#LIBv3 = -lm -lnsl -lstdc++ -lpthread -lrt -lresolv\
#	-L/home/mcpas/lib/obj -lnet -lthread -lcfg \
#	-L/home/mcpas/lib -lbtxbus3
#	-L. -lXenum.Linux_GNU
#	-L. -lXenum.Linux_icc
#	-L/usr/local/lib -levent
ifeq ($(LBITS), 64)
LIBv3 = -lm -lnsl -lstdc++ -lpthread -lrt -lresolv\
    -lnet64 -lthread64 -lcfg64 \
    -L/home/mcpas/lib -lbtxbus3-64
else
LIBv3 = -lm -lnsl -lstdc++ -lpthread -lrt -lresolv\
    -lnet -lthread -lcfg \
    -L/home/mcpas/lib -lbtxbus3
endif




#DEFS_FULL = -DSRP_MODE -DHSS_MODE -DDWR_MODE -DRN_MODE
#DEFS_MODEL = -DRG_MODE -DCONF_MODE -DMM7_MODE
DEFS_MODEL = -DMODEL -DRG_MODE -DSM_MODE -DVN_MODE -DHDH_MODE -DMCTS_MODE
#DEFS_KJ = -DSRP_MODE -DSM_MODE -DRN_MODE -DVN_MODE -DCDR_MODE -DPINT_MODE
#DEFS_KJ = -DSRP_MODE -DPINT_MODE -ggdb -DVGW_MODE
# DEFS_KJ_DR : 1899, 1577, 1588 ¿ë DGM
DEFS_KJ_DR = -DSRP_MODE -DPINT_MODE -ggdb
#DEFS_KJ_DR2 = -DSRP_MODE -DPINT_MODE -DINGW_MS_MODE -ggdb -DINGW_MODE

#080
DEFS_KJ_DR2 = -DSRP_MODE -DMNB_MODE -DINGW_MS_MODE -DCGT_MODE -ggdb


#AS14 16 19: 080 Æ÷ÇÔ + AS37
DEFS_AS1416 = -DSRP_MODE -DMNB_MODE -DINGW_MS_MODE -DJSON_INGW_MODE -DCGT_MODE -DCDGW_MODE -ggdb

DEFS_KJ_ACC = -DSRP_MODE -DACC_MODE -DJSON_INGW_MODE -DMNB_MODE -DINGW_MS_MODE -DINMG_MODE -DCDGW_MODE -ggdb
#DEFS_KJ_ACC = -DSRP_MODE -DACC_MODE -DINGW_MODE -ggdb
#DEFS_HH = -DSRP_MODE -DHDH_MODE -DMCTS_MODE -DMMRI_MODE -DLS_MODE -DSM_MODE -DIPHONE_MODE -DRG_MODE
DEFS_HH = -DSRP_MODE -DHDH_MODE -DMCTS_MODE -DMMRI_MODE -DLS_MODE -DSM_MODE -DVGW_MODE
#DEFS_MRS = -DSRP_MODE -DSM_MODE -DRN_MODE -DVN_MODE -DCDR_MODE -DVGW_MODE -DPINT_MODE
DEFS_MRS = -DSRP_MODE -DSM_MODE -DRN_MODE -DVN_MODE -DCDR_MODE -DVGW_MODE
#DEFS_HH = -DSRP_MODE -DRG_MODE -DSM_MODE -DHDH_MODE -DMCTS_MODE -DMMRI_MODE -DIPHONE_MODE -DLS_MODE -DRN_MODE
DEFS_FULL = -DSRP_MODE -DRN_MODE -DVN_MODE -DSM_MODE -DHDH_MODE -DMCTS_MODE -DMMRI_MODE -DCDR_MODE -DRG_MODE -DMODEL -DIPHONE_MODE -DLS_MODE
#DEFS_FULL = -DSRP_MODE -DHSS_MODE -DDWR_MODE -DVN_MODE -DRN_MODE
DEFS_VOIP = -DVOIP_070 -DSRP_MODE -DRG_MODE -DRADIUS_MODE -DENUM_MODE
DEFS_TEST = -DDEBUG -DHSS_MODE -DDWR_MODE
DEFS_DEV = -DSRP_MODE -DHDH_MODE -DMCTS_MODE

#DEFS = ${DEFS_VOIP}
#DEFS = ${DEFS_MODEL}
#DEFS = ${DEFS_MRS}
#DEFS = ${DEFS_KJ_DR2}
DEFS = ${DEFS_AS1416}
#DEFS = ${DEFS_KJ_ACC}
#DEFS = ${DEFS_FULL}
#DEFS = ${DEFS_HH}
#DEFS = ${DEFS_TEST}
#DEFS = ${DEFS_DEV}

#CFLAGS = -c -g -pedantic
#CFLAGS = -c

#CFLAGS = -c -w -m32 -g -DLINUX -DMULTI_THREAD -DDEBUG
CFLAGS = -c -w -g -DLINUX -DMULTI_THREAD -DDEBUG
BIN_CFLAGS = -g -Wall -DLINUX -DMULTI_THREAD
#CFLAGS_DBG = -c -g -d 

default: all

all: DGM.exe

test:	wl_test

shtest:	sh_test

rgtest:	rg_test

lstest: ls_test

itest: iphone_test

voip:	DGM_voip

cdgw_manager.o: cdgw_manager.cpp
	${CC} ${CFLAGS} cdgw_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m cdgw_manager.cpp [36m compile done! [1m[0mu		'	

inmg_manager.o: inmg_manager.cpp
	${CC} ${CFLAGS} inmg_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m inmg_manager.cpp [36m compile done! [1m[0mu		'	

sp_json.o: sp_json.cpp
	${CC} ${CFLAGS} sp_json.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m sp_json.cpp [36m compile done! [1m[0mu		'	

ingw_msg_manager.o: ingw_msg_manager.cpp
	${CC} ${CFLAGS} ingw_msg_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m ingw_msg_manager.cpp [36m compile done! [1m[0mu		'	

ingw_ms_manager.o: ingw_ms_manager.cpp
	${CC} ${CFLAGS} ingw_ms_manager.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m ingw_ms_manager.cpp [36m compile done! [1m[0mu		'	

srm_msg.o: srm_msg.cpp
	${CC} ${CFLAGS} srm_msg.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m srm_msg.cpp [36m compile done! [1m[0mu		'	

cc_manager.o: cc_manager.cpp
	${CC} ${CFLAGS} cc_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m cc_manager.cpp [36m compile done! [1m[0mu		'	


enum_manager.o: enum_manager.cpp
	${CC} ${CFLAGS} enum_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m enum_manager.cpp [36m compile done! [1m[0mu		'	

sm_manager.o: sm_manager.cpp
	${CC} ${CFLAGS} sm_manager.cpp ${INCSv3}
#	${CC} ${CFLAGS} -D_TEST_ONLY sm_manager.cpp ${INCSv3}
	@echo '		s [=14F>[=13F>[=12F>[32m sm_manager.cpp [36m compile done! [1m[0mu		'	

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

plugind_manager.o: plugind_manager.cpp
	${CC} ${CFLAGS} plugind_manager.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m plugind_manager.cpp [36m compile done! [1m[0mu		'	
plugind_parser.o: plugind_parser.cpp
	${CC} ${CFLAGS} plugind_parser.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m plugind_parser.cpp [36m compile done! [1m[0mu		'	

acc_calllog.o: acc_calllog.cpp
	${CC} ${CFLAGS} acc_calllog.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m acc_calllog.cpp [36m compile done! [1m[0mu		'	

cgt_calllog.o: cgt_calllog.cpp
	${CC} ${CFLAGS} cgt_calllog.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m cgt_calllog.cpp [36m compile done! [1m[0mu		'	

ingw_manager.o: ingw_manager.cpp
	${CC} ${CFLAGS} ingw_manager.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m ingw_manager.cpp [36m compile done! [1m[0mu		'	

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

DGM_main.o: DGM_main.cpp 
	${CC} ${CFLAGS} DGM_main.cpp ${INCSv3} ${DEFS}
	@echo '		s [=14F>[=13F>[=12F>[32m DGM_main.cpp [36m compile done! [1m[0mu		'	

DGM.exe: sh_avp.o sh_message.o sh_DWR.o sh_DWA.o sh_CER.o sh_UDR.o sh_UDA.o sh_manager.o vn_manager.o rn_manager.o sm_manager.o rg_manager.o acc_calllog.o cgt_calllog.o ingw_manager.o plugind_manager.o plugind_parser.o srm_msg.o DGM_main.o cc_manager.o ingw_ms_manager.o ingw_msg_manager.o sp_json.o cdgw_manager.o inmg_manager.o
	${CC} -g -w -o DGM.exe DGM_main.o vn_manager.o sh_avp.o sh_message.o sh_DWR.o sh_DWA.o sh_CER.o sh_UDR.o sh_UDA.o sh_manager.o rn_manager.o sm_manager.o rg_manager.o acc_calllog.o cgt_calllog.o ingw_manager.o plugind_manager.o plugind_parser.o srm_msg.o cc_manager.o ingw_ms_manager.o ingw_msg_manager.o sp_json.o cdgw_manager.o inmg_manager.o ${LIBv3}
	@echo '		s [=14F>[=13F>[=12F>[32m DGM.exe [5m[7;31;47m make done! [1m[0mu		'	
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

