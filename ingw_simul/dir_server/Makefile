#############################################################
# Written by kmw 20110427
# ##############################################################

CPP = g++
LIBTHREAD = /home/godrm/work/lib/libthread
LIBNET = /home/godrm/work/lib/libnet
LIBCFG = /home/godrm/work/lib/libcfg

INCSv2 = -I/home/godrm/work/include -I/home/mcpas/inc/BACK
INCSv3 = -I../include -I/home/mcpas/include/
INCS = ${INCSv3}
LIB = -lm -lstdc++ -L/home/mcpas/src/LIB_SRC/godrm/work/lib/obj -lnet -lpthread -lthread -lcfg -L/home/mcpas/lib -lbtxbus2
LIBv3 = -lm -lnsl -lstdc++ -lpthread -lrt -lresolv\
    -L//home/mcpas/src/LIB_SRC/godrm/work/lib/obj -lnet64 -lthread64 -lcfg64 \
    -L/home/mcpas/lib -lbtxbus3-64 -lssl -lcrypto


CFLAGS = -g -Wall -D_REENTRANT
INC = -I.

TARGET = server

SRCS_CPP= server.cpp ingw_msg_manager.cpp sp_json.cpp
#SRCS_CPP= server_th.cpp ingw_msg_manager.cpp sp_json.cpp
#SRCS_CPP= ingw_msg_manager.cpp sp_json.cpp
OBJS= $(SRCS_CPP:.cpp=.o)

all: $(TARGET)
	@echo $(TARGET) made successfully.

$(TARGET): $(OBJS)
	 @echo  Linking $(TARGET)
	 $(CPP) -o $@ $(OBJS) ${LIBv3}
$(OBJS):	$(SRCS_CPP)
	@echo " "
	@echo "============================================================================================================"
	@echo  Compile $*.cpp
	@echo "------------------------------------------------------------------------------------------------------------"
#	$(CPP) -c  $(CFLAGS) ${INCSv3} $*.cpp
	$(CPP) -c  $(CFLAGS)  $*.cpp
clean:
	rm -rf $(OBJS) core

