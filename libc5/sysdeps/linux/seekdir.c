#include <unistd.h>
#include <errno.h>
#undef _POSIX_PTHREADS
#include <syscall.h>
#undef lseek

#include "dirstream.h"

#ifdef __SVR4_ABI_L1__
#define lseek __lseek
#else
static inline
_syscall3(off_t,lseek,int,fildes,off_t,offset,int,origin)
#endif

void seekdir(DIR * dir, off_t offset)
{
  if (!dir) {
    errno = EBADF;
    return;
  }

  switch (dir->dd_getdents)
  {
  case no_getdents:
  case have_getdents:
    dir->dd_nextloc = lseek(dir->dd_fd, offset, SEEK_SET);
    dir->dd_size = dir->dd_nextloc = 0;
    break;

  /* We don't have to do anything since no readdir () is called yet. */
  case unknown:
    break;

  default:
    errno = EBADF;
    break;
  }
}
