#include <syscall.h>
#include <errno.h>
#include <sys/stat.h>

static inline
_syscall2(int,prev_stat,const char *,path, struct stat *,statbuf)

#ifdef PTHREADS_SYSCALL

int
__machdep_sys__xstat(int version, const char * path,
	struct stat * statbuf)
{
  switch(version)
  {
  case 1:
    return prev_stat (path, statbuf);
  default:
    return EINVAL;
  }
}

#else

#ifdef _POSIX_THREADS
#pragma weak _xstat
#endif

int
_xstat(int version, const char * path, struct stat * statbuf)
{
  switch(version)
  {
  case 1:
    return prev_stat (path, statbuf);
  default:
    errno = EINVAL;
    return -1;
  }
}

#endif
