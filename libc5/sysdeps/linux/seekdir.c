#include <unistd.h>
#include <errno.h>
#undef _POSIX_PTHREADS
#include <syscall.h>
#undef lseek

#include "dirstream.h"

static inline
_syscall3(off_t,lseek,int,fildes,off_t,offset,int,origin)

void seekdir(DIR * dir, off_t offset)
{
  off_t next_offset;

  if (!dir) {
    errno = EBADF;
    return;
  }

#if 0
  switch (dir->dd_version)
  {
  case SINGLE_READDIR:
#else
  switch (dir->dd_max)
  {
  case 1:
#endif
    lseek(dir->dd_fd, offset, SEEK_SET);
    break;

  default:
    dir->dd_size = 0;
    dir->dd_nextloc = 0;
    lseek(dir->dd_fd, 0, SEEK_SET);

    /* The simple case. */
    if (offset == 0) return;

    /* We keep reading until we get where we want. */
    while (readdir (dir))
    {
      next_offset = lseek(dir->dd_fd, 0, SEEK_CUR);
      if (next_offset - dir->dd_size <= offset &&
	offset < next_offset)
      {
	/* We are in the buffer. */
	dir->dd_nextloc = offset - next_offset + dir->dd_size;
	break;
      }
    }
    break;
  }
}
