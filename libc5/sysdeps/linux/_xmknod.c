#include <syscall.h>
#include <errno.h>
#include <sys/stat.h>

#ifdef _POSIX_THREADS
#pragma weak _xmknod
#endif

static inline
_syscall3(int,prev_mknod,const char *,path, mode_t, mode, dev_t, dev)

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
