#include <syscall.h>
#include <errno.h>
#include <sys/stat.h>

static inline
_syscall2(int,prev_stat,const char *,path, struct stat *,statbuf)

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
