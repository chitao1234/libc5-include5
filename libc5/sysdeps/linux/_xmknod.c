#include <syscall.h>
#include <errno.h>
#include <sys/stat.h>

static inline
_syscall3(int,prev_mknod,const char *,path, mode_t, mode, dev_t, dev)

#ifdef PTHREADS_SYSCALL

int
__machdep_sys__xmknod (int version, const char * path, mode_t mode,
	dev_t *dev)
{
  switch(version)
  {
  case 1:
    return prev_mknod (path, mode, *dev);
  default:
    return EINVAL;
  }
}

#else

#ifdef _POSIX_THREADS
#pragma weak _xmknod
#endif

int
_xmknod (int version, const char * path, mode_t mode, dev_t *dev)
{
  switch(version)
  {
  case 1:
    return prev_mknod (path, mode, *dev);
  default:
    errno = EINVAL;
    return -1;
  }
}

#endif
