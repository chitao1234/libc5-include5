#include <syscall.h>
#include <errno.h>
#include <sys/stat.h>

static inline
_syscall2(int,prev_lstat,const char *,path, struct stat *,statbuf)

int
_lxstat(int version, const char * path, struct stat * statbuf)
{
  switch(version)
  {
  case 1:
    return prev_lstat (path, statbuf);
  default:
    errno = EINVAL;
    return -1;
  }
}
