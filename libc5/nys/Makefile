#
# Makefile	Top level makefile for the NYS project
#				(NIS, YP, Switch)
#
# Copyright (c) 1993 Signum Support AB, Sweden.
#
# This file is part of the NYS Library.
#
# The NYS Library is free software; you can redistribute it and/or
# modify it under the terms of the GNU Library General Public License as
# published by the Free Software Foundation; either version 2 of the
# License, or (at your option) any later version.
#
# The NYS Library is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# Library General Public License for more details.
# 
# You should have received a copy of the GNU Library General Public
# License along with the NYS Library; see the file COPYING.LIB.  If
# not, write to the Free Software Foundation, Inc., 675 Mass Ave,
# Cambridge, MA 02139, USA.
#
# Author: Peter Eriksson <pen@signum.se>, 5 Augh 1993
#

ifneq ($(NYS),true)

all: libnsl

clients: libnsl
	cd yp  ; $(MAKE) $(ALLFLAGS) clnts
	cd nis ; $(MAKE) $(ALLFLAGS) clnts
	cd dns ; $(MAKE) $(ALLFLAGS) clnts
	cd nsw ; $(MAKE) $(ALLFLAGS) clnts

libnsl:
	cd yp  ; $(MAKE) $(ALLFLAGS)
	cd nis ; $(MAKE) $(ALLFLAGS)
	cd dns ; $(MAKE) $(ALLFLAGS)
	cd nsw ; $(MAKE) $(ALLFLAGS)
	$(RANLIB) libs/libnsl.a

clean:
	rm -f *.o *~ core \#* jump/_*
	cd yp  ; $(MAKE) clean
	cd nis ; $(MAKE) clean
	cd dns ; $(MAKE) clean
	cd nsw ; $(MAKE) clean

distclean:
	rm -f *.o *~ core libs/* libs/${SHARED}* \#* jump/_*
	cd yp  ; $(MAKE) distclean
	cd nis ; $(MAKE) distclean
	cd dns ; $(MAKE) distclean
	cd nsw ; $(MAKE) distclean

#*************NO USER SERVICEABLE PARTS BELOW THIS LINE**************

include Makeconfig

else
#
# Makefile for libc-linux integration
#

TOPDIR=..

include $(TOPDIR)/Makeconfig
include $(TOPDIR)/Makerules

DIRS=	nsw/src \
	yp/src \
	nis/src \
	nsw/src/nsw \
	nsw/src/files \
	nsw/src/yp \
	nsw/src/compat \
	nsw/src/nis \
	nsw/src/dns \
	nsw/src/dbm \
	nsw/src/misc

ifneq ($(MATH),true)
DIRS := $(DIRS)
endif

lib depend realclean clean:
	@for i in $(DIRS); \
	do \
		echo making $@ in $$i; \
		($(MAKE) NYS_LIBC=true -C $$i $@) || exit 1; \
	done

clients:
	@for i in yp nis dns nsw; \
	do \
		echo making clnts in $$i; \
		($(MAKE) -C $$i clnts) || exit 1; \
	done
endif
