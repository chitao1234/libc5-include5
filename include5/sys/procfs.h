#ifndef _SYS_PROCFS_H
#define _SYS_PROCFS_H

#ifdef HAVE_PROCFS

/* We just need it for gdb/bfd. */
#include <linux/elfcore.h>

#else

#error <sys/procfs.h> is for BFD only. Do not use it for anything else.

#endif

#endif /* _SYS_PROCFS_H */
