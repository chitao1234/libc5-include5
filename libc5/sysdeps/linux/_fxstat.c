#include <syscall.h>
#include <errno.h>
#include <sys/stat.h>

#ifdef _POSIX_THREADS
#pragma weak _fxstat
#endif

static inline
_syscall2(int,prev_fstat,int,fd, struct stat *,statbuf)

int
_fxstat(int version, int fd, struct stat * statbuf)
{
  switch(version)
  {
  case 1:
    return prev_fstat (fd, statbuf);
  default:
    errno = EINVAL;
    return -1;
  }
}
