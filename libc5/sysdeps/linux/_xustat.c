#include <syscall.h>
#include <errno.h>
#include <sys/stat.h>

static inline
_syscall2(int,prev_ustat,dev_t,dev, struct ustat *,ustatbuf)

int
_xustat(int version, dev_t dev, struct ustat * ustatbuf)
{
  switch(version)
  {
  case 1:
    return prev_ustat (dev, ustatbuf);
  default:
    errno = EINVAL;
    return -1;
  }
}
