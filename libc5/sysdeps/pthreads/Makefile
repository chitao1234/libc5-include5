#
# Makefile for pthreads
#

TOPDIR=../..

override DEBUG=false
override PROFILE=false
JUMP_LIB=libpthread

include $(TOPDIR)/Makeconfig
include $(TOPDIR)/Makerules

INC_CFLAGS= -I./$(TARGET_ARCH) -I$(TOPDIR)
BASE_CFLAGS:= $(BASE_CFLAGS) -DTARGET_MACHINE=\"$(TARGET_MACHINE)\"

override STATIC_LIB=$(STATIC_DIR)/libpthread.a
override SHARED_LIB=$(SHARED_DIR)/libpthread.a


DIRS:= linux

# libpthreads
SRC1S= __pthread_init.c

SRCS=$(SRC1S) $(SRC2S)
ASMS= $(SRC1S:.c=.s) $(SRC2S:.c=.s)
OBJS= $(SRC1S:.c=.o) $(SRC2S:.c=.o)

include $(TOPDIR)/Maketargets
