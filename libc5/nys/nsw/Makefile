#
# Makefile		Top level $(MAKE)file for NSW (NSSwitch)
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
# Author: Peter Eriksson <pen@signum.se>, 5 Aug 1993
#


all:
	(cd src     ; $(MAKE) $(ALLFLAGS))

clnts:
	(cd clients ; $(MAKE) $(ALLFLAGS))

tests:
	(cd tests ; $(MAKE) $(ALLFLAGS))

clean:
	(cd src ; $(MAKE) clean)
	(cd clients ; $(MAKE) clean)
	(cd tests ; $(MAKE) clean)
	rm -f *~ \#* core

distclean:	clean
	(cd bin ; rm -f *)
	(cd lib ; rm -f *)

install:	all
	(cd src ; $(MAKE) install)
	(cd clients ; $(MAKE) install)
	
include ../Makeconfig
