#
# Makefile for Linux files in pthreads
#

TOPDIR=../../..

override DEBUG=false
override PROFILE=false
JUMP_LIB=libpthread

include $(TOPDIR)/Makeconfig
include $(TOPDIR)/Makerules

INC_CFLAGS= -I$(TOPDIR)/sysdeps/linux/$(TARGET_ARCH) -I$(TOPDIR)
BASE_CFLAGS:= $(BASE_CFLAGS) -DTARGET_MACHINE=\"$(TARGET_MACHINE)\" \
	-DPTHREADS_SYSCALL

override STATIC_LIB=$(STATIC_DIR)/libpthread.a
override SHARED_LIB=$(SHARED_DIR)/libpthread.a


DIRS:= i386

# libpthreads
SRC1S=	_fxstat.c _xstat.c _xmknod.c _xustat.c

# We get them from LINUX_SYSCALL_DIR
VPATH=../../linux

SRC2S=__open.S __write.S __read.S creat.S __close.S __fcntl.S \
	__lseek.S __dup2.S __dup.S __pipe.S __fchmod.S __fchown.S \
	__execve.S __link.S __unlink.S __chdir.S __chown.S __chmod.S \
	rename.S __ioctl.S ftruncate.S __sigproc.S __wait4.S \
	getpgrp.S __fork.S

SRCS=$(SRC1S) $(SRC2S)
ASMS= $(SRC1S:.c=.s) $(SRC2S:.S=.s)
OBJS= $(SRC1S:.c=.o) $(SRC2S:.S=.o)

include $(TOPDIR)/Maketargets
