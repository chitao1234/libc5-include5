#
# Makefile for the Linux C library
#

TOPDIR=.

include $(TOPDIR)/Makeconfig

ifeq ($(NYS),true)
NYS_DIR_SUFFIX=-nys
endif

DEPEND_DIRS= assert bsd cvt ctype curses-bsd4.4 db des dirent \
	gdbm  grp inet io libio locale login malloc math misc \
	mntent netgroup posix pwd regex rpc setjmp signal stdlib \
	string sysdeps termcap time ufc gcc libbsd panel ncurses \
	malloc-930716 $(YPDIR) $(NLSDIR) elf/d-link

CLEAN_DIRS= assert bsd cvt ctype curses-bsd4.4 db des dirent \
	gdbm grp inet io libio locale login malloc math misc \
	mntent netgroup posix pwd regex rpc setjmp signal stdlib \
	string sysdeps termcap time ufc gcc libbsd panel ncurses \
	malloc-930716 $(YPDIR) $(NLSDIR) sbin

ifeq ($(CHECKER),true)
DIRS= assert bsd cvt ctype des dirent grp inet io \
	libio locale login math misc mntent netgroup posix pwd regex \
	rpc setjmp signal stdlib string sysdeps termcap time ufc \
	gcc libbsd $(YPDIR) $(NLSDIR) gdbm curses-bsd4.4 panel ncurses
else
ifeq ($(ELF),true)
DIRS= assert bsd cvt ctype des dirent grp inet io libbsd libio \
	locale login panel ncurses \
	math misc mntent netgroup posix pwd regex rpc setjmp signal \
	stdlib string sysdeps time ufc malloc malloc-930716 \
	$(YPDIR) $(NLSDIR) gdbm curses-bsd4.4 termcap db gcc elf
else
ifeq ($(MATH),true)
DIRS= math sysdeps
else
DIRS= assert bsd cvt ctype curses-bsd4.4 db des dirent gdbm grp \
	inet io panel ncurses \
	libio locale login malloc math misc mntent netgroup posix \
	pwd regex rpc setjmp signal stdlib string sysdeps termcap \
	time ufc gcc libbsd malloc-930716 $(YPDIR) $(NLSDIR)
endif
endif
endif

all: lib

lib:
	for i in $(DIRS); do \
		echo making $@ in $$i; \
		($(MAKE) -C $$i $@) || exit 1; \
	done

depend:
	for i in $(DEPEND_DIRS); do \
		echo making $@ in $$i; \
		($(MAKE) -C $$i $@) || exit 1; \
	done

clean realclean:
	$(RM) -f core *.o *.s *.sa *.so.* *.a verify.out
	$(RM) -rf $(OBJS_DIRS)
	for i in $(CLEAN_DIRS); do \
	   echo making $@ in $$i; \
	   ($(MAKE) -C $$i $@) || exit 1; \
	done

install: install.elf

install.elf:
	$(MAKE) -C elf install ELF=true
	$(MAKE) install.elf.real ELF=true

install.elf.real:
	if [ ! -d  $(TARGET_ELF_LIB_DIR) ]; then \
		$(RM) -f $(TARGET_ELF_LIB_DIR); \
		$(MKDIR) $(TARGET_ELF_LIB_DIR); \
	else true; fi
	if [ ! -d  $(TARGET_ELF_LIBEXTRA_DIR) ]; then \
		$(RM) -f $(TARGET_ELF_LIBEXTRA_DIR); \
		$(MKDIR) $(TARGET_ELF_LIBEXTRA_DIR); \
	else true; fi
	cp $(ELF_STATIC_DIR)/lib*.a $(TARGET_ELF_LIB_DIR)
	for l in $(ELF_STATIC_DIR)/lib*.a; do \
	   $(REALRANLIB) $(TARGET_ELF_LIB_DIR)/`basename $$l`; \
	done
	cp $(ELF_DEBUG_DIR)/lib*.a $(ELF_PROFILE_DIR)/lib*.a \
		$(ELF_PROFILE_DIR)/*.o $(TARGET_ELF_LIBEXTRA_DIR)
	for l in $(ELF_DEBUG_DIR)/lib*.a $(ELF_PROFILE_DIR)/lib*.a; do \
	   $(REALRANLIB) $(TARGET_ELF_LIBEXTRA_DIR)/`basename $$l`; \
	done
	$(AR) $(AR_FLAGS) $(TARGET_ELF_LIBEXTRA_DIR)/libmcheck.a \
		$(ELF_DEBUG_DIR)/libc/mcheck-init.o
	$(REALRANLIB) $(TARGET_ELF_LIBEXTRA_DIR)/libmcheck.a
	(cd $(TARGET_ELF_LIB_DIR); \
	 rm -f libdbm.a libcurses.a libtermcap.a; \
	 ln -s libncurses.a libcurses.a; \
	 ln -s libncurses.a libtermcap.a; \
	 ln -s libgdbm.a libdbm.a)

install.checker:
	(cd checker; $(MAKE) install)
