#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#undef _POSIX_PTHREADS
#include <syscall.h>
#include "dirstream.h"

#ifdef __SVR4_I386_ABI_L1__
#define close	__libc_close
#else
static inline
_syscall1(int,close,int,fd)
#endif

int closedir(DIR * dir)
{
  int fd;

  if (!dir) {
    errno = EBADF;
    return -1;
  }
  pthread_mutex_lock (dir->dd_lock);
  /* We need to check dd_fd. */
  if (dir->dd_fd == -1)
  {
    errno = EBADF;
    return -1;
  }
  fd = dir->dd_fd;
  dir->dd_fd = -1;
  free(dir->dd_buf);
  /* Other threads may wake up. */
  __pthread_mutex_free (dir->dd_lock);
  free(dir);
  return close(fd);
}
