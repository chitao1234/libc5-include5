#include <syscall.h>
#include <errno.h>
#include <sys/stat.h>

static inline
_syscall2(int,prev_fstat,int,fd, struct stat *,statbuf)

#ifdef PTHREADS_SYSCALL

int
__machdep_sys__fxstat(int version, int fd, struct stat * statbuf)
{
  switch(version)
  {
  case 1:
    return prev_fstat (fd, statbuf);
  default:
    return EINVAL;
  }
}

#else

#ifdef _POSIX_THREADS
#pragma weak _fxstat
#endif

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

#endif
