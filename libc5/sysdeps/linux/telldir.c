#include <unistd.h>
#include <syscall.h>
#include <errno.h>
#undef lseek

#include "dirstream.h"

static inline
 _syscall3(off_t,lseek,int,fildes,off_t,offset,int,origin)

off_t telldir(DIR * dir)
{
  off_t offset;

  if (!dir) {
    errno = EBADF;
    return -1;
  }

  offset = lseek(dir->dd_fd, 0, SEEK_CUR);

#if 0
  switch (dir->dd_version)
  {
  case SINGLE_READDIR:
#else
  switch (dir->dd_max)
  {
  case 1:
#endif
    break;

  default:
    offset += dir->dd_nextloc - dir->dd_size;
    break;
  }

  return offset;
}
