#
# Makefile for locale functions
#

TOPDIR=..

include $(TOPDIR)/Makeconfig
include $(TOPDIR)/Makerules

INC_CLAGS= -I.

DIRS:=
SRCS = C-collate.c C-ctype.c C-monetary.c C-numeric.c C-messages.c \
	C-time.c \
	lc-collate.c lc-ctype.c lc-messages.c lc-monetary.c \
	lc-numeric.c lc-time.c \
	loadlocale.c localeconv.c nl_langinfo.c setlocale.c

ASMS= $(SRCS:.c=.s)
OBJS= $(SRCS:.c=.o)
ALIASES=

include $(TOPDIR)/Maketargets
