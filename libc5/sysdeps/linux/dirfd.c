#include <errno.h>
#include "dirstream.h"

int dirfd (DIR * dir)
{
  if (!dir) {
    errno = EBADF;
    return -1;
  }

  return dir->dd_fd;
}
